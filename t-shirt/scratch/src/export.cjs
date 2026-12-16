const fs=require('fs'),cp=require('child_process')
for(const side of ['front','back']){
 let [w,h]=side=='front'?[3600,4200]:[3150,600]
 const g=['lime','bone'].map(k=>fs.readFileSync('src/'+side+'-'+k+'.svg','utf8').match(/<g [\s\S]*<\/g>/)[0].replace('<g ','<g id="'+k+'" ').replace('#000000',k=='lime'?'#C2FA38':'#FFF8E9')).join('\n')
 const svg='<svg xmlns="http://www.w3.org/2000/svg" width="'+w/300+'in" height="'+h/300+'in" viewBox="0 0 '+w+' '+h+'">\n'+g+'\n</svg>\n'
 fs.writeFileSync('print/'+side+'.svg',svg)
 const run=(...a)=>cp.execFileSync('rsvg-convert',[...a,'print/'+side+'.svg'])
 run('-w',side=='front'?'720':'735','-b','#080808','-o','proof/'+side+'.png')
 run('-d','300','-p','300','-o','print/'+side+'.png')
 run('-f','pdf','-o','print/'+side+'.pdf')
}
