#include <list>
#include <future>
#include <functional>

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