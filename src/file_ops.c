#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_ops.h"
#include "train.h"
#include "wagon.h"
#include "material.h"

void loadTrainStatusFromFile(Train* train, MaterialType materials[], const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    // Clear existing train state before loading
    emptyTrain(train);

    Wagon* lastWagon = NULL; // Track the most recently parsed wagon

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "TRAIN:", 6) == 0) {
            // Parse train information
            char id[20];
            sscanf(line, "TRAIN:%19[^:]:%*d", id); // Ignore wagon_count; addWagonToTrain will track it
            strncpy(train->train_id, id, 19);
            train->train_id[19] = '\0';
            printf("Loaded Train: ID = %s\n", train->train_id);
        } else if (strncmp(line, "MATERIALS:", 10) == 0) {
            // Skip header line
        } else if (strncmp(line, "M:", 2) == 0) {
            // Parse material information — format: M:Name:Weight:Quantity:Loaded
            char name[50];
            float weight;
            int quantity, loaded;
            sscanf(line, "M:%49[^:]:%f:%d:%d", name, &weight, &quantity, &loaded);
            for (int i = 0; i < 3; i++) {
                if (strcmp(materials[i].name, name) == 0) {
                    materials[i].quantity = quantity;
                    materials[i].loaded = loaded;
                    printf("Loaded Material: %s, Weight = %.2f kg, Quantity = %d, Loaded = %d\n",
                           materials[i].name, materials[i].weight, materials[i].quantity, materials[i].loaded);
                    break;
                }
            }
        } else if (strncmp(line, "WAGON:", 6) == 0) {
            // Parse wagon information
            int id;
            float max_weight, current_weight;
            sscanf(line, "WAGON:%d:%f:%f", &id, &max_weight, &current_weight);
            Wagon* wagon = createWagon(id, max_weight);
            wagon->current_weight = current_weight;
            addWagonToTrain(train, wagon);
            lastWagon = wagon; // Track this as the current wagon for subsequent L: lines
            printf("Loaded Wagon: ID = %d, Max Weight = %.2f kg, Current Weight = %.2f kg\n",
                   wagon->wagon_id, wagon->max_weight, wagon->current_weight);
        } else if (strncmp(line, "L:", 2) == 0) {
            // Parse loaded material in the most recently loaded wagon
            if (!lastWagon) {
                printf("Warning: Found loaded material but no wagon context.\n");
                continue;
            }
            char name[50];
            sscanf(line, "L:%49[^\n]", name);
            for (int i = 0; i < 3; i++) {
                if (strcmp(materials[i].name, name) == 0) {
                    // Link material to wagon without modifying weight (already accounted for)
                    LoadedMaterial* new_material = (LoadedMaterial*)malloc(sizeof(LoadedMaterial));
                    if (new_material) {
                        new_material->type = &materials[i];
                        new_material->next = lastWagon->loaded_materials;
                        new_material->prev = NULL;
                        if (lastWagon->loaded_materials) {
                            lastWagon->loaded_materials->prev = new_material;
                        }
                        lastWagon->loaded_materials = new_material;
                    }
                    printf("Loaded Material into Wagon %d: %s (%.2f kg)\n",
                           lastWagon->wagon_id, materials[i].name, materials[i].weight);
                    break;
                }
            }
        }
    }

    fclose(file);
}

void saveTrainStatusToFile(const Train* train, const MaterialType materials[], const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    fprintf(file, "TRAIN:%s:%d\n", train->train_id, train->wagon_count);
    fprintf(file, "MATERIALS:3\n");

    for (int i = 0; i < 3; i++) {
        fprintf(file, "M:%s:%.2f:%d:%d\n", materials[i].name, materials[i].weight, materials[i].quantity, materials[i].loaded);
    }

    Wagon* current = train->first_wagon;
    while (current) {
        fprintf(file, "WAGON:%d:%.2f:%.2f\n", current->wagon_id, current->max_weight, current->current_weight);
        LoadedMaterial* loaded = current->loaded_materials;
        while (loaded) {
            fprintf(file, "L:%s\n", loaded->type->name);
            loaded = loaded->next;
        }
        current = current->next;
    }

    fclose(file);
}