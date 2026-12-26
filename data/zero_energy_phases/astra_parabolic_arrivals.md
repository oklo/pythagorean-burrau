# Parabolic arrivals in the rectilinear Sitnikov problem

## Findings and scope

Let \(K\) be the intercepts modulo one binary period whose zero-energy arrivals cross the centre infinitely often. **Whether \(|K|=0\) remains open**, even for the whole oscillatory part of \(K\). Write \(H_j\) for the maximum of \(|z|\) between successive regular zeros, and use the time units and intercept \(a\) of (3)–(4) of [P](astra_escape_intervals.md). Dimension below is Hausdorff dimension in the **arrival parameter**. A change to fractions of a cycle makes no difference.

* For some finite \(H_*\), the set in \(K\) with **all sufficiently late** \(H_j>H_*\) has dimension strictly less than 1. In particular it has length zero. More precisely
  \[
     \dim_H\{a\in K:H_j\longrightarrow\infty\}=3/5.
  \]
  The **bounded** trapped set and the set with \(\limsup H_j=\infty\), \(\liminf H_j<\infty\) each contain a subset of dimension strictly greater than \(3/5\). These are lower bounds on the respective sets, with no positive-length assertion. The orbits used for the lower bounds are in the length-zero region of the first result.
* Section 5 also gives a single first-escape arc, a \(t^{-2/3}\) two-sided bound for the duration tail of first returning excursions, and an asymptotically uniform return law near every fixed finite-crossing parabolic departure.
* The key inputs are a one-crossing transversality estimate, a two-end boundary value problem for long flights, and a way to handle analytic tangencies to the stable graphs, including the possibility of a whole arc of coincidence. Sections 1–5 give the proofs. The transversality comparison uses a short rational sum. I also use P's near-collision theorem, with a fresh integer check of the branch inequalities.
* Sections 6–8 referee the stable-curve proposal, prove a different, orbit-by-orbit sufficient criterion, and describe remaining difficulties and counterexamples. In particular on compact regular returns, a **positive finite limiting exponent along the incoming tangent** suffices for a null set. Section 8 also excludes in length all precompact regular crossing tails with a uniformly hyperbolic omega limit, including possible stable tangencies. There are versions of the forward test for polynomial growth and singular maps. No invariant distribution on the arriving curve is assumed.
* Section 9 certifies the elliptic orbit **and nonzero twist**. Section 10 gives an arithmetic consequence without assuming almost-sure escape. Even allowing unlimited time and unlimited large excursions, a bounded number of short excursions before a brake is excluded in density one, in the precise sense there.

I use P §§2–4 for the incoming analytic curve, its reverse, finite-time continuation, and the triple-collision alternative. For arithmetic I use the transfer and distribution results of P with the qualifications in [the second review](astra_second_referee.md). I did not re-certify the large escape windows or use their numerical bounds to prove the dimension results. All new computer checks and their roles are specified below. No network resources were used.

## 1. The one-crossing parabolic connection

Put \(T=\pi/2,\ L=T/2,\ d(t)=r(t)^2/4\). Time zero is apocentre. Write
\[
 f(t,y)=-2y(y^2+d(t))^{-3/2}=-y g(t,y).
\]
For a regular crossing at time \(t\) let \(V(t)\) be the initial upward speed of a positive monotone outgoing parabolic leg.

**Lemma.** This speed exists, is unique and analytic locally away from binary collisions. For \(0<t<L\),
\[
 V(t)>V(-t),\qquad V'(0)>0.
\]
Thus up to reflection and time translation by a period there is exactly one parabolic-to-parabolic orbit with one crossing. It crosses at apocentre and the two parabolic curves meet transversely there.

**Existence and regularity.** Sufficiently small speeds turn. For example, while positive, \(y\le vs\) at elapsed time \(s\). For small \(v\) the coefficient \(g\) is at least 4 up to time 1 on a still outward leg. Comparison with the sine solution forces a turn by \(\pi/4\) (use the Wronskian). Sufficiently large speeds pass the open escape test by P §8. Turning at positive height is open and there is no singularity on a still outward leg after launch. The remaining alternative between these two open sets is a parabolic leg by P §2. For two different speeds, as long as the faster solution \(y_2\) exceeds \(y_1>0\), the derivative of \(y_2'y_1-y_1'y_2\) is strictly positive by decrease of \(g\) in height. Hence their ratio increases from a value greater than 1, impossible for two parabolic legs.

The speed variation \(J\) has \(J(0)=0,J'(0)=1\), and \(J''=f_y J\). The same ratio argument uses \(f_y+g>0\) to give \(J/y\ge 1/V(t)\). Thus this variation is transverse to the outgoing parabolic curve, whose intercept variation at fixed time tends to zero at infinity by P §2. Flowing the analytic tail graph back to the regular crossing and using the implicit function theorem proves the claimed regularity. In this use of the tail graph the finite segment remains positive after launch by transversality at zero and compactness away from it.

**Sign comparison.** At elapsed time \(s\) let \(x,y\) be the two parabolic legs starting at \(t,-t\), respectively. Both satisfy
\[
 \frac{2}{(y^2+1/4)^{1/4}}\le y'\le\frac{2}{\sqrt y},
 \quad y\le(3s)^{2/3},\quad
 s\le \frac{y}{2}(y^2/3+1/4)^{1/4}.
\]
Integrate the force out to infinity in height, then the reciprocal speed, using concavity for the last inequality. In particular each height exceeds .25 at .10, .354 at .15 and 1.54 at \(L\).

Set \(A(s)=f(t+s,\cdot)[x,y]\), the first divided difference, using the derivative on the diagonal. We have \(A+g(t+s,x)>0\) for \(s>0\), by subtracting the linear function of slope \(-g(t+s,x)\). Also \(A\ge0\) after .15 since \(2(.354)^2>1/4\). Take a positive solution \(w''=Aw\) nonincreasing after .15, normalized by \(w(L)=1\). Such a solution on the tail follows by solving with values 1 at .15 and 0 at an endpoint tending to infinity, passing to a limit and renormalizing. The approximants are nonnegative, decreasing, convex, with slopes bounded on the initial end by the equation and their bounds on a fixed interval. The limit is strictly positive by uniqueness. Continuing backwards, \(w'x-wx'\) is negative at .15 and has positive derivative wherever \(w>0\). This keeps \(w/x\) decreasing in forward time and gives \(w(0)>0\) by the strict Wronskian inequality at zero. Consequently
\[
 w(s)\ge\min(s/.15,1)\ (0<s<L),\qquad w(s)\le1\ (s\ge L)
\]
by concavity of \(x\). Near \(t=0\), \(w(0)\) is bounded above uniformly. Indeed \(A\) is uniformly bounded on \([0,L+1]\) by the regular launch and the height estimates, and \(w'(L)\) is bounded using \(0<w\le1\) on \([L,L+1]\).

For \(D=x-y\),
\[
 D''-AD=f(t+s,y)-f(s-t,y).
\]
Integrate the Wronskian with \(w\) to infinity. The terminal term vanishes since \(D,D'\to0\) by the parabolic asymptotes and \(w,w'\) are bounded there. Thus
\[
 w(0)(V(t)-V(-t))=3\int_0^\infty
 w y [d(s-t)-d(s+t)] (y^2+\xi)^{-5/2}\,ds,
\]
where \(\xi\) is intermediate between the two values of \(d\) (equivalently use the averaged derivative).

Here is a quantitative lower bound. Write \(b=\min(t,L-t)\) and \(e=\min(s,L-s)\) for \(s\in[0,L]\). Globally the absolute difference of the two values of \(d\) is at most \(b\), by symmetry, periodicity and \(|d'|\le1/2\). On \([0,L]\),
\[
 d(s-t)-d(s+t)\ge .87 b e .
\]
Indeed \(-d'(q)=\sin\psi\cos\psi\ge .87\min(q,L-q)\) for \(0<q<L\). For \(\psi\le .43\) use \(q\le\psi\) and \(\sin(2\psi)/2\ge\psi-2\psi^3/3\). From .43 to \(\pi/4\) use monotonicity and \(L/2<.393\). For larger \(\psi\) use \(p=\pi/2-\psi\), \(L-q\le p^3/3\) and \(\sin(2p)/2\ge2p/\pi\). After folding into \([0,L]\) the difference integrates \(-d'\) on an interval of length \(2\min(b,e)\) with centre at distance \(\max(b,e)\) from the nearer endpoint. Concavity of the tent function gives average at least half its central value.

After division by \(3b\), the integral's first half-cycle contributes **more than .075**. On \([.10,.785]\) replace \(y/(y^2+1/4)^{5/2}\) by its value at \((3s)^{2/3}\), since it decreases for \(y\ge.25\). Use 685 intervals of length .001, lower endpoint for the weight bound, right endpoint for this decreasing function and the smaller endpoint value for the tent of base .785. [single.py](single.py) checks the sum by rounding the positive cube and square roots up, flooring each final summand on a \(10^{-14}\) grid. See [single.log](single.log). The remaining tail can cost at most
\[
 \int_L^\infty y^{-4}ds
 \le \frac{(1+1/(4\cdot1.54^2))^{1/4}}{5\cdot1.54^{5/2}}<.070 .
\]
The script also checks this bound and the three lower height tests. The strict margin proves the sign and, by the uniform bound on \(w(0)\) near zero, the strict derivative. Incoming speed is \(V(-t)\) by reversal. This proves the lemma.

**Collision input used below.** At a first triple collision, approaching regular solutions either escape or acquire arbitrarily many zeros in arbitrarily short time, along a subsequence. This is P §3.3, including the case of a sequence of finite initial states converging on a regular prefix of the collision orbit. The proof there starts at a fixed saddle entry and needs no specific incoming parametrization. [saddles.py](saddles.py) and [saddles.log](saddles.log) reproduce the scalar inequalities (9) using the recursion of P §3.2. Here the square root in the potential is bounded directly from the integer square of the scaled coordinate. The 40-unit allowance covers truncating the equilibrium, and the possible maximum at zero is included. On the first negative-branch step the exact initial minimum is used as on the positive one. I only need the dichotomy, not the identification of which branch does what.

## 2. Isolating the high passages

Use the integer label \(k\) for a zero in the gap \(((k-1/2)T,(k+1/2)T)\). An adjacent label difference \(n\) is nonnegative. It tends to infinity precisely when the intervening maximum tends to infinity. Indeed, on a returning leg of maximum \(H\), outward speed is at most \(2/\sqrt y\), by (6) of P, and the time to rise is at least \(H^{3/2}/3\). Conversely \(g\ge 2/(H^2+1/4)^{3/2}\) bounds time between zeros from above by sine comparison.

If the two label differences on either side of a zero tend to infinity, the state near that zero, after translation by \(kT\) and sign choice, converges to the connection in §1. Here are compactness details, since a zero approaching a binary collision could otherwise spoil this assertion.

Take the inward hit of a fixed large radius \(R_0\) before the zero. Speeds are bounded by \(2/\sqrt{R_0}\) and bounded below away from zero by integrating the minimum force from \(R_0\) to \(2R_0\). The time still to go to zero is bounded since the inward speed increases. Extract a limit on this section, with the binary times now fixed. Its past is an incoming parabolic leg. In fact on each compact backward interval the legs are monotone, stay beyond \(R_0\), and have monopole energy at most zero, since the preceding turns recede to infinite time. The limit cannot stop moving out in reversed time, stays regular, and goes to infinity with zero limiting speed. The collision alternative of §1 rules out a first triple anywhere on the limiting finite continuation through the central passage and thereafter. There is no escape on the sequence and at most one zero in any fixed window about the central zero for large indices. The limiting central zero is therefore regular, and the limiting orbit stays outward after it, again with nonpositive monopole energy. Indeed the next turn recedes to infinity. Apply §1. This subsequence argument proves uniform closeness for both label differences sufficiently large, on **any fixed compact time window** about \(kT\).

Choose a fixed large integer \(m\) and let \(B=mT\). On the connection take the heights at \(\pm B\) equal to \(R>10\). At time \(kT\) use an oriented state, with the sign chosen so the zero in its gap is upward. In a neighborhood of the connection the analytic flow to \(\pm B\) defines two pairs of coordinates
\[
 (X_+,P_+)=(z(B),z'(B)),\qquad
 (X_-,P_-)=(-z(-B),z'(-B))
\]
in translated time. These are local analytic diffeomorphisms. The negative side uses outward speed in backward time. On either tail let \(p(X)\) be outward parabolic speed at this fixed binary phase. It is the same analytic graph on both ends by symmetry and P §2, taking \(m\) sufficiently large. The central coordinates
\[
       u=P_+-p(X_+),\qquad v=P_--p(X_-)
\]
are analytic coordinates by §1, since passage between a crossing section and a fixed-time section is a local diffeomorphism. The origin is the connection. In particular
\[
   \partial_v X_+(0,0)\ne0,\qquad \partial_u X_-(0,0)\ne0 .
\]
Here and in §§3–5, \(v\) denotes a **gap from the incoming parabolic graph**. Elsewhere we use physical speed when indicated. Small real neighborhoods have exactly one zero in the central window, in its correct gap. The initial parabolic curve through the connection has \(v=0\), with \(u\) a regular analytic local parameter by P §2 and transversality.

## 3. A long flight with two prescribed heights

Let \(D=(n-2m)T\) tend to infinity. Join heights \(X,Y\) close to \(R\) at times 0 and \(D\), staying high, by \(h''=f(t,h)\). Write
\[
       p_D(X,Y)=h'(0),\qquad -h'(D)=p_D(Y,X).
\]
The second equality follows by reversal. The facts needed are

1. The high arc exists uniquely for real endpoints. These velocity functions extend to a **fixed** complex bidisc about \((R,R)\), uniformly bounded, with \(p_D(X,Y)\to p(X)\) there locally uniformly with derivatives.
2. On a smaller fixed bidisc,
\[
 |\partial_Y p_D|\le C D^{-5/3},
 \qquad \partial_Y p_D\ge c D^{-5/3}\quad\text{for real endpoints}.
 \tag{3.1}
\]
Constants are independent of large \(n\). Real estimates also hold for endpoints in any fixed compact interval of heights greater than 2, with adjusted constants.

**Real arc.** Minimize the integral of \(h'^2/2+2/\sqrt{h^2+d(t)}\) with fixed ends, extending the potential below a fixed height \(>1\) below both ends by its tangent line. This is a convex \(C^1\) potential, decreasing in height. The kinetic term gives strict convexity and compactness of bounded action sequences in the uniform topology with weak \(H^1\) compactness. The Euler equation gives strict concavity of the minimizer, so the extension is unused. Conversely any high solution is the minimizer. There is an interior turn for large \(D\), since otherwise acceleration has magnitude bounded below on the compact height range, inconsistent with a bounded monotone segment of this duration. Its maximum \(H\) tends to infinity for the same reason (use the midpoint concavity bound). On each side of it
\[
 c(1/h-1/H)\le h'^2\le 4(1/h-1/H).
\]
This follows by integrating the force in height. Thus each side has duration comparable to \(H^{3/2}\), and \(H\asymp D^{2/3}\). The speeds at the endpoints are bounded. On fixed initial intervals as \(D\to\infty\) the same parabolic limit argument as in §2 gives \(p_D\to p\). This also applies on the reversed end.

**Uniform complex dependence.** Fix the real arc \(h_0\) with both endpoints \(R\). Let \(q=f_y(t,h_0)>0\), comparable with \(h_0^{-3}\). Invert \(\partial_t^2-q\) with zero endpoints. For forcing \(q b\) its inverse has sup norm at most \(\|b\|_\infty\) by the maximum principle (apply it to every rotated real part). Homogeneous extension of complex endpoint increments has norm at most the maximum of their moduli. For \(h=h_0+\eta\) add to this extension the inverse applied to
\[
 f(t,h_0+\eta)-f(t,h_0)-q\eta .
\]
On a small fixed sup ball of radius \(\rho\), the expression divided by \(q\) has Lipschitz constant \(O(\rho/R)\), since \(|f_{yy}|\le C h_0^{-4}\) on the complex tube with the positive branch continued. Hence this is a uniform contraction for sufficiently small endpoint discs. It gives a holomorphic solution in the two heights by iteration. Boundedness of endpoint derivatives in time follows from integrating the equation over a unit interval at each end, using the bounded real speeds there. This formula also gives holomorphy of those derivatives. Normal families and the identity theorem (one variable at a time on real open intervals) now give the claimed convergence with derivatives. This proof complexifies endpoint heights only. Physical time stays real at binary cusps.

**Transmission estimate.** For the resulting real or complex arc put \(Q=f_y(t,h)\). If \(J''=QJ,\ J(0)=0,\ J'(0)=1\), then \(\partial_Y p_D=1/J(D)\) by variation with the left end fixed. Shrink the discs so \(\Re Q>0\). The modulus of \(J\) satisfies \(|J|''\ge(\Re Q)|J|\) away from zeros, starts with derivative 1 and therefore has no later zeros. It dominates the real fundamental solution for \(\Re Q\) by scalar comparison. It suffices to estimate real fundamental solutions for \(q_1=\Re Q\), including real endpoints.

On \(1\le s\le D/2\) measured from **either** end,
\[
       \int_1^{D/2} s\,|q_1(s)-4/(9s^2)|\,ds\le C.             \tag{3.2}
\]
For details, on the growing part from that end, up to half the real maximum, the integrated force gives
\[
 |h_0'|^2=\frac4{h_0}\big(1+O(h_0/H+h_0^{-2})\big)
\]
with the parenthesis bounded below positively. Integrate the inverse speed to get
\(s=h_0^{3/2}/3+O(1+h_0^{5/2}/H)\), using fixed starting heights. This applies throughout \(1\le s\le c_0D\) for a sufficiently small fixed \(c_0>0\), with \(h_0\asymp s^{2/3}\). Since \(q_1=4/h_0^3+O(h_0^{-4})\), the integrand there is bounded by
\(C(s^{-1}+ (s/D)^{2/3}+s^{-2/3})/s\).
On \([c_0D,D/2]\) the real height is comparable to \(D^{2/3}\) by concavity and the corresponding estimates from both ends. This proves (3.2), also if the reference arc is taken at other fixed real endpoints in a compact interval as above.

For a real fundamental solution \(j\) from that end define \(\ell=j'+j/(3s)\). Positivity and convexity give \(j\le s j'\), and
\[
    (\log\ell)'=\frac1{3s}+(q_1-4/(9s^2))j/\ell .
\]
Initial bounds at 1 are uniform by bounded coefficients. Hence \(\ell\asymp s^{1/3}\), \(j'\asymp s^{1/3}\) and \(j\asymp s^{4/3}\) up to the midpoint. The Wronskian there of the solutions from opposite ends, both started with unit inward derivative, has absolute value comparable to \(D^{5/3}\) (the two products add). It equals the left solution's terminal value. This proves (3.1).

## 4. Coding the high tail and bounding its dimension

At consecutive central states \((u,v),(u',v')\), sign changes between crossings are already included in the two end charts. With \(X=X_+(u,v),\ Y=X_-(u',v')\), matching requires exactly
\[
 u=p_D(X,Y)-p(X),\qquad v'=p_D(Y,X)-p(Y).                     \tag{4.1}
\]
The joined real orbit is regular with no intervening zero. Conversely an actual sufficiently high passage between these charts satisfies (4.1) by concavity and uniqueness.

Fix small complex coordinate discs of radius \(r_0\) within the charts, shrinking again as needed. For every \(n\ge N\) with \(N\) sufficiently large, solve (4.1) for
\[
            u=F_n(v,u'),\qquad v'=G_n(v,u').
\]
Indeed the right sides in (4.1) tend to zero in \(C^1\) on the closed polydisc by §3. Iteration in \(u,v'\) is a uniform contraction. Both outputs have norm \(<r_0/10\), and all first derivatives can be made \(<1/10\). In addition
\[
 |(F_n)_{u'}|,\ |(G_n)_v|\le C n^{-5/3},\qquad
 |(F_n)_{u'}|\ge c n^{-5/3}\quad\text{on real inputs}.          \tag{4.2}
\]
For example write \(a,b\) for the first right side's derivatives in \(X,Y\), and \(c_1,d_1\) for the second's. The determinant of the implicit system is
\((1-a X_u)(1-d_1Y_{v'})-b c_1 X_uY_{v'}=1+o(1)\).
The numerator for \((F_n)_{u'}\) is exactly \(bY_{u'}\), and for \((G_n)_v\) it is \(c_1 X_v\). Apply (3.1) and §2.

For an infinite word \(\omega=(n_0,n_1,\ldots)\), \(n_i\ge N\), and prescribed \(v_0\), impose these equations simultaneously at all indices. They are a contraction in the sup norm on the product of closed discs for the unknowns \(u_j,v_{j+1}\), \(j\ge0\). Thus the starting points are a single graph
\[
                       u_0=\phi_\omega(v_0)
\]
holomorphic in the disc, real on its real diameter, with Lipschitz constant at most 1 (compare two solutions using the contraction and the input difference). All real points give the prescribed future, and conversely every orbit remaining in the charts with this itinerary lies on the graph. Prefixing a symbol \(n\) maps a tail graph \(\phi\) to the solution of \(u=F_n(v,U),\ U=\phi(G_n(v,U))\). Hence on this family it contracts graph sup distances by at most
\[
                    C_2 n^{-5/3}.                            \tag{4.3}
\]
Indeed the \(U\) differences cost at most \(10/9\) times graph distance. Use the sup norm on the complex disc.

For any \(d_0>3/5\) choose \(N\) large enough that
\(\sum_{n\ge N}(C_2 n^{-5/3})^{d_0}<1\) with all factors \(<1\). Cover by all words of length \(j\). Products in (4.3) times \(2r_0\) bound diameters, so the graph family has Hausdorff dimension at most \(d_0\).

**Pullback to the original curve.** It matters that the orbit may have made arbitrarily many previous short excursions. Fix a central label \(k\) preceded by a gap of at least \(N\) labels, and followed only by differences at least \(N\). Take \(N\) also so large that **every** zero flanked by such gaps has both coordinates of modulus \(<r_0/4\), by §2. Use finitely or countably many local intervals of the lifted parameter line where the regular prefix to \(kT\) gives analytic \(u(a),v(a)\) with moduli \(<r_0/2\). The crossing orientation is fixed locally. The equation to impose is
\[
                  E_\omega(a)=u(a)-\phi_\omega(v(a))=0 .
\]
No such equation can hold identically on a neighborhood of a qualifying arrival. To see this, continue an interval of identity with the same central label, orientation, preceding crossing labels and future word, keeping the central chart in \(|u|,|v|<r_0/2\). These conditions hold locally if there is identity, by the graph construction (including the core on the negative-time side) and persistence of the finite past. At a finite endpoint a first triple collision is impossible. The number of zeros up to any fixed time is uniformly bounded by the fixed gap list and the uniform incoming tail on compact sets of lifts, and no member escapes. Apply §1. Regularity now makes the crossing list persist on each fixed set of complete binary gaps, by simplicity and nonvanishing at their boundaries. In particular the endpoint has the entire prescribed list, so §2 puts the central state **strictly inside** the chart. The state at the endpoint is the limit of the states with the specified sign. The analytic identity extends there and across, contradicting maximality. An interval equal to the whole real line is impossible since very late arrivals have no zero in the specified central gap. This argument is why the preceding large gap was required.

At a zero of finite order \(l\), use the equation \(E_\omega^{(l-1)}=0\) on a small real interval where \(|E_\omega^{(l)}|\ge c>0\). On compact subintervals Cauchy estimates on the graph disc and the chain rule bound differences of the first \(l-1\) derivatives by a constant times graph distance. Two solutions in the same interval with the same lower bound and order therefore have parameter distance bounded by that constant divided by \(c\) times graph distance, by the mean value theorem applied to the first equation of order \(l-1\). Use countably many rational subintervals, lower bounds, orders, labels and prefix charts. The arrival set so obtained has dimension at most \(d_0\) even with tangencies. Mere real uniform convergence of graphs would not suffice for this step.

Taking e.g. \(d_0=4/5\) proves the first length-zero assertion by §2 for some fixed \(H_*\). Taking \(d_0\downarrow3/5\), with \(N\) allowed to increase, gives the upper bound \(3/5\) when heights tend to infinity.

## 5. Lower bounds and actual trapped arrivals

Here are details ensuring that the coding gives arrival sets of the stated sizes. Restrict to the **first** central passage, set \(v=0\), and use \(u\) as incoming coordinate. Its small real interval is genuinely on the arrival curve, with no previous crossing, by the construction of the chart. All the coded points lie there for \(N\) large, and the coordinate change is bi-Lipschitz on a smaller closed interval. The following separation estimates hold on the entire real graph diameter, after fixing the discs sufficiently small and then \(N\) sufficiently large.

* At the first symbol, any two graphs starting with \(n<j\) have vertical distance at a common \(v\) at least \(c_3 n^{-5/3}\). In fact in the longer flight, at elapsed time \(D_n=(n-2m)T\) from the left endpoint the height is at least \(R+\delta\) for a fixed \(\delta>0\), whereas all chart endpoints are within \(\delta/2\) of \(R\). To arrange this, use the strict rise of the parabolic leg from \(R\) over time \(T\), shrink the endpoint range, use convergence on the first and last time intervals of length \(T\), and apply concavity on the intervening interval. At its own starting height \(X_j\) the longer flight thus has speed at least \(p_{D_n}(X_j,R+\delta)\) by comparison of high solutions. This comparison also follows from positivity of the divided difference of the force on the high region and the maximum principle. The shorter flight at its own \(X_n\) has speed at most \(p_{D_n}(X_n,R+\delta/2)\). Subtract the parabolic graph in each case. The difference at common \(X_j\) is bounded below by (3.1), and changing \(X_j\) to \(X_n\) in the shorter upper bound costs at most \(C|u_j-u_n|\) by the bounded derivative in \(X\) and the common \(v\). Absorb this cost on the distance side. The estimates at \(R+\delta\) use the same real compact-interval estimates as §3.
* Prefixing a common symbol \(n\) multiplies the **infimum** of vertical distances by at least \(r_n=c_4 n^{-5/3}\). Indeed in the prefix equation of §4, an infimum \(h\) on the two tail graphs forces \(|U_1-U_2|\ge h-|U_1-U_2|/10\). Now apply the real lower bound (4.2) on the segment at fixed \(v\). Decrease \(c_4>0\) if necessary to make all \(r_n<1/2\).

It follows that the parameter distance when the first mismatch is at index \(k\) is at least
\[
             c_3 \min(n_k,j_k)^{-5/3}\prod_{i<k} r_{n_i}        \tag{5.1}
\]
in \(u\). Upper estimate (4.3) gives continuity from the word space. All products of finite alphabets used below therefore support the indicated pushforward probability measures.

1. Choose symbols independently uniformly in \([N+i,2(N+i)]\cap\mathbb Z\) at index \(i\ge0\). Then \(H_i\to\infty\). An interval of diameter less than
\[
             d_k=c_3[2(N+k)]^{-5/3}\prod_{i<k}r_{2(N+i)}
\]
meets only one prefix through \(k\) by (5.1). Its mass is at most \(\prod_{i\le k}(N+i+1)^{-1}\). For \(d_{k+1}\le d<d_k\) this is \(O_s(d^s)\) for every \(s<3/5\), by taking logs, since the leading terms of the negative logs are \(k\log k\) and \((5/3)k\log k\), respectively. The mass distribution bound (sum over any interval cover) proves the lower half of the dimension formula.
2. Since \(\sum_{n\ge N} r_n^{3/5}=\infty\), choose finite \(M\) and \(s>3/5\) with \(\sum_{N\le n\le M} r_n^s>1\). Use these symbols with probabilities proportional to \(r_n^s\). Flight times are bounded, hence heights are bounded. To see the dimension bound directly, fix a coded point and put \(P_k=\prod_{i<k}r_{n_i}\) along it. Any other word differing first at \(i\le k\) has distance at least \(c_3 M^{-5/3}P_k\). A ball of radius smaller than this and at least \(c_3 M^{-5/3}P_{k+1}\) thus has mass at most \(P_{k+1}^s\). This proves dimension at least \(s\).
3. Force the symbol \(N+i\) at indices \(i=2^l\), \(l\ge 1\), retaining the finite choices elsewhere. The mismatch estimate with \(M\) is unchanged because no mismatch can occur at a forced index. Negative logs of the omitted probability factors \(r_{N+i}^s\) total \(O((\log(k+2))^2)\) through \(k\), whereas \(-\log P_{k+1}\) grows at least linearly. The same mass bound follows with any exponent \(s'<s\). These arrivals have unbounded heights and a bounded subsequence. One can take \(s'>3/5\).

In particular uncountably many arrivals cross infinitely often. Neither this fact nor a large dimension lower bound implies positive length. The first-level separation also makes clear why arbitrarily long individual flights need not be rare on the time scale of an exponential tail. For example **on the actual arrival curve** the fraction still on a first returning excursion at elapsed time \(t\) after the first crossing, among all arrival phases, is at least \(c t^{-2/3}\) for large \(t\). Here is a direct proof. At the post-core section \(B\) the gap \(u<0\) from the parabolic velocity forces a turn, by comparison while high (the speed deficit cannot decrease). Conversely the boundary value solutions with \(Y=R\) and \(D=(n-2m)T\) have
\[
 p(X)-p_D(X,R)\ge c n^{-2/3}.
\]
Indeed \(p_{D_{j+1}}(X,R)-p_{D_j}(X,R)\ge c j^{-5/3}\) by the same height comparison as above, uniformly in \(X\), and one sums from \(n\) to infinity. Thus for \(-c n^{-2/3}<u<0\) the trajectory stays above the comparison arc through \(D_n\), by the increasing force in height. It turns eventually and comes back down to the core, with a possible subsequent triple collision (a countable exception by P). Choosing \(n\) proportional to \(t\) with slack gives the assertion. This lower bound concerns elapsed time. It gives no corresponding bound in crossing number.


### 5.1. First crossing and the duration tail

The first-crossing picture can be made exact qualitatively. The incoming intercept modulo \(T\) is a regular one-to-one analytic function of the first crossing time \(t\in(-L,L)\). Indeed at that crossing the speed must be \(V(-t)\), and conversely each such point has the required past by reversal. Local regularity with nonzero derivative follows from the graph and immersion properties in §1 and P §2. Uniqueness of the first crossing proves injectivity modulo \(T\). Its image omits exactly one phase. The image is an open arc with countable complement by P Theorem B (failure to cross means collision), and the circle itself cannot be homeomorphic to the open interval. Thus the positive-speed **first-leg** escape window is one open arc, the image of \((-L,0)\). At 0 there is parabolic escape. On \((0,L)\) there is a turn, possibly followed by collision. These alternatives follow by comparing with \(V(t)\) as in §1. A faster leg dominates the parabolic leg with increasing ratio and therefore escapes with positive speed. A slower leg cannot be a different monotone escape, by the same ordering.

In fact the first returning excursion duration tail in §5 is \(\asymp t^{-2/3}\). For the upper bound any sequence of longer and longer returning first excursions approaches the §1 connection, by exactly the argument of §2 with an infinite incoming leg. In particular \(X\) at time \(B\) lies near \(R\). The time spent below \(2R\) at either end of a very high excursion is bounded uniformly, since on that part the speed is bounded below by integrating the force between \(2R\) and \(4R\). A duration greater than \(t\) therefore puts the height above \(2R\) at \(B+D_n\) with \(D_n\) within \(T\) of \(t/2\), for large \(t\). Consequently \(0<-u\le p(X)-p_{D_n}(X,R)\). This last gap is also **at most** \(C n^{-2/3}\). In the telescoping proof in §5 the height of the flight of duration \(D_j+T\) at \(D_j\) is at most \(R+2T/\sqrt R\), by the speed bound on the last \(T\) units. Use the upper bound of (3.1) at those fixed compact endpoints and sum. Regularity of \(u\) as an incoming parameter proves the assertion.

### 5.2. Uniform phase law near any fixed parabolic departure

A more local version of the loss mechanism does work. Fix **any** regular arrival \(a_0\) with a parabolic departure after finitely many crossings. On either side where that departure becomes a long returning leg, the first inward phase after the long flight is asymptotically uniform in **parabolic intercept**, in the precise sense below. In particular
\[
 \limsup_{\epsilon\downarrow0}
   \frac{|K\cap(a_0,a_0+\epsilon)|}{\epsilon}
       \ \le\ |K|/T <1                                           \tag{5.2}
\]
and likewise on the left, using intercept length over one period. The same inequality is immediate on a side of hyperbolic escape. The strict inequality uses §5.1. This estimate concerns the original arrival measure, with no thickening in energy.

**Shape of the long-flight Jacobian.** Use the high arc of §3 with duration \(D=nT\) and real endpoints in fixed compact high intervals. We may choose these intervals sufficiently far out that all parabolic graphs used below are regular. Set \(b_D(X,Y)=\partial_Y p_D(X,Y)>0\). At the inward end let \(a_{\rm in}(Y)\) be the intercept on the incoming parabolic graph with distance \(Y\) at time zero, after reflection if needed. On a fixed such interval
\[
       \partial_Y\log b_D(X,Y)
       \longrightarrow \partial_Y\log a_{\rm in}'(Y)              \tag{5.3}
\]
uniformly. Both first derivatives of \(\log b_D\) are bounded uniformly. We give the proof because a power bound alone would not imply uniform distribution.

Use \(q=f_y(t,h)\) along the real high arc, and write \(W_D=\partial_Y h\). It solves \(W_D''=qW_D\) with values 0, 1 at the two ends. Hence \(0\le W_D(t)\le t/D\). Variation of \(J(D)\) in §3 gives
\[
 \partial_Y\log b_D
   =-\int_0^D G_D(t,t) f_{yy}(t,h(t)) W_D(t)\,dt,\qquad
 G_D(t,t)=\frac{J(t)J_R(t)}{J(D)} .
\]
Here \(J_R\) starts at the right end with zero value and unit derivative towards the left. The formula follows by solving the inhomogeneous variation of \(J\) with zero initial data and taking the Wronskian against \(J_R\). The diagonal \(G_D\) is the reciprocal of the sum of the two inward logarithmic derivatives, so \(0<G_D\le\min(t,D-t)\) in the interior by convexity. The integrand is bounded by \(C(1+\min(t,D-t))^{-5/3}\) by §3. Replacing \(W_D\) by \(\partial_X h\) gives the uniform bound in \(X\) as well.

At the left end the integrand tends to zero on bounded intervals. At the right end use \(s=D-t\). Let \(y(s,Y)\) be the reversed parabolic solution starting at \(Y\), \(w=\partial_Y y\), and \(j''=f_y(s,y)j,\ j(0)=0,\ j'(0)=1\). In these coordinates \(J_R\to j,\ W_D\to w\) by §3 and finite continuation, and \(G_D=J_R W_D\). Thus the limiting integral including sign is
\[
                     -\int_0^\infty j f_{yy}(s,y)w^2\,ds .
\]
The convergence is uniform by the common integrable bound and compact endpoint ranges. Here \(w>0\) by the incoming tail graph or the maximum principle. From P §2, \(w\asymp (1+s)^{-1/3}\) and
\[
     \lim_{s\to\infty}\frac{\partial_Y w(s)}{w(s)}
                   =\frac{a_{\rm in}''(Y)}{a_{\rm in}'(Y)} .
\]
Indeed the leading derivative with respect to intercept is \(2/[3(s+a_{\rm in})]^{1/3}\), and the second derivative divided by the first tends to zero, using P's complex tail bound and Cauchy's estimates. To identify the integral, \(b=\partial_Y w\) satisfies \(b''-f_y b=f_{yy}w^2,\ b(0)=0\) and tends to zero. The Green formula with \(j,w\) of Wronskian \(-1\) gives
\[
 b(s)/w(s)=-\int_0^s j f_{yy}w^2\,d\sigma
       -\frac{j(s)}{w(s)}\int_s^\infty f_{yy} w^3\,d\sigma .
\]
This follows also by differentiation, since the difference of two such solutions is a multiple of \(j\) vanishing at infinity. The last term tends to zero by \(j=O((1+s)^{4/3})\) from §3 or reduction of order and \(|f_{yy}|=O((1+s)^{-8/3})\). This proves (5.3).

**Parameter intervals.** Choose a fixed apocentre far along the departing leg and call that time 0, subtracting a multiple of \(T\). Write \(X(x)\) for the distance there, \(x=|a-a_0|\) on the chosen side, and \(s(x)\) for the deficit of outward velocity below \(p(X(x))\). These are analytic. By the countability statement in P Theorem B the deficit cannot vanish identically. On a returning side \(s(x)=c x^l+O(x^{l+1})\) with \(c>0,\ l\ge1\). On a negative-deficit side the speed excess persists and gives hyperbolic escape by the high comparison. Fix a sufficiently large \(Y_0\), and let \(Y_1\) be the height attained after time \(T\) on the reversed parabolic solution from \(Y_0\). Thus \(a_{\rm in}(Y_1)-a_{\rm in}(Y_0)=T\).

Write \(\delta_n(X,Y)=p(X)-p_{nT}(X,Y)\). On fixed compact endpoint ranges,
\[
          \delta_n\asymp n^{-2/3},\qquad
          |\partial_X\delta_n|\le C n^{-2/3}.
\]
For the first estimate telescope as in §§5–5.1 using any such \(Y\) in place of \(R\). For the derivative, the increment of \(p_{nT}\) is the integral of \(b_{nT}(X,\cdot)\) from \(Y\) to the longer arc's height one period before its end. The upper limit has \(X\)-derivative bounded by 1 by convexity of the endpoint variation. The integral and its \(X\)-derivative are \(O(n^{-5/3})\) by (3.1) and the bounded logarithmic derivative, justifying termwise differentiation.

Solve
\[
               s(x)=\delta_n(X(x),Y).
\]
For \(Y\) on a fixed slightly enlarged interval about \([Y_0,Y_1]\) there is a unique small root \(x_n(Y)\asymp n^{-2/(3l)}\) for large \(n\). Indeed all roots near zero lie in such a comparability band, opposite signs hold at its boundaries if chosen with slack, and \(s'(x)\asymp x^{l-1}\) there dominates the \(X\)-term. Its derivative is
\[
       x_n'(Y)=\frac{-b_{nT}(X(x_n),Y)}
              {s'(x_n)-(\partial_X\delta_n) X'(x_n)} .
\]
In particular \(|x_n'|\asymp n^{-1-2/(3l)}\), and over this interval the relative variation of \(x_n\) tends to zero. By (5.3), the bounded \(X\) logarithmic derivative and the formula above, \(|x_n'(Y)|\) divided by \(a_{\rm in}'(Y)\) is constant up to a uniform relative \(o(1)\) on each such interval (the constant can depend on \(n\)).

The adjacent parameter endpoints \(x_{n+1}(Y_0)<x_n(Y_0)\) correspond in the \(n\)-th parametrization to heights \(Y_{1,n}\) and \(Y_0\), where \(Y_{1,n}\to Y_1\). Indeed truncate the longer flight one period before its end, then use uniqueness and reversed convergence. These parameter intervals fill a punctured one-sided neighborhood. On each, normalized length transported by \(Y\mapsto a_{\rm in}(Y)\bmod T\) after inversion of \(x_n\) tends to uniform measure. The incoming state at \(nT\) has height \(Y\) and speed approaching the incoming parabolic speed uniformly. Thus every compact subarc in the open hyperbolic escape set gives actual escape for large \(n\), by finite continuation. Approximate this open set from inside. Its relative length is \(1-|K|/T\) by P Theorem B. Any unfinished parameter interval at the outside of \((0,\epsilon)\) has length \(o(\epsilon)\) by the derivative and endpoint estimates. Summing proves (5.2). The argument at a fixed departure is independent of its finite contact order in the limiting fraction, but the scale of convergence can depend on its whole prefix.

## 6. Refereeing the proposed reduction

The formal Proposition in [the note](ZERO_ENERGY_STABLE_CURVES.md) is correct with the fixed early slice of P §8. Take a fundamental interval of intercepts and, as necessary, restrict to smaller patches away from the seam. The coordinate \(x=Y_f(a)\) and the excess inward velocity \(s\) give ordinary area up to sign, with \(Y_f'\) bounded above and below. The comparison in the remote region shows an unbroken incoming past with strictly positive asymptotic speed for \(s>0\). P §8 proves the needed area-zero statement directly, including injectivity modulo the binary schedule. This avoids assuming differentiability across zero energy of a scattering chart parametrized by a positive energy and a time delay. The set making every regular crossing is Borel, by transverse finite continuation. Almost every slice has a null section, so even **outer** positive length of the images on a positive-measure set of slices would contradict it. Measurability of the union of the proposed curves is unnecessary.

The limitations are important.

* The Fubini condition is weaker than standard absolute continuity. One needs nonsingularity in the right direction, e.g. absolute continuity of the **inverse** holonomy on the image, or a lower Lipschitz bound. Absolute continuity just from the initial transversal can collapse a positive-length set. Integrate the indicator of the complement of a nowhere dense fat Cantor set in an interval. This gives a strictly increasing Lipschitz function mapping that set to length zero.
* Neither positive finite-time growth nor instability of a full derivative is the hypothesis needed here. Even genuine hyperbolicity allows the arriving curve to be a stable separatrix. Standard almost-everywhere assertions for invariant area give no conclusion along an exceptional curve. One must keep all perturbed points in the domains of their successive branches, and a shadow in fixed-time phase space needs a persisting crossing condition.
* The numerical evidence does not check these issues. In [tangent_growth.c](tangent_growth.c) the incoming data are truncated, a crossing is interpolated on a step and there is no enclosure of missed zeros, small denominators or tangent errors. For instance the factor written as exp(0) does no rescaling. Selecting long survivors also changes the sample. [return_map.py](return_map.py) has the right local idea of reflecting the velocity at the next crossing and converting a time shift to a position shift at a zero. Its floating point roots and traces alone do not certify an island. The global statement about expansion must distinguish the full bounded dynamics from that accessible to arrivals.

## 7. A stable-curve theorem for forward data only

This provides a test independent of §§1–5. Use a flattened incoming chart \((x,s)\) as in §6 and area coordinates on successive crossing sections, e.g. phase in a local lift and kinetic energy with orientation adjusted. The step from the early slice to the first hit is step 0. One may group hits into blocks if each local branch guarantees its stated hits. Use oriented coordinates with determinant 1, or reverse one axis as needed. For a given survivor let \(p_j\) be the states starting at \(p_0=(x,0)\). Suppose each step \(f_j\) is \(C^2\) on the Euclidean ball of radius \(\rho_j\le1\) about \(p_j\), maps its centre to \(p_{j+1}\), and is a genuine regular continuation to that next section there. The whole ball must use the chart for the output of this step. If separate lifts are used for nearby orbits, measure differences in a common local lift whenever both orbits shadow the same branch. For crossings on a cylinder take the radii below a fixed small fraction of the circumference. Coordinates at output can be unwrapped along the ball. These hypotheses can be checked by enclosures of the flow and variational equations through the hit with positive separation from singularities and nonzero crossing speed. Put
\[
 A_j=D f_j(p_j),\quad B_j\ge\sup\|D^2 f_j\|,\qquad
 U_0=(1,0),\quad U_{j+1}=A_j U_j,\quad u_j=|U_j|.
\]
The \(u_j\)'s in this section are lengths, unrelated to §2's coordinates. Here are sufficient scalar tests. Take decreasing positive \(Q_j\to0\) with
\[
 \begin{split}
 Q_j&\ge u_j^{-2}+\sum_{i\ge j}\frac{\|A_i\|}{u_i u_{i+1}},\\
 V_j^*&=Q_j u_j\to0,\qquad R_*=\sup_j V_j^*/\rho_j<\infty,\\
 L_*&=\sum_{j\ge0} B_j u_j^2 u_{j+1} Q_j^2<\infty .
 \end{split}                                                    \tag{7.1}
\]
On the cylinder require also \(W_*=\sup_j Q_j u_{j+1}<\infty\) to keep the final comparison in one lift. In the plane omit this test. One may replace the numerator in the first sum by the absolute shear \( |b_i| \) defined below. No probabilities or past exponents enter.

**Conclusion.** Each such orbit has a transverse local \(C^1\) stable graph on the initial slice, with errors \(O(|s|V_j^*)\) on the successive sections. On pieces of the incoming line with bounded \(R_*,L_*,W_*,Q_0\), the graphs have a common height and their holonomy on each sufficiently small horizontal slice is locally bi-Lipschitz with uniform constants. In particular the arrivals satisfying (7.1) have length zero. For this conclusion the maps must be the same deterministic successive-hit maps for the compared points, as they are for the Sitnikov first and consecutive crossings. If grouping is used, fix the grouping in the comparison or ensure that the two hit counts agree through the comparison time.

**Linear frame.** Complete \(U_j/u_j=e_j\) to a positive orthonormal basis \(e_j,n_j\). In it \(A_j\) has diagonal \(u_{j+1}/u_j,u_j/u_{j+1}\), lower left zero and upper right \(b_j\). A second transported vector of determinant one with \(U_j\) is
\[
 V_j=\frac{n_j}{u_j}-U_j\sum_{i\ge j}\frac{b_i}{u_i u_{i+1}}.
\]
Direct substitution gives \(A_j V_j=V_{j+1}\) and \(|V_j|\le V_j^*\). For a vector at time \(j+1\) its two coefficients in this transported frame have norms bounded by its length times \(V_{j+1}^*,u_{j+1}\) respectively, by determinants.

**Stable graph.** Write \(E_j(d)=f_j(p_j+d)-p_{j+1}-A_jd\). For a trial displacement sequence \(d\), write \(E_j(d_j)=U_{j+1}\alpha_j+V_{j+1}\beta_j\). Solve by fixed point
\[
 d_n=-U_n\sum_{j\ge n}\alpha_j+
             V_n\left(s+\sum_{j<n}\beta_j\right).                \tag{7.2}
\]
Use the norm \(\sup |d_j|/V_j^*\). On a ball of radius \(r\) with \(r R_*<1/4\) the nonlinear part has Lipschitz constant at most \(2r L_*\). For the forward sum the bound uses \(B_j u_{j+1}(V_j^*)^2\). For the tail sum use \(B_j V_{j+1}^*(V_j^*)^2/Q_n\) and \(Q_{j+1}\le Q_n\) there. The same bounds on quadratic remainders show continuous Fréchet differentiability with Lipschitz derivative in this norm. Choose \(2r L_*<1/2\), \(|s|<r/2\). Contraction and differentiation of the fixed point (invert by a Neumann series) give \(C^1\) dependence and \(|d_j|\le 2|s|V_j^*\). Subtracting successive equations gives the required orbit. At time zero its second coordinate is \(s\), and the tangent at zero is \(V_0\). All steps stay on admissible branches.

**Holonomy, including nonuniform rates.** Work with the uniform bounds in the conclusion. For two such graphs on the same slice write \(h\) for the larger of the absolute horizontal separations at 0 and at \(s\), and assume \(h>0\). Choose \(\epsilon>0\) uniformly small, \(|s|\le\epsilon/100\), also respecting the contraction radii. If \(h\ge\epsilon\), the initial movement bound \(2|s|Q_0\) gives comparability after shrinking \(|s|\) further by a common factor. Otherwise let \(n\) be the **larger** of the two first indices with \(Q_n\le h/\epsilon\), and centre the calculation at the orbit attaining this larger index. Then \(h<\epsilon Q_j\) for that orbit for all \(j<n\), and at \(n\) both tests have passed. In particular \(n\ge1\) since \(Q_0\ge1\).

At both levels (0 and \(s\)) let \(\Delta\) be the signed horizontal separation, measured from the chosen graph to the other, and let \(Z_i\) be the separation vector after \(i\) steps. For \(i\le n\) we claim
\[
               |Z_i-\Delta U_i|\le h u_i/10.                    \tag{7.3}
\]
While \(|Z_j|\le2h u_j\), \(j<n\), both points at that step lie within
\((2|s|+2\epsilon)V_j^*\) of the centre. This fits in the domain ball. Their difference equation has linear part \(A_j Z_j\) and error at most \(B_j(2|s|+2\epsilon)V_j^*\,2h u_j\). An error vector at step \(j+1\) transported linearly to \(i\ge j+1\), divided in norm by \(u_i\), costs at most its length times
\(V_{j+1}^*+Q_i u_{j+1}\le2 Q_{j+1}u_{j+1}\).
Summation bounds the error in (7.3) divided by \(h u_i\) by \(8(|s|+\epsilon)L_*\). This proves the induction for small enough \(\epsilon\). At the last step \(h u_n\le\epsilon W_*\), so all final differences can be compared in one lift, as can the earlier ones by the domain bounds. The second graph's own shadow estimates apply in these lifts since all displacements are small and each step is the same next hit.

One more estimate is needed because the two values of \(u_n\) need not agree. The second centre's tangent \(\widetilde U_i\) also satisfies \(|\widetilde U_i-U_i|\le1/10\cdot u_i\) up through \(n\). Indeed it starts at the same unit vector. While \(|\widetilde U_j|\le2u_j\), the extra error term in its linear equation is at most \(B_j(2h u_j)2u_j\) by (7.3) at level zero. The same transport bound sums to at most \(8\epsilon L_*\) after division by \(u_i\), proving the assertion.

For the level attaining \(h\), the distance at \(n\) is at least \(.9h u_n\). Changing the level costs at most \(4.2 |s| h u_n/\epsilon\) by the two shadow bounds, since both \(Q_n\)'s are small. Applying (7.3) at the other level gives \(|\Delta|\ge .7h\) there. This proves bi-Lipschitz comparison on the indicated pieces. Take countably many bounds and initial charts. Positive outer length on any piece would contradict §6, since the images at every small \(s>0\) have positive outer length and the graph points make every crossing. This proves the null conclusion, without any selection theorem for plaques.

**Examples of checkable rates.**

* If \(\log u_j=\lambda j+o(j)\) for \(0<\lambda<\infty\), and \(\log^+(\|A_j\|+B_j+\rho_j^{-1})=o(j)\), take \(Q_j=C\exp((-2\lambda+\delta)j)\) with sufficiently small \(\delta>0\). This works in particular on compact subsets of regular branches with a uniform domain buffer. Even \(0<\liminf j^{-1}\log u_j=\lambda_-\le\limsup j^{-1}\log u_j=\lambda_+<4\lambda_-/3\) suffices under the same subexponential local bounds. Use \(\lambda_-\) in the choice of \(Q_j\). Both conclusions are null-set assertions on the original curve.
* On compact regular returns, \(u_j\asymp(1+j)^p\) with \(p>3\) suffices. Use \(Q_j=C(1+j)^{1-2p}\). The last series is \(O(\sum(1+j)^{2-p})\). These exponents are sufficient, with no optimality claim.
* The hypotheses explicitly charge a small domain radius, large curvature and large one-step shear. A compact range of **heights alone** gives no uniform control of these quantities at the binary cusps. A positive lower limit without upper control of the accumulated expansion is also not the rate test just proved.

## 8. What is left, and tests of other approaches

### The oscillatory gap

At an isolated tall excursion one can still use §3 on its high part, cutting at fixed binary times near large fixed radii on each end. Compact endpoint ranges suffice. The derivative in (3.1) explains the large twist of the inverse shooting problem with initial height fixed. It does **not** bound the component of the arriving tangent in that direction. The next long flight can be separated by arbitrarily many small passages. In §4 the important nonzero coordinate derivatives and the uniform complex discs came from the unique transverse one-crossing connection. A passage through the intervening region can rotate the curve, have a high-order contact, or lose its complex domain at a near triple. P's isolation of zeros for a specified finite itinerary supplies no uniform order, domain or distortion over such passages. In particular the complement still to consider among oscillatory orbits can visit \(H\le H_*\) infinitely often. No argument here makes its length zero.

A precise weaker density test is available. At a density point of \(K\), take shrinking intervals containing it on which a late incoming return from a large excursion is defined. Suppose a scalar return phase is a diffeomorphism on each onto a whole fixed phase interval, with derivative ratio bounded by \(C\), and a fixed fraction \(\eta>0\) of that target forces escape. This is impossible, since the inverse images of the holes have relative length at least \(\eta/C\), and density holds also for uncentred intervals containing the point. The holes can really be chosen on the incoming high section. Hyperbolic departures persist for an open arc of parabolic data, by §1 and the ordering of faster versus parabolic speeds as in its Wronskian proof. A compact subarc has an open tube. The incoming end of a high return approaches the parabolic graph by §3. Equivalently one can take phase at a fixed large inward radius on an arc where this section is regular, using P §2. The missing assertions concern the **whole pullback** of the interval and its distortion, or some substitute ensuring a uniform relative hole. Even crossing an entire target by real analytic maps is insufficient. The increasing entire maps \((e^{j x}-1)/(e^j-1)\) on \([0,1]\) cover it, but the inverse length of \([1/2,1]\) tends to zero. They can even be made into local area maps by dividing the other coordinate by the derivative.

### An explicit test at isolated high flights

Here is a sufficient test using only the **outgoing** arc through the previous itinerary. It does not postulate a full crossing of the target. Pick a large \(R\). For a sequence of increasingly tall flights at a candidate density point \(a_*\), start at the first binary apocentre after the outward hit of \(R\), end at the last apocentre before the inward hit of \(R\), and let the elapsed time be \(nT\). Then \(n\to\infty\), and the two heights lie in \([R,R+2T/\sqrt R]\) by the speed bound. Use the fixed start epoch of each flight for nearby parameters. Write \(X(a)\) for starting height and \(s(a)\) for parabolic speed minus actual outward speed. These functions contain the whole past history. Let
\[
       g=|s'(a_*)|>0,\qquad \ell=n^{-5/3}/g .
\]
Suppose on a subsequence \(\ell\to0\) and, for each fixed \(A>0\), the prefix is regular on \(|a-a_*|\le A\ell\), with
\[
 \sup |s'(a)-s'(a_*)|=o(g),\qquad
 n^{-2/3}\sup |X'(a)|=o(g) .                                    \tag{8.1}
\]
Then \(a_*\) is **not** a density point of \(K\). In fact sufficiently large fixed \(A\) and sufficiently small fixed relative errors already suffice.

To prove it, choose a fixed compact high interval of inward heights containing the whole endpoint range in its interior and also a subinterval of positive length whose parabolic data give strict escape. Such a subinterval exists by §5.1 and the shift by \(T\) in §5.2. The start heights stay in a fixed high compact since their variation is \(o(n^{-1})\) for fixed \(A\). For any target height \(Y\) in the interval,
\[
                 s(a)-\delta_n(X(a),Y)
\]
at \(a_*\) is \(O(n^{-5/3})\), by the exact high arc at its true endpoint and (3.1). Its derivative in \(a\) differs from \(s'(a_*)\) by \(o(g)\) by §5.2. Thus it has a unique zero in the displayed neighborhood for \(A\) sufficiently large. These zeros are parametrized monotonically by \(Y\) with absolute derivative comparable to \(\ell\), by (3.1) and implicit differentiation. Their actual incoming states converge uniformly to the target parabolic graph. The escaping subinterval therefore supplies length at least \(c\ell\) of escape in a neighborhood of length \(2A\ell\). This proves the test.

Thus (8.1) or the scale and regularity needed for it must fail persistently at almost every member of any positive-length oscillatory counterexample. The first derivative condition follows, for example, from \(n^{-5/3}\sup|s''|/g^2\to0\). The §5.2 law at a fixed parabolic phase gives no such uniform bounds at a moving sequence of late flights. Even a density bound at a dense set of complementary endpoints would not suffice by itself. A nowhere dense fat Cantor set can have density-one points arbitrarily close to endpoints of its gaps.

### Bounded arrivals

Section 5 constructs a positive-dimensional bounded subset from separated large but bounded flights. The area argument and §7 exclude length carried by the stated growth classes. Another restriction in a compact regular region is that an arrival cannot belong to the interior of a compact two-sided invariant region whose backward orbits stay there. This follows immediately by backward uniqueness and its incoming past. More generally, for any precompact forward tail in the smooth domain of an invertible return system, with compact closure inside the forward domain, the omega limit is compact and invariant in both directions (take subsequences one step earlier). A regular arrival from infinity cannot itself be a recurrent point of such a tail on a fixed-time section where the past is unbounded, or on the crossing section where it has only finitely many predecessors. None of this excludes accumulation on the boundary of a stable island.

### A compact hyperbolic limit set is excluded in length, even for stable tangencies

Here is a stronger bounded case. Use the regular crossing map with upward orientation restored after each crossing and local coordinates (time, kinetic energy). Suppose a survivor's crossing tail is precompact in the open domain of regular next crossings, with compact closure in that domain. Suppose its omega limit \(\Lambda\) is uniformly hyperbolic. This means a continuous invariant splitting into lines on \(\Lambda\), with uniform exponential contraction forward on one and backward on the other. **The set of these arrivals has length zero**, with no hypothesis on the incoming tangent. Those approaching a given regular hyperbolic periodic orbit form at most a countable set. A regular elliptic orbit with surrounding invariant discs as in §9 cannot be an accumulation point of an arriving orbit.

We give details of the local hyperbolic argument so that tangency and the absence of a measure on \(K\) are explicit.

**A backward continuation observation.** In a small lifted chart in the crossing section, take a connected analytic embedded arc of regular crossing states. If an open subarc has a parabolic past with a prescribed finite number of previous crossings and a prescribed binary gap for the earliest crossing (possibly the current one), then this holds throughout the arc. Indeed at each member this is locally an analytic condition, by flowing back to a sufficiently remote fixed time on the incoming graph of P §2. The finite itinerary persists and a nearby member is on its first leg at that time. At a finite interior endpoint of an interval of membership there can be no backward triple, by the reversed §1 alternative, the fixed count, and absence of backward hyperbolic escape. The earliest crossing cannot be lost to the infinite past because of its fixed gap. Compact regular segments preserve every crossing, including the moving terminal one. Before the earliest one the limiting leg goes monotonically outward in backward time, since an ordinary turn is transverse. It stays away from collision thereafter and is parabolic by openness of positive-speed escape. Thus the endpoint is a member and the identity theorem extends the interval. This proves the observation, also for the reflected section by choosing a fixed sign locally.

**Local graphs.** Take a large iterate \(F=f^b\) of the crossing map so that in unit expanding and contracting frames on \(\Lambda\) its derivative is diagonal, with expanding modulus \(>20\) and contracting modulus \(<1/20\). The frames and inverse frames have bounded norms by the angle bound. The inverse exists on an open neighborhood of \(\Lambda\) by regularity, injectivity and invariance. Use small neighborhoods of the compact set with fixed regular branches of this block, including every intermediate crossing. Every forward tail remaining sufficiently close admits uniformly sized analytic stable graphs. Here are construction details.

At each orbit point take axes parallel to the frames at a nearest point of \(\Lambda\). For two consecutive points the frame at the second is close, up to signs, to the frame at the image of the first reference point, by uniform continuity. On fixed small complex balls about the orbit points the block in these centred coordinates has derivative entries
\[
       |a|>10,\quad |b_1|,|c_1|<1/100,\quad |d|<1/10
\]
in row order, with \(a\) within \(1/100\) of its central value, after shrinking neighborhoods and balls. Uniform holomorphic extensions and bounds follow from finitely many regular real analytic charts. The analytic crossing map here uses the \(\psi\) flow and transverse crossings off the cusps. Axes at the first point may also be perturbed slightly. With horizontal coordinate \(x\) and vertical \(y\), solve the first component for \(x\) from \(y,x'\), and substitute into the second to obtain \(y'\). This gives a contraction in the two inputs in sup norm on a common small bidisc, with both row sums \(<1/3\). For example iterate the first equation after subtracting its central horizontal linear term and dividing by that coefficient. It maps the horizontal disc strictly inside itself for both prescribed inputs of at most the disc radius. The implicit derivatives are \(1/a,-b_1/a\), and those of the second output are \(c_1/a,d-c_1 b_1/a\). Iteration on sequences as in §4 gives a stable graph \(x=\phi(y)\) through the orbit point. All displacements on it decay at worst geometrically in the block index, uniformly and proportionally to the initial vertical displacement. Indeed the sup of both coordinates from index \(i\) onward is bounded by \(|y_i|\) by the contraction, and \(|y_{i+1}|\le |y_i|/3\). The same holds for differences on one graph. The graph has small slope and uniform higher derivative bounds on smaller discs by Cauchy estimates. The same construction in reversed time for points of \(\Lambda\) gives transverse unstable graphs with complete regular pasts.

At a sufficiently late crossing the stable graph through the arrival intersects the unstable graph through a nearest point of \(\Lambda\) within these local sizes. The centres are arbitrarily close and the graphs have complementary small slopes, so this follows by contraction in a common box. Every point of the latter graph has infinitely many previous crossings. The backward continuation observation thus rules out identity of any open subarc of the arrival curve with the former graph, since a finite prefix supplies the fixed earliest label locally. This step uses more than abstract hyperbolicity. It would fail for a separatrix connection to an end where the earliest event can disappear.

**Transverse points.** A tangent distinct from the stable direction enters the horizontal expanding cone \(|dy|\le |dx|\) eventually. Decompose it into a horizontal vector and a multiple of the contracting stable tangent. The first grows at least geometrically with slope after one step \(<1/4\), the second decays. Thus after a finite prefix the tangent lengths have \(u_{j+k}\ge c\mu^k u_j\), \(\mu>1\), in the original coordinates, including intermediate iterates by compactness. In (7.1) take \(Q_j=C\sup_{i\ge j}u_i^{-2}\asymp u_j^{-2}\), enlarging for the finite prefix. The last series is bounded on the tail by \(C'\sum u_j^{-1}\), and the other tests hold by compactness. Section 7 excludes these points in length.

**A holonomy estimate for tangencies.** On a sufficiently small common chart put the stable graphs through nearby tail points over the same short vertical interval. The first axes can be chosen in common by continuity, translating the graph centres. For two such graphs the absolute horizontal separations at any two levels are comparable with a uniform factor, including the possibility of zero. Here is a proof. Work in the frames along the first centre's orbit. Choose a fixed small threshold \(\delta>0\) well inside the block charts, then the initial patch and vertical interval of size much smaller than \(\delta\). At either level a pair with positive horizontal separation has a first block index \(k\) at which its absolute horizontal separation reaches \(\delta\). Until then the secants stay in the horizontal cone, expanding horizontally by at least 2, by integrating the derivative on straight segments. Both points fit in the charts by this stopping rule and the first graph's contraction. The final separation is at most \(C\delta\) by the uniform derivative bound. Choose \(\delta\) small enough to use unambiguous local lifts through this last step. The two levels on either graph stay within \(C r 3^{-i}\) of each other at index \(i\), where \(r\) is the initial patch and interval size, by contraction in their own frames and bounded changes of axes. Thus the pair at the other level fits in the same charts through \(k\) and has final horizontal separation between \(\delta/2\) and \(2C\delta\) if \(r\) is small enough. In particular it did not start with zero separation.

For completeness, their two horizontal expansion products through \(k\) have bounded ratio. Each secant uses the matrix of derivatives averaged on its straight segment. The two averaged matrices at time \(i\) differ by at most \(C' r 3^{-i}\), by the endpoint comparisons and bounded second derivatives. On slopes \(|p|\le1\) the map \(p\mapsto(c_1+dp)/(a+b_1p)\) for these matrices contracts by a factor \(<1/2\) by the entry bounds, and is uniformly Lipschitz in the matrix. Thus the sum of successive slope differences is bounded, since both start horizontally and the forcing errors are summable. The logarithmic expansion \(\log|a+b_1p|\) is uniformly Lipschitz in those arguments. Summing proves the ratio bound, hence the asserted comparability of initial separations. If no level has positive separation the graphs coincide on the interval.

**Counting tangencies.** At a tangency the analytic arrival arc can be written \(x=\gamma(y)\) in these coordinates. The contact order \(l\ge2\) is finite by backward continuation. Restrict to a common short interval with a positive lower bound on the modulus of the \(l\)-th derivative of \(\gamma-\phi\), for graphs with contacts of that order being compared. Uniform upper derivative bounds of every fixed order hold on an interior interval. For two such contacts separated by \(h>0\) in \(y\), the two graphs differ by \(O(h^l)\) at the first contact by Taylor expansion at the second. By the preceding comparison this holds throughout the interval. Their derivatives of order \(l-1\) differ by \(o(h)\) on smaller interior intervals. Indeed for any integer \(m>l\), interpolate at \(m\) equally spaced points of spacing \(h^{l/m}\) around the evaluation point, using Taylor's formula through order \(m-1\) with bounded order-\(m\) derivative. Inverting the fixed scaled Vandermonde matrix gives \(O(h^{l(1-(l-1)/m)})=o(h)\). But the first graph's difference from \(\gamma\) in derivative \(l-1\) changes by at least a fixed multiple of \(h\) between the contacts, whereas the second graph agrees with \(\gamma\) in that derivative at the second contact. This is impossible for small \(h\). Hence contacts are countable on these pieces.

The localizations just used require only countably many choices. For clarity, for each compact hyperbolic \(\Lambda\) choose the tube of regular block charts just constructed. The same construction covers any tail staying inside that tube, and gives the transverse intersection with an unstable graph from \(\Lambda\) if the tube is chosen thin compared with the graph sizes. First fix the sizes using the strict derivative margins, then decrease the tube. The sets of compacta contained in these open tubes form an open cover of the hyperbolic limit sets in the separable second-countable Hausdorff metric space of nonempty compact subsets of the section (finite subsets of a countable dense set suffice for separability). Take a countable subcover. A precompact tail eventually stays inside every open tube containing its limit set. Within a tube use finitely many small initial patches with common first axes, countably many starting crossing indices, local arrival charts, orders, rational subintervals and derivative lower bounds. This proves the asserted null conclusion. For a specified hyperbolic periodic orbit a converging tail, at a suitable iterate and phase, is on its single local stable graph by uniqueness of the sequence contraction. The same nonidentity argument and isolated analytic zeros give countability directly.

### Counterexamples

1. A simple analytic example with a genuine end at infinity uses the Hamiltonian
\[
       {\cal H}=p^2/2-\frac{x^2}{(1+x^2)^{3/2}}
\]
on the plane and its time-one map. It preserves area and is complete. On \(x>0, {\cal H}=0, p<0\) the whole incoming parabolic branch tends to the saddle at zero in the future, exponentially there, and goes to \(+\infty\) with speed tending to zero in the past. This follows by separation with \(\dot x=-\sqrt2 x/(1+x^2)^{3/4}\). The incoming intercept is a translate of time (the reciprocal speed differs from \(\sqrt{x/2}\) by an integrable tail). Every compact segment of positive length is captured. Positive energy passes through and escapes. Thus even hyperbolicity at the destination and a smooth parabolic incoming branch do not give transversality. This example has bounded capture, with no requirement of repeated physical zero crossings.

2. Here is an open, piecewise analytic area-preserving **return map** even with genuine Kepler high flights, phase holes and an incoming fat Cantor set of oscillatory orbits. It is deliberately singular. Use phase \(\theta\bmod1\) and energy \(E\) at the inward and outward hits of radius 1 for \(\ddot x=-1/x^2\), \(x\ge1\), with \(d\theta\,dE\) on each section. The high flight from the outward hit at \(E<0\) returns at
\[
              (\theta+\tau(E),E),\qquad
   \tau(-b)=\sqrt2\, b^{-3/2}\int_b^1\sqrt{u/(1-u)}\,du,
       \quad 0<b<1 .
\]
This is an analytic shear with \(\tau'(E)\asymp |E|^{-5/2}\) near zero, by differentiating the integral. The maximum is \(1/|E|\). Incoming \(E=0\) is an actual parabolic branch from infinity. Use an additional incoming channel for the first approach only (equivalently a second copy of the exterior), so it has no predecessors among the returns.

Choose distinct \(e_j<0\) increasing to zero in the returning channel with \(\tau(e_j)\) integers, and disjoint open energy strips of half widths \(\delta_j\downarrow0\) about them. In the initial channel let \(e_0=0\) with a small strip, and use \(j\ge1\) for the returning strips. Choose nested open sets \(I_j\) in a fixed proper phase arc, finite unions of intervals, containing a fixed positive-length nowhere dense compact set \(C\), with intersection \(C\) (use shrinking distance neighborhoods clipped to the arc). On the input
\[
        \theta\in I_j,\qquad E=e_j+\xi,\qquad
        |\xi|<\min(\delta_j,\delta_{j+1}),
\]
let the core map to the outward section be
\[
      (\theta,E)\mapsto
      (\theta-\tau(e_{j+1}+\xi),\,e_{j+1}+\xi).
\]
All other inputs are cuts or exits. Both maps preserve area, and the composite is injective because target strips are disjoint. It gives \((\theta,e_{j+1}+\xi)\) on the next inward section. The returning domain has finite area. Precisely the phases in \(C\) on the initial central line survive forever there, whereas any \(\xi\ne0\) eventually fails the strip test. This example cancels the high twist exactly on each branch. It has neither the uniform core regularity nor the transverse scattering of §§1–4. It disproves an inference from area, high twist, branch analyticity and holes alone, without purporting to be a smooth global Sitnikov analogue.

## 9. Computer-assisted proof of an elliptic island

**Orbit and map.** In \(\psi\) integrate from 0 to \(\pi/2\) (time \(T/2\)), with initial state \((0,v_*)\). Denote this half flow by \(P_1\) and put \(R_1(z,v)=(z,-v)\). At a zero of the terminal velocity the endpoint is \((z_*,0)\). Time reversal about this binary collision gives the second half flow \(R_1P_1^{-1}R_1\). The full-period endpoint is \((0,-v_*)\), so the solution is antiperiodic with shift \(T\), periodic with \(2T\). The locally folded fixed-time map is
\[
                 F=-R_1 P_1^{-1} R_1 P_1 .
\]
All these formulas also apply in centred coordinates at the two states. The flow is analytic near the orbit in the regularized clock and preserves \(dz\,dv\) since the spatial divergence vanishes. The folded crossing map is locally conjugate to \(F\) by transporting a state at a nearby crossing to the fixed time, using the same lift on each passage. Transversality gives a local diffeomorphism. Its flux form is the pullback of fixed-time area up to sign. There is exactly one zero per half of the physical \(2T\)-orbit, counting half-open intervals.

**Certificate.** [elliptic.py](elliptic.py) uses only integers, with fixed denominator \(10^{50}\), floor/ceiling division and integer square roots. It encloses \(\pi/2\) by Machin's identity and the alternating arctangent series through index 49 with one grid unit for the next term. The run [elliptic.log](elliptic.log) gives, rounding out considerably,
\[
 \begin{split}
 2.106169425772&<v_*<2.106169425774,\qquad
 .84851<z_*<.84853,\\
 2.6299&<\partial_{v_*}(P_1)_2<2.6301,\qquad
 -1.821<\operatorname{tr} DF<-1.819 .
 \end{split}
\]
The first two scalar runs give opposite strict terminal signs. The third covers the entire closed speed interval and encloses the initial-state jet through order three. The speed derivative ensures uniqueness in that interval. The code checks on every step that velocity is positive or height is positive throughout the tube, so starting at zero the height remains positive after departure. It checks the squared denominator \(q>.1\) there. The analytic determinant is exactly one. Thus the folded orbit is elliptic, and the unfolded two-period derivative has trace \((\operatorname{tr}DF)^2-2\), also strictly between \(-2\) and 2.

**Enclosure algorithm.** With \(c=\cos\psi,\ s=\sin\psi,\ r=c^2,\ q=z^2+r^2/4,\ p=q^{-3/2}\), the equations are
\[
          c'=-s,\quad s'=c,\quad z'=rv,\quad v'=-2rzp .
\]
Spatial indices are the ordinary monomial coefficients in the two initial displacements, truncated above total degree three. The initial first-order coefficients are the identity. The truncation is exact for these jets. At any time node, introduce a third variable for elapsed \(\psi\). Products are coefficient convolutions. If \(\mathcal E\) is the Euler derivative in all three variables, \(2q\mathcal E p=-3p\mathcal E q\). For a nonconstant monomial of total degree \(m\), solve for its coefficient of \(p\) by summing products of coefficients of \(q,p\) with the \(q\)-index nonzero, multiplying by \(-(2m+\deg(\text{index of }q))\) and dividing by \(2m q_{000}\). Lower time order or lower spatial degree is already available. The other recurrences are termwise integration.

For each step of size \(h\) a trial interval vector expands every initial coefficient interval by a radius. The program accepts a tube only when \(h\) times each component's speed supremum on the whole tube, bounded by the order-one recurrence, is strictly less than its radius. By first exit this proves continuation and enclosure of the full jet. For step order \(M\) evaluate time coefficients 0 through \(M-1\) on the initial box and coefficient \(M\) on that tube. Horner evaluation encloses the endpoint by the componentwise Taylor theorem. This uses 128 steps and \(M=16\), with a repeat at 160 steps and \(M=18\) in [elliptic_check.log](elliptic_check.log). The repeat shares code. No floating point exponential, trigonometric evaluation or fitted error estimate enters either proof.

**Twist convention and computation.** At the certified root discard the constant coefficients in centred coordinates. Solve \(P_1(U)=R_1P_1(X)\) one homogeneous degree at a time using the adjugate of the linear part, since its determinant is 1. Apply \(-R_1\) to obtain the folded jet \((f,g)\) with matrix \(M_1\). Put
\[
 \lambda=\tfrac12\operatorname{tr} M_1+i\sqrt{1-(\operatorname{tr}M_1/2)^2},
 \qquad \beta=(\lambda-(M_1)_{11})/(M_1)_{12}.
\]
Use \(x=w+\bar w,\ y=\beta w+\bar\beta\bar w\) and \(P=(g-\bar\beta f)/(\beta-\bar\beta)\) after substitution. Thus the first complex component has linear term \(\lambda w\). No root of unity of orders 1 through 4 is possible by the trace. Remove quadratic terms with old variable \(w=H(\zeta,\bar\zeta)=\zeta+h_2\), using
\[
 (h_2)_{ij}=\frac{P_{ij}}{\lambda^i\bar\lambda^j-\lambda},\quad i+j=2 .
\]
In \(P\circ(H,\bar H)=H\circ P_{\rm new}\) the right side has no cubic contribution from \(h_2\) since the new quadratic part vanishes. Consequently the cubic resonant coefficient divided by \(\lambda\) is
\[
       D=\lambda^{-1}[\,\zeta^2\bar\zeta\,]P(H,\bar H),\qquad
                    -.197<\Im D<-.195 .
\]
This coefficient is unchanged by removing the nonresonant cubics. The computation does not require a symplectic quadratic formula. The quadratic conjugacy is unique with identity linear part, and the resonant cubic is independent of the cubic conjugacy. Equivalently one can first normalize the constant area scaling of the complex eigenbasis, changing the numerical twist by a nonzero scale, and use canonical Birkhoff normalization. The real part of \(D\) is zero by area preservation (after cubic normalization compare the rotational average of the degree-two Jacobian defect against the invariant smooth density). Its enclosing interval contains zero. The nonzero imaginary part is the twist in the stated scale.

I invoke the classical Moser invariant-curve theorem in its elliptic fixed point form for a real analytic area-preserving local diffeomorphism with no resonances through order four and nonzero first Birkhoff coefficient. These hypotheses just verified give invariant simple closed curves surrounding the fixed point arbitrarily close to it, and Lyapunov stability. The local intersection property follows also from area preservation of enclosed discs. In a sufficiently small such disc the folded map and its inverse keep all iterates regular and the crossing pattern persists. Unfold by reflection. Arrivals from infinity cannot enter these discs. There is positive area of nonescaping initial conditions in the full regular dynamics, and uniform hyperbolicity or decay to zero of survival area on every such neighborhood is impossible. This does **not** imply any particular slow decay in crossing count on the incoming curve. Even adjacency of arriving orbits to the innermost invariant curves cannot be inferred. See §5 for a different time-tail obstruction.

## 10. Exact rests and integer sampling

Use the sampling assumptions of Theorem C of P. There are finite constants \(A_*,D_*\) in the scaled units of P such that the following holds for every fixed \(J\). The proportion with a period having at most \(J\) **disjoint short excursions** before the half-period tends to zero, regardless of the number or duration of other excursions. For clarity, count the maximum number of disjoint closed time intervals strictly between release and the brake, of length \(<D_*\), on which \(Y<A_*\) throughout, having strict interior local minima of \(Y^2\) at two ordered times with a larger intervening value than at either minimum. This definition tolerates additional small dips and makes no fixed positive lower bound on amplitude. One can also require the two minima to be consecutive by choosing a consecutive pair about an intervening maximum inside the interval. The constants here are existential.

Indeed, choose \(A_*>H_*+1\), and \(D_*\) exceeding \(\pi(H_*^2+1/4)^{3/4}/\sqrt2+1\). Except on a length-zero set, the restricted phase either escapes hyperbolically or has infinitely many pairs of successive zeros with intervening maximum at most \(H_*\), by P Theorem B and §4 above. The duration of each such excursion has the stated sine comparison bound in §2. Choose \(J+1\) nonadjacent pairs, enlarge the intervals a little on both sides and impose strict value inequalities around the two simple zeros and at a higher point in between. This can be done with the two upper bounds strict. There is no earlier simultaneous restricted brake, by reversal and P Theorem B. The compact regularized prefix, the absence of a true rest on the initial inward fall, and P §§5 and 7 give persistence for all sufficiently thin triangles in a neighborhood of that phase, unless a collision intervenes. In detail the inner regularized velocity and outer velocity cannot vanish together on the compact prefix, so a classical brake cannot occur there. The true \(Y^2\) on a collision-free segment is analytic and nonconstant, making the two local dips strict at some interior minima. The transferring hyperbolic escape test covers the other case. A finite collection of closed subarcs in this full-length open cover captures arbitrarily near unit measure. Weak convergence of the clocks and small mass in probability give the conclusion. Thus merely allowing an unbounded number of near-parabolic flights is insufficient for a positive-density family of periods.

This still leaves exact second rests after complicated long histories. A necessary condition for a subsequential phase limit of periodic thin triangles is to be outside the open restricted escape set. Apart from the countable exceptions, the remaining infinite histories have no regular simultaneous rest at any fixed time. Exact rest supplies an analytic test on a fixed regular continuation but the index of the test can diverge. The zero sets need not have any useful uniform small-neighborhood estimate. As a logical counterexample to the sampling inference, for the actual equidistributed phases \(\alpha_n=\{F(n)\}\), the analytic tests \(1-\cos(2\pi(x-\alpha_j))=0\) are individually isolated on the circle and missed eventually in density for any fixed finite list, yet one test at \(j=n\) is passed exactly for every sample. This is not a model of the equations. It illustrates the missing uniform restriction on later tests. More generally, under equidistribution a subsequential positive proportion of periodic samples would yield a nonzero submeasure of Lebesgue measure supported outside the open escape set, by weak compactness and transfer on compact subarcs. It cannot charge any of the null sets above. I have no proof ruling out such a submeasure on the remaining phases and no independent arithmetic bound on the index or precision of the last rest.

## Reproduction and status

Run from this directory with Python 3, standard library only, assertions enabled.

~~~sh
python3 -B single.py > single.log
python3 -B saddles.py > saddles.log
python3 -B elliptic.py > elliptic.log
python3 -B elliptic.py 160 18 > elliptic_check.log
~~~

The small integer/rational comparisons in §§1–2 and the interval proof in §9 are the computational inputs. Sections 2–5 otherwise use analytic estimates, including P's collision and tail arguments. The arithmetic corollary also uses P's transfer. The floating point reconnaissance in [shoot.py](shoot.py) with [shoot.log](shoot.log) locates a bracket by ordinary Runge–Kutta integration. It carries no proof weight. The supplied survival surveys do not enter the proofs. Almost-sure escape for the remaining trajectories and density one of unrestricted nonperiodicity remain open in this report.
