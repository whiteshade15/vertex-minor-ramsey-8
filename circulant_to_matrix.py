import sys
s=sys.argv[1];n=len(s);print(n)
for i in range(n): print(''.join(s[(j-i)%n] if i!=j else '0' for j in range(n)))
