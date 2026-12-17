"""Second implementation, in Python, written separately from core.cpp. It re-runs every printed program and decides itself whether the task is solved.
usage: check_answers.py TASKS RESULTS...   exit 1 on any disagreement"""
import sys,re
from collections import Counter,deque
class No(Exception): pass
def need(c):
    if not c: raise No()
def val(s):
    if s[0]=='I': return int(s[2:])
    row=lambda r:[int(x) for x in r.split(',') if x]
    return row(s[2:]) if s[0]=='L' else [row(r) for r in s[2:].split('/')]
def tasks(f):
    T={};t=None
    for l in open(f):
        l=l.rstrip('\n')
        if l.startswith('task '): x=l.split(); t={'tr':[],'te':[]}; T[x[1],x[2]]=t
        elif l[:6] in('train ','test I','test L','test G'):
            k,r=l.split(' ',1); i,o=r.split(' => '); t['tr' if k=='train' else 'te'].append(([val(x) for x in i.split(' ; ')],val(o)))
    return T
def mode(s,hi):
    need(s); c=Counter(s); b=(max if hi else min)(c.values()); return next(x for x in s if c[x]==b)
def rect(g): need(g and g[0] and all(len(r)==len(g[0]) for r in g)); return len(g),len(g[0])
def small(s,n=10**6): need(all(abs(x)<=n for x in s)); return s
def cum(s):
    r=[]; t=0
    for x in s: t+=x; r.append(t)
    return small(r)
def holes(s):
    s=list(s); p=None
    for i,x in enumerate(s):
        if x:
            if p is not None and s[p]==x:
                for j in range(p+1,i): s[j]=x
            p=i
    return s
def cut(s,k):
    g=[[]]
    for x in s:
        if x==k: g.append([])
        else: g[-1].append(x)
    need(1<len(g)<=60); return g
def runs(s):
    need(s); g=[]
    for x in s:
        if g and g[-1][-1]==x: g[-1].append(x)
        else: g.append([x])
    need(len(g)<=60); return g
def objs(g):
    H,W=rect(g); seen=set(); out=[]
    for i in range(H):
        for j in range(W):
            if g[i][j] and (i,j) not in seen:
                q=deque([(i,j)]); seen.add((i,j)); o=[]
                while q:
                    a,b=q.popleft(); o.append((a,b))
                    for x in range(a-1,a+2):
                        for y in range(b-1,b+2):
                            if 0<=x<H and 0<=y<W and g[x][y] and (x,y) not in seen: seen.add((x,y)); q.append((x,y))
                out.append(o)
    need(out); return out
def pick(g,big):
    O=objs(g); n=(max if big else min)(map(len,O)); o=next(o for o in O if len(o)==n); a=[p[0] for p in o]; b=[p[1] for p in o]; S=set(o)
    return [[g[i][j] if (i,j) in S else 0 for j in range(min(b),max(b)+1)] for i in range(min(a),max(a)+1)]
def crop(g):
    H,W=rect(g); R=[i for i in range(H) if any(g[i])]; C=[j for j in range(W) if any(g[i][j] for i in range(H))]; need(R); return [r[C[0]:C[-1]+1] for r in g[R[0]:R[-1]+1]]
def fall(g):
    H,W=rect(g); cols=[[g[i][j] for i in range(H) if g[i][j]] for j in range(W)]; cols=[[0]*(H-len(c))+c for c in cols]; return [[cols[j][i] for j in range(W)] for i in range(H)]
def inside(g):
    H,W=rect(g); q=deque((i,j) for i in range(H) for j in range(W) if (i in(0,H-1) or j in(0,W-1)) and not g[i][j]); out=set(q)
    while q:
        i,j=q.popleft()
        for x,y in((i+1,j),(i-1,j),(i,j+1),(i,j-1)):
            if 0<=x<H and 0<=y<W and not g[x][y] and (x,y) not in out: out.add((x,y)); q.append((x,y))
    return [[-1 if not g[i][j] and (i,j) not in out else g[i][j] for j in range(W)] for i in range(H)]
def at(s,i): need(0<=i<len(s)); return s[i]
def idx(s,k,lo=0,hi=0): need(lo<=k<=len(s)-hi); return k
def eq(a,b): need(len(a)==len(b)); return zip(a,b)
def lim(s,n): need(len(s)<=n); return s
def swap(s,p,r):
    need(p); o=[];i=0
    while i<len(s):
        if s[i:i+len(p)]==p: o+=r;i+=len(p)
        else: o.append(s[i]);i+=1
    return lim(o,900)
def ne(s): need(s); return s
def num(x,n=99999): need(abs(x)<=n); return x
def bigger(g,k): H,W=rect(g); need(2<=k<=10 and H*k<=30 and W*k<=30); return [[x for x in r for _ in range(k)] for r in g for _ in range(k)]
def chop(s,k): need(k>=1 and s and len(s)%k==0); return lim([s[i:i+k] for i in range(0,len(s),k)],60)
def join(g,k):
    o=[]
    for i,r in enumerate(g): o+=([k] if i else [])+r
    return lim(o,900)
def turn(g): rect(g); return [list(c) for c in zip(*g)]
def beside(a,b): o=[x+y for x,y in eq(a,b)]; need(all(len(r)<=60 for r in o)); return o
def uniq(s):
    o=[]
    for x in s:
        if x not in o: o.append(x)
    return o
def read(s): need(0<len(s)<=6 and all(48<=c<=57 for c in s)); return int(''.join(map(chr,s)))
def gg(a,b,f): return [[f(x,y) for x,y in eq(p,q)] for p,q in eq(a,b)]
def rng(n): need(0<=n<=200); return list(range(n))
def fill(x,n): need(0<=n<=60); return [x]*n
def shift(s,k): n=len(s); need(abs(k)<=n); return [s[i-k] if 0<=i-k<n else 0 for i in range(n)]
def turnby(s,k): ne(s); k%=len(s); return s[k:]+s[:k]
def rows(s,k): need(1<=k<=30 and s); return [list(s) for _ in range(k)]
def mod(s,k): need(k>=2); return [x%k for x in s]
def add(s,k): need(abs(k)<100000); return [x+k for x in s]
F=dict(rev=lambda s:s[::-1],sort=sorted,uniq=uniq,tail=lambda s:ne(s)[1:],init=lambda s:ne(s)[:-1],cumsum=cum,diff=lambda s:(need(len(s)>1),[b-a for a,b in zip(s,s[1:])])[1],evens=lambda s:s[::2],odds=lambda s:s[1::2],
 counts=lambda s:[s.count(x) for x in s],rank=lambda s:[sorted(set(s)).index(x) for x in s],holes=holes,rim=lambda s:[0 if 0<i<len(s)-1 and s[i-1]==x==s[i+1] else x for i,x in enumerate(s)],
 smooth=lambda s:[s[i-1] if 0<i<len(s)-1 and s[i-1]==s[i+1] else x for i,x in enumerate(s)],right=lambda s:[0]+ne(s)[:-1],upper=lambda s:[x-32 if 97<=x<=122 else x for x in s],lower=lambda s:[x+32 if 65<=x<=90 else x for x in s],
 digits=lambda s:[x for x in s if 48<=x<=57],letters=lambda s:[x for x in s if 65<=x<=90 or 97<=x<=122],take=lambda s,k:s[:idx(s,k)],drop=lambda s,k:s[idx(s,k):],push=lambda s,k:s+[k],cons=lambda k,s:[k]+s,cat=lambda a,b:lim(a+b,900),
 without=lambda s,k:[x for x in s if x!=k],only=lambda s,k:[x for x in s if x==k],above=lambda s,k:[x for x in s if x>k],below=lambda s,k:[x for x in s if x<k],addall=add,mulall=lambda s,k:small([x*k for x in s]),modall=mod,same=lambda s,k:[int(x==k) for x in s],
 shift=shift,turnby=turnby,fill=fill,range=rng,over=lambda a,b:[y or x for x,y in eq(a,b)],plus=lambda a,b:small([x+y for x,y in eq(a,b)]),mask=lambda a,b:[x if y else 0 for x,y in eq(a,b)],swap=swap,replace=lambda s,a,b:[b if x==a else x for x in s],
 len=len,first=lambda s:ne(s)[0],last=lambda s:ne(s)[-1],max=lambda s:max(ne(s)),min=lambda s:min(ne(s)),sum=lambda s:num(sum(s),10**6),most=lambda s:mode(s,1),least=lambda s:mode(s,0),at=at,find=lambda s,k:(need(k in s),s.index(k))[1],count=lambda s,k:s.count(k),
 add=lambda a,b:num(a+b),sub=lambda a,b:num(a-b),mul=lambda a,b:num(a*b),half=lambda a:int(a/2),show=lambda a:[ord(c) for c in str(a)],read=read,cut=cut,runs=runs,chop=chop,flat=lambda g:lim([x for r in g for x in r],900),join=join,grev=lambda g:g[::-1],turn=turn,
 gtail=lambda g:(need(len(g)>1),g[1:])[1],ginit=lambda g:(need(len(g)>1),g[:-1])[1],gtake=lambda g,k:g[:idx(g,k,1)],gdrop=lambda g,k:g[idx(g,k,0,1):],guniq=uniq,gsort=lambda g:sorted(g,key=len),gcat=lambda a,b:lim(a+b,30),beside=beside,glen=len,row=at,lastrow=lambda g:ne(g)[-1],
 longest=lambda g:max(ne(g),key=len),rowset=rows,crop=crop,gover=lambda a,b:gg(a,b,lambda x,y:y or x),gsame=lambda a,b:gg(a,b,lambda x,y:x if x==y else 0),gonly=lambda g,k:[[x if x==k else 0 for x in r] for r in g],gwithout=lambda g,k:[[0 if x==k else x for x in r] for r in g],
 bigger=bigger,fall=fall,bigobj=lambda g:pick(g,1),smallobj=lambda g:pick(g,0),inside=inside)
def parse(s):
    t=re.findall(r"\(|\)|\{|\}|'[^']*'|[^\s(){}']+",s); p=0
    def r():
        nonlocal p
        x=t[p]; p+=1
        if x=='(':
            l=[]
            while t[p]!=')': l.append(r())
            p+=1; return l
        if x=='{': l=r(); p+=1; return l
        return x
    e=r(); assert p==len(t); return e
def ev(e,inp,X=None):
    if isinstance(e,str):
        if e=='X': return X
        if e[:2]=='IN': return inp[int(e[2:])]
        if e[0]=='#': return int(e[1:])
        return [int(x) for x in e[1:-1].split('.') if x]
    if e[0]=='each': return [F[e[1]](r) for r in ne(ev(e[2],inp,X))]
    if e[0]=='eachitem': return [ev(e[1],inp,r) for r in ne(ev(e[2],inp,X))]
    return F[e[0]](*[ev(x,inp,X) for x in e[1:]])
def flat(v): return [x for r in v for x in r] if v and isinstance(v[0],list) else v
def shape(v): return [len(r) for r in v] if v and isinstance(v[0],list) else len(v)
def verdict(t,prog):
    """(fits every example, right on every test)"""
    e=parse(prog)
    def all_(es,f):
        try: return all(f(i)==o for i,o in es)
        except No: return False
    if e[0]!='symbols': f=lambda i:ev(e,i); return all_(t['tr'],f),all_(t['te'],f)
    m={}
    try:
        for i,o in t['tr']:
            v=ev(e[1],i)
            if shape(v)!=shape(o): return False,False
            for a,b in zip(flat(v),flat(o)):
                if m.setdefault(a,b)!=b: return False,False
        def f(i): v=ev(e[1],i); g=lambda r:[m[x] for x in r]; return [g(r) for r in v] if v and isinstance(v[0],list) else g(v)
        return True,all(f(i)==o for i,o in t['te'])
    except (No,KeyError): return False,False
if __name__=='__main__':
    T=tasks(sys.argv[1]); bad=n=0
    for f in sys.argv[2:]:
        seen=set()
        for l in open(f):
            x=l.rstrip('\n').split(' ',7); k=(x[1],x[2]); assert k in T and k not in seen; seen.add(k)
            if x[5]=='found=0':
                if x[4]!='solved=0': bad+=1; print('claims a solution without a program',k)
                continue
            n+=1; a,b=verdict(T[k],x[7][5:])
            if not a or b!=(x[4]=='solved=1'): bad+=1; print('DISAGREE',f,k,a,b,l[:200])
        if seen!=set(T): bad+=1; print('tasks missing in',f,len(T)-len(seen))
    print(n,'programs re-run,',bad,'disagreements'); sys.exit(bad>0)
