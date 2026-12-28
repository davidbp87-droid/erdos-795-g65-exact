# Second, independent implementation: signed subset-product ratios as exact Fractions,
# meet in the middle. Distinct subset products iff no nontrivial signed ratio equals 1.
from fractions import Fraction
import json
A=json.load(open('results.json'))['witness_24_in_65']
def signed_ratios(B):
    out=[(Fraction(1),False)]
    for a in B:
        out=out+[(r*a,True) for r,_ in out]+[(r/a,True) for r,_ in out]
    return out
def has_collision(B):
    m=len(B)//2
    left={}
    for r,nz in signed_ratios(B[:m]): left[r]=left.get(r,False) or nz
    for r,nz in signed_ratios(B[m:]):
        if 1/r in left and (nz or left[1/r]): return True
    return False
assert not has_collision(A); print("verify2 witness24 OK")
B=list(A)
for p,lo in [(67,25),(71,26),(73,27),(79,28),(83,29)]:
    B=B+[p]; assert len(B)==lo and not has_collision(B); print(f"verify2 witness{lo} OK")
for name,C in [("with 1",A+[1]),("dense",list(range(2,26))),("2,4,8",[2,4,8,37,41]),("22=2*11",[2,11,22,37,41])]:
    assert has_collision(C), name; print("verify2 control rejected:",name)
print("VERIFY2 ALL CHECKS PASS")
