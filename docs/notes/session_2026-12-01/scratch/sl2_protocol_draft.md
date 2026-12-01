## SL2: teaching from several adults in AR5 (draft; to fix before building if option A is chosen)

Diagnosis it targets (docs/ARTIFACTS.md, AR5 verdict): most tokens are spoken by young agents (about 40% at ages
0-99, at 4.0-4.4 tokens per opening), who have not learned the law yet. Teaching by the parent alone starts
newborns only slightly better (4.0-4.3 against 4.4-4.7).

Precedent: Le 2026 (arXiv:2611.10986), appendix: one parent as the model solved 0 of 12 runs; five models drawn from
the fittest tenth solved 10 of 12. Our single-parent teaching did not accumulate the law (culture-world calibration,
fidelity 1/2 and 7/8).

Mechanism (flag -life_tk K, default 0 = the parent only, as SL1 V):
- At birth, the newborn's plastic synapses start at the mean of the synapses of the K oldest kin within two cells
  (the 5 x 5 neighbourhood, nearest first on ties), times 1 - 2^-tkeep as now (tkeep 1). The baseline is their mean.
- If no kin is in range, the parent alone (as now).
- Integer arithmetic (floor of the sum / count), bit-exact; nothing else changes.

Arm LT2: LT plus -life_tk 4, seeds 1-3, 2,000 epochs, binary v32. Controls: the AR5 E, L and LT runs of the same
seeds (same world; v32 is identical with -life_tk 0, checked as for v31).

Measures (tools/w/ar5_eval.sh, extended): noteach and freeze, head to head and solo; LT2 against LT, L and E of the
same seed, head to head and solo; tokens per opening by age (newborns: age 0-99).

Pass (all in at least 2 of 3 seeds):
- newborn (age 0-99) tokens per opening below LT's of the same seed;
- noteach costs alone: solo t < -3;
- LT2 beats LT alone: solo t > 2.
Reported, not criteria: head-to-head shares (fights decide them, AR5).

Kill: newborn tokens per opening not below LT's in any seed, or noteach solo |t| < 2 in every seed.

Extension: a deciding t between 2 and 3 in magnitude sends the arm to 6 seeds before a verdict.
