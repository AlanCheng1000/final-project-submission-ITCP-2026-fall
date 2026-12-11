#ifndef STORE_H
#define STORE_H

typedef struct Product{
    char pid[16];
    char pname[32];
    int batch_id;
    int unit_cost;  // 1–10,000
    int qty;  // the imported amount; cannot be changedw
    int stock;  // the remaining amount
    int price;  // 1–10,000; 0 means not assigned
    struct Product *next;
} Product;

typedef struct Cart{
    char cid[16];
    Product *products;  // only use fields: pid, qty
    struct Cart *next;
} Cart;

typedef struct Store{
    Product *products;
    Cart *carts;
    int product_count; // <= 100
    int cart_count;  // <= 10
    char promo_pid[16];  // one at a time; new one replaces the old one
    int promo_percentage;  // default at 100 (%)
} Store;

void clear_products(Product *products);
void clear_cart(Cart *carts);
void clear_all(Store *store);
Product* add_product(Store *store, Product *products);
Product* change_price(Product *products, const char *pid, int price);
Product* query(Product *products, const char *pid);
void report(const Store *store);
#endif