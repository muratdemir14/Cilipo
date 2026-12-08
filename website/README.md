# Cilipo Website

Cilipo'nun GitHub Pages üzerinde yayımlanan statik web sitesi.

## Klasör yapısı

- `index.html`: Ana sayfa
- `pages/about/index.html`: Hakkında — temiz adres: `/pages/about/`
- `pages/download/index.html`: İndir — temiz adres: `/pages/download/`
- `pages/privacy/index.html`: Gizlilik — temiz adres: `/pages/privacy/`
- `pages/terms/index.html`: Kullanım koşulları — temiz adres: `/pages/terms/`
- `assets/css/`: Stil dosyaları
- `assets/js/`: Arayüz etkileşimleri
- `assets/cilipo.ico` ve `favicon.ico`: Site simgesi

## Yayınlama

GitHub Actions, her `main` dalı güncellemesinde `website/` klasörünü GitHub Pages'e dağıtır. GitHub deposunda **Settings → Pages → Build and deployment → Source** seçeneği **GitHub Actions** olmalıdır.

## Yerel önizleme

Depo kök dizininden bir statik sunucu başlatıp `website/` klasörünü açabilirsin. Örneğin Python yüklüyse:

```bash
python -m http.server 8000
```

Ardından `http://localhost:8000/website/` adresini ziyaret et.

## Yayın öncesi kontrol

- Releases dosya adını ve indirme bağlantısını doğrula.
- Gizlilik metnini gerçek uygulama davranışıyla uyumlu tut.
- Windows uyumluluk ifadelerini gerçek test sonuçlarına göre güncelle.
