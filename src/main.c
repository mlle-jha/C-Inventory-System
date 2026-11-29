#include <stdio.h>
#include <stdlib.h>
#include "inventory.h"
#include "storage.h"

static void show_menu(void) {
    puts("\n========== INVENTORY MANAGEMENT SYSTEM ==========");
    puts("1. Add product");
    puts("2. Display inventory");
    puts("3. Search product");
    puts("4. Update product");
    puts("5. Delete product");
    puts("6. Sort by name");
    puts("7. Sort by quantity");
    puts("8. Save inventory");
    puts("0. Save and exit");
    puts("==================================================");
}

int main(void) {
    Node *inventory = NULL;
    int choice;
    int loaded = load_inventory(&inventory, DATA_FILE);

    printf("Loaded %d product(s) from %s.\n", loaded, DATA_FILE);

    for (;;) {
        show_menu();
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            puts("Please enter a number.");
            continue;
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }

        switch (choice) {
            case 1:
                add_product(&inventory);
                break;
            case 2:
                display_products(inventory);
                break;
            case 3:
                search_product(inventory);
                break;
            case 4:
                update_product(inventory);
                break;
            case 5:
                delete_product(&inventory);
                break;
            case 6:
                sort_products(&inventory, compare_by_name);
                puts("Inventory sorted by product name.");
                display_products(inventory);
                break;
            case 7:
                sort_products(&inventory, compare_by_quantity);
                puts("Inventory sorted by quantity.");
                display_products(inventory);
                break;
            case 8:
                if (save_inventory(inventory, DATA_FILE))
                    puts("Inventory saved.");
                break;
            case 0:
                if (save_inventory(inventory, DATA_FILE))
                    puts("Inventory saved. Goodbye.");
                free_inventory(&inventory);
                return 0;
            default:
                puts("Invalid option. Choose from the menu.");
        }
    }
}
