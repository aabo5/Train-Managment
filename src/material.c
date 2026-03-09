#include <stdio.h>
#include "material.h"

void displayMaterialStatus(const MaterialType materials[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Material: %s, Weight: %.2f kg, Quantity: %d, Loaded: %d\n",
               materials[i].name, materials[i].weight, materials[i].quantity, materials[i].loaded);
    }
}