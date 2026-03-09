#include <stdio.h>
#include <stdlib.h>
#include "wagon.h"

Wagon* createWagon(int id, float max_weight) {
    Wagon* wagon = (Wagon*)malloc(sizeof(Wagon));
    if (wagon) {
        wagon->wagon_id = id;
        wagon->max_weight = max_weight;
        wagon->current_weight = 0.0;
        wagon->loaded_materials = NULL;
        wagon->next = NULL;
        wagon->prev = NULL;
    }
    return wagon;
}

void addMaterialToWagon(Wagon* wagon, MaterialType* material) {
    if (wagon->current_weight + material->weight <= wagon->max_weight) {
        LoadedMaterial* new_material = (LoadedMaterial*)malloc(sizeof(LoadedMaterial));
        if (new_material) {
            new_material->type = material;
            new_material->next = wagon->loaded_materials;
            new_material->prev = NULL;
            if (wagon->loaded_materials) {
                wagon->loaded_materials->prev = new_material;
            }
            wagon->loaded_materials = new_material;
            wagon->current_weight += material->weight;
            material->loaded++;
        }
    }
}

void removeMaterialFromWagon(Wagon* wagon, MaterialType* material) {
    LoadedMaterial* current = wagon->loaded_materials;
    while (current) {
        if (current->type == material) {
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                wagon->loaded_materials = current->next;
            }
            if (current->next) {
                current->next->prev = current->prev;
            }
            wagon->current_weight -= material->weight;
            material->loaded--;
            free(current);
            return;
        }
        current = current->next;
    }
}

void printWagon(const Wagon* wagon) {
    printf("Wagon ID: %d, Max Weight: %.2f kg, Current Weight: %.2f kg\n",
           wagon->wagon_id, wagon->max_weight, wagon->current_weight);
    LoadedMaterial* current = wagon->loaded_materials;
    while (current) {
        printf("  - Loaded: %s (%.2f kg)\n", current->type->name, current->type->weight);
        current = current->next;
    }
}