/* Build-time switches for the Toddler Time exploration. */
#pragma once

#include "stage.h"

/* -1 uses the persisted setting; 0..4 pins a stage for screenshots. */
#define TT_STAGE_OVERRIDE -1

/* A fresh install starts at half hours. */
#define TT_STAGE_DEFAULT STAGE_HALF
