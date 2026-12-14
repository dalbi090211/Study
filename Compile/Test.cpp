#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>

using namespace std;

counting_semaphore<3> mtx(3);

int num = 0;

void threadFunction(string threadName) {
    mtx.acquire();
    for(int i = 0; i < 10; i++){
        cout << threadName << " : " << num << endl;
        num++;
    }
    mtx.release();
}

int main() {
    thread t1, t2;

    t1 = thread(threadFunction, "Thread 1");
    t2 = thread(threadFunction, "Thread 2");

    t1.join();
    t2.join();
}