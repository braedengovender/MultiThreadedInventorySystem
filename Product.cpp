#include "Product.h"
#include <iostream>
#include <iomanip>


Product::Product(int prodID, const std::string &prodName, double prodPrice, int prodQuantity)
{
    productID = prodID;
    name = prodName;
    price = (prodPrice >= 0) ? prodPrice : 0;
    quantityInStock = (prodQuantity >= 0) ? prodQuantity :0;
}

int Product::getProductID() const
{
    return productID;
}

std::string Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}
int Product::getQuantityInStock() const
{
    return quantityInStock;
}

void Product::setName(const std::string &newName) {
    name = newName;
}

void Product::setPrice(double newPrice) { // no negative prices
    if (newPrice >= 0)
        price = newPrice;
}

void Product::setQuantityInStock(int newQuantity) { // no negative stock quantity
    if (newQuantity >= 0)
        quantityInStock = newQuantity;
}

bool Product::reduceStock(int quantity) // does not let stock to be negative
{
    if (quantity <= 0)
        return false;

    if (quantityInStock >= quantity)
    {
        quantityInStock -= quantity;
        return true;
    }

    return false;
}

void Product::addStock(int quantity)
{
    if(quantity > 0){
      quantityInStock += quantity;
    }
}

/*void Product::display() const
{
    std::cout << std::left
              << std::setw(5)  << getProductID()
              << std::setw(28) << "Product"
              << std::setw(18) << getName()
              << std::setw(15) << ("R" + std::to_string(getPrice()))
              << std::setw(10) << getQuantityInStock()
              << std::setw(12) << "-"
              << std::setw(12) << "-"
              << ("R" + std::to_string(calculateFinalPrice()))
              << std::endl;
}*/
