# Cilipo Website

React + TypeScript + Vite ile geliştirilir.

- `src/main.tsx`: React sayfaları ve bileşenleri
- `src/styles/site.css`: Tasarım stilleri
- `assets/css/style.css`: Mevcut tasarım sistemi
- `public/favicon.ico`: Site simgesi
- `vite.config.ts`: Vite ayarları
- `scripts/create-routes.mjs`: GitHub Pages temiz URL çıktıları

```sh
npm install
npm run dev
npm run build
```

GitHub Actions, `dist/` çıktısını Pages'e dağıtır. TSX/TS kaynakları derleme sırasında tarayıcı uyumlu JS/CSS/HTML çıktısına dönüşür.
