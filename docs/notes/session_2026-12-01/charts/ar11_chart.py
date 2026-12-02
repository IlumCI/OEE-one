#!/usr/bin/env python3
# Report widget for AR11 (interim): per seed, mean law fidelity K (log column 19), habit fidelity H (15) and neutral
# marker B (16) of living agents, every STEP-th epoch, from runs8/w2b8_HF2_sN/log.txt. Prints the module source.
# Usage: ar11_chart.py STEP "TITLE"
import sys
st=int(sys.argv[1]) if len(sys.argv)>1 else 10;T=sys.argv[2] if len(sys.argv)>2 else 'AR11'
rows=[];emax=0
for s in (1,2,3,4):
  for l in open('/home/user/OEE-one/runs8/w2b8_HF2_s%d/log.txt'%s):
    if l.startswith('#'):continue
    f=l.rstrip('\n').split('\t');e=int(f[0])
    if e%st:continue
    emax=max(emax,e)
    for k,c,n in (('k',18,'law'),('h',14,'habits'),('b',15,'marker')):rows.append("{seed:'seed %d', epoch:%d, allele:'%s', slug:'%s', v:%.2f}"%(s,e,n,k,float(f[c])))
code=("export default () => <claude.Visualize data-claude-component='ar11-alleles' sources={{rows:{kind:'data', data:["+",".join(rows)+"]}}}>{({rows, datum}) => { "
"const seeds = [...new Set(rows.map(r => r.seed))]; const W = 360, H = 170, gx = 24, gy = 40, left = 40, y0 = 96; "
"const emax = Math.max(...rows.map(r => r.epoch)); const px = (i) => left + (i % 2) * (W + gx), py = (i) => y0 + Math.floor(i / 2) * (H + gy); "
"const x = (i, e) => px(i) + e / emax * (W - 20); const y = (i, v) => py(i) + H - (v - 1) / 5 * H; "
"const col = {k: 'var(--cds-chart-categorical-1)', h: 'var(--cds-chart-categorical-2)', b: 'var(--cds-chart-muted)'}; "
"return <svg viewBox='0 0 800 526' role='img' aria-label='TITLE' fontSize='12'>"
"<text data-claude-text-id='title' x='0' y='22' fontSize='15' fill='var(--cds-text-primary)'>TITLE</text>"
"<text data-claude-text-id='subtitle' x='0' y='44' fill='var(--cds-text-secondary)'>Mean allele of living agents (1 = keep 1/2 ... 6 = keep 63/64), every STEPth epoch. Shaded: the verdict window, epochs 901-1,000.</text>"
"{seeds.map((sd, i) => <g key={sd} data-claude-anchor={`panel-${i + 1}`}><rect x={x(i, 900)} y={py(i)} width={x(i, Math.min(1000, emax)) - x(i, 900)} height={H} fill='var(--cds-chart-grid)' fillOpacity='0.6'/>{[1, 2, 3, 4, 5, 6].map(v => <g key={v}><line x1={px(i)} x2={px(i) + W - 20} y1={y(i, v)} y2={y(i, v)} stroke='var(--cds-chart-grid)'/><text x={px(i) - 6} y={y(i, v) + 4} textAnchor='end' fill='var(--cds-text-secondary)' fontSize='10'>{v}</text></g>)}"
"<text x={px(i)} y={py(i) - 8} fill='var(--cds-text-primary)'>{sd}</text>"
"{['b', 'h', 'k'].map(sl => { const rr = rows.filter(r => r.seed === sd && r.slug === sl); return <g key={sl}><polyline fill='none' stroke={col[sl]} strokeWidth={sl === 'b' ? 1.5 : 2} points={rr.map(r => `${x(i, r.epoch)},${y(i, r.v)}`).join(' ')}/>{rr.filter(r => r.epoch % 100 === 0).map(r => <circle key={r.epoch} cx={x(i, r.epoch)} cy={y(i, r.v)} r='2.5' fill={col[sl]} {...datum(r, 'v')}><title>{`${r.seed}, epoch ${r.epoch}: ${r.allele} ${r.v}`}</title></circle>)}</g>; })}"
"<text x={px(i) + W - 20} y={py(i) + H + 16} textAnchor='end' fill='var(--cds-text-secondary)' fontSize='10'>{`epoch ${emax}`}</text></g>)}"
"<g data-claude-anchor='legend'><line x1='0' x2='24' y1='64' y2='64' stroke={col.k} strokeWidth='2'/><text data-claude-text-id='legend-k' x='30' y='68' fill='var(--cds-text-secondary)'>fidelity of the law (symbol head)</text>"
"<line x1='250' x2='274' y1='64' y2='64' stroke={col.h} strokeWidth='2'/><text data-claude-text-id='legend-h' x='280' y='68' fill='var(--cds-text-secondary)'>fidelity of habits (action synapses)</text>"
"<line x1='510' x2='534' y1='64' y2='64' stroke={col.b} strokeWidth='1.5'/><text data-claude-text-id='legend-b' x='540' y='68' fill='var(--cds-text-secondary)'>neutral marker</text></g>"
"</svg>; }}</claude.Visualize>;")
print(code.replace('TITLE',T).replace('STEP',str(st)))
