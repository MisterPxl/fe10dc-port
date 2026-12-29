"""page7.py: review page like the Path of Radiance one -> site4/index.html"""
import json,os,base64,atk
D=json.load(open("t/D2.json")); F=[]; NEW={"v001"}
W={"SWORD":"Schwert","LANCE":"Lanze","AXE":"Axt","BOW":"Bogen","KNIFE":"Dolch","FIRE":"Feuerzauber","THUNDER":"Donnerzauber","WIND":"Windzauber","LIGHT":"Lichtzauber","WORM":"Dunkelzauber"}
for u in D:
    for v in u["v"]:
        i=v["i"]
        if atk.kind(i)!="attack" or not os.path.exists("site4/k/%s.mp4"%i): continue
        w="verwandelt" if atk.A[i][3]=="-" else next((b for a,b in W.items() if a in atk.item(i)),"")
        F.append([i,u["n"],v["j"]+(" · "+w if w else ""),json.load(open("out/x/%s.json"%i))["u"],int(i in NEW)])
html='''<!DOCTYPE html>
<html lang="de">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Angriffe auf der Karte wählen</title>
<meta name="claude:search" content="Radiant Dawn: Alle spielbaren Figuren stehen, laufen zum Gegner und greifen an, ungeschnitten. Oben die Kartenanimation, unten die Kampfanimation, mit Auswahl und Kommentar je Klasse.">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Alegreya+Sans:wght@400;500;700;800&display=swap">
<style>
:root{color-scheme:dark;--bg:#1d1420;--card:#2a1e2f;--ink:#f6eff4;--mute:#c6b4c3;--line:#5a4660;--gold:#ffb44d;--pick:#ff7fa5}
*{box-sizing:border-box;min-width:0}
body{margin:0;background:var(--bg);color:var(--ink);font:17px/1.45 "Alegreya Sans",system-ui,sans-serif;overflow-x:clip}
main{max-width:1240px;margin:0 auto;padding:18px 16px 60px}
h1{font-size:34px;line-height:1.05;margin:0 0 8px;font-weight:800}
h3{font-size:23px;line-height:1.2;margin:0;font-weight:800}
p{margin:0 0 10px;max-width:66ch}
.m{color:var(--mute)}
.g{display:grid;gap:34px;margin-top:14px}
video{display:block;width:calc(100% + 32px);margin-inline:-16px;background:#120c14;aspect-ratio:960/1080}
section{scroll-margin-top:64px}
.k{display:flex;justify-content:space-between;align-items:baseline;gap:10px;margin:10px 0 8px}
.k .m{text-align:right}
button{font:inherit;font-weight:700;color:inherit;background:var(--card);border:2px solid var(--line);border-radius:10px;min-height:46px;padding:8px 12px;cursor:pointer}
button.alt{border:2px dashed var(--pick)}
button[aria-pressed=true]{background:var(--pick);border-color:var(--pick);color:#1d1420}
button:focus-visible,textarea:focus-visible,input:focus-visible,video:focus-visible{outline:3px solid var(--ink);outline-offset:2px}
.w{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:8px;margin:8px 0}
.w button{line-height:1.15}
.u{width:100%;border-color:var(--gold)}
textarea,input{display:block;width:100%;margin-top:2px;font:inherit;color:inherit;background:#120c14;border:1px solid var(--line);border-radius:10px;padding:10px 12px}
textarea{min-height:64px}
.s{min-height:24px;font-size:15px;color:var(--mute);margin:4px 0 0}
.s.bad{color:#ffd0a0}
.bar{position:sticky;top:0;z-index:3;background:var(--bg);display:flex;gap:8px;align-items:center;justify-content:space-between;padding:8px 16px;margin:12px -16px 0;border-bottom:1px solid var(--line)}
.bar span{font-weight:700}
.bar div{display:flex;gap:8px}
.bar button{min-height:44px;padding:6px 14px}
[hidden]{display:none!important}
@media(min-width:800px){.g{grid-template-columns:repeat(2,minmax(0,1fr))}video{width:100%;margin:0;border-radius:8px}}
@media(min-width:1150px){.g{grid-template-columns:repeat(3,minmax(0,1fr))}}
</style>
</head>
<body>
<main>
<h1>Angriffe auf der Karte wählen</h1>
<p><strong>Letzte Änderung:</strong> Nur Micaiah (Light Sage) ist neu. Der Kragen liegt wieder flach und verdeckt das Gesicht nicht mehr. Er schließt jetzt seitlich zum Hals hin. Deine letzte Wahl ist gestrichelt umrandet. Tippe sie an, wenn es passt.</p>
<p>Jede Figur steht, läuft zum Gegner und greift an. Die Aufnahmen sind ungeschnitten, auch das Menü ist drin. So siehst du den Übergang vom Laufen zum Kämpfen.</p>
<p>In jedem Clip ist oben die Kartenanimation und unten die Kampfanimation, beide mit dem Kampfmodell. Beide Kämpfe beginnen gleichzeitig. Wähle, was du nehmen willst, und schreib dazu, was ich ändern soll.</p>
<label>Figur oder Klasse suchen<input id="q" type="search" autocomplete="off"></label>
<p style="margin-top:10px"><button id="a" aria-pressed="false">Auch die unveränderten Figuren zeigen</button></p>
<div class="bar"><span><span id="z" role="status"></span> bewertet</span><div><button id="t" aria-pressed="false">Zeitlupe</button><button id="n">Weiter</button></div></div>
<div class="g" id="f"></div>
<p class="m" id="leer" hidden style="margin-top:20px">Dazu gibt es keine Figur.</p>
<p class="m" style="margin-top:26px">Figuren, Waffen und Werte habe ich in einem Testspielstand gesetzt, deshalb passen Schaden und Stufe nicht zum echten Spiel. Die Laguz sind schon verwandelt. Die Reiher und Laura als Priest fehlen, weil sie nicht angreifen können. Die Videos haben keinen Ton.</p>
</main>
<script>
const F=/*F*/,B=/*B*/;
const $=i=>document.getElementById(i),W=[['karte','Karten&shy;animation'],['kampf','Kampf&shy;animation'],['keine','Keine passt']];
let fb={},dirty=new Set(),db=null,tried=false,timer,slow=false;
try{fb=JSON.parse(localStorage.rdkampf||'{}');dirty=new Set(JSON.parse(localStorage.rdkampfoffen||'[]'))}catch(e){}
const keep=()=>{try{localStorage.rdkampf=JSON.stringify(fb);localStorage.rdkampfoffen=JSON.stringify([...dirty])}catch(e){}};
$('f').innerHTML=F.map(([k,n,w,u])=>`<section data-id="${k}"><video src="k/${k}.mp4" data-p="data:image/jpeg;base64,${B[k]}" aria-label="${n}, ${w}, oben Kartenanimation, unten Kampfanimation" muted loop playsinline controls preload="none"></video><div class="k"><h3>${n}</h3><span class="m">${w}</span></div><button class="u" data-u="${u}">Übergang noch einmal</button><div class="w" role="group" aria-label="Wahl für ${n}, ${w}">${W.map(([v,t])=>`<button data-w="${v}" aria-pressed="false">${t}</button>`).join('')}</div><p class="m alt-t" hidden></p><label>Was soll ich ändern?<textarea maxlength="2000"></textarea></label><p class="s" role="status"></p></section>`).join('');
const sec=id=>document.querySelector(`[data-id="${id}"]`),neu=new Set(F.filter(f=>f[4]).map(f=>f[0])),wait=id=>neu.has(id)&&(fb[id]||{}).r!==6,open=id=>neu.has(id)?wait(id):!(fb[id]&&(fb[id].w||fb[id].t));
let all=false;
const count=()=>{const l=F.filter(a=>all||a[4]);$('z').textContent=l.filter(a=>!open(a[0])).length+' von '+l.length};
function draw(id){const e=sec(id),f=fb[id]||{};for(const b of e.querySelectorAll('[data-w]')){b.setAttribute('aria-pressed',!wait(id)&&f.w===b.dataset.w);b.classList.toggle('alt',wait(id)&&f.w===b.dataset.w)}const x=e.querySelector('textarea');if(document.activeElement!==x)x.value=wait(id)?'':f.t||'';const o=e.querySelector('.alt-t'),c=wait(id)?f.t:f.alt;o.hidden=!c;o.textContent=c?'Dein letzter Kommentar: '+c:''}
const say=(id,t,bad)=>{const e=sec(id).querySelector('.s');e.textContent=t;e.className='s'+(bad?' bad':'')};
const busy=new Set();
async function save(id){if(!db){say(id,tried?'Nur auf diesem Gerät gemerkt. Bitte die Seite neu öffnen.':'Verbinde …',tried);return}
 if(busy.has(id))return;busy.add(id);const j=JSON.stringify(fb[id]);let ok=false;
 try{await db.doc('kampf/'+id).set({w:null,t:'',...fb[id],at:new Date().toISOString()});ok=true}
 catch(e){say(id,'Speichern hat nicht geklappt. Deine Eingabe bleibt auf diesem Gerät.',true)}
 busy.delete(id);if(!ok)return;if(j===JSON.stringify(fb[id])){dirty.delete(id);keep();say(id,'Gespeichert')}else save(id)}
function change(id,o){const p=fb[id]||{};fb[id]=wait(id)?{w:p.w??null,t:'',alt:p.t||'',r:6,...o}:{...p,...o};dirty.add(id);keep();draw(id);count();say(id,'Speichere …')}
$('f').onclick=e=>{const b=e.target.closest('button');if(!b)return;const s=b.closest('section'),id=s.dataset.id;
 if(b.dataset.u){const v=s.querySelector('video'),go=()=>{v.currentTime=Math.max(0,+b.dataset.u-2.2);v.play().catch(()=>{})};if(v.readyState)go();else{v.addEventListener('loadedmetadata',go,{once:true});v.load()}s.scrollIntoView({block:'start'});return}
 change(id,{w:!wait(id)&&(fb[id]||{}).w===b.dataset.w?null:b.dataset.w});save(id)};
$('f').oninput=e=>{const id=e.target.closest('section').dataset.id;change(id,{t:e.target.value});clearTimeout(timer);timer=setTimeout(()=>{for(const d of [...dirty])save(d)},700)};
$('t').onclick=()=>{slow=!slow;$('t').setAttribute('aria-pressed',slow);document.querySelectorAll('video').forEach(v=>{v.defaultPlaybackRate=v.playbackRate=slow?.4:1})};
$('n').onclick=()=>{const top=70,a=F.map(x=>x[0]).filter(i=>open(i)&&!sec(i).hidden);if(!a.length)return;const b=a.find(i=>sec(i).getBoundingClientRect().top>top+5)||a[0];sec(b).scrollIntoView({block:'start'})};
const show=()=>{const q=$('q').value.trim().toLowerCase();let c=0;for(const [k,n,w,,x] of F){const h=!(all||x)||q&&!(n+' '+w).toLowerCase().includes(q);sec(k).hidden=!!h;if(!h)c++}$('leer').hidden=c>0;count()};
$('q').oninput=show;$('a').onclick=()=>{all=!all;$('a').setAttribute('aria-pressed',all);show()};
F.forEach(f=>draw(f[0]));show();
const vs=document.querySelectorAll('#f video'),po=new IntersectionObserver(es=>{for(const e of es)if(e.isIntersecting){e.target.poster=e.target.dataset.p;po.unobserve(e.target)}},{rootMargin:'1200px'});vs.forEach(v=>po.observe(v));
if(!matchMedia('(prefers-reduced-motion:reduce)').matches){const io=new IntersectionObserver(es=>{for(const e of es)e.isIntersecting?e.target.play().catch(()=>{}):e.target.pause()},{threshold:.6});vs.forEach(v=>{v.muted=true;io.observe(v)})}
(async()=>{try{db=await window.claude?.use?.('db')}catch(e){}tried=true;if(!db){for(const d of dirty)save(d);return}
 db.collection('kampf').onSnapshot(q=>{for(const d of q.docs){if(dirty.has(d.id)||!sec(d.id))continue;const x=d.data();fb[d.id]={w:x.w??null,t:x.t||'',...(x.r?{r:x.r,alt:x.alt||''}:{})};draw(d.id)}count();keep()},()=>{});
 for(const d of [...dirty])save(d)})();
</script>
</body>
</html>
'''
open("site4/index.html","w").write(html.replace("/*F*/",json.dumps(F,ensure_ascii=False)).replace("/*B*/",json.dumps({f[0]:base64.b64encode(open("t/pp/%s.jpg"%f[0],"rb").read()).decode() for f in F})))
print(len(F),"forms")
