# Options after AR5 (draft; finalise after the verdict)

Evidence (interim, to be replaced by the e2000 scores):
- Learning used: freeze costs L s1 t -8 head-to-head, -0.29 alone.
- Learners live better alone than E: solo +0.12..+0.26 in 3 of 4 pairs.
- Head-to-head vs E decided by fights (L s1 knows more, loses 0.11; L s2 knows no more, wins 0.74).
- Teaching transmits a little: newborn tokens/opening 4.0-4.3 with teaching vs 4.4-4.7 without; E 4.6.
- Within-life learning: L s1 4.4 -> 2.5 tokens/opening by age 400 (memo 2.0).

A. MX1: learners and non-learners in one world (recommended if L fails only on "beats E")
- Lineage type heritable (learner or not); founding slots alternate; splits copy the type; history ancestors keep it.
- Selection on learning measured directly in the world's currency (Le 2026, arXiv:2611.10986: measure selection on
  plasticity directly, closed-channel controls, environment varied separately).
- Control: same mixed world with the law fixed for the run (plasticity not favoured in a static world: Le 2026;
  evolved learning rate rises with change rate up to a point: arXiv:2303.06734).
- Measure: learner share of canonical biomass, epochs 1000-2000; type extinctions.
- Pass/kill to be fixed before runs; 6 seeds per world.
- Code: per-lineage LifeCfg in training (lcv built from lin[k].lrn), split/reseed/history/ck/archive carry the type;
  tests; ~1 day of compute at v31 speed (2 worlds x 6 seeds, mixed L/E speed).

B. SL2: teaching from several models (if LT fails on noteach)
- Newborn synapses = mean of k nearest adult kin (k 4..5), not half the parent's.
- Le 2026 appendix (summary-level): single-parent model 0/12 solved; 5 models from the fittest tenth 10/12.
- Our single-parent teaching failed to accumulate (fidelity 1/2, 7/8 in the culture-world calibration).

C. Back to the main line (W3/W4 programmable matter) with the learner
- The W3 diagnosis was "the learner is the bottleneck". AR5 shows within-life learning that works in a world where
  knowledge pays. Test L in the W4e/W4f farm worlds (keeping a farm going) against the killed E results.
- Caveat: the eligibility trace (lam 230/256, about 11 ticks) cannot bridge the delay between feeding and harvest.

D. Replicate AR5 to 6 seeds with solo as a pre-registered criterion (if the verdict is grey).
- Literature for longer delays (to check before any design): cascading eligibility traces, arXiv:2506.14598 (2025);
  meta-learned three-factor rules with sparse feedback, arXiv:2512.09366 (2025; check whether the meta-learning is
  gradient-based); evolved reward-modulated rules with CGP, arXiv:2005.14149.

Update after seeds 1-2 (2026-11-28 23:40 UTC):
- L fails beats-E for certain (0/2, max 1/3). LT open (extension if s3 passes freeze, vs E, vs L).
- Freeze head-to-head is weak (t -2.06, -0.36, -3.07, +1.52) while freeze solo is strong (-4.8..-14.2): a shared arena
  hides the learner's advantage. This is the one-generation analogue of a mixed world, so MX1 would likely show weak
  selection on learning: MX1 drops in priority.
- Bottleneck measured: most tokens come from young agents (age 0-99: ~40% of tokens), who have not learned yet;
  lifetime-average tokens/opening 3.8-4.2 vs memo 2.0 vs guess 4.7-5.0.
E. Evolvable learning rates (learning to learn by evolution): rates (eta, xeta, seta) as genome entries or via an
   extended LM modulator; Fernando et al. 2018 (arXiv:1806.07917): under Baldwinian evolution learning rates evolve
   high; arXiv:2306.11761 (factors for combining learning and evolution); arXiv:2303.06734 (evolved rate vs change).
B'. SL2 multi-model teaching targets the young-agent ignorance directly (newborns start at the local adults' level).

Draft after LT3 s1 (2026-11-29 07:20 UTC): next-world proposal if LT3 fails (AR6, "a law larger than a life")
- Diagnosis: AR5's law (8 glyphs, keys of 2 of 4 symbols) is learnable within one life, and it changes every 1,000
  ticks, i.e. every few generations and every 5 ES epochs. Transmission can only help the young, and high fidelity
  carries the stale law after each change (LT3 s1: worse than LT alone, t -8).
- Culture's niche: knowledge that (a) exceeds what one life can learn, (b) persists for many generations, (c) changes
  faster than genes can track (ES epochs). Theory: Boyd & Richerson (social learning when change is slow relative
  to generations but individual learning is costly); Le 2026 arXiv:2611.10986 (benefit only from change, channel
  lowers the threshold); Cook et al. 2024 arXiv:2406.00392 (accumulation where single-lifetime learning plateaus).
- Levers: art_glyphs 32-64 (each glyph met rarely in a life), art_era 10,000-20,000 ticks (50-100 epochs; many
  generations), viability via free food (regrow). Calibrate first: (1) a perfect individual memory reaches only part
  of the law in a life (memo share well below lineage memory), (2) lineage memory pays (artmemol >> artmemo),
  (3) E cannot track the law genetically within an era (E tokens/opening stays at guess level), (4) viable from
  random founders.
