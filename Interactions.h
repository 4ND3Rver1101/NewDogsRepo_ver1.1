#ifndef NEWDOGSREPO_INTERACTIONS_H
#define NEWDOGSREPO_INTERACTIONS_H

#include "Human.h"
#include "Manager.h"
#include "Loader.h"
#include "Cashier.h"
#include "Visitor.h"

class Interactions {
public:
    void interact(Human&, Human&);
    void interact(Manager&, Loader&);
    void interact(Manager&, Cashier&);
    void interact(Loader&, Cashier&);
    void interact(Visitor&, Cashier&);
};

void processBuy(Visitor* customer, Cash_Register* kassa) {
    auto it = customer->shoppingList.begin();

    while (it != customer->shoppingList.end()) {
        string prod = it->first;
        auto pos = find(kassa->productNames.begin(), kassa->productNames.end(), prod);
        if (pos != kassa->productNames.end()) {
            int idx = distance(kassa->productNames.begin(), pos);
            double avail = kassa->getStock(idx);
            double needed = it->second;
            double buy_qty = min(needed, avail);
            if (buy_qty > 0) {
                kassa->buy(idx, buy_qty);
                it->second -= buy_qty;
                cout << "Customer bought " << buy_qty << " of " << prod << " at kassa " << kassa->id << endl;
            }
            if (it->second <= 0.0001) {  // Tolerance for floating-point comparison
                it = customer->shoppingList.erase(it);
            }
            else {
                ++it;
            }
        }
        else {
            ++it;
        }
    }


    Kassa_per_Piece kassa1;
    kassa1.id = 1;
    kassa1.productNames = { "fish", "crayfish" };
    kassa1.stock = { 100, 50 };

    Kassa_per_Piece kassa2;
    kassa2.id = 2;
    kassa2.productNames = { "bread", "pastry" };
    kassa2.stock = { 200, 150 };

    Kassa_per_Weight kassa3;
    kassa3.id = 3;
    kassa3.productNames = { "tomatoes", "cucumbers", "potatoes" };
    kassa3.stock = { 50.0, 60.0, 70.0 };

    Kassa_per_Weight kassa4;
    kassa4.id = 4;
    kassa4.productNames = { "beef", "chicken", "pork" };
    kassa4.stock = { 30.0, 40.0, 25.0 };

    vector<Cash_Register*> kassas = { &kassa1, &kassa2, &kassa3, &kassa4 };

    // Simulation loop
    bool active = true;
    while (active) {
        active = false;
        for (auto k : kassas) {
            if (!k->queue.empty()) {
                active = true;
                Visitor* Visitor = k->queue.front();
                k->queue.pop_front();
                processBuy(customer, k);
                if (customer->shoppingList.empty()) {
                    cout << "Customer finished shopping." << endl;
                }
                else {
                    int next_id = k->id + 1;
                    if (next_id > 4) {
                        cout << "Customer cannot buy remaining items:" << endl;
                        for (const auto& p : customer->shoppingList) {
                            cout << p.first << ": " << p.second << endl;
                        }
                    }
                    else {
                        kassas[next_id - 1]->queue.push_back(customer);
                    }
                }
            }
        }
    }

}
#endif //NEWDOGSREPO_INTERACTIONS_H