#include "Test.h"
#include "Human.h"
#include "Interactions.h"
#include <iostream>

#include "Manager.h"
#include "Loader.h"
#include "Cashier.h"
#include "Visitor.h"

#include "Cash_Register.h"

void test() {
     Interactions inter;
    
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

     // Create example customers
     vector<Visitor*> allCust;
     Visitor* customer1 = new Visitor();
     customer1->shoppingList = { {"fish", 10}, {"tomatoes", 2.5}, {"beef", 1.0} };
     allCust.push_back(customer1);

     Visitor* customer2 = new Visitor();
     customer2->shoppingList = { {"bread", 5}, {"crayfish", 3}, {"pork", 3.0} };
     allCust.push_back(customer2);

     Visitor* customer3 = new Visitor();
     customer3->shoppingList = { {"pastry", 2}, {"cucumbers", 1.5}, {"chicken", 2.0}, {"potatoes", 5.0} };
     allCust.push_back(customer3);

     // Add all customers to the first kassa's queue initially
     for (auto c : allCust) {
         kassa1.queue.push_back(c);
     }

     // Cleanup
     for (auto c : allCust) {
         delete c;
     }
} 