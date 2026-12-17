"""Verdicts for the generational test. usage: final.py RESULTS.tsv TASKFILE|-   Standard library only.
Unit 1: one lineage (one-sided sign-flip test). Unit 2: task types (bootstrap), because all lineages are scored on the same tasks.
Supported = corrected p below 0.05 AND the task-type interval lies above zero."""
import sys,random,collections,statistics as st
X=collections.defaultdict(lambda:collections.defaultdict(list)); WK=collections.defaultdict(list); WR=collections.defaultdict(list)
for l in open(sys.argv[1]):
    s,a,k,d,so,wr,w,g,b=l.rstrip('\n').split('\t'); X[a,int(k)][int(s)].append(b); WK[a,int(k)].append(int(w)); WR[a,int(k)].append(int(wr))
K=max(k for a,k in X); S=sorted(X['A.original',0]); assert all(sorted(X[a])==S for a in X),'a lineage is missing'
types=[l.split()[1]+':'+l.split()[3] for l in open(sys.argv[2]) if l.startswith('task ')] if sys.argv[2]!='-' else None
def per(a,s): B=X[a][s]; return [sum(b[i]=='1' for b in B)/len(B) for i in range(len(B[0]))]
def flip(x):
    r=random.Random(1); o=sum(x); N=100000; return (1+sum(sum(v if r.random()<.5 else -v for v in x)>=o-1e-12 for _ in range(N)))/(N+1)
def bo(x): r=random.Random(2); m=sorted(st.fmean(r.choices(x,k=len(x))) for _ in range(5000)); return m[125],m[4874]
def tb(T):
    g=collections.defaultdict(float)
    for t,v in zip(types,T): g[t]+=v
    g=list(g.values()); r=random.Random(3); m=sorted(sum(r.choices(g,k=len(g))) for _ in range(5000)); return m[125],m[4874]
def cmp(a,b):
    D=[[x-y for x,y in zip(per(a,s),per(b,s))] for s in S]; x=[sum(d) for d in D]; lo,hi=bo(x); T=[st.fmean(c) for c in zip(*D)] if types else None
    return st.fmean(x),lo,hi,flip(x),tb(T) if types else None,sum(v>1e-9 for v in x),sum(v<-1e-9 for v in x)
E,O=('A.evolving',K),('A.original',0); T=[('G1 Later generations solve more than the original',E,O),('G2 They are still improving in the second half',E,('A.evolving',K//2)),('G3 Building on the last generation beats starting over',E,('A.restart',K)),('E1 The evolved editor is a better improver',('B.evolved',0),('B.original',0)),('E2 What it learned matters: evolved beats its own scrambled copy',('B.evolved',0),('B.shuffled',0)),('E3 It beats the original given all the work',('B.evolved',0),('B.allwork',0))]
R=[cmp(a,b) for _,a,b in T]; adj={}; m=0
for r,i in enumerate(sorted(range(len(R)),key=lambda i:R[i][3])): m=max(m,min(1,R[i][3]*(len(R)-r))); adj[i]=m
def show(n,r,p,v=True):
    t=f'task types [{r[4][0]:+.2f}, {r[4][1]:+.2f}]' if r[4] else 'task types not used in rehearsal'; ok=p<.05 and (r[4] is None or r[4][0]>0)
    print(f'{n}: {r[0]:+.2f} tasks [{r[1]:+.2f}, {r[2]:+.2f}], {t}, better {r[5]} worse {r[6]} of {len(S)}, p {p:.4f}'+(f'  {"SUPPORTED" if ok else "not supported"}' if v else ''))
print(len(S),'lineages,',K,'generations'); g=cmp(('B.informed',0),('B.original',0)); show('C1 gate: the test can see a better editor',g,g[3])
for i,(n,_,_) in enumerate(T): show(n,R[i],adj[i])
print('No verdict:'); [show(n,(r:=cmp(a,b)),r[3],False) for n,a,b in (('evolving editor - fixed editor',E,('A.fixed',K)),('hand-picked rules - last generation',('A.hand',0),E))]
print('\narm, generation, mean solved, mean wrong, mean million steps of learning')
for a in sorted(X): print(f'{a[0]:12} {a[1]} {st.fmean(sum(per(a,s)) for s in S):7.2f} {st.fmean(WR[a]):6.2f} {st.fmean(WK[a])/1e6:7.1f}')
