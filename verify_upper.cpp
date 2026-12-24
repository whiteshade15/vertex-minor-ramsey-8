// Exact upper-bound check for lambda(G), written independently of lambda.cpp.
// The graph state code of G is C = row space of [I | Gamma] in F2^{2n} (dim n).
// A choice of one Pauli axis P_i in {X, Z, Y} per vertex spans V_P (dim n).
// dim(C ∩ V_P) = 2n - rank(C + V_P). We compute whether max over the 3^n choices
// reaches K by adding the P_i one by one to a reduced basis (rank never
// decreases) and pruning when rank > 2n - K. Dominance: if some P_i already lies
// in the span, only that choice is explored.
// Input: n, then n rows of 0/1 (adjacency matrix). Args: K [order-seed].
// Output: "max dim >= K : oui" (yes) or "NON" (no). lambda(G) <= this max.
#include <bits/stdc++.h>
using namespace std; typedef unsigned long long U;
int n,K; long nodes=0; vector<int> ord;
struct B{U piv[64];int r;};
// reduce v by the basis
static inline U red(const B&b,U v){for(int k=63;k>=0;k--) if((v>>k&1)&&b.piv[k]) v^=b.piv[k]; return v;}
static inline void ins(B&b,U v){ // v reduced, nonzero
  int k=63-__builtin_clzll(v); b.piv[k]=v; b.r++; }
// bit i = X part of vertex i, bit n+i = Z part
bool rec(int t,const B&b){ nodes++;
  if(b.r>2*n-K) return false;
  if(t==n) return true;
  int i=ord[t]; U P[3]={1ULL<<i, 1ULL<<(n+i), (1ULL<<i)|(1ULL<<(n+i))};
  U R[3]; for(int c=0;c<3;c++){R[c]=red(b,P[c]); if(!R[c]) return rec(t+1,b);}
  if(b.r+1>2*n-K) return false;
  for(int c=0;c<3;c++){B nb=b; ins(nb,R[c]); if(rec(t+1,nb)) return true;}
  return false;}
int main(int argc,char**argv){ K=atoi(argv[1]); int mode=argc>2?atoi(argv[2]):0;
  cin>>n; vector<string> A(n); for(auto&s:A)cin>>s;
  for(int i=0;i<n;i++){ if(A[i][i]!='0'){puts("loop");return 1;} for(int j=0;j<n;j++) if(A[i][j]!=A[j][i]){puts("not symmetric");return 1;}}
  ord.resize(n); for(int i=0;i<n;i++) ord[i]= mode==0? n-1-i : i;  // default: reverse of lambda.cpp order; seed >= 2: random order
  if(mode>=2){ mt19937 g(mode); shuffle(ord.begin(),ord.end(),g); }
  B b; memset(&b,0,sizeof b);
  for(int i=0;i<n;i++){ U v=1ULL<<i; for(int j=0;j<n;j++) if(A[i][j]=='1') v|=1ULL<<(n+j); v=red(b,v); if(!v){puts("error");return 1;} ins(b,v);}
  bool r=rec(0,b); printf("n=%d max dim >= %d : %s (nodes %ld)\n",n,K,r?"yes":"NO",nodes);}
