const fs=require('fs')
for (let f of ['print/front.png','print/back.png']){
 const b=fs.readFileSync(f)
 const p=Buffer.alloc(21)
 p.writeUInt32BE(9,0);p.write('pHYs',4);p.writeUInt32BE(11811,8);p.writeUInt32BE(11811,12);p[16]=1
 let crc=0xffffffff
 for(let byte of p.subarray(4,17)){crc^=byte;for(let i=0;i<8;i++)crc=(crc>>>1)^((crc&1)?0xedb88320:0)}
 p.writeUInt32BE((crc^0xffffffff)>>>0,17)
 let parts=[b.subarray(0,8)]
 for(let i=8;i<b.length;){let j=i+12+b.readUInt32BE(i),name=b.toString("ascii",i+4,i+8);if(name!=='pHYs')parts.push(b.subarray(i,j));if(name==='IHDR')parts.push(p);i=j}
 fs.writeFileSync(f,Buffer.concat(parts))
}
