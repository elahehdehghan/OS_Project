#include <iostream>
#include <pthread.h>

using namespace std;

double Total_Revenue = 0;

struct ThreadData
{
    int K;
};

// تابعی که هر ترد رو اجرا می‌کند
void *upload(void *arg)
{
    ThreadData *data = (ThreadData *)arg;

    for (int i = 0; i < data->K; i++)
        Total_Revenue += 100;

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

    // آرایه تردها
    pthread_t *threads = new pthread_t[N];

    // اطلاعات مشترک تردها
    ThreadData data;
    data.K = K;

    // ایجاد تردها
    for (int i = 0; i < N; i++)
        pthread_create(&threads[i], nullptr, upload, &data);

    // منتظر ماندن برای اتمام تمام تردها
    for (int i = 0; i < N; i++)
        pthread_join(threads[i], nullptr);

    // درآمد مورد انتظار
    double expected = N * K * 100;

    cout << "\nExpected Revenue: " << expected << endl;
    cout << "Actual Revenue: " << Total_Revenue << endl;
    delete[] threads;
    return 0;
}