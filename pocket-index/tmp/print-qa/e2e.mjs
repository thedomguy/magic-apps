import {chromium} from 'playwright';
const [,, url, out] = process.argv;
const b = await chromium.launch({channel:'chrome', headless:false});
const ctx = await b.newContext({viewport:{width:1440,height:900}, deviceScaleFactor:2});
const p = await ctx.newPage();
for (const s of ['parts','inventory','instructions']) {
  await p.goto(url + '#' + s, {waitUntil:'load'});
  await p.click(`[data-section="${s}"]`);
  // Same settings as the Mac Save-as-PDF dialog: its A4 page size, margins from @page, background graphics on.
  await p.pdf({path:`${out}-${s}.pdf`, width:'793.28px', height:'1122.56px', printBackground:true});
}
await b.close();
