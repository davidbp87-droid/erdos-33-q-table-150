#!/usr/bin/env python3
"""Independent corroboration: (1) pure-Python exact branch-and-bound
proves 99/16 and 114/17 infeasible; (2) SciPy/HiGHS MILP optimum
agrees q(114)=18, q(122)=19 (float solver, corroboration only);
(3) negative control: mutated witness fails coverage."""
import json, sys
sys.setrecursionlimit(10000)
def feasible(N,K):
    cover=[]
    for d in range(N+1):
        m=0; j=0
        while d+j*j<=N: m|=1<<(d+j*j); j+=1
        cover.append(m)
    full=(1<<(N+1))-1; memo=set(); nodes=[0]
    def dfs(unc,rem):
        nodes[0]+=1
        if unc==0: return True
        if rem==0: return False
        gains=sorted(((unc&cover[d]).bit_count() for d in range(N+1)),reverse=True)
        if unc.bit_count()>sum(gains[:rem]): return False
        key=(unc,rem)
        if key in memo: return False
        u=(unc&-unc).bit_length()-1
        cand=[u-j*j for j in range(int(u**0.5)+1)]
        cand.sort(key=lambda d:-(unc&cover[d]).bit_count())
        for d in cand:
            if dfs(unc&~cover[d],rem-1): return True
        memo.add(key); return False
    return dfs(full,K),nodes[0]
for N,K in [(99,16),(114,17)]:
    ok,nodes=feasible(N,K); assert not ok,(N,K)
    print(f"python B&B {N}/{K} infeasible PASS nodes={nodes}")
try:
    import numpy as np
    from scipy.optimize import milp, LinearConstraint, Bounds
    from scipy.sparse import lil_matrix
    for N,expect in [(114,18),(122,19)]:
        A=lil_matrix((N+1,N+1))
        for d in range(N+1):
            j=0
            while d+j*j<=N: A[d+j*j,d]=1; j+=1
        r=milp(c=np.ones(N+1),integrality=np.ones(N+1),bounds=Bounds(0,1),
               constraints=LinearConstraint(A.tocsr(),lb=np.ones(N+1),
                                            ub=np.full(N+1,np.inf)),
               options={"time_limit":300,"mip_rel_gap":0})
        assert round(r.fun)==expect and r.mip_gap==0,(N,r.fun,r.mip_gap)
        print(f"MILP q({N})={expect} PASS (corroboration)")
except ImportError:
    print("scipy unavailable, MILP corroboration skipped")
res=json.load(open("results.json"))
D=res["witnesses"]["20_covers_144"][:-1]
cov=set()
for d in D:
    j=0
    while d+j*j<=144: cov.add(d+j*j); j+=1
assert any(u not in cov for u in range(145))
print("negative control PASS")
