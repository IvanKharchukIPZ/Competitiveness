#include <iostream>
#include <thread>

using namespace std;

int counter = 0;

void increment() {
    for (int i = 0; i < 100000; ++i) {
        counter += 1;
    }
}

void task1() {
    thread t1(increment);
    thread t2(increment);
    
    t1.join();
    t2.join();
    
    cout << counter << "\n";
}