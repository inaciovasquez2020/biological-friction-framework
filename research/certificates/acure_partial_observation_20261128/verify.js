"use strict";
function verify(){
  const req=(ok,msg)=>{if(!ok)throw Error("FAIL "+msg)};
  // All polynomial calculations use integers at a common positive scale.
  const P=([x,y,z,w])=>{const H=x*z-y*y,T=x*w-y*z,D=y*w-z*z;return [H,2n*H-T,H-T+D]};
  const Q=496n*1000n*32n;
  const center=[Q,Q/2n,5n*Q/16n,7n*Q/32n];
  let corners=0,gradientChecks=0;
  for(let j=0n;j<=100n;j++){
    const e=j*Q/10000n;
    const low=[center[0]-e,center[1]+e,center[2]-e,center[3]+e];
    const minima=P(low);
    req(minima[0]*16n===Q*Q-37n*e*Q,"H formula");
    req(minima[1]*32n===2n*Q*Q-179n*e*Q,"G formula");
    req(minima[2]*256n===3n*Q*Q-496n*e*Q,"F formula");
    for(let mask=0;mask<16;mask++){
      const t=center.map((x,i)=>x+((mask>>i)&1?e:-e));
      const [x,y,z,w]=t;
      req(z>=0n&&x>=0n&&y>=0n&&2n*z-w>0n&&-4n*y+z<0n&&2n*x+y>0n&&z-w>0n&&-2n*y+z+w<0n&&x+y-2n*z>0n&&y-x<0n,"gradient signs");
      gradientChecks++;
      req(P(t).every((v,i)=>v>=minima[i]),"corner minima");
      corners++;
    }
  }
  const e=3n*Q/496n;
  const y=[center[0]-e,center[1]+e,center[2]-e,center[3]+e];
  req(P(y)[2]===0n&&P(y)[0]>0n&&P(y)[1]>0n,"critical threshold");
  // Witness matrix entries with common denominator B; state with denominator 496.
  const B=493n*493n*22n;
  const a=251n*(B/493n),b=B,c=11935n*(B/243049n),d=9761n*(B/10846n);
  req(a+d===31n*B/22n&&a*d-b*c===9n*B*B/22n,"witness trace determinant");
  let v=493n,o=0n,den=496n;
  for(let k=0;k<4;k++){
    req(v*Q===y[k]*den,"witness observation "+k);
    [v,o]=[a*v+b*o,c*v+d*o];den*=B;
  }
  // For integer matrix entries divided by 4, certify an exact rational lower
  // bound on rho using the characteristic polynomial. Check y_n >= bc/2 L^(n-2).
  let matrices=0,checks=0;
  for(let a=0n;a<=8n;a++)for(let b=1n;b<=8n;b++)for(let c=1n;c<=8n;c++)for(let d=0n;d<=8n;d++){
    matrices++;
    let L=0n; // lower Perron bound in units of 1/4
    for(let l=0n;l<=16n;l++)if(2n*l<=a+d||l*l-(a+d)*l+a*d-b*c<=0n)L=l;
    let v=1n,o=0n;
    for(let k=1;k<=16;k++){
      [v,o]=[a*v+b*o,c*v+d*o];
      if(k>=4&&k%2===0){req(2n*v>=b*c*L**BigInt(k-2),"even horizon");checks++;}
    }
  }
  return {corners,gradientChecks,matrices,checks,witness:"PASS",status:"COMPUTATION_PASS_EXACT_INTEGER_SCOPED"};
}
console.log(JSON.stringify(verify()));
