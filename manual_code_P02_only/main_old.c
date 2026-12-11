#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int main(){
    char command[16], file[21], line[130], qty_str[12], unit_cost_str[12], pid[16];  //, cid[16], A[16], B[16];
    int price, batch_count;  //, N, P;
    FILE *fp;

    // str poiner
    char *result1, *result2;

    // keep current promo pid
    // char promo_pid[16];
    // int promo_percentage;

    // structs
    Store store = {NULL, NULL, 0, 0, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0", 100};
    Product *new_product, *return_product;

    while(1){
        memset(command, '\0', 16);
        if(scanf("%s", &command[0]) != 1){
            clear_all(&store);
            printf("ERR UNEXPECTED_EXIT\n");
            break;
        }

        if(command[0] == 'I'){
            batch_count = 0;
            // IMPORT <file> 
            memset(file, '\0', 21);
            scanf("%s", &file[0]);  // read file name

            fp = fopen((const char *)file, "r");  // open an existing file for read
            if(fp == NULL){
                printf("ERR FILE_OPEN\n");
                break;
            }

            memset(line, '\0', 130);
            while(fgets(line, 129, fp) != NULL){
                // allocate a new product
                new_product = (Product *)malloc(sizeof(Product));
                if(new_product == NULL){
                    printf("DEBUG: malloc failed\n");
                    break;
                }
                new_product->price = 0;  // 0 means not assigned

                // format: <pid>###<name>@@@<qty>&&&<unit_cost>
                // use: strstr(), strcpy(), ...
                result1 = strstr(line, "\n");
                if(result1) *result1 = '\0';  // remove trailing '\n' (none if meet EOF)

                // copy parameters
                result1 = strstr(line, "###");
                memset(new_product->pid, '\0', 16);
                strncpy(new_product->pid, line, (size_t)(result1 - line));

                result2 = strstr(line, "@@@");
                memset(new_product->pname, '\0', 32);
                strncpy(new_product->pname, result1 + 3, (size_t)(result2 - (result1 + 3)));

                result1 = strstr(line, "&&&");
                memset(qty_str, '\0', 12);
                strncpy(qty_str, result2 + 3, (size_t)(result1 - (result2 + 3)));
                sscanf(qty_str, "%d", &(new_product->qty));
                new_product->stock = new_product->qty;

                memset(unit_cost_str, '\0', 12);
                strncpy(unit_cost_str, result1 + 3, (size_t)(strlen(line) - (result1 - line + 3)));
                sscanf(unit_cost_str, "%d", &(new_product->unit_cost));

                return_product = add_product(&store, new_product);
                if(return_product == NULL){
                    // failed, abandon
                    free(new_product);
                }else{
                    batch_count++;
                    return_product->batch_id = batch_count;  // assign batch id
                }
            }
            fclose(fp);
            printf("OK IMPORT %d\n", batch_count);
        }else if(command[0] == 'P' && command[2] == 'I'){
            // PRICE <pid> <price> 
            memset(pid, '\0', 16);
            scanf("%s", &pid[0]);
            scanf("%d", &price);

            // TODO: change price
            return_product = change_price(store.products, pid, price);
            if(return_product == NULL){
                // failed, abandon
                printf("ERR NO_PRODUCT\n");
            }else{
                printf("OK PRICE %s %d\n", return_product->pid, return_product->price);
            }
        }else if(command[0] == 'P' && command[2] == 'O'){
            // PROMO <A> <N> <B> <P>
        }else if(command[0] == 'C' && command[1] == 'A'){
            // CART <cid>
        }else if(command[0] == 'A'){
            // ADD <cid> <pid> <qty> 
        }else if(command[0] == 'C' && command[1] == 'H'){
            // CHECKOUT <cid>
        }else if(command[0] == 'Q' && command[2] == 'E'){
            // QUERY <pid>
            memset(pid, '\0', 16);
            scanf("%s", &pid[0]);

            return_product = query(store.products, pid);
            if(return_product == NULL){
                printf("ERR NO_PRODUCT\n");
            }else{
                if(return_product->price == 0){
                    printf("QUERY %s %s price=none stock=%d\n", return_product->pid, return_product->pname, return_product->stock);
                }else{
                    printf("QUERY %s %s price=%d stock=%d\n", return_product->pid, return_product->pname, return_product->price, return_product->stock);
                }
            
                if(return_product->stock > 0){
                    printf("  #%d qty=%d cost=%d\n", return_product->batch_id, return_product->qty, return_product->unit_cost);
                }
            }
        }else if(command[0] == 'R'){
            // REPORT
            report((const Store *)&store);
        }else if(command[0] == 'S'){
            // SAVE <file>
        }else if(command[0] == 'L'){
            // LOAD <file> 
        }else if(command[0] == 'Q' && command[2] == 'I'){
            // QUIT 
            // free all
            clear_all(&store);
            printf("BYE\n");
            break;
        }
    }
    
    return 0;
}