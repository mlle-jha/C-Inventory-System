#ifndef INVENTORY_H
#define INVENTORY_H

#include <stddef.h>

#define NAME_LENGTH 60
#define DATA_FILE "inventory.txt"

typedef enum {
    CATEGORY_SCHOOL = 1,
    CATEGORY_ELECTRONICS,
    CATEGORY_OTHER
} Category;

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int quantity;
    double price;
    Category category;
} Product;

typedef struct Node {
    Product product;
    struct Node *next;
} Node;

typedef int (*ProductComparator)(const Product *, const Product *);

void add_product(Node **head);
void display_products(const Node *head);
void search_product(const Node *head);
void update_product(Node *head);
void delete_product(Node **head);
void sort_products(Node **head, ProductComparator compare);
void free_inventory(Node **head);

int compare_by_name(const Product *a, const Product *b);
int compare_by_quantity(const Product *a, const Product *b);
int product_exists(const Node *head, int id);
int get_next_id(const Node *head);

#endif
