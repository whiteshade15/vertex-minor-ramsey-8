# A 28-vertex graph with no 8 independent vertices anywhere in its local-complementation orbit

For a graph G, let λ(G) be the largest independence number of a graph obtained from G by local complementations (at a vertex v, complement the edges among the neighbours of v). Equivalently, λ(G) is the largest k such that the edgeless graph E_k is a vertex-minor of G, and λ(G) = deg Q(G), the degree of the global interlace polynomial (Aigner–van der Holst; Danielsen–Parker).

The vertex-minor Ramsey number R_vm(k) is the least n such that every n-vertex graph G has λ(G) ≥ k (Ascoli et al.; Bae, [arXiv:2604.13434](https://arxiv.org/abs/2604.13434)).

## Result

The circulant graph on 28 vertices with first row

```
0001110010000010000010011100      (i ~ j iff i - j ≡ ±3, ±4, ±5, ±8 or 14 mod 28)
```

has λ = 7. Hence **R_vm(8) ≥ 29**.

| | Bound on R_vm(8) | Source |
|---|---|---|
| Explicit bound | 23 | Bae, arXiv:2604.13434, Corollary 6.3 |
| 25-vertex graph with λ = 7 | 26 | Danielsen–Parker, [arXiv:0804.2576](https://arxiv.org/abs/0804.2576), Table 6 (value corrected below) |
| This work | **29** | 28-vertex circulant above |

Deleting a vertex never increases λ, so the graph also gives 27- and 26-vertex examples. We list two other circulants found earlier in `graphs/README.txt` (26 and 27 vertices, each checked the same way).

## Correction to Table 6 of Danielsen–Parker (2008)

We recomputed every circulant graph listed in Table 6 of [arXiv:0804.2576](https://arxiv.org/abs/0804.2576) (n = 14 to 25). For twelve of them the printed deg(Q) is correct. For four of them it is one too small:

| n | first row | printed deg(Q) | true λ = deg(Q) |
|---|---|---|---|
| 23 | `00000111110110111110000` | 5 | 6 |
| 24 | `001001110100100101110010` | 6 | 7 |
| 25 | `0000011111001100111110000` | 6 | 7 |
| 25 | `0001100001111111100001100` | 7 | 8 |

Each true value is certified by an explicit sequence of local complementations reaching an independent set of that size (`certificates.txt`), and its upper bound is checked by both exact programs below. We did not recompute the non-circulant graphs of the table. Read at face value, the table would give a 25-vertex graph with λ = 6. With the corrected values, the best earlier examples were 23 vertices for λ = 6 and 25 vertices for λ = 7.

## How to check

**Lower bounds (λ ≥ 7)**, pure Python, a few seconds:

```
sh check_all_lower.sh
```

`verify_lower.py` applies the listed local complementations literally and checks that the listed vertices are pairwise non-adjacent.

**Upper bound (λ ≤ 7).** We use the following elementary criterion. Write the code of G as C_G = row space of [I | Γ] in F₂^{2n}, one pair of coordinates (x_v, z_v) per vertex. For each vertex pick one of the three nonzero vectors X = (1,0), Z = (0,1), Y = (1,1) of F₂², and let V_P be the n-dimensional space spanned by these choices. Then

λ(G) ≤ max over the 3^n choices of dim(C_G ∩ V_P).

Proof. Local complementation at v maps C_G onto C_{G*v} by a map acting on each coordinate pair separately: (x, z) ↦ (x, z + x) at the neighbours of v, (x, z) ↦ (x + z, z) at v, identity elsewhere (`lc_is_local.py` checks this on 2,000 random graphs, and it follows from the matrix identity for Γ after local complementation). Such a map permutes {X, Y, Z} at each coordinate, so the right-hand side is the same for all graphs in the orbit. If S is an independent set of G, the rows of [I | Γ] indexed by S lie in V_P for P = X on S and Z elsewhere, so the right-hand side is at least |S|. ∎ (The two sides are in fact equal, but only this inequality is needed.)

Two programs compute the right-hand side exactly, with different algorithms:

- `lambda.cpp` restricts the code coordinate by coordinate (intersection);
- `verify_upper.cpp` adds the chosen vectors to a reduced basis of C_G and tracks rank(C_G + V_P) = 2n − dim(C_G ∩ V_P) (sum). Its vertex order is random when a seed ≥ 2 is given.

```
g++ -O3 -march=native -o lambda lambda.cpp
g++ -O3 -march=native -o verify_upper verify_upper.cpp
./lambda 0001110010000010000010011100 8                                   # prints NO
python3 circulant_to_matrix.py 0001110010000010000010011100 | ./verify_upper 8 13   # prints NO
```

On one core, for n = 28, `lambda` took 3 minutes (5,271,812,091 nodes) and `verify_upper` 28 minutes (5,270,168,976 nodes, random order). For n = 27 and 26, `verify_upper` took 8.5 and 3.5 minutes. `small_graph_check.py` compares `verify_upper` with a full breadth-first enumeration of the LC orbit on 60 random graphs with at most 9 vertices; we ran it on 120 graphs with no mismatch.

## How the graphs were found

`search.cpp` runs the test of `lambda.cpp` on every circulant graph of a given order, one per class under multiplication by units mod n, with a node limit. On 25 vertices, 117 of the 1,692 classes have λ ≤ 7; partial runs found many classes on 26 and 27 vertices, and about ten candidates on 28 vertices, of which one was fully checked. `find_certificate.cpp` finds the lower-bound certificates by a greedy random walk in the orbit.

## Earlier work, and what we did not read

Searched on 24 December 2026: arXiv, Zenodo, GitHub (repositories, issues and pull requests, including the V3R1T4S problem bank). We found no graph on 26 or more vertices with λ ≤ 7, and no explicit bound above Bae's for R_vm(8). We cannot rule out an unpublished or differently named result, for instance in tables of self-dual additive codes or of the peak-to-average power ratio PAR_IHN = 2^λ. If you know one, please open an issue.

- J. H. Bae, [arXiv:2604.13434](https://arxiv.org/abs/2604.13434): R_vm(4) = 11 and explicit lower bounds.
- R. Patel, [Zenodo 24668497](https://zenodo.org/records/24668497): R_vm(5) = 15, with a Lean proof.
- L. E. Danielsen and M. G. Parker, [arXiv:0804.2576](https://arxiv.org/abs/0804.2576) (Table 6) and [arXiv:cs/0504102](https://arxiv.org/abs/cs/0504102) (upper bounds on Λ_n up to n = 21).

## Use of AI

The result was found and checked by AI systems: the programs, the search and this text were produced by Claude (Anthropic) at the request of Cyrus White (whiteshade15), and a second, separate AI session re-checked the 26-, 27- and 28-vertex graphs with its own programs. No human mathematician has reviewed the work. The claims rest on the graphs and certificates, which anyone can check with the programs here or with their own.

## License

Code: MIT. Graphs, certificates and text: CC BY 4.0. Author name for citation: Cyrus White (whiteshade15).
