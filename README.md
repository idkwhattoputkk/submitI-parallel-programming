# Pi Estimation with Pthreads

Three different ways to estimate pi using single and multi-threaded approaches.

## Programs

- **taylorpi**: Taylor series method (single-threaded)
- **montepi**: Monte Carlo method (single-threaded) 
- **carlopi**: Monte Carlo method (multi-threaded with pthreads)

## Build

```bash
make all
```

## Run

```bash
# Taylor series with 1M iterations
./taylorpi 1000000

# Single-threaded Monte Carlo with 1M tosses
./montepi 1000000

# Multi-threaded Monte Carlo with 4 threads, 1M tosses
./carlopi 4 1000000
```

## Test Performance

```bash
make test
make scalability
./performance_analysis.sh
```

## Notes

- Uses C++11 and pthreads
- Compiles with g++ on Linux/macOS
- Monte Carlo generates random points in [-1,1]² and counts those inside unit circle
- Taylor series uses alternating signs: 1 - 1/3 + 1/5 - 1/7 + ... 
