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
