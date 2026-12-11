// Keshav Yanamandra
// COMSC-210-5293, Fall 2026
// Lab 41

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <map>

using namespace std;

//struct for the product item
struct Product {
    string sku;
    string name;
    string category;
    double price;
    int stock;
};

void menu();
void browse_products(vector<Product> products);
void browse_by_category(map<string, vector<Product>> &categories);


int main() {

    vector<Product> products;
    map<string, vector<Product>> categories;

    ifstream fin("products.txt");

    if (!fin) {
        cout << "Error opening file" << endl;
        return 1;
    }

    Product p;

    // read products from file
    while (fin >> p.sku >> p.category >> p.price >> p.stock) {
        fin.ignore();
        getline(fin, p.name);
        products.push_back(p);
    }
    fin.close();

    // making product groups by category
    for (unsigned int i = 0; i < products.size(); i++){
        string category = products[i].category;
        categories[category].push_back(products[i]);
    }

    cout << "Products loaded: " << products.size() << endl;

    cout << "Categories: " << categories.size() << endl;

    int choice = 0;

    // menu loop to display menu
    while (choice != 9) {
        menu();

        if (!(cin >> choice)){
            break;
        }

        // browse all products
        if (choice == 1) {

            browse_products(products);

        }
        // calling browse category
        else if (choice == 2) {
            browse_by_category(categories);
        }

        else if(choice >= 2 && choice <= 8){
            cout << "Coming soon" << endl;
        }

        else if (choice == 9){
            cout << "Exiting program" << endl;
        }
        else {
            
            cout << "Invalid choice" << endl;
        }
    }

    return 0;
}

// this function displays the menu options
void menu() {

    cout << endl;
    cout << "1. Browse all products " << endl;
    cout << "2. Browse by category" << endl;
    cout << "3. Add to cart" << endl;
    cout << "4. Change quantity in cart" << endl;
    cout << "5. Remove from cart" << endl;
    cout << "6. View cart and total" << endl;
    cout << "7. Checkout " << endl;
    cout << "8. View order history" << endl;
    cout << "9. Exit" << endl;
    cout << "Enter choice: ";
}

// moving code to a finction for browse products
void browse_products(vector<Product> products){
    cout << left << setw(8) << "SKU";
    cout << setw(50) << "Name";
    cout << setw(15) << "Category";
    cout << setw(10) << "Price";
    cout << setw(10) << "Stock" << endl;
    
    cout << left << setw(8) << "---";
    cout << setw(50) << "----";
    cout << setw(15) << "--------";
    cout << setw(10) << "-----";
    cout << setw(10) << "-----" << endl;

    for (unsigned int i = 0; i < products.size(); i++) {
        cout << setw(8) << products[i].sku;
        cout << setw(50) << products[i].name;
        cout << setw(15) << products[i].category;
        cout << setw(10) << fixed << setprecision(2) << products[i].price;
        cout << setw(10) << products[i].stock << endl;
    }
}

// display products by categories
void browse_by_category(map<string, vector<Product>> &categories) {

    cout << endl;
    cout << "Product categories:" << endl;
    cout << "-------------------" << endl;
    

    for(map<string, vector<Product>>::iterator it = categories.begin(); it != categories.end(); it++){
        cout << it->first << endl;
    }

    //now show the products for a given category
    string c;

    cout << "Enter category: ";
    cin >> c;

    map<string, vector<Product>>::iterator it = categories.find(c);

    if (it != categories.end()){
        browse_products(it->second);
    }
    else{
        cout << "Category not found" << endl;
    }

}