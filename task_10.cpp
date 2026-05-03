#include <list>
#include <future>
#include <string>
#include <stdexcept>

using namespace std;

struct Result {
    bool is_ok;
    int value;
    string error;
};

int risky(int x) {
    if (x == 0) {
        throw invalid_argument("ValueError");
    }
    return 10 / x;
}

list<Result> safe_parallel_map(const list<int>& data) {
    list<future<Result>> futures;
    
    for (int x : data) {
        futures.push_back(async(launch::async, [x]() -> Result {
            try {
                return {true, risky(x), ""};
            } catch (const exception& e) {
                return {false, 0, e.what()};
            }
        }));
    }
    
    list<Result> results;
    for (auto& f : futures) {
        results.push_back(f.get());
    }
    
    return results;
}