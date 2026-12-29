"""page5.py: attack review page -> site2/index.html (data from site/index.html)"""
import json,re,atk
s=open("site/index.html").read(); i=s.index("const D=")+8; D=json.JSONDecoder().raw_decode(s[i:])[0]
W={"SWORD":"Schwert","LANCE":"Lanze","AXE":"Axt","BOW":"Bogen","KNIFE":"Dolch","FIRE":"Feuerzauber","THUNDER":"Donnerzauber","WIND":"Windzauber","LIGHT":"Lichtzauber","WORM":"Dunkelzauber","LIVE":"Heilstab"}
def note(v):
    k=atk.kind(v); it=atk.item(v)
    if k=="chant": return "Reiher können nicht angreifen. Der Clip zeigt den Gesang für einen Verbündeten."
    if k=="staff": return "Diese Klasse kann nicht angreifen. Der Clip zeigt eine Heilung mit dem Stab."
    if k=="shift": return "Läuft in Menschengestalt zum Gegner, verwandelt sich und greift an."
    if atk.A[v][3]=="-": return "Läuft schon verwandelt zum Gegner und greift an."
    for a,b in W.items():
        if a in it: return "Greift mit "+b+" an."
    return ""
for u in D: u["v"]=[{"i":v["i"],"j":v["j"],"t":note(v["i"])} for v in u["v"]]
json.dump(D,open("t/D2.json","w"),ensure_ascii=False)
css=s[s.index("<style>")+7:s.index("</style>")]
keep=[l for l in css.strip().split("\n") if not re.match(r"ol\.three|\.pick|\.strip|\.crop|#zoom|#zi|\.nr|\.n1|\.u \.nr|\.set|\.pl|\.neu|\.quote|details|#stand|\.film| \.strip| ol\.three|@media|\}$|\.row|\.lab",l)]
keep=[l.replace(',.slow[aria-pressed=true]',',.slow[aria-pressed=true]') for l in keep]
css="\n".join(keep)+"""
.film{position:relative;max-width:560px;margin-top:10px}
.film video{display:block;width:100%;aspect-ratio:720/1240;border-radius:8px;background:var(--deep)}
.lab{position:absolute;left:8px;margin-top:8px;font-weight:700;background:rgb(18 12 20/.72);border-radius:6px;padding:1px 9px;pointer-events:none}
.lab.m{background:var(--c2);color:#1d1420}
.ctl{display:grid;grid-template-columns:auto auto minmax(0,1fr);gap:8px;align-items:center;max-width:560px;margin:10px 0}
input[type=range]{width:100%;height:44px;accent-color:var(--c2)}
.bar{height:8px;border-radius:4px;background:var(--card);overflow:hidden;margin:4px 0 14px;max-width:620px}.bar i{display:block;height:100%;background:var(--ok)}
.c.no{color:var(--c2);font-weight:700}
@media(min-width:900px){#one .duo{display:grid;grid-template-columns:minmax(0,500px) minmax(0,1fr);gap:36px;align-items:start}}"""
html='''<!DOCTYPE html>
<html lang="de"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Angriffe auf der Karte prüfen</title>
<meta name="claude:search" content="Prüfseite für alle spielbaren Figuren auf der Karte von Radiant Dawn: Je Form ein Clip, in dem die Figur zu einem Gegner läuft und angreift, oben das Original und darunter der Mod. Man urteilt mit Passt oder Noch nicht, schreibt einen Kommentar und geht zur nächsten Form. Dunkle Vergleichsgalerie mit Übersicht aller Figuren.">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Alegreya+Sans:wght@400;500;700;800&display=swap">
<style>
'''+css+'''
</style></head><body>
<main>
<div id="start">
<h1>Angriffe auf der Karte prüfen</h1>
<p id="sum" class="mute">Lade …</p>
<div class="bar"><i id="bar" style="width:0"></i></div>
<p>In jedem Clip läuft die Figur zum Gegner und greift an. Oben siehst du das Original, darunter den Mod mit deiner Auswahl. Beide laufen gleichzeitig.</p>
<button class="go" id="go">Zur ersten offenen Form</button>
<div class="f" id="f"><button data-f="all" aria-pressed="true">Alle</button><button data-f="open" aria-pressed="false">Offen</button><button data-f="no" aria-pressed="false">Noch nicht</button><button data-f="ok" aria-pressed="false">Passt</button><input id="q" type="search" placeholder="Name oder Klasse suchen" aria-label="Name oder Klasse suchen"></div>
<div class="units" id="units"></div>
</div>
<div id="one" hidden>
<div class="nav"><button id="back">Übersicht</button><button id="prev">Zurück</button><button id="next">Weiter</button></div>
<h1 id="name"></h1>
<p id="klass" class="mute"></p>
<div class="duo"><div>
<div class="film" id="film"></div>
<div class="ctl"><button id="play">Anhalten</button><button class="slow" id="slow" aria-pressed="false">Halbes Tempo</button><input type="range" id="pos" min="0" max="1000" value="0" aria-label="Stelle im Clip"></div>
</div><div>
<p id="note" class="mute"></p>
<h2>Passt der Angriff so?</h2>
<div class="urteil" id="urteil" role="group" aria-label="Passt der Angriff so?"><button data-o="1">Passt</button><button data-o="2">Noch nicht</button></div>
<label for="txt">Kommentar</label>
<textarea id="txt" maxlength="2000" placeholder="Was dir auffällt"></textarea>
<div class="state" id="state" role="status"></div>
<button class="go" id="next2">Weiter</button>
</div></div>
</div>
</main>
<script>
{
/*DATA*/
const $=i=>document.getElementById(i), all=D.flatMap(u=>u.v.map(v=>(v.u=u.n,v)));
let fb={},db=null,cur=null,filt='all',timer=0,dirty=new Set(),ready=false,tried=false,slow=false,listY=0;
try{fb=JSON.parse(localStorage.getItem('rdangriff')||'{}');dirty=new Set(JSON.parse(localStorage.getItem('rdangriffoffen')||'[]'))}catch(e){}
const keep=()=>{try{localStorage.setItem('rdangriff',JSON.stringify(fb));localStorage.setItem('rdangriffoffen',JSON.stringify([...dirty]))}catch(e){}};
const norm=x=>({ok:+x.ok||0,t:String(x.t||'')}), ok=v=>(fb[v.i]||{}).ok||0;
function list(){
  const a=all.filter(v=>ok(v)==1).length,b=all.filter(v=>ok(v)==2).length,q=$('q').value.trim().toLowerCase();
  $('sum').textContent=`${a+b} von ${all.length} Formen geprüft`+(b?`, ${b} davon noch nicht passend`:'');
  $('bar').style.width=100*(a+b)/all.length+'%';
  $('go').textContent=a+b<all.length?'Zur ersten offenen Form':'Alles geprüft, von vorn ansehen';
  const want={all:()=>1,open:v=>!ok(v),no:v=>ok(v)==2,ok:v=>ok(v)==1}[filt];
  $('units').innerHTML=D.map((u,x)=>{const vs=u.v.filter(v=>want(v)&&(!q||(u.n+' '+v.j).toLowerCase().includes(q)));
    return vs.length?`<div class="u"><b><i style="background-position:${x%9*12.5}% ${(x/9|0)*100/7}%"></i>${u.n}</b>${vs.map(v=>`<button data-id="${v.i}"><span class="k">${v.j}</span>${(fb[v.i]||{}).t?'<span class="c">Kommentar</span>':''}<span class="c ${['','ok','no'][ok(v)]}">${['Offen','Passt','Noch nicht'][ok(v)]}</span></button>`).join('')}</div>`:''}).join('')||'<p class="mute">Hier ist nichts.</p>';
}
const vid=()=>$('film').querySelector('video');
const drop=()=>{const m=vid();if(m){m.pause();m.removeAttribute('src');m.load()}$('film').innerHTML=''};
function film(v){
  drop();
  $('film').innerHTML=`<video src="v/${v.i}.mp4" muted loop autoplay playsinline preload="auto" aria-label="${v.u}, ${v.j}: Angriff, oben Original, unten Mod"></video><div class="lab" style="top:0">Original</div><div class="lab m" style="top:50%">Mod</div>`;
  const m=vid();m.muted=true;m.playbackRate=m.defaultPlaybackRate=slow?.5:1;
  m.onplay=m.onpause=()=>{$('play').textContent=m.paused?'Abspielen':'Anhalten'};
  m.ontimeupdate=()=>{if(m.duration&&!m.paused)$('pos').value=1000*m.currentTime/m.duration};
  m.onerror=()=>{if(cur!==v||$('film').querySelector('button'))return;const b=document.createElement('button');b.textContent='Clip konnte nicht geladen werden. Noch einmal';b.onclick=()=>film(v);m.after(b)};
  $('pos').value=0;m.play().catch(()=>{});
}
const urteil=()=>{for(const b of $('urteil').children)b.setAttribute('aria-pressed',ok(cur)==+b.dataset.o)};
function show(){
  const v=all.find(x=>'#'+x.i==location.hash);
  if(cur&&v===cur)return;
  cur=v||null;$('start').hidden=!!v;$('one').hidden=!v;
  if(!v){drop();list();scrollTo(0,listY);return}
  const i=all.indexOf(v);
  $('name').textContent=v.u;$('klass').textContent=`${v.j} (${i+1} von ${all.length})`;$('note').textContent=v.t;
  $('txt').value=(fb[v.i]||{}).t||'';$('state').textContent='';urteil();
  $('prev').disabled=!i;$('next').textContent=$('next2').textContent=i+1<all.length?'Weiter':'Fertig';
  scrollTo(0,0);film(v);
}
const step=d=>{const n=all[all.indexOf(cur)+d];location.hash=n?n.i:'uebersicht'};
function say(t,bad){$('state').textContent=t;$('state').className='state'+(bad?' bad':'')}
const busy=new Set();
async function save(id){
  if(!db){if(cur&&cur.i==id)say(tried?'Nur auf diesem Gerät gemerkt. Sobald die Verbindung steht, wird es gespeichert.':'Verbinde …',tried);return}
  if(busy.has(id))return;busy.add(id);
  const sent=JSON.stringify(fb[id]),v=all.find(v=>v.i==id);
  try{await db.doc('angriff/'+id).set({...fb[id],name:v.u,form:v.j,at:new Date().toISOString()});
    if(JSON.stringify(fb[id])==sent){dirty.delete(id);keep();if(cur&&cur.i==id)say('Gespeichert')}}
  catch(e){if(cur&&cur.i==id)say('Speichern hat nicht geklappt ('+(e?.message||e)+'). Deine Eingabe bleibt auf diesem Gerät.',true);busy.delete(id);return}
  busy.delete(id);if(dirty.has(id))save(id);
}
function change(id,o){fb[id]={...norm(fb[id]||{}),...o};dirty.add(id);keep();say('Speichere …')}
$('urteil').onclick=e=>{const b=e.target.closest('button');if(!b)return;const o=+b.dataset.o;change(cur.i,{ok:ok(cur)==o?0:o});urteil();save(cur.i)};
$('txt').oninput=()=>{change(cur.i,{t:$('txt').value});clearTimeout(timer);timer=setTimeout(()=>{for(const d of dirty)save(d)},700)};
const toggle=()=>{const m=vid();if(!m)return;if(m.paused)m.play().catch(()=>{});else m.pause()};
$('play').onclick=toggle;$('film').onclick=e=>{if(!e.target.closest('button'))toggle()};
$('pos').oninput=()=>{const m=vid();if(m&&m.duration){m.pause();m.currentTime=$('pos').value/1000*Math.max(0,m.duration-.05)}};
$('slow').onclick=()=>{slow=!slow;$('slow').setAttribute('aria-pressed',slow);const m=vid();if(m)m.playbackRate=m.defaultPlaybackRate=slow?.5:1};
addEventListener('keydown',e=>{if(!cur||/TEXTAREA|INPUT/.test(e.target.tagName))return;if(e.key=='ArrowRight')step(1);if(e.key=='ArrowLeft'&&all.indexOf(cur))step(-1)});
$('units').onclick=e=>{const b=e.target.closest('button');if(b){listY=scrollY;location.hash=b.dataset.id}};
$('f').onclick=e=>{const b=e.target.closest('button');if(!b)return;filt=b.dataset.f;for(const x of $('f').querySelectorAll('button'))x.setAttribute('aria-pressed',x==b);list()};
$('q').oninput=list;
$('go').onclick=()=>{location.hash=(all.find(v=>!ok(v))||all[0]).i};
$('back').onclick=()=>{location.hash='uebersicht'};
$('prev').onclick=()=>step(-1);$('next').onclick=$('next2').onclick=()=>step(1);
addEventListener('hashchange',show);
list();show();
(async()=>{
  try{db=await window.claude?.use?.('db')}catch(e){}
  tried=true;
  if(!db){if(dirty.size&&cur)save(cur.i);return}
  db.collection('angriff').onSnapshot(s=>{
    for(const d of s.docs){if(dirty.has(d.id))continue;fb[d.id]=norm(d.data());
      if(cur&&cur.i==d.id){urteil();if(document.activeElement!==$('txt'))$('txt').value=fb[d.id].t}}
    keep();if(!cur)list();
    if(!ready&&!(s.metadata&&s.metadata.fromCache)){ready=true;for(const id of dirty)save(id)}
  },()=>{if(cur)say('Keine Verbindung zum Speicher. Deine Eingaben bleiben auf diesem Gerät.',true)});
})();
}
</script></body></html>'''
d="const D="+json.dumps(D,ensure_ascii=False,separators=(",",":")).replace("<","\\u003c").replace('},{"n"','},\n{"n"')+";"
open("site2/index.html","w").write(html.replace("/*DATA*/",d))
print(sum(len(u["v"]) for u in D),[ (v["i"],v["t"]) for u in D for v in u["v"]][::12])
