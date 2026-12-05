import {chromium} from 'playwright';
const b=await chromium.launch({channel:'chrome',headless:true});
const p=await b.newPage({viewport:{width:1512,height:900}});
for(const s of ['instructions','parts','templates']){
await p.goto('file://'+process.cwd()+'/index.html#'+s);await p.evaluate(s=>document.querySelector(`[data-section="${s}"]`).click(),s);
await p.emulateMedia({media:'print'});
console.log(s, await p.evaluate(s=>{const sec=document.getElementById(s);const cs=getComputedStyle(sec);const first=sec.querySelector('.page,.sheet,.packed-sheet');
const vis=[...document.body.querySelectorAll('body > *, main > *')].filter(e=>e.getBoundingClientRect().height>0).map(e=>e.tagName+'#'+e.id+'.'+e.className+':'+Math.round(e.getBoundingClientRect().top)+'/'+Math.round(e.getBoundingClientRect().height));
return {secTop:sec.getBoundingClientRect().top,pad:cs.padding,border:cs.borderTopWidth,margin:cs.margin,firstTop:first.getBoundingClientRect().top,firstH:first.getBoundingClientRect().height,before:[...sec.children].slice(0,4).map(c=>c.tagName+'.'+c.className+':'+c.getBoundingClientRect().height),vis}},s));
await p.emulateMedia({media:'screen'});}
await b.close();
