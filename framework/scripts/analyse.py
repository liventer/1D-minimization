"""Сводные таблицы и векторные графики для сравнения методов. Нужна только стандартная библиотека."""
import csv, json, statistics, math, sys
from pathlib import Path
from itertools import groupby
from collections import defaultdict, Counter
from xml.sax.saxutils import escape

folder=Path(sys.argv[1] if len(sys.argv)>1 else 'results')
def read(name):
    with (folder/name).open(encoding='utf-8',newline='') as f: return list(csv.DictReader(f))
def write(name,data,empty_columns=None):
    with (folder/name).open('w',encoding='utf-8',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=list(data[0]) if data else empty_columns)
        writer.writeheader()
        writer.writerows(data)
def group(r):
    index=int(r['id'][1:])
    if index<=122:return 'interior'
    if index<=132:return 'kink'
    if index<=142:return 'edge'
    if index<=145:return 'offset'
    if index<=148:return 'scaled'
    return r['group']
def stats(rr):
    success=[r for r in rr if r["success"]=='1']
    def med(k,data):
        return statistics.median(float(r[k]) for r in data) if data else None
    def avg(k,data):
        return statistics.mean(float(r[k]) for r in data) if data else None
    def loss(k):
        return sum(r[k]=='0' for r in rr)
    return dict(n=len(rr),ok=len(success),pct=100*len(success)/len(rr),
        local=sum(r['local_hit']=='1' for r in rr),
        first=med('first_ops',success),full=med('ops',rr),
        nf=med('nf',rr),ng=med('ng',rr),score=avg('score',rr),
        err=med('err_x',rr),lost=loss('kept'),lost_obs=loss('obs_kept'),
        width=med('width',[r for r in rr if r['kept']!='-1']),
        obs=med('obs_width',[r for r in rr if r['obs_kept']!='-1']),
        ties=sum(int(r['ties'])>0 for r in rr),
        g3=statistics.median(int(r['ops'])+2*int(r['g_ops']) for r in rr),
        e10=statistics.median(int(r['ops'])+9*int(r['elem']) for r in rr))
rank=read("selection.csv")
names=[next(r['method'] for r in rank if r['family']==g and r['selected']=='1')
       for g in ['Armijo','Nonmonotone','Wolfe']]+['Golden','Fibonacci']
eps=json.loads((folder/'protocol.json').read_text())['eps']
results=read('results.csv')
data=defaultdict(list)
for r in results:
    g=group(r)
    groups=[g,'all']
    if g in ['interior','edge','scaled']: groups.append('common')
    for s in groups:
        for e in [float(r['eps']),0]:data[s,r['method'],e].append(r)
summary={(g,m,e):stats(records) for (g,m,e),records in data.items()}
write('summary.csv',[dict(group=g,method=m,eps=e,**stat) for (g,m,e),stat in summary.items()])
def split(records,fields):
    groups=defaultdict(list)
    for r in records: groups[tuple(r[k] for k in fields)].append(r)
    return [dict(zip(fields,key),**stats(rr)) for key,rr in groups.items()]
write('by_function.csv',split(results,['id','method','eps']))
write('pilot_summary.csv',split(read('pilot.csv'),['method']))
bad={(r["id"],r["eps"]) for r in results if group(r) in ("interior","edge","scaled") and r["success"]=="0"}
write('paired.csv',split([r for r in results if group(r) in ("interior","edge","scaled")
                           and (r["id"],r["eps"]) not in bad],['method']),
      ['method',*next(iter(summary.values()))])
write('by_class.csv',split(results,['method','group','eps']))
for g in ['common','interior','edge','offset','multiple','isolated','scaled','kink','plateau']:
    for m in names:
        if (g,m,0) in summary:
            s=summary[g,m,0]
            print(g,m,s['ok'],s['n'],s['first'],s['full'],s['lost'],s['lost_obs'])
# Разные штрихи и формы маркеров помогают различать методы при чёрно-белой печати.
colors=['#004c76','#c55c00','#087657','#783791','#393f49']
def chart(file,title,xticks,series,low,high,ticks):
    width,height=910,405
    svg=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">',
         '<rect width="100%" height="100%" fill="white"/>']
    def label(x,y,t,align="start",size=21):
        svg.append(f'<text font-family="Times New Roman" font-size="{size}" fill="#192732" text-anchor="{align}" x="{x}" y="{y}">{escape(str(t))}</text>')
    def line(x1,y1,x2,y2,c,w=1):
        svg.append(f'<path d="M{x1} {y1}L{x2} {y2}" stroke="{c}" stroke-width="{w}"/>')
    def X(i):return 387 if len(xticks)==1 else 90+594*i/(len(xticks)-1)
    def Y(v):return 338-270*(v-low)/(high-low)
    label(16,30,title,size=24)
    for v in ticks:
        label(76,Y(v)+7,f'{v:g}'.replace('.',','),'end')
        line(87,Y(v),694,Y(v),'#bac6cd')
    for i,txt in enumerate(xticks):
        if len(xticks)<=10 or i%2==0: label(X(i),369,txt,'middle')
    for j,(m,v) in enumerate(series):
        color=colors[names.index(m)]
        def marker(x,y):
            shape=names.index(m)
            if shape==0: svg.append(f'<circle cx="{x}" cy="{y}" r="5" fill="{color}"/>')
            elif shape==1: svg.append(f'<rect x="{x-5}" y="{y-5}" width="10" height="10" fill="{color}"/>')
            elif shape==2: svg.append(f'<path d="M{x} {y-7}l7 12h-14Z" fill="{color}"/>')
            elif shape==3: svg.append(f'<path d="M{x} {y-7}l7 7 -7 7 -7 -7Z" fill="{color}"/>')
            else:
                line(x-6,y-6,x+6,y+6,color,3)
                line(x-6,y+6,x+6,y-6,color,3)
        dash=['','9 5','4 4','12 5 3 5',''][names.index(m)]
        # Если все запуски неудачны, медиана не определена. Оставляем разрыв на графике.
        for valid,segment in groupby(enumerate(v),lambda pair:pair[1] is not None):
            if not valid:continue
            xy=[(X(k),Y(t)) for k,t in segment]
            pts=" ".join(f"{x},{y}" for x,y in xy)
            if len(xy)>1:
                svg.append(f'<polyline points="{pts}" fill="none" stroke="{color}" stroke-width="3" stroke-dasharray="{dash or "none"}"/>')
            for x,y in xy:marker(x,y)
        y=98+47*j
        line(719,y,759,y,color,3);marker(739,y)
        label(770,y+7,m,size=20)
    svg.append('</svg>')
    (folder/file).write_text('\n'.join(svg),encoding='utf-8')

tran=str.maketrans('0123456789-','⁰¹²³⁴⁵⁶⁷⁸⁹⁻')
def epsilon_label(e):
    power=round(math.log10(e))
    if e==float(f'1e{power}'):return '10'+str(power).translate(tran)
    return str(e).replace('.',',')
xticks=[epsilon_label(e) for e in eps]
def compare(metric):
    return [(m,[summary['common',m,e][metric] for e in eps]) for m in names]
s=compare('first')
peak=max((x for _,v in s for x in v if x is not None),default=0)
hi=max(200,math.ceil(peak/200)*200)
chart('cost.svg','Медиана числа операций до точности ε',xticks,s,0,hi,range(0,hi+1,1000 if hi>=1000 else 100))
s=compare('pct')
lo=min(90,math.floor(min(min(v) for m,v in s)/10)*10)
chart('success.svg','Доля ответов в пределах ε, %',xticks,s,lo,100,range(lo,101,5 if lo>=60 else 10))
# Для каждого порога считаем долю успешных запусков, уложившихся в него
# до первого попадания в допуск. В знаменателе учитываем все запуски.
target=min(eps,key=lambda e:abs(math.log10(e)+6))
ticks=list(range(0,3201,200))
series=[]
profile=[]
for m in names:
    runs=data['common',m,target]
    costs=[int(r['first_ops']) for r in runs if r['success']=='1']
    values=[]
    for threshold in ticks:
        hits=sum(c<=threshold for c in costs)
        values.append(100*hits/len(runs))
        profile.append(dict(method=m,eps=target,threshold=threshold,
                            hits=hits,runs=len(runs),pct=values[-1]))
    series.append((m,values))
write('budget.csv',profile)
chart('trajectory.svg','Доля успешных запусков с затратами до указанного порога, %',
      ticks,series,0,100,range(0,101,20))
