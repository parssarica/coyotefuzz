#!/bin/sh

seed=`date +%s`
while true; do
  echo -n "Seed: "
  echo $seed
  ./coyotefuzz -s "12312312312,12312231,312132321;2131231" -o /tmp/input.txt --seed $seed
  ./coyotefuzz -f /tmp/input.txt -o /tmp/output.txt --seed $seed
  let "seed=seed+1"
done
