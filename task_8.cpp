#include <list>
#include <future>
#include <numeric>
#include <algorithm>
#include <iterator>

using namespace std;

void task8() {
    list<int> data;
    for (int i = 0; i < 100; ++i) {
        data.push_back(i);
    }
    
    list<future<int>> futures;
    for (int x : data) {
        futures.push_back(async(launch::async, [x]() { return x * x; }));
    }
    
    list<int> mapped;
    for (auto& f : futures) {
        mapped.push_back(f.get());
    }
    
    list<int> filtered;
    copy_if(mapped.begin(), mapped.end(), back_inserter(filtered), [](int x) { return x > 100; });
    
    int total_sum = accumulate(filtered.begin(), filtered.end(), 0);
}