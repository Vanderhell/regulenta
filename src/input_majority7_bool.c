#include <regulenta/input_majority7_bool.h>

bool regulenta_input_majority7_bool(bool a, bool b, bool c, bool d,
                             bool e, bool f, bool g)
{
    return (unsigned)a + (unsigned)b + (unsigned)c + (unsigned)d +
           (unsigned)e + (unsigned)f + (unsigned)g >= 4u;
}
