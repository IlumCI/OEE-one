# From learners to a collective: social learning (SL1) and integration (IN1)

Design (2026-11-27). Both steps are gated on LL1 (docs/LIFE.md): each must pay alone before the next is built on it.
Never require two new capabilities to appear together (Eigen's paradox: WORLD.md, agent study; the bootstrap rule).
- SL1 starts only if LL1 passes: learning is used, and freezing it costs fitness.
- IN1 can start in parallel with SL1 once LL1 passes, because roles are expected to emerge through individual
  learning.

## What the v-series taught (Geb ladder, docs/L3.md)

| Step | Mechanism | Result |
|---|---|---|
| v4 | Kin colonies with evolvable grouping | Diversity plateau 2.5–3 times every control (6 vs 6, complete separation) |
| v5 | Colony reproduction (propagules, size cap 32) | Plateau slightly higher (+25%, not significant) and more uniform; organisation saturates early |
| v6 | Division of labour by a world rule (mixed warrior/breeder groups fight at double power) | Roles appeared and sustained activity, but did not raise the plateau; one seed lost its roles (warriors 0.41 to 0.18) |
| v7–v8 | Growing world, joint growth | The plateau tracked capacity |

Lessons:
- A new level of organisation adds room once, not continually.
- Roles imposed by a rule are not stable, and they do not raise the ceiling.
- Those agents could not learn.
- So this time nothing about roles is imposed. The colony is given only means of interdependence, and roles are
  left to emerge where they pay.

World v1 lineages are already colonies in the sense that matters for a higher-level individual:
- clones sharing one genome (low conflict, relatedness 1);
- selected as a unit (fitness is lineage biomass);
- reproducing as a unit (splits).

What they lack is what turns a society into an organism (Queller and Strassmann 2009, Phil. Trans. R. Soc. B 364:3143):
- knowledge passed between members;
- interdependence;
- division of labour.

## SL1: social learning (the colony learns, not only its members)

Evidence:
- **Rendell et al. 2010** (Science 328:208), a tournament of social learning strategies in a changing environment.
  Strategies that relied heavily on copying won, even when copying cost as much as trial and error. Copied
  individuals tend to show their best behaviour, which filters information for free.
- **Accumulation in learning agents.** Agents that accumulate across generations outperform those trained for a
  single lifetime with the same experience (Cook et al., NeurIPS 2024, arXiv:2406.00392).
- **Cultural transmission without human data.** It arises and generalises in learning agents (Bhoopchand et al.,
  Nature Communications 2023).

Mechanism, two arms on top of the best LL1 arm. Both use channels that exist in animals, not copying of synapses at
a distance:
- **V (teaching at birth):**
  - A newborn's plastic synapses start at half its parent's learned synapses. Traces start at zero; the baseline is
    copied.
  - Own experience overrides what was inherited.
  - This is vertical cultural transmission. It goes through the parent, not through the genome, so it does not
    wait on evolution.
- **O (observational learning):**
  - Each tick, an agent also learns from one kin agent in its 5×5 window: the nearest, ties broken by slot.
  - It applies the three-factor rule to its own features h (what it perceives), with the neighbour's action and the
    neighbour's reward prediction error: "what a neighbour just did, and whether it paid".
  - Learning rate half of its own.
  - Animals learn from others' outcomes this way: observational conditioning and local enhancement.

Measures (as LL1, plus):
1. **Transmission is used:** the champion with transmission blocked (V: newborns start at zero; O: no observational
   updates) against an intact copy. Used if the blocked copy's share is below 0.5 with t < −3.
2. **Accumulation:**
   - the futile share of newborns (ages 0–49) against the LL1 arm;
   - in V, whether newborn futility keeps falling over the run (a cultural ratchet), not only within lives.
3. **Strength** against the LL1 champions of the same seeds.

Pass, per arm: transmission is used in at least 2 of 3 seeds, and strength against LL1 is at least 0.5.
Kill, per arm: blocking transmission costs nothing (|t| < 2) in every seed.

## IN1: integration (interdependence and division of labour)

Evidence:
- Division of labour is favoured by positional effects, accelerating returns and synergy between parts, and
  selection for robustness works against it. The conditions are restrictive (Rueffler, Hermisson and Wagner 2012,
  PNAS 109:E326).
- Specialists emerge in learner populations from competition alone (arXiv:2601.19943, 2026), and when tasks can be
  done in parallel (arXiv:2503.15703).
- In social insects, roles emerge without fixed castes when doing a task lowers the threshold for doing it again
  (response-threshold reinforcement; Theraulaz, Bonabeau and Deneubourg 1998, Proc. R. Soc. B 265:327). LL1's
  plastic layer is that reinforcement.

Mechanism: **give**, a new innate action. An agent passes up to 20 energy to the kin agent in front, keeping at
least 1.
- **Why it is needed.** Without it every agent must feed itself, so no member can specialise in anything that does
  not feed it: guarding, fighting, building or tending farms. Food sharing (trophallaxis, provisioning) is the
  interdependence that social insects and multicellular bodies rest on.
- **Why innate.** Like reproduction, it costs now and pays through kin. The plastic layer does not act on it;
  evolution decides when to give.
- **What can drive roles in W1b.** Fighting: W1b is a war world, where 70% of deaths are kills and agents attack
  rivals far more than kin. Fed fighters and feeding foragers is the soldier and worker division of ants.
- **The building worlds** (nodes, farms) add synergy and accelerating returns, the stronger conditions for division
  of labour. IN1 moves there once it passes in W1b.

Measures:
1. **Giving is used:** the champion that cannot give against an intact copy (share < 0.5, t < −3).
2. **Division of labour** (Gorelick, Bertram, Killeen and Fewell 2004, Behav. Ecol. Sociobiol. 56:242). The index
   is the mutual information between individual and action, normalised by the action entropy, over each agent's
   life (probe records).
   - It is compared with a shuffle null (actions permuted across agents within age bins) and with the same arm
     without giving.
3. **Interdependence:** removing the top tenth of agents by giving harms the colony more than removing a random
   tenth.
4. **Strength** against the champions of the previous step.

Pass: giving is used in at least 2 of 3 seeds, and the division-of-labour index is above the shuffle null and the
no-give arm in at least 2 of 3 seeds.
Kill: giving costs nothing in every seed, or the index is at the null everywhere.

## Next, if both pass: IN2, a shared colony memory

- A persistent, decaying mark that agents leave on cells, which only their kin sense (stigmergy; Grassé 1959; ant
  trails).
- It is an external memory owned by the colony, and the channel through which a superorganism's knowledge outlives
  its members.
- Kept for later to respect the bootstrap rule: memory pays only once members can learn, teach and depend on each
  other.

## Implementation (2026-11-27; off by default, existing runs unchanged)

| Flag | What it does | Ablation (tournaments, agent A) |
|---|---|---|
| `-life_teach 1` | SL1 V: a newborn's synapses start at half its parent's (Life::inherit) | `-ablate noteach` |
| `-life_obs 1` | SL1 O: after its own update, each agent learns at half rate, without a trace, from the nearest kin agent in its 5×5 window that acted this tick: that agent's action and reward prediction error, applied to its own features and policy (Life::learn_obs) | `-ablate noobs` |
| `-give 1 [-give_amt 20]` | IN1: action give (index 7 without matter, so `-nact 8`; 10 with matter, `-nact 11`) passes up to 20 energy to the kin agent in front, keeping 1. Observation entry 63 (din 64) or 127 (din 128) shows the energy/8 of the agent in front if it is kin (a cue of need). Giving is innate (not plastic); for the giver's learning it counts as kept (inclusive accounting) | `-ablate nogive` |

- **Measures:**
  - tools/w/probe.py reports the division-of-labour index (I(agent; action)/H(action)) and its shuffle null;
  - `-stats 1` reports energy given per thousand agent-ticks.
- **Tests:**
  - test_w_world: teaching halves the parent's synapses; observing a paying action raises it; give reaches kin
    only; the need cue.
  - ctest w_social: bit-exact resume for any thread count, mirror 0.5, the three ablations run.
- **Runs** (after LL1 passes, on its best arm A; W1b, seeds 1–3, 2000 epochs):
  - SL1 V: `-life 1 <arm A> -life_teach 1`.
  - SL1 O: `-life 1 <arm A> -life_obs 1`.
  - IN1: `-life 1 <arm A> -give 1 -nact 8`.


## SL1 V in the LL1c world (protocol fixed 2026-11-28 01:42 UTC, before the runs)

Chosen when the owner's decision timer expired with the recommended option applied, after the LL1c replication
(docs/LIFE.md).
- The gate is met: learning is used, and freezing it costs fitness (12 of 12 learning runs).
- The measured cause of learning not paying is the hiding effect. Each newborn relearns from zero, the genome leans
  on learning, and innate competence decays: frozen learners win 0.02–0.22 against E genomes.
- Teaching at birth attacks that cost. A newborn starts with half its parent's learned synapses (Life::inherit), so
  the lineage carries what it has learned across generations (vertical cultural transmission).

Runs:
- **SV:** the LL1c L arm plus `-life_teach 1`, seeds 1–6 (runs8/w1k_SV_s{1..6}, binary runs8/oee_w_v29).
- **Controls:** the existing LL1c runs of the same seeds, E (no learning) and L (learning without teaching).

Measures (final champions, fresh held-out arenas, 16 seeds × 2; tools/w/ll1c_eval.sh):
1. **Teaching is used:** `-ablate noteach` (A's newborns start at zero) against an intact copy.
2. **SV beats evolution alone:** against the E champion of the same seed (B does not learn).
3. **SV beats learning without teaching:** against the L champion of the same seed (B does not teach,
   `-teach_b 0`).
4. **Learning used:** freeze, as LL1c.
5. **Newborns:** the toxic share of eats at ages 0–99, against L. Teaching should lower it.
6. **Hiding:** SV frozen against E, as docs/results/ll1c/hiding.txt.

Pass:
- teaching is used (noteach t < −3) in at least 4 of 6 seeds;
- and SV beats E (t > 2) in at least 4 of 6.

Secondary:
- SV beats L (t > 2) in at least 4 of 6;
- the pooled share against E is above 0.5 (t > 2 over seeds).

Kill: noteach costs nothing (|t| < 2) in every seed, or SV beats E in at most 2 of 6. Then transmission of learned
synapses does not turn learning into a lineage advantage.

Viability: reported, not an exclusion (as LL1c).

Smoke check before the runs (2 arenas, not a result): the LL1c L seed 1 champion with teaching switched on beats its
own copy without it, 0.84.

### SL1 V verdict (2026-11-28 04:50 UTC; docs/results/ll1c/w1k_SV_s*.txt, sv_summary.txt)

| Run | Freeze: frozen share (t) | Against E (t) | Toxic share intact / frozen | Intact toxic, age 0-99 -> 400+ | Against epoch 1000 (t) | Reseeds |
|---|---|---|---|---|---|---|
| SV s1 | 0.013 (-137.96) | 0.989 (166.72) | 0.162 / 0.272 | 0.179 -> 0.104 | 0.925 (19.47) | 40 |
| SV s2 | 0.021 (-103.77) | 0.670 (2.13) | 0.139 / 0.286 | 0.160 -> 0.081 | 0.730 (4.86) | 1 |
| SV s3 | 0.000 (-10652.04) | 0.238 (-4.57) | 0.128 / 0.238 | 0.137 -> 0.089 | 0.450 (-1.47) | 5 |
| SV s4 | 0.005 (-355.54) | 0.141 (-9.34) | 0.170 / 0.268 | 0.177 -> 0.114 | 0.774 (5.31) | 18 |
| SV s5 | 0.010 (-161.96) | 0.962 (17.48) | 0.154 / 0.283 | 0.163 -> 0.085 | 0.706 (4.26) | 26 |
| SV s6 | 0.040 (-59.93) | 0.009 (-260.14) | 0.160 / 0.288 | 0.180 -> 0.093 | 0.552 (0.78) | 9 |

```
SV: noteach t<-3 in 6 of 6; freeze t<-3 in 6 of 6; beats E (t>2) in 3 of 6; pooled share against E 0.501 (sd 0.429, t 0.01 over 6 seeds)
SV_vs_L	s1	0.8620	0.0367	9.86	16/16	frozen_SV_vs_E 0.5051 (t 0.11)	newborn_toxic SV 0.179 L 0.210
SV_vs_L	s2	0.8245	0.0346	9.38	16/16	frozen_SV_vs_E 0.0401 (t -81.19)	newborn_toxic SV 0.160 L 0.192
SV_vs_L	s3	0.5551	0.0685	0.80	8/16	frozen_SV_vs_E 0.0040 (t -426.65)	newborn_toxic SV 0.137 L 0.191
SV_vs_L	s4	0.5066	0.0410	0.16	8/16	frozen_SV_vs_E 0.0110 (t -213.58)	newborn_toxic SV 0.177 L 0.192
SV_vs_L	s5	0.7193	0.0456	4.81	12/16	frozen_SV_vs_E 0.1025 (t -25.08)	newborn_toxic SV 0.163 L 0.221
SV_vs_L	s6	0.8420	0.0319	10.71	16/16	frozen_SV_vs_E 0.0014 (t -1553.25)	newborn_toxic SV 0.180 L 0.206
```

By the protocol:
- **Not passed.** Teaching is used in 6 of 6 seeds (noteach t −4.8 to −32), but SV beats E in only 3 of 6. The
  pooled share against E is 0.50 (t 0.0).
- **Not killed either.** Teaching costs in every seed, and SV beats E in more than 2 of 6.
- **Secondary met.** SV beats L in 4 of 6 seeds (0.72–0.86, t 4.8–10.7) and never loses (seeds 3 and 4: 0.56 and
  0.51, ns).

What teaching does:
1. **Newborns inherit the law.** Their toxic share at ages 0–99 is below L's in 6 of 6 seeds (0.137–0.180 against
   0.191–0.221).
2. **Lineages are steadier.** SV has 1–40 reseeds, against 8–110 for L.
3. **It removed hiding once.** In seed 1 the frozen SV genome matches E's (0.51) and SV dominates E (0.99). In the
   other seeds the innate genome stays far behind (frozen 0.001–0.10).

What it does not do: beat the strongest lineages evolved without learning.
- The E lineages of seeds 3, 4 and 6 beat every learning arm: L, LL2 and SV.
- Seed 3's E lineage breeds fast. Seed 6's is the strongest of all (0.998 against its own ancestor).
- Across L, LL2 and SV, the arms beat E in 2, 3 and 3 of 6 seeds. Which seeds is largely decided by how strong that
  seed's E lineage is.

Reading:
- In this world, evolution without learning finds other routes to the same fitness, such as reproduction strategy.
- The knowledge needed is small: one toxic kind of four per era. Breeding and innate caution can substitute for it.
- The value-of-information ladder, which compares the same genome with and without knowledge (0.97), overstates
  the advantage at the lineage level. Lineages without learning adapt in other ways.
- So the limit is the world's knowledge ceiling: how much there is to learn that nothing else can replace. It is
  not the learner (learning and teaching both work) and not transmission.


## SL2: teaching from several adults in AR5 (protocol fixed 2026-11-29 03:15 UTC, before building)

Chosen when the owner's decision timer expired (03:11 UTC) with the recommended option applied, after the AR5
verdict (docs/ARTIFACTS.md).

**The diagnosis it targets:**
- Young agents speak most tokens: about 40% at ages 0–99, at 4.0–4.4 tokens per opening. They have not learned the
  law yet.
- Teaching by the parent alone starts newborns only slightly better: 4.0–4.3 against 4.4–4.7. In the culture-world
  calibration, single-parent teaching did not accumulate the law (fidelity 1/2 and 7/8).
- Precedent: Le 2026 (arXiv:2611.10986), appendix. With one parent as the model, 0 of 12 runs solved the task. With
  five models drawn from the fittest tenth, 10 of 12 did.

**Mechanism** (`-life_tk K`; default 0 is the parent only, as in SL1 V):
- At birth, the newborn's plastic synapses start at the mean of the synapses of the K oldest kin within two cells
  (the 5 × 5 neighbourhood; among equal ages, nearest first). The result is scaled by 1 − 2^−tkeep as now
  (tkeep 1).
- Traces are zero, and the baseline is the models' mean.
- If no kin is in range, the parent is the model.
- Integer arithmetic throughout (bit-exact). Nothing else changes.

**Runs:**
- **LT2:** the AR5 LT arm plus `-life_tk 4`, seeds 1–3, 2,000 epochs (runs8/w2a8_LT2_s{1,2,3}), binary
  runs8/oee_w_v32.
- v32 must be identical to v31 with `-life_tk 0`. This is checked before the runs, as for v31.
- **Controls:** the AR5 runs of the same seeds: E, L and LT.

**Measures** (final champions, fresh held-out arenas, 16 seeds × 2; tools/w/sl2_eval.sh):
1. **Several models are used:** `-ablate tkpar` (A's newborns are taught by their parent only) against an intact
   copy, solo and head to head.
2. **Newborns know more:** tokens per opening at ages 0–99, against LT's of the same seed.
3. **Better than parent-only teaching:** against the LT champion of the same seed (B teaches from its parent,
   `-tk_b 0`), solo and head to head.
4. Reported: noteach, freeze, against E and against L (solo and head to head), tokens per opening by age, and
   progress against epoch 1,000.

**Pass**, each in at least 2 of 3 seeds:
- tkpar costs alone: solo t < −3;
- newborn tokens per opening are below LT's;
- LT2 beats LT alone: solo t > 2.

Head-to-head results are reported, not criteria: in AR5, fights between separately evolved populations decided them.

**Kill:** tkpar costs nothing alone (|t| < 2) in every seed. Then teaching from several adults is not used.

**Extension:** if a deciding t lies between 2 and 3 in magnitude, the arm goes to 6 seeds before a verdict.

**Viability:** reported, not an exclusion.

### SL2 screen before the runs (2026-11-29 03:20 UTC; docs/results/sl2/screen.txt; not a result)

The AR5 LT champions were played in self-play with the teaching variants switched on at test time, 8 arenas per
seed. Values are tokens per opening at ages 0–99 for seeds 1/2/3:

| Teaching | Newborns, seeds 1/2/3 | All ages |
|---|---|---|
| parent, keep 1/2 (as LT) | 4.14 / 4.17 / 4.28 | 3.7 / 3.7 / 3.9 |
| parent, keep 7/8 | **3.52 / 3.78 / 3.69** | **3.4 / 3.5 / 3.5** |
| 4 oldest kin, keep 1/2 | 4.14 / 4.20 / 4.19 | 3.8 / 3.7 / 3.9 |
| 4 kin with the most energy, keep 1/2 | 4.10 / 4.33 / 4.32 | 3.8 / 3.7 / 3.9 |
| 4 kin with the most energy, keep 7/8 | 3.80 / 3.78 / 3.96 | 3.6 / 3.5 / 3.7 |
| the kin with the most energy, keep 1/2 | 4.07 / 4.08 / 4.16 | 3.8 / 3.6 / 3.9 |
| no teaching | 4.48 / 4.40 / 4.59 | 3.9 / 3.7 / 4.2 |

- Several models do not help newborns: the mean of several learners blurs what each has learned.
- Fidelity does help: keeping 7/8 of the parent's synapses brings newborns close to agents aged 100–199.
- The premise of SL2 as fixed (several adults) fails at the mechanism level. A run would test it on genomes evolved
  with it, but the screen gives no reason to expect a gain.
- This goes to the owner as a decision before any run starts.
- `-life_tksel 1` (the kin with the most energy as models) was added for the screen.

### SL2 amended: high-fidelity parent teaching (2026-11-29 03:45 UTC, before any run)

Chosen when the owner's decision timer expired with the recommended choice applied, after the screen above.

**What changes:**
- The arm becomes **LT3**: the AR5 LT arm plus `-life_tkeep 3`. The newborn keeps 7/8 of its parent's synapses
  instead of 1/2.
- Seeds 1–3, 2,000 epochs (runs8/w2a8_LT3_s{1,2,3}), binary runs8/oee_w_v33 (commit 6f40658).
- v33 is identical to v31 with the new flags off. Checked: copies of LT s2 resumed from epoch 750 give a
  byte-identical checkpoint after 10 epochs, and tournaments are identical in 4 modes.
- Controls: the AR5 runs of the same seeds (E, L and LT).
- The several-adults arm (runs8/w2a8_LT2_s*) is not run. Its directories stay PAUSED.

**Measures** (tools/w/sl2_eval.sh with `ABL=keephalf BOV="-tkeep_b 1"`; verdict tools/w/sl2_verdict.sh with
`PFX=w2a8_LT3 ABL=keephalf`):
1. **Fidelity is used:** `-ablate keephalf` (A's newborns keep 1/2) against an intact copy, solo and head to head.
2. **Newborns know more:** tokens per opening at ages 0–99, against LT's of the same seed.
3. **Better than half-fidelity teaching:** against the LT champion of the same seed (B's newborns keep 1/2,
   `-tkeep_b 1`), solo and head to head.
4. Reported: noteach, freeze, against E and against L (solo and head to head), tokens per opening by age (including
   agents born in an earlier era), and progress against epoch 1,000.

**Pass**, each in at least 2 of 3 seeds:
- keephalf costs alone: solo t < −3;
- newborn tokens per opening are below LT's;
- LT3 beats LT alone: solo t > 2.

Head-to-head results are reported, not criteria.

**Kill:** keephalf costs nothing alone (|t| < 2) in every seed.

**Extension:** if a deciding t lies between 2 and 3 in magnitude, the arm goes to 6 seeds before a verdict.

**Viability:** reported, not an exclusion.

**The risk under test:** higher fidelity also carries the previous era's law into newborns after each change of
era. The tokens per opening of agents born in an earlier era, and the change in performance across eras, show
whether this cost outweighs the gain.
- Threads (2026-11-29 06:58 UTC): when LT3 s1 finished, s2 and s3 were resumed from their checkpoints (epochs 830
  and 860) with 2 threads. This is bit-identical (1 against 2 threads checked in AR5).

### SL2 verdict (2026-11-29 08:55 UTC; docs/results/sl2/verdict.txt): LT3 fails

| Seed | keephalf solo (t) | Newborn tokens per opening, LT3 / LT | LT3 against LT alone (t) | Against LT, head to head | Against E alone (t) | Against E, head to head |
|---|---|---|---|---|---|---|
| 1 | −0.070 (−2.95) | 4.06 / 4.19 | −0.137 (−7.99) | 0.38 | −0.01 (−0.33) | 0.64 |
| 2 | −0.007 (−0.45) | 4.06 / 4.46 | −0.091 (−2.72) | 0.64 | +0.10 (2.46) | 0.65 |
| 3 | −0.025 (−1.26) | 4.34 / 4.34 | +0.011 (0.39) | 0.43 | +0.13 (4.36) | 0.90 |

- **Pass criteria:**
  - keephalf solo t < −3: 0 of 3 seeds;
  - newborns below LT: 2 of 3;
  - LT3 beats LT alone: 0 of 3.
  - So LT3 fails.
- **Kill not met:** keephalf costs a little in seed 1 (t −2.95). That is a grey value, but it does not decide the
  verdict, so there is no extension.
- **The screen's gain does not survive evolution.** Switched on in genomes evolved with half fidelity, 7/8 fidelity
  improved newborns (3.5–3.8 tokens per opening against 4.1–4.3). Lineages that evolve with it end up no better
  than LT: newborns at 4.06–4.34, and worse alone in seeds 1 and 2.
- **Teaching is still used:** noteach costs alone in 3 of 3 seeds (t −2.1 to −3.8).

**SL2 conclusion:** neither several models nor higher fidelity makes teaching pay more in AR5. This repeats the SL1 V
diagnosis, a knowledge ceiling:
- AR5's law (8 glyphs, keys of 2 tokens) can be learned within one life;
- it is redrawn every 1,000 ticks, which is every few generations and every 5 ES epochs;
- so transmission can only help the young, and transmitting more carries the previous era's law forward.
