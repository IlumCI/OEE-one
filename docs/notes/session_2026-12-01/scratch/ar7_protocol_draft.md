## AR7: a TD learning signal (protocol fixed YYYY before the runs)

Chosen when ... (owner / timer).

**The diagnosis it targets** (AR6 interim, learner screens, rate screen):
- The learner's third factor is the energy change of the tick minus a running mean.
- In the artifacts world energy arrives only when the last token of a key opens the lock. A correct first token
  earns nothing at the time. A wrong token earns nothing either: it only locks the artifact for 10 ticks.
- So the learner gets no signal from the progress it can see, and it cannot rule out a wrong token. A memory does
  both, and needs 3.0 tokens per opening against the learner's 9.5 (keys of 2, ages 300+).
- Changing the learning rates does not fix this reliably (rate screen).

**The change** (one mechanism, `-life_td G`, off by default; commit 4fd857b):
- The third factor is the TD error d = r + g V(s') - V(s), with g = 1 - 2^-G per tick, applied one tick late
  (when s' is seen).
- V = a learned value plus, optionally, an innate value.
  - The learned value comes from critic synapses on the bias and the raw inputs, trained by TD(0).
  - With `-life_vlog 13`, the innate value is an output the network computes. Evolution shapes it.
- A token that advances a lock pays at once, because the new state is worth more. A wrong token costs at once,
  because the locked state is worth less. This is secondary reinforcement.
- Sources:
  - Rules discovered by meta-learning learn bootstrapped predictions of their own (Oh et al. 2020,
    arXiv:2007.08794; Oh et al. 2025, Nature, DiscoRL).
  - Meta-learned three-factor rules use reward baselines per condition (Maoutsa 2025, arXiv:2512.09366).
  - Potential-based shaping keeps the optimal policy (Ng, Harada and Russell 1999), so an evolved innate value
    cannot create a false goal.
- Checks:
  - With the flag off, byte-identical to v35 (6 epochs of the keys-of-2 L world: same checkpoint and log).
  - Unit test: in a two-step chain both tokens are learned (0.25 to 0.94 and 0.96), and V(B) > V(A) > V(none).
  - ctest w_ar7: bit-exact resume for any thread count; mirror 0.5; notd, noval and -td_b 0 run.

**Screen** (the keys-of-2 world of learner screen (a), 400 epochs, seeds 1-2, binary v36; runs8/w2b3_*):
- `td`: `-life_td 5` (g = 31/32), critic only.
- `tdv`: `-life_td 5 -life_vlog 13`, critic plus innate value.

**Controls:** the E keys-of-2 runs (runs8/w2b1_E_k2_s{1,2}) at epoch 400. The unchanged learner gave ratios of 0.80
and 0.77.

**Measure and bar:**
- Measure: tools/w/ar6_lscreen.sh (docs/results/ar7/screen.txt).
- An arm passes if L's tokens per opening at ages 300+ is at most 0.7 of E's, in both seeds.
- Reported, not a criterion: the same measure with `-ablate notd` (the champion learning without TD). It shows
  whether the signal does the work within a life.

**Kill:** neither arm is below the unchanged learner's ratio in both seeds (0.80, 0.77). Then the learning signal is
not the limit.

**Then:**
- If an arm passes, the AR6 runs (keys of 3) restart with it. The AR6 protocol is carried over, and "TD is used"
  (notd solo t < -3) is added for the learning arm.
- If neither passes and the kill is not met, the result is reported, and the owner chooses between combining TD
  with evolved rates and changing the architecture.
