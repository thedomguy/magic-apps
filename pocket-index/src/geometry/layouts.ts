import {P,ranks} from './model.js';
export type LayoutId='single'|'two'|'four';
export const suitNames:Record<string,string>={H:'Hearts',C:'Clubs',D:'Diamonds',S:'Spades'};
export const suitSymbols:Record<string,string>={H:'♥',C:'♣',D:'♦',S:'♠'};
export const layoutNames:Record<LayoutId,string>={single:'1 × 52 cards',two:'2 × 26 cards',four:'4 × 13 cards'};
export function layout(id:LayoutId='two'){
 const groups=id==='single'?[['H','C','D','S']]:id==='four'?[['H'],['C'],['D'],['S']]:[['H','C'],['D','S']];
 const perSlot=groups[0].length;
 // Working stock assumptions, not a claim of one universal paper/card thickness.
 const gap=perSlot===4?1.9:perSlot===1?.9:1.2;
 const depth=14*P.sheet+13*gap;
 return {id,name:layoutNames[id],perSlot,gap,depth:+depth.toFixed(2),bandLength:+(24+depth).toFixed(2),freeDepth:+(gap-perSlot*P.cardT).toFixed(2),modules:groups.map((suits,i)=>({id:String.fromCharCode(65+i),suits,count:13*suits.length,slots:ranks.map((rank,j)=>({id:`C${String(j+1).padStart(2,'0')}`,rank,front:`D${String(j).padStart(2,'0')}`,rear:`D${String(j+1).padStart(2,'0')}`,cards:suits.map((suit,k)=>({rank,suit,card:rank+suit,display:rank+suitSymbols[suit],position:k+1}))}))}))};
}
export const layoutOptions=(selected:LayoutId='two')=>Object.entries(layoutNames).map(([id,name])=>`<option value="${id}" ${id===selected?'selected':''}>${name}</option>`).join('');
