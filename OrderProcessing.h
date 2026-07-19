#ifndef ORDERPROCESSING_H_INCLUDED
#define ORDERPROCESSING_H_INCLUDED

#include "OrderQueue.h"
#include "Order.h"

#include <mutex>

class InventoryManager;//replace with include once IM is implemented

class OrderProcessing{
private:
    std::mutex counterMutex;
    InventoryManager* im;
    OrderQueue* q;
    bool running; // shutdown condition
    std::mutex runningMutex; // protects 'running'

    int totalOrdersToGenerate, ordersGenerated, nextOrderID;
    bool hasOrdersLeft();   // returns true if ordersGenerated < totalOrdersToGenerate
public:
    OrderProcessing(InventoryManager* im, OrderQueue* q, int totalOrders, int startingOrderID);

    bool isRunning();

    void orderPlacer(); //Function that serves as the customer threads
    void orderHelper(); //Functione that serves as the worker threads to process an order
    void stop();//Function that stops all running threads

    int getNextOrderID();
};
#endif
