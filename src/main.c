#include <stdio.h>
#include <stdlib.h>
#include "train.h"
#include "wagon.h"
#include "material.h"
#include "file_ops.h"
#include "utils.h"

void displayMenu() {
    printf("\n=== Train Loading Management System ===\n");
    printf("1. Load train status from file\n");
    printf("2. Load material, starting from the first suitable wagon\n");
    printf("3. Load material to specific wagon\n");
    printf("4. Unload material, starting from the first suitable wagon\n");
    printf("5. Unload material from specific wagon\n");
    printf("6. Display train status\n");
    printf("7. Display materials status\n");
    printf("8. Empty train\n");
    printf("9. Save train status to file\n");
    printf("10. Exit\n");
    printf("Select an option: ");
}

int main() {
    Train *train = createTrain("T123");
    MaterialType materials[3] = {
        {"Large Box", 200.0, 50, 0},
        {"Medium Box", 150.0, 50, 0},
        {"Small Box", 100.0, 50, 0}
    };

    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                loadTrainStatusFromFile(train, materials, "data/train_status.txt");
                break;
            case 2:
                loadMaterialToTrain(train, materials);
                break;
            case 3:
                loadMaterialToSpecificWagon(train, materials);
                break;
            case 4:
                unloadMaterialFromTrain(train);
                break;
            case 5:
                unloadMaterialFromSpecificWagon(train);
                break;
            case 6:
                displayTrainStatus(train);
                break;
            case 7:
                displayMaterialStatus(materials, 3);
                break;
            case 8:
                emptyTrain(train);
                break;
            case 9:
                saveTrainStatusToFile(train, materials, "data/train_status.txt");
                break;
            case 10:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 10);

    freeTrain(train);
    return 0;
}
