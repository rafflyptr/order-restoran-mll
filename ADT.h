#ifndef ADT_H_INCLUDED
#define ADT_H_INCLUDED
#include <iostream>

using namespace std;

typedef struct infotypeOrder{
    string name;
    int table;
};

typedef struct infotypeMenu{
    string name;
    int quantity;
    float price;
};

typedef struct elmOrder *adrOrder;
typedef struct elmMenu *adrMenu;

struct elmOrder{
    infotypeOrder info;
    adrOrder nextOrder;
    adrMenu firstMenu;
};

struct elmMenu{
    infotypeMenu info;
    adrMenu nextMenu;
};

struct listOrder{
    adrOrder first;
};

struct foods{
    adrMenu first;
};

struct drinks{
    adrMenu first;
};

struct dessert{
    adrMenu first;
};


//Method & Procedure Parent
void createListOrder(listOrder &L);
bool isEmptyOrder(listOrder L);
adrOrder createOrder(infotypeOrder x);
adrOrder findOrder(listOrder L, string name);
void insertOrder(listOrder &L, adrOrder p);
void deleteOrder(listOrder &L, string name);
void processOrder(listOrder &L);
void printAllOrder(listOrder L);
void printSpecificOrder(adrOrder p);
float hitungTotalOrder(adrOrder p);


//Method & Procedure Child
void createListMenu(adrMenu &firstMenu);
adrMenu createFnB(infotypeMenu x);
void insertFnB(adrMenu &firstMenu, adrMenu p);
void deleteFnB(adrMenu &firstMenu, string name);
adrMenu findFnB(adrMenu firstMenu, string name);
void removeItemFromOrder(adrOrder &L, string menuName);
void reduceItemFromOrder(adrOrder p, string menuName, int qty);
void printOrderItems(adrOrder P);
void printFood(foods F);
void printDrink(drinks D);
void printDessert(dessert DS);
void initFood(foods &F);
void initDrink(drinks &D);
void initDessert(dessert *DS);
void addItemToOrder(adrOrder &L, adrMenu menu, int quantity);


#endif // ADT_H_INCLUDED
