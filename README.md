# University — WORKER class (C++17)

## Description
The program implements the WORKER class to store data about employees of the Synergy University.  
The functionality fully corresponds to case task No. 3 + all improvements:
- Dynamic vector
- Full input validation
- Dynamic calculation of length of service using chrono
- Saving/loading to workers.txt
- Two sorts (full name + length of service)
- Execution time measurement
- Separate class module

## Project Files
- worker.h
- worker.cpp
- main.cpp
- workers.txt (created automatically)

## Building and Running
```bash
g++ -std=c++17 main.cpp worker.cpp -o synergy_worker
./synergy_worker
