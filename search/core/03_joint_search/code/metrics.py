#!/usr/bin/env python3
"""Extra S-box metrics: DU, NL, boomerang uniformity, inverse degree, fixed points, DDT/LAT spectra."""
import sys, numpy as np
def load(res):
    return np.array([int(v) for v in open(res).readline().split()[1:]])
def ddt(S):
    D=np.zeros((256,256),int); X=np.arange(256)
    for a in range(256): D[a]=np.bincount(S[X]^S[X^a],minlength=256)
    return D
def lat(S):
    pc=np.array([bin(i).count('1')&1 for i in range(256)])
    H=1-2*pc[np.bitwise_and.outer(np.arange(256),np.arange(256))]
    L=np.zeros((256,256),int)
    for b in range(256):
        f=1-2*pc[S&b]; L[:,b]=H@f
    return L
def bct(S):
    Si=np.zeros(256,int); Si[S]=np.arange(256); X=np.arange(256); m=0
    for a in range(1,256):
        Sa=S[X^a]
        for b in range(1,256):
            c=np.count_nonzero((Si[S^b]^Si[Sa^b])==a)
            if c>m: m=c
    return m
def degree(S):
    md=99; Mx=0
    for u in range(1,256):
        a=np.array([bin(int(s)&u).count('1')&1 for s in S],dtype=np.uint8)
        for i in range(8):
            idx=np.arange(256)[(np.arange(256)>>i)&1==1]; a[idx]^=a[idx^(1<<i)]
        d=max(bin(x).count('1') for x in range(256) if a[x]); md=min(md,d); Mx=max(Mx,d)
    return md
if __name__=='__main__':
    for res in sys.argv[1:]:
        S=load(res); Si=np.zeros(256,int); Si[S]=np.arange(256)
        D=ddt(S); L=lat(S)
        du=D[1:,:].max(); mw=np.abs(L[:,1:]).max()
        nd=np.count_nonzero(D[1:,:]==du)
        print(f'{res}: DU={du} (#entries={nd}) NL={128-mw//2} BU={bct(S)} deg(S)={degree(S)} deg(S^-1)={degree(Si)} fixed={int((S==np.arange(256)).sum())}')
