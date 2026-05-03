#include <list>
#include <algorithm>
#include <iterator>

using namespace std;

int increment(int x) {
    return x + 1;
}

void task3() {
    list<int> data = {1, 2, 3, 4, 5};
    list<int> result;
    
    transform(data.begin(), data.end(), back_inserter(result), increment);
}