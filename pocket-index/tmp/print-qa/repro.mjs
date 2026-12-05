import {chromium} from 'playwright';
const b=await chromium.launch({channel:'chrome',headless:true});
const p=await b.newPage({viewport:{width:1512,height:900},deviceScaleFactor:2});
for (const [name,opts] of [['css',{preferCSSPageSize:true}],['mac',{width:'793.28px',height:'1122.56px'}],['letter',{format:'Letter'}]]) for(const section of ['parts','inventory','loading','templates','instructions']){
  await p.goto('file://'+process.cwd()+'/index.html#'+section,{waitUntil:'load'});
  await p.evaluate(s=>document.querySelector(`[data-section="${s}"]`).click(),section);
  await p.emulateMedia({media:'print'});
  const out=`tmp/print-qa/${name}-${section}.pdf`;
  await p.pdf({path:out,printBackground:true,...opts});
  const h=await p.evaluate(()=>[...document.querySelectorAll('.view-pane:not([hidden]) .packed-sheet, .view-pane:not([hidden]) .sheet')].slice(0,3).map(e=>e.getBoundingClientRect().height));
  console.log(name,section,out,h);
  await p.emulateMedia({media:'screen'});
}
await b.close();
