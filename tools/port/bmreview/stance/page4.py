"""page4.py: adds the corrected result (original over new) to the forms the review commented; run after page3.py, before gen3.py"""
import json
s=open("page.src.html").read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a[:70]); s=s.replace(a,b)
turn="Das Stehen ist gedreht. Der Körper zeigt jetzt genau in dieselbe Richtung wie im Original, das Gesicht schaut nach vorn."
cape="Der Umhang weht beim Laufen jetzt so nach hinten wie im Original. Vorher hing er steif herunter und die Beine kamen durch."
wing="Die Flügel schlagen jetzt mit der Fläche nach unten wie im Original. Vorher waren sie beim Laufen verdreht."
R={**{v:turn for v in("v004","v005","v046","v047","v094","v127")},
 "v019":turn+" Der Umhang folgt beim Laufen jetzt auch dem Original.","v042":turn+" Der Umhang folgt beim Laufen jetzt auch dem Original.",
 **{v:cape for v in("v018","v043","v078","v107","v108","v110","v132","v138")},
 **{v:wing for v in("v051","v103","v105","v122")},"v101":wing+" Auch die Ärmel folgen jetzt den Armen.",
 "v109":"Das Stehen ist gedreht, vorher verdeckte der Umhang den ganzen Körper. Der Umhang hing beim Laufen vor dem Körper. Jetzt weht er nach hinten wie im Original.",
 "v130":"Die Ärmel folgen beim Laufen jetzt den Unterarmen.",
 "v029":"Jill ist mitsamt Drachen 10 % größer. Die Reiterin selbst war auf den ersten Bildern zu klein, das ist auch behoben.","v030":"Jill ist mitsamt Drachen 10 % größer. Die Reiterin selbst war auf den ersten Bildern zu klein, das ist auch behoben.",
 "v033":"Fiona ist mitsamt Pferd 5 % größer. Die Reiterin selbst war auf den ersten Bildern zu klein, das ist auch behoben.",
 "v034":"Fiona ist mitsamt Pferd 15 % größer. Die Reiterin selbst war auf den ersten Bildern zu klein, das ist auch behoben.","v035":"Fiona ist mitsamt Pferd 15 % größer. Die Reiterin selbst war auf den ersten Bildern zu klein, das ist auch behoben.",
 "v036":"Tauroneo ist 10 % größer, damit er so massig wirkt wie das Original.","v037":"Tauroneo ist 10 % größer, damit er so massig wirkt wie das Original.",
 "v041":"So sieht deine Wahl zusammen aus: Stehen aus 3, Laufen aus 2. Für das Laufen gab es bei ihm noch kein Kampfmodell, das habe ich jetzt ergänzt.",
 "v044":"Auf den alten Bildern hatte er ein einfaches Eisenschwert. Hier trägt er Alondite.",
 "v074":"Hier trägt er Ragnell. Der Umhang weht beim Laufen jetzt nach hinten wie im Original.",
 "v050":"Hier hattest du nichts geschrieben. Mir ist derselbe Fehler am Umhang aufgefallen, er weht jetzt auch wie im Original."}
P=json.load(open("picks.json")); assert set(R)=={v for v in P if P[v]["t"]}|{"v050"},set(R)^({v for v in P if P[v]["t"]}|{"v050"})
Q={v:P[v]["t"].strip() for v in R}
# round 2 (2026-12-26): forms he marked "Noch nicht"; their verdict starts anew (field n=2), z of round 1 is quoted
R2={"v036":"Dein Laufen war schon vom Kartenmodell, aber mein Film spielte es aus Versehen dreimal so schnell ab. Hier läuft es genau im Takt des Originals.",
 "v044":"Das Laufen war schon vom Kartenmodell, aber mein Film spielte es aus Versehen dreieinhalbmal so schnell ab. Hier läuft es genau im Takt des Originals.",
 "v046":"Das Kampfmodell steht und läuft jetzt mit der Bewegung vom Kartenmodell. Das gab es für sie bisher nicht.",
 "v101":"Beine und Gewand sind beim Fliegen jetzt gestreckt wie im Original. Vorher hing das Gewand senkrecht und die Beine ragten hinten heraus."}
R2["v037"]=R2["v036"]=R2["v036"].replace("Dein Laufen","Das Laufen")
P2=json.load(open("picks2.json"))
for v in R2: Q[v]=P2[v]["z"].strip(); R[v]=R2[v]
r("const D=/*DATA*/;","const D=/*DATA*/;\nconst R="+json.dumps({v:[Q[v],R[v]] for v in sorted(R)},ensure_ascii=False,separators=(",",":")).replace("],","],\n")+";")
# styles
r(".pick{display:grid",".neu .lab b{background:var(--ok);color:#1d1420;border-radius:6px;padding:1px 8px;font-weight:800;text-shadow:none}\n.quote{color:var(--mute)}\n.urteil{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:8px;margin:10px 0;max-width:620px}\n.urteil button{min-height:56px;font-weight:700}\n.urteil button[aria-pressed=true]{color:#1d1420;border-color:transparent}\n.urteil button[data-o=\"1\"][aria-pressed=true]{background:var(--ok)}.urteil button[data-o=\"2\"][aria-pressed=true]{background:var(--c2)}\ndetails{border-top:1px solid var(--line);margin-top:26px}summary{min-height:52px;display:flex;align-items:center;font-size:19px;font-weight:700;cursor:pointer}summary::before{content:'+';width:26px;font-size:24px}details[open]>summary::before{content:'\\2212'}\n.c.ok{color:var(--ok)}.c.neu1{color:var(--c2);font-weight:700}\n.pick{display:grid")
r("--c3:#ff7fa5}","--c3:#ff7fa5;--ok:#9fe08a}")
r("#stand.solo{max-width:360px}","#stand.solo,#rstand.solo{max-width:360px}")
# start page
r('<p>Bei jeder Form wählst du getrennt','<p id="neutxt"><b>Neu:</b> Deine Kommentare sind eingearbeitet. Diese Formen stehen unter „Überarbeitet“. Oben siehst du dort jeweils das Original und darunter das neue Ergebnis.</p>\n<p>Bei jeder Form wählst du getrennt')
r('<button data-f="all" aria-pressed="true">Alle</button>','<button data-f="neu" aria-pressed="true">Überarbeitet</button><button data-f="all" aria-pressed="false">Alle</button>')
r("filt='all',timer","filt='neu',timer")
r("u.v.filter(v=>(filt=='all'||","u.v.filter(v=>(filt=='neu'?R[v.i]:filt=='all'||")
r("$('go').textContent=n==all.length?'Alles fertig, von vorn ansehen':'Zur ersten offenen Form';","const rn=all.filter(v=>R[v.i]),rd=rn.filter(v=>g(v,'ok')).length;$('sum').textContent+=`. ${rd} von ${rn.length} überarbeiteten Formen angesehen.`;$('go').textContent=rd<rn.length?'Zur nächsten überarbeiteten Form':n<all.length?'Zur ersten offenen Form':'Alles fertig, von vorn ansehen';")
r("$('go').onclick=()=>{location.hash=(all.find(v=>!done(v))||all[0]).i};","$('go').onclick=()=>{location.hash=(all.find(v=>R[v.i]&&!g(v,'ok'))||all.find(v=>!done(v))||all[0]).i};")
r("""${(fb[v.i]||{}).t?'<span class="c">Kommentar</span>':''}""","""${R[v.i]?`<span class="c ${g(v,'ok')==1?'ok':'neu1'}">${['Neu','Passt','Noch nicht'][g(v,'ok')]}</span>`:(fb[v.i]||{}).t?'<span class="c">Kommentar</span>':''}""")
# data: ok 0/1/2, z = comment on the result
r("r:+x.r||0,t:String(x.t||'')})","r:+x.r||0,t:String(x.t||''),ok:+x.ok||0,z:String(x.z||'')})")
# form page
r('<h2>Stehen aus 8 Richtungen</h2>\n<p class="mute" id="rows"></p>','''<div id="res" class="neu" hidden>
<p class="quote" id="rq"></p><p id="rt"></p>
<h2 id="rsh"></h2><p class="mute" id="rst"></p><div class="film" id="rstand"></div>
<h2>Laufen</h2><p class="mute">Oben von der Seite, darunter links von vorn, rechts von hinten.</p><div class="film" id="rwalk"></div>
<p></p><button class="slow" aria-pressed="false">Halbes Tempo</button>
<h2>Aus 8 Richtungen</h2><p class="mute" id="rrow"></p><div id="rstrips"></div>
<h2>Passt das so?</h2>
<div class="urteil" id="urteil" role="group" aria-label="Passt das so?"><button data-o="1">Passt</button><button data-o="2">Noch nicht</button></div>
<label for="rz">Was fehlt noch?</label>
<textarea id="rz" maxlength="2000" placeholder="Nur wenn dir noch etwas auffällt"></textarea>
<div class="state" id="rstate" role="status"></div>
<button class="go" id="next3">Nächste überarbeitete Form</button>
</div>
<details id="alt"><summary>Die drei Varianten und deine Wahl</summary>
<div class="note" id="note"></div>
<h2>Stehen aus 8 Richtungen</h2>
<p class="mute" id="rows"></p>''')
r('<button class="go" id="next2">Weiter</button>\n</div>','<button class="go" id="next2">Weiter</button>\n</details>\n</div>')
r('<button id="slow" aria-pressed="false">Halbes Tempo</button>','<button class="slow" aria-pressed="false">Halbes Tempo</button>')
r("#slow[aria-pressed=true]",".slow[aria-pressed=true]")
r("$('slow').onclick=()=>{slow=!slow;$('slow').setAttribute('aria-pressed',slow);","for(const b of document.querySelectorAll('.slow'))b.onclick=()=>{slow=!slow;for(const c of document.querySelectorAll('.slow'))c.setAttribute('aria-pressed',slow);")
r('<div class="note" id="note"></div>\n<div id="res"','<div id="res"')
# films: result films always, the old ones when the part below is open
r("$('stand').innerHTML=$('walk').innerHTML=''}","for(const k of ['stand','walk','rstand','rwalk'])$(k).innerHTML=''}")
r("  $('stand').className='film'","""  const rl=[0,1].map(x=>`<div class="lab" style="top:${x*50}%">${x?'<b>Neu</b>':'Original'}</div>`).join(''), rtags=v.w?[1,2].map(x=>`<div class="tag" style="top:${x*50}%;left:8px">Mit Waffe</div><div class="tag" style="top:${x*50}%;left:calc(50% + 8px)">Ohne Waffe</div>`).join(''):'';
  if(R[v.i]){$('rstand').className='film'+(v.w?'':' solo');$('rstand').innerHTML=vid('f/s',v.w?'720/776':'480/1032','Stehen, Original und neu')+rl+rtags;$('rwalk').innerHTML=vid('f/w','560/1296','Laufen, Original und neu')+rl}
  if($('alt').open){$('stand').className='film'""")
r("  $('walk').innerHTML=vid('w','560/1944','Laufen')+labs;","  $('walk').innerHTML=vid('w','560/1944','Laufen')+labs}")
r("for(const f of ['stand','walk'])","for(const f of ['stand','walk','rstand','rwalk'])")
r("  $('strips').innerHTML=[1,2,3]","""  const q=R[v.i];$('res').hidden=!q;$('alt').open=!q;$('rstrips').innerHTML='';
  if(q){$('rq').textContent=q[0]?'Dein Kommentar: „'+q[0]+'“':'';$('rt').textContent=q[1];$('rsh').textContent=$('sh').textContent;$('rst').textContent=(v.w?'Links mit Waffe, rechts ohne Waffe. ':'')+'Antippen hält das Video an.';
    $('rrow').textContent=(v.w?'Obere Reihe mit Waffe, untere Reihe ohne Waffe. ':'')+'Seitlich wischen, beide drehen sich mit. Antippen macht groß.';
    $('rstrips').innerHTML=[1,2].map(x=>`<div class="row"><div class="lab">${x==2?'<b>Neu</b>':'Original'}</div><div class="strip">${rcrop(v,x)}</div></div>`).join('');$('rz').value=(fb[v.i]||{}).z||'';$('rstate').textContent='';urteil()}
  $('strips').innerHTML=[1,2,3]""")
r("function picks(){","""const rcrop=(v,x)=>`<div class="crop" data-n="${x}" style="aspect-ratio:2160/${H(v)}"><img src="f/p/${v.i}.webp" width="2160" height="${H(v)*2}" style="transform:translateY(${-(x-1)*50}%)" alt="${v.u}, ${v.j}: ${x==2?'neu':'Original'} aus acht Richtungen"></div>`;
const urteil=()=>{for(const b of $('urteil').querySelectorAll('button'))b.setAttribute('aria-pressed',g(cur,'ok')==+b.dataset.o)};
function picks(){""")
r("function say(t,bad){$('state').textContent=t;$('state').className='state'+(bad?' bad':'')}","function say(t,bad){for(const k of ['state','rstate']){$(k).textContent=t;$(k).className='state'+(bad?' bad':'')}}")
r("$('txt').oninput=()=>","""$('urteil').onclick=e=>{const b=e.target.closest('button');if(!b)return;const o=+b.dataset.o;change(cur.i,{ok:g(cur,'ok')==o?0:o});urteil();say('Speichere …');save(cur.i)};
$('rz').oninput=()=>{change(cur.i,{z:$('rz').value});say('Speichere …');clearTimeout(timer);timer=setTimeout(()=>{for(const d of dirty)save(d)},700)};
$('next3').onclick=()=>{const l=all.filter(v=>R[v.i]),n=l[l.indexOf(cur)+1];location.hash=n?n.i:'uebersicht'};
$('alt').ontoggle=()=>{if(cur&&$('alt').open!==!!$('stand').innerHTML)films(cur)};
$('txt').oninput=()=>""")
r("$('strips').addEventListener('scroll',e=>{const s=e.target;for(const o of $('strips').querySelectorAll","for(const S of ['strips','rstrips'])$(S).addEventListener('scroll',e=>{const s=e.target;for(const o of $(S).querySelectorAll")
r("$('strips').onclick=e=>{const k=e.target.closest('.crop');if(!k)return;$('zi').innerHTML=crop(cur,+k.dataset.x);","for(const S of ['strips','rstrips'])$(S).onclick=e=>{const k=e.target.closest('.crop');if(!k)return;$('zi').innerHTML=k.dataset.n?rcrop(cur,+k.dataset.n):crop(cur,+k.dataset.x);")
r("if(cur&&cur.i==d.id){picks();if(document.activeElement!==$('txt'))$('txt').value=fb[d.id].t}","if(cur&&cur.i==d.id){picks();urteil();if(document.activeElement!==$('txt'))$('txt').value=fb[d.id].t;if(document.activeElement!==$('rz'))$('rz').value=fb[d.id].z}")
r('src="b/${v.i}.webp"','src="p/${v.i}.webp"'); r("src='b/'","src='p/'")
# 512 files at most in one version: the corrected forms show their new films only
r('<h2 id="sh"></h2>','<div id="oldf"><h2 id="sh"></h2>'); r('Halbes Tempo</button>\n<h2>Deine Wahl</h2>','Halbes Tempo</button></div>\n<h2>Deine Wahl</h2>')
r("if($('alt').open){","if($('alt').open&&!R[v.i]){"); r("$('res').hidden=!q;","$('res').hidden=!q;$('oldf').hidden=!!q;"); r("if(cur&&$('alt').open!==","if(cur&&!R[cur.i]&&$('alt').open!==")
r("const norm=x=>({","const R2="+json.dumps(sorted(R2))+",fresh=(id,x)=>{const y=norm(x);if(R2.includes(id)&&y.n!=2){y.ok=0;y.z=''}y.n=2;return y};\nconst norm=x=>({n:+x.n||0,")
r("function change(id,o){fb[id]={...norm(fb[id]||{}),...o}","function change(id,o){fb[id]={...norm(fb[id]||{}),...o,n:2}")
r("filt=='neu'?R[v.i]:","filt=='neu'?R[v.i]&&(!R2left()||R2.includes(v.i)):")
r("fb[d.id]=norm(d.data())","fb[d.id]=fresh(d.id,d.data())")
r("const rcrop=","const R2left=()=>all.some(v=>R2.includes(v.i)&&g(v,'ok')!=1);\nconst rcrop=")
r("Diese Formen stehen unter „Überarbeitet“.","Die 5 Formen, die noch nicht gepasst haben, stehen unter „Überarbeitet“.")
open("page.src.html","w").write(s)
