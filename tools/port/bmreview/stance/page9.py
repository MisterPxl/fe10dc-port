"""page9.py: page8 with the corrected forms on top (before / now, right or not right yet) and his choices done; choice page for the enemies: standing, running and attack each from the map or from the battle -> site5/index.html"""
import json,os,base64
O=json.load(open("t/geg.json")); css=open("page7.py").read(); css=css[css.index("<style>")+7:css.index("</style>")]
F=[]
for v,o in O.items():
    if not os.path.exists("site5/k/%s.mp4"%v): print("no clip",v); continue
    rows=[]
    for a,n in(("s","Stehen"),("r","Laufen"),("a","Angriff")):
        if a=="r" and not o["rate"] or a=="a" and not o["att"]: continue
        p=o["pre"][a]; rows.append([a,n,p[0] if p else None,", ".join(p[1]) if p else "",", ".join(x for x in p[2] if x not in p[1]) if p else ""])
    F.append([v,o["n"],o["c"]+(" · "+o["w"] if o["w"]!="-" else ""),json.load(open("out/g/%s.json"%v))["u"],rows])
W=json.load(open("wahl_gegner_final.json"))
MAG="Der zweite Zauber ist jetzt wieder die eigene Animation aus dem Kampf. Der Ausfallschritt ist kürzer, so bleibt er fast auf der Stelle."
NEU=[("v215","Der zweite Schlag ist jetzt wieder die eigene Animation aus dem Kampf. Er macht dabei nur kurze Schritte und bleibt fast auf der Stelle."),
("v230",MAG),("v228",MAG),("v229",MAG),
("v211","Der Umhang weicht jetzt den Armen aus, damit sie nicht mehr durchstechen. Im Stehen flattert er weniger und bleibt deshalb trotzdem eng.")]
NOTE=[("v234","Die Drehung gehörte zur Kampfanimation, das Original dreht sich alle paar Sekunden einmal um sich selbst. Ich habe sie herausgeschnitten, er steht jetzt ruhig."),
("v231","Selbst gefunden: Beim Laufen hing der Umhang vor den Beinen, jetzt weht er nach hinten."),
("v232","Selbst gefunden: Beim Laufen hing der Umhang vor den Beinen, jetzt weht er nach hinten."),
("v233","Selbst gefunden: Beim Laufen hing der Umhang vor den Beinen, jetzt weht er nach hinten.")]
row=lambda v,x,d,t:[v+x,O[v]["n"],O[v]["c"]+" · "+O[v]["w"],json.load(open("out/%s/%s.n.json"%(d,v)))["u"],t]
NEW=[row(v,"i" if t==MAG else "h","h",t) for v,t in NEU]+[row(v,"","f",t) for v,t in NOTE]
F=[f for f in F if f[0] not in dict(NOTE+NEU)]
for f in F:
    for r in f[4]: r[2]=W[f[0]][r[0]]
html='''<!DOCTYPE html>
<html lang="de">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Animationen der Gegner wählen</title>
<meta name="claude:search" content="Radiant Dawn: Alle Gegner stehen, laufen und greifen an. Oben die Kartenanimation, unten die Kampfanimation, mit Vorauswahl, eigener Wahl und Kommentar.">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Alegreya+Sans:wght@400;500;700;800&display=swap">
<style>'''+css+'''
.r{margin:0 0 12px;padding:0;border:0}
.r legend{font-weight:700;padding:0}
.r .w{grid-template-columns:repeat(2,minmax(0,1fr));margin:4px 0 2px}
.r .m{font-size:15px;margin:0}
.r.o legend::after{content:" · bitte wählen";color:var(--gold)}
h2{font-size:27px;line-height:1.1;margin:30px 0 0;font-weight:800}
.v{position:relative}.v i{position:absolute;left:8px;top:8px;font-style:normal;font-weight:700;font-size:14px;padding:2px 8px;border-radius:5px;background:#9cc9ff;color:#10131c;pointer-events:none}.v i+i{top:calc(50% + 8px);background:#ffb84d}
.v video{display:block}
</style>
</head>
<body>
<main>
<h1>Animationen der Gegner wählen</h1>
<p>Deine Auswahl ist eingebaut. Oben stehen die vier Gegner, die du noch einmal ansehen solltest. Darunter kommen die fünf, die du schon bestätigt hast, und dann alle anderen mit deiner Auswahl.</p>
<h2>Bitte noch einmal ansehen</h2><p class="m">Oben im Clip ist die alte Fassung, unten die neue.</p><div class="g" id="fn"></div>
<h2>Von dir schon bestätigt</h2><div class="g" id="fp"></div>
<h2>Alle anderen Gegner</h2>
<p>In jedem Clip ist oben die Kartenanimation und unten die Kampfanimation, beide mit dem Kampfmodell. Du kannst jede Wahl noch ändern.</p>
<label>Gegner oder Klasse suchen<input id="q" type="search" autocomplete="off"></label>
<div class="bar"><span id="z" role="status"></span><div><button id="t" aria-pressed="false">Zeitlupe</button><button id="n">Weiter</button></div></div>
<h2 id="h0" hidden>Hier fehlt deine Wahl</h2><div class="g" id="f0"></div>
<h2 id="h1" hidden>Schon ausgewählt</h2><div class="g" id="f1"></div>
<p class="m" id="leer" hidden style="margin-top:20px">Dazu gibt es keinen Gegner.</p>
<p class="m" style="margin-top:26px">Eine Wahl gilt für alle Gegner dieser Klasse, egal aus welchem Land und mit welcher Waffe. Gefilmt habe ich jeweils eine Waffe. Damit ich sie steuern kann, stehen die Gegner im Clip auf deiner Seite, darum sind ihre Lebensbalken blau. Werte und Schaden passen nicht zum echten Spiel. Wo Laufen fehlt, gibt es im Kampf keine Laufanimation, dort bleibt die von der Karte. Izuka, Valtome, die Geister und Ashera fehlen, weil sie im Mod kein Kampfmodell haben. Die Videos haben keinen Ton.</p>
</main>
<script>
const F=/*F*/,B=/*B*/,N=/*N*/;
const $=i=>document.getElementById(i),L={karte:'Karten&shy;animation',kampf:'Kampf&shy;animation'};
let fb={},dirty=new Set(),db=null,tried=false,timer,slow=false;
try{fb=JSON.parse(localStorage.rdgegner||'{}');dirty=new Set(JSON.parse(localStorage.rdgegneroffen||'[]'))}catch(e){}
const keep=()=>{try{localStorage.rdgegner=JSON.stringify(fb);localStorage.rdgegneroffen=JSON.stringify([...dirty])}catch(e){}};
const need=f=>f[4].some(r=>!r[2]);
const card=([k,n,w,u,rows])=>`<section data-id="${k}"><video src="k/${k}.mp4" data-p="data:image/jpeg;base64,${B[k]}" aria-label="${n}, ${w}, oben Kartenanimation, unten Kampfanimation" muted loop playsinline controls preload="none"></video><div class="k"><h3>${n}</h3><span class="m">${w}</span></div><button class="u" data-u="${u}">${rows.some(r=>r[0]==='a')?'Angriff':'Laufen'} noch einmal</button><div style="height:12px"></div>${rows.map(([a,t,p,who,no])=>`<fieldset class="r" data-a="${a}"><legend>${t}</legend><div class="w">${Object.entries(L).map(([v,x])=>`<button data-w="${v}" aria-pressed="false">${x}</button>`).join('')}</div></fieldset>`).join('')}<label>Was soll ich ändern?<textarea maxlength="2000"></textarea></label><p class="s" role="status"></p></section>`;
const cn=([k,n,w,u,t])=>`<section data-n="${k}"><div class="v"><video src="n/${k}.mp4" data-p="data:image/jpeg;base64,${B['n'+k]}" aria-label="${n}, ${w}, oben vorher, unten jetzt" muted loop playsinline controls preload="none"></video><i>Vorher</i><i>Jetzt</i></div><div class="k"><h3>${n}</h3><span class="m">${w}</span></div><p>${t}</p><button class="u" data-u="${u}">Angriff noch einmal</button><fieldset class="r" style="margin-top:12px"><legend>Passt die neue Fassung?</legend><div class="w"><button data-ok="1" aria-pressed="false">Passt</button><button data-ok="2" aria-pressed="false">Noch nicht</button></div></fieldset><label>Was soll ich ändern?<textarea maxlength="2000"></textarea></label><p class="s" role="status"></p></section>`;
$('fn').innerHTML=N.slice(0,4).map(cn).join('');$('fp').innerHTML=N.slice(4).map(cn).join('');
$('f0').innerHTML=F.filter(need).map(card).join('');$('f1').innerHTML=F.filter(f=>!need(f)).map(card).join('');
const by=Object.fromEntries(F.map(f=>[f[0],f])),order=[...F.filter(need),...F.filter(f=>!need(f))].map(f=>f[0]);
const sec=id=>document.querySelector(id[0]==='n'?`[data-n="${id.slice(2)}"]`:`[data-id="${id}"]`),val=(id,r)=>(fb[id]||{})[r[0]]||r[2],open=id=>by[id][4].some(r=>!val(id,r));
const count=()=>{const n=N.filter(f=>!(fb['n_'+f[0]]||{}).ok).length;$('z').textContent=n?n+' noch ansehen':'Alles angesehen'};
function draw(id){const e=sec(id),f=fb[id]||{};if(id[0]==='n')for(const b of e.querySelectorAll('[data-ok]'))b.setAttribute('aria-pressed',+b.dataset.ok===f.ok);else for(const r of by[id][4]){const q=e.querySelector(`[data-a="${r[0]}"]`),v=val(id,r);q.classList.toggle('o',!v);for(const b of q.querySelectorAll('[data-w]'))b.setAttribute('aria-pressed',b.dataset.w===v)}const x=e.querySelector('textarea');if(document.activeElement!==x)x.value=f.t||''}
const say=(id,t,bad)=>{const e=sec(id).querySelector('.s');e.textContent=t;e.className='s'+(bad?' bad':'')};
const busy=new Set();
async function save(id){if(!db){say(id,tried?'Nur auf diesem Gerät gemerkt. Bitte die Seite neu öffnen.':'Verbinde …',tried);return}
 if(busy.has(id))return;busy.add(id);const j=JSON.stringify(fb[id]);let ok=false;
 try{await db.doc('gegner/'+id).set({...(id[0]==='n'?{ok:0,t:''}:{s:null,r:null,a:null,t:''}),...fb[id],at:new Date().toISOString()});ok=true}
 catch(e){say(id,'Speichern hat nicht geklappt. Deine Eingabe bleibt auf diesem Gerät.',true)}
 busy.delete(id);if(!ok)return;if(j===JSON.stringify(fb[id])){dirty.delete(id);keep();say(id,'Gespeichert')}else save(id)}
function change(id,o){fb[id]={...fb[id],...o};dirty.add(id);keep();draw(id);count();say(id,'Speichere …')}
document.querySelector('main').addEventListener('click',e=>{const b=e.target.closest('section button');if(!b)return;const s=b.closest('section'),id=s.dataset.id||'n_'+s.dataset.n;
 if(b.dataset.u){const v=s.querySelector('video'),go=()=>{v.currentTime=Math.max(0,+b.dataset.u-1);v.play().catch(()=>{})};if(v.readyState)go();else{v.addEventListener('loadedmetadata',go,{once:true});v.load()}s.scrollIntoView({block:'start'});return}
 if(b.dataset.ok){change(id,{ok:+b.dataset.ok});save(id);return}
 change(id,{[b.closest('fieldset').dataset.a]:b.dataset.w});save(id)});
document.querySelector('main').addEventListener('input',e=>{const s=e.target.closest('section');if(!s)return;change(s.dataset.id||'n_'+s.dataset.n,{t:e.target.value});clearTimeout(timer);timer=setTimeout(()=>{for(const d of [...dirty])save(d)},700)});
$('t').onclick=()=>{slow=!slow;$('t').setAttribute('aria-pressed',slow);document.querySelectorAll('video').forEach(v=>{v.defaultPlaybackRate=v.playbackRate=slow?.4:1})};
$('n').onclick=()=>{const a=N.map(f=>'n_'+f[0]).filter(i=>!(fb[i]||{}).ok);if(!a.length)return;const b=a.find(i=>sec(i).getBoundingClientRect().top>75)||a[0];sec(b).scrollIntoView({block:'start'})};
$('q').oninput=()=>{const q=$('q').value.trim().toLowerCase();let c=[0,0];for(const f of F){const h=q&&!(f[1]+' '+f[2]).toLowerCase().includes(q);sec(f[0]).hidden=!!h;if(!h)c[need(f)?0:1]++}$('leer').hidden=c[0]+c[1]>0};
F.forEach(f=>draw(f[0]));N.forEach(f=>draw('n_'+f[0]));count();
const vs=document.querySelectorAll('section video'),po=new IntersectionObserver(es=>{for(const e of es)if(e.isIntersecting){e.target.poster=e.target.dataset.p;po.unobserve(e.target)}},{rootMargin:'1200px'});vs.forEach(v=>po.observe(v));
if(!matchMedia('(prefers-reduced-motion:reduce)').matches){const io=new IntersectionObserver(es=>{for(const e of es)e.isIntersecting?e.target.play().catch(()=>{}):e.target.pause()},{threshold:.6});vs.forEach(v=>{v.muted=true;io.observe(v)})}
(async()=>{try{db=await window.claude?.use?.('db')}catch(e){}tried=true;if(!db){for(const d of dirty)save(d);return}
 db.collection('gegner').onSnapshot(q=>{for(const d of q.docs){const x=d.data();if(dirty.has(d.id))continue;if(d.id[0]==='n'){if(sec(d.id)){fb[d.id]={ok:x.ok||0,t:x.t||''};draw(d.id)}continue}if(!by[d.id])continue;fb[d.id]={s:x.s||null,r:x.r||null,a:x.a||null,t:x.t||''};draw(d.id)}count();keep()},()=>{});
 for(const d of [...dirty])save(d)})();
</script>
</body>
</html>
'''
open("site5/index.html","w").write(html.replace("/*N*/",json.dumps(NEW,ensure_ascii=False)).replace("/*F*/",json.dumps(F,ensure_ascii=False)).replace("/*B*/",json.dumps(dict({f[0]:base64.b64encode(open("t/pg/%s.jpg"%f[0],"rb").read()).decode() for f in F},**{"n"+n[0]:base64.b64encode(open("t/pg/n_%s.jpg"%n[0],"rb").read()).decode() for n in NEW}))))
print(len(F),"forms",sum(any(not r[2] for r in f[4]) for f in F),"need a choice")
