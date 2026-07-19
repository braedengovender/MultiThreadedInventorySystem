#ifndef DISCOUNTEDPRODUCT_H_INCLUDED
#define DISCOUNTEDPRODUCT_H_INCLUDED

#include "Product.h"

class DiscountedProduct : public Product {
private:
    double discountRate;

public:
    DiscountedProduct(int prodID, const std::string &prodName, double prodPrice, int prodQuantity, double discount);

    double getDiscountRate() const;

    double calculateFinalPrice() const override;
    void display() const override;
    std::string getProductType() const override;
};

#endif // DISCOUNTEDPRODUCT_H_INCLUDED
