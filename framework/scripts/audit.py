"""Проверка новой серии или сверка опубликованных результатов без изменения файлов."""
import argparse
import ast
import csv
import json
from io import TextIOWrapper
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile
from collections import defaultdict, Counter
from functools import lru_cache
import mpmath as mp
from problems import cases

mp.mp.dps = 95
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('folder', nargs='?', type=Path, default=Path('results'))
parser.add_argument('--check', action='store_true', help='Compare existing audit files without overwriting them')
args = parser.parse_args()
folder = args.folder
protocol=json.loads((folder/'protocol.json').read_text())
budget=protocol["budget"]
def check(v,msg):
    if not v: raise ValueError(msg)
def rows(name):
    if name in ('pilot_trace.csv', 'trace.csv', 'probes.csv') and not (folder/name).is_file():
        with ZipFile(folder/'traces.zip') as archive, archive.open(name) as stream:
            with TextIOWrapper(stream, encoding='utf-8', newline='') as f:
                yield from csv.DictReader(f)
        return
    with (folder/name).open(encoding='utf-8',newline='') as f:
        yield from csv.DictReader(f)

def function(s):
    """Преобразует дерево выражения в операции над числами mpf с сохранением десятичных констант."""
    def node(e):
        if isinstance(e,ast.Name) and e.id=='t': return lambda t:t
        if isinstance(e,ast.Constant):
            val=mp.mpf(str(e.value))
            return lambda t: val
        if isinstance(e,ast.UnaryOp):
            x=node(e.operand)
            return lambda t:-x(t)
        if isinstance(e,ast.BinOp):
            x=node(e.left); y=node(e.right)
            op={ast.Add:mp.fadd,ast.Sub:mp.fsub,ast.Mult:mp.fmul,
                ast.Div:mp.fdiv,ast.Pow:mp.power}[type(e.op)]
            return lambda t:op(x(t),y(t))
        if isinstance(e,ast.Call):
            fn=abs if e.func.id=='abs' else getattr(mp,e.func.id)
            arg=node(e.args[0])
            return lambda t:fn(arg(t))
        raise ValueError(e)
    return node(ast.parse(s,mode='eval').body)

functions=[function(c.f) for c in cases]
def exact(c,x):
    if c.proof in ('M1','M4','M5','M8'):
        return mp.pi*round(4*x/float(mp.pi))/4
    if c.proof=='M7': return mp.sign(x)*mp.sqrt(2)
    return mp.mpf(x)
def reference(c,x):
    roots=[r if isinstance(r,tuple) else (exact(c,r),)*2 for r in c.roots]
    z=min((max(l,min(r,x)) for l,r in roots),key=lambda q: abs(q-x))
    return z
@lru_cache(maxsize=131072)
def errors(i,x):
    c=cases[i]; f=functions[i]
    t=mp.mpf(x)-c.shift
    z=reference(c,t)
    diff=f(t)-f(z)
    check(diff>=-mp.mpf('1e-70'),f"negative gap {i+1} {x} {diff}")
    return abs(t-z),max(mp.mpf(0),diff)
def key(r):
    return r['id'],r['method'],r['eps'],r['start']
def run(output):
    # Удаляем прежний результат, чтобы при сбое не осталось отметки об успешной проверке.
    (output/'audit.json').unlink(missing_ok=True)
    check(protocol["cases"]==len(cases),"catalogue size mismatch")
    eps=set(protocol['eps'])
    starts=len(protocol['fractions'])
    check(len(eps)==len(protocol['eps']) and len(set(protocol['fractions']))==starts,
          "duplicate protocol parameters")
    for i,c in enumerate(cases):
        f=functions[i]
        val=f(reference(c,mp.mpf(0)))
        check(abs(val-c.optimum)<mp.mpf('2e-15'),f"wrong optimum {i+1}")
        for k in range(129):
            x=mp.mpf(c.interval[0])+(mp.mpf(c.interval[1])-c.interval[0])*k/128
            check(f(x)>=val-mp.mpf('1e-70'),f"smaller value on grid {i+1}")
    ranking=defaultdict(list)
    n=0
    with (output/'accuracy.csv').open('w',newline='',encoding='utf-8') as target:
        writer=csv.writer(target)
        writer.writerow(['id','method','eps','start','err_x_mp','err_f_mp'])
        for name in ['pilot.csv','results.csv']:
            for r in rows(name):
                i=int(r['id'][1:])-1
                ex,ef=errors(i,float(r['x']))
                ok=ex<=float(r['eps'])
                check(int(r['success'])==int(ok),f"analytic accuracy mismatch {key(r)}")
                check(int(r['score'])==(int(r['first_ops']) if ok else budget),f"score {key(r)}")
                for fields in (['add','mul','div','cmp','elem'],['algorithm','f_ops','g_ops']):
                    check(sum(int(r[j]) for j in fields)==int(r['ops'])<=budget,f"cost {key(r)}")
                if name=='pilot.csv':
                    ranking[r['family'],r['method']].append(r)
                    continue
                writer.writerow([*key(r),mp.nstr(ex,20),mp.nstr(ef,20)])
                n+=1
    check(n==protocol['runs'],'incomplete results')
    selection=list(rows('selection.csv'))
    check(len(selection)==len(ranking)==protocol['candidates'] and
          {(s['family'],s['method']) for s in selection}==set(ranking),'incomplete selection')
    expected_pilot=sum(c.group=='pilot' for c in cases)*len(eps)*starts
    for s in selection:
        family=s['family']
        candidate=ranking[family,s['method']]
        check(len(candidate)==int(s['runs'])==expected_pilot and
              sum(int(r['success']) for r in candidate)==int(s['solved']),
              f"pilot coverage {s['method']}")
        def score(k):
            rr=ranking[k]
            return (sum(int(r["score"]) for r in rr),-sum(int(r['success']) for r in rr),
                    sum(int(r['ops']) for r in rr),k[1])
        win=min((k for k in ranking if k[0]==family),key=score)
        check(int(s['selected'])==int(win[1]==s['method']),f"ranking {family}")
    lookup={key(r):r for r in rows('results.csv')}
    check(len(lookup)==n,'duplicate main runs')
    pilot={key(r):r for r in rows('pilot.csv')}
    check(len(pilot)==expected_pilot*len(ranking),'duplicate pilot runs')
    winners={s['method'] for s in selection if s['selected']=='1'}
    check(len(winners)==3,'incomplete family selection')
    observed=Counter((k[0],k[1],float(k[2])) for k in (*lookup,*pilot))
    expected=Counter()
    for i,c in enumerate(cases,1):
        for e in eps:
            if c.group=='pilot':
                for _,method in ranking:expected[f'T{i:03}',method,e]=starts
            else:
                for method in ('Golden','Fibonacci'):expected[f'T{i:03}',method,e]=1
                if c.diff:
                    for method in winners:expected[f'T{i:03}',method,e]=starts
    check(observed==expected,'unexpected case, method or tolerance coverage')
    hits={}; previous={}
    from itertools import chain
    for t in chain(rows('trace.csv'),rows('pilot_trace.csv')):
        k=key(t); c=cases[int(k[0][1:])-1]
        check(int(t['j'])==(int(previous[k]['j'])+1 if k in previous else 0),
              f"missing or duplicate iteration {k}")
        x=float(t['x'])
        if c.proof.startswith('M'):
            theta=mp.mpf(x)-c.shift
            delta=abs(theta-reference(c,theta))
        else:
            root=c.roots[0]
            l,r=root if isinstance(root,tuple) else (root,root)
            delta=max(l+c.shift-x,0,x-r-c.shift)
        if delta<=float(t['eps']): hits.setdefault(k,t['ops'])
        if k in previous:
            prev=previous[k]
            check(int(t['ops'])>=int(prev['ops']),f"cost decreases {k}")
            if t['method'] in ('Golden','Fibonacci'):
                check(float(prev['a'])<=float(t['a'])<=float(t['b'])<=float(prev['b']),f"bracket {k}")
            else:
                check(float(t['d']) in [-1,1] and 0<float(t['alpha'])<=float(t['limit']),f"direction {k}")
        previous[k]=t
    check(previous.keys()==lookup.keys()|pilot.keys(),'trajectory coverage')
    for k,r in chain(lookup.items(),pilot.items()):
        check(previous[k]['j']==r['iterations'],f"iteration count {k}")
        check(hits.get(k,'')==r['first_ops'] and previous[k]['x']==r['x'],f"trajectory {k}")
    probes=Counter()
    for t in rows('probes.csv'):
        probes[key(t),t['kind']]+=1
    for k,r in lookup.items():
        if r['status']!='budget':
            check(all(probes[k,j]==int(r['n'+j]) for j in 'fg'),f"probe count {k}")
    summary=dict(precision=mp.mp.dps,grid_points_per_case=129,analytic_cases=len(cases),
                 verified_main=n,verified_pilot=sum(map(len,ranking.values())),
                 candidates=len(ranking),checked_traces=len(previous),status='passed')
    (output/'audit.json').write_text(json.dumps(summary,indent=2)+'\n',encoding='utf-8')
    return summary

if __name__ == '__main__':
    if args.check:
        with TemporaryDirectory() as temp:
            output = Path(temp)
            summary = run(output)
            for name in ('accuracy.csv', 'audit.json'):
                check((folder/name).read_text(encoding='utf-8') == (output/name).read_text(encoding='utf-8'),
                      f"published data mismatch: {name}")
            print(summary)
    else:
        print(run(folder))
