#ifndef MATHMODULECONFIG_H
#define MATHMODULECONFIG_H

#include <string>
#include <windows.h>

inline HMODULE LoadMathModuleDll(const char *dll_name)
{
    char executable_path[MAX_PATH];
    const DWORD path_length = GetModuleFileNameA(
        nullptr, executable_path, static_cast<DWORD>(sizeof(executable_path)));
    if (path_length == 0)
    {
        return nullptr;
    }
    if (path_length >= sizeof(executable_path))
    {
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return nullptr;
    }

    std::string dll_path(executable_path, path_length);
    const size_t separator = dll_path.find_last_of("\\/");
    if (separator == std::string::npos)
    {
        SetLastError(ERROR_PATH_NOT_FOUND);
        return nullptr;
    }

    dll_path.resize(separator + 1);
    dll_path += "dll\\";
    dll_path += dll_name;
    if (dll_path.size() >= sizeof(executable_path))
    {
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return nullptr;
    }

    return LoadLibraryA(dll_path.c_str());
}

#include "MathModules/SvdModule.h"
#include "MathModules/IntegralModule.h"
#include "MathModules/DoubleIntegralEx1.h"
#include "MathModules/DoubleIntegralFast.h"
#include "MathModules/TripleIntegralIntEx1.h"
#include "MathModules/TripleIntegralIntFast.h"
#include "MathModules/TetraIntegralIntEx1.h"
#include "MathModules/TetraIntegralIntFast.h"
#include "MathModules/PentaIntegralIntEx1.h"
#include "MathModules/LinearEquation.h"
#include "MathModules/ARM64Add.h"
#include "MathModules/ARM64Factorial.h"
#include "MathModules/ARM64Mobius.h"
#include "MathModules/ARM64Gamma.h"
#include "MathModules/ARM64Phi.h"
#include "MathModules/ARM64ExtGCD.h"
#include "MathModules/ARM64StandardDeviation.h"
#include "MathModules/ARM64Move.h"
#include "MathModules/ARM64Quartile.h"
#include "MathModules/ARM64Covariance.h"
#include "MathModules/ARM64CorrelationCoefficient.h"
#include "MathModules/ARM64QuarticEquation.h"
#include "MathModules/ARM64NormalDistributionPDF.h"
#include "MathModules/ARM64NormalDistributionCDF.h"
#include "MathModules/ARM64PoissonDistributionPMF.h"
#include "MathModules/ARM64GammaDistribution.h"
#include "MathModules/ARM64BetaDistribution.h"
#include "MathModules/ARM64MathChiSquaredDistribution.h"
#include "MathModules/ARM64TDistribution.h"
#include "MathModules/ARM64FDistribution.h"
#include "MathModules/ARM64MathNewtonMethod.h"
#include "MathModules/ARM64MathDichotomy.h"
#include "MathModules/ARM64SimpsonsMethod.h"

#endif // MATHMODULECONFIG_H