#!/usr/bin/env python3
# Builds the report widget for AR10: per seed, mean fidelity allele A and mean neutral marker B by epoch (every 25th
# epoch up to EMAX), from runs8/w2b7_HF_sN/log.txt columns 15 and 16. Prints the module source.  Usage: ar10_chart.py EMAX
import sys
E=int(sys.argv[1]) if len(sys.argv)>1 else 1000
rows=[]
for s in (1,2,3,4):
  for l in open('/home/user/OEE-one/runs8/w2b7_HF_s%d/log.txt'%s):
    if l.startswith('#'):continue
    f=l.split('\t');e=int(f[0])
    if e>E or e%25:continue
    rows.append("{seed:'seed %d', epoch:%d, allele:'fidelity', slug:'a', v:%.2f}"%(s,e,float(f[14])))
    rows.append("{seed:'seed %d', epoch:%d, allele:'neutral marker', slug:'b', v:%.2f}"%(s,e,float(f[15])))
code=("export default () => <claude.Visualize data-claude-component='ar10-alleles' sources={{rows:{kind:'data', data:["+",".join(rows)+"]}}}>{({rows, datum}) => { "
"const seeds = [...new Set(rows.map(r => r.seed))]; const W = 360, H = 170, gx = 24, gy = 40, left = 40, y0 = 90; "
"const emax = Math.max(...rows.map(r => r.epoch)); const px = (i) => left + (i % 2) * (W + gx), py = (i) => y0 + Math.floor(i / 2) * (H + gy); "
"const x = (i, e) => px(i) + e / emax * (W - 20); const y = (i, v) => py(i) + H - (v - 1) / 5 * H; "
"return <svg viewBox='0 0 800 520' role='img' aria-label='TITLE' fontSize='12'>"
"<text data-claude-text-id='title' x='0' y='22' fontSize='15' fill='var(--cds-text-primary)'>TITLE</text>"
"<text data-claude-text-id='subtitle' x='0' y='44' fill='var(--cds-text-secondary)'>Mean allele of living agents (1 = keep 1/2 ... 6 = keep 63/64), every 25th epoch. Shaded: the decision window, epochs 901-1,000.</text>"
"{seeds.map((sd, i) => { const ra = rows.filter(r => r.seed === sd && r.slug === 'a'), rb = rows.filter(r => r.seed === sd && r.slug === 'b'); "
"return <g key={sd} data-claude-anchor={`panel-${i + 1}`}>"
"<rect x={x(i, 900)} y={py(i)} width={x(i, 1000) - x(i, 900)} height={H} fill='var(--cds-chart-grid)' fillOpacity='0.6'/>"
"{[1, 2, 3, 4, 5, 6].map(v => <g key={v}><line x1={px(i)} x2={px(i) + W - 20} y1={y(i, v)} y2={y(i, v)} stroke='var(--cds-chart-grid)'/><text x={px(i) - 6} y={y(i, v) + 4} textAnchor='end' fill='var(--cds-text-secondary)' fontSize='10'>{v}</text></g>)}"
"<text x={px(i)} y={py(i) - 8} fill='var(--cds-text-primary)' {...datum(ra[0], 'seed')}>{sd}</text>"
"<polyline fill='none' stroke='var(--cds-chart-muted)' strokeWidth='1.5' points={rb.map(r => `${x(i, r.epoch)},${y(i, r.v)}`).join(' ')}/>"
"<polyline fill='none' stroke='var(--cds-chart-categorical-1)' strokeWidth='2' points={ra.map(r => `${x(i, r.epoch)},${y(i, r.v)}`).join(' ')}/>"
"{ra.filter(r => r.epoch % 100 === 0).map(r => <circle key={r.epoch} cx={x(i, r.epoch)} cy={y(i, r.v)} r='2.5' fill='var(--cds-chart-categorical-1)' {...datum(r, 'v')}><title>{`${r.seed}, epoch ${r.epoch}: fidelity allele ${r.v}`}</title></circle>)}"
"{rb.filter(r => r.epoch % 100 === 0).map(r => <circle key={r.epoch} cx={x(i, r.epoch)} cy={y(i, r.v)} r='2.5' fill='var(--cds-chart-muted)' {...datum(r, 'v')}><title>{`${r.seed}, epoch ${r.epoch}: neutral marker ${r.v}`}</title></circle>)}"
"<text x={px(i) + W - 20} y={py(i) + H + 16} textAnchor='end' fill='var(--cds-text-secondary)' fontSize='10'>{`epoch ${emax}`}</text></g>; })}"
"<g data-claude-anchor='legend'><line x1='0' x2='24' y1='62' y2='62' stroke='var(--cds-chart-categorical-1)' strokeWidth='2'/><text data-claude-text-id='legend-a' x='30' y='66' fill='var(--cds-text-secondary)'>fidelity allele</text>"
"<line x1='130' x2='154' y1='62' y2='62' stroke='var(--cds-chart-muted)' strokeWidth='1.5'/><text data-claude-text-id='legend-b' x='160' y='66' fill='var(--cds-text-secondary)'>neutral marker</text></g>"
"</svg>; }}</claude.Visualize>;")
T='Heritable fidelity did not rise above a neutral marker: below it in all 3 deciding seeds over epochs 901-1,000'
print(code.replace('TITLE',T))
