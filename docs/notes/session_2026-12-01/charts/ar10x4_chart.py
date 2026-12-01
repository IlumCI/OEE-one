#!/usr/bin/env python3
# Report widget for AR10-x4: s by arm (K: fidelity on the symbol head only; B: on the action synapses only), seed and
# art_pay, with 95% intervals, from docs/results/ar10/x1/x4_stats.txt. Prints the module source.
import re
T={};cur=None
for l in open('/home/user/OEE-one/docs/results/ar10/x1/x4_stats.txt'):
  m=re.match(r'x4_s(\d)_pay(\d+)_split(\d)\.txt',l)
  if m:cur=(int(m.group(1)),int(m.group(2)),int(m.group(3)));continue
  m=re.match(r'\s+w offspring/individual\s+low\s+\S+\s+high\s+\S+\s+ratio ([0-9.]+) \[([0-9.]+), ([0-9.]+)\]',l)
  if m and cur:T[cur]=tuple(float(m.group(i))-1 for i in (1,2,3))
rows=[]
for gi,p in enumerate((150,600)):
  for s in (1,2,3,4):
    for a,arm in ((1,'knowledge'),(2,'habits')):
      v,lo,hi=T[(s,p,a)];rows.append("{grp:%d, pay:%d, seed:'seed %d', arm:'%s', s:%.3f, lo:%.3f, hi:%.3f}"%(gi,p,s,arm,v,lo,hi))
TT='The cost sits in the copied habits: more fidelity on behaviour lowers offspring, more on knowledge does not'
code=("export default () => <claude.Visualize data-claude-component='ar10x4-split' sources={{rows:{kind:'data', data:["+",".join(rows)+"]}}}>{({rows, datum}) => { "
"const left = 150, right = 690, y0 = 104, rh = 30, gh = 30; const xs = (v) => left + (v + 0.2) / 0.32 * (right - left); "
"const col = (a) => a === 'knowledge' ? 'var(--cds-chart-categorical-1)' : 'var(--cds-chart-categorical-2)'; let yy = y0; const pos = []; "
"[0, 1].forEach(gi => { yy += gh; ['seed 1', 'seed 2', 'seed 3', 'seed 4'].forEach(sd => { pos.push({gi, sd, y: yy}); yy += rh; }); }); const H = yy + 40; "
"return <svg viewBox={`0 0 800 ${H}`} role='img' aria-label='TITLE' fontSize='12'>"
"<text data-claude-text-id='title' x='0' y='22' fontSize='15' fill='var(--cds-text-primary)'>TITLE</text>"
"<text data-claude-text-id='subtitle' x='0' y='44' fill='var(--cds-text-secondary)'>s for newborns keeping 31/32-63/64 over 1/2-3/4, fidelity drawn at birth for one part of the learned state; the other part keeps 1/2.</text>"
"<text data-claude-text-id='subtitle2' x='0' y='62' fill='var(--cds-text-secondary)'>AR10 champions at epoch 1,000; dot = estimate, bar = 95% interval over 64 held-out arenas. Seeds 1-3 decide; seed 4 reported.</text>"
"<g data-claude-anchor='legend'><circle cx='6' cy='84' r='4' fill={col('knowledge')}/><text data-claude-text-id='legend-k' x='16' y='88' fill='var(--cds-text-secondary)'>fidelity on knowledge only (the symbol head)</text>"
"<circle cx='346' cy='84' r='4' fill={col('habits')}/><text data-claude-text-id='legend-b' x='356' y='88' fill='var(--cds-text-secondary)'>fidelity on habits only (the action synapses)</text></g>"
"{[-0.15, -0.1, -0.05, 0, 0.05, 0.1].map(v => <g key={v}><line x1={xs(v)} x2={xs(v)} y1={y0 + 8} y2={H - 34} stroke={v === 0 ? 'var(--cds-text-secondary)' : 'var(--cds-chart-grid)'}/><text x={xs(v)} y={H - 18} textAnchor='middle' fill='var(--cds-text-secondary)' fontSize='10'>{(v > 0 ? '+' : '') + v.toFixed(2)}</text></g>)}"
"<text x={left} y={H - 2} fill='var(--cds-text-secondary)' fontSize='10'>fewer offspring at high fidelity</text><text x={right} y={H - 2} textAnchor='end' fill='var(--cds-text-secondary)' fontSize='10'>more</text>"
"{[0, 1].map(gi => <text key={gi} x='0' y={pos.find(p => p.gi === gi).y - 16} fill='var(--cds-text-primary)'>{gi ? 'Payoff per opening 600 (decides)' : 'Payoff per opening 150, as trained'}</text>)}"
"{pos.map(({gi, sd, y}) => <g key={gi + sd}><text x='12' y={y + 4} fill='var(--cds-text-secondary)'>{sd}</text>"
"{rows.filter(r => r.grp === gi && r.seed === sd).map(r => { const dy = r.arm === 'knowledge' ? -5 : 5; return <g key={r.arm} {...datum(r, 's')}>"
"<line x1={xs(r.lo)} x2={xs(r.hi)} y1={y + dy} y2={y + dy} stroke={col(r.arm)} strokeWidth='2' strokeLinecap='round'/>"
"<circle cx={xs(r.s)} cy={y + dy} r='4' fill={col(r.arm)} stroke='var(--cds-surface-primary, white)' strokeWidth='1'><title>{`${sd}, payoff ${r.pay}, fidelity on ${r.arm} only: s ${r.s >= 0 ? '+' : ''}${r.s.toFixed(3)} [${r.lo.toFixed(3)}, ${r.hi.toFixed(3)}]`}</title></circle>"
"<text x={right + 12} y={y + dy + 4} fill='var(--cds-text-secondary)' fontSize='10'>{(r.s >= 0 ? '+' : '') + r.s.toFixed(3)}</text></g>; })}</g>)}"
"</svg>; }}</claude.Visualize>;")
print(code.replace('TITLE',TT))
