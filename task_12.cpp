#include <list>
#include <future>
#include <chrono>
#include <thread>

using namespace std;

int fetch_data(int x) {
    this_thread::sleep_for(chrono::seconds(1));
    return x;
}

void task12() {
    list<int> seq_results;
    for (int i = 0; i < 10; ++i) {
        seq_results.push_back(fetch_data(i));
    }
    
    list<future<int>> futures;
    for (int i = 0; i < 10; ++i) {
        futures.push_back(async(launch::async, fetch_data, i));
    }
    
    list<int> par_results;
    for (auto& f : futures) {
        par_results.push_back(f.get());
    }
}