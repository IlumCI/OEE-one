cd /home/user/OEE-one
for x in runs8/w1b_hist_s1:2000 runs8/w1_hist_s1:5000 runs8/w2_sig_s1:3000 runs8/w3a_s1:2000 runs8/w4i_s1:1000 runs8/w4j_s1:1000 runs8/w4j_s2:1000 runs8/w4j_s3:1000;do r=${x%%:*};e=${x#*:};W=$(tools/w/wflags.sh $r);g=$r/archive/egg_$e.bin
  for ab in sharp greedy;do ./build/rel/oee_w -tourney $g $g -seeds 16 -threads 1 -ablate $ab $W|awk -v r=$(basename $r) -v e=$e -v ab=$ab '/^mean_lshareA/{print r,e,ab,$2,$4,$6,$8}';done;done
