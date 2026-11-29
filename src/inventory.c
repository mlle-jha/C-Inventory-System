#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "inventory.h"

static void read_line(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

static int read_int(const char *prompt, int *value) {
    char line[100], extra;
    read_line(prompt, line, sizeof line);
    return sscanf(line, " %d %c", value, &extra) == 1;
}

static int read_double(const char *prompt, double *value) {
    char line[100], extra;
    read_line(prompt, line, sizeof line);
    return sscanf(line, " %lf %c", value, &extra) == 1;
}

static const char *category_name(Category category) {
    switch (category) {
        case CATEGORY_SCHOOL: return "School";
        case CATEGORY_ELECTRONICS: return "Electronics";
        default: return "Other";
    }
}

static Category read_category(void) {
    int choice;
    puts("1. School  2. Electronics  3. Other");
    while (!read_int("Category: ", &choice) || choice < 1 || choice > 3) {
        puts("Enter 1, 2, or 3.");
    }
    return (Category)choice;
}

static Node *find_node(const Node *head, int id) {
    while (head != NULL) {
        if (head->product.id == id) return (Node *)head;
        head = head->next;
    }
    return NULL;
}

int product_exists(const Node *head, int id) {
    return find_node(head, id) != NULL;
}

int get_next_id(const Node *head) {
    int highest = 0;
    while (head != NULL) {
        if (head->product.id > highest) highest = head->product.id;
        head = head->next;
    }
    return highest + 1;
}

void add_product(Node **head) {
    Product product;
    Node *new_node;
    char name[NAME_LENGTH];

    product.id = get_next_id(*head);
    read_line("Product name: ", name, sizeof name);
    if (name[0] == '\0' || strchr(name, '|') != NULL) {
        puts("Name cannot be empty or contain '|'.");
        return;
    }

    strncpy(product.name, name, sizeof product.name - 1);
    product.name[sizeof product.name - 1] = '\0';

    if (!read_int("Quantity: ", &product.quantity) || product.quantity < 0) {
        puts("Invalid quantity.");
        return;
    }
    if (!read_double("Unit price: ", &product.price) || product.price < 0.0) {
        puts("Invalid price.");
        return;
    }
    product.category = read_category();

    new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        perror("Unable to allocate memory");
        return;
    }

    new_node->product = product;
    new_node->next = *head;
    *head = new_node;

    printf("Product added. Assigned ID: %d\n", product.id);
}

void display_products(const Node *head) {
    if (head == NULL) {
        puts("Inventory is empty.");
        return;
    }

    printf("\n%-5s %-24s %-10s %-12s %-15s\n",
           "ID", "NAME", "QUANTITY", "PRICE", "CATEGORY");
    puts("---------------------------------------------------------------------");

    while (head != NULL) {
        printf("%-5d %-24.24s %-10d $%-11.2f %-15s\n",
               head->product.id, head->product.name,
               head->product.quantity, head->product.price,
               category_name(head->product.category));
        head = head->next;
    }
}

void search_product(const Node *head) {
    int id;
    if (!read_int("Enter product ID: ", &id)) {
        puts("Invalid ID.");
        return;
    }

    const Node *found = find_node(head, id);
    if (found == NULL) {
        puts("Product not found.");
        return;
    }

    printf("Found: ID %d | %s | Quantity: %d | Price: $%.2f | %s\n",
           found->product.id, found->product.name,
           found->product.quantity, found->product.price,
           category_name(found->product.category));
}

void update_product(Node *head) {
    int id, quantity;
    double price;

    if (!read_int("Enter product ID to update: ", &id)) {
        puts("Invalid ID.");
        return;
    }

    Node *found = find_node(head, id);
    if (found == NULL) {
        puts("Product not found.");
        return;
    }

    printf("Updating %s\n", found->product.name);
    if (!read_int("New quantity: ", &quantity) || quantity < 0 ||
        !read_double("New unit price: ", &price) || price < 0.0) {
        puts("Invalid input. No changes were made.");
        return;
    }

    found->product.quantity = quantity;
    found->product.price = price;
    puts("Product updated.");
}

void delete_product(Node **head) {
    int id;
    if (!read_int("Enter product ID to delete: ", &id)) {
        puts("Invalid ID.");
        return;
    }

    Node *current = *head;
    Node *previous = NULL;

    while (current != NULL && current->product.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        puts("Product not found.");
        return;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
    puts("Product deleted and memory released.");
}

int compare_by_name(const Product *a, const Product *b) {
    return strcmp(a->name, b->name);
}

int compare_by_quantity(const Product *a, const Product *b) {
    if (a->quantity < b->quantity) return -1;
    if (a->quantity > b->quantity) return 1;
    return 0;
}

void sort_products(Node **head, ProductComparator compare) {
    if (head == NULL || *head == NULL || (*head)->next == NULL) return;

    Node *current = *head;
    Node *sorted = NULL;

    while (current != NULL) {
        Node *next = current->next;

        if (sorted == NULL || compare(&current->product, &sorted->product) < 0) {
            current->next = sorted;
            sorted = current;
        } else {
            Node *position = sorted;
            while (position->next != NULL &&
                   compare(&current->product, &position->next->product) >= 0) {
                position = position->next;
            }
            current->next = position->next;
            position->next = current;
        }
        current = next;
    }

    *head = sorted;
}

void free_inventory(Node **head) {
    Node *current = *head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}
