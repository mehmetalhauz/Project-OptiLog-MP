let speedupChartInst = null;
let timeChartInst = null;

async function loadData() {
    try {
        const response = await fetch('web_data.json');
        if (!response.ok) throw new Error('web_data.json yüklenemedi (' + response.status + ')');
        const data = await response.json();
        renderDashboard(data);
    } catch (err) {
        console.error(err);
    }
}

function renderDashboard(data) {
    const results = data.results;
    const route   = data.best_route;
    const points  = data.points;

    const bestDist  = Math.min(...results.map(r => r.distance));
    const maxSpeed  = Math.max(...results.map(r => r.speedup));
    const bestThread = results.find(r => r.speedup === maxSpeed);
    const serialTime = results.find(r => r.threads === 1).time;

    document.getElementById('topbadge').textContent  = 'OpenMP / ' + points.length + ' şehir';
    document.getElementById('m-dist').textContent    = bestDist.toFixed(2);
    document.getElementById('m-speed').textContent   = maxSpeed.toFixed(2) + 'x';
    document.getElementById('m-speed-sub').textContent = bestThread.threads + ' thread ile';
    document.getElementById('m-time').textContent    = serialTime.toFixed(2);
    document.getElementById('m-stops').textContent   = route.length;

    const labels = results.map(r => r.threads + ' thread');
    const idealSpeedups = results.map(r => r.threads);

    // ESKİ GRAFİKLERİ TEMİZLE (Üst üste binmemesi için)
    if(speedupChartInst) speedupChartInst.destroy();
    if(timeChartInst) timeChartInst.destroy();

    speedupChartInst = new Chart(document.getElementById('speedupChart'), {
        data: {
            labels,
            datasets: [
                { type: 'bar',  label: 'Speedup', data: results.map(r => +r.speedup.toFixed(2)), backgroundColor: '#378ADD', borderRadius: 4, order: 2 },
                { type: 'line', label: 'İdeal',   data: idealSpeedups, borderColor: '#E24B4A', borderWidth: 1.5, borderDash: [4, 3], pointRadius: 0, fill: false, order: 1 }
            ]
        },
        options: { responsive: true, maintainAspectRatio: false, plugins: { legend: { display: false } }, scales: { x: { grid: { display: false } }, y: { beginAtZero: true } } }
    });

    timeChartInst = new Chart(document.getElementById('timeChart'), {
        type: 'bar',
        data: { labels, datasets: [{ label: 'Süre (s)', data: results.map(r => +r.time.toFixed(2)), backgroundColor: '#1D9E75', borderRadius: 4 }] },
        options: { responsive: true, maintainAspectRatio: false, plugins: { legend: { display: false } }, scales: { x: { grid: { display: false } }, y: { beginAtZero: true } } }
    });

    // ESKİ TABLOYU VE ROTAYI TEMİZLE
    const tbody = document.getElementById('ptable');
    tbody.innerHTML = '';
    const rr = document.getElementById('routerow');
    rr.innerHTML = '';

    const maxSpd = Math.max(...results.map(r => r.speedup));
    results.forEach(r => {
        const pct  = (r.speedup / maxSpd * 100).toFixed(0);
        const pill = r.threads === 1 ? 'pill-blue' : 'pill-green';
        const tr   = document.createElement('tr');
        tr.innerHTML = `<td>${r.type}</td><td><span class="pill ${pill}">${r.threads}T</span></td><td>${r.time.toFixed(2)}</td><td>${r.distance.toFixed(1)}</td>
            <td><div class="bar-wrap"><div class="bar-bg"><div class="bar-fill" style="width:${pct}%"></div></div><span style="font-size:12px">${r.speedup.toFixed(2)}x</span></div></td>`;
        tbody.appendChild(tr);
    });

    route.forEach((id, i) => {
        const sp = document.createElement('span');
        sp.className = 'rnode' + (id === route[0] ? ' start' : '');
        sp.textContent = 'P' + id;
        rr.appendChild(sp);
        if (i < route.length - 1) {
            const a = document.createElement('span'); a.className = 'rarr'; a.textContent = '→'; rr.appendChild(a);
        }
    });
    document.getElementById('routeinfo').textContent = 'Toplam ' + route.length + ' durak  ·  Mesafe: ' + bestDist.toFixed(2) + ' km  ·  Başlangıç/bitiş: P' + route[0];

    drawMap(points, route);
}

function drawMap(points, route) {
    const canvas = document.getElementById('mapCanvas');
    const W = 400, H = 240, PAD = 28;
    canvas.width  = W; canvas.height = H;
    const ctx = canvas.getContext('2d');

    const xs = points.map(p => p.x), ys = points.map(p => p.y);
    const mnx = Math.min(...xs), mxx = Math.max(...xs);
    const mny = Math.min(...ys), mxy = Math.max(...ys);
    const tx = x => PAD + (x - mnx) / (mxx - mnx) * (W - 2 * PAD);
    const ty = y => H - PAD - (y - mny) / (mxy - mny) * (H - 2 * PAD);

    ctx.fillStyle = '#f7f9fb'; ctx.fillRect(0, 0, W, H);
    ctx.strokeStyle = '#378ADD'; ctx.lineWidth = 1.5;
    for (let i = 0; i < route.length - 1; i++) {
        const a = points[route[i]], b = points[route[i + 1]];
        ctx.beginPath(); ctx.moveTo(tx(a.x), ty(a.y)); ctx.lineTo(tx(b.x), ty(b.y)); ctx.stroke();
    }

    points.forEach(p => {
        ctx.beginPath(); ctx.arc(tx(p.x), ty(p.y), 5.5, 0, 2 * Math.PI);
        ctx.fillStyle = p.id === route[0] ? '#1D9E75' : '#378ADD'; ctx.fill();
        ctx.strokeStyle = '#fff'; ctx.lineWidth = 1.5; ctx.stroke();
        ctx.fillStyle = '#444'; ctx.font = 'bold 9px sans-serif'; ctx.textAlign = 'center';
        ctx.fillText('P' + p.id, tx(p.x), ty(p.y) - 9);
    });
}

// ==========================================
// YENİ EKLENEN: BUTON VE API KONTROL MANTIĞI
// ==========================================
const inpCities = document.getElementById('inpCities');
const inpIter = document.getElementById('inpIter');
const btnRun = document.getElementById('btnRun');
const overlay = document.getElementById('loadingOverlay');

// İnputlar dolmadan butonu açma
function checkInputs() {
    if (inpCities.value.trim() !== '' && inpIter.value.trim() !== '') {
        btnRun.disabled = false;
        btnRun.style.opacity = '1';
        btnRun.style.cursor = 'pointer';
    } else {
        btnRun.disabled = true;
        btnRun.style.opacity = '0.5';
        btnRun.style.cursor = 'not-allowed';
    }
}

inpCities.addEventListener('input', checkInputs);
inpIter.addEventListener('input', checkInputs);

btnRun.addEventListener('click', async () => {
    const cities = parseInt(inpCities.value);
    const iter = parseInt(inpIter.value);
    
    // Popup Göster
    overlay.style.display = 'flex';
    document.getElementById('aiReport').textContent = "Google Gemma 2B analiz yapiyor, lutfen bekleyin...";

    try {
        // Node.js Sunucusuna Emir Gönder
        const response = await fetch(`/api/run?cities=${cities}&iterations=${iter}`);
        const result = await response.json();
        
        if (result.success) {
            // İşlem bittiyse sayfayı yenilemeden grafikleri güncelle
            await loadData(); 

            // YENİ: AI Raporunu Ekrana Bas
            if(result.ai_report) {
                document.getElementById('aiReport').textContent = result.ai_report;
            }

        } else {
            alert("Hesaplama sırasında hata oluştu!");
        }
    } catch (err) {
        alert("Sunucuya bağlanılamadı. Node.js çalışıyor mu?");
    } finally {
        // İşlem bitince Popup'ı gizle
        overlay.style.display = 'none';
    }
});

// Sayfa ilk açıldığında eski veriyi yükle
loadData();