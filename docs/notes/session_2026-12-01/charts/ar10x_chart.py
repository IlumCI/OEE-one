#!/usr/bin/env python3
# Report widget for AR10-x1/x2: forest plot of s = w(5,6)/w(1,2) - 1 with 95% bootstrap intervals, by condition and
# seed, from the tools/w/ar10x1_stats.py outputs in docs/results/ar10/x1. Prints the module source.
import re
R='/home/user/OEE-one/docs/results/ar10/x1/'
def rd(f):
  o={}
  for l in open(R+f):
    m=re.search(r'^(\S+) .*\| s ([+-][0-9.]+) \[([+-][0-9.]+), ([+-][0-9.]+)\]',l)
    if m:o[m.group(1)]=(float(m.group(2)),float(m.group(3)),float(m.group(4)))
  return o
x1=rd('verdict.txt');x2=rd('x2_stats.txt');t6=rd('t6000_stats.txt');lt=rd('lt3_e2000_stats.txt')
G=[('AR10 champions, payoff as trained (art_pay 150)',[(s,x1['s%d_e1000.txt'%s],s<4) for s in (1,2,3,4)]),
   ('AR10 champions, art_pay 300',[(s,x2['s%d_e1000_pay300.txt'%s],s<4) for s in (1,2,3,4)]),
   ('AR10 champions, art_pay 600',[(s,x2['s%d_e1000_pay600.txt'%s],s<4) for s in (1,2,3,4)]),
   ('AR10 champions, 6,000-tick games (reported)',[(s,t6['s%d_e1000_t6000.txt'%s],False) for s in (1,2,3)]),
   ('AR8c LT3 champions (reported)',[(s,lt['lt3_s%d_e2000.txt'%s],False) for s in (1,2,3,4,5,6)])]
rows=[]
for gi,(g,rs) in enumerate(G):
  for s,(v,lo,hi),dec in rs:rows.append("{grp:%d, cond:'%s', seed:'seed %d', s:%.3f, lo:%.3f, hi:%.3f, dec:%s}"%(gi,g,s,v,lo,hi,'true' if dec else 'false'))
T='Paying more for knowledge turns selection against fidelity in every AR10 champion'
code=("export default () => <claude.Visualize data-claude-component='ar10x-forest' sources={{rows:{kind:'data', data:["+",".join(rows)+"]}}}>{({rows, datum}) => { "
"const groups = [...new Set(rows.map(r => r.cond))]; const left = 200, right = 700, y0 = 100, rh = 19, gh = 26; "
"const xs = (v) => left + (v + 0.2) / 0.35 * (right - left); let yy = y0; const pos = []; "
"groups.forEach((g, gi) => { yy += gh; rows.filter(r => r.grp === gi).forEach(r => { pos.push({r, y: yy}); yy += rh; }); }); const H = yy + 44; "
"return <svg viewBox={`0 0 800 ${H}`} role='img' aria-label='TITLE' fontSize='12'>"
"<text data-claude-text-id='title' x='0' y='22' fontSize='15' fill='var(--cds-text-primary)'>TITLE</text>"
"<text data-claude-text-id='subtitle' x='0' y='44' fill='var(--cds-text-secondary)'>s = offspring per newborn keeping 31/32 or 63/64 of its parent's learned synapses, over 1/2 or 3/4, minus 1.</text>"
"<text data-claude-text-id='subtitle2' x='0' y='62' fill='var(--cds-text-secondary)'>Fidelity drawn at random at birth; dot = estimate, bar = 95% interval over 64 held-out arenas. Dashed: s = -0.05 and +0.05.</text>"
"{[-0.15, -0.1, -0.05, 0, 0.05, 0.1].map(v => <g key={v}><line x1={xs(v)} x2={xs(v)} y1={y0 + 8} y2={H - 36} stroke={v === 0 ? 'var(--cds-text-secondary)' : 'var(--cds-chart-grid)'} strokeDasharray={Math.abs(v) === 0.05 ? '4 3' : undefined}/><text x={xs(v)} y={H - 20} textAnchor='middle' fill='var(--cds-text-secondary)' fontSize='10'>{(v > 0 ? '+' : '') + v.toFixed(2)}</text></g>)}"
"<text x={xs(-0.2)} y={H - 4} fill='var(--cds-text-secondary)' fontSize='10'>against fidelity</text><text x={xs(0.15)} y={H - 4} textAnchor='end' fill='var(--cds-text-secondary)' fontSize='10'>for fidelity</text>"
"{groups.map((g, gi) => { const p0 = pos.find(p => p.r.grp === gi); return <text key={g} x='0' y={p0.y - 12} fill='var(--cds-text-primary)' fontSize='12'>{g}</text>; })}"
"{pos.map(({r, y}) => <g key={r.cond + r.seed} {...datum(r, 's')}><text x='12' y={y + 4} fill='var(--cds-text-secondary)'>{r.seed}</text>"
"<line x1={xs(r.lo)} x2={xs(r.hi)} y1={y} y2={y} stroke={r.dec ? 'var(--cds-chart-categorical-1)' : 'var(--cds-chart-muted)'} strokeWidth='2' strokeLinecap='round'/>"
"<circle cx={xs(r.s)} cy={y} r='4' fill={r.dec ? 'var(--cds-chart-categorical-1)' : 'var(--cds-chart-muted)'} stroke='var(--cds-surface-primary, white)' strokeWidth='1'><title>{`${r.cond}, ${r.seed}: s ${r.s >= 0 ? '+' : ''}${r.s.toFixed(3)} [${r.lo.toFixed(3)}, ${r.hi.toFixed(3)}]`}</title></circle>"
"<text x={right + 14} y={y + 4} fill='var(--cds-text-secondary)' fontSize='11'>{(r.s >= 0 ? '+' : '') + r.s.toFixed(3)}</text></g>)}"
"<g data-claude-anchor='legend'><circle cx='6' cy='80' r='4' fill='var(--cds-chart-categorical-1)'/><text data-claude-text-id='legend-a' x='16' y='84' fill='var(--cds-text-secondary)'>decides (seeds 1-3 of a pre-registered test)</text><circle cx='306' cy='80' r='4' fill='var(--cds-chart-muted)'/><text data-claude-text-id='legend-b' x='316' y='84' fill='var(--cds-text-secondary)'>reported only</text></g>"
"</svg>; }}</claude.Visualize>;")
print(code.replace('TITLE',T))
