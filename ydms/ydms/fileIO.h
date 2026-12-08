#pragma once

#include <stdbool.h>

#include "supporting.h"

bool saveList(TaskList* list, char* filePath);

bool loadList(TaskList* list, char* filePath);
