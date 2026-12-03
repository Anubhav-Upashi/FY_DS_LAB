#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Product {
    int id;
    string name;
    double price;
    int stock;
    Product *next;
    Product(int i, string n, double p, int s): id(i), name(n), price(p), stock(s), next(nullptr) {}
};

class Catalog {
    static const int SIZE = 101;
    Product* head = nullptr;
    vector<vector<Product>> table; // Hash table with chaining

    int hashID(int id) { return id % SIZE; }

    void rebuildHash() {
        for (auto &bucket : table) bucket.clear();
        for (Product* p = head; p; p = p->next)
            table[hashID(p->id)].push_back(*p);
    }

public:
    Catalog(): table(SIZE) {}
    ~Catalog() { while (head) { Product* t=head; head=head->next; delete t; } }

    bool exists(int id) {
        for (const auto &p : table[hashID(id)])
            if (p.id == id) return true;
        return false;
    }

    void addProduct(int id, string name, double price, int stock) {
        if (exists(id)) { cout << "Product ID already exists.\n"; return; }
        Product* p = new Product(id, name, price, stock);
        p->next = head; head = p;
        rebuildHash();
        cout << "Product added.\n";
    }

    void updateProduct(int id) {
        for (Product* p=head; p; p=p->next) if (p->id==id) {
            cout << "New name: "; cin >> ws; getline(cin,p->name);
            cout << "New price and stock: "; cin >> p->price >> p->stock;
            rebuildHash(); cout << "Product updated.\n"; return;
        }
        cout << "Product not found.\n";
    }

    void removeProduct(int id) {
        Product *cur=head, *prev=nullptr;
        while(cur && cur->id!=id) { prev=cur; cur=cur->next; }
        if(!cur) { cout << "Product not found.\n"; return; }
        if(prev) prev->next=cur->next; else head=cur->next;
        delete cur; rebuildHash(); cout << "Product removed.\n";
    }

    void searchProduct(int id) {
        for (const auto &p : table[hashID(id)]) if(p.id==id) {
            cout << "ID: " << p.id << " | " << p.name << " | Price: " << p.price
                 << " | Stock: " << p.stock << '\n'; return;
        }
        cout << "Product not found.\n";
    }

    void display() {
        if(!head) { cout << "Catalog is empty.\n"; return; }
        for(Product* p=head;p;p=p->next)
            cout << p->id << " | " << p->name << " | Rs." << p->price
                 << " | Stock: " << p->stock << '\n';
    }
};

int main() {
    Catalog c; int ch,id,stock; string name; double price;
    do {
        cout << "\n1.Add 2.Update 3.Remove 4.Display 5.Search by ID 0.Exit\nChoice: ";
        cin >> ch;
        switch(ch) {
        case 1: cout<<"ID: ";cin>>id;cout<<"Name: ";cin>>ws;getline(cin,name);
                cout<<"Price and stock: ";cin>>price>>stock;c.addProduct(id,name,price,stock);break;
        case 2: cout<<"ID: ";cin>>id;c.updateProduct(id);break;
        case 3: cout<<"ID: ";cin>>id;c.removeProduct(id);break;
        case 4: c.display();break;
        case 5: cout<<"ID: ";cin>>id;c.searchProduct(id);break;
        }
    } while(ch!=0);
}
