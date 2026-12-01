cd /home/user/OEE-one
for s in 1 2 3;do r=runs8/w1b_hist_s$s;W=$(tools/w/wflags.sh $r);for e in 1000 1250 1500 1750 2000;do g=$r/archive/egg_$e.bin
  for ab in gate_all gate_eat;do ./build/rel/oee_w -tourney $g $g -seeds 16 -threads 1 -ablate $ab $W|awk -v s=$s -v e=$e -v ab=$ab '/^mean_lshareA/{print s,e,ab,$2,$4,$6,$8}';done;done;done
