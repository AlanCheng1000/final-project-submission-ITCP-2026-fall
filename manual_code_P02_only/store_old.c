#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "store.h"

// Type definitions and function prototypes are in store.h.
// In main.c, an instance of struct Store should be instantiated.
// This file includes the implememntation of methods needed to organize the store.
// Including: adding/deleting products or carts, checkout a cart, produce reciepts/reports, clearing out all allocated space of products and carts, etc.


void clear_products(Product *products){
    if(products == NULL) return;

    Product *prev = NULL, *cur = products;
    while(cur != NULL){
        if(prev) free(prev);
        prev = cur;
        cur = cur->next;
    }
    if(prev) free(prev);
    return;
}

void clear_cart(Cart *carts){
    if(carts == NULL) return;

    Cart *prev = NULL, *cur = carts;
    while(cur != NULL){
        if(prev) free(prev);
        prev = cur;
        cur = cur->next;
    }
    if(prev) free(prev);
    return;
}

void clear_all(Store *store){
    // store does NOT need to be freed
    clear_products(store->products);
    clear_cart(store->carts);
}

Product* add_product(Store *store, Product *products){
    // return NULL whe fails
    // adds a product and increment product_count
    if(store == NULL || store->product_count >= 100 || products == NULL) return NULL;

    if(store->products == NULL){
        // store has no products yet
        products->next = NULL;
        store->products = products;
        store->product_count = 1;
        return store->products;
    }

    Product *prev = NULL, *cur = store->products;
    while(cur != NULL && strcmp((const char*)products->pid, (const char*)cur->pid) > 0){
        prev = cur;
        cur = cur->next;
    }
    if(cur == NULL){
        // add in tail
        prev->next = products;
        products->next = NULL;
        store->product_count++;
        return prev->next;
    }else if(strcmp((const char*)products->pid, (const char*)cur->pid) == 0){
        // duplicate, increment only

    }else if(prev == NULL){
        // add in head
        products->next = cur;
        store->products = products;
        store->product_count++;
        return store->products;
    }else{
        // insert within prev and cur
        prev->next = products;
        products->next = cur;
        store->product_count++;
        return prev->next;
    }
    return NULL;
}

Product* change_price(Product *products, const char *pid, int price){
    // return NULL when fails
    if(products == NULL) return NULL;

    while(products != NULL && strcmp((const char*)products->pid, pid) != 0){
        products = products->next;
    }
    if(products == NULL) return NULL;
    
    // found
    products->price = price;
    return products;
}

Product* query(Product *products, const char *pid){
    // return NULL when fails
    if(products == NULL) return NULL;

    while(products != NULL && strcmp((const char*)products->pid, pid) != 0){
        products = products->next;
    }
    if(products == NULL) return NULL;
    
    // found
    return products;
}

void report(const Store *store){
    // format:
    // REPORT
    //   <pid> stock=<stock> value=<value>
    //   ...
    // REVENUE <revenue>
    // COGS <cogs>
    // GIFTCOST <gift_cost>
    // PROFIT <profit>
    printf("REPORT\n");

    // report each product
    Product *products = store->products;
    while(products != NULL){
        printf("  %s stock=%d value=%d\n", products->pid, products->stock, products->unit_cost * products->stock);
        products = products->next;
    }

    // TODO
    printf("REVENUE %d\n", 0);
    printf("COGS %d\n", 0);
    printf("GIFTCOST %d\n", 0);
    printf("PROFIT %d\n", 0);
}