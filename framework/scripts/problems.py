"""Definitions shared by the C++ generator and the independent analytic audit.

Each formula is written in t = x - shift. Roots are specified in t coordinates.
Only the definitions below (never external input) enter the expression compiler.
"""
from math import pi, sqrt, log, exp
from dataclasses import dataclass

@dataclass
class Case:
    group: str
    f: str
    interval: tuple
    roots: tuple = (0.,)
    optimum: float = 0.
    local: tuple = ()
    diff: bool = True
    shift: float = 0.
    proof: str = ""
    mode: str = "single"

cases = []
def block(group, proof, functions, interval=(-1.5, 2.), diff=True):
    for formula in functions.split():
        cases.append(Case(group, formula, interval, diff=diff,
                          shift=[.125,-.375,.625,-.25,.875][len(cases)%5], proof=proof))

# Sequestered selection suite. No formula appears in the main benchmark.
block("pilot","P", """
t*t*(2+t*t)+log1p(t**6)
t*t*(2+t+t**4+t**8+t**10)
log1p(t*t+t**6)
expm1(t*t/3)+atan(t**6)
atan(t*t+t**4)
atan(t*t)/(2+atan(t*t))
sinh(t)**2+t**4
t*t+sin(t)**4+t**8
t*t*(3-t+t**2)+expm1(t*t)
t**4/(1+t*t)+atan(t**8)
t*t*exp(t/3)+t**4
t**6+t*t/10+atan(t**8)
""")
block("polynomial","A", """
t*t
t*t+t**4
t*t+t**6
t*t+t**4+t**8
t*t*(1+t**4)**2
t*t*(1+t*t)**3
t*t+t**8+t**10
t*t*(1+t**6)**3
t*t*(1+t*t+t**6)**2
t*t*(2+t**2+t**8)**3
""")
block("flat","A", """
t**4
t**6
t**8
t**12
t**4+t**6
t**6+t**10
t**8+t**14+t**18
t**4*(1+t*t)**3
t**6*(1+t**4)**2
t**10*(1+t*t+t**6)
""")
block("skew","B", """
t*t*(1-t+t*t)
t*t*(2+t+t**4)
t*t*(2-t+t**6)
t*t*(2+t**3+t**6)
t*t*(1-t**3+t**6+t**8)
t**4*(1+t+t*t)
t**4*(1-t**3+t**6)
t**6*(2+t**3+t**6+t**10)
t*t*(1+t+t*t+t**8)
t*t*(1-t+t*t+t**4+t**6)
""")
block("rational","C", """
t*t/(1+t*t)
t**4/(1+t**4)
t**6/(1+t*t)
t*t/(1+t*t)**0.5
t**4/(1+t*t)**2
t**8/(1+t**6)
t**6/(1+t*t)**2
t**4/(1+t*t+t**4)
t*t*(1+t*t)/(1+t*t+t**4)
t**6/(1+t*t+t**4+t**6)
""")
block("exp","A", """
expm1(t*t)
1-exp(-t*t)
expm1(t**4)
expm1(t*t)+t**4
t*t*exp(t*t)
t**4*exp(t*t)
t*t*expm1(t*t)
1-exp(-t**4)
t*t+1-exp(-t**6)
expm1(t*t/(1+t*t))
""")
block("log","A", """
log1p(t*t)
log1p(t**4)
log1p(t*t+t**4)
log1p(log1p(t*t))
log1p(t*t)**2
t*t*log1p(t*t)
t*t+log1p(t**6)
log1p(t*t/(1+t*t))
log1p(t*t*exp(t*t))
log1p(t**4)**3
""")
block("hyperbolic","A", """
sinh(t)**2
cosh(t)-1
tanh(t)**2
asinh(t)**2
t*sinh(t)
t*tanh(t)
t*asinh(t)
tanh(t*t)
sinh(t*t)+t**4
log(cosh(t))
""")
block("trig","D", """
sin(t)**2
tan(t)**2
1-cos(t)
t*sin(t)
t*tan(t)
sin(t)**4+t*t
sin(t)*tan(t)
sin(t)**2/(1+cos(t)**2)
t*t*(1-cos(t))
expm1(sin(t)**2)
""",(-1.25,1.375))
block("inverse","A", """
atan(t)**2
t*atan(t)
atan(t*t)
atan(t**4)
atan(t)**4+t**6
atan(log1p(t*t))
t*t*atan(t*t)
atan(t*t/(1+t*t))
asinh(atan(t))**2
atan(sinh(t))**2
""")
block("narrow","A", """
sqrt(1+10000*t*t)-1
log1p(1000000*t*t+t**4)
atan(100000*t*t)+t*t
10000*t*t+expm1(t*t)
t*t+sqrt(t*t+1e-12)-1e-6
t**4+log1p(10000*t**6)
tanh(100*t)**2+t*t
log1p(10000*t*t)**2+t**6
t*atan(100000*t)+t**4
t*t/(1e-10+t*t)+t**4
""")
block("asymmetric","E", """
expm1(t)-t
expm1(-t)+t
t*expm1(t)
expm1(t)**2
expm1(t)**4+t*t
t*t*exp(t/2)
t**4*exp(-t)
t**6*exp(t)
t*t/(3+t)
t*t/(3-t)
""")
block("kink","K", """
abs(t)
abs(t)+t*t
abs(t)+t**4
abs(t)+t/2
abs(t)+sin(t)**2
log1p(abs(t))
sqrt(abs(t))
expm1(abs(t))
abs(t)/(1+abs(t))
abs(t)*(2+t+t*t)
""",(-1.,1.25),False)
def add(group,f,ab,roots,opt,proof,local=(),diff=True,mode="single"):
    cases.append(Case(group,f,ab,roots,opt,local,diff,0.,proof,mode))

for f,ab,r,v in [
    ("t",(0,3),0,0),("-t",(-2,1),1,-1),("exp(t)",(-1,2),-1,exp(-1)),
    ("log(t)",(.5,4),.5,log(.5)),("1/t",(1,4),4,.25),
    ("sqrt(t)",(.25,2),.25,.5),("t**3",(-2,1),-2,-8),
    ("-t**5",(-1,2),2,-32),("atan(t)",(-1,2),-1,-pi/4),
    ("t+sin(t)",(-2,1),-2,-2-__import__('math').sin(2))]:
    add("edge",f,ab,(r,),v,"F")
for f,v in [("1e12+t*t",1e12),("1e9+expm1(t*t)",1e9),
            ("1e8+log1p(t**4)",1e8),("1e-18*t*t+t**8+t**12",0),
            ("1e-12*t*t*(1+t**6+atan(t*t))",0),("1e12*t*t+t**4+t**14",0)]:
    add("scale",f,(-1.5,2.),(0.,),v,"G")
add("plateau","(abs(t-0.25)+abs(t+0.25)-0.5)**2",(-2.,1.5),((-.25,.25),),0,"H",diff=False)
add("plateau","abs(t)+abs(t-1)",(-1.,3.),((0.,1.),),1,"H",diff=False)

def multi(f,ab,roots,v,local,windows,proof):
    add("multiple",f,ab,roots,v,proof,local,mode="multi")
    for lo,hi,r,y in windows:
        add("isolated",f,(lo,hi),(r,),y,proof,mode="window")
multi("sin(t)",(0,4*pi),(1.5*pi,3.5*pi),-1,(0.,),
      [(pi,2*pi,1.5*pi,-1),(3*pi,4*pi,3.5*pi,-1)],"M1")
multi("t**4/4-t**3/3-t*t",(-2,3),(2.,),-8/3,(-1.,),
      [(-2,0,-1.,-5/12),(0,3,2.,-8/3)],"M2")
multi("(t*t-1)**2",(-2,2),(-1.,1.),0,(),[(-2,0,-1.,0),(0,2,1.,0)],"M3")
multi("cos(t)",(-2*pi,2*pi),(-pi,pi),-1,(),[(-2*pi,0,-pi,-1),(0,2*pi,pi,-1)],"M4")
multi("sin(t)**2",(-4,4),(-pi,0.,pi),0,(),[(-4,-2,-pi,0),(-1,1,0.,0),(2,4,pi,0)],"M5")
multi("(t*t-4)**2*t*t",(-3,3),(-2.,0.,2.),0,(),[(-3,-1.5,-2.,0),(-1,1,0.,0),(1.5,3,2.,0)],"M6")
multi("(t*t-2)**2*(1+t*t)",(-2,2),(-sqrt(2),sqrt(2)),0,(),[(-2,0,-sqrt(2),0),(0,2,sqrt(2),0)],"M7")
multi("1+sin(t)*cos(t)",(-pi,pi),(-pi/4,3*pi/4),.5,(-pi,),
      [(-pi/2,0,-pi/4,.5),(pi/2,pi,3*pi/4,.5)],"M8")
