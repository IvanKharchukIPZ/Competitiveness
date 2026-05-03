#include <list>
#include <future>

using namespace std;

void task4() {
    list<int> data = {1, 2, 3, 4, 5};
    list<future<int>> futures;
    
    for (int x : data) {
        futures.push_back(async(launch::async, [x]() { return x * x; }));
    }
    
    list<int> results;
    for (auto& f : futures) {
        results.push_back(f.get());
    }
}