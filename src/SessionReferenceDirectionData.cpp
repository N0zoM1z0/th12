#include "SessionReferenceActive.hpp"

// Idle, up/down, left/right, then the four diagonal directions.
const int g_ReferenceMoveDirections[18] = {
    0, 0, 0, -1, 0, 1, -1, 0, 1, 0,
    -1, -1, 1, -1, -1, 1, 1, 1
};
