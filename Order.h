#ifndef ORDER_H_INCLUDED
#define ORDER_H_INCLUDED

#include <string>

class Order {
private:
    int orderID;
    int productID;
    int quantityRequested;
    std::string orderStatus;
    double totalPrice;

public:
    Order(int ordID, int prodID, int quantityReq);

    // getters
    int getOrderID() const;
    int getProductID() const;
    int getQuantityRequested() const;
    std::string getOrderStatus() const;
    double getTotalPrice() const;

    // setter
    void setStatus(const std::string &newStatus);

    void markSuccess(double finalPricePerUnit);
    void markFail();

    void display() const;
};

#endif // ORDER_H_INCLUDED
