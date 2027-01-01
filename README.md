# SandyDB

Designing and building a persistent key-value store library in C++.

Current limitations:

- If there are corrupted bits in the middle of the log, everything after it will be truncated because of the way DB starts up
