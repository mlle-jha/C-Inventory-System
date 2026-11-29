#ifndef STORAGE_H
#define STORAGE_H

#include "inventory.h"

int load_inventory(Node **head, const char *filename);
int save_inventory(const Node *head, const char *filename);

#endif
