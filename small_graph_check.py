# Sanity check on small random graphs: full LC orbit (BFS), max alpha, compared with verify_upper.
# Build first: g++ -O3 -o verify_upper verify_upper.cpp
import random, itertools, subprocess, sys
def lc(adj,v):
    a=list(adj); N=a[v]
    for w in range(len(a)):
        if N>>w&1: a[w]^=N&~(1<<w)
    return tuple(a)
def alpha(adj):
    n=len(adj);best=0
    for S in range(1<<n):
        c=bin(S).count('1')
        if c<=best: continue
        if all(not(adj[v]&S) for v in range(n) if S>>v&1): best=c
    return best
random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 0)
bad=0
for trial in range(60):
    n=random.randint(4,9); p=random.random()
    adj=[0]*n
    for i,j in itertools.combinations(range(n),2):
        if random.random()<p: adj[i]|=1<<j; adj[j]|=1<<i
    adj=tuple(adj); seen={adj}; fr=[adj]
    while fr:
        g=fr.pop()
        for v in range(n):
            h=lc(g,v)
            if h not in seen: seen.add(h); fr.append(h)
    lam=max(alpha(g) for g in seen)
    mat="%d\n"%n+"\n".join(''.join('1' if adj[i]>>j&1 else '0' for j in range(n)) for i in range(n))+"\n"
    def test(K): return 'yes' in subprocess.run(['./verify_upper',str(K),str(trial%2)],input=mat,capture_output=True,text=True).stdout
    ok = test(lam) and not test(lam+1)
    if not ok: bad+=1; print("MISMATCH",n,adj,lam)
print("trials 60, mismatches",bad)
