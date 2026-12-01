### LT2 protocol: error feedback in the update (draft; to be fixed before the runs if LT1 kills both arms)

Why. LT1 [result]. The current update keeps nothing between epochs: each epoch, the fraction alpha of weights with the
largest correlation in that epoch's noisy estimate moves one step, and everything below that is discarded. A weak but
consistent signal, such as "do not bite an empty cell", is never followed. Single weights change like unselected
ones (agent study). In compressed gradient methods this is the bias that error feedback removes. Each parameter keeps
the part of its update that was not applied and adds it to the next one: Karimireddy et al. 2019 (arXiv:1901.09847),
"error feedback fixes signSGD and other gradient compression schemes". For evolution strategies on integer weights,
QES (Xu, Schweighofer, Miikkulainen and Qiu 2026, arXiv:2602.03120) carries the sub-step residual forward with decay
0.9: "This mechanism allows infinitesimal gradient signals to accumulate". It fine-tunes INT4/INT8 models where the
stateless method collapses (GSM8K 80.8% against 4.4% for QuZO, Qwen2.5-3B W8A8).

Change (`-ef 3`; src/evo egg_update_ef):
- each weight keeps a residual R (int32), which decays by 1/8 per update (QES uses 0.9);
- the epoch's correlation sum is added to R;
- the fraction alpha of weights with the largest |R| moves one step in the sign of R, and R loses one threshold T
  (the smallest |R| that moved).
- As many weights move per epoch as now; only the choice of which ones changes. Unit test: with a weak signal buried
  in noise, it moves the weights along the signal twice as far as the current update with the same number of moves.

World and arms: W1b as LT1, seeds 1-3, 2000 epochs; arm E (`-ef 3`) against the LT1 controls (runs8/w1b_hist_s1..s3).

Measures and pass/kill: as LT1 (waste headroom averaged over epochs 1000-2000, the futile share, strength against the
five control champions), with one addition:
- the same gates in each run's own final world (`-arena_ck`).
LT1 showed that a learner can change how a champion copes with fresh arenas (input normalisation broke it), so both
settings are reported.

Pass: mean headroom at most 0.70 in at least 2 of 3 seeds, and strength at least 0.5.
Kill: headroom at or above 0.90 in every seed.
