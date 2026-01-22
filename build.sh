#!/usr/bin/env bash
set -e

gcc -Wall -Wextra -Werror simulator.cpp -o simulator -lraylib -lm -lpthread -ldl -lrt -lX11


# ./simulator