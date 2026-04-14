const express = require('express');
const { exec } = require('child_process');
const path = require('path');
const fs = require('fs');

const app = express();
const PORT = 3000;

app.use(express.static(__dirname));

app.get('/api/run', (req, res) => {
    const cities = req.query.cities || 12;
    const iterations = req.query.iterations || 5000000;

    console.log(`\n[1/3] C++ Motoru calistiriliyor... (${cities} Sehir, ${iterations} Deneme)`);
    const exePath = path.join(__dirname, '..', 'build', 'OptiLog-MP.exe');
    const command = `"${exePath}" ${cities} ${iterations}`;

    exec(command, async (error, stdout, stderr) => {
        if (error) {
            console.error(`[HATA]: ${error.message}`);
            return res.status(500).json({ success: false, error: 'Hesaplama basarisiz oldu.' });
        }
        
        console.log(`[2/3] Optimizasyon bitti, veri json olarak kaydedildi.`);

        // JSON dosyasını oku ki Gemma'ya bilgi verelim
        const jsonPath = path.join(__dirname, 'web_data.json');
        let dataStr = "";
        try {
            dataStr = fs.readFileSync(jsonPath, 'utf8');
        } catch (err) {
            console.error("JSON okunamadi.");
        }

        const dataObj = JSON.parse(dataStr);
        const bestDist = Math.min(...dataObj.results.map(r => r.distance)).toFixed(2);
        const maxSpeedup = Math.max(...dataObj.results.map(r => r.speedup)).toFixed(2);

        // GEMMA'YA GİDECEK PROMPT (GÖREV)
        const prompt = `Sen uzman bir Lojistik Yapay Zeka Danismanisin. Bir C++ algoritmasi ${cities} durakli bir gida soguk zincir rotasini ${bestDist} km olarak optimize etti. OpenMP kullanimi ile islemcide ${maxSpeedup} kat hizlanma saglandi. Bu verileri kullanarak, bu optimizasyonun sirketlere yakit tasarrufu ve gida israfini onleme konularinda nasil avantaj saglayacagini anlatan kisa, profesyonel 3 cumlelik bir rapor yaz. Lutfen markdown veya kalin yazi (bold) kullanmadan duz metin yaz.`;

        console.log(`[3/3] Gemma Yapay Zekasindan analiz isteniyor...`);

        try {
            // Ollama API'sine İstek Atıyoruz
            const ollamaRes = await fetch('http://localhost:11434/api/generate', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({
                    model: 'gemma2:2b',
                    prompt: prompt,
                    stream: false // Cevabı parça parça değil, tek parça istiyoruz
                })
            });

            if (!ollamaRes.ok) throw new Error("Ollama cevap vermedi.");
            
            const aiData = await ollamaRes.json();
            console.log(`[BAŞARILI] AI Raporu Alindi!`);
            
            // Web sayfasına hem işlem bitti mesajını hem de AI raporunu gönderiyoruz
            res.json({ success: true, message: 'Islem tamamlandi', ai_report: aiData.response });

        } catch (aiErr) {
            console.error(`[AI HATASI]: Ollama calismiyor olabilir. (${aiErr.message})`);
            res.json({ success: true, message: 'Islem tamamlandi, AI calismadi', ai_report: 'Yapay zeka analizine su an ulasilamiyor. Ollama acik mi?' });
        }
    });
});

app.listen(PORT, () => {
    console.log(`🚀 Node.js Sunucusu calisiyor: http://localhost:${PORT}`);
    console.log(`Ollama'nin (gemma2:2b) calistigindan emin olun!`);
});