# Cumulative culture in a self-evolved agent world

OEE-one, results from 2026-11-29 22:00 to 2026-12-02 UTC. Every claim below has a control, a criterion written down
before the data, and a result file in the repository (branch main).

## Bottom line
- In a world whose law no genome can know, lineages that learn within life and give their young 7/8 of what they
  learned build up knowledge of the law across about 20 generations. A newborn ends up knowing more than an agent
  that learned alone for a whole life. Without teaching, nothing builds. (AR8c: [N] of 3 seeds, held-out arenas too.)
- How far it builds is set by the fidelity of teaching: one step at 1/2, about 20 generations at 7/8, further at
  63/64. This is the dependence cultural-evolution theory predicts (Lewis and Laland 2012).
- Correction made during the work: the accumulation comes from the learner and the channel, not from evolution.
  Random, never-evolved genomes do it too. Evolution with teaching kept it; evolution without teaching eroded it; in
  this world evolution raised fitness through food, not knowledge. AR9 tests whether that changes when knowledge pays.
- Culture pays in fitness when a lineage lives alone (seed 2: beats learning-only lineages, t 3.9), but not head to
  head, where fights decide. (AR8 b: [verdict].)
- The fast learner itself beats evolution alone on 4 of 4 seeds (32-44% fewer tokens per opening).

## How the test works
- World: artifacts with keyed locks. 8 glyphs, each with a key of 3 tokens out of 3. An agent facing an artifact sees
  the glyph and the lock's progress, and speaks a token; a right key pays energy, a wrong token resets the lock. The law
  (all keys) is redrawn every 10,000 ticks. Reference points: guessing about 39 tokens per opening; a perfect memory over
  one life 5.8; a perfect memory shared by the lineage 3.1; knowing the law 3.0.
- Agents: int8 recurrent networks evolved by integer ES from random weights; fitness is only survival and reproduction
  in the world. A plastic layer learns within life (three-factor rule). With teaching, a newborn starts with a fraction
  (1/2 or 7/8) of its parent's learned synapses. No pretrained model, no human data.
- Measure: tokens per opening, by age and by time in a game. Test games use held-out seeds, so every game starts with a
  law nobody has seen.

## Established
(claims table: claim / control / criterion / result / file)

## Diagnosis: what sets the plateau
- Fidelity sweep, greedy speech, slow learners, change of law (2 seeds each, descriptive).

## What failed
- AR7 (TD learning signal): killed. W4h (fast learner in the farm world, owner's option C): farming did not emerge.
- LT (teaching keeps 1/2): fails AR8c. L arm of AR8 b: fails. AR8c-x 4's reading: corrected.
- AR9: [verdict].

## Limits
- The teaching channel is designed; evolution did not invent it and, in this world, did not improve it.
- One world family; 16 test arenas per condition; tokens per opening as the measure of knowledge.
- The knowledge plateau (6-8 tokens per opening) sits above the oracle's 3: channel loss, speaking noise and
  incomplete knowledge.

## Reproduce
- Training binary runs8/oee_w_v36 (commit 4fd857b); run commands in runs8/w2b5_*/cmd.txt and runs8/w2b6_*/cmd.txt.
- Analysis binaries v39-v41; scripts tools/w/ar8c*.sh/.py, ar6_verdict.sh (PFX=w2b5), runs8/ar8c_*score.sh,
  runs8/ar9_score.sh. Protocols, verdicts and corrections: docs/ARTIFACTS.md (AR8, AR8c, AR8c-x 1-8, AR9).

## Next
- Make fidelity and learning rates heritable, so evolution can find the capacity for culture instead of being given it.
- A law that grows, so knowledge is not capped by a fixed table.
- Carry learner and channel into the machine economy (W3/W4), where knowledge is about building.
