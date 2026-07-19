#include "TaxableDiscountedProduct.h"
#include <iostream>
#include <iomanip>

TaxableDiscountedProduct::TaxableDiscountedProduct(int prodID, const std::string &prodName, double prodPrice, int prodQuantity, double discount): Product(prodID, prodName, prodPrice, prodQuantity)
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

double TaxableDiscountedProduct::getDiscountRate() const
{
    return discountRate;
}

double TaxableDiscountedProduct::calculateFinalPrice() const
{
    double discountedUntaxedAmount = getPrice() * (1 - discountRate);
    return discountedUntaxedAmount * (1 + taxRate);
}

std::string TaxableDiscountedProduct::getProductType() const
{
    return "Tax & Discount Product";
}

void TaxableDiscountedProduct::display() const
{
    std::cout << std::left << std::fixed << std::setprecision(2)
              << std::setw(5)  << getProductID()
              << std::setw(28) << "Tax & Discount Product"
              << std::setw(18) << getName()
              << "R" << std::setw(14) << getPrice()
              << std::setw(10) << getQuantityInStock()
              << std::setw(12) << (std::to_string((int)(taxRate * 100)) + "%")
              << std::setw(12) << (std::to_string((int)(discountRate * 100)) + "%")
              << "R" << calculateFinalPrice()
              << std::endl;
}
