# test copy of the page with a stand-in for the store (kept in localStorage)
s=open("site/index.html").read()
m='''<script>window.claude={use:async n=>{if(n!='db')return null;const K='mockdb',L=()=>JSON.parse(localStorage.getItem(K)||'{}');let cb;
const snap=()=>({docs:Object.entries(L()).map(([id,d])=>({id,data:()=>Object.freeze(d)}))});
return Object.freeze({doc:p=>({set:async d=>{await new Promise(r=>setTimeout(r,60));const o=L();o[p.split('/')[1]]=d;localStorage.setItem(K,JSON.stringify(o));cb&&cb(snap())}}),collection:()=>({onSnapshot:f=>{cb=f;setTimeout(()=>f(snap()),50)}})})}}</script>'''
open("site/mock.html","w").write(s.replace("<script>\n{",m+"\n<script>\n{",1))
