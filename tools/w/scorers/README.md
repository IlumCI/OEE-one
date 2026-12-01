# AR8, AR8c and AR9 scorers

These are copies of the runs8 scorer scripts used for the AR8, AR8c and AR9 verdicts (docs/ARTIFACTS.md).
- Each waits until its runs reach the scored epoch, then writes docs/results/ar8, ar8c or ar9.
- They expect the run folders under runs8/ and the binaries runs8/oee_w_v36 (training; commit 4fd857b) and
  v39/v40/v41 (analysis; commits e34c0ff, 152a170, f75f57c).
- Run commands for every run are in docs/results/ar8/cmds/.
