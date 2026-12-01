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
