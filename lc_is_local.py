# Checks on 2000 random graphs that local complementation at v acts on the code
# C_G = rowspace [I | Gamma] coordinate by coordinate: (x,z) -> (x, z+x) at neighbours of v,
# (x,z) -> (x+z, z) at v, identity elsewhere. Expected output: failures 0
import random, itertools
def rank(vs):
    b={};r=0
    for v in vs:
        while v:
            h=v.bit_length()-1
            if h in b: v^=b[h]
            else: b[h]=v; r+=1; break
    return r
random.seed(3); bad=0
for t in range(2000):
    n=random.randint(2,9); A=[[0]*n for _ in range(n)]
    for i,j in itertools.combinations(range(n),2):
        if random.random()<.5: A[i][j]=A[j][i]=1
    v=random.randrange(n); N=[u for u in range(n) if A[v][u]]
    B=[r[:] for r in A]
    for a,b in itertools.combinations(N,2): B[a][b]^=1; B[b][a]^=1
    def row(M,i):  # x bits 0..n-1, z bits n..2n-1
        return (1<<i)|sum(M[i][j]<<(n+j) for j in range(n))
    def f(w):
        x=[w>>u&1 for u in range(n)]; z=[w>>(n+u)&1 for u in range(n)]
        for u in N: z[u]^=x[u]          # neighbours: X -> Y, Z fixed
        x[v]^=z[v]                      # v: Z -> Y, X fixed
        return sum(x[u]<<u for u in range(n))|sum(z[u]<<(n+u) for u in range(n))
    img=[f(row(A,i)) for i in range(n)]; tgt=[row(B,i) for i in range(n)]
    if not(rank(img)==n and rank(img+tgt)==n): bad+=1
print("failures", bad)
