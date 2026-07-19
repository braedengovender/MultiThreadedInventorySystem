#ifndef PRODUCT_H_INCLUDED
#define PRODUCT_H_INCLUDED

#include <string>

class Product {
protected:
    int productID;
    std::string name;
    double price; // base price per unit without tax
    int quantityInStock;

public:
    Product(int prodID, const std::string &prodName, double prodPrice, int prodQuantity); // constructor

    // getters
    int getProductID() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantityInStock() const;

    // setters
    void setName(const std::string &newName);
    void setPrice(double newPrice);
    void setQuantityInStock(int newQuantity);

    virtual void display() const = 0; // display product

    void addStock(int quantity);
    bool reduceStock(int quantity);

    virtual double calculateFinalPrice() const = 0; // virtual function for polymorphism
    virtual std::string getProductType() const = 0;
    virtual ~Product() = default;
};

#endif // PRODUCT_H_INCLUDED
