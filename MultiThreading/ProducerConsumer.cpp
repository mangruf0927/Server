#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>

using namespace std;

const int MAX_SIZE = 5;

queue<int> tasks;
mutex mtx;

condition_variable notFull;
condition_variable notEmpty;

int createdTask = 0;
int completedTask = 0;
bool isFinish = false;

void Producer(int num, int cnt)
{
    for (int i = num; i < num + cnt; i++)
    {
        unique_lock<mutex> lock(mtx);

        notFull.wait(lock, [&]()
                     { return MAX_SIZE > tasks.size(); });

        tasks.push(i);
        createdTask++;

        lock.unlock();
        notEmpty.notify_one();
    }
}

void Consumer()
{
    while (true)
    {
        unique_lock<mutex> lock(mtx);

        notEmpty.wait(lock, [&]()
                      { return !tasks.empty() || isFinish; });

        if (tasks.empty() && isFinish)
            break;

        int task = tasks.front();
        tasks.pop();

        cout << task << " 처리 완료 !\n";

        completedTask++;

        lock.unlock();
        notFull.notify_one();
    }
}

int main()
{
    thread producer1(Producer, 1, 10);
    thread producer2(Producer, 11, 10);
    thread consumer1(Consumer);
    thread consumer2(Consumer);

    producer1.join();
    producer2.join();

    mtx.lock();
    isFinish = true;
    mtx.unlock();

    notEmpty.notify_all();

    consumer1.join();
    consumer2.join();

    cout << "생성한 작업 수: " << createdTask << ", 처리한 작업 수: " << completedTask << endl;

    return 0;
}
