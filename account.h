#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <pthread.h>

class Account
{
public:
    int account_id;
    double balance;
    pthread_mutex_t lock;

    Account(int id, double initial_balance);
    ~Account();
};

#endif