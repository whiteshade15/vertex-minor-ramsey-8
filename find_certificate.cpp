// Random greedy walk in the LC orbit: looks for a graph with alpha >= K, prints the sequence.
// Usage: find_certificate FIRST_ROW K [seed]
#include <bits/stdc++.h>
using namespace std; typedef unsigned u; int n;
int best_a; u best_set;
void mis(const vector<u>&adj,u cand,u cur,int sz){
  if(!cand){ if(sz>best_a){best_a=sz;best_set=cur;} return;}
  if(sz+__builtin_popcount(cand)<=best_a) return;
  // branch on a vertex of largest degree
  int v=__builtin_ctz(cand),bd=-1; for(u c=cand;c;c&=c-1){int w=__builtin_ctz(c);int d=__builtin_popcount(adj[w]&cand); if(d>bd){bd=d;v=w;}}
  if(bd==0){int s=sz+__builtin_popcount(cand); if(s>best_a){best_a=s;best_set=cur|cand;} return;}
  mis(adj,cand&~adj[v]&~(1u<<v),cur|1u<<v,sz+1);
  mis(adj,cand&~(1u<<v),cur,sz);
}
int alpha(const vector<u>&adj,u&S){best_a=0;best_set=0;mis(adj,(n==32?~0u:(1u<<n)-1),0,0);S=best_set;return best_a;}
void lc(vector<u>&adj,int v){u N=adj[v];for(u c=N;c;c&=c-1){int w=__builtin_ctz(c);adj[w]^=N&~(1u<<w);}}
int main(int argc,char**argv){string s=argv[1];n=s.size();int K=atoi(argv[2]);unsigned seed=argc>3?atoi(argv[3]):1;mt19937 rng(seed);
 vector<u>adj0(n,0);for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(s[j]=='1')adj0[i]|=1u<<((i+j)%n);
 for(long it=0;it<2000000;it++){
  vector<u>adj=adj0;vector<int>seq;u S;int a=alpha(adj,S);
  for(int step=0;step<400;step++){
    // try all LC neighbours, keep a best one (random ties), with some noise
    int bv=-1,ba=-1;vector<int>cands;
    for(int v=0;v<n;v++){vector<u>t=adj;lc(t,v);u T;int b=alpha(t,T);if(b>ba){ba=b;cands.clear();}if(b==ba)cands.push_back(v);}
    int v; if(rng()%4==0) v=rng()%n; else v=cands[rng()%cands.size()];
    lc(adj,v);seq.push_back(v);a=alpha(adj,S);
    if(a>=K){printf("FOUND alpha=%d after %zu LC\nseq:",a,seq.size());for(int x:seq)printf(" %d",x);printf("\nset:");for(int i=0;i<n;i++)if(S>>i&1)printf(" %d",i);printf("\n");return 0;}
  }
  if(it%10==0){fprintf(stderr,"restart %ld\n",it);}
 }
}
