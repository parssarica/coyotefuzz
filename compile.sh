#!/bin/sh

gcc -o coyotefuzz coyotefuzz.c mutations.c utils.c sds.c tcp.c -ggdb3 -Wall -Wextra -pedantic -O2
#gcc -o coyotefuzz coyotefuzz.c mutations.c utils.c sds.c tcp.c -ggdb3 -O0 -DFORTIFY_SOURCE=3 -fsanitize=address -fstack-protector -Wall -Wextra -pedantic
