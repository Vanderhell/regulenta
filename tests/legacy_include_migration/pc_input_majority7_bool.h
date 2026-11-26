#ifndef RM_INPUT_MAJORITY7_BOOL_H
#define RM_INPUT_MAJORITY7_BOOL_H
#include <stdbool.h>

/* Return true iff at least four of seven simultaneous inputs are true. */
bool pc_input_majority7_bool(bool a, bool b, bool c, bool d,
                             bool e, bool f, bool g);

#endif
