#include <future>
#include <chrono>

using namespace std;

long long heavy_task(long long x) {
    long long total = 0;
    for (long long i = 0; i < 10000000; ++i) {
        total += i * x;
    }
    return total;
}

void task7() {
    heavy_task(1);
    heavy_task(2);
    
    auto f1 = async(launch::async, heavy_task, 1);
    auto f2 = async(launch::async, heavy_task, 2);
    f1.get();
    f2.get();
}