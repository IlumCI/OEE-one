# Handoff: state of OEE-one when the cloud container of 2026-11/12 was retired

Written 2026-12-01 to 2026-12-02 UTC, before the container and its session were deleted. Everything needed to
continue lives in this repository:
- branch `main`: code, documents, result files;
- branch `run-data`: every run directory, plus the scratch space and build outputs.

Nothing lives only in the container any more.

## Where everything is

| What | Where |
|---|---|
| Direction and binding rules | CLAUDE.md; docs/PLAN.md §0–4 (plan and status line) |
| World v1 design and engine notes | docs/WORLD.md; docs/EVO.md (integer EGGROLL on AMX int8); docs/TOURNEY.md |
| Every protocol, verdict, correction and incident, timestamped | docs/ARTIFACTS.md (AR1–AR10, AR8c-x 1–9) |
| Final report of the 2026-11-29 to 2026-12-02 push | docs/REPORT_2026-12-02.md (export); live copy https://claude.ai/artifact/4SXPqX34Zn7oy358S4m36H |
| Result files | docs/results/ar5 … ar10 (AR8c: docs/results/ar8c, raw inputs in raw/) |
| Scorer scripts that ran each step | tools/w/scorers/ (copies of the runs8/*.sh drivers) |
| Analysis tools | tools/w/ (ar8c.sh, ar8c_stats.py, ar8c_g.py, ar8c_curve.py, ar8c_summary.py, ar6_verdict.sh, ar10_verdict.sh, boost.sh, queue.sh, …) |
| Working notes, drafts and chart sources from the session | docs/notes/session_2026-12-01/ |
| Run directories (logs, checkpoints, genomes) | branch run-data, data/<runs dir>/<run>/ (xz tar parts + SHA256SUMS + files.txt) |
| Binaries used for the runs | run-data data/runs8/_bin/ (oee_w_v1 … v42); the commit of each is in the run's cmd.txt comment |
| The session's scratch space (old checkpoints, source drops, papers) | run-data data/runs_scratch/sp_01 … sp_07 |
| Old report folders from build/ and the launch-video project | run-data data/runs_extra/build_reports, data/runs_extra/brag-output |

Restore any run with `tools/storage/restore_run.sh runs8/w2b5_LT3_s1` (or any data/ path). It fetches only that
run's parts.

**Storage rule learned the hard way.** In a blob-less clone of run-data, read names and trees only: `ls-tree`
without `-l`, and `rev-parse`. Anything that reads a blob downloads the whole archive and fills the disk: `ls-tree
-l`, `show`, `diff`, and the porcelain `git commit`. tools/storage/archive_runs.sh commits with `write-tree
--missing-ok` and no promisor remote for this reason. See CLAUDE.md, Storage, and docs/ARTIFACTS.md for the
incidents of 2026-12-01.

## What was established (details and controls in docs/REPORT_2026-12-02.md and docs/ARTIFACTS.md)

- **AR8c: cumulative culture.** With a fast lifetime learner and teaching at 7/8, knowledge of a law no genome can
  know builds over about 20 generations, past what one agent learns alone in a life.
  - (T) holds in 6 of 6 seeds and (R) in 5 of 6.
  - Held-out generated arenas: 6 of 6.
  - Replication on seeds 4–6: confirmed.
- **Fidelity sets how far it builds.** Teaching at 1/2 gives one step; 7/8 gives about 20 generations; 63/64
  approaches perfect one-life memory. This holds in 6 of 6 seeds.
- **AR8 (a):** the fast learner beats evolution alone, 4 of 4 seeds.
- **AR8 (b):**
  - LT3 passes on seeds 1–3, the project's first culture-fitness pass.
  - Over six seeds, teaching is used in 6 of 6, but LT3 lives better alone than learning-only lineages in only
    3 of 6.
  - LT fails at six seeds.
- **Correction (AR8c-x 8 and 9).** Random, never-evolved founders accumulate as well or better (6 seeds). So the
  capacity comes from the learner and the channel, not from evolution. AR9 (knowledge pays) was killed.

## What was running at the handoff: AR10, heritable teaching fidelity

- **Runs.** runs8/w2b7_HF_s{1..4}, started 2026-12-01 18:27 UTC.
  - Binary: v42, commit 0cb318f.
  - Protocol committed before the runs: docs/ARTIFACTS.md "AR10", commit 1e8cd74.
  - Every agent carries a heritable fidelity allele A and a neutral marker B, mutated alike.
  - Log columns 15–18: mean A, mean B, counts of A, counts of B.
- **Verdict.** Run `tools/w/ar10_verdict.sh 1000`, then `tools/w/ar10_verdict.sh 2000`.
  - Pass: Δ = A − B averaged over epochs 901–1,000 is at least +0.5 in 2 of seeds 1–3.
  - Kill: Δ ≤ 0 in 2 of 3.
  - Otherwise the same rule applies at epoch 2,000.
- **State at the handoff.** See the last section of this file. The final checkpoints are on run-data
  (data/runs8/w2b7_HF_s*).
- **To resume, bit-exact:**
  1. Build v42 from commit 0cb318f: `git checkout 0cb318f && cmake --build build/rel --target oee_w && cp
     build/rel/oee_w runs8/oee_w_v42`. Or restore data/runs8/_bin.
  2. Run `tools/storage/restore_run.sh runs8/w2b7_HF_sN` for N = 1..4.
  3. Run `setsid nohup tools/w/queue.sh 4 runs8/w2b7_HF_s* >> runs8/queue.log 2>&1 &`. Each run continues from
     its ck.bin.

## After the AR10 kill: the fidelity assays (AR10-x1 to x3, 2026-12-01 22:08–23:00 UTC)

Protocols, verdicts and readings are in docs/ARTIFACTS.md (AR10-x1, x2, x3). Results are in docs/results/ar10/x1/.

- **The assay.** `-tk_evo 3` (v43 and later, tournaments only): every newborn draws its fidelity at random and
  expresses it. Offspring are counted by fidelity, and since fidelity is randomised, the comparison is causal.
  - `tools/w/ar10x1.sh BIN RUN EPOCH` runs 64 held-out arenas. Set `X="-art_pay 600"` to change the world at test
    time and `TICKS=6000` for longer games.
  - `tools/w/ar10x1_stats.py FILE...` computes s with its bootstrap interval.
  - `tools/w/ar10x3.sh` and `tools/w/ar10x3_stats.py` (v44) add counts by fidelity: actions, deaths, lifespan, and
    artifact tokens and openings by age.
- **x1 (mixed).** The gradient on fidelity is small (|s| ≤ 0.1), and its sign depends on the champion.
- **x2 (no lever).** Raising the energy per opening turns the gradient against fidelity in every champion.
- **x3 (descriptive).** High-fidelity newborns know more, but reproduce 3–10% less often and eat 5–9% more, in 8 of 8
  seed × payoff conditions. The cost is in births per tick, not lifespan.
- **x4 (split confirmed, 3 of 3).** `-tk_split 1` puts the drawn fidelity on the symbol head only (knowledge of the
  law); `-tk_split 2` puts it on the action synapses only (learned habits).
  - Copying more knowledge costs nothing: s is −0.01 to +0.07.
  - Copying more of the habits costs offspring (s down to −0.13) and carries the whole shift from reproducing to
    eating.
  - Cause, as far as tested: the learner's reward is its own energy, and reproduction is not plastic and spends
    energy.
- **x5 (not supported).** A learner whose reward counts a birth's energy as kept (`-life_repro 1`, test time) loses
  the habits' pull away from reproducing, but the cost of copied habits remains.
- **x6 (stale habits supported, 4 of 4).** Copied habits raise the futile share of eats by 3–6% and of all actions by
  3–7%. A newborn acts on its parent's contingencies.
- **x7 (unclear).** In the six AR8c culture champions the stale-habit signature is the same in 6 of 6, but at their
  trained payoff its cost in offspring is small and inconsistent (s for habits −0.03 to +0.08).
- **AR11 (running since 23:22 UTC on 12-01, runs8/w2b8_HF2_s1..4, v47, `-tk_evo 4`).** Separate heritable fidelities
  for habits (H, log column 15) and the law (K, column 19), with the marker B (column 16).
  - Verdict: `tools/w/ar11_verdict.sh 1000`, then 2000.
  - To resume, restore the runs from run-data, then
    `setsid nohup tools/w/queue.sh 4 runs8/w2b8_HF2_s* >> runs8/queue.log 2>&1 &`.
  - The binary is runs8/oee_w_v47 (run-data data/runs8/_bin), or a build of commit 8bc420f.
- **Binaries:** runs8/oee_w_v43 (assay), v44 (probe counters) and v45 (`-tk_split`). Each prints the same as its
  predecessor for every existing mode (checked byte for byte). They are in runs8/_bin with their .commit files, uploaded
  at the end of the session.

## Paused work that can be resumed

- **runs3:** Geb L80 scale runs, paused at checkpoints (CLAUDE.md, Long runs).
- **runs6:** Geb L4 scale runs l4L*, paused 2026-11-25 at 1.60–1.96M steps. Uncomment them in runs6/runs.txt and
  restart the supervisor.
- **runs8 W3 runs and w4l0_*:** paused or abandoned; see docs/ARTIFACTS.md and docs/WORLD.md.

## Builds and hardware

- Release build: `cmake --build build/rel --target oee_w` (OEE_NATIVE=ON, -march=native for the integer cores).
- The AMX int8 GEMM is checked at run time and falls back without AMX.
- The cores are integer-only, so results are exact. Bit-identity across CPUs is expected but was not tested.
- The container had AVX-512 and AMX (amx_int8, amx_tile).
- Binaries vNN were built from the commits named in each run's cmd.txt comment. v39–v41 are analysis builds that
  print the same as v36 for existing modes; v42 adds AR10 and is byte-identical to v41 otherwise (checked).
- data/enwik8 (a public dataset used once for an engine benchmark) is not archived. It is human data and was never
  a training signal.

## Operating notes

- Keep a harness Monitor armed while anything runs (CLAUDE.md). The status loop is in this session's notes; it has
  a disk guard that stops simulations below 800 MB free.
- `tools/w/queue.sh N RUNDIR…` starts runs N at a time and resumes from checkpoints.
- `tools/w/boost.sh RUNDIR N` restarts a running run with N threads after checking bit-exactness on scratch copies.
- Scorers run at lower priority than simulations (nice 10–15).

## Next (from the report)

1. AR10 verdicts at epochs 1,000 and 2,000.
2. If fidelity evolves:
   - make the learning rates heritable too;
   - select where lineages also live apart (islands);
   - vary the era length (Le 2026: only environmental change makes plasticity pay);
   - let the law grow (Winters and Charbonneau 2025).
3. Then carry the learner and the channel into the machine economy (W3/W4), where knowledge is about building.

## State at the handoff

- **AR10** (runs8/w2b7_HF_s1..4) was killed at epoch 1,000 and run on descriptively.
  - It was stopped at checkpoints at 23:22 UTC, at epochs 1,550, 1,430, 1,770 and 1,370, to free the cores for AR11.
  - Each run folder holds a PAUSED file. Delete it to resume.
  - The final state is on run-data (data/runs8/w2b7_HF_s1..4, tip 45d6155, checked by name).
  - The epoch-1,000 snapshots are there as well (data/runs8/w2b7_HF_s*_snap1).
- **Binaries v1–v47** are on run-data (data/runs8/_bin), each with its .commit file.
  - v43–v46 are the assay builds and v47 the AR11 build.
  - Each prints the same as v42 for every existing mode (checked).
- **AR10-x1 to x7** are done. The results are in docs/results/ar10/x1/ and the verdicts in docs/ARTIFACTS.md.
- **AR11** (runs8/w2b8_HF2_s1..4) passed at epoch 1,000 (02:18 UTC on 12-02).
  - The law's fidelity minus the marker (ΔK) was +1.85, −3.07 and +1.61; 2 of 3 is a pass.
  - Habit fidelity fell below the marker in 3 of 3 (ΔH −0.77, −2.08, −1.99).
  - A container restart at 01:36 cost nothing: the runs resumed bit-exactly at 01:37.
  - The runs were stopped at checkpoints at epochs 1,150, 1,010, 1,010 and 840. There is no PAUSED file, so the
    queue resumes them.
  - All four are on run-data (data/runs8/w2b8_HF2_s1..4).
  - Next: restore them and resume to epoch 2,000 (`tools/w/ar11_verdict.sh 2000`, the same rule) as the
    replication, then run more seeds.
