"""Integer bounds on both outgoing branches of the incoming Lagrange saddle."""
from math import isqrt
S = 10**18
L = isqrt(3*S*S)//2

def potential(x):
    # input x, output lower and upper bounds for G(x)-11/4. Fixed point.
    a=x*x
    q=isqrt(a+S*S//4)
    return a//S+2*S*S//(q+1)-11*S//4, a//S+2*S*S//q-11*S//4+2

def branch(sign,steps):
    h=S//steps
    assert h*steps==S
    jl=ju=0
    gl=gu=0
    for i in range(1,10*steps+1):
        x=L+sign*i*h
        al,au=potential(x)
        # error at mesh nodes due to L, |G'| < 40
        al-=40; au+=40
        # G monotone except for its stationary points at -L,0,L
        low=min(al,gl); high=max(au,gu)
        if sign==-1:
            if abs(i*h-2*L)<=h+2: low=0
            if abs(i*h-L)<=h+2: high=max(high,5*S//4)
        # lower bound exact G >= G(L)
        jl+=isqrt(2*S*(jl+max(0,low)))//steps
        # U = max derivative, U^2 <= 2*(ju+high+h*U)
        ju+=(h+isqrt(h*h+2*S*(ju+high)))//steps+1
        gl,gu=al,au
    # u=-1, z=x, v=sign*(sqrt(2*(J+G-G0))-2*sign*x)
    a=isqrt(2*S*(jl+gl)); b=isqrt(2*S*(ju+gu))+1
    vl,vh=(a,b) if sign==1 else (-b,-a)
    vl-=2*(x+1);vh-=2*x
    print(sign, x/S,vl/S,vh/S)
    return vl,vh
if __name__=='__main__':
    a,b=branch(1,10000)
    assert -544*S//1000<a<=b<-541*S//1000
    a,b=branch(-1,10000)
    assert -32*S//1000<a<=b<-29*S//1000
    print("Both branch inequalities certified.")
