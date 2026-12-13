# Firewall-Rule-Checker

Simple C console tool that matches source IP, port, and protocol against basic firewall rules to decide whether to allow (`ALLOW`) or drop (`DROP`) network traffic.

## Features
- Evaluates incoming packet parameters (source IP, destination port, protocol)
- Checks rules in order and applies a default `DROP` policy if no rule matches
- Uses standard C libraries with a clean, beginner-friendly structure

## Build & Run
```bash
gcc -Wall -Wextra firewall_checker.c -o firewall_checker
./firewall_checker
