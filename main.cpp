#include "ADT.h"

int main()
{
    listOrder L;
    foods F;
    drinks D;
    dessert DS;

    createListOrder(L);
    initFood(F);
    initDrink(D);
    initDessert(&DS);

    int pilih = -1;
    while (pilih != 0){
        cout << "\n===== SISTEM PEMESANAN RESTORAN =====" << endl;
        cout << "1. Buat pesanan baru" << endl;
        cout << "2. Tambah item ke pesanan" << endl;
        cout << "3. Hapus item dari pesanan" << endl;
        cout << "4. Lihat semua pesanan" << endl;
        cout << "5. Lihat detail pesanan" << endl;
        cout << "6. Lihat daftar menu" << endl;
        cout << "7. Proses pesanan (antrian terdepan)" << endl;
        cout << "8. Hapus pesanan" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilih;
        cout << endl;

        string nama;
        string namaMenu;

        if (pilih == 1){
            infotypeOrder x;
            cout << "Nama pemesan: ";
            cin >> x.name;
            if (findOrder(L, x.name) != nullptr){
                cout << "Pesanan atas nama tersebut sudah ada." << endl;
            }else{
                cout << "Nomor meja: ";
                cin >> x.table;
                insertOrder(L, createOrder(x));
                cout << "Pesanan atas nama " << x.name << " dibuat." << endl;
            }
        }
        else if (pilih == 2){
            cout << "Nama pemesan: ";
            cin >> nama;
            adrOrder p = findOrder(L, nama);
            if (p == nullptr){
                cout << "Pesanan tidak ditemukan." << endl;
            }else{
                string lagi = "y";
                while (lagi == "y" || lagi == "Y"){
                    int kategori, qty;
                    adrMenu m = nullptr;

                    cout << "\n1. Makanan  2. Minuman  3. Dessert" << endl;
                    cout << "Pilih kategori: ";
                    cin >> kategori;

                    if (kategori == 1){
                        printFood(F);
                    }else if (kategori == 2){
                        printDrink(D);
                    }else if (kategori == 3){
                        printDessert(DS);
                    }

                    if (kategori >= 1 && kategori <= 3){
                        cout << "Nama menu: ";
                        cin.ignore();
                        getline(cin, namaMenu);
                        if (kategori == 1){
                            m = findFnB(F.first, namaMenu);
                        }else if (kategori == 2){
                            m = findFnB(D.first, namaMenu);
                        }else{
                            m = findFnB(DS.first, namaMenu);
                        }

                        if (m == nullptr){
                            cout << "Menu tidak ditemukan." << endl;
                        }else{
                            cout << "Jumlah: ";
                            cin >> qty;
                            addItemToOrder(p, m,     qty);
                        }
                    }else{
                        cout << "Kategori tidak valid." << endl;
                    }

                    cout << "Tambah item lain? (y/n): ";
                    cin >> lagi;
                }
            }
        }
        else if (pilih == 3){
            cout << "Nama pemesan: ";
            cin >> nama;
            adrOrder p = findOrder(L, nama);
            if (p == nullptr){
                cout << "Pesanan tidak ditemukan." << endl;
            }else{
                printSpecificOrder(p);
                int aksi;
                cout << "1. Kurangi jumlah  2. Hapus item" << endl;
                cout << "Pilih: ";
                cin >> aksi;
                if (aksi == 1 || aksi == 2){
                    cout << "Nama item: ";
                    cin.ignore();
                    getline(cin, namaMenu);
                    if (aksi == 1){
                        int qty;
                        cout << "Kurangi berapa: ";
                        cin >> qty;
                        reduceItemFromOrder(p, namaMenu, qty);
                    }else{
                        removeItemFromOrder(p, namaMenu);
                    }
                }else{
                    cout << "Pilihan tidak valid." << endl;
                }
        }
        }else if (pilih == 4){
            printAllOrder(L);
        }
        else if (pilih == 5){
            cout << "Nama pemesan: ";
            cin >> nama;
            printSpecificOrder(findOrder(L, nama));
        }else if (pilih == 6){
            printFood(F);
            printDrink(D);
            printDessert(DS);
        }else if (pilih == 7){
            processOrder(L);
        }else if (pilih == 8){
            cout << "Nama pemesan yang dihapus: ";
            cin >> nama;
            deleteOrder(L, nama);
        }else if (pilih != 0){
            cout << "Pilihan tidak valid." << endl;
        }
    }
    cout << "Terima kasih!" << endl;
    return 0;
}
