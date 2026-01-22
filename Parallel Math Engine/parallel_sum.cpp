#include <iostream>
#include <thread>
#include <future>
#include <vector>
#include <numeric>
#include <stdexcept>

void compute_sum(
    long long start,
    long long end,
    std::promise<long long> prom)
{
    try{
        if( start > end )
            throw std::invalid_argument("Invalid range");

        long long sum = 0;
        for( long long i = start; i <= end; i++ ) 
            sum += i;
        
        prom.set_value(sum);
    } 
    catch(...) {
        prom.set_exception(std::current_exception());
    }
}

int main() 
{
    const int num_threads = 4;
    const long long N = 1'000'000;

    std::vector<std::thread> threads;
    std::vector<std::future<long long>> futures;

    long long chunk = N / num_threads;

    for( int i = 0; i < num_threads; i++ ) {
        long long start = i * chunk + 1;
        long long end = (i == num_threads - 1) ? N : (i+1) * chunk;

        std::promise<long long> prom;
        futures.push_back(prom.get_future()); // This returns a future object

        threads.emplace_back(
            compute_sum,
            start,
            end,
            std::move(prom)
        );
    }

    long long total_sum = 0;

    try {
        for( auto& fut : futures )
            total_sum += fut.get();
    }
    catch(const std::exception& e) {
        std::cerr << "Computation failed: " << e.what() << "\n";
    }

    for( auto& t: threads )
        t.join();
    
    std::cout << "Total sum = " << total_sum << '\n';

}