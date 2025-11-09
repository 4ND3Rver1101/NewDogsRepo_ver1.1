#ifndef NEWDOGSREPO_CASHREGISTER_H
#define NEWDOGSREPO_CASHREGISTER_H
#include "Product_Hall.h"
#include "Cash_Register.h"
#include <string>
#include <list>
#include <vector>
#include "Visitor.h"

class Cash_Register : public Product_Hall {
public:
    int id;
    list<Visitor*> queue;
    vector<string> productNames;
    virtual ~Cash_Register() {}
    virtual void buy(int idx, double qty) = 0;
    virtual double getStock(int idx) const = 0;
};

class Kassa_per_Piece : public Cash_Register {
public:
    vector<int> stock;
    void buy(int idx, double qty) override {
        stock[idx] -= static_cast<int>(qty);
    }
    double getStock(int idx) const override {
        return stock[idx];
    }
};

class Kassa_per_Weight : public Cash_Register {
public:
    vector<double> stock;
    void buy(int idx, double qty) override {
        stock[idx] -= qty;
    }
    double getStock(int idx) const override {
        return stock[idx];
    }

};
#endif //NEWDOGSREPO_CASHREGISTER_H
