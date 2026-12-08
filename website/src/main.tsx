import React,{useEffect,useState}from'react';import{createRoot}from'react-dom/client';import'./styles/site.css';import'../assets/css/style.css';
const base='/Cilipo/',paths={about:base+'pages/about/',download:base+'pages/download/',privacy:base+'pages/privacy/',terms:base+'pages/terms/'};
const data={about:['PROJE HAKKINDA','Basit bir pano yardımcısı.','Cilipo, Windows masaüstünde metin pano geçmişini saklamak ve yeniden kullanmak için geliştirilen hafif bir yardımcı uygulama.'],download:['İNDİRME MERKEZİ','Cilipo’yu indir.','Cilipo’nun en son sürümünü resmî GitHub Releases sayfasından edin.'],privacy:['YASAL · GİZLİLİK','Gizlilik bildirimi.','Cilipo web sitesi ve masaüstü uygulaması hakkında gizlilik bilgileri.'],terms:['YASAL · KULLANIM KOŞULLARI','Kullanım koşulları.','Cilipo web sitesi ve masaüstü yazılımının kullanımına ilişkin temel koşullar.']};
const features=[{icon:'▤',tag:'01 / HISTORY',title:'Geçmişin hep yanında.',desc:'Kopyaladığın metinler tek bir düzenli listede. Aradığını yeniden bulmak için geçmişin içinde kaybolma.',detail:'Cilipo, metin panonu düzenli tutmaya odaklanır. Son kopyaladığın içeriklere geri dön ve iş akışını bölmeden devam et.',tone:'blue'},{icon:'⌘',tag:'02 / SHORTCUT',title:'Tek dokunuşla aç.',desc:'Kendi klavye kısayolunu belirle. Küçük geçmiş penceresi anında karşında.',detail:'Klavye kısayolunu kendi kullanımına göre ayarla. Pano geçmişini masaüstünün üzerinde küçük bir pencerede görüntüle.',tone:'violet'},{icon:'↻',tag:'03 / PERSISTENCE',title:'Kapat, geri dön, devam et.',desc:'Metin geçmişin uygulama kapansa da yerel olarak saklanmak üzere tasarlandı.',detail:'İlk sürümde metin kayıtları yerel depolamaya odaklanır. Bulut hesabı veya karmaşık bir kurulum gerektirmez.',tone:'cyan'},{icon:'◈',tag:'04 / LIGHTWEIGHT',title:'Sade. Hafif. Yerinde.',desc:'Gereksiz paneller yok. Yalnızca gerçekten ihtiyaç duyduğun pano araçları.',detail:'Cilipo, eski ve yeni Windows bilgisayarlarını hedefleyen küçük bir masaüstü yardımcı programı olarak tasarlanır.',tone:'pink'}];
function GlassDefs(){return <svg className="svg-filters" aria-hidden="true"><defs><filter id="glass-edge" x="-30%" y="-30%" width="160%" height="160%"><feTurbulence type="fractalNoise" baseFrequency=".018 .055" numOctaves="2" seed="8" result="noise"/><feDisplacementMap in="SourceGraphic" in2="noise" scale="3" xChannelSelector="R" yChannelSelector="G" result="warp"/><feGaussianBlur in="warp" stdDeviation=".25"/></filter><filter id="soft-glow" x="-100%" y="-100%" width="300%" height="300%"><feGaussianBlur stdDeviation="18"/></filter></defs></svg>}
function Header(){return <><div className="topline"><span><i className="status-dot"/> CILIPO 1.0 <span className="top-separator">/</span> WINDOWS İÇİN HAFİF PANO GEÇMİŞİ</span><a href={paths.download}>Sürümü keşfet <span>↗</span></a></div><header className="site-header"><a className="brand" href={base}><span className="brand-icon"><img src={base+'favicon.ico'} width="30" height="30" alt=""/></span><span>Cilipo<span className="brand-period">.</span></span></a><button className="nav-toggle" aria-label="Menüyü aç"><span/><span/></button><nav className="navigation"><a href={base+'#features'}>Özellikler</a><a href={base+'#experience'}>Deneyim</a><a href={base+'#compatibility'}>Uyumluluk</a><a href={base+'#faq'}>SSS</a><a href={paths.about}>Hakkında</a><a className="nav-cta" href={paths.download}>İndir <span>↗</span></a></nav></header></>}
function Footer(){return <footer className="footer"><div className="footer-main"><div className="footer-brand"><a className="brand" href={base}>Cilipo<span className="brand-period">.</span></a><p>Kopyaladıkların kaybolmasın.<br/>Basit bir pano geçmişi yardımcısı.</p></div><div className="footer-col"><b>KEŞFET</b><a href={paths.about}>Hakkında</a><a href={paths.download}>İndir</a><a href="https://github.com/muratdemir14/Cilipo">GitHub</a></div><div className="footer-col"><b>BİLGİ</b><a href={paths.privacy}>Gizlilik</a><a href={paths.terms}>Kullanım koşulları</a></div></div><div className="footer-bottom"><span>© {new Date().getFullYear()} CILIPO PROJECT</span><span>MADE FOR A BETTER DESKTOP.</span></div></footer>}
function FeatureCard({item,index}:{item:typeof features[number],index:number}){return <div className={"feature-card tone-"+item.tone} style={{'--card-index':index}as React.CSSProperties} tabIndex={0} onMouseMove={e=>{const r=e.currentTarget.getBoundingClientRect();e.currentTarget.style.setProperty('--mx',((e.clientX-r.left)/r.width*100)+'%');e.currentTarget.style.setProperty('--my',((e.clientY-r.top)/r.height*100)+'%')}}><span className="card-glare"/><span className="card-head"><span className="card-icon">{item.icon}</span><span className="card-tag">{item.tag}</span></span><span className="card-copy"><strong>{item.title}</strong><span className="card-description">{item.desc}</span></span><span className="card-foot"><span>AYRINTILARI KEŞFET</span><span className="card-arrow">↗</span></span></div>}
function Home(){const[active,setActive]=useState<number|null>(null);useEffect(()=>{const close=(e:KeyboardEvent)=>{if(e.key==='Escape')setActive(null)};window.addEventListener('keydown',close);return()=>window.removeEventListener('keydown',close)},[]);return <><GlassDefs/><div className="ambient ambient-one"/><div className="ambient ambient-two"/><div className="ambient ambient-three"/><Header/><main id="top"><section className="hero"><div className="hero-grid-lines"/><div className="hero-inner"><div className="hero-copy"><div className="eyebrow"><span className="eyebrow-line"/> A MORE FLUID DESKTOP</div><h1>Kopyaladığın<br/>her şey <span className="gradient-word">elinin altında.</span></h1><p className="hero-description">Bir metni kopyaladın. Ardından bir tane daha. Öncekini kaybetme. Cilipo, metin pano geçmişini tek bir küçük ve kullanışlı pencerede toplar.</p><div className="hero-actions"><a className="button button-main" href={paths.download}>Ücretsiz indir <span>↘</span></a><a className="button button-subtle" href="#features">Keşfet <span>↗</span></a></div><div className="hero-proof"><span>✳</span> 32-bit Windows <i/> Hafif masaüstü aracı <i/> Ücretsiz</div></div><div className="hero-stage"><div className="orbit orbit-a"/><div className="orbit orbit-b"/><div className="stage-glow"/><div className="glass-chip chip-top"><span className="chip-light"/> QUICK ACCESS <b>⌘</b></div><div className="glass-chip chip-bottom"><span>↻</span> LOCAL HISTORY <b>●</b></div><div className="mock-window"><div className="mock-reflection"/><div className="mock-title"><span><i className="window-dot"/><i className="window-dot"/><i className="window-dot"/></span><b>Cilipo <em>/</em> Pano geçmişi</b><span className="window-controls">−　□　×</span></div><div className="mock-toolbar"><b>Son kopyalananlar</b><span className="mock-search">⌕　Ara...</span></div><div className="mock-body">{[['Proje toplantısı notları','Az önce','▤'],['https://example.com/docs','1 dk önce','↗'],['Alışveriş listesi','3 dk önce','☷'],['Bir metin parçası','5 dk önce','⌘']].map((x,i)=><div className="clip-row" key={x[0]}><span className="clip-symbol">{x[2]}</span><span className="clip-text"><b>{x[0]}</b><small>Metin içeriği · {x[1]}</small></span><span className="clip-time">{x[1]}</span></div>)}</div><div className="mock-status"><span><i/> GEÇMİŞ AKTİF</span><span>4 KAYIT</span></div></div><div className="stage-caption">A LITTLE WINDOW. A LOT LESS FRICTION.</div></div></div><div className="hero-bottom"><span>SCROLL TO EXPLORE</span><span className="scroll-line"/><span>01 — 04</span></div></section><div className="ticker"><div className="ticker-track">{Array.from({length:2},(_,i)=><span key={i}>METİN ODAKLI <b>✳</b> HIZLI ERİŞİM <b>✳</b> SADE TASARIM <b>✳</b> WINDOWS <b>✳</b> YEREL KAYIT <b>✳</b> </span>)}</div></div><section className="section features-section" id="features"><div className="section-wrap"><div className="section-heading"><div><div className="eyebrow"><span className="eyebrow-line"/> THE LITTLE THINGS</div><h2>İhtiyacın olan her şey.<br/><span className="gradient-word">Fazlası değil.</span></h2></div><p>Her kart bir özelliğe açılır. Üzerine gel, ışığın yüzeyde hareketini izle. Tıklayarak ayrıntıyı keşfet.</p></div><div className="feature-grid">{features.map((item,i)=><div className="feature-tile-wrap" key={item.tag} onMouseEnter={()=>setActive(i)} onMouseLeave={()=>setActive(null)}><FeatureCard item={item} index={i}/>{active===i&&<section className={"feature-hover-panel tone-"+item.tone} role="status"><div className="detail-top"><span>CILIPO / FEATURE {String(i+1).padStart(2,'0')}</span><span>HOVER PREVIEW</span></div><div className="detail-icon">{item.icon}</div><div className="eyebrow">{item.tag}</div><h3>{item.title}</h3><p>{item.detail}</p></section>}</div>)}</div></div></section><section className="experience-section" id="experience"><div className="section-wrap experience-layout"><div className="experience-copy"><div className="eyebrow"><span className="eyebrow-line"/> A NATURAL FLOW</div><h2>Kopyala.<br/>Devam et.<br/><span className="gradient-word">Geri dön.</span></h2><p>Alışkanlıklarını değiştirmeden geçmişine eriş. Üç küçük adım, daha akıcı bir masaüstü.</p><a className="text-link" href={paths.download}>Cilipo’yu keşfet <span>↗</span></a></div><div className="steps-visual">{[['01','↓','İndir','Kurulumu tamamla.'],['02','▤','Kopyala','Metinlerini normal şekilde kopyala.'],['03','⌨','Geri çağır','Kısayolunla geçmişini aç.']].map((x,i)=><article className="step-card" key={x[0]}><span className="step-no">{x[0]}</span><div className="step-symbol">{x[1]}</div><div><h3>{x[2]}</h3><p>{x[3]}</p></div><span className="step-trail">{i===2?'↗':'↓'}</span></article>)}</div></div></section><section className="compat-section section-wrap" id="compatibility"><div className="compat-copy"><div className="eyebrow"><span className="eyebrow-line"/> OLD MEETS NEW</div><h2>Eskiden yeniye.<br/><span className="gradient-word">Windows.</span></h2><p>32-bit Windows sürümleri hedeflenir. Her sürüm için uyumluluk testleri ayrıca doğrulanmalıdır.</p></div><div className="os-card"><div className="os-card-head"><span>HEDEFLENEN PLATFORMLAR</span><span>32-BIT / X86</span></div>{['Windows 2000','Windows XP','Windows Vista / 7','Windows 8 / 8.1','Windows 10 / 11'].map((x,i)=><div className="os-entry" key={x}><span className="os-symbol">⊞</span><b>{x}</b><span className="os-state">TEST GEREKLİ</span><span className="os-index">0{i+1}</span></div>)}</div></section><section className="faq-section" id="faq"><div className="section-wrap faq-layout"><div className="faq-intro"><div className="eyebrow"><span className="eyebrow-line"/> GOOD TO KNOW</div><h2>Aklındaki<br/><span className="gradient-word">sorular.</span></h2></div><div className="faq-list">{[['Cilipo ücretsiz mi?','Evet, GitHub Releases üzerinden ücretsiz sunulur.'],['Hangi içerikleri saklar?','İlk sürüm metin pano geçmişine odaklanır.'],['Windows XP’de çalışır mı?','32-bit XP uyumluluğu hedeflenmiştir; test edilmelidir.'],['Geçmiş kayıtlarım nerede tutulur?','Uygulama metin geçmişini yerel olarak saklamak üzere tasarlanmıştır.']].map(x=><details key={x[0]}><summary>{x[0]} <span>＋</span></summary><p>{x[1]}</p></details>)}</div></div></section><section className="closing-section"><div className="closing-glow"/><div className="closing-content"><div className="eyebrow"><span className="eyebrow-line"/> YOUR CLIPBOARD, REIMAGINED</div><h2>Bir sonraki kopyanı<br/><span className="gradient-word">kaybetme.</span></h2><a className="button button-main" href={paths.download}>Cilipo’yu indir <span>↘</span></a></div></section></main><Footer/></>}
function Inner({kind}:{kind:keyof typeof data}) {
  const [tag,title,desc] = data[kind];
  return (
    <>
      <GlassDefs />
      <div className="ambient ambient-one" />
      <Header />
      <main className="inner-page">
        <div className="inner-wrap">
          <div className="breadcrumb"><a href={base}>CILIPO</a> / {tag}</div>
          <section className="inner-hero">
            <div className="eyebrow"><span className="eyebrow-line" />{tag}</div>
            <h1>{title}</h1>
            <p>{desc}</p>
          </section>
          <section className="inner-content">
            {kind === 'about' ? (
              <>
                <h2>Odak noktası</h2>
                <p>Cilipo, panoya kopyaladığın metinleri daha sonra yeniden bulabilmeni kolaylaştırmak için tasarlanmıştır.</p>
                <ul>
                  <li>Metin pano geçmişine odaklanır.</li>
                  <li>Klavye kısayoluyla hızlı erişim hedefler.</li>
                  <li>Geçmiş kayıtlarını yerel bilgisayarda tutmak üzere tasarlanır.</li>
                  <li>32-bit Windows sistemlerini hedefler.</li>
                </ul>
                <h2>Geliştirme ve katkı</h2>
                <p>Kaynak kodu ve hata bildirimleri GitHub üzerinde yayımlanır.</p>
                <a href="https://github.com/muratdemir14/Cilipo">GitHub deposu ↗</a>
              </>
            ) : kind === 'download' ? (
              <>
                <div className="download-panel">
                  <div className="eyebrow">SON SÜRÜM</div>
                  <h2>Cilipo v1.0.0</h2>
                  <p>Windows için 32-bit masaüstü uygulaması.</p>
                  <div className="download-meta"><span>WINDOWS</span><span>X86 · 32-BIT</span><span>ÜCRETSİZ</span></div>
                  <a className="button button-main" href="https://github.com/muratdemir14/Cilipo/releases/latest/download/Cilipo.exe">Cilipo.exe indir ↓</a>
                </div>
                <h2>Uyumluluk</h2>
                <p>Windows 2000 ve XP dahil eski sürümlerde çalışma durumu ayrıca test edilmelidir.</p>
                <a href="https://github.com/muratdemir14/Cilipo/releases">Tüm sürümleri görüntüle ↗</a>
              </>
            ) : kind === 'privacy' ? (
              <>
                <p><strong>Son güncelleme: 8 Aralık 2026</strong></p>
                <h2>Web sitesi</h2>
                <p>Bu statik web sitesi kendi başına hesap veya analiz sistemi sunmaz. GitHub Pages'in barındırma uygulamaları geçerli olabilir.</p>
                <h2>Masaüstü uygulaması</h2>
                <p>Cilipo pano geçmişi kapsamında kopyalanan metinleri cihazda saklayabilir. Pano içerikleri hassas bilgiler içerebilir.</p>
                <h2>Verilerin aktarılması</h2>
                <p>Bu sürüm için bulut eşitleme özelliği vaat edilmez. Gerçek veri işleme davranışı kullanılan sürümün kaynak koduyla değerlendirilmelidir.</p>
                <h2>İletişim</h2>
                <a href="https://github.com/muratdemir14/Cilipo/issues">GitHub Issues</a>
              </>
            ) : (
              <>
                <p><strong>Son güncelleme: 8 Aralık 2026</strong></p>
                <h2>Yazılımın sunulması</h2>
                <p>Cilipo mevcut hâliyle sunulur. Her bilgisayarda ve Windows sürümünde kesintisiz çalışacağı garanti edilmez.</p>
                <h2>Kullanım sorumluluğu</h2>
                <p>Pano geçmişi hassas metinler içerebilir. Uygulamayı yürürlükteki mevzuata uygun kullanmalısın.</p>
                <h2>Güncellemeler</h2>
                <p>Yazılım ve koşullar zaman içinde değiştirilebilir.</p>
                <h2>Açık kaynak</h2>
                <p>Kaynak kodu ve lisans bilgileri <a href="https://github.com/muratdemir14/Cilipo">GitHub deposunda</a> yayımlanır.</p>
              </>
            )}
          </section>
        </div>
      </main>
      <Footer />
    </>
  );
}
function IntroSplash(){return <div className="intro-splash" aria-hidden="true"><div className="intro-splash-glow"/><div className="intro-brand"><span className="intro-logo"><img src={base+'favicon.ico'} width="54" height="54" alt=""/></span><span className="intro-wordmark">Cilipo<span>.</span></span></div><div className="intro-caption">A MORE FLUID DESKTOP</div></div>}
function App(){useEffect(()=>{const nav=document.querySelector('.navigation'),toggle=document.querySelector('.nav-toggle');const click=()=>nav?.classList.toggle('open');toggle?.addEventListener('click',click);const reveal=document.querySelectorAll('.feature-card,.step-card,.os-card,.faq-list details');if('IntersectionObserver'in window&&!window.matchMedia('(prefers-reduced-motion: reduce)').matches){const io=new IntersectionObserver(es=>es.forEach(e=>{if(e.isIntersecting){e.target.classList.add('in-view');io.unobserve(e.target)}}),{threshold:.12});reveal.forEach(n=>io.observe(n));return()=>{io.disconnect();toggle?.removeEventListener('click',click)}}reveal.forEach(n=>n.classList.add('in-view'));return()=>toggle?.removeEventListener('click',click)},[]);const path=location.pathname.replace(/\/$/,'');const key=(Object.keys(paths)as Array<keyof typeof paths>).find(k=>paths[k].replace(/\/$/,'')===path);return <><IntroSplash/>{key?<Inner kind={key}/>:<Home/>}</>}createRoot(document.getElementById('root')!).render(<App/>);