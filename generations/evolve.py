"""Generational engine, development version. A solver's genome is an ordered list of local rules. An editor proposes changes; a change is kept if practice tasks say so.
usage: evolve.py SEED PROPOSALS_PER_GENERATION GENERATIONS MODE   MODE: fixed (editor never changes) | learn (editor learns which proposals worked)"""
import sys,random,subprocess,json,collections,os,hashlib
FN="self left right up down col row colback rowback colodd rowodd times isodd mirrorcol mirrorrow swapped near4 near8 runlen size hidden prevfull nextfull abovefull belowfull rowfull colfull biggest commonest rowfirst colfirst".split()
OPS=['add','drop','extend','shrink','change','depth','swap']; STEPS=1000
class World:
    def __init__(s,seed,src='dev_all.txt'):
        T=['task '+t for t in open(src).read().split('task ')[1:]]; s.r=random.Random(f'split{seed}'); f=collections.defaultdict(list)
        for t in T: h=t.split('\n')[0].split(); f[h[1],h[3]].append(t)
        s.part={}
        for b in sorted({k[0] for k in f}):
            k=sorted(x for x in f if x[0]==b); s.r.shuffle(k)
            for i,x in enumerate(k): s.part[x]='P' if i%2 else 'V'
        s.dir=f'run/{os.getpid()}'; os.makedirs(s.dir,exist_ok=True)
        for p in 'PV': open(f'{s.dir}/{p}.txt','w').writelines(t for x in sorted(f) if s.part[x]==p for t in f[x])
        s.cache={}; s.evals=0; s.work=0
    def run(s,g,p,steps=STEPS):
        k=(json.dumps(g),p,steps)
        if k not in s.cache:
            open(f'{s.dir}/m.txt','w').writelines(f"rule {d} {' '.join(f)}\n" for d,f in g); o=subprocess.run(['./g',f'{s.dir}/{p}.txt',f'{s.dir}/m.txt',str(steps),'jr'],capture_output=True,text=True,check=True).stdout.split('\n')[:-1]; s.evals+=1
            S=W=0; ok=[]; n=collections.Counter(l.split()[1]+l.split()[3] for l in o)
            for l in o: x=l.split(); w=1/n[x[1]+x[3]]**.5; S+=w*(x[4]=='solved=1'); W+=w*(x[4]=='solved=0' and x[5]=='found=1'); s.work+=int(x[6][4:]); ok.append((x[1],x[2],x[4]=='solved=1'))
            s.cache[k]=(S-.5*W,ok)
        return s.cache[k]
class Editor:
    def __init__(s): s.f={x:1. for x in FN}; s.o={x:1. for x in OPS}
    def copy(s): e=Editor(); e.f=dict(s.f); e.o=dict(s.o); return e
    def feat(s,r,no): c=[x for x in FN if x not in no]; return r.choices(c,[s.f[x] for x in c])[0]
    def propose(s,g,r):
        while True:
            o=r.choices(OPS,[s.o[x] for x in OPS])[0]; h=[(d,list(f)) for d,f in g]; used=[]
            if o=='add' and len(h)<8:
                f=['self'] if r.random()<.8 else []
                for _ in range(r.randint(1,3)): x=s.feat(r,f); f.append(x); used.append(x)
                h.insert(r.randint(0,len(h)),(r.choice([1,4,7]),f))
            elif not h: continue
            else:
                i=r.randrange(len(h)); d,f=h[i]
                if o=='drop': h.pop(i)
                elif o=='extend' and len(f)<5: x=s.feat(r,f); f.append(x); used.append(x)
                elif o=='shrink' and len(f)>1: f.pop(r.randrange(len(f)))
                elif o=='change': f.pop(r.randrange(len(f))); x=s.feat(r,f); f.append(x); used.append(x)
                elif o=='depth': h[i]=(r.choice([x for x in(1,4,7,60) if x!=d]),f)
                elif o=='swap' and len(h)>1: j=r.randrange(len(h)); h[i],h[j]=h[j],h[i]
                else: continue
            h=[(d,f) for d,f in h]
            if h!=g: return h,o,used
    def learn(s,log):
        for o,used,gain in log:
            s.o[o]*=.98; 
            for x in used: s.f[x]*=.95
            if gain>0:
                s.o[o]+=.5
                for x in used: s.f[x]+=1
        s.f={x:max(.1,v) for x,v in s.f.items()}; s.o={x:max(.1,v) for x,v in s.o.items()}
def generation(w,g,e,r,n):
    best=w.run(g,'P')[0]; log=[]; keep=[]
    for i in range(n):
        h,o,used=e.propose(g,r); v=w.run(h,'P')[0]; gain=v-best-.01*(sum(len(f) for _,f in h)-sum(len(f) for _,f in g)); log.append((o,used,gain))
        if gain>1e-9: g,best=h,v; keep.append((i,o,round(v,2)))
    return g,log,keep
if __name__=='__main__':
    seed,n,G,mode=int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]),sys.argv[4]; w=World(seed); r=random.Random(f'edit{seed}'); g=[(60,['self'])]; e=Editor(); c=lambda g,p:sum(x[2] for x in w.run(g,p)[1])
    print('G0 solved: practice',c(g,'P'),'held-out types',c(g,'V'),flush=True); hand=[(60,['self']),(4,['self','left','right']),(4,['self','size']),(4,['self','hidden']),(4,['self','prevfull','nextfull']),(4,['self','times'])]; print('hand-picked rules: practice',c(hand,'P'),'held-out types',c(hand,'V'))
    for k in range(1,G+1):
        h,log,keep=generation(w,g,e,r,n); pv,cv=w.run(g,'V')[0],w.run(h,'V')[0]
        print(f'G{k}: practice {c(h,"P")} held-out types {c(h,"V")} score {pv:.2f}->{cv:.2f} kept {len(keep)}',json.dumps(h),flush=True)
        if cv>=pv-1e-9: g=h
        else: print('   not promoted: worse on held-out types')
        if mode=='learn': e.learn(log)
    print('evaluations',w.evals,'steps',w.work)
