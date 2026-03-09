#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "train.h"
#include "wagon.h"
#include "material.h"

Train* createTrain(const char* id) {
    Train* train = (Train*)malloc(sizeof(Train));
    if (train) {
        strncpy(train->train_id, id, 19);
        train->train_id[19] = '\0';
        train->first_wagon = NULL;
        train->wagon_count = 0;
    }
    return train;
}

void addWagonToTrain(Train* train, Wagon* wagon) {
    if (!train->first_wagon) {
        train->first_wagon = wagon;
    } else {
        Wagon* current = train->first_wagon;
        while (current->next) {
            current = current->next;
        }
        current->next = wagon;
        wagon->prev = current;
    }
    train->wagon_count++;
}

void removeWagonFromTrain(Train* train, int wagon_id) {
    Wagon* current = train->first_wagon;
    while (current) {
        if (current->wagon_id == wagon_id) {
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                train->first_wagon = current->next;
            }
            if (current->next) {
                current->next->prev = current->prev;
            }
            free(current);
            train->wagon_count--;
            return;
        }
        current = current->next;
    }
}

void displayTrainStatus(const Train* train) {
    printf("Train ID: %s, Wagon Count: %d\n", train->train_id, train->wagon_count);
    Wagon* current = train->first_wagon;
    while (current) {
        printWagon(current);
        current = current->next;
    }
}

void loadMaterialToTrain(Train* train, MaterialType materials[]) {
    int materialIndex;
    printf("Select material to load:\n");
    printf("1. Large Box (200 kg)\n");
    printf("2. Medium Box (150 kg)\n");
    printf("3. Small Box (100 kg)\n");
    scanf("%d", &materialIndex);
    materialIndex--;

    if (materialIndex < 0 || materialIndex > 2) {
        printf("Invalid material selection.\n");
        return;
    }

    int quantity;
    printf("Enter quantity to load: ");
    scanf("%d", &quantity);

    if (quantity <= 0 || quantity > materials[materialIndex].quantity - materials[materialIndex].loaded) {
        printf("Invalid quantity.\n");
        return;
    }

    Wagon* current = train->first_wagon;
    while (quantity > 0) {
        if (!current) {
            // Create a new wagon if no suitable wagon exists
            Wagon* newWagon = createWagon(train->wagon_count + 1, 1000.0);
            addWagonToTrain(train, newWagon);
            current = newWagon;
        }

        if (current->current_weight + materials[materialIndex].weight <= current->max_weight) {
            addMaterialToWagon(current, &materials[materialIndex]);
            quantity--;
        } else {
            current = current->next;
        }
    }
}

void loadMaterialToSpecificWagon(Train* train, MaterialType materials[]) {
    int wagonId;
    printf("Enter wagon ID: ");
    scanf("%d", &wagonId);

    Wagon* current = train->first_wagon;
    while (current && current->wagon_id != wagonId) {
        current = current->next;
    }

    if (!current) {
        printf("Wagon not found.\n");
        return;
    }

    int materialIndex;
    printf("Select material to load:\n");
    printf("1. Large Box (200 kg)\n");
    printf("2. Medium Box (150 kg)\n");
    printf("3. Small Box (100 kg)\n");
    scanf("%d", &materialIndex);
    materialIndex--;

    if (materialIndex < 0 || materialIndex > 2) {
        printf("Invalid material selection.\n");
        return;
    }

    int quantity;
    printf("Enter quantity to load: ");
    scanf("%d", &quantity);

    if (quantity <= 0 || quantity > materials[materialIndex].quantity - materials[materialIndex].loaded) {
        printf("Invalid quantity.\n");
        return;
    }

    while (quantity > 0 && current) {
        if (current->current_weight + materials[materialIndex].weight <= current->max_weight) {
            addMaterialToWagon(current, &materials[materialIndex]);
            quantity--;
        } else {
            current = current->next;
        }
    }

    if (quantity > 0) {
        printf("Not all materials could be loaded. Remaining: %d\n", quantity);
    }
}

void unloadMaterialFromTrain(Train* train) {
    int materialIndex;
    printf("Select material to unload:\n");
    printf("1. Large Box (200 kg)\n");
    printf("2. Medium Box (150 kg)\n");
    printf("3. Small Box (100 kg)\n");
    scanf("%d", &materialIndex);
    materialIndex--;

    if (materialIndex < 0 || materialIndex > 2) {
        printf("Invalid material selection.\n");
        return;
    }

    int quantity;
    printf("Enter quantity to unload: ");
    scanf("%d", &quantity);

    if (quantity <= 0 || quantity > train->first_wagon->loaded_materials->type->loaded) {
        printf("Invalid quantity.\n");
        return;
    }

    Wagon* current = train->first_wagon;
    while (quantity > 0 && current) {
        removeMaterialFromWagon(current, &train->first_wagon->loaded_materials->type[materialIndex]);
        quantity--;
        if (current->current_weight == 0) {
            removeWagonFromTrain(train, current->wagon_id);
        }
        current = current->next;
    }
}

void unloadMaterialFromSpecificWagon(Train* train) {
    int wagonId;
    printf("Enter wagon ID: ");
    scanf("%d", &wagonId);

    Wagon* current = train->first_wagon;
    while (current && current->wagon_id != wagonId) {
        current = current->next;
    }

    if (!current) {
        printf("Wagon not found.\n");
        return;
    }

    int materialIndex;
    printf("Select material to unload:\n");
    printf("1. Large Box (200 kg)\n");
    printf("2. Medium Box (150 kg)\n");
    printf("3. Small Box (100 kg)\n");
    scanf("%d", &materialIndex);
    materialIndex--;

    if (materialIndex < 0 || materialIndex > 2) {
        printf("Invalid material selection.\n");
        return;
    }

    int quantity;
    printf("Enter quantity to unload: ");
    scanf("%d", &quantity);

    if (quantity <= 0 || quantity > current->loaded_materials->type->loaded) {
        printf("Invalid quantity.\n");
        return;
    }

    while (quantity > 0 && current) {
        removeMaterialFromWagon(current, &current->loaded_materials->type[materialIndex]);
        quantity--;
        if (current->current_weight == 0) {
            removeWagonFromTrain(train, current->wagon_id);
        }
        current = current->next;
    }
}

void emptyTrain(Train* train) {
    Wagon* current = train->first_wagon;
    while (current) {
        Wagon* next = current->next;
        free(current);
        current = next;
    }
    train->first_wagon = NULL;
    train->wagon_count = 0;
}

void freeTrain(Train* train) {
    emptyTrain(train);
    free(train);
}