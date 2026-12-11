// Keshav Yanamandra
// COMSC-210-5293, Fall 2026
// Lab 41

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <map>
#include <list>


using namespace std;

//struct for the product item
struct Product {
    string sku;
    string name;
    string category;
    double price;
    int stock;
};

//struct for storing items in a cart
struct CartItem {
    Product product;
    int quantity;
};

void menu();
void browse_products(vector<Product> products);
void browse_by_category(map<string, vector<Product>> &categories);
void add_to_cart(vector<Product> &products, list<CartItem> &cart);
void display_cart(list<CartItem> cart);
void change_quantity(list<CartItem> &cart);
void remove_from_cart(list<CartItem> &cart);


int main() {

    vector<Product> products;
    map<string, vector<Product>> categories;
    //for the cart
    list<CartItem> cart;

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

        // adding product to cart
        else if (choice == 3) {
            add_to_cart(products, cart);
        }

        else if(choice == 7 || choice == 8){
            cout << "Coming soon" << endl;
        }

        // display cart - first I need to see what is in the cart after adding
        else if (choice == 6) {
            display_cart(cart);
        }

        // change quantity of a product in the cart
        else if(choice == 4){
            change_quantity(cart);
        }

        // remove item from cart
        else if(choice == 5){
            remove_from_cart(cart);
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

// adds a product to the cart
void add_to_cart(vector<Product> &products, list<CartItem> &cart){
    // cout << "need to code for add product" << endl;
    // cout << "products: " << products.size() << endl;
    // cout << "items in cart: " << cart.size() << endl;
    
    string sku;
    bool found = false;

    cout << "Enter product SKU: ";
    cin >> sku;

    for (unsigned int i = 0; i < products.size(); i++){

        if (products[i].sku == sku){

            CartItem item;
            item.product = products[i];

            cout << "Enter quantity: ";
            cin >> item.quantity;

            if (cin && item.quantity > 0) {
                cart.push_back(item);
                cout << "Product added to cart" << endl;
            }
            else{
                cout << "Invalid quantity" << endl;
            }

            found =true;
            break;
        }
    }

    if (!found){
        cout << "Product not found" << endl;
    }
}

// displays items in the cart and total price
void display_cart(list<CartItem> cart){

    if (cart.empty()){
        cout << "Cart is empty" << endl;
    }
    else {
        double total = 0;
        int c = 1;

        cout << endl;
        cout << "Cart items:" << endl;
        cout << "-----------" << endl;
        
        for (list<CartItem>::iterator it = cart.begin(); it != cart.end(); it++){

            double price = it->product.price * it->quantity;

            cout << c << ". " << it->product.name << endl;
            cout << "Quantity: " << it->quantity << endl;
            cout << "Price: $" << fixed << setprecision(2) << price << endl;
            cout << endl;

            total = total + price;
            c++;
        }

        cout << "Grand total: $" << fixed << setprecision(2) << total << endl;
    }
}

// change quantity of item in cart
void change_quantity(list<CartItem> &cart){

    //first I need to select the item
    int c = 1;
    int choice;

    for (list<CartItem>::iterator it = cart.begin(); it != cart.end(); it++){
        cout << c << ". " << it->product.name << endl;
        c++;
    }

    cout << "Select item: ";

    if (!(cin >> choice)){
        return;
    }

    cout << "item selected " << choice <<endl;

    if (choice < 1 || choice > (int)cart.size()){
        cout << "Invalid item number" << endl;
        return;
    }

    list<CartItem>::iterator it = cart.begin();

    for (int i = 1; i < choice; i++){
        it++;
    }

    int quantity;
    cout << "Enter new quantity: ";
    cin >> quantity;

    if (cin && quantity > 0){
        it->quantity = quantity;
        cout << "Quantity changed" << endl;
    }
    else{
        cout << "Invalid quantity" << endl;
    }

}

// remove an item from the cart - I need to select item again - all that is duplicated with change quantity function
void remove_from_cart(list<CartItem> &cart){

    if (cart.empty()){
        cout << "Cart is empty" << endl;
        return;
    }

    int c = 1;
    int choice;

    for (list<CartItem>::iterator it = cart.begin(); it != cart.end(); it++){
        cout << c << ". " << it->product.name << endl;
        c++;
    }

    cout << "Select item: ";

    if (!(cin >> choice)){
        return;
    }

    if (choice < 1 || choice > (int)cart.size()){
        cout << "Invalid item number" << endl;
        return;
    }

    list<CartItem>::iterator it = cart.begin();

    for (int i = 1; i < choice; i++){
        it++;
    }

    cart.erase(it);
    cout << "Item removed from cart" << endl;
}
