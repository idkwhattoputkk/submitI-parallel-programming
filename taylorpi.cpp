#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>

double estimatePiTaylor(int upper_bound) {
    double sum = 0.0;
    int sign = 1;
    
    for (int n = 0; n <= upper_bound; n++) {
        double denominator = 2 * n + 1;
        sum += sign / denominator;
        sign = -sign;
    }
    
    return 4.0 * sum;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <upper_bound>" << std::endl;
        std::cerr << "Example: " << argv[0] << " 1000000" << std::endl;
        return 1;
    }
    
    int upper_bound = std::atoi(argv[1]);
    if (upper_bound < 0) {
        std::cerr << "Error: upper_bound must be non-negative" << std::endl;
        return 1;
    }
    
    std::cout << "Taylor Series Pi Estimation" << std::endl;
    std::cout << "Upper bound: " << upper_bound << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    clock_t cpu_start = clock();
    time_t wall_start = time(nullptr);
    
    double estimated_pi = estimatePiTaylor(upper_bound);
    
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