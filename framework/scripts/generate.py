"""Генерация каталога функций на C++ с символьным вычислением производных.

Запускайте скрипт из корня проекта. Формулы берём только из problems.py.
В сгенерированном коде общие подвыражения вычисляются один раз.
Для сборки и запуска программы на C++ интерпретатор Python не требуется.
"""
import ast
import json
from pathlib import Path
from problems import cases

FRAMEWORK = Path(__file__).resolve().parents[1]

def op(k,x,y=None):
    if k=="*":
        if 0 in (x,y): return 0
        if x==1: return y
        if y==1: return x
    if k=="+":
        if x==0: return y
        if y==0: return x
    if k=="-" and y==0: return x
    if k=="pow" and y==1: return x
    if k=="pow" and y==0: return 1
    return (k,x,y)

def parse(node):
    if isinstance(node,ast.Constant): return node.value
    if isinstance(node,ast.Name) and node.id=="t": return "t"
    if isinstance(node,ast.UnaryOp): return op("-",0,parse(node.operand))
    if isinstance(node,ast.BinOp):
        return op({ast.Add:"+",ast.Sub:"-",ast.Mult:"*",ast.Div:"/",ast.Pow:"pow"}[type(node.op)],
                  parse(node.left),parse(node.right))
    if isinstance(node,ast.Call): return op(node.func.id,parse(node.args[0]))
    raise ValueError(node)

def diff(e):
    if e=="t": return 1
    if not isinstance(e,tuple): return 0
    k,x,y=e
    u=diff(x)
    if k in ("+","-"): return op(k,u,diff(y))
    if k=="*": return op("+",op("*",u,y),op("*",x,diff(y)))
    if k=="/":
        return op("/",op("-",op("*",u,y),op("*",x,diff(y))),op("*",y,y))
    if k=="pow": return op("*",op("*",y,op("pow",x,y-1)),u)
    z=op("*",x,x)
    factor={
        "atan":op("/",1,op("+",1,z)), "asinh":op("/",1,op("sqrt",op("+",1,z))),
        "tanh":op("-",1,op("*",e,e)), "tan":op("+",1,op("*",e,e)),
        "sin":op("cos",x), "cos":op("-",0,op("sin",x)),
        "sinh":op("cosh",x), "cosh":op("sinh",x),
        "log":op("/",1,x), "log1p":op("/",1,op("+",1,x)),
        "sqrt":op("/",0.5,e), "exp":e, "expm1":op("exp",x)}[k]
    return op("*",factor,u)

def emit(expr,shift):
    cache={}
    lines=[]
    def visit(e):
        if e=="t":
            if not shift: return "x"
            if "t" not in cache:
                lines.append(f"const Real t=x-({shift});")
                cache["t"]="t"
            return "t"
        if not isinstance(e,tuple): return str(float(e))
        if e in cache: return cache[e]
        k,x,y=e
        a=visit(x)
        if y is None: rhs=f"opt::{k}({a})"
        elif k=="pow": rhs=f"opt::pow({a},{visit(y)})"
        else: rhs=f"{a} {k} {visit(y)}"
        v=f"v{len(cache)}"
        lines.append(f"const Real {v}={rhs};")
        cache[e]=v
        return v
    result=visit(expr)
    formal="Real x" if "x" in result or any("x" in line for line in lines) else "Real"
    return "[]("+formal+")->Real { "+" ".join(lines)+" return "+result+"; }"

def generate():
    lines=['// Каталог создан скриптом framework/scripts/generate.py. Формулы задаются в framework/scripts/problems.py.',
           '#include "opt/core.hpp"','namespace opt {','std::vector<Problem> catalogue(){',
           '    std::vector<Problem> out;']
    data=[]
    for i,c in enumerate(cases,1):
        key=f"T{i:03}"
        e=parse(ast.parse(c.f,mode="eval").body)
        f=emit(e,c.shift)
        g=emit(diff(e),c.shift) if c.diff else "nullptr"
        a,b=[float(t+c.shift) for t in c.interval]
        roots=[(r[0]+c.shift,r[1]+c.shift) if isinstance(r,tuple) else (r+c.shift,r+c.shift) for r in c.roots]
        sol=",".join("{"+str(x)+","+str(y)+"}" for x,y in roots)
        loc=",".join(str(x+c.shift) for x in c.local)
        lines.append(f'    out.push_back(Problem{{"{key}","{c.group}",{a},{b},\n        {f},\n        {g},\n        {{{sol}}},{c.optimum},{{{loc}}},{str(c.mode!="multi").lower()}}});')
        data.append(dict(id=key,**vars(c),a=a,b=b,solutions=roots))
    lines+=['    return out;','}','} // пространство имён opt']
    (FRAMEWORK/'src/catalogue.cpp').write_text('\n'.join(lines)+'\n',encoding='utf-8',newline='\n')
    (FRAMEWORK/'research/catalogue.json').write_text(json.dumps(data,indent=2)+'\n',encoding='utf-8',newline='\n')
    print(len(data),"cases including pilot and windows")

if __name__=="__main__": generate()
