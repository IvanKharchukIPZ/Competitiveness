#include <list>
#include <functional>
#include <any>

using namespace std;

any pipeline(any data, const list<function<any(any)>>& steps) {
    for (const auto& step : steps) {
        data = step(data);
    }
    return data;
}