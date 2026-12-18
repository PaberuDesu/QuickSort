import csv
import math
import re
from pathlib import Path

def read(name):
    with open(name, newline='') as f:
        rows = csv.reader(f)
        next(rows)
        return [tuple(map(float, row)) for row in rows]

times = read('timings.csv')
limits = read('thresholds.csv')
limit = int(re.search(r'insertionLimit = (\d+)', Path('QuickSort.h').read_text(encoding='utf8'))[1])
svg = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 960 780" font-family="Segoe UI, sans-serif" fill="#192c46">',
       '<rect width="960" height="780" fill="white"/>']
blue, orange, green = '#2356bd', '#c34a17', '#007661'

def label(x, y, text, size=15, color='#192c46', anchor='start'):
    svg.append(f'<text x="{x}" y="{y}" text-anchor="{anchor}" font-size="{size}" fill="{color}">{text}</text>')

def line(x, y, x2, y2, color='#dce4ec', width=1, dash='none'):
    svg.append(f'<line x1="{x}" y1="{y}" x2="{x2}" y2="{y2}" stroke="{color}" stroke-width="{width}" stroke-dasharray="{dash}"/>')

label(55, 42, 'Время сортировки одного массива, мкс', 25)
for x, name, color in [(55, 'QuickSort', blue), (230, 'Вставки', orange), (405, f'Порог гибридной сортировки · {limit}', green)]:
    line(x, 76, x+30, 76, color, 3)
    label(x+40, 81, name, 16, color)

top = math.ceil(max(max(q, s) for n, q, s in times) / 3000) * 3
def X(n): return 76 + 2.15*n
def Y(ns): return 423 - 310*ns/(1000*top)
for i in range(7):
    y = Y(i*top*1000/6)
    line(76, y, X(384), y)
    label(62, y+5, f'{i*top/6:g}', anchor='end')
for n in range(0, 385, 32):
    label(X(n), 448, n, anchor='middle')
line(X(limit), 113, X(limit), 423, green, 2, '6 5')
label(X(limit)+8, 134, limit, 16, green)
for i, color in [(1, blue), (2, orange)]:
    points = ' '.join(f'{X(row[0]):.1f},{Y(row[i]):.1f}' for row in times)
    svg.append(f'<polyline points="{points}" stroke="{color}" stroke-width="3" fill="none"/>')
for (a,q,s), (b,r,t) in zip(times, times[1:]):
    if q > s and r <= t:
        k = (q-s)/(q-s+t-r)
        x, y = X(a+k*(b-a)), Y(q+k*(r-q))
        svg.append(f'<circle cx="{x}" cy="{y}" r="5"/>')
        line(x, y, x-35, y-62, '#192c46')
        label(x-40, y-66, f'Пересечение · {a:g}–{b:g}', anchor='end')
        break
label(490, 477, 'Количество элементов', anchor='middle')
label(55, 531, 'Гибридная сортировка · 8192 элемента', 23)
label(55, 562, 'Время в мкс над столбцами, порог вставок под ними')
for i, (n, ns) in enumerate(limits):
    x = 89 + i*54
    height = 97*ns/max(v for _, v in limits)
    color = green if n == limit else '#afc6e7'
    line(x, 695, x, 695-height, color, 32)
    label(x, 687-height, round(ns/1000), 14, anchor='middle')
    label(x, 719, int(n), 15, green if n == limit else '#192c46', 'middle')
label(55, 760, 'AMD Ryzen 5 2600X   /   GCC 15.1.0   /   C++17   /   -O2   /   случайные int   /   медиана 9 замеров', 15)
Path('results.svg').write_text('\n'.join(svg + ['</svg>']), encoding='utf8')
