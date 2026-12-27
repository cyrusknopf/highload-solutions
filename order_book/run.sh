#!/usr/bin/bash

if [ "$1" == "-c" ]; then
  g++ -march=native --std=c++23 -O3 -g generator.cpp -o generator
  g++ -march=native --std=c++23 -O3 -g solution.cpp -o solution
fi

SEED=333
if [ "$2" ]; then
  SEED=$2
fi
echo "seed=$SEED"

./generator "$SEED" 1> /dev/shm/ob_input 2> /dev/shm/ob_ans
time ./solution < /dev/shm/ob_input 1> /dev/shm/ob_reply
diff /dev/shm/ob_reply /dev/shm/ob_ans | delta -s
