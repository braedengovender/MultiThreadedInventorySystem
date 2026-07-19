#ifndef ORDERQUEUE_H_INCLUDED
#define ORDERQUEUE_H_INCLUDED

#include "Order.h"
#include <queue>
#include <mutex>
#include <condition_variable>

class OrderQueue{
private:
    std::condition_variable cv;
    std::queue<std::unique_ptr<Order>> orders;
    std::mutex m; //Used to lock the OrderQueue for other threads thus preventing races.
public:
    //Functions for adding and removing from "orders"
    std::unique_ptr<Order> pop();
    void push(std::unique_ptr<Order> order);
};

#endif // ORDERQUEUE_H_INCLUDED
