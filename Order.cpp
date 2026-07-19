#include "Order.h"
#include <iostream>

Order::Order(int ordID, int prodID, int quantityReq)
{
    orderID = ordID;
    productID = prodID;
    quantityRequested = quantityReq;
    orderStatus = "Pending";
    totalPrice = 0.00;
}

// getters
int Order::getOrderID() const
{
    return orderID;
}

int Order::getProductID() const
{
    return productID;
}

int Order::getQuantityRequested() const
{
    return quantityRequested;
}

std::string Order::getOrderStatus() const
{
    return orderStatus;
}

double Order::getTotalPrice() const
{
    return totalPrice;
}

// setter
void Order::setStatus(const std::string &newStatus) {
    orderStatus = newStatus;
}
void Order::markSuccess(double finalPricePerUnit)
{
    orderStatus = "Success";
    totalPrice = finalPricePerUnit * quantityRequested;
}

void Order::markFail()
{
    orderStatus = "Fail";
    totalPrice = 0.0;
}

void Order::display() const
{
    std::cout << "Order ID: " << orderID << ". Product ID: " << productID << ". Quantity requested: " << quantityRequested << ". Order Status: " << orderStatus << ". Total Price: R" << totalPrice << std::endl;
}
