# K/U0 at the first outer turn for primitive integer triples: (4n^2-1,4n,4n^2+1), and general thin triples (p,q) near the branch-2 sign change.
import subprocess,math
from concurrent.futures import ThreadPoolExecutor
def turn(a):
    p,q=a;B=2*p*q/(p*p+q*q);r=[]
    for exe in('./thin','./th_1e-14'):
        o=subprocess.run([exe,repr(B),'0','1','1'],capture_output=True,text=True,timeout=60).stdout.replace('=',' ').split()
        if len(o)<14 or o[1]!='1':return None
        r.append((float(o[7]),float(o[5]),float(o[9]),float(o[11])))
    return p,q,B,r
def show(t,L,k):
    print(t)
    for p,q,B,r in sorted([x for x in L if x],key=lambda x:x[3][0][0])[:k]:
        print("  (%d,%d,%d) B=%.6f K/U0=%.3e (tighter tol %.3e) turn/B=%.4f x/B=%.4f"%(q*q-p*p,2*p*q,q*q+p*p,B,r[0][0],r[1][0],r[0][1],r[0][3]))
if __name__=="__main__":
  with ThreadPoolExecutor(12) as ex:
      fam=[(1,2*n) for n in range(3,151)]
      F=list(ex.map(turn,fam))
      for hi in(10,30,70,150):show("family n<=%d best"%hi,F[:hi-2],1)
      c=[(p,q) for q in range(150,1100) for p in range(int(.01795*q),int(.0192*q)+2) if p>0 and .0180<p/q<.0191 and math.gcd(p,q)==1 and (p+q)%2]
      print("general candidates",len(c));show("general thin triples, 0.0180<u<0.0191",list(ex.map(turn,c)),6)
