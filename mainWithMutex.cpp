#include <iostream>
#include <pthread.h>

using namespace std;

double Total_Revenue = 0;
pthread_mutex_t revenue_lock;

struct ThreadData
{
    int K;
};

void *upload(void *arg)
{
    ThreadData *data = (ThreadData *)arg;

    for (int i = 0; i < data->K; i++)
    {
        pthread_mutex_lock(&revenue_lock);
        Total_Revenue += 100;
        pthread_mutex_unlock(&revenue_lock);
    }

    return nullptr;
}

int main()
{
    int N, K;

    cout << "Enter number of threads (N): ";
    cin >> N;
    cout << "Enter number of uploads per thread (K): ";
    cin >> K;

    if (N <= 0 || K < 0)
    {
        cout << "Invalid input!" << endl;
        return 1;
    }

    // مقداردهی اولیه Mutex
    pthread_mutex_init(&revenue_lock, nullptr);
    pthread_t *threads = new pthread_t[N];
    ThreadData data;
    data.K = K;

    for (int i = 0; i < N; i++)
        pthread_create(&threads[i], nullptr, upload, &data);

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], nullptr);

    double expected = N * K * 100;

    cout << "\nExpected Revenue: " << expected << endl;
    cout << "Actual Revenue: " << Total_Revenue << endl;
    // آزادسازی منابع
    pthread_mutex_destroy(&revenue_lock);
    delete[] threads;
    return 0;
}