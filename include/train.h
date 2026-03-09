#ifndef TRAIN_H
#define TRAIN_H

#include "wagon.h"

typedef struct {
    char train_id[20];
    Wagon* first_wagon;
    int wagon_count;
} Train;

Train* createTrain(const char* id);
void addWagonToTrain(Train* train, Wagon* wagon);
void removeWagonFromTrain(Train* train, int wagon_id);
void displayTrainStatus(const Train* train);
void loadMaterialToTrain(Train* train, MaterialType materials[]);
void loadMaterialToSpecificWagon(Train* train, MaterialType materials[]);
void unloadMaterialFromTrain(Train* train);
void unloadMaterialFromSpecificWagon(Train* train);
void emptyTrain(Train* train);
void freeTrain(Train* train);

#endif // TRAIN_H