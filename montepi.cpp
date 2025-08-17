#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <random>

double estimatePiMonteCarlo(int num_tosses) {
    std::mt19937 gen(static_cast<unsigned int>(time(nullptr)));
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    
    int points_inside = 0;
    
    for (int i = 0; i < num_tosses; i++) {
        double x = dist(gen);
        double y = dist(gen);
        
        if (x*x + y*y <= 1.0) {
            points_inside++;
        }
    }
    
    return 4.0 * static_cast<double>(points_inside) / num_tosses;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <num_tosses>" << std::endl;
        std::cerr << "Example: " << argv[0] << " 1000000" << std::endl;
        return 1;
    }
    
    int num_tosses = std::atoi(argv[1]);
    if (num_tosses <= 0) {
        std::cerr << "Error: num_tosses must be positive" << std::endl;
        return 1;
    }
    
    std::cout << "Single-threaded Monte Carlo Pi Estimation" << std::endl;
    std::cout << "Total tosses: " << num_tosses << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    clock_t cpu_start = clock();
    time_t wall_start = time(nullptr);
    
    double estimated_pi = estimatePiMonteCarlo(num_tosses);
    
    clock_t cpu_end = clock();
    time_t wall_end = time(nullptr);
    
    double cpu_time = static_cast<double>(cpu_end - cpu_start) / CLOCKS_PER_SEC;
    double wall_time = difftime(wall_end, wall_start);
    
    double actual_pi = M_PI;
    double error = std::abs(estimated_pi - actual_pi);
    double relative_error = (error / actual_pi) * 100.0;
    
    std::cout << std::fixed << std::setprecision(10);
    std::cout << "Estimated π: " << estimated_pi << std::endl;
    std::cout << "Actual π:    " << actual_pi << std::endl;
    std::cout << "Absolute Error: " << error << std::endl;
    std::cout << "Relative Error: " << relative_error << "%" << std::endl;
    std::cout << "CPU Time: " << cpu_time << " seconds" << std::endl;
    std::cout << "Wall Time: " << wall_time << " seconds" << std::endl;
    
    return 0;
} 