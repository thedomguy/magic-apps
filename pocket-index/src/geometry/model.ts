export type DividerSpec = {id:string;rank?:string;family:'base'|'left'|'center'|'right';widthMm:number;bodyHeightMm:number;tabHeightMm:number;tabWidthMm:number;tabOffsetMm:number;exposureMm:number;materialThicknessMm:number};
// The 63.5 × 88.9 design envelope deliberately exceeds Bicycle's published 63 × 88 nominal size.
// Card/sheet/tape thickness values are unmeasured assumptions; see card-references.ts.
export const P={width:72,body:82,cardW:63.5,cardH:88.9,cardT:0.32,sheet:0.30,gap:1.20,rail:3,floor:6,railH:76,tabW:20,step:5,tape:0.15};
export const ranks=['A','2','3','4','5','6','7','8','9','10','J','Q','K'];
export const dividers:DividerSpec[]=[...ranks.map((rank,i)=>{const col=i<5?0:i<9?1:2; const level=i-[0,5,9][col];return {id:`D${String(i).padStart(2,'0')}`,rank,family:(['left','center','right'] as const)[col],widthMm:P.width,bodyHeightMm:P.body,tabHeightMm:18+P.step*level,tabWidthMm:P.tabW,tabOffsetMm:2+24*col,exposureMm:level?P.step:18,materialThicknessMm:P.sheet};}),{id:'D13',family:'base',widthMm:P.width,bodyHeightMm:P.body,tabHeightMm:0,tabWidthMm:0,tabOffsetMm:0,exposureMm:0,materialThicknessMm:P.sheet}];
export const height=(d:DividerSpec)=>d.bodyHeightMm+d.tabHeightMm;
// Coordinates in mm; origin lower left. All dividers share this datum.
export function points(d:DividerSpec):number[][] {const {widthMm:w,bodyHeightMm:b,tabHeightMm:t,tabOffsetMm:x,tabWidthMm:tw}=d;return t?[[0,0],[w,0],[w,b],[x+tw,b],[x+tw,b+t],[x,b+t],[x,b],[0,b]]:[[0,0],[w,0],[w,b],[0,b]];}
export const signature=(d:DividerSpec)=>JSON.stringify(points(d));
export const variants=Array.from(new Set(dividers.map(signature))).map((key,i)=>({id:`V${String(i+1).padStart(2,'0')}`,spec:dividers.find(d=>signature(d)===key)!,quantity:dividers.filter(d=>signature(d)===key).length*2}));
export const depth=dividers.length*P.sheet+ranks.length*P.gap;
export const layerZ=(i:number)=>i*(P.sheet+P.gap);
export const slots=ranks.map((rank,i)=>({id:`C${String(i+1).padStart(2,'0')}`,rank,front:dividers[i].id,rear:dividers[i+1].id,z:layerZ(i)+P.sheet}));
export const mapping=['A','B'].flatMap(index=>slots.flatMap(s=>(index==='A'?['H','C']:['D','S']).map((suit,j)=>({...s,index,suit,position:j===0?'front':'back',card:s.rank+suit}))));
export const spacerPoints=[[0,0],[72,0],[72,76],[69,76],[69,6],[3,6],[3,76],[0,76]];
export const band={width:72,length:2*12+depth};
