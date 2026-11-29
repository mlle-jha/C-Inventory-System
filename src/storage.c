#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"
#include <inventory.h>

int load_inventory(Node **head, const char *filename) {
    FILE *file = fopen(filename, "r");
    char line[256];
    int loaded = 0;

    if (file == NULL) {
        /* A missing data file is normal on the first run. */
        return 0;
    }

    while (fgets(line, sizeof line, file) != NULL) {
        Product product;
        int category, fields;
        char *newline = strchr(line, '\n');
        if (newline != NULL) *newline = '\0';

        fields = sscanf(line, "%d|%59[^|]|%d|%lf|%d",
                        &product.id, product.name, &product.quantity,
                        &product.price, &category);

        if (fields != 5 || product.id <= 0 || product.quantity < 0 ||
            product.price < 0.0 || category < 1 || category > 3 ||
            product_exists(*head, product.id)) {
            continue;
        }

        product.category = (Category)category;
        Node *node = malloc(sizeof *node);
        if (node == NULL) {
            perror("Unable to allocate memory while loading");
            break;
        }

        node->product = product;
        node->next = *head;
        *head = node;
        loaded++;
    }

    if (ferror(file)) perror("Error while reading inventory file");
    fclose(file);
    return loaded;
}

int save_inventory(const Node *head, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Unable to open inventory file for writing");
        return 0;
    }

    while (head != NULL) {
        const Product *p = &head->product;
        if (fprintf(file, "%d|%s|%d|%.2f|%d\n",
                    p->id, p->name, p->quantity, p->price,
                    (int)p->category) < 0) {
            perror("Error writing inventory file");
            fclose(file);
            return 0;
        }
        head = head->next;
    }

    if (fclose(file) != 0) {
        perror("Error closing inventory file");
        return 0;
    }
    return 1;
}
