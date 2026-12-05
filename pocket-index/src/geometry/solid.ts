import {layout,type LayoutId} from './layouts.js';
import * as THREE from 'three';
import {P,dividers,points,spacerPoints,layerZ,depth} from './model.js';
export function extrude(outline:number[][],thickness:number){
 const shape=new THREE.Shape();outline.forEach(([x,y],i)=>i?shape.lineTo(x,y):shape.moveTo(x,y));shape.closePath();
 return new THREE.ExtrudeGeometry(shape,{depth:thickness,bevelEnabled:false,steps:1,curveSegments:1});
}
export function createSolids(mode:LayoutId='two',moduleIndex=0){
 const config=layout(mode);const module=config.modules[moduleIndex]??config.modules[0];const pitch=P.sheet+config.gap;const zAt=(i:number)=>i*pitch;
 const solids:{id:string;kind:string;layer:number;z:number;geometry:THREE.BufferGeometry;card?:number;suit?:string;cardLabel?:string}[]=[];
 dividers.forEach((d,i)=>{
  solids.push({id:d.id,kind:'divider',layer:i,z:zAt(i),geometry:extrude(points(d),d.materialThicknessMm)});
  if(i===13)return;
  solids.push({id:`S${i+1}`,kind:'spacer',layer:i,z:zAt(i)+P.sheet,geometry:extrude(spacerPoints,config.gap)});
  for(let c=0;c<config.perSlot;c++){
   const gap=(config.gap-config.perSlot*P.cardT)/(config.perSlot+1),left=(P.width-P.cardW)/2;
   solids.push({id:`C${i+1}-${module.suits[c]}`,kind:'card',card:c,suit:module.suits[c],cardLabel:module.slots[i].cards[c].display,layer:i,z:zAt(i)+P.sheet+gap+c*(P.cardT+gap),geometry:extrude([[left,P.floor],[left+P.cardW,P.floor],[left+P.cardW,P.floor+P.cardH],[left,P.floor+P.cardH]],P.cardT)});
  }
 });
 // Reinforcement wraps the exterior front, bottom and rear. Corners meet, not overlap.
 solids.push({id:'T-front',kind:'band',layer:13,z:-P.tape,geometry:extrude([[0,0],[P.width,0],[P.width,12],[0,12]],P.tape)});
 solids.push({id:'T-bottom',kind:'band',layer:13,z:-P.tape,geometry:extrude([[0,-P.tape],[P.width,-P.tape],[P.width,0],[0,0]],config.depth+2*P.tape)});
 solids.push({id:'T-rear',kind:'band',layer:13,z:config.depth,geometry:extrude([[0,0],[P.width,0],[P.width,12],[0,12]],P.tape)});
 return solids;
}
