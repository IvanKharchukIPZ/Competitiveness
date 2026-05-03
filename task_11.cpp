#include <list>
#include <future>
#include <numeric>

using namespace std;

void task11() {
    list<long long> transactions;
    for (long long i = 0; i < 1000000; ++i) {
        transactions.push_back(i);
    }
    
    list<future<long long>> futures;
    for (long long tx : transactions) {
        if (tx % 2 == 0) {
            futures.push_back(async(launch::async, [tx]() { return tx * 10; }));
        }
    }
    
    long long total_sum = 0;
    for (auto& f : futures) {
        total_sum += f.get();
    }
}