#include <list>
#include <future>
#include <functional>
#include <chrono>

using namespace std;

template <typename T, typename R>
list<R> parallel_map(function<R(T)> func, const list<T>& data) {
    list<future<R>> futures;
    for (const T& item : data) {
        futures.push_back(async(launch::async, func, item));
    }
    list<R> results;
    for (auto& f : futures) {
        results.push_back(f.get());
    }
    return results;
}

void task6() {
    list<int> data;
    for (int i = 0; i < 100000; ++i) {
        data.push_back(i);
    }
    
    auto start1 = chrono::high_resolution_clock::now();
    list<int> res1;
    for (int x : data) {
        res1.push_back(x * 2);
    }
    auto end1 = chrono::high_resolution_clock::now();
    
    auto start2 = chrono::high_resolution_clock::now();
    list<int> res2 = parallel_map<int, int>([](int x) { return x * 2; }, data);
    auto end2 = chrono::high_resolution_clock::now();
}