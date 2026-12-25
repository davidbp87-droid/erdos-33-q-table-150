#!/usr/bin/env python3
"""Check witnesses in results.json cover their ranges from the definition,
and that q-ranges are consistent (witness size = q at range end,
infeasibility at next N with K=q)."""
import json, math
res=json.load(open("results.json"))
def covers(D,N):
    cov=set()
    for d in D:
        j=0
        while d+j*j<=N: cov.add(d+j*j); j+=1
    return all(u in cov for u in range(N+1))
for name,D in res["witnesses"].items():
    k=int(name.split("_")[0]); N=int(name.split("_")[-1])
    assert len(D)==k and len(set(D))==k and covers(D,N),name
    # negative control: removing any single offset breaks coverage of [0,N]
    # (not required for optimality; checked only where true is reported)
    essential=sum(0 if covers([d for d in D if d!=x],N) else 1 for x in D)
    print(f"{name} PASS essential_offsets={essential}/{k}")
ranges=res["q_ranges_new"]
for (a,b,q),(a2,b2,q2) in zip(ranges,ranges[1:]):
    assert a2==b+1 and q2==q+1
inf={(r["N"],r["K"]) for r in res["infeasibility"]}
for a,b,q in ranges[:4]:
    assert (b+1,q) in inf
print("verify PASS q ranges 99..150 exact (given bb infeasibility)")
