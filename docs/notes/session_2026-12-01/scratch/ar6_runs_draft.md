## AR6 runs (draft protocol; fix before the runs if the owner chooses them)

World: AR5 base with every key 3 tokens long and long laws: -art_kmax 3 -art_kfix 1 -art_era 10000 -regrow 16
-art_pay 150 (96 artifacts, rest 20, lockout 10, 8 glyphs, -art_code 1). 2,000 epochs (40 eras), binary v35.

Arms, seeds 1-3 (runs8/w2b0_{E,L,LT,LT3}_s{1,2,3}):
- E: no learning.
- L: the AR5 learner (-life 1 -life_eta 12 -life_lam 230 -life_beta 7 -life_sym 1 -life_in 104,128 -life_xeta 7).
- LT: L with teaching at birth (-life_teach 1; keep 1/2).
- LT3: L with high-fidelity teaching (-life_teach 1 -life_tkeep 3; keep 7/8). In AR6 the law lasts about 20
  lifetimes, so carrying it costs little at era changes.

Measures (solo primary, head to head reported; 16 seeds x 2):
- L: freeze; against E.
- LT, LT3: noteach; freeze; against L; against E; LT3 also keephalf and against LT.
- Knowledge: tokens per opening by age (newborns 0-99), and openings per thousand agent-ticks.

Pass, per teaching arm, each in at least 2 of 3 seeds:
- teaching is used: noteach solo t < -3;
- it beats learning without teaching alone: against L, solo t > 2;
- newborns know more than L's: tokens per opening at ages 0-99 below L's of the same seed.
L passes if freeze solo t < -3 and it beats E alone (solo t > 2), each in at least 2 of 3.

Kill: noteach solo |t| < 2 in every seed of LT and LT3 (teaching unused even where the law is larger than a life).
Extension: a deciding t between 2 and 3 sends the arm to 6 seeds.
Viability: reported, not an exclusion.
Compute: E fast (~1 h per run); L, LT, LT3 about 7 h per run on 1 thread; 12 runs on 4 cores about 18-20 h.
