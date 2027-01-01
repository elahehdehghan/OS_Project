#include "Account.h"

Account::Account(int id, double initial_balance)
{
    account_id = id;
    balance = initial_balance;
    pthread_mutex_init(&lock, nullptr);
}

Account::~Account()
{
    pthread_mutex_destroy(&lock);
}