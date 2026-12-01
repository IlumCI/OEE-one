# Final report checklist (trigger 00:30 UTC, done by 02:30 UTC)

Doc: https://claude.ai/artifact/4SXPqX34Zn7oy358S4m36H (body node 17703722-18ad, tab file 41fa8da2-815a, session
prefix mys642r3c8j, rev 41 at 19:55). Chart widgets: era 51576b65-c214, fidelity c0a0d923-8422.

Already done before the trigger:
- AR8c six seeds, replication confirmed; founders (AR8c-x 9); diagnostics x5-7 at six seeds; both charts at six seeds.
- AR8 (b) extension verdict (LT fails; LT3 beats L alone 3 of 6); lead sentence corrected.
- Next section with literature; AR10 started 18:27 (protocol 1e8cd74).
- Reproduce section points to HANDOFF.md and run-data.
- Everything archived to run-data (tip 5c11eaa) except the AR10 runs.

At the trigger:
1. AR10: tools/w/ar10_verdict.sh 1000 (and 2000 if reached); record verdict in docs/ARTIFACTS.md; add an AR10 section
   to the doc (verdict + A vs B trajectories; a chart if time allows).
2. Snapshot AR10 runs to run-data: copy runs8/w2b7_HF_sN to runs8/w2b7_HF_sN_eXXXX, archive with
   KEEP=1 ANY=1 nice -n 10 tools/storage/archive_runs.sh <tmp> 200 <copies>; then delete the copies.
3. Byline date chip -> 2026-12-02; status table -> final.
4. Export the doc to docs/REPORT_2026-12-02.md (mcp__Claude_Docs__export, markdown); screenshot both chart widgets
   and copy the PNGs from the tool-results folder to docs/report/; link them in the markdown.
5. docs/HANDOFF.md: fill "State at the handoff" (AR10 epochs, Δ, snapshot path, what is still running).
6. Commit and push; reply to the owner with a few lines and the link.

Update 2026-12-01 23:50 UTC (after AR10-x1..x7 and the start of AR11):
- Done before the trigger: AR10 snapshot + final state + binaries v1-v47 on run-data (tip 45d6155); PNGs in
  docs/report/ (ar8c_era, ar8c_fidelity, ar10_alleles, ar10x_forest, ar10x4_split); export pipeline
  docs/notes/session_2026-12-01/report_export.py (reads the last export's base64 from the session transcript).
- At the trigger: date chip 2026-12-02; status table from scratch/status_table.md (AR11 row filled); export ->
  docs/REPORT_2026-12-02.md; commit.
- At ~01:50: stop AR11 at checkpoints (no PAUSED file: the next session resumes it), upload runs8/w2b8_HF2_s1..4 with
  KEEP=1 ANY=1, check names on run-data, AR11 interim chart (charts/ar11_chart.py), HANDOFF AR11_STATE, re-export,
  commit, reply to the owner with the link.
