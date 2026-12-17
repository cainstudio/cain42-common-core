"""usage: analyse.py dev|final     All tests fixed in PLAN.md. One-sided p values. A task counts only if the first answer found is right on every test grid, list or text."""
import sys,glob,json,random,collections
S=sys.argv[1]; G=['grid','row','numbers','text']; G=[g for g in G if glob.glob(f'results/{S}/sj_{g}.txt')]; B=200000
def rd(arm):
    D={}
    for g in G:
        for l in open(f'results/{S}/{arm}_{g}.txt'): x=l.split(); D[x[1],x[2]]=(x[3],x[4]=='solved=1',x[5]=='found=1',int(x[6][4:]))
    return D
R={a:rd(a) for a in ['none','s','j','sj','all','allprices','alllibrary','off']+[f'{m}shuf{k}' for m in('all','off') for k in range(1,6)]}; K=sorted(R['sj']); assert all(set(R[a])==set(K) for a in R)
at=lambda a,k,b=B:float(R[a][k][1] and R[a][k][3]<=b); hit=lambda a,k,b:R[a][k][2] and R[a][k][3]<=b
V={a:{k:at(a,k) for k in K} for a in R}
V['split']={k:at('s',k,B//2) if hit('s',k,B//2) else at('j',k,B//2) for k in K}       # each part alone, half the work each, first answer counts
V['either-x2']={k:max(V['s'][k],V['j'][k]) for k in K}   # at least one part right, each with the full work
for m in('all','off'):
    V[m+'shuf']={k:sum(V[f'{m}shuf{i}'][k] for i in range(1,6))/5 for k in K}; V[m+'half']={k:at(m,k,B//2) if hit(m,k,B//2) else at('sj',k,B//2) for k in K}
def test(a,b,n=200000):
    f=collections.defaultdict(float)
    for k in K: f[k[0],R['sj'][k][0]]+=V[a][k]-V[b][k]
    d=[x for x in f.values() if x]; t=sum(d); r=random.Random(20261217); p=1.0 if not d else (1+sum(sum(x if r.random()<.5 else -x for x in d)>=t-1e-9 for _ in range(n)))/(n+1)
    fs=list(f.values()); b_=sorted(sum(r.choice(fs) for _ in fs) for _ in range(2000)); return dict(a=a,b=b,difference=round(t,2),interval95=[round(b_[50],2),round(b_[1949],2)],families_changed=len(d),p=round(p,5))
BN=['arc1','concept','arc1d','listfn','sygus']; N=collections.Counter(k[0] for k in K); out={'split':S,'tasks':dict(N),'solved':{}}
print('solved'.ljust(12)+''.join(f'{b}/{N[b]}'.rjust(13) for b in BN)+'        all')
for a in ['none','s','j','split','either-x2','sj','all','allprices','alllibrary','allhalf','allshuf','off','offhalf','offshuf']:
    c=[sum(V[a][k] for k in K if k[0]==b) for b in BN]; out['solved'][a]=dict(zip(BN,c),all=sum(c)); print(a.ljust(12)+''.join(f'{x:13.4g}' for x in c)+f'{sum(c):11.4g}')
H={'H1 one shared search does the work of two':[('sj','s'),('sj','j'),('sj','split')],'H2 memory from other domains helps':[('off','sj'),('off','offshuf')],'H3 memory from all development tasks helps':[('all','sj'),('all','allshuf')]}
T={h:[test(*x) for x in v] for h,v in H.items()}; P={h:max(x['p'] for x in v) for h,v in T.items()}; run=0; order=sorted(P,key=P.get); adj={}
for i,h in enumerate(order): run=max(run,min(1,P[h]*(len(P)-i))); adj[h]=run
for h in H:
    ok=adj[h]<.05 and all(x['difference']>0 for x in T[h]); print(f"\n{h}: {'SUPPORTED' if ok else 'not supported'} (adjusted p={adj[h]:.4f})"); [print('   ',x) for x in T[h]]
    out[h]=dict(supported=ok,adjusted_p=round(adj[h],5),tests=T[h])
out['other']=[test('sj','none'),test('sj','either-x2'),test('allhalf','sj'),test('offhalf','sj'),test('allprices','sj'),test('alllibrary','sj'),test('sj','all'),test('sj','off')]; print('\nOther comparisons (no verdict)'); [print('   ',x) for x in out['other']]
w={a:[sum(R[a][k][2] for k in K),sum(R[a][k][2] and not R[a][k][1] for k in K)] for a in('none','s','j','sj','all','off')}; out['answers_and_wrong']=w; print('\nanswers given, wrong among them:',w)
dev=[l.split() for f in glob.glob('results/dev/sj_*.txt') for l in open(f)]; learn=sum(int(x[6][4:]) for x in dev); gain={m:sum(V[m][k]-V['sj'][k] for k in K) for m in('off','all')}
spent={a:sum(min(B,R[a][k][3]) for k in K) for a in('sj','off','all')}; out['learning']={'steps_to_learn':learn,'steps_per_solved_task':{a:round(spent[a]/max(1,sum(V[a].values()))) for a in spent},'extra_solved':gain}; print('learning cost in steps:',learn,'| steps spent per solved task:',out['learning']['steps_per_solved_task'])
for m in('off','all'):
    save=spent['sj']/max(1,sum(V['sj'].values()))*sum(V[m].values())-spent[m]; out['learning'][m+'_tasks_to_repay']=round(learn/save*len(K)) if save>0 else None; print(f'  {m}: learning repaid after',out['learning'][m+'_tasks_to_repay'],'tasks (None = never at this rate)')
out['curve_sj']={b:sum(at('sj',k,b) for k in K) for b in(1000,10000,50000,100000,200000)}; print('solved by work, joined parts:',out['curve_sj']); json.dump(out,open(f'results/{S}_RESULT.json','w'),indent=1)
