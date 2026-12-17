"""Turn five outside benchmarks into one task format. Task descriptions are never read. usage: convert.py DATADIR OUTDIR
Format: task BENCH NAME FAMILY / const VALUE / train or test, then inputs separated by ; and => output. Values: I n | L a,b,c | G row/row/row (a row is a,b,c)
Each family goes wholly to 'dev' or 'final' by hash, so no family is in both."""
import sys,os,json,glob,re,hashlib,ast
D,O=sys.argv[1:3]; os.makedirs(O,exist_ok=True); out={'dev':[],'final':[]}; count={}
L=lambda v:'L '+','.join(map(str,v)); G=lambda g:'G '+'/'.join(','.join(map(str,r)) for r in g)
def add(bench,name,fam,train,test,consts=()):
    part='final' if int(hashlib.sha256(f'{bench}:{fam}'.encode()).hexdigest(),16)%2 else 'dev'
    out[part].append('\n'.join([f'task {bench} {name} {fam}']+['const '+c for c in consts]+[f"{k} {' ; '.join(i)} => {o}" for k,S in(('train',train),('test',test)) for i,o in S])); count[bench,part]=count.get((bench,part),0)+1
def arc(bench,files,fam):
    for f in files:
        t=json.load(open(f)); one=all(len(x['input'])==1==len(x['output']) for s in('train','test') for x in t[s]); v=(lambda g:L(g[0])) if one else G
        add(bench,os.path.basename(f)[:-5],fam(f),*[[([v(x['input'])],v(x['output'])) for x in t[s]] for s in('train','test')])
name=lambda f:os.path.basename(f)[:-5]
arc('arc1',sorted(glob.glob(D+'/arc1/data/*/*.json')),name)
arc('concept',sorted(glob.glob(D+'/conceptarc/corpus/*/*.json')),lambda f:f.split('/')[-2])
by={}
for f in sorted(glob.glob(D+'/arc1d/dataset/*/*.json'),key=lambda f:hashlib.sha256(name(f).encode()).hexdigest()): by.setdefault(f.split('/')[-2],[]).append(f)
for k in sorted(by): arc('arc1d',by[k][:10],lambda f:f.split('/')[-2])
for f in sorted(glob.glob(D+'/bigbench/bigbench/benchmark_tasks/list_functions/c*/task.json')):
    e=[([L(ast.literal_eval(x['input']))],L(ast.literal_eval(x['target'] if isinstance(x['target'],str) else x['target'][0]))) for x in json.load(open(f))['examples']]; n=f.split('/')[-2]; k=len(e)-3; add('listfn',n,n,e[:k],e[k:])
S=r'"((?:[^"]|"")*)"'; enc=lambda s:L([ord(c) for c in s])
for f in sorted(glob.glob(D+'/sygus_s/*.sl')):
    n=os.path.basename(f)[:-3]; fam=re.sub(r'([-_](long|repeat|small|short))+$','',n)
    if re.search(r'repeat|small|short',n) or (n==fam and os.path.exists(f'{D}/sygus_s/{n}-long.sl')): continue
    s=open(f).read(); ty=re.search(r'\(synth-fun (\S+)\s+\(((?:\s*\(\s*\S+\s+\w+\s*\))*)\s*\)\s*(\w+)',s); fn=re.escape(ty[1]); ar=re.findall(r'\(\s*\S+\s+(String|Int)\s*\)',ty[2]); e=[]; seen=set()
    for m in re.finditer(r'\(constraint \(= \('+fn+r' (.*?)\) (".*?"|-?\d+|true|false)\)\)',s):
        a=re.findall(S+r'|(-?\d+)',m[1]); i=[enc(x[0].replace('""','"')) if not x[1] else 'I '+x[1] for x in a]; o=m[2]
        if o in('true','false') or len(i)!=len(ar) or str(i) in seen: continue
        seen.add(str(i)); e.append((i,enc(o[1:-1]) if o[0]=='"' else 'I '+o))
    g=s[s.index('(synth-fun'):s.index('(constraint')]; c=sorted({x for x in re.findall(S,g)}); 
    if len(e)>=3 and len({o[0] for _,o in e})==1: k=max(2,min(5,len(e)-2 if len(e)>3 else 2)); add('sygus',n,fam,e[:k],e[k:k+20],[enc(x) for x in c])
for p in out: open(f'{O}/{p}.txt','w').write('\n'.join(out[p])+'\n')
for k in sorted(count): print(*k,count[k])
