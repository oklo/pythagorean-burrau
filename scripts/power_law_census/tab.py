import sys,numpy as np
D={}
for f in sys.argv[1:]:
    for l in open(f):
        l=l.split();D.setdefault((f,float(l[1]),float(l[2])),[]).append(l)
for (f,g,k),L in D.items():
    e=[l for l in L if l[0]=='E'];s=[l for l in L if l[0]=='S'];lost=np.array([[float(x) for x in l[l.index('lost')+1:]] for l in e]).sum(0)/.55
    r=np.array([abs(float(l[6])) for l in s]);z=[l for l in s if l[8]=='1'];ks=np.array([abs(float(l[10])-k) for l in z])
    u=len({(round(float(l[9]),9),round(float(l[10]),9)) for l in z})
    print(f,g,k,'cand',sum(int(l[6]) for l in e),'jump',sum(int(l[10]) for l in e),'res',len(s),'conv',len(z),'distinct',u,'\n   lost% by turn',np.round(100*lost,2),'\n   |s|<.1,.03,.01,.003,.001,1e-4,1e-5',[int((r<c).sum()) for c in(.1,.03,.01,.003,1e-3,1e-4,1e-5)],' |k*-k0|<.1,.03,.01,.003,.001,1e-4,1e-5',[int((ks<c).sum()) for c in(.1,.03,.01,.003,1e-3,1e-4,1e-5)],'min %.1e %.1e'%(r.min(),ks.min()))
