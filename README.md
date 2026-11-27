# Ardupilot NMEA GPS Parsing fuzzer

Fuzzer harness and build script for
[ardupilot](<https://github.com/ArduPilot/ardupilot/tree/master>)'s
NMEA GPS parser.

Repo assumes a valid AFL++ installation,
specifically `afl-clang-fast`, `afl-clang-fast++`,
and `afl-fuzz`.
More documentation
[here](<https://aflplus.plus/docs/install/>).

Repo also assumes the machine this fuzzing campaign
is deployed on can either receive precompiled files
(via something like NFS) or compile
the ardupilot project.
More documentation
[here](<https://ardupilot.org/dev/docs/building-setup-linux.html#building-setup-linux>).

