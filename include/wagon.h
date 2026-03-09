#ifndef WAGON_H
#define WAGON_H

#include "material.h"

typedef struct LoadedMaterial {
    MaterialType* type;
    struct LoadedMaterial* next;
    struct LoadedMaterial* prev;
} LoadedMaterial;

typedef struct Wagon {
    int wagon_id;
    float max_weight;
    float current_weight;
    LoadedMaterial* loaded_materials;
    struct Wagon* next;
    struct Wagon* prev;
} Wagon;

Wagon* createWagon(int id, float max_weight);
void addMaterialToWagon(Wagon* wagon, MaterialType* material);
void removeMaterialFromWagon(Wagon* wagon, MaterialType* material);
void printWagon(const Wagon* wagon);

#endif // WAGON_H