# Cilipo Website

Bu klasör, Cilipo için bağımsız statik web sitesidir.

## Yapı

- `index.html`: Ana sayfa
- `pages/`: İndirme, hakkında, gizlilik ve kullanım koşulları
- `assets/css/`: Stil dosyaları
- `assets/js/`: Menü ve küçük arayüz davranışları

## Yerel önizleme

`website/index.html` dosyasını tarayıcıda açabilirsiniz. Sunucu kullanmak isterseniz depo kökünden:

```bash
python -m http.server 8000
```

Ardından `http://localhost:8000/website/` adresini açın.

## Yayınlama

Vercel/Netlify projesinde Root Directory değerini `website` yapın. Bu klasör bağımsız statik site olarak tasarlanmıştır. Ana sayfa indirme bağlantısı GitHub Releases'in en son `Cilipo.exe` dosyasını hedefler.

## Kontrol listesi

- Yayınlamadan önce gerçek Release varlığının dosya adını doğrulayın.
- Gizlilik ve kullanım koşullarını gerçek uygulama davranışıyla eşleştirin.
- Windows sürümü uyumluluk beyanlarını test sonuçlarına göre güncelleyin.
