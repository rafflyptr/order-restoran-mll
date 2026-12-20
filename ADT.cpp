#include "ADT.h"

//parent
void createListOrder(listOrder &L){
    L.first = nullptr;
}

bool isEmptyOrder(listOrder L){
    return L.first == nullptr;
}

adrOrder createOrder(infotypeOrder x){
    adrOrder P = new elmOrder;
    P->info = x;
    P->nextOrder = nullptr;
    P->firstMenu = nullptr;
    return P;
}

adrOrder findOrder(listOrder L, string name){
    adrOrder Q = L.first;
    while (Q != nullptr) {
        if (Q->info.name == name) {
            return Q;
        }
        Q = Q->nextOrder;
    }
    return nullptr;
}

void insertOrder(listOrder &L, adrOrder p){
    if (!isEmptyOrder(L)){
        adrOrder q = L.first;
        while (q->nextOrder != nullptr){
            q = q->nextOrder;
        }
        q->nextOrder = p;
    }else{
        L.first = p;
    }
}

void deleteOrder(listOrder &L, string name){
    if (isEmptyOrder(L)){
        cout << "List pesanan Kosong...";
    }else{
        adrOrder p = findOrder(L, name);
        if(p != nullptr){
            if (p == L.first){
                L.first = p->nextOrder;
                p->nextOrder = nullptr;
            }else{
                adrOrder q = L.first;
                while (q->nextOrder != p){
                    q = q->nextOrder;
                }
                q->nextOrder = p->nextOrder;
                p->nextOrder = nullptr;
                //tanyain kak stev buat childnya harus dihapusin dlu gk?? sama boleh pake delete bawaan gk??
                //buat clear child
            }
            cout << "Pesanan atas nama " << p->info.name << " telah dihapus..." << endl; //taruh di main
        }else{
            cout << "Pesanan tidak ditemukan";
        }
    }
}

void processOrder(listOrder &L){
    if (isEmptyOrder(L)){
        cout << "Tidak ada pesanan yang bisa diproses." << endl;
    }else{
        adrOrder p = L.first;
        cout << "Memproses pesanan..." << endl;
        printSpecificOrder(p);
        cout << "Pesanan selesai diproses" << endl;
        deleteOrder(L, p->info.name);
    }
}

void printAllOrder(listOrder L){
    if (isEmptyOrder(L)){
        cout << "Belum ada pesanan." << endl;
    }else{
        adrOrder p = L.first;
        while (p != nullptr){
            printSpecificOrder(p);
            p = p->nextOrder;
        }
    }
}

void printSpecificOrder(adrOrder p){
    if (p == nullptr){
        cout << "Pesanan tidak ditemukan." << endl;
    }else{
        cout << "-----------------------------------" << endl;
        cout << "Pemesan: " << p->info.name << endl;
        cout << "Meja: " << p->info.table << endl;
        printOrderItems(p);
        cout << "Total: " << hitungTotalOrder(p) << endl;
        cout << "-----------------------------------" << endl;
    }
}

float hitungTotalOrder(adrOrder p){
    float total = 0;
    adrMenu q = p->firstMenu;
    while (q != nullptr){
        total += q->info.price * q->info.quantity;
        q = q->nextMenu;
    }
    return total;
}

//child
void createListMenu(adrMenu &firstMenu){
    firstMenu = nullptr;
}

adrMenu createFnB(infotypeMenu x){
    adrMenu P = new elmMenu;
    P->info = x;
    P->nextMenu = nullptr;
    return P;
}

void insertFnB(adrMenu &firstMenu, adrMenu p){
    if (firstMenu == nullptr){
        firstMenu = p;
    }else{
        adrMenu q = firstMenu;
        while (q->nextMenu != nullptr){
            q = q->nextMenu;
        }
        q->nextMenu = p;
    }
}

void deleteFnB(adrMenu &firstMenu, string name){
    if (firstMenu != nullptr){
        adrMenu q = findFnB(firstMenu, name);
        if (q == nullptr){
            cout << "Menu tidak ditemukan..." << endl;
        }else if (q == firstMenu){
            firstMenu = q->nextMenu;
            cout << "Item " << name << " dihapus dari pesanan..." << endl;
        }else{
            adrMenu prec = firstMenu;
            while (prec->nextMenu != q){
                prec = prec->nextMenu;
            }
            prec->nextMenu = q->nextMenu;
            cout << "Item " << name << " dihapus dari pesanan..." << endl;
        }
    }
}

adrMenu findFnB(adrMenu firstMenu, string name){
    adrMenu q = firstMenu;
    while (q != nullptr){
        if (q->info.name == name){
            return q;
        }
        q = q->nextMenu;
    }
    return nullptr;
}

void removeItemFromOrder(adrOrder &L, string menuName){
    if (L == nullptr){
        cout << "Pesanan tidak ditemukan." << endl;
    }else{
        deleteFnB(L->firstMenu, menuName);
    }
}

void reduceItemFromOrder(adrOrder p, string menuName, int qty){
    if (p == nullptr){
        cout << "Pesanan tidak ditemukan." << endl;
    }else if (qty <= 0){
        cout << "Jumlah harus lebih dari 0." << endl;
    }else{
        adrMenu m = findFnB(p->firstMenu, menuName);
        if (m == nullptr){
            cout << "Item tidak ada di pesanan." << endl;
        }else if (qty >= m->info.quantity){
            deleteFnB(p->firstMenu, menuName);
        }else{
            m->info.quantity -= qty;
            cout << menuName << " dikurangi " << qty << ", sisa " << m->info.quantity << "." << endl;
        }
    }
}

void printOrderItems(adrOrder P){
    if (P->firstMenu == nullptr){
        cout << "Belum melakukan pemesanan..." << endl;
    }else{
        adrMenu m = P->firstMenu;
        while (m != nullptr){
            cout << "- " << m->info.name << " x" << m->info.quantity << endl;
            m = m->nextMenu;
        }
    }
}

void printFood(foods F){
    cout << "=== DAFTAR MAKANAN ===" << endl;
    adrMenu q = F.first;
    while (q != nullptr){
        cout << "- " << q->info.name << " (" << q->info.price << ")" << endl;
        q = q->nextMenu;
    }
}

void printDrink(drinks D){
    cout << "=== DAFTAR MINUMAN ===" << endl;
    adrMenu q = D.first;
    while (q != nullptr){
        cout << "- " << q->info.name << " (" << q->info.price << ")" << endl;
        q = q->nextMenu;
    }
}

void printDessert(dessert DS){
    cout << "=== DAFTAR DESSERT ===" << endl;
    adrMenu q = DS.first;
    while (q != nullptr){
        cout << "- " << q->info.name << " (" << q->info.price << ")" << endl;
        q = q->nextMenu;
    }

}

void initFood(foods &F){
    createListMenu(F.first);
    insertFnB(F.first, createFnB({"Nasi Goreng", 0, 25000}));
    insertFnB(F.first, createFnB({"Mie Goreng", 0, 23000}));
    insertFnB(F.first, createFnB({"Ayam Bakar", 0, 30000}));
    insertFnB(F.first, createFnB({"Sate Ayam", 0, 28000}));
    insertFnB(F.first, createFnB({"Soto Ayam", 0, 22000}));

}

void initDrink(drinks &D){
    createListMenu(D.first);
    insertFnB(D.first, createFnB({"Es Teh", 0, 5000}));
    insertFnB(D.first, createFnB({"Es Jeruk", 0, 8000}));
    insertFnB(D.first, createFnB({"Kopi", 0, 15000}));
    insertFnB(D.first, createFnB({"Air Mineral", 0, 4000}));
}

void initDessert(dessert *DS){
    createListMenu(DS->first);
    insertFnB(DS->first, createFnB({"Es Krim", 0, 12000}));
    insertFnB(DS->first, createFnB({"Pudding", 0, 10000}));
}

void addItemToOrder(adrOrder &L, adrMenu menu, int quantity){
    if (L == nullptr){
        cout << "Pesanan tidak ditemukan." << endl;
    }else if (menu == nullptr){
        cout << "Menu tidak ditemukan." << endl;
        return;
    }else if (quantity <= 0){
        cout << "Jumlah harus lebih dari 0." << endl;
        return;
    }else{
        adrMenu onList = findFnB(L->firstMenu, menu->info.name);
        if (onList!= nullptr){
        onList->info.quantity += quantity;
        }else{
            infotypeMenu x = menu->info;
            x.quantity = quantity;
            insertFnB(L->firstMenu, createFnB(x));
        }
        cout << quantity << "x " << menu->info.name << " ditambahkan ke pesanan " << L->info.name << "." << endl;
    }
}
