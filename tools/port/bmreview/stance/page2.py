"""page2.py: builds page.src.html (layout after the Path of Radiance model page of the same owner)"""
import re
CSS=r''':root{color-scheme:dark;--bg:#1d1420;--card:#2a1e2f;--deep:#120c14;--ink:#f6eff4;--mute:#bba9b8;--line:#46354c;--c1:#8cc8ff;--c2:#ffb44d;--c3:#ff7fa5}
*{box-sizing:border-box;min-width:0}
html{scroll-padding-top:12px}
body{margin:0;background:var(--bg);color:var(--ink);font:17px/1.45 "Alegreya Sans",system-ui,sans-serif;overflow-x:clip}
button,textarea,input{font:inherit;color:inherit}
button{cursor:pointer;min-height:44px;border-radius:10px;border:1px solid var(--line);background:var(--card);padding:0 14px}
button:disabled{opacity:.45;cursor:default}
button:focus-visible,textarea:focus-visible,input:focus-visible{outline:3px solid var(--ink);outline-offset:2px}
main{max-width:1240px;margin:0 auto;padding:18px 16px 60px}
h1{font-size:34px;line-height:1.05;margin:0 0 6px;font-weight:800}
h2{font-size:23px;line-height:1.15;margin:26px 0 4px;font-weight:800}
p{margin:0 0 10px;max-width:68ch}
.mute{color:var(--mute)}
ol.three{list-style:none;padding:0;margin:14px 0;display:grid;gap:8px}
ol.three li{display:grid;grid-template-columns:36px minmax(0,1fr);gap:12px;align-items:start}
.nr{display:inline-grid;place-items:center;width:32px;height:32px;border-radius:8px;font-weight:800;color:#1d1420;flex:none}
.n1{background:var(--c1)}.n2{background:var(--c2)}.n3{background:var(--c3)}
.go{background:var(--ink);color:var(--bg);font-weight:700;border-color:var(--ink);width:100%;max-width:420px;min-height:52px;font-size:19px}
.f{display:flex;gap:8px;margin:18px 0 6px;flex-wrap:wrap}
.f button[aria-pressed=true],#slow[aria-pressed=true]{background:var(--ink);color:var(--bg)}
.f input{flex:1 1 180px;min-height:44px;border:1px solid var(--line);border-radius:10px;background:var(--deep);padding:0 12px}
.units{display:grid;grid-template-columns:repeat(auto-fill,minmax(300px,1fr));column-gap:28px}
.u{border-top:1px solid var(--line);padding:10px 0}
.u b{font-size:19px;display:flex;align-items:center;gap:10px;margin-bottom:6px}
.u b i{width:44px;height:48px;border-radius:8px;background:var(--card) url(thumbs.webp);background-size:900% 800%;flex:none}
.u button{display:flex;width:100%;align-items:center;gap:10px;text-align:left;margin-bottom:6px;padding:6px 10px}
.u button .k{flex:1;line-height:1.2}
.u .nr{width:26px;height:26px;border-radius:6px;font-size:15px}
.set{display:flex;gap:3px}
.pl{font-weight:700;margin:14px 0 0}
.nr.leer{background:none;border:2px dashed var(--line)}
.c{font-size:14px;color:var(--mute)}
.nav{display:flex;gap:8px;align-items:center;margin-bottom:14px}
.nav button:first-child{margin-right:auto}
.note{background:var(--card);border-radius:10px;padding:10px 14px;margin:10px 0}
.note p{margin:0 0 4px;max-width:none}
.row{margin:10px 0 0}
.lab{display:flex;align-items:center;gap:10px;font-weight:700;margin-bottom:5px}
.strip{overflow-x:auto;margin-inline:-16px;background:var(--deep)}
.crop{width:266vw;overflow:hidden;cursor:zoom-in}
.crop img{display:block;width:100%;height:auto}
.films{display:grid;gap:16px;margin-top:10px}
.film{max-width:560px}
.film video{display:block;width:100%;background:var(--deep)}
.film video:first-of-type{border-radius:8px 8px 0 0;aspect-ratio:892/480}
.film video:last-of-type{border-radius:0 0 8px 8px;aspect-ratio:892/480;margin-top:2px}
.film video.solo{width:50%;aspect-ratio:446/480}
.pick{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:8px;margin:10px 0;max-width:620px}
.pick button{min-height:58px;padding:6px;line-height:1.15;font-weight:700;border-width:2px}
.pick button[data-c="1"]{border-color:var(--c1)}.pick button[data-c="2"]{border-color:var(--c2)}.pick button[data-c="3"]{border-color:var(--c3)}
.pick button[aria-pressed=true]{color:#1d1420}
.pick button[data-c="1"][aria-pressed=true]{background:var(--c1)}.pick button[data-c="2"][aria-pressed=true]{background:var(--c2)}.pick button[data-c="3"][aria-pressed=true]{background:var(--c3)}
textarea{display:block;width:100%;min-height:88px;background:var(--deep);border:1px solid var(--line);border-radius:10px;padding:10px 12px;resize:vertical}
.state{min-height:24px;font-size:15px;color:var(--mute);margin:6px 0 12px}
.state.bad{color:#ffd0a0}
#zoom{position:fixed;inset:0;background:#000;z-index:9;overflow:auto}
#zi{min-height:100%;display:flex;align-items:center}
#zoom .crop{flex:none;width:min(760vw,2160px);cursor:auto}
#zoom button{position:fixed;right:12px;top:12px;background:#fff;color:#000;font-weight:700}
[hidden]{display:none!important}
@media(min-width:760px){
 .strip{margin-inline:0;border-radius:8px}.crop{width:max(100%,1500px)}
 ol.three{grid-template-columns:repeat(3,minmax(0,1fr));gap:20px}
 .films{grid-template-columns:repeat(3,minmax(0,1fr))}
}'''
HTML=r'''<main>
<div id="start">
<h1>Kartenmodelle wählen</h1>
<p id="sum" class="mute">Lade …</p>
<ol class="three">
<li><span class="nr n1">1</span><span><b>Original</b><br>So sieht das Spiel ohne Mods aus.</span></li>
<li><span class="nr n2">2</span><span><b>Kampfmodell, Kartenbewegung</b><br>Unser jetziger Mod: das Modell aus dem Kampf, es bewegt sich wie das Original auf der Karte.</span></li>
<li><span class="nr n3">3</span><span><b>Kampfmodell, Kampfanimation</b><br>Neu: Es steht wie im Kampf und läuft wie im Kampf, wo es so einen Lauf gibt.</span></li>
</ol>
<p>Bei jeder Form wählst du getrennt, aus welcher Variante das Stehen mit Waffe, das Stehen ohne Waffe und das Laufen kommen.</p>
<p>Im Original rutschen die Füße beim Laufen über den Boden. Das ist bei 1 und 2 so. Bei 3 ist der Kampflauf so beschleunigt, dass die Füße besser zum Boden passen. Bei einigen Magiern steht der Umhang in 3 weit ab, das ist ihre echte Kampfhaltung. Der grüne Kristall am Bildrand ist nur der Kartenzeiger.</p>
<button class="go" id="go">Zur ersten offenen Form</button>
<div class="f" id="f"><button data-f="all" aria-pressed="true">Alle</button><button data-f="open" aria-pressed="false">Offen</button><button data-f="done" aria-pressed="false">Fertig</button><input id="q" type="search" placeholder="Name oder Klasse suchen" aria-label="Name oder Klasse suchen"></div>
<div class="units" id="units"></div>
</div>
<div id="one" hidden>
<div class="nav"><button id="back">Übersicht</button><button id="prev">Zurück</button><button id="next">Weiter</button></div>
<h1 id="name"></h1>
<p id="klass" class="mute"></p>
<div class="note" id="note"></div>
<h2>Stehen aus 8 Richtungen</h2>
<p class="mute" id="rows"></p>
<div id="strips"></div>
<h2>Laufen und Stehen</h2>
<p class="mute" id="vtxt"></p>
<button id="slow" aria-pressed="false">Halbes Tempo</button>
<p class="mute" id="load" role="status"></p>
<div class="films" id="vids"></div>
<h2>Deine Wahl</h2>
<p class="mute">Stell dir die Figur zusammen. Die Zahlen sind die drei Varianten von oben.</p>
<div id="pick"></div>
<div class="note" id="mix" hidden><p>Variante 1 ist ein anderes Modell als 2 und 3. So gemischt würde die Figur im Spiel sichtbar das Modell wechseln. Mit Variante 2 bleibt es das Kampfmodell und bewegt sich trotzdem wie im Original.</p></div>
<label for="txt">Kommentar</label>
<textarea id="txt" maxlength="2000" placeholder="Was dir sonst noch auffällt"></textarea>
<div class="state" id="state" role="status"></div>
<button class="go" id="next2">Weiter</button>
</div>
</main>
<div id="zoom" hidden><button id="zx">Schließen</button><div id="zi"></div></div>'''
JS=r'''
const D=/*DATA*/;
const $=i=>document.getElementById(i), T=['','Original','Kampfmodell, Kartenbewegung','Kampfmodell, Kampfanimation'];
const all=D.flatMap(u=>u.v.map(v=>(v.u=u.n,v)));
let fb={},db=null,cur=null,filt='all',timer=0,dirty=new Set(),ready=false,tried=false,slow=false,listY=0;
try{fb=JSON.parse(localStorage.getItem('rdwahl')||'{}');dirty=new Set(JSON.parse(localStorage.getItem('rdoffen')||'[]'))}catch(e){}
const keep=()=>{try{localStorage.setItem('rdwahl',JSON.stringify(fb));localStorage.setItem('rdoffen',JSON.stringify([...dirty]))}catch(e){}};
// a, b, r: variant 1..3 for standing armed, standing unarmed, walking (0 = open); t: comment
const L={a:'Stehen mit Waffe',b:'Stehen ohne Waffe',r:'Laufen'};
const norm=x=>({a:+x.a||0,b:+x.b||0,r:+x.r||0,t:String(x.t||'')});
const parts=v=>v.w?['a','b','r']:['b','r'], g=(v,k)=>(fb[v.i]||{})[k]||0, done=v=>parts(v).every(k=>g(v,k));
const label=(v,k)=>k=='b'&&!v.w?'Stehen':L[k];
function list(){
  const n=all.filter(done).length, h=all.filter(v=>!done(v)&&parts(v).some(k=>g(v,k))).length, q=$('q').value.trim().toLowerCase();
  $('sum').textContent=`${n} von ${all.length} Formen fertig`+(h?`, ${h} angefangen`:'');
  $('go').textContent=n==all.length?'Alles fertig, von vorn ansehen':'Zur ersten offenen Form';
  $('units').innerHTML=D.map((u,x)=>{const vs=u.v.filter(v=>(filt=='all'||(filt=='open')==!done(v))&&(!q||(u.n+' '+v.j).toLowerCase().includes(q)));
    return vs.length?`<div class="u"><b><i style="background-position:${x%9*12.5}% ${(x/9|0)*100/7}%"></i>${u.n}</b>${vs.map(v=>`<button data-id="${v.i}"><span class="set">${parts(v).map(k=>`<span class="nr ${g(v,k)?'n'+g(v,k):'leer'}" title="${label(v,k)}">${g(v,k)||''}</span>`).join('')}</span><span class="k">${v.j}</span>${(fb[v.i]||{}).t?'<span class="c">Kommentar</span>':''}</button>`).join('')}</div>`:''}).join('')||'<p class="mute">Hier ist nichts.</p>';
}
const H=v=>297*(v.w?2:1);
const crop=(v,x)=>`<div class="crop" data-x="${x}" style="aspect-ratio:2160/${H(v)}"><img src="p/${v.i}.webp" width="2160" height="${H(v)*3}" style="transform:translateY(${-(x-1)*100/3}%)" alt="${v.u}, ${v.j}: ${T[x]} aus acht Richtungen"></div>`;
function picks(){
  const p=parts(cur), all3=x=>p.every(k=>g(cur,k)==x), N=['','Original','Karten\u00adbewegung','Kampf\u00adanimation'];
  if($('pick').dataset.id!=cur.i){$('pick').dataset.id=cur.i;
    $('pick').innerHTML=[...p,'*'].map(k=>{const t=k=='*'?'Oder alles aus einer Variante':label(cur,k);return `<p class="pl">${t}</p><div class="pick" role="group" aria-label="${t}">${[1,2,3].map(x=>`<button data-k="${k}" data-c="${x}">${x}<br>${N[x]}</button>`).join('')}</div>`}).join('')}
  for(const b of $('pick').querySelectorAll('button')){const x=+b.dataset.c,k=b.dataset.k;b.setAttribute('aria-pressed',k=='*'?all3(x):g(cur,k)==x)}
  const u=p.map(k=>g(cur,k));$('mix').hidden=!(u.includes(1)&&(u.includes(2)||u.includes(3)));
}
/* videos: one file per form with the six films one after the other (sizes in v.z), loaded when the form is opened */
let urls=[];
const seen=new IntersectionObserver(es=>{for(const e of es){const m=e.target;if(e.isIntersecting&&!m.dataset.stop){m.playbackRate=m.defaultPlaybackRate=slow?.5:1;m.play().catch(()=>{})}else m.pause()}},{rootMargin:'150px'});
function clearFilms(){seen.disconnect();$('vids').innerHTML='';urls.forEach(u=>URL.revokeObjectURL(u));urls=[]}
async function films(v){
  clearFilms();$('load').textContent='Videos werden geladen …';
  try{
    const r=await fetch('d/'+v.i+'.mp4');if(!r.ok)throw Error('Fehler '+r.status);
    const j=await r.arrayBuffer();if(cur!==v)return;
    if(j.byteLength!=v.z.reduce((a,b)=>a+b))throw Error('unvollständig');let at=0;
    const src=n=>{const o=URL.createObjectURL(new Blob([j.slice(at,at+=v.z[n])],{type:'video/mp4'}));urls.push(o);return o};
    $('load').textContent='';
    $('vids').innerHTML=[1,2,3].map(x=>`<div class="film"><div class="lab"><span class="nr n${x}">${x}</span>${T[x]}</div><video src="${src(x*2-2)}" muted loop playsinline aria-label="${T[x]}: Laufen"></video><video src="${src(x*2-1)}" class="${v.w?'':'solo'}" muted loop playsinline aria-label="${T[x]}: Stehen"></video></div>`).join('');
    for(const m of $('vids').querySelectorAll('video')){m.muted=true;seen.observe(m)}
  }catch(e){if(cur===v){$('load').textContent='Die Videos konnten nicht geladen werden ('+(e?.message||e)+'). ';const b=document.createElement('button');b.textContent='Noch einmal';b.onclick=()=>films(v);$('load').append(b)}}
}
function show(){
  const v=all.find(x=>'#'+x.i==location.hash);
  if(cur&&v===cur)return;
  cur=v||null; $('start').hidden=!!v; $('one').hidden=!v; $('zoom').hidden=true;
  if(!v){clearFilms();$('strips').innerHTML='';list();scrollTo(0,listY);return}
  const i=all.indexOf(v);
  $('name').textContent=v.u; $('klass').textContent=`${v.j} (${i+1} von ${all.length})`;
  $('note').innerHTML=v.t.map(t=>`<p>${t}</p>`).join('');
  $('rows').textContent=(v.w?'Obere Reihe mit Waffe, untere Reihe ohne Waffe. ':'Diese Form trägt keine Waffe, deshalb gibt es nur eine Reihe. ')+'Seitlich wischen, alle drei Varianten drehen sich mit. Antippen macht groß.';
  $('vtxt').textContent='Je Variante: oben läuft die Figur, links von der Seite, rechts von vorn. Darunter steht sie'+(v.w?', links mit und rechts ohne Waffe.':'.')+' Antippen hält das Video an.';
  $('strips').innerHTML=[1,2,3].map(x=>`<div class="row"><div class="lab"><span class="nr n${x}">${x}</span>${T[x]}</div><div class="strip">${crop(v,x)}</div></div>`).join('');
  $('txt').value=(fb[v.i]||{}).t||''; $('state').textContent=''; picks();
  $('prev').disabled=!i; $('next').textContent=i+1<all.length?'Weiter':'Fertig'; $('next2').textContent=$('next').textContent;
  scrollTo(0,0); films(v).then(()=>{if(cur===v&&all[i+1])new Image().src='p/'+all[i+1].i+'.webp'});
}
const step=d=>{const n=all[all.indexOf(cur)+d];location.hash=n?n.i:'uebersicht'};
function say(t,bad){$('state').textContent=t;$('state').className='state'+(bad?' bad':'')}
const busy=new Set();
async function save(id){
  if(!db){if(cur&&cur.i==id)say(tried?'Nur auf diesem Gerät gemerkt. Sobald die Verbindung steht, wird es gespeichert.':'Verbinde …',tried);return}
  if(busy.has(id))return; busy.add(id);
  const sent=JSON.stringify(fb[id]), v=all.find(v=>v.i==id);
  try{await db.doc('choices/'+id).set({...fb[id],name:v?.u||'',form:v?.j||'',key:v?.k||'',at:new Date().toISOString()});
    if(JSON.stringify(fb[id])==sent){dirty.delete(id);keep();if(cur&&cur.i==id)say('Gespeichert')}}
  catch(e){if(cur&&cur.i==id)say('Speichern hat nicht geklappt ('+(e?.message||e)+'). Deine Eingabe bleibt auf diesem Gerät.',true);busy.delete(id);return}
  busy.delete(id); if(dirty.has(id))save(id);
}
function change(id,o){fb[id]={...norm(fb[id]||{}),...o};dirty.add(id);keep()}
$('pick').onclick=e=>{const b=e.target.closest('button');if(!b)return;const x=+b.dataset.c,k=b.dataset.k,p=parts(cur),o={};
  if(k=='*'){const off=p.every(q=>g(cur,q)==x);for(const q of p)o[q]=off?0:x}else o[k]=g(cur,k)==x?0:x;
  change(cur.i,o);picks();say('Speichere …');save(cur.i)};
$('txt').oninput=()=>{const id=cur.i;change(id,{t:$('txt').value});say('Speichere …');clearTimeout(timer);timer=setTimeout(()=>{for(const d of dirty)save(d)},700)};
$('strips').addEventListener('scroll',e=>{const s=e.target;for(const o of $('strips').querySelectorAll('.strip'))if(o!==s&&Math.abs(o.scrollLeft-s.scrollLeft)>1)o.scrollLeft=s.scrollLeft},true);
$('strips').onclick=e=>{const k=e.target.closest('.crop');if(!k)return;$('zi').innerHTML=crop(cur,+k.dataset.x);$('zoom').hidden=false;$('zoom').scrollLeft=0;$('zx').focus()};
$('vids').onclick=e=>{const m=e.target.closest('video');if(!m)return;if(m.paused){delete m.dataset.stop;m.play().catch(()=>{})}else{m.dataset.stop=1;m.pause()}};
$('slow').onclick=()=>{slow=!slow;$('slow').setAttribute('aria-pressed',slow);for(const m of $('vids').querySelectorAll('video'))m.playbackRate=m.defaultPlaybackRate=slow?.5:1};
$('zx').onclick=()=>{$('zoom').hidden=true};
addEventListener('keydown',e=>{if(e.key=='Escape')$('zoom').hidden=true;if(!cur||/TEXTAREA|INPUT|VIDEO/.test(e.target.tagName)||!$('zoom').hidden)return;
  if(e.key=='ArrowRight')step(1);if(e.key=='ArrowLeft'&&all.indexOf(cur))step(-1)});
$('units').onclick=e=>{const b=e.target.closest('button');if(b){listY=scrollY;location.hash=b.dataset.id}};
$('f').onclick=e=>{const b=e.target.closest('button');if(!b)return;filt=b.dataset.f;for(const x of $('f').querySelectorAll('button'))x.setAttribute('aria-pressed',x==b);list()};
$('q').oninput=list;
$('go').onclick=()=>{location.hash=(all.find(v=>!done(v))||all[0]).i};
$('back').onclick=()=>{location.hash='uebersicht'};
$('prev').onclick=()=>step(-1);$('next').onclick=$('next2').onclick=()=>step(1);
addEventListener('hashchange',show);
list();show();
(async()=>{
  try{db=await window.claude?.use?.('db')}catch(e){}
  tried=true;
  if(!db){if(dirty.size&&cur)save(cur.i);return}
  db.collection('choices').onSnapshot(s=>{
    for(const d of s.docs){if(dirty.has(d.id))continue;fb[d.id]=norm(d.data());
      if(cur&&cur.i==d.id){picks();if(document.activeElement!==$('txt'))$('txt').value=fb[d.id].t}}
    keep();if(!cur)list();
    if(!ready&&!(s.metadata&&s.metadata.fromCache)){ready=true;for(const id of dirty)save(id)}
  },()=>{if(cur)say('Keine Verbindung zum Speicher. Deine Eingaben bleiben auf diesem Gerät.',true)});
})();
'''
open("page.src.html","w").write('''<!DOCTYPE html>
<html lang="de"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Kartenmodelle wählen</title>
<meta name="claude:search" content="Auswahlseite für alle spielbaren Figuren auf der Karte von Radiant Dawn: Je Form drei Varianten mit Bildern aus acht Richtungen und Videos vom Laufen und Stehen. Man wählt getrennt für Stehen mit Waffe, Stehen ohne Waffe und Laufen, schreibt einen Kommentar und geht zur nächsten Form. Dunkle Vergleichsgalerie mit Übersicht aller Figuren.">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Alegreya+Sans:wght@400;500;700;800&display=swap">
<style>
'''+CSS+'\n</style></head><body>\n'+HTML+'\n<script>\n{'+JS+'}\n</script></body></html>\n')
