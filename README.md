# Logs: SSH log analyzer in C

Program that reads an SSH authentication log, counts failed logins per IP
and flags IPs that may be doing brute force.

## Features
- Filters `Failed password` lines from a log file
- Extracts the source IP of each attempt
- Counts failures per IP using a dynamic array that grows with `realloc`
- Sorts the ranking (most failures first) with `qsort`
- Flags IPs with `MAX_FAILS` or more failures
- Warns when a line is longer than the read buffer

## Build and run
```bash
make
./Logs sample.log
```

Build with AddressSanitizer to check for memory errors:
```bash
make asan
```

## Example output
```
Total de falhas: 11

=== Falhas por IP ===
192.168.1.50     3 <-- POSSÍVEL BRUTE FORCE
203.0.113.7      2
10.0.0.1         1
```

## Known limitations
- IPv4 only (the IP buffer holds 15 characters)
- Expects the OpenSSH `Failed password for ... from <ip>` format
- Lines longer than 1023 characters are reported as truncated,
  but the remainder is still read as a new line
- Threshold (`MAX_FAILS`) is fixed at compile time

## What I learned
Nesse projeto pequeno eu aprendi: buffer overflow e fgets, vetor dinâmico, free, etc.

## Next steps
- Receive the threshold as a command-line argument
- Discard the rest of truncated lines
- Test with a real `auth.log`
