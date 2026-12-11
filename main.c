#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int main(void) {
    char command[16], file[129], line[130], pid[16], cid[16], pname[32];
    int price, qty, unit_cost, batch_count;
    FILE *fp;
    char *p1, *p2, *p3;

    Store store = {0};
    store.next_batch_id = 1;
    Product *prod;

    while (scanf("%15s", command) == 1) {
        if (strcmp(command, "IMPORT") == 0) {
            scanf("%128s", file);
            fp = fopen(file, "r");
            if (fp == NULL) {
                printf("ERR FILE_OPEN\n");
                continue;
            }

            batch_count = 0;
            while (fgets(line, sizeof(line), fp) != NULL) {
                // strcspn() searches for the first occurrence in a string (from 1st parameter) 
                // of any of the specified characters (2nd parameter), 
                // and returns the length of the string up to that point.
                line[strcspn(line, "\r\n")] = '\0';
                if (line[0] == '\0') continue;

                p1 = strstr(line, "###");
                p2 = strstr(line, "@@@");
                p3 = strstr(line, "&&&");
                if (p1 == NULL || p2 == NULL || p3 == NULL) continue;

                memset(pid, 0, sizeof(pid));
                strncpy(pid, line, (size_t)(p1 - line));

                memset(pname, 0, sizeof(pname));
                strncpy(pname, p1 + 3, (size_t)(p2 - (p1 + 3)));

                qty = atoi(p2 + 3);
                unit_cost = atoi(p3 + 3);

                prod = add_or_get_product(&store, pid, pname);
                if (prod != NULL && add_batch(&store, prod, qty, unit_cost)) {
                    batch_count++;
                }
            }
            fclose(fp);
            printf("OK IMPORT %d\n", batch_count);

        } else if (strcmp(command, "PRICE") == 0) {
            scanf("%15s %d", pid, &price);  // max 15 characters; appends '\0' in the end
            prod = change_price(store.products, pid, price);
            if (prod == NULL) {
                printf("ERR NO_PRODUCT\n");
            } else {
                printf("OK PRICE %s %d\n", prod->pid, prod->price);
            }

        } else if (strcmp(command, "PROMO") == 0) {
            // PROMO <A> <N> <B> <P>
            char pid_a[16], pid_b[16];
            int n, p;
            scanf("%15s %d %15s %d", pid_a, &n, pid_b, &p);
            set_promo(&store, pid_a, n, pid_b, p);
            printf("OK PROMO\n");
        } else if (strcmp(command, "CART") == 0) {
            // CART <cid>
            char cid[16];
            scanf("%15s", cid);
            if (create_cart(&store, cid)) {
                printf("OK CART %s\n", cid);
            }
            
        } else if (strcmp(command, "ADD") == 0) {
            // TODO: ADD <cid> <pid> <qty>
            scanf("%15s %15s %d", cid, pid, &qty);
            int res = add_to_cart(&store, cid, pid, qty);
            if (res == -1) {
                printf("ERR NO_CART\n");
            } else if (res == -2) {
                printf("ERR NO_PRODUCT\n");
            } else {
                printf("OK ADD %s %s %d\n", cid, pid, res);
            }
        } else if (strcmp(command, "CHECKOUT") == 0) {
            // TODO: CHECKOUT <cid>
            char cid[16];
            scanf("%15s", cid);
            checkout_cart(&store, cid);
        } else if (strcmp(command, "QUERY") == 0) {
            scanf("%15s", pid);
            prod = query(store.products, pid);
            if (prod == NULL) {
                printf("ERR NO_PRODUCT\n");
            } else {
                if (prod->price == 0) {
                    printf("QUERY %s %s price=none stock=%d\n", prod->pid, prod->pname, prod->stock);
                } else {
                    printf("QUERY %s %s price=%d stock=%d\n", prod->pid, prod->pname, prod->price, prod->stock);
                }
                for (Batch *b = prod->batches_head; b != NULL; b = b->next) {
                    printf("  #%d qty=%d cost=%d\n", b->batch_id, b->qty, b->unit_cost);
                }
            }

        } else if (strcmp(command, "REPORT") == 0) {
            report(&store);

        } else if (strcmp(command, "SAVE") == 0) {
            // TODO: SAVE <file>
            scanf("%128s", file);
            if (save_store(&store, file)) {
                printf("OK SAVE\n");
            } else {
                printf("ERR FILE_OPEN\n");
            }
        } else if (strcmp(command, "LOAD") == 0) {
            // TODO: LOAD <file>
            scanf("%128s", file);
            if (load_store(&store, file)) {
                printf("OK LOAD\n");
            } else {
                printf("ERR FILE_OPEN\n");
            }
        } else if (strcmp(command, "QUIT") == 0) {
            clear_all(&store);
            printf("BYE\n");
            break;
        }
    }

    return 0;
}