#include "OrderQueue.h"

#include "Order.h"
#include <mutex>
#include <condition_variable>
#include <queue>

std::unique_ptr<Order> OrderQueue::pop(){
    std::unique_lock<std::mutex> lock(m);//used over lock guard due to the cv needing to lock and unlock the queue from the while loop

    while(orders.empty()){
        cv.wait(lock);//this prevents spurious wakeup by effectivly stopping a thread here and putting it to sleep then locking down the queue till the order comes in
    }

    std::unique_ptr<Order> order = std::move(orders.front()); //Since it's a unique pointer the contents must be moved not copied
    orders.pop(); //removes from queue
    return order;
}

void OrderQueue::push(std::unique_ptr<Order> order){
    std::lock_guard<std::mutex> lock(m);
    orders.push(std::move(order)); //moves pointer to queue
    cv.notify_one(); //alerts a waiting thread from the while loop
}

