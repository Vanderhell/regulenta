#ifndef REGULENTA_INPUT_MAJORITY7_BOOL_H
#define REGULENTA_INPUT_MAJORITY7_BOOL_H
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return true iff at least four of seven simultaneous inputs are true. */
bool regulenta_input_majority7_bool(bool a, bool b, bool c, bool d,
                             bool e, bool f, bool g);


#ifdef __cplusplus
} /* extern "C" */
#endif

#endif
