// First exact program (DFS over one Pauli axis per vertex, restricting the code).
// Usage: lambda FIRST_ROW K  -> "lambda>=K : yes" or "NO". Circulant input.
#include <cstdio>
#include <cstring>
#include <cstdlib>
typedef unsigned u;int n,K;long nodes=0;
// V: dim d vectors (x,z). returns true if an axis choice leaves dim>=K
bool rec(int i,int d,const u*x,const u*z){nodes++; if(d<K)return false; if(i==n)return true;
 int cx=0,cz=0,cy=0;for(int j=0;j<d;j++){int a=x[j]>>i&1,b=z[j]>>i&1;cx|=a;cz|=b;cy|=a^b;}
 if(!cx||!cz||!cy)return rec(i+1,d,x,z);
 if(d==K)return false;
 for(int t=0;t<3;t++){u X[32],Z[32];int p=-1,m=0;
  for(int j=0;j<d;j++){int a=x[j]>>i&1,b=z[j]>>i&1,f=t==0?b:t==1?a:a^b;
   if(f){if(p<0){p=j;continue;}X[m]=x[j]^x[p];Z[m++]=z[j]^z[p];}else{X[m]=x[j];Z[m++]=z[j];}}
  if(rec(i+1,m,X,Z))return true;}
 return false;}
int main(int c,char**v){const char*s=v[1];n=strlen(s);u x[32],z[32];
 for(int i=0;i<n;i++){x[i]=1u<<i;z[i]=0;for(int j=0;j<n;j++)if(s[j]=='1')z[i]|=1u<<((i+j)%n);}
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)if((z[i]>>j&1)!=(z[j]>>i&1)){puts("not symmetric");return 1;}
 K=atoi(v[2]);bool r=rec(0,n,x,z);printf("n=%d lambda>=%d : %s nodes=%ld\n",n,K,r?"yes":"NO",nodes);}
