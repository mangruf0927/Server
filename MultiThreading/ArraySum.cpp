#include <iostream>
#include <thread>
#include <vector>
#include <functional>
#include <chrono>

using namespace std;

long long SingleThread(const vector<int> &arr)
{
    long long sum = 0;
    for (int n : arr)
    {
        sum += n;
    }
    return sum;
}

void Sum(int start, int interval, long long &result, const vector<int> &arr)
{
    result = 0;
    for (int i = start; i < start + interval && i < arr.size(); i++)
    {
        result += arr[i];
    }
}

long long MultiThread(const vector<int> &arr, int threadCount)
{
    long long sum = 0;
    int interval = (arr.size() + threadCount - 1) / threadCount;

    vector<thread> threads;
    vector<long long> results(threadCount, 0);

    for (int i = 0; i < threadCount; i++)
    {
        threads.emplace_back(Sum, i * interval, interval, ref(results[i]), cref(arr));
    }

    for (auto &t : threads)
    {
        t.join();
    }

    for (long long res : results)
    {
        sum += res;
    }

    return sum;
}

int main()
{
    vector<int> arraySizes = {1000, 100000, 10000000};
    vector<int> threadCounts = {2, 4, 8, 16, 32, 64, 128, 256};

    for (int size : arraySizes)
    {
        vector<int> arr(size, 1);
        cout << "=== 배열 크기: " << size << " ===\n";

        auto start = chrono::steady_clock::now();
        long long single = SingleThread(arr);
        auto end = chrono::steady_clock::now();

        cout << "싱글스레드 합계: " << single << "\n";
        cout << "실행 시간: " << chrono::duration_cast<chrono::microseconds>(end - start).count() << " μs\n";

        for (int count : threadCounts)
        {
            auto start = chrono::steady_clock::now();
            long long multi = MultiThread(arr, count);
            auto end = chrono::steady_clock::now();

            cout << "스레드 개수: " << count << "\n";
            cout << "멀티스레드 합계: " << multi << "\n";
            cout << "실행 시간: " << chrono::duration_cast<chrono::microseconds>(end - start).count() << " μs\n";
        }
    }

    return 0;
}
