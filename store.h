#ifndef STORE_H
#define STORE_H

typedef struct Batch {
    int batch_id;
    int qty;        // remaining quantity in this batch
    int unit_cost;  // 1–10,000; may be different among batches for the same product
    struct Batch *next;
} Batch;

typedef struct Product {
    char pid[16];
    char pname[32];
    int price;      // 1–10,000; 0 (or -1) means not assigned
    int stock;      // cached total remaining stock across all batches
    Batch *batches_head;
    Batch *batches_tail;
    struct Product *next;
} Product;

typedef struct CartItem {
    char pid[16];
    int qty;        // total quantity of this product in the cart (1–1,000)
    struct CartItem *next;
} CartItem;

typedef struct Cart {
    char cid[16];
    CartItem *items;
    struct Cart *next;
} Cart;

typedef struct Store {
    Product *products;
    Cart *carts;
    int product_count;      // <= 100
    int cart_count;         // <= 10
    int next_batch_id;      // starts at 1, increments globally across all imports
    int has_promo;          // 0 or 1
    char promo_a[16];       // trigger product ID A
    int promo_n;            // minimum quantity N of product A (1–100)
    char promo_b[16];       // discounted product ID B
    int promo_p;            // discount percentage P (1–99)
    int revenue;            // accumulated revenue
    int cogs;               // accumulated cost of goods sold
    int gift_cost;          // accumulated gift cost
} Store;

void clear_batches(Batch *batches);
void clear_products(Product *products);
void clear_carts(Cart *carts);
void clear_all(Store *store);

// Product and Batch
Product* add_or_get_product(Store *store, const char *pid, const char *pname);
int add_batch(Store *store, Product *product, int qty, int unit_cost);
Product* change_price(Product *products, const char *pid, int price);
Product* query(Product *products, const char *pid);
void report(const Store *store);

// Cart
void set_promo(Store *store, const char *pid_a, int n, const char *pid_b, int p);
int create_cart(Store *store, const char *cid);
int add_to_cart(Store *store, const char *cid, const char *pid, int qty);
void checkout_cart(Store *store, const char *cid);

// SAVE/LOAD
int save_store(const Store *store, const char *filename);
int load_store(Store *store, const char *filename);
#endif