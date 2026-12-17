"""Build shared memory from solved tasks only. usage: learn.py OUT [--only BENCH,..] [--not BENCH] [--shuffle SEED] RESULTS...
Memory = a price for each step (often used is cheap) and a library (parts seen in solutions of at least two task families, with one hole X).
--shuffle: control with the same prices dealt to the wrong steps and the same number of library items, of the same sizes, built from random steps."""
import sys,re,math,random,collections
a=sys.argv[1:]; out=a.pop(0); only=None; no=set(); sh=None
while a and a[0].startswith('--'):
    k,v=a.pop(0),a.pop(0)
    if k=='--only': only=set(v.split(','))
    if k=='--not': no=set(v.split(','))
    if k=='--shuffle': sh=int(v)
src=open(__file__.replace('learn.py','core.cpp')).read(); SIG=dict(re.findall(r'def\("(\w+)", "([A-Z]+>[A-Z])"',src)); SIG.update(bigobj='G>G',smallobj='G>G')
def parse(s):
    t=re.findall(r"\(|\)|'[^']*'|\{[^}]*\}|[^\s(){}']+",s); p=0
    def r():
        nonlocal p
        x=t[p]; p+=1
        if x!='(': return x
        l=[]
        while t[p]!=')': l.append(r())
        p+=1; return l
    return r()
def fix(e):   # an item run on every row: rewrite as nested 'each' when every step takes one sequence
    if isinstance(e,str): return e
    if e[0]=='eachitem':
        b=parse(e[1][1:-1]); arg=fix(e[2])
        def w(x): return arg if x=='X' else ['each',x[0],w(x[1])] if isinstance(x,list) and len(x)==2 else None
        def ok(x): return x is not None and (isinstance(x,str) or all(ok(y) for y in x))
        y=w(b); return y if ok(y) else ['?']
    return [fix(x) for x in e]
txt=lambda e:e if isinstance(e,str) else '('+' '.join(map(txt,e))+')'
steps=lambda e:0 if isinstance(e,str) else 1+sum(steps(x) for x in e[1:])
def typ(e): 
    if isinstance(e,str): return 'I' if e[0]=='#' else '?'
    if e[0]=='each': return {'L':'G','I':'L'}.get(SIG[e[1]][-1])
    return SIG[e[0]][-1] if e[0] in SIG else '?'
def subs(e):
    yield e
    if not isinstance(e,str):
        for x in e[1:]: yield from subs(x)
def holes(e):
    for h in {txt(x):x for x in subs(e) if x is not e and not (isinstance(x,str) and x[0]=='#') and not(isinstance(x,str) and x in SIG)}.values():
        def rep(x): return 'X' if txt(x)==txt(h) else x if isinstance(x,str) else [x[0]]+[rep(y) for y in x[1:]]
        yield rep(e)
def need(e,par='X'):   # type wanted at the hole, or None if it is used in two ways
    s=set()
    def w(x):
        if isinstance(x,str): return
        if x[0]=='each':
            if x[2]=='X': s.add('G')
            w(x[2]); return
        for y,t in zip(x[1:],SIG[x[0]]): 
            if y=='X': s.add(t)
            w(y)
    w(e); return s.pop() if len(s)==1 else None
cnt=collections.Counter(); fam=collections.defaultdict(set); n=0
for f in a:
    for l in open(f):
        x=l.rstrip('\n').split(' ',7)
        if x[4]!='solved=1' or (only and x[1] not in only) or x[1] in no: continue
        e=fix(parse(x[7][5:])); n+=1; seen=set()
        for s in subs(e):
            if isinstance(s,str) or '?' in txt(s): continue
            if s[0]=='symbols': continue
            cnt[s[1] if s[0]=='each' else s[0]]+=1
            for h in holes(s):
                t=txt(h)
                if 2<=steps(h)<=4 and 'IN' not in t and "'" not in t and 'symbols' not in t and t not in seen and need(h): seen.add(t); fam[t].add((x[1],x[3]))
N=sum(cnt.values()); M=len(SIG); grp=collections.defaultdict(list)
for x in SIG: grp[SIG[x]].append(x)
# a step is compared only with steps of the same signature, and a small sample moves its price little (prior of 4 uses per step)
price={x:max(2,min(5,round(3-math.log2((cnt[x]+4)/(sum(cnt[y] for y in grp[SIG[x]])/len(grp[SIG[x]])+4))))) for x in SIG}
items=sorted([(t,v) for t,v in fam.items() if len(v)>=2],key=lambda q:(-len(q[1]),q[0]))[:60]; L=[(max(3,5-int(math.log2(len(v)))),need(parse(t)),t) for t,v in items]
if sh is not None and '--keepitems' not in sys.argv:
    r=random.Random(sh); k=sorted(price); v=[price[x] for x in k]; price={}
    for g in grp.values():
        w=[max(2,min(5,round(3-math.log2((cnt[x]+4)/(sum(cnt[y] for y in g)/len(g)+4))))) for x in sorted(g)]; r.shuffle(w); price.update(zip(sorted(g),w)); new=[]
    def rnd(want,size):
        for _ in range(2000):
            e,t='X',None
            first=r.choice('LG'); cur=first; ok=True
            for i in range(size):
                c=[s for s in SIG if s[0]!='?' and SIG[s].split('>')[0][0]==cur and set(SIG[s].split('>')[0][1:])<={'I'}]
                if not c: ok=False; break
                s=r.choice(c); e=[s,e]+['#'+str(r.randint(0,3)) for _ in SIG[s].split('>')[0][1:]]; cur=SIG[s][-1]
            if ok: return first,txt(e)
    for p,fr,t in L: f2,t2=rnd(fr,steps(parse(t))); new.append((p,f2,t2))
    L=new
with open(out,'w') as o:
    for s in sorted(price): o.write(f'price {s} {price[s]}\n')
    for p,fr,t in L: o.write(f'item {p} {fr} {t}\n')
print(out,'from',n,'solved tasks:',len(L),'library items')
