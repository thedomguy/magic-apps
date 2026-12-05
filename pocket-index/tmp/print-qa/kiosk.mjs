import {chromium} from 'playwright';
import fs from 'node:fs';
const [,, url, outDir, profile] = process.argv;
fs.rmSync(profile,{recursive:true,force:true}); fs.mkdirSync(profile+'/Default',{recursive:true}); fs.mkdirSync(outDir,{recursive:true});
// Sticky print settings exactly as a user who last saved an A4 PDF from the dialog would have them.
const appState={version:2,recentDestinations:[{id:'Save as PDF',origin:'local',account:''}],mediaSize:{height_microns:297000,width_microns:210000,name:'ISO_A4',custom_display_name:'A4',imageable_area_left_microns:0,imageable_area_bottom_microns:0,imageable_area_right_microns:210000,imageable_area_top_microns:297000},marginsType:0,scaling:'100',scalingType:0,isHeaderFooterEnabled:false,isCssBackgroundEnabled:true};
fs.writeFileSync(profile+'/Default/Preferences',JSON.stringify({printing:{print_preview_sticky_settings:{appState:JSON.stringify(appState)}},savefile:{default_directory:outDir},download:{default_directory:outDir,prompt_for_download:false},...(process.env.ZOOM?{partition:{default_zoom_level:{x:Math.log(Number(process.env.ZOOM))/Math.log(1.2)}}}:{})}));
const ctx=await chromium.launchPersistentContext(profile,{...(process.env.BROWSER?{executablePath:process.env.BROWSER}:{channel:'chrome'}),headless:false,viewport:null,args:['--kiosk-printing'],acceptDownloads:true});
const p=ctx.pages()[0]||await ctx.newPage();
for(const s of (process.argv[5]||'parts').split(',')){
  await p.goto(url+'#'+s,{waitUntil:'load'});await p.click(`[data-section="${s}"]`);
  const before=new Set(fs.readdirSync(outDir));
  await p.evaluate(()=>setTimeout(()=>window.print(),0));
  let f;for(let i=0;i<60&&!f;i++){await new Promise(r=>setTimeout(r,500));f=fs.readdirSync(outDir).find(x=>x.endsWith('.pdf')&&!before.has(x));}
  await new Promise(r=>setTimeout(r,1500));
  if(f){fs.renameSync(`${outDir}/${f}`,`${outDir}/${s}.pdf`);console.log('saved',s);}else console.log('no pdf for',s);
}
await ctx.close();
