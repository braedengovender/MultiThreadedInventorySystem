#include "DiscountedProduct.h"
#include <iostream>
#include <iomanip>

DiscountedProduct::DiscountedProduct(int prodID, const std::string &prodName, double prodPrice, int prodQuantity, double discount) : Product(prodID, prodName, prodPrice, prodQuantity)
{
    if (discount < 0 || discount > 1)
    {
        std::cout << "Invalid discount - set to 0%" << std::endl;
        discountRate = 0.0;
    }
    else
    {
        discountRate = discount;
    }
}

double DiscountedProduct::getDiscountRate() const
{
    return discountRate;
}

double DiscountedProduct::calculateFinalPrice() const
{
    return getPrice() * (1 - discountRate);
}

std::string DiscountedProduct::getProductType() const
{
    return "Discounted Product";
}

void DiscountedProduct::display() const
{
    std::cout << std::left << std::fixed << std::setprecision(2)
              << std::setw(5)  << getProductID()
              << std::setw(28) << "Discounted Product"
              << std::setw(18) << getName()
              << "R" << std::setw(14) << getPrice()
              << std::setw(10) << getQuantityInStock()
              << std::setw(12) << "-"
              << std::setw(12) << (std::to_string((int)(discountRate * 100)) + "%")
              << "R" << calculateFinalPrice()
              << std::endl;
}
