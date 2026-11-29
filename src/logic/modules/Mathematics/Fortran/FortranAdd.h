#ifndef FORTRANADD_H
#define FORTRANADD_H

#include "f90module.h"

namespace __f90__
{
    static float __f90_add(float a, float b)
    {
        return fortran_add_func(&a, &b);
    }
}

#endif // FORTRANADD_H