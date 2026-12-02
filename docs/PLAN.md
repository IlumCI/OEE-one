# OEE-one plan: open-ended evolution toward ASI

Current version 2026-11-25. Sections 0–4 are binding. The original M1 plan is kept below as history.

## 0. Rules for every agent working in this repository

1. **Goal.** Capability that keeps growing without human data, produced by open-ended evolution, toward ASI.
   Success is measured as growth in capability, not novelty alone.
2. **No human knowledge as a training signal.**
   - No pretrained models of any kind inside the system or its loop: proprietary or open, large or small, local or
     remote.
   - Only models we evolve ourselves.
   - Reason (owner's thesis): models trained on human data inherit human limits. Getting past them requires the
     system's own experience in a world that keeps producing new challenges.
3. **Local compute only.** No paid or remote model APIs. The container is CPU-only (4 cores, Intel AMX int8 and bf16,
   no GPU, ever). Design for int8.
   - **Containment.** Evolved agents never get access to real networks, real devices or the internet, directly or
     through anything they build.
   - Digital richness comes from substrates emulated inside the sandbox: programmable matter (W3), later an
     emulated computer without external connectivity (W3b).
   - Reason: a system selected for survival and reproduction that can reach real networks is a self-replicating
     program on other people's machines. It cannot be recalled, and it would end the project.
4. **Fitness comes only from the world.** That means survival, energy, reproduction, and competition with other
   evolved agents and archived ancestors. Never select on human benchmarks or human-written text.
5. **Measure progress without humans:**
   - ancestor tournaments (primary; tools/tourney, docs/TOURNEY.md);
   - held-out procedurally generated arenas;
   - ablations (freeze, mute, wipe);
   - observer compression progress (docs/WORLD.md §5).
   Every claim needs a control: the same-era drift band, null shadows, or paired seeds. With ±17-point drift on
   2 seeds, use at least 5 seeds.
6. **Fix a kill criterion before each experiment and write it in the doc first.** When progress flattens:
   - Diagnose what the world runs out of (resources, information, affordances) before adding a mechanism.
   - Do not keep adding mechanisms to the same substrate. That was the failure mode of the Geb ladder: L3 v4–v9,
     L4a/b, EGC 1–3, M5 v1–v3.
7. **The optimiser is evolution:** integer EGGROLL in src/evo, plus evolved lifetime plasticity. Gradient training is
   not part of the system.
8. **Before design decisions, consult arXiv** (CLAUDE.md), and record the papers used in the design doc.
9. **Stay at the frontier.** Current anchors:
   - Hughes et al. 2406.04268: open-endedness is novelty plus learnability.
   - Clune 1905.10985: AI-generating algorithms; evolve architecture, learning rule and environments.
   - EGGROLL 2511.16652: integer evolution strategies at scale.
   - POET 1901.01753: co-evolving agents and environments.
   - Digital Red Queen 2601.03335: historical self-play suppresses cycling.
   - Silver & Sutton 2025: the era of experience.

## 1. Evidence so far

| Line | Result | Where |
|---|---|---|
| Geb port (L2) | Reproduces Channon's Class 3 activity. Runs freeze, and are rescued by rollback. | RESULTS.md, SCALING.md |
| Complexity | Tracks capacity: plateau at 9–10 at fixed size; about 12 when world and neuron limit grow together (v8). | L3.md |
| Kin colonies, colony reproduction, division of labour (L3) | Diversity rises, bounded by capacity (D/N about 0.3). | L3.md |
| Locks (L4) | No gain over no locks (5 seeds); scale test negative so far. | L4.md |
| Signals | Listening is causal, but it carries action broadcasts. A free channel goes unused: 6 mute tests to 1M, no receivers. | SIGNALS.md, PLASTIC.md |
| Lifetime plasticity | Spreads without benefit: 7 freeze tests to 1M, no consistent effect. The arm without it has more births (2 seeds). | PLASTIC.md |
| World v1 W0 | Passes trivially. The evolved memory is a handicap in competition: the memoryless copy wins 0.70 (t +14.5). | WORLD.md §9 |
| World v1 W1 (5000 epochs) | Sustained progress fails: at best 68% and 47% of era comparisons; collapses. Historical self-play halves cycling (cyclic share 0.10–0.13 vs 0.25–0.27). Memory used by 3 of 4 final champions. | WORLD.md §9 |
| W1b / W1c / W1d | ES works (null-ES control loses 0.997). A split lineage keeping its parent's step schedule beats W1 0.94–0.998, with no collapses (2 seeds; 3 more running). One ancestor in every fork makes cycling worse. | WORLD.md §9 |
| Tournaments | 1.5M beats 250k at 0.98–1.00, still 0.98 at the old neuron limit. Neighbouring eras are within drift (2 seeds). | TOURNEY.md |
| L0 Flow-Lenia, L1 BFF | Localisation and replicators work. Selection beyond drift in L0 (6/6). | L0.md, M3.md |
| Engine | EGG plus integer EGGROLL on AMX, tested. enwik8 calibration 8.7 → 4.8 bits/byte by step 200. Paper: evolution beat backprop at equal data (3.40 vs 3.58) at about 180× compute. | EVO.md |
| Hardware | AMX int8: 2.2 TOPS per thread on raw tiles; our GEMM 0.79 TOPS per thread. About 10^20 int8 operations a year. | EVO.md |

What the evidence says:
- **Selection in these worlds produces real strategic progress** (tournaments).
- **The fixed Geb world caps it.** Its affordances are hand-designed, it holds no information worth learning or
  telling, and its only open-ended dimension was the capacity we scheduled.
- **The next system must put the open-endedness in the world.** Agents are each other's challenges, they construct
  things that persist, and the rules change with the world's state. Brains are evolved int8 learners.

## 2. Roadmap

Main line: World v1, docs/WORLD.md. Each phase has a pass criterion fixed in advance.

Re-plan 2026-11-25 (owner decision):
- Stop authoring the world's problems feature by feature. Seasons and signals were problems designed by us, which
  is the same ceiling as human data.
- Move to a substrate whose possibility space is unbounded: programmable matter that agents and machines write,
  copy and run (W3). From then on the world's challenges come from other agents and their constructions.
- Measure generality (a widening generator of unseen worlds) and open-endedness (novelty plus learnability to our
  own observer) from W3 on, instead of waiting for W4.

| Phase | Adds | Pass criterion | Status |
|---|---|---|---|
| W0 | One lineage, resources, fork/evaluate/update loop | Evolved mean beats initial mean | Done (trivial) |
| W1 | Several lineages, splits, extinction, historical self-play | Sustained era progress; less cycling with ancestors | Progress fails; cycling halved (pass) |
| W1b–e | Step-schedule fix (b), null-ES control (c), ancestor exposure (d, e) | Per protocol | b pass (adopted), c pass, d fail, e fail |
| W2a | Seasons, hidden resources, signals | Amnesia and deaf ablations cost fitness | Done (5 seeds): memory pays with seasons (shuffle costs in 10 of 10 runs); signals unused (deaf costs in 0 of 5) |
| **W3** | **Programmable matter: cell tapes, machines that run, copy and build; agents write and read code** | **Wiping artifacts costs fitness; distinct functional artifact types keep growing; held-out generality rises** | **W3.x pilot: building never pays (9 runs). W4a (irrigation), W4b (machine property), W4c (longer horizon), W4d (land ownership): killed. Feeding a farm costs more than it returns, even on private land (measured; WORLD.md). W4e (given farms), W4f (farms with a lasting incentive, paying 3-4x) and W4g (a cue to the farm) killed: agents do not keep a farm going, and the cue harms them. Agent study (2026-11-27): no broken networks, but about a third of all actions are wasted in every world, more training does not reduce it, and single weights drift as if unselected: the learner is the bottleneck. LT1 (2026-11-27): input normalisation killed; 4x pairs strengthens most seeds but leaves the waste. LL1 (lifetime learning in static W1b): learning neutral or harmful (freezing the L arm helps in 3 of 3 seeds). LL1c (2026-11-27; a world whose food values change between generations, the design under which learning evolves in the laboratory): learning used in every run (freezing is fatal, t −8 to −74), and agents learn the food law within life (toxic share 0.2 to 0.1 with age); replicated to 6 seeds (2026-11-28): learning is used in 12 of 12 runs, but neither learner makes better lineages than evolution alone (pooled share 0.40 and 0.47; beats evolution in 2 and 3 of 6). The cause is measured: the hiding effect, in which learning lineages' innate genomes decay (frozen, they win 0.02-0.22 against evolution-only genomes) (docs/LIFE.md). SL1 V, teaching at birth (2026-11-28): teaching is used in 6 of 6 seeds, newborns inherit the food law, lineages are steadier, and it beats learning without teaching in 4 of 6 (never loses); but it beats evolution alone in 3 of 6 (pooled 0.50), so not passed and not killed. The limit is the world's knowledge ceiling: the food law is small, and breeding substitutes for it (docs/SOCIAL.md). The artifacts world rewards pooled rather than individual knowledge (docs/ARTIFACTS.md). AR5, locked food (2026-11-29): not passed, not killed. Learning is used, and learners live better alone than evolution-only agents (solo, 6 of 6). But head to head, fights between separately evolved populations decide the winner, and teaching adds nothing beyond learning in 2 of 3. Most tokens are spoken by young agents that have not learned the law yet (docs/ARTIFACTS.md). SL2 (2026-11-29; docs/SOCIAL.md): teaching from several adults was dropped after a screen before any run, because newborns were no better than with parent teaching. High-fidelity parent teaching (LT3: the newborn keeps 7/8 of its parent's synapses instead of 1/2; newborns 3.5-3.8 tokens per opening against 4.1-4.3 in the screen) failed on 3 seeds (2026-11-29): the screen's gain does not survive evolution, and lineages that evolve with it are no better than parent teaching at half fidelity. The limit is the same knowledge ceiling as in SL1 V: the law can be learned within one life and is redrawn every few generations (docs/SOCIAL.md). AR6 (2026-11-29), a law larger than a life (keys of exactly 3 tokens, eras of 10,000 ticks): calibrated (individual memory 5.8 against lineage memory 3.1 tokens per opening; viable; genes do not track the law). But the learner cannot learn it: at epoch 1,000 learners know no more than evolution alone. The learning runs were paused. Learner screens: keys of 2 give learners 20% fewer tokens per opening than evolution alone (bar 30%), and the evolved reward helps in 1 of 2 seeds (docs/ARTIFACTS.md). The learner is the bottleneck. Rate screen (2026-11-29): no rate change passes in both seeds (faster raw-input synapses 0.53 and 0.83, faster symbol head 0.76 and 0.71), so the rates are not the limit; the learning rule is. AR7, a TD learning signal, was killed (2026-11-29). A test-time diagnosis found the real limit: the raw-input synapses learned about 16 times too slowly; at 2^-3 the same champions reach 0.45-0.64 of evolution alone's tokens per opening, inside the 0.7 bar (docs/ARTIFACTS.md). W4h (owner's choice): the fast learner in the homestead farm world, reading a new categorical farm code, did not make farming emerge (2026-11-30; not passed on seeds 1-2: no-feed costs nothing in any run, the learner is unused; learning lineages win head to head by fighting and lose alone; docs/WORLD.md). AR8 (a), the fast learner against evolution alone, is confirmed on 4 of 4 seeds: 32-44% fewer tokens per opening by ages 300+ (2026-11-30). AR8 (b), the AR6 culture criteria (fitness), passes for LT3, teaching at 7/8: teaching switched off costs fitness in 3 of 3 seeds, LT3 lives better alone than learning-only lineages in 2 of 3 (t 3.9, 5.2), and its newborns know more in 3 of 3; the first culture test in the project to pass (L fails; LT fails at 6 seeds; with seeds 4-6 added, LT3 still uses teaching in 6 of 6 seeds but beats L alone in only 3 of 6). AR8c, cumulative culture, passes for LT3 on 3 of 3 seeds, in held-out generated arenas too (LT, half fidelity, fails 3 of 3); replication confirmed 2026-12-01 (seeds 4 and 5 pass both criteria, seed 6 passes (T); over six seeds (T) 6 of 6, (R) 5 of 6, generated arenas 6 of 6): with teaching at 7/8, knowledge of a law no genome can know builds for about 20 generations, past what one agent learns alone in a life, and only when agents teach. How far it builds is set by the fidelity of teaching. Corrected the same day: random, never-evolved genomes do this as well (replicated on seeds 4-6, AR8c-x 9), so accumulation comes from the learner and the channel, not from evolution; evolution without teaching erodes it, and evolution raised fitness through food, not knowledge (docs/ARTIFACTS.md). AR9 (killed 2026-12-01): even where knowledge pays, evolved champions accumulate no better than their random founders (3 of 3 seeds); the fixed learner and channel set the limit, so the next step is to make fidelity, learning rates and the precision of speech heritable. AR10 (killed 2026-12-01 at epoch 1,000): a heritable fidelity allele did not rise above a neutral marker in 3 of 3 seeds. Diagnosis with fidelity drawn at random at birth (AR10-x1 to x6): one fidelity copies the law, which is free (s <= +0.07), together with the parent's habits, which are stale (more futile eats) and cost offspring (s down to -0.13); a higher payoff for knowledge strengthens the cost. AR11 (separate heritable fidelities) PASSED at epoch 1,000 (2026-12-02): the law's fidelity rose above a neutral marker in 2 of 3 seeds and the habits' fell in 3 of 3; the first heritable capacity for culture that selection raised. Replicate at epoch 2,000 and on more seeds. Wave 2: only C+stress passes (stronger competitors, not generalists)** |
| W3b | Emulated computer inside the sandbox (files, processes, no external network) | To be fixed after W3 | Option |
| W4 | State-dependent physics (machines change local rules) | Observer compression progress stays positive | After W3 |

Status of older lines:
- **Geb ladder (L2–L4): frozen.** Its code stays for tournaments and comparison.
  - The L4 scale runs (runs6 l4L*) were paused on 2026-11-25 to free the CPU for World v1. They stopped at 1.96M,
    1.76M, 1.60M and 1.63M steps. They are checkpointed and can be resumed by uncommenting them in runs6/runs.txt.
  - Do not start new Geb variants.
- **L0 (Flow-Lenia) and L1 (BFF) are ingredients, not separate lines:**
  - BFF-like tapes become W3 machines.
  - L0's state-dependent rules inform W4.
  - The EGC (evolvable genetic code) results inform how machine code is encoded.
- **W2 has no further variants after the W2a runs.** Signals and memory are measured again inside W3, where
  machines create information worth sharing.
- **EGG on enwik8 is engine calibration only:** human text, so not on the critical path.
- **Transformer scaffold policy (DESIGN.md §1.1, §4): retired by rule 2.**
- **Plasticity and signal runs (runs6 pl*):** done at 1M (PLASTIC.md, verdict). Closed.

## 3. Risks and open questions

- **Compute.** About 10^20 operations a year here, against about 10^41 for biological evolution (Cotra 2020). Progress
  has to come from world design and efficient int8 evolution, not scale.
- **ES with many interacting agents is noisy.** Mirrored forks, sign shaping and historical self-play are the
  countermeasures. Raise the population before changing anything else.
- **Measuring capability without humans is unsolved.** Held-out generated arenas may stay narrow, and the observer
  measure (compression progress) is new. Cross-check the measures against each other.
- **Plateaus will come.** Rule 6 applies: diagnose what runs out, and change the world, not the bolt-ons.

---

# History: original implementation plan (M1, 2026-11)

## 4. Usefulness and funding track (2026-11-25)

The research must produce things of use before it produces ASI, so that it can be financed. None of these feed
human data into the system's training (rule 2).

1. **The engine.** Integer evolution strategies on commodity CPUs (AMX int8, no GPU), bit-exact, resumable, 6× faster
   than at the start of World v1. This is a library for black-box optimisation, controllers and game AI where
   gradients are unavailable.
2. **Applied open-ended search on simulators.**
   - External problems that come with their own simulator become worlds: scheduling, logistics, network defence in
     simulated ranges, materials and design spaces with physics models.
   - Evolved solutions are evaluated offline, and people decide on deployment.
   - The evolved system is never connected to the real systems.
3. **Publications and tools**, each with controls:
   - The step-schedule reset in lineage-level ES, and its fix (W1b). The null-ES control (W1c).
   - Memory pays only when information changes (W2a).
   - Evaluation without human benchmarks: mirrored tournaments, the post-founder share, Hodge cyclic share.
4. **Funding routes:** grants for high-risk science, compute grants and research partners. Each one needs items 1–3
   as evidence.

## OEE-one implementation plan: language, structure, first milestone (Geb-class L2)

## Context
The repository has `docs/DESIGN.md` (layers L0-L5, measurement, transformer scaffold
policy) and no code. Decisions taken by the user:
- Language: C++.
- Hardware: undecided, so the design must be hardware-agnostic.
- First build: a Geb-style L2, validated against Channon's published results.

Why Geb first: it is the only system with a formal Class 3 classification, so it is the
one reference against which the instrumentation can be validated. Reproducing Geb's
result validates the agent layer and the measurement layer together.

## Language and toolchain
- **C++20**, using C++23 features only where GCC 13+ and Clang 17+ both support them.
  CMake 3.28+ with `CMakePresets.json` (debug, release, asan, tsan).
- **Hardware abstraction:** M1 runs CPU-only (std::thread / OpenMP); Geb-class agent
  simulation is CPU-bound. All per-cell and per-agent kernels go behind a backend
  interface. Kokkos is the planned GPU path for L0 (one source compiling to CUDA, HIP,
  SYCL and OpenMP), adopted at the L0 milestone, not in M1.
- **Dependencies (minimal):** GoogleTest; zstd for snapshots. RNG: xoshiro256** /
  PCG64 implemented in-tree with explicit seeding.
- **Determinism:** same seed and config produce a bit-identical state hash. This is
  required for shadow runs, ablations and the control branch in the scaffold policy.
- **Containment, which C++ does not provide at the language level:**
  - ASan, UBSan and TSan builds in CI
  - libFuzzer targets on the genotype decoder and development process, and later on
    the L1 VM
  - the simulation process runs under a seccomp-bpf allowlist with no network access
- **Python:** used only for offline analysis and plotting in `tools/`. It never runs
  inside the simulation. The transformer scaffold process is a later milestone, run as
  a separate process over IPC.
- **Commits:** author ilumCI <ilumbackup@gmail.com>, no trailers. Work happens on
  branch `ccr-a2d38bd7-kjgb66`.

## Repository layout
```
CMakeLists.txt, CMakePresets.json
src/core/            rng, toroidal grid world, scheduler, state hashing
src/geb/             genotype, developmental decoder, neural net, agent, actions
src/instrumentation/ activity statistics, component normalisation, shadow model, classifier
src/io/              config (TOML or INI), snapshot/resume, event logs
apps/oee_run/        main executable
tests/               GoogleTest unit + determinism tests
fuzz/                libFuzzer targets
tools/               Python analysis/plotting (offline only)
tests/golden/        reference outputs from the original Geb
third_party/geb_v08b3/ original Geb v08b3 source (MIT, unmodified), reference oracle
tools/geb_reference/ build and golden-data scripts for the reference
docs/GEB_SPEC.md     Geb specification derived from the source, cross-referenced to papers
```

## Milestone M1: Geb-class L2 reproduction

### M1.0 Reference oracle and specification (revised)
Revision: the original plan assumed no public Geb source. Channon publishes Geb v08b3
(C++, MIT license) at channon.net/alastair. Status:
- Vendored unmodified in `third_party/geb_v08b3/` with its license and provenance
  (`README.oee-one.md`, archive SHA-256).
- `tools/geb_reference/build.sh` builds the original headless with g++ 13
  (`geb_resets`, `geb_no_resets`); runs are byte-reproducible for a fixed seed.
- `tools/geb_reference/make_golden.sh` produced golden data in
  `tests/golden/geb_v08b3/` (seeds 1-3, both shadow variants, 1000 steps: stdout stats,
  `rulestat`, `SHADOWrulestat`, SHA-256 sums).

Consequence: M1 becomes a port verified against the oracle, not a reconstruction. The
port in `src/geb/` must match the golden outputs byte-for-byte for fixed seeds before
any modernisation (data layout, threading, RNG replacement). Every intentional
deviation after that point is gated by a flag and recorded in the spec.

Papers (for semantics and the definitions of the published tests):
- Channon & Damper (1998, 2000), Channon's PhD thesis
- the 2001 and 2002 ALife-test papers
- GPEM 2006, doi:10.1007/s10710-006-9009-3
- Artificial Life 2019, doi:10.1162/artl_a_00285, and Artificial Life 2024

Output: `docs/GEB_SPEC.md`, derived from the source and cross-referenced to the
papers, covering:
- world geometry
- genotype encoding
- the developmental system that turns a genotype into a neural network
- the sensors and actions, with how actions are bound to output neurons
- interaction rules (reproduction, killing, movement)
- the scheduling order
- the definition of a component used for activity statistics

Every item cites the source file and function, and the paper and section where one
exists. Discrepancies between the source and the papers are recorded; the source
defines the reference behaviour.

### M1.1 Core
Deterministic RNG streams; 2D toroidal grid; agent storage (structure-of-arrays);
scheduler following the spec; state hash.

### M1.2 Genotype and development
Genotype representation and mutation/crossover operators; developmental decoder into a
neural network with no fixed cap on size, other than an explicit configurable neuron
limit (needed for the 2019 joint-scaling test); neural network update step.

### M1.3 Agents and interactions
Sensing, action selection, the interaction rules, birth and death, all per the spec.
There is no explicit fitness function.

### M1.4 Instrumentation
- Bedau-Packard evolutionary activity per component; diversity; new activity; mean
  cumulative activity.
- Component-normalised activity (Channon 2002).
- A shadow model: a neutral run with the same structure and random selection, used to
  normalise and to filter out activity produced by drift alone.
- A classifier that assigns Classes 1-3 from these statistics.
- Maximum individual complexity tracking (the 2019 definition).
- Streamed logs written to disk.

### M1.5 Long-run infrastructure
Snapshot and resume (zstd), config hashing, run manifests, so runs can last months and
be resumed bit-exactly.

### M1.6 Validation against Channon
1. The shadow/neutral run must not classify as Class 3. This is the negative control.
2. The Geb run should classify as Class 3 under the component-normalised test, within
   available compute.
3. 2019 scaling, at reduced scale:
   - maximum individual complexity plateaus when world length alone is scaled
   - it plateaus when the neuron limit alone is scaled
   - it keeps increasing, roughly logarithmically, when both are scaled together

A mismatch is reported as a result. It is not tuned away.

## Later milestones (order to be confirmed after M1)
- M2: MODES metrics and multi-scale path divergence added to the instrumentation.
- M3: L1 chemistry — a BFF-style program VM (fuzzed and sandboxed) and a Hash Chemistry
  evaluator.
- M4: L0 physics — a Flow-Lenia-style substrate with state-dependent rules, on Kokkos.
- M5: L3 fraternal transitions (DISHTINY-style).
- M6: transformer scaffold process (separate process, IPC), with provenance tagging and
  automated purge triggers per DESIGN.md section 4.
- M7: L4 co-evolved challenges; L5 self-modification.

## Candidate directions (2026-11-16, after the v9 round; ranked by expected value for OEE / general intelligence)
1. Evolvable genetic code (L1 + L5): each genome carries its own codon -> operation table on a fixed
   minimal universal VM; then a heritable interpreter written in the creatures' own language; then
   heritable variation operators. Revisits M5 (faithful BFF copying gave no variation or growth).
   Test each step against a fixed-code control and a null, as in v9. Code runs only inside the VM (no
   syscalls, no network, capped resources). Refs: arXiv 2603.08463 (evolvable interpreters as an open
   question), 1105.1534 / 1108.1589 (evolvable languages, codon tables), Ofria et al. 2002 via 1309.0719.
2. Other-agent modelling as an L4 environment: agents evolve to predict what other market participants
   (or other agents) do next, on recorded data, scored against a null. A measurable route from complexity
   to theory of mind. No money at risk; trading only after held-out and paper stages with human-held keys.
3. Open-ended fuzzer (application): an ecology of input lineages with unexplored code regions as the
   resource; target the plateau that coverage-guided fuzzers hit; first target our own genotype decoder
   (also fills the missing fuzz targets of the containment plan). Refs: arXiv 2509.19349, 2505.22954,
   2601.03335, 2604.02134.
Not pursued: token issuance aimed at trend-chasers (harms late buyers; selection drifts to pump-and-dump);
real-world resource acquisition without human control of spending.

## Verification (M1)
- `cmake --preset release && ctest --preset release` passes. The same passes under the
  asan and tsan presets.
- Determinism test: two runs with the same seed produce identical state hashes at
  steps 1e3, 1e5 and 1e6; a run resumed from a snapshot matches an uninterrupted one.
- Fuzz targets run for a fixed time in CI with no crashes.
- Equivalence test: the port reproduces every file in `tests/golden/geb_v08b3/`
  byte-for-byte.
- Validation checks M1.6 (1)-(3), with plots generated by `tools/`.
