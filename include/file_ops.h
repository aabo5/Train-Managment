#ifndef FILE_OPS_H
#define FILE_OPS_H

#include "train.h"
#include "material.h"

void loadTrainStatusFromFile(Train* train, MaterialType materials[], const char* filename);
void saveTrainStatusToFile(const Train* train, const MaterialType materials[], const char* filename);

#endif // FILE_OPS_H