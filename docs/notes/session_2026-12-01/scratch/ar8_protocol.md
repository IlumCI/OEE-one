
### AR7 diagnosis: the rate of the raw-input synapses is the limit (2026-11-29 22:25 UTC; docs/results/ar7/grid.txt; not a result)

**Method:**
- Champions of two sets of runs played themselves in their training world, 16 seeds × 2, using tools/w/rule_grid.sh:
  - the learner screen (keys of 2, epoch 400);
  - the paused AR6 runs (keys of 3, epochs 1,175, 450 and 450).
- The learning rule was changed at test time only, for all lineages. There was no new evolution.

**Tokens per opening at ages 300+** (E: the evolution-only champion at the same epoch):

| Champion | Rate 2^-7 (as evolved) | 2^-5 | 2^-3 | E |
|---|---|---|---|---|
| keys of 2, seed 1 | 9.6 | 7.9 | 6.7 | 12.0 |
| keys of 2, seed 2 | 9.5 | 8.0 | 7.1 | 12.4 |
| keys of 3, seed 1 (e1175) | 39.2 | 36.0 | 30.7 | 47.7 |
| keys of 3, seed 2 (e450) | 30.9 | 25.3 | 19.8 | 44.4 |
| keys of 3, seed 3 (e450) | 39.2 | 34.7 | 29.3 | 51.1 |

- **At 2^-3, every champion is inside the learner-screen bar.** The ratios to E are 0.56 and 0.57 for keys of 2, and
  0.64, 0.45 and 0.57 for keys of 3.
- **Rates faster than 2^-2 do not help further.** For keys of 2, 2^-1 and 2^0 give 7.4–7.9.
- **The TD signal, shorter traces and a symbol head without the features** change nothing, or make learning slightly
  worse, at any rate.
- **Correction:** the rate screen's conclusion ("the rates are not the limit") was wrong. It tested rates at most 4
  times faster, and under evolution two seeds were too noisy to show the effect.

## AR8: the fast learner (protocol fixed 2026-11-29 HH:MM UTC, before the runs)

CHOSEN_LINE

**The change:** `-life_xeta 3`. The synapses from the raw inputs learn at 2^-3 instead of 2^-7. Nothing else
changes, and nothing new is built. The binary is runs8/oee_w_v36 with TD off, which trains identically to v35 for
these flags.

**(a) Keys-of-2 screen** (runs8/w2b4_L_x3_s{1,2}):
- The world of learner screen (a), 400 epochs, seeds 1–2.
- Controls: runs8/w2b1_E_k2_s{1,2} at epoch 400.
- Measure: tools/w/ar6_lscreen.sh, written to docs/results/ar8/screen.txt.
- **Pass:** a ratio of tokens per opening at ages 300+ of 0.7 or less, in both seeds.
- Its job is an early warning: it shows whether evolution with the fast learner keeps the test-time gain.

**(b) AR6 with the fast learner** (runs8/w2b5_{L,LT,LT3}_s{1,2,3}):
- The AR6 world (keys of exactly 3, eras of 10,000 ticks), 2,000 epochs, seeds 1–3.
- Arms: L, LT (teaching keeps 1/2) and LT3 (teaching keeps 7/8), all at `-life_xeta 3`.
- E controls: runs8/w2b0_E_s{1,2,3}, finished.
- The AR6 runs protocol is carried over unchanged: measures, pass, kill, extension and viability. The scripts are
  ar5_eval.sh, sl2_eval.sh and ar6_verdict.sh, with results written to docs/results/ar8/.
- Reported, not a criterion: the learner-screen ratio for each arm at epoch 2,000.
- The old AR6 learning runs stay paused as the slow-learner record.

**Timing:** (a) takes about 2 hours. (b) takes about 17 hours on 4 cores, plus scoring, for a verdict by about
2026-12-01 21:00 UTC.
