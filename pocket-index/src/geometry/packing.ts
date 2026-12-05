import {layout,type LayoutId} from './layouts.js';
import {dividers,height,band,type DividerSpec} from './model.js';
export type Part={key:string;id:string;set:number;index:string;kind:'divider'|'spacer'|'band';width:number;height:number;gap:number;stackDepth:number;spec?:DividerSpec};
export type Placement=Part&{x:number;y:number};
export type PackedPage={kind:Part['kind']|'mixed';parts:Placement[]};
export function packParts(sets=1,mode:LayoutId='two'):PackedPage[]{
 if(!Number.isInteger(sets)||sets<1||sets>10)throw new Error('Choose 1–10 complete 52-card sets.');
 const parts:Part[]=[];const config=layout(mode);
 for(let set=1;set<=sets;set++)for(const module of config.modules){const index=module.id;
  for(const d of dividers)parts.push({key:`${set}-${index}-${d.id}`,id:d.id,set,index,kind:'divider',gap:config.gap,stackDepth:config.depth,width:d.widthMm,height:height(d),spec:d});
  for(let n=1;n<=13;n++)parts.push({key:`${set}-${index}-S${n}`,id:`S01 / gap ${String(n).padStart(2,'0')}`,set,index,kind:'spacer',gap:config.gap,stackDepth:config.depth,width:72,height:76});
  parts.push({key:`${set}-${index}-T`,id:'T01',set,index,kind:'band',gap:config.gap,stackDepth:config.depth,width:band.width,height:config.bandLength});
 }
 const pages:PackedPage[]=[];
 for(const kind of ['divider','spacer','band'] as const){
  const bins:{page:PackedPage;next:number[]}[]=[];
  for(const p of parts.filter(p=>p.kind===kind).sort((a,b)=>b.height-a.height||a.key.localeCompare(b.key,undefined,{numeric:true}))){
   let bin=bins.find(b=>b.next.some(y=>y+5+p.height<=270));
   if(!bin){bin={page:{kind,parts:[]},next:[24,24]};bins.push(bin);pages.push(bin.page)}
   const col=bin.next.findIndex(y=>y+5+p.height<=270);
   bin.page.parts.push({...p,x:col?112:14,y:bin.next[col]+5});bin.next[col]+=p.height+6;
  }
 }
 // Combine the final spacer and tape-pattern pages when all pieces fit at 1:1.
 const last=pages.at(-1),before=pages.at(-2);
 if(last?.kind==='band'&&before?.kind==='spacer'){
  const next=[24,24],combined:Placement[]=[];
  for(const p of [...before.parts,...last.parts].sort((a,b)=>b.height-a.height)){
   const col=[0,1].filter(c=>next[c]+5+p.height<=270).sort((a,b)=>next[a]-next[b])[0]??-1;
   if(col<0)break;
   combined.push({...p,x:col?112:14,y:next[col]+5});next[col]+=p.height+6;
  }
  if(combined.length===before.parts.length+last.parts.length)pages.splice(-2,2,{kind:'mixed',parts:combined});
 }
 return pages;
}
