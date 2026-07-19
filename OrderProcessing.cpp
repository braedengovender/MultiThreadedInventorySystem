#include "OrderProcessing.h"
#include "OrderQueue.h"
#include "Order.h"
#include "InventoryManager.h"
#include <cstdlib>
#include <ctime>

bool OrderProcessing::isRunning() {
    std::lock_guard<std::mutex> lock(runningMutex);
    return running;
}

bool OrderProcessing::hasOrdersLeft() {
    std::lock_guard<std::mutex> lock(counterMutex);
    return ordersGenerated < totalOrdersToGenerate;
}

void OrderProcessing::orderPlacer(){ // creates orders and puts them into the queue
    while (isRunning())
    {
        int currentOrderID;

        {
            std::lock_guard<std::mutex> lock(counterMutex);

            if (ordersGenerated >= totalOrdersToGenerate)
                break;

            currentOrderID = nextOrderID++;
            ordersGenerated++;
        }

        int randomProductID = im->getRandomProductID();

        if (randomProductID == 0)
            break;

        int randomQuantity = (rand() % 3) + 1;

        std::unique_ptr<Order> order =
            std::make_unique<Order>(currentOrderID, randomProductID, randomQuantity);

        q->push(std::move(order));
    }
}


void OrderProcessing::orderHelper(){ // takes orders out of the queue and processes them
    while(isRunning()){
        std::unique_ptr<Order> order = q->pop(); // takes the next order waiting in the queue

        if (order == nullptr) // nullptr means stop this helper thread
        {
            break;
        }

        // sends order to inventory manager for processing
        im->processOrder(std::move(order));
    }
}

OrderProcessing::OrderProcessing(InventoryManager* im,OrderQueue* q, int totalOrders, int startingOrderID){
    OrderProcessing::q=q;
    OrderProcessing::im=im;
    OrderProcessing::running=true; // Threads runs once created
    OrderProcessing::totalOrdersToGenerate = totalOrders;
    OrderProcessing::ordersGenerated = 0;
    OrderProcessing::nextOrderID = startingOrderID;
}

void OrderProcessing::stop(){ // Stops all threads
    std::lock_guard<std::mutex> lock(runningMutex);
    running=false;
}

int OrderProcessing::getNextOrderID()
{
    std::lock_guard<std::mutex> lock(counterMutex);
    return nextOrderID;
}
