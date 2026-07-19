#ifndef TAXABLEDISCOUNTEDPRODUCT_H_INCLUDED
#define TAXABLEDISCOUNTEDPRODUCT_H_INCLUDED

#include "Product.h"
#include <string>

class TaxableDiscountedProduct : public Product {
private:
    static constexpr double taxRate = 0.15;
    double discountRate;

public:
    TaxableDiscountedProduct(int prodID, const std::string &prodName, double prodPrice, int prodQuantity, double discount);

    double getDiscountRate() const;
    double calculateFinalPrice() const override;
    void display() const override;
    std::string getProductType() const override;
};

#endif // TAXABLEDISCOUNTEDPRODUCT_H_INCLUDED
