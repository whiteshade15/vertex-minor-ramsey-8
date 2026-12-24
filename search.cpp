// Search circulant graphs on n vertices for lambda <= K-1 (same test as lambda.cpp).
// Usage: search n K part nparts [node_limit]; one graph per class up to multipliers.
// Prints SURVIT (lambda <= K-1) or INDECIS (node limit reached) for non-rejected rows.
#include <bits/stdc++.h>
using namespace std; typedef unsigned u; int n,K; long nodes,LIM;
int rec(int i,int d,const u*x,const u*z){ if(++nodes>LIM) return 2; if(d<K)return 0; if(i==n)return 1;
 int cx=0,cz=0,cy=0;for(int j=0;j<d;j++){int a=x[j]>>i&1,b=z[j]>>i&1;cx|=a;cz|=b;cy|=a^b;}
 if(!cx||!cz||!cy)return rec(i+1,d,x,z);
 if(d==K)return 0;
 for(int t=0;t<3;t++){u X[32],Z[32];int p=-1,m=0;
  for(int j=0;j<d;j++){int a=x[j]>>i&1,b=z[j]>>i&1,f=t==0?b:t==1?a:a^b;
   if(f){if(p<0){p=j;continue;}X[m]=x[j]^x[p];Z[m++]=z[j]^z[p];}else{X[m]=x[j];Z[m++]=z[j];}}
  int r=rec(i+1,m,X,Z); if(r) return r;}
 return 0;}
int main(int c,char**v){n=atoi(v[1]);K=atoi(v[2]);int part=atoi(v[3]),np=atoi(v[4]);LIM=c>5?atol(v[5]):4000000000L;
 int h=n/2; vector<int> mult; for(int m=2;m<n;m++) if(__gcd(m,n)==1) mult.push_back(m);
 long cnt=0;
 for(u mask=1; mask<(1u<<h); mask++){
   // bit d-1 of mask: distance d is an edge (d = 1..h)
   auto canon=[&](u ms){u best=ms; for(int m:mult){u t=0; for(int d=1;d<=h;d++) if(ms>>(d-1)&1){int e=(long)d*m%n; if(e>h) e=n-e; t|=1u<<(e-1);} best=min(best,t);} return best;};
   if(canon(mask)!=mask) continue;
   if((cnt++)%np!=part) continue;
   string s(n,'0'); for(int d=1;d<=h;d++) if(mask>>(d-1)&1){s[d]='1';s[n-d]='1';}
   u x[32],z[32]; for(int i=0;i<n;i++){x[i]=1u<<i;z[i]=0;for(int j=0;j<n;j++)if(s[j]=='1')z[i]|=1u<<((i+j)%n);}
   nodes=0; int r=rec(0,n,x,z);
   if(r!=1) {printf("%s %s nodes=%ld\n",s.c_str(),r==0?"SURVIT":"INDECIS",nodes);fflush(stdout);}
 }
 fprintf(stderr,"part %d done, %ld classes\n",part,cnt);
}
