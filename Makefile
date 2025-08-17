CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
PTHREAD_FLAGS = -pthread

# Targets
all: taylorpi carlopi montepi

taylorpi: taylorpi.cpp
	$(CXX) $(CXXFLAGS) -o taylorpi taylorpi.cpp -lm

carlopi: carlopi.cpp
	$(CXX) $(CXXFLAGS) $(PTHREAD_FLAGS) -o carlopi carlopi.cpp -lm

montepi: montepi.cpp
	$(CXX) $(CXXFLAGS) -o montepi montepi.cpp -lm

# Performance testing
test: all
	@echo "=== Performance Testing ==="
	@echo "Testing Taylor Series (1M iterations):"
	./taylorpi 1000000
	@echo
	@echo "Testing Single-threaded Monte Carlo (1M tosses):"
	./montepi 1000000
	@echo
	@echo "Testing Multi-threaded Monte Carlo (4 threads, 1M tosses):"
	./carlopi 4 1000000

# Scalability testing
scalability: all
	@echo "=== Scalability Testing ==="
	@echo "Testing different thread counts with 1M tosses:"
	@for threads in 1 2 4 8; do \
		echo "Threads: $$threads"; \
		./carlopi $$threads 1000000; \
		echo; \
	done

# Clean up
clean:
	rm -f taylorpi carlopi montepi

.PHONY: all test scalability clean 