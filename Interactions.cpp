#include "Interactions.h"
#include "Human.h"
#include "Manager.h"
#include "Loader.h"
#include "Cashier.h"
#include "Visitor.h"
#include "Cash_register.h"

void Interactions::interact(Human& h1, Human& h2) {
    h1.setAction("Talking");
    h2.setAction("Talking");
}
void Interactions::interact(Manager& m, Loader& l) {
    m.setMood("cautions");
    l.setAction("impression of being busy");
    l.setMood("tired of life");
}
void Interactions::interact(Manager& m, Cashier& c) {
    m.setMood("cautious");
    c.setMood("cautious");
}

void Interactions::interact(Loader& m, Cashier& c) {
    m.setAction("Smoke break");
    c.setAction("Smoke break");
}

void Interactions::interact(Visitor& v, Cashier& c) {
    if (v.getMood() == "*angry*") {
        c.setMood("*angry*");
        return;
    }else if(v.getMood() == "*happy*"){
        c.setMood("*happy*");
    }
    c.setAction("work in process");
}


