#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <pthread.h>
#include <random>

struct ThreadData {
    int thread_id;
    int num_tosses;
    int points_inside;
    unsigned int seed;
};

void* monteCarloThread(void* arg) {
    ThreadData* data = static_cast<ThreadData*>(arg);
    
    std::mt19937 gen(data->seed);
    std::uniform_real_distribution<double> dist(-1.0, 1.0);
    
    int local_inside = 0;
    
    for (int i = 0; i < data->num_tosses; i++) {
        double x = dist(gen);
        double y = dist(gen);
        
        if (x*x + y*y <= 1.0) {
            local_inside++;
        }
    }
    
    data->points_inside = local_inside;
    return nullptr;
}

double estimatePiMonteCarlo(int num_threads, int total_tosses) {
    pthread_t* threads = new pthread_t[num_threads];
    ThreadData* thread_data = new ThreadData[num_threads];
    
    int tosses_per_thread = total_tosses / num_threads;
    int remaining_tosses = total_tosses % num_threads;
    
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_tosses = tosses_per_thread + (i < remaining_tosses ? 1 : 0);
        thread_data[i].points_inside = 0;
        thread_data[i].seed = static_cast<unsigned int>(time(nullptr)) + i * 1000;
        
        if (pthread_create(&threads[i], nullptr, monteCarloThread, &thread_data[i]) != 0) {
            std::cerr << "Error creating thread " << i << std::endl;
            delete[] threads;
            delete[] thread_data;
            return -1.0;
        }
    }
    
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], nullptr);
    }
    
    int total_inside = 0;
    for (int i = 0; i < num_threads; i++) {
        total_inside += thread_data[i].points_inside;
    }
    
    delete[] threads;
    delete[] thread_data;
    
    return 4.0 * static_cast<double>(total_inside) / total_tosses;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <num_threads> <num_tosses>" << std::endl;
        std::cerr << "Example: " << argv[0] << " 4 1000000" << std::endl;
        return 1;
    }
    
    int num_threads = std::atoi(argv[1]);
    int num_tosses = std::atoi(argv[2]);
    
    if (num_threads <= 0 || num_tosses <= 0) {
        std::cerr << "Error: num_threads and num_tosses must be positive" << std::endl;
        return 1;
    }
    
    std::cout << "Multi-threaded Monte Carlo Pi Estimation" << std::endl;
    std::cout << "Threads: " << num_threads << std::endl;
    std::cout << "Total tosses: " << num_tosses << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    clock_t cpu_start = clock();
    time_t wall_start = time(nullptr);
    
    double estimated_pi = estimatePiMonteCarlo(num_threads, num_tosses);
    
    if (estimated_pi < 0) {
        std::cerr << "Error in Monte Carlo estimation" << std::endl;
        return 1;
    }
    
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