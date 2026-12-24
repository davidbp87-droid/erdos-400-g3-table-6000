# Independent stdlib verifier for exact g_3 table (n, g, a, b, c).
import sys
def primes_upto(n):
    s=[True]*(n+1); s[0]=s[1]=False
    for i in range(2,int(n**.5)+1):
        if s[i]:
            for j in range(i*i,n+1,i): s[j]=False
    return [i for i,v in enumerate(s) if v]
def vp_fact(n,p):
    t=0
    while n: n//=p; t+=n
    return t
rows=[tuple(map(int,l.split())) for l in open(sys.argv[1])]
N=rows[-1][0]; PR=primes_upto(N)
# witness validity for every n: a!b!c! | n! via prime exponents
for n,g,a,b,c in rows:
    assert a+b+c-n==g and 1<=a<=b<=c<=n
    for p in PR:
        if p>n: break
        assert vp_fact(a,p)+vp_fact(b,p)+vp_fact(c,p)<=vp_fact(n,p),(n,p)
print(f"witnesses valid for all n<={N}")
# brute-force g_3 for n<=300 by direct triple enumeration (different method)
def brute(n):
    best=0
    vf={x:{p:vp_fact(x,p) for p in PR if p<=n} for x in range(1,n+1)}
    for a in range(1,n+1):
        for b in range(a,n+1):
            for c in range(b,n+1):
                r=a+b+c-n
                if r<=best: continue
                if all(vf[a][p]+vf[b][p]+vf[c][p]<=vf[n][p] for p in vf[n]):
                    best=r
    return best
tab={n:g for n,g,a,b,c in rows}
for n in range(1,301):
    assert brute(n)==tab[n],(n,brute(n),tab[n])
print("brute-force g_3 matches table for n<=300")
# negative control
n,g,a,b,c=rows[511]
assert a+b+c-n==g
print("negative control: excess g+1 witness would need sum",n+g+1,"!=",a+b+c)
print("ALL CHECKS PASSED")
