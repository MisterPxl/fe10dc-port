"""page3.py: page2 with one walk film and one standing film per form (all three variants in one picture, like the PoR page)"""
s=open("page2.py").read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a[:70]); s=s.replace(a,b)
i=s.index(".films{display:grid"); j=s.index(".pick{display:grid")
s=s[:i]+""".film{position:relative;max-width:560px;margin-top:10px}
.film video{display:block;width:100%;border-radius:8px;background:var(--deep)}
#stand.solo{max-width:360px}
.film .lab,.film .tag{position:absolute;margin:8px 0 0;font-size:15px;text-shadow:0 0 4px #000,0 0 4px #000,0 0 2px #000;pointer-events:none}
.film .lab{left:8px}.film .nr{text-shadow:none}
.film .tag{font-weight:700;transform:translateY(-100%);margin:-8px 0 0}
"""+s[j:]
r(" .films{grid-template-columns:repeat(3,minmax(0,1fr))}\n","")
r('''<h2>Laufen und Stehen</h2>
<p class="mute" id="vtxt"></p>
<button id="slow" aria-pressed="false">Halbes Tempo</button>
<p class="mute" id="load" role="status"></p>
<div class="films" id="vids"></div>''','''<h2 id="sh"></h2>
<p class="mute" id="stxt"></p>
<div class="film" id="stand"></div>
<h2>Laufen</h2>
<p class="mute">Je Variante: oben läuft die Figur von der Seite, darunter links von vorn, rechts von hinten.</p>
<div class="film" id="walk"></div>
<p></p><button id="slow" aria-pressed="false">Halbes Tempo</button>''')
i=s.index("/* videos: one file"); j=s.index("function show(){")
s=s[:i]+r'''/* two films per form, all three variants in one picture: w/ walking, s/ standing */
const vids=()=>document.querySelectorAll('.film video');
const seen=new IntersectionObserver(es=>{for(const e of es){const m=e.target;if(e.isIntersecting&&!m.dataset.stop)m.play().catch(()=>{});else m.pause()}},{rootMargin:'200px'});
function clearFilms(){seen.disconnect();for(const m of vids()){m.pause();m.removeAttribute('src');m.load()}$('stand').innerHTML=$('walk').innerHTML=''}
function films(v){
  clearFilms();
  const labs=[1,2,3].map(x=>`<div class="lab" style="top:${(x-1)*100/3}%"><span class="nr n${x}">${x}</span>${T[x]}</div>`).join('');
  const tags=v.w?[1,2,3].map(x=>`<div class="tag" style="top:${x*100/3}%;left:8px">Mit Waffe</div><div class="tag" style="top:${x*100/3}%;left:calc(50% + 8px)">Ohne Waffe</div>`).join(''):'';
  const vid=(d,r,l)=>`<video src="${d}/${v.i}.mp4" style="aspect-ratio:${r}" muted loop autoplay playsinline preload="auto" aria-label="${l}"></video>`;
  $('stand').className='film'+(v.w?'':' solo');
  $('stand').innerHTML=vid('s',v.w?'720/1164':'480/1548','Stehen')+labs+tags;
  $('walk').innerHTML=vid('w','560/1944','Laufen')+labs;
  for(const m of vids()){m.muted=true;m.playbackRate=m.defaultPlaybackRate=slow?.5:1;
    m.onerror=()=>{if(cur!==v||m.parentNode.querySelector('.again'))return;const b=document.createElement('button');b.className='again';b.textContent='Video konnte nicht geladen werden. Noch einmal';b.onclick=()=>films(v);m.after(b)};
    seen.observe(m)}
}
'''+s[j:]
i=s.index("  $('vtxt').textContent="); j=s.index("  $('strips').innerHTML=[1,2,3]")
s=s[:i]+"""  $('sh').textContent=v.w?'Stehen mit und ohne Waffe':'Stehen';
  $('stxt').textContent=(v.w?'Je Variante: links steht die Figur mit Waffe, rechts ohne Waffe. ':'Je Variante die Bewegung im Stehen. ')+'Antippen hält das Video an.';
"""+s[j:]
r("scrollTo(0,0); films(v).then(()=>{if(cur===v&&all[i+1])new Image().src='p/'+all[i+1].i+'.webp'});","scrollTo(0,0); films(v); if(all[i+1])new Image().src='p/'+all[i+1].i+'.webp';")
s=s.replace("'p/'+all","'b/'+all").replace('src="p/$','src="b/$')
i=s.index("$('vids').onclick"); j=s.index("$('zx').onclick")
s=s[:i]+"""for(const f of ['stand','walk'])$(f).onclick=e=>{const m=$(f).querySelector('video');if(!m||e.target.closest('button'))return;if(m.paused){delete m.dataset.stop;m.play().catch(()=>{})}else{m.dataset.stop=1;m.pause()}};
$('slow').onclick=()=>{slow=!slow;$('slow').setAttribute('aria-pressed',slow);for(const m of vids())m.playbackRate=m.defaultPlaybackRate=slow?.5:1};
"""+s[j:]
r("#slow[aria-pressed=true]","#slow[aria-pressed=true]")
exec(s)
