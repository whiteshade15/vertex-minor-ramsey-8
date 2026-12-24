First rows of circulant adjacency matrices (vertex i ~ j iff row[(j-i) mod n] = 1).
Build a full matrix with: python3 circulant_to_matrix.py ROW

n=28 lambda=7  0001110010000010000010011100   distances 3,4,5,8,14
n=27 lambda=7  000111101000000000010111100    distances 3,4,5,6,8
n=26 lambda=7  00111101110000000111011110     distances 2,3,4,5,7,8,9

Graphs of Danielsen-Parker (arXiv:0804.2576, Table 6) whose printed deg(Q) is one too small:
n=23 lambda=6 (printed 5)  00000111110110111110000
n=24 lambda=7 (printed 6)  001001110100100101110010
n=25 lambda=7 (printed 6)  0000011111001100111110000
n=25 lambda=8 (printed 7)  0001100001111111100001100
