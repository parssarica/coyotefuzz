#!/bin/sh

seed=`cat /tmp/seed.txt`
let "seed=seed+1"
while true; do
  echo -n "Seed: "
  echo $seed | tee /tmp/seed.txt
  ./coyotefuzz -s "12312312312,12312231,312132321;2131231" -o /tmp/input.txt --seed $seed -t 2
  ./coyotefuzz -f /tmp/input.txt -o /tmp/output.txt --seed $seed -t 2
  let "seed=seed+1"
done
