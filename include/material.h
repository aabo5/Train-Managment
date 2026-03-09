#ifndef MATERIAL_H
#define MATERIAL_H

typedef struct {
    char name[50];
    float weight;
    int quantity;
    int loaded;
} MaterialType;

void displayMaterialStatus(const MaterialType materials[], int count);

#endif // MATERIAL_H