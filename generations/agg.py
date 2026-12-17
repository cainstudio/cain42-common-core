import sys,collections,statistics as st
for f in sys.argv[1:]:
    D=collections.defaultdict(dict); 
    for l in open(f): x=l.rstrip('\n').split('\t'); D[x[1],int(x[2])][int(x[0])]=(int(x[3]),int(x[4]),int(x[7]))
    base={'A':D['A.original',0],'B':D['B.original-editor',0]}; print(f,'seeds',len(base['A']))
    for k in sorted(D):
        b=base[k[0][0]]; d=[D[k][s][0]-b[s][0] for s in D[k]]; m=st.mean(d); se=st.stdev(d)/len(d)**.5
        print(f'  {k[0]:26s} G{k[1]}  solved {st.mean(v[0] for v in D[k].values()):6.2f}  wrong {st.mean(v[1] for v in D[k].values()):5.2f}  v original {m:+.2f} ± {1.96*se:.2f}  steps M {st.mean(v[2] for v in D[k].values())/1e6:.0f}')
