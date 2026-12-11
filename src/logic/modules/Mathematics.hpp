#ifndef MATHEMATICS_HPP
#define MATHEMATICS_HPP

#include <gtkmm.h>
#include <iostream>
#include <cmath>
#include <string>
#include <map>
#include <regex>
#include <sstream>
#include <thread>
#include <vector>
#include <complex>
#include "../ErrorMessages/Messages.hpp"
#include "../ErrorLogic.hpp"
#include "Mathematics/MathematicsConfig.hpp"

#include "Mathematics/MathFunctionTable.h"
#include "Arrays/ArrayStore.hpp"

#include "Mathematics/MathModuleConfig.h"

#include "Mathematics/FortranModule.h"
#include "Mathematics/C/quarticequation.h"

// Helper to trim whitespace from a string
inline STEXT trim(CTEXT &s)
{
    size_t start = s.find_first_not_of(" \t\r\n");

    if (STEXT::npos == start)
    {
        return s;
    }

    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, (end - start) + 1);
}

inline bool parse_differentiation_argument(std::map<std::string, double> &double_vars,
                                           const std::map<std::string, int> &int_vars,
                                           const std::string &text, double &value,
                                           int line_num, std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           const std::string &function_name, const char *name)
{
    try
    {
        if (!math_arg_1_double(double_vars, int_vars, text, value, line_num, result_text, buffer, function_name, name))
        {
            return false;
        }
        if (!double_vars.count(text) && !int_vars.count(text))
        {
            std::size_t parsed = 0;
            std::stod(text, &parsed);
            if (parsed != text.size())
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid argument " + std::string(name) + " for " + function_name);
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }
        }
    }
    catch (const std::out_of_range &)
    {
        result_text += ErrorLogic::build_msg(line_num, "Argument out of range for " + function_name);
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }
    return true;
}

namespace Math
{
    namespace Assembly
    {
        namespace Module
        {
            inline bool try_svd_scalar(long long a, long long b, long long c, long long d, long long e, long long f, double &result, DWORD &error)
            {
                static const SvdModule module;
                if (module.function == nullptr)
                {
                    error = module.error;
                    return false;
                }

                result = module.function(a, b, c, d, e, f);
                return true;
            }

            inline bool try_integral_int(long long min, long long max, long long dx, double &result, DWORD &error)
            {
                static const IntegralModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(min, max, dx);
                return true;
            }

            inline bool try_double_integral_int_ex1(long long xmin, long long xmax, long long ymin, long long ymax, long long f, double &result, DWORD &error)
            {
                static const DoubleIntegralEx1Module module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(xmin, xmax, ymin, ymax, f);
                return true;
            }

            inline bool try_double_integral_int_fast(long long xmin, long long xmax, long long ymin, long long ymax, long long f, double &result, DWORD &error)
            {
                static const DoubleIntegralFastModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(xmin, xmax, ymin, ymax, f);
                return true;
            }

            inline bool try_triple_integral_int_ex1(long long xmin, long long xmax, long long ymin, long long ymax, long long zmin, long long zmax, long long f, double &result, DWORD &error)
            {
                static const TripleIntegralIntEx1Module module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(xmin, xmax, ymin, ymax, zmin, zmax, f);
                return true;
            }

            inline bool try_triple_integral_int_fast(long long xmin, long long xmax, long long ymin, long long ymax, long long zmin, long long zmax, long long f, double &result, DWORD &error)
            {
                static const TripleIntegralIntFastModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(xmin, xmax, ymin, ymax, zmin, zmax, f);
                return true;
            }

            inline bool try_tetra_integral_int_ex(long long xmin, long long xmax, long long ymin, long long ymax, long long zmin, long long zmax, long long wmin, long long wmax, long long f, double &result, DWORD &error)
            {
                static const TetraIntegralIntEx1Module module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(xmin, xmax, ymin, ymax, zmin, zmax, wmin, wmax);
                return true;
            }

            inline bool try_tetra_integral_int_fast(long long xmin, long long xmax, long long ymin, long long ymax, long long zmin, long long zmax, long long wmin, long long wmax, long long f, double &result, DWORD &error)
            {
                static const TetraIntegralIntFastModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(xmin, xmax, ymin, ymax, zmin, zmax, wmin, wmax);
                return true;
            }

            inline bool try_penta_integral_int_ex1(long long xmin, long long xmax, long long ymin, long long ymax, long long zmin, long long zmax, long long wmin, long long wmax, long long vmin, long long vmax, long long f, double &result, DWORD &error)
            {
                static const PentaIntegralIntEx1Module module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(f, xmin, xmax, ymin, ymax,
                                         zmin, zmax, wmin, wmax, vmin, vmax);
                return true;
            }

            inline bool try_linear_equation(long long a, long long b, long long c, long long d, double &result, DWORD &error)
            {
                static const LinearEquationModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c, d);
                return true;
            }

            inline bool try_arm64_add(long long a, long long b, long long &result, DWORD &error)
            {
                static const ARM64AddModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b);
                return true;
            }

            inline bool try_arm64_factorial(long long n, long long &result, DWORD &error)
            {
                static const ARM64FactorialModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(n);
                return true;
            }

            inline bool try_arm64_mobius(long long n, long long &result, DWORD &error)
            {
                static const ARM64MobiusModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(n);
                return true;
            }

            inline bool try_arm64_gamma(long double n, long double &result, DWORD &error)
            {
                static const ARM64GammaModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(n);
                return true;
            }

            inline bool try_arm64_phi(long long n, long long &result, DWORD &error)
            {
                static const ARM64PhiModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(n);
                return true;
            }

            inline bool try_arm64_ext_gcd(long long a, long long b, long long x, long long y, long long &result, DWORD &error)
            {
                static const ARM64ExtGCDModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, x, y);
                return true;
            }

            inline bool try_arm64_std_deviation(long long a, long long b, long long &result, DWORD &error)
            {
                static const ARM64StandardDeviationModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b);
                return true;
            }

            inline bool try_arm64_move(long long a, long long b, long long &result, DWORD &error)
            {
                static const ARM64MoveModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b);
                return true;
            }

            inline bool try_arm64_quartile(long long a, long long b, long long &result, DWORD &error)
            {
                static const ARM64QuartileModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b);
                return true;
            }

            inline bool try_arm64_covariance(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64CovarianceModule module;
                if (module.function1 == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function1(a, b, c);
                return true;
            }

            inline bool try_arm64_correlation_coefficient(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64CorrelationCoefficientModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_quartic_equation(long long a, long long b, long long c, long long d, long long e, long long &result, DWORD &error)
            {
                static const ARM64QuarticEquationModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c, d, e);
                return true;
            }

            inline bool try_arm64_normal_distribution_pdf(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64NormalDistributionPDFModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_normal_distribution_cdf(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64NormalDistributionCDFModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_poisson_distribution_pmf(long long a, long long b, long long &result, DWORD &error)
            {
                static const ARM64PoissonDistributionPMFModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b);
                return true;
            }

            inline bool try_arm64_gamma_distribution(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64GammaDistributionModule module;
                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_beta_distribution(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64BetaDistributionModule module;

                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_chi_squared_distribution(long long a, long long b, long long &result, DWORD &error)
            {
                static const ARM64MathChiSquaredDistributionModule module;

                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b);
                return true;
            }

            inline bool try_arm64_t_distribution(long long a, long long b, long long &result, DWORD &error)
            {
                static const ARM64TDistributionModule module;

                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b);
                return true;
            }

            inline bool try_arm64_f_distribution(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64FDistributionModule module;

                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_newton_method(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64MathNewtonMethodModule module;

                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_math_dichotomy(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64MathDichotomyModule module;

                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }

            inline bool try_arm64_simpsons_method(long long a, long long b, long long c, long long &result, DWORD &error)
            {
                static const ARM64SimpsonsMethodModule module;

                if (module.function == nullptr)
                {
                    error = module.error;

                    return false;
                }

                result = module.function(a, b, c);
                return true;
            }
        }

        namespace Integral
        {
            inline bool handle_math_integral_int(CTEXT &line,
                                                 DOUBLEV &double_vars,
                                                 INTV &int_vars,
                                                 int line_num,
                                                 STEXT &result_text,
                                                 GTEXTBUF buffer,
                                                 bool is_imported)
            {
                if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathIntegralInt"))
                {
                    return false;
                }

                static const std::regex integral_int_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64MathIntegralInt\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, integral_int_re))
                {
                    STEXT var_name = match[1].str();
                    STEXT min_str = trim(match[2].str());
                    STEXT max_str = trim(match[3].str());
                    STEXT dx_str = trim(match[4].str());
                    long long min_val, max_val, dx_val;

                    if (!math_arg_3(double_vars, int_vars,
                                    min_str, max_str, dx_str,
                                    min_val, max_val, dx_val,
                                    line_num, result_text, buffer,
                                    "ARM64MathIntegralInt", "'min'", "'max'", "'dx'"))
                    {
                        return false;
                    }

#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_integral_int(min_val, max_val, dx_val, result, dll_error))
                    {
                        result_text += ErrorLogic::build_msg(line_num, "Failed to load dll\\__arm64_integral_int.dll or resolve __integral_int. Windows error: " + std::to_string(dll_error));
                        ErrorLogic::highlight_line(buffer, line_num);

                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathIntegralInt is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                    return true;
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathIntegralInt syntax. Use ARM64MathIntegralInt(min, max, dx); or double name = ARM64MathIntegralInt(min, max, dx);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_double_integral_int_ex1(const std::string &line,
                                                       std::map<std::string, double> &double_vars,
                                                       std::map<std::string, int> &int_vars,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathTripleIntegralIntEx1()");
                    return false;
                }

                static const std::regex double_integral_int_ex1_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64DoubleMathIntegralIntEx1\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, double_integral_int_ex1_re))
                {
                    std::string var_name = match[1].str();
                    std::string x_min = trim(match[2].str());
                    std::string x_max = trim(match[3].str());
                    std::string y_min = trim(match[4].str());
                    std::string y_max = trim(match[5].str());
                    std::string f = trim(match[6].str());
                    long long x_min_val, x_max_val, y_min_val, y_max_val, f_val;

                    if (!math_arg_5(double_vars, int_vars,
                                    x_min, y_min,
                                    y_min, y_max,
                                    f, x_min_val, x_max_val,
                                    y_min_val, y_max_val, f_val,
                                    line_num, result_text, buffer,
                                    "ARM64DoubleIntegralIntEx1", "'Xmin'",
                                    "'Xmax'", "'Ymin'", "'Ymax'", "'f'"))
                    {
                        return false;
                    }

#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_double_integral_int_ex1(x_min_val, x_max_val, y_min_val, y_max_val, f_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_double_integral_int_ex1.dll", "__double_integral_int_ex1");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathTripleIntegralIntEx1 is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                    return true;
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathTripleIntegralIntEx1 syntax. Use ARM64MathTripleIntegralIntEx(Xmin, Xmax, Ymin, Ymax, f); or double name = ARM64MathTripleIntegralIntEx1(Xmin, Xmax, Ymin, Ymax, f);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_double_integral_int_fast(const std::string &line,
                                                        std::map<std::string, double> &double_vars,
                                                        std::map<std::string, int> &int_vars,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathTripleIntegralFast()");
                    return false;
                }

                static const std::regex double_integral_int_fast_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64DoubleMathIntegralIntFast\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, double_integral_int_fast_re))
                {
                    std::string var_name = match[1].str();
                    std::string x_min = trim(match[2].str());
                    std::string x_max = trim(match[3].str());
                    std::string y_min = trim(match[4].str());
                    std::string y_max = trim(match[5].str());
                    std::string f = trim(match[6].str());
                    long long x_min_val, x_max_val, y_min_val, y_max_val, f_val;

                    if (!math_arg_5(double_vars, int_vars,
                                    x_min, y_min,
                                    y_min, y_max,
                                    f, x_min_val, x_max_val,
                                    y_min_val, y_max_val, f_val,
                                    line_num, result_text, buffer,
                                    "ARM64DoubleIntegralIntFast", "'Xmin'",
                                    "'Xmax'", "'Ymin'", "'Ymax'", "'f'"))
                    {
                        return false;
                    }

#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_double_integral_int_ex1(x_min_val, x_max_val, y_min_val, y_max_val, f_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_double_integral_int_fast.dll", "__double_integral_int_fast");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathTripleIntegralIntFast is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                    return true;
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathTripleIntegralIntFast syntax. Use ARM64MathTripleIntegralIntFast(Xmin, Xmax, Ymin, Ymax, f); or double name = ARM64MathTripleIntegralIntFast(Xmin, Xmax, Ymin, Ymax, f);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_triple_integral_int_ex1(const std::string &line,
                                                       std::map<std::string, double> &double_vars,
                                                       std::map<std::string, int> &int_vars,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathTripleIntergralIntEx1()");
                    return false;
                }

                static const std::regex triple_integral_int_ex1_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64TripleMathIntegralIntEx1\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, triple_integral_int_ex1_re))
                {
                    std::string var_name = match[1].str();
                    std::string x_min = trim(match[2].str());
                    std::string x_max = trim(match[3].str());
                    std::string y_min = trim(match[4].str());
                    std::string y_max = trim(match[5].str());
                    std::string f = trim(match[6].str());
                    long long x_min_val, x_max_val, y_min_val, y_max_val, f_val;

                    if (!math_arg_5(double_vars, int_vars,
                                    x_min, y_min,
                                    y_min, y_max,
                                    f, x_min_val, x_max_val,
                                    y_min_val, y_max_val, f_val,
                                    line_num, result_text, buffer,
                                    "ARM64MathTripleIntegralIntFast", "'Xmin'",
                                    "'Xmax'", "'Ymin'", "'Ymax'", "'f'"))
                    {
                        return false;
                    }

#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_double_integral_int_ex1(x_min_val, x_max_val, y_min_val, y_max_val, f_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_double_integral_int_fast.dll", "__double_integral_int_fast");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathTripleIntegralIntFast is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                    return true;
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathTripleIntegralIntFast syntax. Use ARM64MathTripleIntegralIntFast(Xmin, Xmax, Ymin, Ymax, f); or double name = ARM64MathTripleIntegralIntFast(Xmin, Xmax, Ymin, Ymax, f);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_math_triple_integral_int_fast(const std::string &line,
                                                             std::map<std::string, double> &double_vars,
                                                             std::map<std::string, int> &int_vars,
                                                             int line_num,
                                                             std::string &result_text,
                                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                             bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathTripleIntegralIntFast()");
                    return false;
                }

                static const std::regex triple_integral_int_fast_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64MathTripleIntegralIntFast\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, triple_integral_int_fast_re))
                {
                    std::string var_name = match[1].str();
                    std::string xmin = trim(match[2].str());
                    std::string xmax = trim(match[3].str());
                    std::string ymin = trim(match[4].str());
                    std::string ymax = trim(match[5].str());
                    std::string zmin = trim(match[6].str());
                    std::string zmax = trim(match[7].str());
                    long long xmin_val, xmax_val, ymin_val, ymax_val, zmin_val, zmax_val, f_val;

                    if (!math_arg_6(double_vars, int_vars,
                                    xmin, xmax,
                                    ymin, ymax,
                                    zmin, zmax,
                                    xmin_val, xmax_val,
                                    ymin_val, ymax_val,
                                    zmin_val, zmax_val,
                                    line_num, result_text, buffer,
                                    "ARM64MathTripleIntegralIntFast",
                                    "'xmin'", "'xmax'", "'ymin'", "'ymax'", "'zmin'", "'zmax'"))
                    {
                        return false;
                    }

#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_triple_integral_int_fast(xmin_val, xmax_val, ymin_val, ymax_val, zmin_val, zmax_val, f_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_triple_integral_int_fast.dll", "__triple_integral_int_fast");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathTripleIntegralIntEx1");
                    return false;
#endif
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathTripleIntegralIntEx1 syntax. Use ARM64MathTripleIntegralIntEx(Xmin, Xmax, Ymin, Ymax, f); or double name = ARM64MathTripleIntegralIntEx1(Xmin, Xmax, Ymin, Ymax, f);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_tetra_integral_int_ex(const std::string &line,
                                                     std::map<std::string, double> &double_vars,
                                                     std::map<std::string, int> &int_vars,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathTetraIntegralIntEx()");
                    std::smatch match;
                }

                static const std::regex tetra_integral_int_ex_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64TetraMathIntegralIntEx\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, tetra_integral_int_ex_re))
                {
                    std::string var_name = match[1].str();
                    std::string x_min = trim(match[2].str());
                    std::string x_max = trim(match[3].str());
                    std::string y_min = trim(match[4].str());
                    std::string y_max = trim(match[5].str());
                    std::string z_min = trim(match[6].str());
                    std::string z_max = trim(match[7].str());
                    std::string w_min = trim(match[8].str());
                    std::string w_max = trim(match[9].str());
                    std::string f = trim(match[6].str());
                    long long x_min_val, x_max_val, y_min_val, y_max_val, z_min_val, z_max_val, w_min_val, w_max_val, f_val;

                    if (!math_arg_8(double_vars, int_vars,
                                    x_min, y_min,
                                    y_min, y_max,
                                    z_min, z_max,
                                    w_min, w_max,
                                    x_min_val, x_max_val,
                                    y_min_val, y_max_val,
                                    z_min_val, z_max_val,
                                    w_min_val, w_max_val, f_val,
                                    line_num, result_text, buffer,
                                    "ARM64DoubleIntegralIntFast", "'Xmin'",
                                    "'Xmax'", "'Ymin'", "'Ymax'", "'Zmin'",
                                    "'Zmax'", "'Wmin'", "'Wmax'", "'f'"))
                    {
                        return false;
                    }
#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_tetra_integral_int_ex(x_min_val, x_max_val, y_min_val, y_max_val, z_min_val, z_max_val, w_min_val, w_max_val, f_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_tetra_integral_int_ex1.dll", "__tetra_integral_int_ex");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathTetraIntegralIntEx is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathTetraIntegralIntEx syntax. Use ARM64MathTetraIntegralIntEx(Xmin, Xmax, Ymin, Ymax, Zmin, Zmax, Wmin, Wmax, f); or double name = ARM64MathTripleIntegralIntFast(Xmin, Xmax, Ymin, Ymax, f);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_tetra_integral_int_fast(const std::string &line,
                                                       std::map<std::string, double> &double_vars,
                                                       std::map<std::string, int> &int_vars,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathTetraIntegralIntFast()");
                    return false;
                }

                static const std::regex tetra_integral_int_fast_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64TetraMathIntegralIntFast\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, tetra_integral_int_fast_re))
                {
                    std::string var_name = match[1].str();
                    std::string x_min = trim(match[2].str());
                    std::string x_max = trim(match[3].str());
                    std::string y_min = trim(match[4].str());
                    std::string y_max = trim(match[5].str());
                    std::string z_min = trim(match[6].str());
                    std::string z_max = trim(match[7].str());
                    std::string w_min = trim(match[8].str());
                    std::string w_max = trim(match[9].str());
                    std::string f = trim(match[6].str());
                    long long x_min_val, x_max_val, y_min_val, y_max_val, z_min_val, z_max_val, w_min_val, w_max_val, f_val;

                    if (!math_arg_8(double_vars, int_vars,
                                    x_min, y_min,
                                    y_min, y_max,
                                    z_min, z_max,
                                    w_min, w_max,
                                    x_min_val, x_max_val,
                                    y_min_val, y_max_val,
                                    z_min_val, z_max_val,
                                    w_min_val, w_max_val, f_val,
                                    line_num, result_text, buffer,
                                    "ARM64DoubleIntegralIntFast", "'Xmin'",
                                    "'Xmax'", "'Ymin'", "'Ymax'", "'Zmin'",
                                    "'Zmax'", "'Wmin'", "'Wmax'", "'f'"))
                    {
                        return false;
                    }
#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_tetra_integral_int_ex(x_min_val, x_max_val, y_min_val, y_max_val, z_min_val, z_max_val, w_min_val, w_max_val, f_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_tetra_integral_int_fast.dll", "__tetra_integral_int_fast");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathTetraIntegralIntFast is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathTetraIntegralIntFast syntax. Use ARM64MathTetraIntegralIntFast(Xmin, Xmax, Ymin, Ymax, Zmin, Zmax, Wmin, Wmax, f); or double name = ARM64MathTripleIntegralIntFast(Xmin, Xmax, Ymin, Ymax, f);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_penta_integral_int_ex1(const std::string &line,
                                                      std::map<std::string, double> &double_vars,
                                                      std::map<std::string, int> &int_vars,
                                                      int line_num,
                                                      std::string &result_text,
                                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                      bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathPentaIntegralIntEx()");
                    return false;
                }

                static const std::regex tetra_integral_int_fast_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64TetraMathIntegralIntFast\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, tetra_integral_int_fast_re))
                {
                    std::string var_name = match[1].str();
                    std::string x_min = trim(match[2].str());
                    std::string x_max = trim(match[3].str());
                    std::string y_min = trim(match[4].str());
                    std::string y_max = trim(match[5].str());
                    std::string z_min = trim(match[6].str());
                    std::string z_max = trim(match[7].str());
                    std::string w_min = trim(match[8].str());
                    std::string w_max = trim(match[9].str());
                    std::string v_min = trim(match[10].str());
                    std::string v_max = trim(match[11].str());
                    std::string f = trim(match[12].str());
                    long long x_min_val, x_max_val, y_min_val, y_max_val, z_min_val, z_max_val, w_min_val, w_max_val, v_min_val, v_max_val, f_val;

                    if (!math_arg_10(double_vars, int_vars,
                                     x_min, y_min,
                                     y_min, y_max,
                                     z_min, z_max,
                                     w_min, w_max,
                                     v_min, v_max,
                                     x_min_val, x_max_val,
                                     y_min_val, y_max_val,
                                     z_min_val, z_max_val,
                                     w_min_val, w_max_val,
                                     v_min_val, v_max_val,
                                     line_num, result_text, buffer,
                                     "ARM64DoubleIntegralIntFast", "'Xmin'",
                                     "'Xmax'", "'Ymin'", "'Ymax'", "'Zmin'",
                                     "'Zmax'", "'Wmin'", "'Wmax'", "'Vmin'", "Vmax"))
                    {
                        return false;
                    }
#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_tetra_integral_int_ex(x_min_val, x_max_val, y_min_val, y_max_val, z_min_val, z_max_val, w_min_val, w_max_val, f_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_tetra_integral_int_fast.dll", "__tetra_integral_int_fast");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathPentaIntegralIntEx is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathPentaIntegralIntEx syntax. Use ARM64MathTetraIntegralIntFast(Xmin, Xmax, Ymin, Ymax, Zmin, Zmax, Wmin, Wmax, f); or double name = ARM64MathPentaIntegralIntEx(Xmin, Xmax, Ymin, Ymax, Zmin, Zmax, Wmin, Wmax, Vmin, Vmax, f);");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            inline bool handle_arm64_linear_equation(const std::string &line,
                                                     std::map<std::string, double> &double_vars,
                                                     std::map<std::string, int> &int_vars,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
            {
                if (!is_imported)
                {
                    ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathLinearEquation()");
                    return false;
                }

                static const std::regex arm64_linear_equation_re(
                    "(?:double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*)?"
                    "ARM64MathLinearEquation\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
                    "\\s*([^\\)]+)\\s*\\);");
                std::smatch match;

                if (std::regex_search(line, match, arm64_linear_equation_re))
                {
                    std::string var_name = match[1].str();
                    std::string a = trim(match[2].str());
                    std::string b = trim(match[3].str());
                    std::string c = trim(match[4].str());
                    std::string d = trim(match[5].str());
                    long long a_val, b_val, c_val, d_val;

                    if (!math_arg_4(double_vars, int_vars,
                                    a, b, c, d,
                                    a_val, b_val, c_val, d_val,
                                    line_num, result_text, buffer,
                                    "ARM64MathLinearEquation", "'a'",
                                    "'b'", "'c'", "'d'"))
                    {
                        return false;
                    }
#if defined(_M_ARM64) || defined(__aarch64__)
                    double result;
                    DWORD dll_error = ERROR_SUCCESS;

                    if (!Module::try_linear_equation(a_val, b_val, c_val, d_val, result, dll_error))
                    {
                        MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_linear_equation.dll", "__linear_equation");
                        return false;
                    }

                    if (!var_name.empty())
                    {
                        double_vars[var_name] = result;
                    }

                    return true;
#else
                    result_text += ErrorLogic::build_msg(line_num, "ARM64MathLinearEquation is only supported on ARM64.\n");
                    ErrorLogic::highlight_line(buffer, line_num);

                    return false;
#endif
                }

                result_text += ErrorLogic::build_msg(line_num, "Invalid ARM64MathLinearEquation syntax. Use ARM64MathLinearEquation(a, b, c, d).\n");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }
        }

        /**
         *
         * @brief ARM64MathAdd function.
         *
         */
        inline bool handle_arm64_math_add(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathAdd()");
                return false;
            }

            static const std::regex arm64_math_add_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathAdd\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_add_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "ARM64MathAdd", "'a'", "'b'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_add(a_val, b_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_add.dll", "__arm64_add");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64Add");
                return false;
#endif
            }

            // Invalid call.

            return false;
        }

        /**
         *
         * @brief ARM64MathFactorial function.
         *
         */
        inline bool handle_arm64_math_factorial(const std::string &line,
                                                std::map<std::string, double> &double_vars,
                                                std::map<std::string, int> &int_vars,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathFactorial()");
                return false;
            }

            static const std::regex arm64_math_factorial_re("long\\s+long\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathFactorial\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_factorial_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "ARM64MathFactorial", "'a'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_factorial(a_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_factorial.dll", "__arm64_factorial");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathFactorial");
                return false;
#endif
            }

            // Invalid call.

            return false;
        }

        /**
         *
         * @brief ARM64MathMobius function.
         *
         */
        inline bool handle_arm64_math_mobius(const std::string &line,
                                             std::map<std::string, double> &double_vars,
                                             std::map<std::string, int> &int_vars,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathMobius()");
                return false;
            }

            static const std::regex arm64_math_mobius_re("long\\s+long\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathFactorial\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_mobius_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "ARM64MathMobius", "'a'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_mobius(a_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_mobius.dll", "__arm64_mobius");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathMobius");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64Gamma function
         *
         */
        inline bool handle_arm64_math_gamma(const std::string &line,
                                            std::map<std::string, double> &double_vars,
                                            std::map<std::string, int> &int_vars,
                                            int line_num,
                                            std::string &result_text,
                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                            bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathGamma()");
                return false;
            }

            static const std::regex arm64_math_gamma_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathGamma\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_gamma_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                double a_val;

                if (!math_arg_1_double(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "ARM64MathGamma", "'a'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long double result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_gamma(a_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_gamma.dll", "__arm64_gamma");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathGamma");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathPhi function
         *
         */
        inline bool handle_arm64_math_phi(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathPhi()");
                return false;
            }

            static const std::regex arm64_math_phi_re("long\\s+long\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathFactorial\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_phi_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "ARM64MathPhi", "'a'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_phi(a_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_phi.dll", "__arm64_phi");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathPhi");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathExtGCD function
         *
         */
        inline bool handle_arm64_math_ext_gcd(const std::string &line,
                                              std::map<std::string, double> &double_vars,
                                              std::map<std::string, int> &int_vars,
                                              int line_num,
                                              std::string &result_text,
                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                              bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "AMR64MathExtGCD()");
                return false;
            }

            static const std::regex arm64_math_ext_gcd("long\\s+long\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathExtGCD\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_ext_gcd))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                std::string d_str = trim(match[5].str());
                long long a_val, b_val, c_val, d_val;

                if (!math_arg_4(double_vars, int_vars, a_str, b_str, c_str, d_str, a_val, b_val, c_val, d_val, line_num, result_text, buffer, "ARM64MathExtGCD", "'a'", "'b'", "'c'", "'d'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_ext_gcd(a_val, b_val, c_val, d_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_ext_gcd.dll", "__arm64_ext_gcd");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathExtGCD");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathStdDeviation function.
         *
         */
        inline bool handle_arm64_math_std_deviation(const std::string &line,
                                                    std::map<std::string, double> &double_vars,
                                                    std::map<std::string, int> &int_vars,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathStdDeviation()");
                return false;
            }

            static const std::regex arm64_math_std_deviation_re(
                "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
                "ARM64MathStdDeviation\\s*\\(\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_std_deviation_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "ARM64MathStdDeviation", "'a'", "'b'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_std_deviation(a_val, b_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_standard_deviation.dll", "__arm64_standard_deviation");
                    return false;
                }
                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathStdDeviation");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathMove function
         *
         */
        inline bool handle_arm64_math_move(const std::string &line,
                                           std::map<std::string, double> &double_vars,
                                           std::map<std::string, int> &int_vars,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathMove()");
                return false;
            }

            static const std::regex arm64_math_move_re(
                "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
                "ARM64MathMove\\s*\\(\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_move_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "ARM64MathMove", "'a'", "'b'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_move(a_val, b_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_move", "__arm64_move");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathMove");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathQuartile function
         *
         */
        inline bool handle_arm64_math_quartile(const std::string &line,
                                               std::map<std::string, double> &double_vars,
                                               std::map<std::string, int> &int_vars,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathQuartile()");
                return false;
            }

            static const std::regex arm64_math_quartile_re(
                "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
                "ARM64MathQuartile\\s*\\(\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_quartile_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "ARM64MathQuartile", "'a'", "'b'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_std_deviation(a_val, b_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_quartile.dll", "__arm64_quartile");
                    return false;
                }
                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathQuartile");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathCovariance function.
         *
         */
        inline bool handle_arm64_math_covariance(const std::string &line,
                                                 std::map<std::string, double> &double_vars,
                                                 std::map<std::string, int> &int_vars,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathCovariance()");
                return false;
            }

            static const std::regex math_covariance_re(
                "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
                "ARM64MathCovariance\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
            std::smatch match;

            if (std::regex_search(line, match, math_covariance_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathCovariance", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_covariance(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_covariance.dll", "__arm64_covariance");
                    return false;
                }

                if (var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathCovariance");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathCorrelationCoefficient function.
         *
         */
        inline bool handle_arm64_math_correlation_coefficient(const std::string &line,
                                                              std::map<std::string, double> &double_vars,
                                                              std::map<std::string, int> &int_vars,
                                                              int line_num,
                                                              std::string &result_text,
                                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                              bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathCorrelationCoefficient()");
                return false;
            }

            static const std::regex math_covariance_re(
                "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
                "ARM64MathCorrelationCoefficient\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
            std::smatch match;

            if (std::regex_search(line, match, math_covariance_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathCorrelationCoefficient", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_covariance(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_correlation_coefficient.dll", "__arm64_correlation_coefficient");
                    return false;
                }

                if (var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathCorrelationCoefficient");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathQuarticEquation function.
         *
         */
        inline bool handle_arm64_math_quartic_equation(const std::string &line,
                                                       std::map<std::string, double> &double_vars,
                                                       std::map<std::string, int> &int_vars,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathQuarticEquation()");
                return false;
            }

            static const std::regex arm64_math_quartic_equation_re(
                "long\\s+long\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathQuarticEquation\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_quartic_equation_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                std::string d_str = trim(match[5].str());
                std::string e_str = trim(match[6].str());
                long long a_val, b_val, c_val, d_val, e_val;

                if (!math_arg_5(double_vars, int_vars, a_str, b_str, c_str, d_str, e_str, a_val, b_val, c_val, d_val, e_val, line_num, result_text, buffer, "ARM64MathQuarticEquation", "'a'", "'b'", "'c'", "'d'", "'e'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_quartic_equation(a_val, b_val, c_val, d_val, e_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_quartic_equation.dll", "__arm64_quartic_equation");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathQuarticEquation");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathNormalDistributionPDF function
         *
         */
        inline bool handle_arm64_math_normal_distribution_pdf(const std::string &line,
                                                              std::map<std::string, double> &double_vars,
                                                              std::map<std::string, int> &int_vars,
                                                              int line_num,
                                                              std::string &result_text,
                                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                              bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathNormalDistributionPDF()");
                return false;
            }

            static const std::regex arm64_math_normal_distribution_pdf_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathNormalDistributionPDF\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_normal_distribution_pdf_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathNormalDistributionPDF", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_normal_distribution_pdf(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_normal_distribution_pdf.dll", "__arm64_normal_distribution_pdf");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathNormalDistributionPDF");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathNormalDistributionCDF function.
         *
         */
        inline bool handle_arm64_math_normal_distribution_cdf(const std::string &line,
                                                              std::map<std::string, double> &double_vars,
                                                              std::map<std::string, int> &int_vars,
                                                              int line_num,
                                                              std::string &result_text,
                                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                              bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathNormalDistributionCDF()");
                return false;
            }

            static const std::regex arm64_math_distribution_cdf_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathNormalDistributionCDF\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_distribution_cdf_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathNormalDistributionCDF()", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_normal_distribution_cdf(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_normal_distribution_cdf", "__arm64_normal_distribution_cdf");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathNormalDistributionCDF");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathPoissonDistributionPMF function.
         *
         */
        inline bool handle_arm64_math_poisson_distribution_pmf(const std::string &line,
                                                               std::map<std::string, double> &double_vars,
                                                               std::map<std::string, int> &int_vars,
                                                               int line_num,
                                                               std::string &result_text,
                                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                               bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathPoissonDistributionPMF()");
                return false;
            }

            static const std::regex arm64_math_poisson_distribution_pmf_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathPoissonDistributionPMF\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_poisson_distribution_pmf_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "ARM64MathPoissonDistributionPMF", "'a'", "'b'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_poisson_distribution_pmf(a_val, b_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_poisson_distribution_pmf", "__arm64_poisson_distribution_pmf");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathPoissonDistribution");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathGammaDistribution function
         *
         */
        inline bool handle_arm64_math_gamma_distribution(const std::string &line,
                                                         std::map<std::string, double> &double_vars,
                                                         std::map<std::string, int> &int_vars,
                                                         int line_num,
                                                         std::string &result_text,
                                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathGammaDistribution()");
                return false;
            }

            static const std::regex arm64_math_gamma_distribution_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathGammaDistribution\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_gamma_distribution_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathGammaDistribution", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_gamma_distribution(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_gamma_distribution", "__arm64_gamma_distribution");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathGammaDistribution");
                return false;
#endif
            }

            // Invalid error.
            return false;
        }

        /**
         *
         * @brief ARM64MathBetaDistribution function
         *
         */
        inline bool handle_arm64_math_beta_distribution(const std::string &line,
                                                        std::map<std::string, double> &double_vars,
                                                        std::map<std::string, int> &int_vars,
                                                        int line_num,
                                                        std::string &result_text,
                                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathBetaDistribution()");
                return false;
            }

            static const std::regex arm64_math_beta_distribution_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathBetaDistribution\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_beta_distribution_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathBetaDistribution", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_beta_distribution(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_beta_distribution.dll", "__arm64_beta_distribution");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathBetaDistribution");
                return false;
#endif
            }

            // Invalid error.
            return false;
        }

        /**
         *
         * @brief ARM64MathChiSquaredDistribution function
         *
         */
        inline bool handle_arm64_math_chi_squared_distribution(const std::string &line,
                                                               std::map<std::string, double> &double_vars,
                                                               std::map<std::string, int> &int_vars,
                                                               int line_num,
                                                               std::string &result_text,
                                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                               bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathChiSquaredDistribution()");
                return false;
            }

            static const std::regex arm64_math_chi_squared_distribution_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathChiSquaredDistribution\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_chi_squared_distribution_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "ARM64MathChiSquaredDistribution", "'a'", "'b'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_chi_squared_distribution(a_val, b_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_chi_squared_distribution", "__arm64_chi_squared_distribution");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathChiSquaredDistribution");
                return false;
#endif
            }

            // Invalid error.
            return false;
        }

        /**
         *
         * @brief ARM64MathTDistribution function
         *
         */
        inline bool handle_arm64_math_t_distribution(const std::string &line,
                                                     std::map<std::string, double> &double_vars,
                                                     std::map<std::string, int> &int_vars,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathTDistribution()");
                return false;
            }

            static const std::regex arm64_math_t_distribution_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathTDistribution\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_t_distribution_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "ARM64MathTDistribution", "'a'", "'b'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_t_distribution(a_val, b_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_t_distribution", "__arm64_t_distribution");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathTDistribution");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathFDistribution function
         *
         */
        inline bool handle_arm64_math_f_distribution(const std::string &line,
                                                     std::map<std::string, double> &double_vars,
                                                     std::map<std::string, int> &int_vars,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathFDistribution()");
                return false;
            }

            static const std::regex arm64_math_f_distribution_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathFDistribution\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_f_distribution_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathFDistribution", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_f_distribution(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_f_distribution.dll", "__arm64_f_distribution");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathFDistribution");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathNewtonMethod function
         *
         */
        inline bool handle_arm64_math_newton_method(const std::string &line,
                                                    std::map<std::string, double> &double_vars,
                                                    std::map<std::string, int> &int_vars,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathNewtonMethod()");
                return false;
            }

            static const std::regex arm64_math_newton_method_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathNewtonMethod\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_newton_method_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathNewtonMethod", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error = ERROR_SUCCESS;

                if (!Module::try_arm64_newton_method(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_newton_method.dll", "__arm64_newton_method");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathNewtonMethod");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         *
         * @brief ARM64MathDichotomy function
         *
         */
        inline bool handle_arm64_math_dichotomy(const std::string &line,
                                                std::map<std::string, double> &double_vars,
                                                std::map<std::string, int> &int_vars,
                                                int line_num,
                                                std::string &result_text,
                                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathDichotomy()");
                return false;
            }

            static const std::regex arm64_math_dichotomy_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathDichotomy\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, arm64_math_dichotomy_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathDichotomy", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error;

                if (!Module::try_arm64_math_dichotomy(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_dichotomy", "__arm64_dichotomy");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathDichotomy");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }

        /**
         * 
         * @brief ARM64MathSimpsonsMethod function
         * 
         */
        inline bool handle_arm64_math_simpsons_method(const std::string &line,
                                                      std::map<std::string, double> &double_vars,
                                                      std::map<std::string, int> &int_vars,
                                                      int line_num,
                                                      std::string &result_text,
                                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                      bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "ARM64MathSimpsonsMethod()");
                return false;
            }

            static const std::regex simpsons_method_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*ARM64MathSimpsonsMethod\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);"
            );
            std::smatch match;

            if (std::regex_search(line, match, simpsons_method_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "ARM64MathSimpsonsMethod", "'a'", "'b'", "'c'"))
                {
                    return false;
                }
#if defined(_M_ARM64) || defined(__aarch64__)
                long long result;
                DWORD dll_error;

                if (!Module::try_arm64_simpsons_method(a_val, b_val, c_val, result, dll_error))
                {
                    MathError::AssemblyError::handle_math_library_dll_error(line_num, result_text, buffer, dll_error, "dll\\__arm64_simpsons_method.dll", "__arm64_simpsons_method");
                    return false;
                }

                if (!var_name.empty())
                {
                    double_vars[var_name] = result;
                }

                return true;
#else
                MathError::AssemblyError::handle_architecture_support_error(line_num, result_text, buffer, "ARM64MathSimpsonsMethod");
                return false;
#endif
            }

            // Invalid call.
            return false;
        }
    }

    namespace Fortran
    {
        inline bool handle_f90_math_add(const std::string &line,
                                        std::map<std::string, double> &double_vars,
                                        std::map<std::string, int> &int_vars,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathAdd()");
                return false;
            }

            static const std::regex f90_add_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathAdd\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_add_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "F90MathAdd", "'a'", "'b'"))
                {
                    return false;
                }

                float result = __f90__::__f90_add(a_val, b_val);

                double_vars[var_name] = result;

                return true;
            }

            return false;
        }

        /**
         *
         * @brief F90MathSub function
         *
         */
        inline bool handle_f90_math_sub(const std::string &line,
                                        std::map<std::string, double> &double_vars,
                                        std::map<std::string, int> &int_vars,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathSub()");
            }

            static const std::regex f90_math_sub_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathSub\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_sub_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = match[2].str();
                std::string b_str = match[3].str();
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "F90MathSub", "'a'", "'b'"))
                {
                    return false;
                }

                float result = __f90__::__f90_sub(a_val, b_val);

                double_vars[var_name] = result;

                return true;
            }

            return false;
        }

        /**
         *
         * @brief F90MathProduct function
         *
         */
        inline bool handle_f90_math_product(const std::string &line,
                                            std::map<std::string, double> &double_vars,
                                            std::map<std::string, int> &int_vars,
                                            int line_num,
                                            std::string &result_text,
                                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                                            bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathProduct()");
                return false;
            }

            static const std::regex f90_math_product_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathProduct\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_product_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = match[2].str();
                std::string b_str = match[3].str();
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "F90MathProduct", "'a'", "'b'"))
                {
                    return false;
                }

                float result = __f90__::__f90_product(a_val, b_val);

                double_vars[var_name] = result;

                return true;
            }

            return false;
        }

        /**
         *
         * @brief F90MathQuotient function
         *
         */
        inline bool handle_f90_math_quotient(const std::string &line,
                                             std::map<std::string, double> &double_vars,
                                             std::map<std::string, int> &int_vars,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathQuotient()");
                return false;
            }

            static const std::regex f90_math_quotient_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathQuotient\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_quotient_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                long long a_val, b_val;

                if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "F90MathQuotient", "'a'", "'b'"))
                {
                    return false;
                }

                float result = __f90__::__f90_quotient_func(a_val, b_val);

                double_vars[var_name] = result;

                return true;
            }

            return false;
        }

        /**
         *
         * @brief F90MathPower function
         *
         */
        inline bool handle_f90_math_power(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathPower()");
                return false;
            }

            static const std::regex f90_math_power_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathPower\\s*\\(\\s*([^,();]+)\\s*,\\s*([^,();]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_power_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                double a_val, b_val;

                if (!math_arg_2_double(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "F90MathPower", "'a'", "'b'"))
                {
                    return false;
                }

                float result = __f90__::__f90_power_func(a_val, b_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathPower");
            return false;
        }

        /**
         *
         * @brief F90MathSin function
         *
         */
        inline bool handle_f90_math_sin(const std::string &line,
                                        std::map<std::string, double> &double_vars,
                                        std::map<std::string, int> &int_vars,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathSin()");
                return false;
            }

            static const std::regex f90_math_sin_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathSin\\s*\\(\\s*([^,();]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_sin_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                double a_val;

                if (!math_arg_1_double(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathSin", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_sin_func(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathSin");
            return false;
        }

        /**
         *
         * @brief F90MathCos function
         *
         */
        inline bool handle_f90_math_cos(const std::string &line,
                                        std::map<std::string, double> &double_vars,
                                        std::map<std::string, int> &int_vars,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathCos()");
                return false;
            }

            static const std::regex f90_math_cos_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathCos\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_cos_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathCos", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_cos_func(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathCos");
            return false;
        }

        /**
         *
         * @brief F90MathTan function
         *
         */
        inline bool handle_f90_math_tan(const std::string &line,
                                        std::map<std::string, double> &double_vars,
                                        std::map<std::string, int> &int_vars,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathTan()");
                return false;
            }

            static const std::regex f90_math_tan_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathTan\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_tan_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathTan", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_tan_func(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathTan");
            return false;
        }

        /**
         *
         * @brief F90MathLinearEquation function
         *
         */
        inline bool handle_f90_math_linear_equation(const std::string &line,
                                                    std::map<std::string, double> &double_vars,
                                                    std::map<std::string, int> &int_vars,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathLinearEquation()");
                return false;
            }

            static const std::regex f90_math_linear_equation_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathLinearEquation\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_linear_equation_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                std::string d_str = trim(match[5].str());
                long long a_val, b_val, c_val, d_val;

                if (!math_arg_4(double_vars, int_vars, a_str, b_str, c_str, d_str, a_val, b_val, c_val, d_val, line_num, result_text, buffer, "F90MathLinearEquation", "'a'", "'b'", "'c'", "'d'"))
                {
                    return false;
                }

                float result = __f90__::__f90_linear_equation_func(a_val, b_val, c_val, d_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathLinearEquation");
            return false;
        }

        /**
         *
         * @brief F90MathQuadraticEquation function
         *
         */
        inline bool handle_f90_math_quadratic_equation(const std::string &line,
                                                       std::map<std::string, double> &double_vars,
                                                       std::map<std::string, int> &int_vars,
                                                       int line_num,
                                                       std::string &result_text,
                                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                       bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathQuadraticEquation()");
                return false;
            }

            static const std::regex f90_math_quadratic_equation_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathQuadraticEquation\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_quadratic_equation_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                std::string d_str = trim(match[5].str());
                std::string e_str = trim(match[6].str());
                long long a_val, b_val, c_val, d_val, e_val;

                if (!math_arg_5(double_vars, int_vars, a_str, b_str, c_str, d_str, e_str, a_val, b_val, c_val, d_val, e_val, line_num, result_text, buffer, "F90MathQuadraticEquation", "'a'", "'b'", "'c'", "'d'", "'e'"))
                {
                    return false;
                }

                int result = __f90__::__f90_quadratic_equation_func(a_val, b_val, c_val, d_val, e_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathQuadraticEquation");
            return false;
        }

        /**
         *
         * @brief F90MathCubisEquation function
         *
         */
        inline bool handle_f90_math_cubic_equation(const std::string &line,
                                                   std::map<std::string, double> &double_vars,
                                                   std::map<std::string, int> &int_vars,
                                                   int line_num,
                                                   std::string &result_text,
                                                   Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                   bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathCubicEquation()");
                return false;
            }

            static const std::regex f90_math_cubic_equation_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathCubicEquation\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_cubic_equation_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                std::string d_str = trim(match[5].str());
                std::string e_str = trim(match[6].str());
                std::string f_str = trim(match[7].str());
                std::string g_str = trim(match[8].str());
                long long a_val, b_val, c_val, d_val, e_val, f_val, g_val;

                if (!math_arg_7(double_vars, int_vars, a_str, b_str, c_str, d_str, e_str, f_str, g_str, a_val, b_val, c_val, d_val, e_val, f_val, g_val, line_num, result_text, buffer, "F90MathCubicEquation", "'a'", "'b'", "'c'", "'d'", "'e'", "'f'", "'g'"))
                {
                    return false;
                }

                double result = __f90__::__f90_cubic_equation_func(a_val, b_val, c_val, d_val, e_val, f_val, g_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathCubicEquation");
            return false;
        }

        /**
         *
         * @brief F90MathAsin function
         *
         */
        inline bool handle_f90_math_asin(const std::string &line,
                                         std::map<std::string, double> &double_vars,
                                         std::map<std::string, int> &int_vars,
                                         int line_num,
                                         std::string &result_text,
                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathAsin()");
                return false;
            }

            static const std::regex f90_math_asin_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathAsin\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_asin_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathAsin", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_asin_func(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathAsin");
            return false;
        }

        /**
         *
         * @brief F90MathAcos function.
         *
         */
        inline bool handle_f90_math_acos(const std::string &line,
                                         std::map<std::string, double> &double_vars,
                                         std::map<std::string, int> &int_vars,
                                         int line_num,
                                         std::string &result_text,
                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathAcos()");
                return false;
            }

            static const std::regex f90_math_acos_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathAcos\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_acos_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathAcos", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_acos_func(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathAcos");
            return false;
        }

        /**
         *
         * @brief F90MathAtan function
         *
         */
        inline bool handle_f90_math_atan(const std::string &line,
                                         std::map<std::string, double> &double_vars,
                                         std::map<std::string, int> &int_vars,
                                         int line_num,
                                         std::string &result_text,
                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathAtan()");
                return false;
            }

            static const std::regex f90_math_atan_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathAtan\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_atan_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathAtan", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_atan_func(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathAtan");
            return false;
        }

        /**
         *
         * @brief F90Math3Power function
         *
         */
        inline bool handle_f90_math_3power(const std::string &line,
                                           std::map<std::string, double> &double_vars,
                                           std::map<std::string, int> &int_vars,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90Math3Power()");
                return false;
            }

            static const std::regex f90_math_3power_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90Math3Power\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_3power_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "F90Math3Power", "'a'", "'b'", "'c'"))
                {
                    return false;
                }

                float result = __f90__::__f90_3power(a_val, b_val, c_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90Math3Power");
            return false;
        }

        /**
         *
         * @brief F90MathSqrt function
         *
         */
        inline bool handle_f90_math_sqrt(const std::string &line,
                                         std::map<std::string, double> &double_vars,
                                         std::map<std::string, int> &int_vars,
                                         int line_num,
                                         std::string &result_text,
                                         Glib::RefPtr<Gtk::TextBuffer> buffer,
                                         bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathSqrt()");
                return false;
            }

            static const std::regex f90_math_sqrt_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathSqrt\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_sqrt_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathSqrt", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_sqrt(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathSqrt");
            return false;
        }

        /**
         *
         * @brief F90MathExp function
         *
         */
        inline bool handle_f90_math_exp(const std::string &line,
                                        std::map<std::string, double> &double_vars,
                                        std::map<std::string, int> &int_vars,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathExp()");
                return false;
            }

            static const std::regex f90_math_exp_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathExp\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_exp_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathExp", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_exp(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathExp");
            return false;
        }

        /**
         *
         * @brief F90MathLog function
         *
         */
        inline bool handle_f90_math_log(const std::string &line,
                                        std::map<std::string, double> &double_vars,
                                        std::map<std::string, int> &int_vars,
                                        int line_num,
                                        std::string &result_text,
                                        Glib::RefPtr<Gtk::TextBuffer> buffer,
                                        bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathLog()");
                return false;
            }

            static const std::regex f90_math_log_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathLog\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_log_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathLog", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_log(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathLog");
            return false;
        }

        /**
         *
         * @brief F90MathLog10 function
         *
         */
        inline bool handle_f90_math_log10(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathLog10()");
                return false;
            }

            static const std::regex f90_math_log10_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathLog10\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_log10_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathLog10", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_log10(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathLog10");
            return false;
        }

        /**
         *
         * @brief F90MathGamma function
         *
         */
        inline bool handle_f90_math_gamma(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathGamma()");
                return false;
            }

            static const std::regex f90_math_gamma_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathGamma\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_gamma_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathGamma", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_gamma(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathGamma");
            return false;
        }

        /**
         *
         * @brief F90MathAimag function
         *
         */
        inline bool handle_f90_math_aimag(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathAimag()");
                return false;
            }

            static const std::regex f90_math_aimag_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathAimag\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_aimag_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathAimag", "'a'"))
                {
                    return false;
                }

                float result = __f90__::__f90_aimag(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathAimag");
            return false;
        }

        /**
         *
         * @brief F90MathIntegral function
         *
         */
        inline bool handle_f90_math_integral(const std::string &line,
                                             std::map<std::string, double> &double_vars,
                                             std::map<std::string, int> &int_vars,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathIntegral()");
                return false;
            }

            static const std::regex f90_math_integral_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathIntegral\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_integral_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                long long a_val, b_val, c_val;

                if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "F90MathIntegral", "'a'", "'b'", "'c'"))
                {
                    return false;
                }

                double result = __f90__::__f90_integral(a_val, b_val, c_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathIntegral");
            return false;
        }

        /**
         *
         * @brief F90MathDoubleIntegral function
         *
         */
        inline bool handle_f90_math_double_integral(const std::string &line,
                                                    std::map<std::string, double> &double_vars,
                                                    std::map<std::string, int> &int_vars,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathDoubleIntegral()");
                return false;
            }

            static const std::regex f90_math_double_integral_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathDoubleIntegral\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_double_integral_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                std::string d_str = trim(match[5].str());
                std::string e_str = trim(match[6].str());
                long long a_val, b_val, c_val, d_val, e_val;

                if (!math_arg_5(double_vars, int_vars, a_str, b_str, c_str, d_str, e_str, a_val, b_val, c_val, d_val, e_val, line_num, result_text, buffer, "F90MathDoubleIntegral", "'a'", "'b'", "'c'", "'d'", "'e'"))
                {
                    return false;
                }

                double result = __f90__::__f90_double_integral(a_val, b_val, c_val, d_val, e_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathDoubleIntegral");
            return false;
        }

        /**
         *
         * @brief F90MathTripleIntegral function
         *
         */
        inline bool handle_f90_math_triple_integral(const std::string &line,
                                                    std::map<std::string, double> &double_vars,
                                                    std::map<std::string, int> &int_vars,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathTripleIntegral()");
                return false;
            }

            static const std::regex f90_math_triple_integral_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathTripleIntegral\\s*\\(\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\,\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_triple_integral_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                std::string b_str = trim(match[3].str());
                std::string c_str = trim(match[4].str());
                std::string d_str = trim(match[5].str());
                std::string e_str = trim(match[6].str());
                std::string f_str = trim(match[7].str());
                std::string g_str = trim(match[8].str());
                long long a_val, b_val, c_val, d_val, e_val, f_val, g_val;

                if (!math_arg_7(double_vars, int_vars, a_str, b_str, c_str, d_str, e_str, f_str, g_str, a_val, b_val, c_val, d_val, e_val, f_val, g_val, line_num, result_text, buffer, "F90MathTripleIntegral", "'a'", "'b'", "'c'", "'d'", "'e'", "'f'", "'g'"))
                {
                    return false;
                }

                double result = __f90__::__f90_triple_integral(a_val, b_val, c_val, d_val, e_val, f_val, g_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathTripleIntegral");
            return false;
        }

        /**
         *
         * @brief F90MathSummation function
         *
         */
        inline bool handle_f90_math_summation(const std::string &line,
                                              std::map<std::string, double> &double_vars,
                                              std::map<std::string, int> &int_vars,
                                              int line_num,
                                              std::string &result_text,
                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                              bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathSummation()");
                return false;
            }

            static const std::regex f90_math_summation_re(
                "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathDoubleIntegral\\s*\\(\\s*([^;]+)\\s*\\);");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_summation_re))
            {
                std::string var_name = match[1].str();
                std::string a_str = trim(match[2].str());
                long long a_val;

                if (!math_arg_1(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "F90MathSummation", "'a'"))
                {
                    return false;
                }

                int result = __f90__::__f90_summation(a_val);

                double_vars[var_name] = result;

                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathSummation");
            return false;
        }

        extern "C" inline double f90_differentiate_quadratic(double x, double x1, double x2)
        {
            return differentiate_quadratic(x, x1, x2);
        }

        inline bool handle_f90_math_differentiate(const std::string &line,
                                                  std::map<std::string, double> &double_vars,
                                                  std::map<std::string, int> &int_vars,
                                                  int line_num,
                                                  std::string &result_text,
                                                  Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                  bool is_imported)
        {
            if (!is_imported)
            {
                ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "F90MathDifferentiate()");
                return false;
            }

            static const std::regex f90_math_differentiate_re(
                "^\\s*double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*F90MathDifferentiate\\s*\\(\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*\\);\\s*$");
            std::smatch match;

            if (std::regex_search(line, match, f90_math_differentiate_re))
            {
                if (trim(match[2].str()) != "quadratic")
                {
                    result_text += ErrorLogic::build_msg(line_num, "Unknown function for F90MathDifferentiate; expected quadratic");
                    ErrorLogic::highlight_line(buffer, line_num);
                    return false;
                }

                double x, h, x1, x2;
                if (!parse_differentiation_argument(double_vars, int_vars, trim(match[3].str()), x, line_num, result_text, buffer, "F90MathDifferentiate", "'x'") ||
                    !parse_differentiation_argument(double_vars, int_vars, trim(match[4].str()), h, line_num, result_text, buffer, "F90MathDifferentiate", "'h'") ||
                    !parse_differentiation_argument(double_vars, int_vars, trim(match[5].str()), x1, line_num, result_text, buffer, "F90MathDifferentiate", "'x1'") ||
                    !parse_differentiation_argument(double_vars, int_vars, trim(match[6].str()), x2, line_num, result_text, buffer, "F90MathDifferentiate", "'x2'"))
                {
                    return false;
                }

                if (!std::isfinite(x) || !std::isfinite(h) || !std::isfinite(x1) || !std::isfinite(x2) ||
                    h == 0.0 || !std::isfinite(2.0 * h) ||
                    !std::isfinite(x + h) || !std::isfinite(x - h) || x + h == x || x - h == x)
                {
                    result_text += ErrorLogic::build_msg(line_num, "Invalid argument or step size for F90MathDifferentiate");
                    ErrorLogic::highlight_line(buffer, line_num);
                    return false;
                }

                double result = __f90__::__f90_differentiate(f90_differentiate_quadratic, x, h, x1, x2);
                if (!std::isfinite(result))
                {
                    result_text += ErrorLogic::build_msg(line_num, "Non-finite result for F90MathDifferentiate");
                    ErrorLogic::highlight_line(buffer, line_num);
                    return false;
                }
                double_vars[match[1].str()] = result;
                return true;
            }

            MathError::handle_math_invalid_call(line_num, result_text, buffer, "F90MathDifferentiate");
            return false;
        }
    }

    namespace COBOL
    {
        inline bool handle_COB_math_add()
        {
            //
        }
    }

    const std::string math_re;

    extern "C" double x86_64MathSin(double value);

    // x86_64sin関数
    inline bool handle_x86_64_sin(CTEXT &line,
                                  DOUBLEV &double_vars,
                                  INTV &int_vars,
                                  int line_num,
                                  STEXT &result_text,
                                  GTEXTBUF buffer,
                                  bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathSin"))
        {
            return false;
        }

        static const std::regex sin_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*x86_64MathSin\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, sin_re))
        {
            std::string var_name = match[1].str();
            std::string arg1_str = trim(match[2]);
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "x86_64MathSin", "'x'"))
            {
                return false;
            }

            double result = x86_64MathSin(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // sin関数
    inline bool handle_sin(CTEXT &line,
                           DOUBLEV &double_vars,
                           INTV &int_vars,
                           int line_num,
                           STEXT &result_text,
                           GTEXTBUF buffer,
                           bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathSin"))
        {
            return false;
        }

        static const std::regex sin_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathSin\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, sin_re))
        {
            std::string var_name = match[1].str();
            std::string arg1_str = trim(match[2]);
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathSin", "'x'"))
            {
                return false;
            }

            long double result = __SIN(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // cos関数
    inline bool handle_cos(CTEXT &line,
                           DOUBLEV &double_vars,
                           INTV &int_vars,
                           int line_num,
                           STEXT &result_text,
                           GTEXTBUF buffer,
                           bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathCos"))
        {
            return false;
        }

        static const std::regex cos_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathCos\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, cos_re))
        {
            std::string var_name = match[1].str();
            std::string arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathCos", "'x'"))
            {
                return false;
            }

            long double result = __COS(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // tan関数
    inline bool handle_tan(CTEXT &line,
                           DOUBLEV &double_vars,
                           INTV &int_vars,
                           int line_num,
                           STEXT &result_text,
                           GTEXTBUF buffer,
                           bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathTan"))
        {
            return false;
        }

        static const std::regex tan_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathTan\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, tan_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathTan", "'x'"))
            {
                return false;
            }

            long double result = __TAN(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // asin関数
    inline bool handle_asin(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathASin"))
        {
            return false;
        }

        static const std::regex asin_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathASin\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, asin_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathASin", "'x'"))
            {
                return false;
            }

            if (!MathError::ArcSinError::arg_1_is_min2_max2(arg1_val,
                                                            line_num,
                                                            result_text,
                                                            buffer))
            {
                return false;
            }

            long double result = __ASIN(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // acos関数
    inline bool handle_acos(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathACos"))
        {
            return false;
        }

        static const std::regex acos_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathACos\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, acos_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathACos", "'x'"))
            {
                return false;
            }

            if (!MathError::ArcCosError::arg_1_is_min2_max0(arg1_val,
                                                            line_num,
                                                            result_text,
                                                            buffer))
            {
                return false;
            }

            long double result = __ACOS(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // atan関数
    inline bool handle_atan(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathATan"))
        {
            return false;
        }

        static const std::regex atan_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathATan\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, atan_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathATan", "'x'"))
            {
                return false;
            }

            long double result = __ATAN(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // PI関数
    inline bool handle_PI(CTEXT &line,
                          DOUBLEV &double_vars,
                          INTV &int_vars,
                          int line_num,
                          STEXT &result_text,
                          GTEXTBUF buffer,
                          bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPI"))
        {
            return false;
        }

        return true;
    }

    // Log2関数
    inline bool handle_log2(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathLog2"))
        {
            return false;
        }

        static const std::regex log2_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathLog2\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, log2_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathLog2", "'x'"))
            {
                return false;
            }

            long double result = __LOG2(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Log3関数
    inline bool handle_log3(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathLog3"))
        {
            return false;
        }

        static const std::regex log3_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathLog3\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, log3_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathLog3", "'x'"))
            {
                return false;
            }

            long double result = __LOG3(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Log4関数
    inline bool handle_log4(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathLog4"))
        {
            return false;
        }

        static const std::regex log4_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathLog4\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, log4_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathLog4", "'x'"))
            {
                return false;
            }

            long double result = __LOG4(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Sqrt関数
    inline bool handle_sqrt(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathSqrt"))
        {
            return false;
        }

        static const std::regex sqrt_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathSqrt\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, sqrt_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            double arg1_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg1_str, arg1_val,
                                   line_num, result_text, buffer,
                                   "MathSqrt", "'x'"))
            {
                return false;
            }

            if (!MathError::SquareRootError::arg_1_is_negative(arg1_val,
                                                               line_num,
                                                               result_text,
                                                               buffer))
            {
                return false;
            }

            long double result = __SQUARE_ROOT(arg1_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Cbrt関数
    inline bool handle_cbrt(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathCbrt"))
        {
            return false;
        }

        static const std::regex cbrt_re("(double|long long|int)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathCbrt\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, cbrt_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT arg_str = trim(match[3]);
            double arg_val;

            if (!math_arg_1_double(double_vars, int_vars,
                                   arg_str, arg_val,
                                   line_num, result_text, buffer,
                                   "MathCbrt", "'x'"))
            {
                return false;
            }

            if (!MathError::CubicNumberError::arg_1_is_negative(arg_val,
                                                                line_num,
                                                                result_text,
                                                                buffer))
            {
                return false;
            }

            long double result = __CUBE_ROOT(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Power関数
    inline bool handle_power(CTEXT &line,
                             DOUBLEV &double_vars,
                             LONG2V &long_long_vars,
                             INTV &int_vars,
                             int line_num,
                             STEXT &result_text,
                             GTEXTBUF buffer,
                             bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPower"))
        {
            return false;
        }

        static const std::regex power_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPower\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, power_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT base_str = trim(match[3]);
            STEXT exponent_str = trim(match[4]);
            long long base_val;
            long long exponent_val;

            if (!math_arg_2(double_vars, int_vars,
                            base_str, exponent_str,
                            base_val, exponent_val,
                            line_num, result_text, buffer,
                            "MathPower", "'base'", "'exponent'"))
            {
                return false;
            }

            double result = std::pow(base_val, exponent_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else // int or long long
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // Power2関数
    inline bool handle_2power(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPower2"))
        {
            return false;
        }

        static const std::regex power2_re("(double|long long|int)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPower2\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, power2_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT arg_str = trim(match[3]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathPower2", "'x'"))
            {
                return false;
            }

            if (type_name == "double")
            {
                double_vars[var_name] = arg_val * arg_val;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(arg_val * arg_val);
            }

            return true;
        }

        return true;
    }

    // Power3関数
    inline bool handle_3power(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPower3"))
        {
            return false;
        }

        static const std::regex power3_re("(double|long long|int)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPower3\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, power3_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT arg_str = trim(match[3]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathPower3", "'x'"))
            {
                return false;
            }

            if (type_name == "double")
            {
                double_vars[var_name] = arg_val * arg_val * arg_val;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(arg_val * arg_val * arg_val);
            }

            return true;
        }

        return true;
    }

    // Power4関数
    inline bool handle_4power(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPower4"))
        {
            return false;
        }

        static const std::regex power4_re("(double|long long|int)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPower4\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, power4_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT arg_str = trim(match[3]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathPower4", "'x'"))
            {
                return false;
            }

            if (type_name == "double")
            {
                double_vars[var_name] = std::pow(arg_val, 4);
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(std::pow(arg_val, 4));
            }

            return true;
        }

        return true;
    }

    // Power5関数
    inline bool handle_5power(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPower5"))
        {
            return false;
        }

        static const std::regex power5_re("(double|long long|int)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPower5\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, power5_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT arg_str = trim(match[3]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathPower5", "'x'"))
            {
                return false;
            }

            if (type_name == "double")
            {
                double_vars[var_name] = std::pow(arg_val, 5);
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(std::pow(arg_val, 5));
            }

            return true;
        }

        return true;
    }

    // fact関数
    inline bool handle_fact(CTEXT &line,
                            DOUBLEV &double_vars,
                            LONG2V &long_long_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathFact"))
        {
            return false;
        }

        static const std::regex fact_re("(double|long long|int)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathFact\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, fact_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT arg_str = trim(match[3]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathFact", "'x'"))
            {
                return false;
            }

            MathError::FactorialError::arg_1_is_negative(arg_val,
                                                         line_num,
                                                         result_text,
                                                         buffer);

            if (arg_val >= 0)
            {
                long long result = __FACTORIAL(arg_val);

                double_vars[var_name] = result;
            }

            return true;
        }

        return true;
    }

    // Permutation関数 (nPr)
    inline bool handle_permutation(CTEXT &line,
                                   DOUBLEV &double_vars,
                                   LONG2V &long_long_vars,
                                   INTV &int_vars,
                                   int line_num,
                                   STEXT &result_text,
                                   GTEXTBUF buffer,
                                   bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPermutation"))
        {
            return false;
        }

        static const std::regex permutation_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPermutation\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, permutation_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT n_str = trim(match[3]);
            STEXT r_str = trim(match[4]);
            long long n_val;
            long long r_val;

            if (!math_arg_2(double_vars, int_vars,
                            n_str, r_str,
                            n_val, r_val,
                            line_num, result_text, buffer,
                            "MathPermutation", "'n'", "'r'"))
            {
                return false;
            }

            MathError::PermutationError::arg_2_is_thats_all(n_val,
                                                            r_val,
                                                            line_num,
                                                            result_text,
                                                            buffer);
            MathError::PermutationError::arg_1_2_is_0_or_negative(n_val,
                                                                  r_val,
                                                                  line_num,
                                                                  result_text,
                                                                  buffer);

            long long result = __PERMUTATION(n_val, r_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // Combination関数 (nCr)
    inline bool handle_combination(CTEXT &line,
                                   DOUBLEV &double_vars,
                                   LONG2V &long_long_vars,
                                   INTV &int_vars,
                                   int line_num,
                                   STEXT &result_text,
                                   GTEXTBUF buffer,
                                   bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathCombination"))
        {
            return false;
        }

        static const std::regex combination_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathCombination\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, combination_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT n_str = trim(match[3]);
            STEXT r_str = trim(match[4]);
            long long n_val;
            long long r_val;

            if (!math_arg_2(double_vars, int_vars,
                            n_str, r_str,
                            n_val, r_val,
                            line_num, result_text, buffer,
                            "MathCombination", "'n'", "'r'"))
            {
                return false;
            }

            MathError::CombinationError::arg_2_is_thats_all(n_val, r_val, line_num, result_text, buffer);
            MathError::CombinationError::arg_1_2_is_0_or_negative(n_val, r_val, line_num, result_text, buffer);

            long long result = __COMBINATION(n_val, r_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // Integral関数 ---------->   MathIntegral(minX, maxX)
    inline bool handle_1integral(CTEXT &line,
                                 DOUBLEV &double_vars,
                                 LONG2V &long_long_vars,
                                 INTV &int_vars,
                                 int line_num,
                                 STEXT &result_text,
                                 GTEXTBUF buffer,
                                 bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathIntegral"))
        {
            return false;
        }

        static const std::regex integral_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathIntegral\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, integral_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT min_x = trim(match[3]);
            STEXT max_x = trim(match[4]);
            double ix_val;
            double ax_val;

            if (!math_arg_2_double(double_vars, int_vars,
                                   min_x, max_x,
                                   ix_val, ax_val,
                                   line_num, result_text, buffer,
                                   "MathIntegral", "'x'", "'y'"))
            {
                return false;
            }

            double result = __INTEGRAL(ix_val, ax_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // DoubleIntegral関数 ---->   MathTripleIntegra()
    inline bool handle_2Double_Integral(CTEXT &line,
                                        DOUBLEV &double_vars,
                                        LONG2V &long_long_vars,
                                        INTV &int_vars,
                                        int line_num,
                                        STEXT &result_text,
                                        GTEXTBUF buffer,
                                        bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathTripleIntegral"))
        {
            return false;
        }

        static const std::regex double_integral_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathTripleIntegral\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, double_integral_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT min_x = trim(match[3]);
            STEXT max_x = trim(match[4]);
            STEXT min_y = trim(match[5]);
            STEXT max_y = trim(match[6]);
            double ix_val;
            double ax_val;
            double iy_val;
            double ay_val;

            if (!math_arg_4_double(double_vars, int_vars,
                                   min_x, max_x, min_y, max_y,
                                   ix_val, ax_val, iy_val, ay_val,
                                   line_num, result_text, buffer,
                                   "MathTripleIntegral", "'x'", "'y'",
                                   "'dx'", "'dy'"))
            {
                return false;
            }

            double result = __DOUBLE_INTEGRAL(ix_val, ax_val, iy_val, ay_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // TripleIntegral関数 ---->   MathTripleIntegral()
    inline bool handle_3Triple_Integral(CTEXT &line,
                                        DOUBLEV &double_vars,
                                        LONG2V &long_long_vars,
                                        INTV &int_vars,
                                        int line_num,
                                        STEXT &result_text,
                                        GTEXTBUF buffer,
                                        bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathTripleIntegral"))
        {
            return false;
        }

        static const std::regex triple_integral_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathTripleIntegral\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, triple_integral_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT min_x = trim(match[3]);
            STEXT max_x = trim(match[4]);
            STEXT min_y = trim(match[5]);
            STEXT max_y = trim(match[6]);
            STEXT min_z = trim(match[7]);
            STEXT max_z = trim(match[8]);
            double ix_val;
            double ax_val;
            double iy_val;
            double ay_val;
            double iz_val;
            double az_val;

            if (!math_arg_6_double(double_vars, int_vars,
                                   min_x, max_x, min_y, max_y, min_z, max_z,
                                   ix_val, ax_val, iy_val, ay_val, iz_val, az_val,
                                   line_num, result_text, buffer,
                                   "MathTripleIntegral", "'x'", "'y'",
                                   "'z'", "'dx'", "'dy'", "'dz'"))
            {
                return false;
            }

            double result = __TRIPLE_INTEGRAL(ix_val, ax_val, iy_val, ay_val, iz_val, az_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // TetraIntegral関数  ---->   MathTetraIntegral()
    inline bool handle_4Tetra_Integral(CTEXT &line,
                                       DOUBLEV &double_vars,
                                       LONG2V &long_long_vars,
                                       INTV &int_vars,
                                       int line_num,
                                       STEXT &result_text,
                                       GTEXTBUF buffer,
                                       bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathTetraIntegral"))
        {
            return false;
        }

        static const std::regex tetra_integral_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathTetraIntegral\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, tetra_integral_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT min_x = trim(match[3]);
            STEXT max_x = trim(match[4]);
            STEXT min_y = trim(match[5]);
            STEXT max_y = trim(match[6]);
            STEXT min_z = trim(match[7]);
            STEXT max_z = trim(match[8]);
            STEXT min_w = trim(match[9]);
            STEXT max_w = trim(match[10]);
            double ix_val;
            double ax_val;
            double iy_val;
            double ay_val;
            double iz_val;
            double az_val;
            double iw_val;
            double aw_val;

            if (!math_arg_8_double(double_vars, int_vars,
                                   min_x, max_x, min_y, max_y, min_z, max_z, min_w, max_w,
                                   ix_val, ax_val, iy_val, ay_val, iz_val, az_val, iw_val, aw_val,
                                   line_num, result_text, buffer,
                                   "MathTetraIntegral", "'x'", "'y'",
                                   "'z'", "'w'", "'dx'", "'dy'", "'dz'", "'dw'"))
            {
                return false;
            }

            double result = __4__TETRA_INTEGRAL(ix_val, ax_val, iy_val, ay_val, iz_val, az_val, iw_val, aw_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // PentaIntegral関数  ---->   MathPentaIntegral()
    inline bool handle_5Penta_Integral(CTEXT &line,
                                       DOUBLEV &double_vars,
                                       LONG2V &long_long_vars,
                                       INTV &int_vars,
                                       int line_num,
                                       STEXT &result_text,
                                       GTEXTBUF buffer,
                                       bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "PentaIntegral"))
        {
            return false;
        }

        static const std::regex penta_integral_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPentaIntegral\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^,]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, penta_integral_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT min_x = trim(match[3]);
            STEXT max_x = trim(match[4]);
            STEXT min_y = trim(match[5]);
            STEXT max_y = trim(match[6]);
            STEXT min_z = trim(match[7]);
            STEXT max_z = trim(match[8]);
            STEXT min_w = trim(match[9]);
            STEXT max_w = trim(match[10]);
            STEXT min_v = trim(match[11]);
            STEXT max_v = trim(match[12]);
            double ix_val;
            double ax_val;
            double iy_val;
            double ay_val;
            double iz_val;
            double az_val;
            double iw_val;
            double aw_val;
            double iv_val;
            double av_val;

            if (!math_arg_10_double(double_vars, int_vars,
                                    min_x, max_x, min_y, max_y, min_z, max_z, min_w, max_w, min_v, max_v,
                                    ix_val, ax_val, iy_val, ay_val, iz_val, az_val, iw_val, aw_val, iv_val, av_val,
                                    line_num, result_text, buffer,
                                    "MathPentaIntegral", "'x'", "'y'",
                                    "'z'", "'w'", "'v'", "'dx'", "'dy'", "'dz'", "'dw'", "'dv'"))
            {
                return false;
            }

            double result = __5__PENTA_INTEGRAL(ix_val, ax_val, iy_val, ay_val, iz_val, az_val, iw_val, aw_val, iv_val, av_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // 1EQT関数 (一次方程式)
    inline bool handle_1_equation(CTEXT &line,
                                  DOUBLEV &double_vars,
                                  LONG2V &long_long_vars,
                                  INTV &int_vars,
                                  int line_num,
                                  STEXT &result_text,
                                  GTEXTBUF buffer,
                                  bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "Math1EQT"))
        {
            return false;
        }

        static const std::regex EQT_1_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*Math1EQT\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, EQT_1_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT a = trim(match[3]);
            STEXT b = trim(match[4]);
            STEXT c = trim(match[5]);
            STEXT d = trim(match[6]);
            double a_val;
            double b_val;
            double c_val;
            double d_val;

            if (!math_arg_4_double(double_vars, int_vars,
                                   a, b, c, d,
                                   a_val, b_val, c_val, d_val,
                                   line_num, result_text, buffer,
                                   "Math1EQT", "'a'", "'b'", "'c'", "'d'"))
            {
                return false;
            }

            double result = __LINEAR_EQUATION(a_val, b_val, c_val, d_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // 2EQT関数
    inline bool handle_2_equation(CTEXT &line,
                                  DOUBLEV &double_vars,
                                  LONG2V &long_long_vars,
                                  INTV &int_vars,
                                  int line_num,
                                  STEXT &result_text,
                                  GTEXTBUF buffer,
                                  bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "Math2EQT"))
        {
            return false;
        }

        static const std::regex EQT_2_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*Math2EQT\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, EQT_2_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT a = trim(match[3]);
            STEXT b = trim(match[4]);
            STEXT c = trim(match[5]);
            STEXT d = trim(match[6]);
            double a_val;
            double b_val;
            double c_val;
            double d_val;

            if (!math_arg_4_double(double_vars, int_vars,
                                   a, b, c, d,
                                   a_val, b_val, c_val, d_val,
                                   line_num, result_text, buffer,
                                   "Math2EQT", "'a'", "'b'", "'c'", "'d'"))
            {
                return false;
            }

            double result = __QUADRATIC_EQUATION(a_val, b_val, c_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // 3EQT関数 (カルダノ公式)
    inline bool handle_3_equation(CTEXT &line,
                                  DOUBLEV &double_vars,
                                  LONG2V &long_long_vars,
                                  INTV &int_vars,
                                  int line_num,
                                  STEXT &result_text,
                                  GTEXTBUF buffer,
                                  bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "Math3EQT"))
        {
            return false;
        }

        static const std::regex EQT_3_re("(int|double|long long)\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*Math3EQT\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, EQT_3_re))
        {
            STEXT type_name = match[1];
            STEXT var_name = match[2];
            STEXT a = trim(match[3]);
            STEXT b = trim(match[4]);
            STEXT c = trim(match[5]);
            STEXT d = trim(match[6]);
            double a_val;
            double b_val;
            double c_val;
            double d_val;

            if (!math_arg_4_double(double_vars, int_vars,
                                   a, b, c, d,
                                   a_val, b_val, c_val, d_val,
                                   line_num, result_text, buffer,
                                   "Math3EQT", "'a'", "'b'", "'c'", "'d'"))
            {
                return false;
            }

            double result = __CUBIC_EQUATION(a_val, b_val, c_val, d_val);

            if (type_name == "double")
            {
                double_vars[var_name] = result;
            }
            else
            {
                long_long_vars[var_name] = static_cast<long long>(result);
            }

            return true;
        }

        return true;
    }

    // Phi関数 (ファイ関数)
    inline bool handle_phi(CTEXT &line,
                           DOUBLEV &double_vars,
                           INTV &int_vars,
                           int line_num,
                           STEXT &result_text,
                           GTEXTBUF buffer,
                           bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPhi"))
        {
            return false;
        }

        static const std::regex phi_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPhi\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, phi_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = trim(match[2]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars, arg_str, arg_val, line_num, result_text, buffer, "MathPhi", "'arg'"))
            {
                return false;
            }

            long long result = __PHI_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Mobius関数 (メビウス関数)
    inline bool handle_mobius(CTEXT &line,
                              DOUBLEV &double_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathMobius"))
        {
            return false;
        }

        static const std::regex mobius_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathMobius\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, mobius_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = trim(match[2]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathMobius", "'arg'"))
            {
                return false;
            }

            long long result = __MOBIUS_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Divisor0関数 (約数関数 sqrt(0) )
    inline bool handle_divisor_0(CTEXT &line,
                                 DOUBLEV &double_vars,
                                 INTV &int_vars,
                                 int line_num,
                                 STEXT &result_text,
                                 GTEXTBUF buffer,
                                 bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathDivisor0"))
        {
            return false;
        }

        static const std::regex div0_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDiv0\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, div0_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = trim(match[2]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathDiv0", "'arg'"))
            {
                return false;
            }

            long long result = __DIVISOR_FUNCTION_0(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Divisor1関数 (約数関数 sqrt(1) )
    inline bool handle_divisor_1(CTEXT &line,
                                 DOUBLEV &double_vars,
                                 LONG2V &long_long_vars,
                                 INTV &int_vars,
                                 int line_num,
                                 STEXT &result_text,
                                 GTEXTBUF buffer,
                                 bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathDivisor1"))
        {
            return false;
        }

        static const std::regex div1_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDiv1\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, div1_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathDiv1", "'arg'"))
            {
                return false;
            }

            long long result = __DIVISOR_FUNCTION_1(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    /*
    // DivisorSort関数 (約数関数 : ソート)
    inline bool handle_divisor_sort(CTEXT &line,
                                    DOUBLEV &double_vars,
                                    LONG2V &long_long_vars,
                                    INTV &int_vars,
                                    int line_num,
                                    STEXT &result_text,
                                    GTEXTBUF buffer,
                                    bool is_imported)
    {
        if (!is_imported)
        {
            result_text += ErrorLogic::build_msg(line_num, "The 'math' library is required to use 'MathDivS'. Please add 'import ( \"math\" );'");
            ErrorLogic::highlight_line(buffer, line_num);

            return false;
        }

        static const std::regex divs_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDivS\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, divs_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (double_vars.count(arg_str))
            {
                arg_val = static_cast<long long>(double_vars.at(arg_str));
            }
            else if (int_vars.count(arg_str))
            {
                arg_val = static_cast<long long>(int_vars.at(arg_str));
            }
            else
            {
                try
                {
                    arg_val = std::stoll(arg_str);
                }
                catch (const std::invalid_argument &)
                {
                    result_text += ErrorLogic::build_msg(line_num, "Invalid argument for MathDivS. '" + arg_str + "' is not a number or a defined variable.");
                    ErrorLogic::highlight_line(buffer, line_num);
                    return false;
                }
            }

            long long result = __DIVISOR_FUNCTION_SORT_VER(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }
    */

    // Prime関数 (素数判定)
    inline bool handle_prime(CTEXT &line,
                             DOUBLEV &double_vars,
                             INTV &int_vars,
                             int line_num,
                             STEXT &result_text,
                             GTEXTBUF buffer,
                             bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPrime"))
        {
            return false;
        }

        static const std::regex prime_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPrime\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, prime_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathPrime", "'arg'"))
            {
                return false;
            }

            long long result = __PRIME(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // extGCD関数 (拡張ユークリッド互除法関数)
    inline bool handle_extGCD(CTEXT &line,
                              DOUBLEV &double_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathextGCD"))
        {
            return false;
        }

        static const std::regex extGCD_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathExtGCD\\s*\\(\\s*([^;]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, extGCD_re))
        {
            STEXT var_name = match[1];
            STEXT a = trim(match[2]);
            STEXT b = trim(match[3]);
            STEXT c = trim(match[4]);
            STEXT d = trim(match[5]);
            long long a_val;
            long long b_val;
            long long c_val;
            long long d_val;

            if (!math_arg_4(double_vars, int_vars,
                            a, b, c, d,
                            a_val, b_val, c_val, d_val,
                            line_num, result_text, buffer,
                            "MathExtGCD", "'a'", "'b'", "'c'", "'d'"))
            {
                return false;
            }

            long long result = __EXT_GCD(a_val, b_val, c_val, d_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Bell関数 (ベル関数)
    inline bool handle_bell(CTEXT &line,
                            DOUBLEV &double_vars,
                            INTV &int_vars,
                            int line_num,
                            STEXT &result_text,
                            GTEXTBUF buffer,
                            bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathBell"))
        {
            return false;
        }

        static const std::regex bell_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathBell\\s*\\(\\s*([^;]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, bell_re))
        {
            STEXT var_name = match[1];
            STEXT a = trim(match[2]);
            STEXT b = trim(match[3]);
            STEXT c = trim(match[4]);
            long long a_val;
            long long b_val;
            long long c_val;

            if (!math_arg_3(double_vars, int_vars,
                            a, b, c,
                            a_val, b_val, c_val,
                            line_num, result_text, buffer,
                            "MathBell", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            long long result = __BELL_FUNCTION(a_val, b_val, c_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Gamma関数 (ガンマ関数 ( 小数点の階乗 ) )
    inline bool handle_gamma(CTEXT &line,
                             DOUBLEV &double_vars,
                             INTV &int_vars,
                             int line_num,
                             STEXT &result_text,
                             GTEXTBUF buffer,
                             bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathGamma"))
        {
            return false;
        }

        static const std::regex gamma_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathGamma\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, gamma_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = trim(match[2]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathGamma", "'arg'"))
            {
                return false;
            }

            long long result = __GAMMA_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Catalan関数 (カタラン関数)
    inline bool handle_catalan(CTEXT &line,
                               DOUBLEV &double_vars,
                               INTV &int_vars,
                               int line_num,
                               STEXT &result_text,
                               GTEXTBUF buffer,
                               bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathCatalan"))
        {
            return false;
        }

        static const std::regex catalan_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathCatalan\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, catalan_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = trim(match[2]);
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathCatalan", "'arg'"))
            {
                return false;
            }

            long long result = __CATALAN_FUNCTION_DP(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // ECatalan関数 (拡張カタラン関数 ( 効率化 ) )
    inline bool handle_Ecatalan(CTEXT &line,
                                DOUBLEV &double_vars,
                                INTV &int_vars,
                                int line_num,
                                STEXT &result_text,
                                GTEXTBUF buffer,
                                bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathECatalan"))
        {
            return false;
        }

        static const std::regex Ecatalan_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathECatalan\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, Ecatalan_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathECatalan", "'arg'"))
            {
                return false;
            }

            int result = __CATALAN_FUNCTION_EFFICIENT(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Fibonacci関数 (フィボナッチ関数)
    inline bool handle_fibonacci(CTEXT &line,
                                 DOUBLEV &double_vars,
                                 INTV &int_vars,
                                 int line_num,
                                 STEXT &result_text,
                                 GTEXTBUF buffer,
                                 bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathFibonacci"))
        {
            return false;
        }

        static const std::regex fibonacci_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathFibonacci\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, fibonacci_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathFibonacci", "'arg'"))
            {
                return false;
            }

            long long result = __FIBONACCI_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Lucas関数 (ルーカス関数)
    inline bool handle_lucas(CTEXT &line,
                             DOUBLEV &double_vars,
                             INTV &int_vars,
                             int line_num,
                             STEXT &result_text,
                             GTEXTBUF buffer,
                             bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathLucas"))
        {
            return false;
        }

        static const std::regex lucas_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathLucas\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, lucas_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathLucas", "'arg'"))
            {
                return false;
            }

            long long result = __LUCAS_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // AAiry関数 (エアリー関数A)
    inline bool handle_Aairy(CTEXT &line,
                             DOUBLEV &double_vars,
                             INTV &int_vars,
                             int line_num,
                             STEXT &result_text,
                             GTEXTBUF buffer,
                             bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathAAiry"))
        {
            return false;
        }

        static const std::regex aairy_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathAAiry\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, aairy_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathAAiry", "'arg'"))
            {
                return false;
            }

            long long result = __AIRY_FUNCTION_A(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // BAiry関数 (エアリー関数B)
    inline bool handle_Bairy(CTEXT &line,
                             DOUBLEV &double_vars,
                             INTV &int_vars,
                             int line_num,
                             STEXT &result_text,
                             GTEXTBUF buffer,
                             bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathBAiry"))
        {
            return false;
        }

        static const std::regex bairy_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathBAiry\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, bairy_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathBAiry", "'arg'"))
            {
                return false;
            }

            long long result = __AIRY_FUNCTION_B(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // DwIntegral関数 (ドーソンインテグラル関数)
    inline bool handle_dw_integral(CTEXT &line,
                                   DOUBLEV &double_vars,
                                   INTV &int_vars,
                                   int line_num,
                                   STEXT &result_text,
                                   GTEXTBUF buffer,
                                   bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathDwintegral"))
        {
            return false;
        }

        static const std::regex dw_integral_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDwIntegral\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, dw_integral_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathDwIntegral", "'arg'"))
            {
                return false;
            }

            long long result = __DAWSON_INTEGRAL(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // FreIntegral関数 (フレネルインテグラル関数)
    inline bool handle_fre_integral(CTEXT &line,
                                    DOUBLEV &double_vars,
                                    INTV &int_vars,
                                    int line_num,
                                    STEXT &result_text,
                                    GTEXTBUF buffer,
                                    bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathFreIntegral"))
        {
            return false;
        }

        static const std::regex fre_integral_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathFreIntegral\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, fre_integral_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathFreIntegral", "'arg'"))
            {
                return false;
            }

            long long result = __DAWSON_INTEGRAL(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Clausen関数
    inline bool handle_clausen(CTEXT &line,
                               DOUBLEV &double_vars,
                               INTV &int_vars,
                               int line_num,
                               STEXT &result_text,
                               GTEXTBUF buffer,
                               bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathClausen"))
        {
            return false;
        }

        static const std::regex clausen_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathClausen\\s*\\(\\s*([^;]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, clausen_re))
        {
            STEXT var_name = match[1];
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathClausen", "'arg'"))
            {
                return false;
            }

            long long result = __CLAUSENCL2_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // LerTransc関数 (ラーチ超越関数)
    inline bool handle_ler_transc(CTEXT &line,
                                  DOUBLEV &double_vars,
                                  INTV &int_vars,
                                  int line_num,
                                  STEXT &result_text,
                                  GTEXTBUF buffer,
                                  bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathLerTransc"))
        {
            return false;
        }

        static const std::regex ler_transc_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathLerTransc\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, ler_transc_re))
        {
            STEXT var_name = match[1].str();
            STEXT a_str = match[2];
            STEXT b_str = match[3];
            STEXT c_str = match[4];
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars,
                            a_str, b_str, c_str,
                            a_val, b_val, c_val,
                            line_num, result_text, buffer,
                            "MathLerTransc", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            MathError::LerTranscError::arg_3_is_negative(c_val, line_num, result_text, buffer);
            MathError::LerTranscError::arg_1_is_positive(a_val, line_num, result_text, buffer);
            MathError::LerTranscError::arg_1_is_1_and_arg_2_is_1_below(a_val, b_val,
                                                                       line_num,
                                                                       result_text,
                                                                       buffer);

            long long result = __LERCH_TRANSCENDENT(a_val, b_val, c_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // PolyLog関数
    inline bool handle_poly_log(CTEXT &line,
                                DOUBLEV &double_vars,
                                LONG2V &long_long_vars,
                                INTV &int_vars,
                                int line_num,
                                STEXT &result_text,
                                GTEXTBUF buffer,
                                bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPolyLog"))
        {
            return false;
        }

        static const std::regex poly_log_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPolyLog\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, poly_log_re))
        {
            STEXT var_name = match[1].str();
            STEXT a_str = match[2];
            STEXT b_str = match[3];
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars,
                            a_str, b_str,
                            a_val, b_val,
                            line_num, result_text, buffer,
                            "MathPolyLog", "'a'", "'b'"))
            {
                return false;
            }

            long long result = __POLYLOG_FUNCTION(a_val, b_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // HWzeta関数
    inline bool handle_hwzeta(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathHWzeta"))
        {
            return false;
        }

        static const std::regex hw_zeta_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathHWzeta\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, hw_zeta_re))
        {
            STEXT var_name = match[1].str();
            STEXT a_str = match[2];
            STEXT b_str = match[3];
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars,
                            a_str, b_str,
                            a_val, b_val,
                            line_num, result_text, buffer,
                            "MathHEzeta", "'a'", "'b'"))
            {
                return false;
            }

            long long result = __HURWITZ_ZETA_FUNCTION(a_val, b_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // BarnesInteger関数
    inline bool handle_barnes_integer(CTEXT &line,
                                      DOUBLEV &double_vars,
                                      LONG2V &long_long_vars,
                                      INTV &int_vars,
                                      int line_num,
                                      STEXT &result_text,
                                      GTEXTBUF buffer,
                                      bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathBarnesInteger"))
        {
            return false;
        }

        static const std::regex bar_int_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathBarnesInteger\\s*\\(\\s*([^,]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, bar_int_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathBarnesInteger", "'arg'"))
            {
                return false;
            }

            long long result = __BARNES_G_FUNCTION_INTEGER_VER(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // BarnesReal関数
    inline bool handle_barnes_real(CTEXT &line,
                                   DOUBLEV &double_vars,
                                   LONG2V &long_long_vars,
                                   INTV &int_vars,
                                   int line_num,
                                   STEXT &result_text,
                                   GTEXTBUF buffer,
                                   bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathBarnesReal"))
        {
            return false;
        }

        static const std::regex bar_real_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathBarnesReal\\s*\\(\\s*([^,]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, bar_real_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathBarnesReal", "'a'"))
            {
                return false;
            }

            long long result = __BARNES_G_FUNCTION_REAL_VER(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Digamma関数
    inline bool handle_di_gamma(CTEXT &line,
                                DOUBLEV &double_vars,
                                LONG2V &long_long_vars,
                                INTV &int_vars,
                                int line_num,
                                STEXT &result_text,
                                GTEXTBUF buffer,
                                bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathDigamma"))
        {
            return false;
        }

        static const std::regex digamma_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDigamma\\s*\\(\\s*([^,]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, digamma_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathDigamma", "'a'"))
            {
                return false;
            }

            long long result = __DI_GAMMA_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Trigamma関数
    inline bool handle_tri_gamma(CTEXT &line,
                                 DOUBLEV &double_vars,
                                 LONG2V &long_long_vars,
                                 INTV &int_vars,
                                 int line_num,
                                 STEXT &result_text,
                                 GTEXTBUF buffer,
                                 bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathTrigamma"))
        {
            return false;
        }

        static const std::regex tri_gamma_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathTrigamma\\s*\\(\\s*([^,]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, tri_gamma_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg_str = match[2];
            long long arg_val;

            if (!math_arg_1(double_vars, int_vars,
                            arg_str, arg_val,
                            line_num, result_text, buffer,
                            "MathTrigamma", "'a'"))
            {
                return false;
            }

            long long result = __TRI_GAMMA_FUNCTION(arg_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Polygamma関数
    inline bool handle_poly_gamma(CTEXT &line,
                                  DOUBLEV &double_vars,
                                  LONG2V &long_long_vars,
                                  INTV &int_vars,
                                  int line_num,
                                  STEXT &result_text,
                                  GTEXTBUF buffer,
                                  bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPolygamma"))
        {
            return false;
        }

        static const std::regex poly_gamma_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathPolygamma\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, poly_gamma_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            STEXT arg2_str = match[3];
            long long arg1_val, arg2_val;

            if (!math_arg_2(double_vars, int_vars,
                            arg1_str, arg2_str,
                            arg1_val, arg2_val,
                            line_num, result_text, buffer,
                            "MathPolygamma", "'a'", "'b'"))
            {
                return false;
            }

            long long result = __POLY_GAMMA_FUNCTION(arg1_val, arg2_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // Weiss関数
    inline bool handle_weiss(CTEXT &line,
                             DOUBLEV &double_vars,
                             LONG2V &long_long_vars,
                             INTV &int_vars,
                             int line_num,
                             STEXT &result_text,
                             GTEXTBUF buffer,
                             bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathWeiss"))
        {
            return false;
        }

        static const std::regex weierstrass_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathWeiss\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, weierstrass_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            STEXT arg2_str = match[3];
            STEXT arg3_str = match[4];
            STEXT arg4_str = match[5];
            long long arg1_val, arg2_val, arg3_val, arg4_val;

            if (!math_arg_4(double_vars, int_vars,
                            arg1_str, arg2_str, arg3_str, arg4_str,
                            arg1_val, arg2_val, arg3_val, arg4_val,
                            line_num, result_text, buffer,
                            "MathWeiss", "'a'", "'b'", "'c'", "'d'"))
            {
                return false;
            }

            long long result = __WEIERSTRASS_FUNCTION(arg1_val, arg2_val, arg3_val, arg4_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // JacoSN関数
    inline bool handle_jacosn(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathJacoSN"))
        {
            return false;
        }

        static const std::regex jacosn_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathJacoSN\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, jacosn_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            STEXT arg2_str = match[3];
            STEXT arg3_str = match[4];
            STEXT arg4_str = match[5];
            long long arg1_val, arg2_val, arg3_val, arg4_val;

            if (!math_arg_4(double_vars, int_vars,
                            arg1_str, arg2_str, arg3_str, arg4_str,
                            arg1_val, arg2_val, arg3_val, arg4_val,
                            line_num, result_text, buffer,
                            "MathJacoSN", "'a'", "'b'", "'c'", "'d'"))
            {
                return false;
            }

            long long result = __JACOBI_SN(arg1_val, arg2_val, arg3_val, arg4_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // JacoCN関数
    inline bool handle_jacocn(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathJacoCN"))
        {
            return false;
        }

        static const std::regex jacocn_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathJacoCN\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, jacocn_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            STEXT arg2_str = match[3];
            STEXT arg3_str = match[4];
            STEXT arg4_str = match[5];
            STEXT arg5_str = match[6];
            long long arg1_val, arg2_val, arg3_val, arg4_val, arg5_val;

            if (!math_arg_5(double_vars, int_vars,
                            arg1_str, arg2_str, arg3_str, arg4_str, arg5_str,
                            arg1_val, arg2_val, arg3_val, arg4_val, arg5_val,
                            line_num, result_text, buffer,
                            "MathJacoCN", "'a'", "'b'", "'c'", "'d'", "'e'"))
            {
                return false;
            }

            MathError::Jacobi_CN_Error::handle_arg_2_0_val_or_1(arg2_val, line_num, result_text, buffer);

            long long result = __JACOBI_CN(arg1_val, arg2_val, arg3_val, arg4_val, arg5_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // JacoDN関数
    inline bool handle_jacodn(CTEXT &line,
                              DOUBLEV &double_vars,
                              LONG2V &long_long_vars,
                              INTV &int_vars,
                              int line_num,
                              STEXT &result_text,
                              GTEXTBUF buffer,
                              bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathJacoDN"))
        {
            return false;
        }

        static const std::regex jacodn_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathJacoDN\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, jacodn_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            STEXT arg2_str = match[3];
            long long arg1_val, arg2_val;

            if (!math_arg_2(double_vars, int_vars,
                            arg1_str, arg2_str,
                            arg1_val, arg2_val,
                            line_num, result_text, buffer,
                            "MathJacoDN", "'a'", "'b'"))
            {
                return false;
            }

            long long result = __JACOBI_DN(arg1_val, arg2_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // WeissP関数
    inline bool handle_weiss_P(CTEXT &line,
                               DOUBLEV &double_vars,
                               LONG2V &long_long_vars,
                               INTV &int_vars,
                               int line_num,
                               STEXT &result_text,
                               GTEXTBUF buffer,
                               bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathWeissP"))
        {
            return false;
        }

        static const std::regex weiss_p_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathWeissP\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, weiss_p_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            STEXT arg2_str = match[3];
            STEXT arg3_str = match[4];
            long long arg1_val, arg2_val, arg3_val;

            if (!math_arg_3(double_vars, int_vars,
                            arg1_str, arg2_str, arg3_str,
                            arg1_val, arg2_val, arg3_val,
                            line_num, result_text, buffer,
                            "MathWeissP", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            long long result = __WEIERSTRASS_P_FUNCTION(arg1_val, arg2_val, arg3_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    // jacoT1関数
    inline bool handle_jaco_T1(CTEXT &line,
                               DOUBLEV &double_vars,
                               LONG2V &long_long_vars,
                               INTV &int_vars,
                               int line_num,
                               STEXT &result_text,
                               GTEXTBUF buffer,
                               bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathJacoT1"))
        {
            return false;
        }

        static const std::regex jacot1_re("double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathJacoT1\\s*\\(\\s*([^,]+)\\s*,\\s*([^;]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, jacot1_re))
        {
            STEXT var_name = match[1].str();
            STEXT arg1_str = match[2];
            STEXT arg2_str = match[3];
            long long arg1_val, arg2_val;

            if (!math_arg_2(double_vars, int_vars,
                            arg1_str, arg2_str,
                            arg1_val, arg2_val,
                            line_num, result_text, buffer,
                            "MathJacoT1", "'x'", "'y'"))
            {
                return false;
            }

            long long result = __JACOBI_THETA_1(arg1_val, arg2_val);

            double_vars[var_name] = result;

            return true;
        }

        return true;
    }

    /* MathSvd function. */
    inline bool handle_math_svd(const std::string &line,
                                std::map<std::string, double> &double_vars,
                                std::map<std::string, long long> &long_long_vars,
                                std::map<std::string, int> &int_vars,
                                int line_num,
                                std::string &result_text,
                                Glib::RefPtr<Gtk::TextBuffer> buffer,
                                bool is_imported)
    {
        if (!ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathSvd"))
        {
            return false;
        }

        static const std::regex svd_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "ARM64MathSvd\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
            "\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
            "\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, svd_re))
        {
            std::string var_name = match[1].str();
            MathArgumentParser args(match, double_vars, int_vars,
                                    line_num, result_text, buffer);
            long long arg_values[11] = {};
            if (!args.arg_jud(arg_values, "ARM64MathSvd"))
            {
                return false;
            }

            double result;
#if defined(_M_ARM64) || defined(__aarch64__)
            DWORD dll_error = ERROR_SUCCESS;
            if (!Assembly::Module::try_svd_scalar(arg_values[0], arg_values[1],
                                                  arg_values[2], arg_values[3],
                                                  arg_values[4], arg_values[5],
                                                  result, dll_error))
            {
                result_text += ErrorLogic::build_msg(
                    line_num,
                    "Failed to load dll\\__arm64_svd.dll or resolve __r_svd_scalar. Windows error: " +
                        std::to_string(dll_error));
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }
#else
            result = __r_svd(arg_values[0], arg_values[1],
                             arg_values[2], arg_values[3],
                             arg_values[4], arg_values[5]);
#endif

            double_vars[var_name] = result;

            return true;
        }

        return false;
    }

    /**
     *
     * @brief MathInverseMatrix() 関数
     *
     */
    inline bool handle_math_inverse_matrix(const std::string &line,
                                           std::map<std::string, double> &double_vars,
                                           std::map<std::string, int> &int_vars,
                                           ArrayVariables::Store &array_store,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool math_imported,
                                           bool array_imported)
    {
        if (!math_imported)
        {
            ImportError::is_math_imported(
                line_num, result_text, buffer, math_imported, "MathInverseMatrix()");
            return false;
        }

        if (!array_imported)
        {
            ImportError::is_array_imported(
                line_num, result_text, buffer, array_imported, "MathInverseMatrix()");
            return false;
        }

        static const std::regex math_inverse_matrix_re(
            "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "MathInverseMatrix\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,"
            "\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
        std::smatch match;

        if (std::regex_match(line, match, math_inverse_matrix_re))
        {
            std::string var_name = match[1].str();
            MathArgumentParser args(
                match, double_vars, int_vars, line_num, result_text, buffer);
            double arg_values[11] = {};
            if (!args.arg_double_jud(arg_values, "MathInverseMatrix"))
            {
                return false;
            }

            double inverse[4] = {};
            if (!__inverse_matrix(arg_values[0], arg_values[1],
                                  arg_values[2], arg_values[3], inverse))
            {
                result_text += ErrorLogic::build_msg(
                    line_num, "MathInverseMatrix requires a nonsingular 2x2 matrix.");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            array_store.variables[var_name] = {
                "double",
                std::vector<double>{inverse[0], inverse[1], inverse[2], inverse[3]}};
            return true;
        }

        result_text += ErrorLogic::build_msg(
            line_num,
            "Invalid MathInverseMatrix syntax. Use Array<double> inverse = MathInverseMatrix(a, b, c, d);");
        ErrorLogic::highlight_line(buffer, line_num);
        return false;
    }

    /**
     *
     * @brief MathAverage function.
     *
     */
    inline bool handle_math_average(const std::string &line,
                                    std::map<std::string, double> &double_vars,
                                    std::map<std::string, int> &int_vars,
                                    int line_num,
                                    std::string &result_text,
                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                    bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathAverage()");
            return false;
        }

        static const std::regex math_average_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "MathAverage\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*\\)\\");
        std::smatch match;

        if (std::regex_search(line, match, math_average_re))
        {
            std::string var_name = match[1].str();
            MathArgumentParser args(match, double_vars, int_vars, line_num, result_text, buffer);
            double arg_values[11] = {};

            if (!args.arg_double_jud(arg_values, "MathAverage"))
            {
                return false;
            }

            double average[2] = {};
            if (!__average(std::stoi(match[2]), std::stoi(match[3])))
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid MathAverage().\n");
                ErrorLogic::highlight_line(buffer, line_num);

                return false;
            }

            return true;
        }

        return false;
    }

    inline bool handle_standard_deviation(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathStdDeviation()");
            return false;
        }

        static const std::regex standard_deviation_re(
            "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "MathStdDeviation\\s*\\(\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
        std::smatch match;

        if (std::regex_search(line, match, standard_deviation_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "MathStdDeviation", "'a'", "'b'"))
            {
                return false;
            }

            int arr_size = static_cast<int>(b_val - a_val + 1);
            if (arr_size <= 0)
            {
                result_text = "Error: Invalid range for MathStdDeviation";
                return false;
            }

            int *arr = new int[arr_size];
            for (int i = 0; i < arr_size; i++)
            {
                arr[i] = static_cast<int>(a_val + i);
            }

            double result = __standard_deviation(arr, arr_size);
            delete[] arr;

            double_vars[var_name] = result;
            return true;
        }
        return false;
    }

    inline bool handle_mode(const std::string &line,
                            std::map<std::string, double> &double_vars,
                            std::map<std::string, int> &int_vars,
                            int line_num,
                            std::string &result_text,
                            Glib::RefPtr<Gtk::TextBuffer> buffer,
                            bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathMode()");
            return false;
        }

        static const std::regex mode_re(
            "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "MathMode\\s*\\(\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
        std::smatch match;

        if (std::regex_search(line, match, mode_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "MathMode", "'a'", "'b'"))
            {
                return false;
            }

            int arr_size = static_cast<int>(b_val - a_val + 1);
            if (arr_size <= 0)
            {
                return false;
            }

            int *arr = new int[arr_size];
            for (int i = 0; i < arr_size; i++)
            {
                arr[i] = static_cast<int>(a_val + i);
            }

            double result = __mode(arr, arr_size);
            delete[] arr;

            double_vars[var_name] = result;
            return true;
        }

        return false;
    }

    /**
     *
     * @brief MathQuartile function
     *
     */
    inline bool handle_math_quartile(const std::string &line,
                                     std::map<std::string, double> &double_vars,
                                     std::map<std::string, int> &int_vars,
                                     int line_num,
                                     std::string &result_text,
                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                     bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathQuartile()");
            return false;
        }

        static const std::regex math_quartile_re(
            "^double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "MathQuartile\\s*\\(\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
        std::smatch match;

        if (std::regex_search(line, match, math_quartile_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "MathQuartile", "'a'", "'b'"))
            {
                return false;
            }

            int arr_size = static_cast<int>(b_val - a_val + 1);
            if (arr_size <= 0)
            {
                return false;
            }

            int *arr = new int[arr_size];
            for (int i = 0; i < arr_size; i++)
            {
                arr[i] = static_cast<int>(a_val + i);
            }

            Quartile result = __quartile(arr, arr_size);
            delete[] arr;

            std::map<std::string, Quartile> quartile_vars;
            quartile_vars[var_name] = result;
            return true;
        }

        return true;
    }

    inline bool handle_math_covariance(const std::string &line,
                                       std::map<std::string, double> &double_vars,
                                       std::map<std::string, int> &int_vars,
                                       ArrayVariables::Store &array_store,
                                       int line_num,
                                       std::string &result_text,
                                       Glib::RefPtr<Gtk::TextBuffer> buffer,
                                       bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathConvariance()");
            return false;
        }

        static const std::regex convariance_re(
            "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "MathConvariance\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
        std::smatch match;

        if (std::regex_search(line, match, convariance_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "MathConvariance", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            int arr_size = static_cast<int>(c_val);
            if (arr_size <= 0)
            {
                result_text = "Error: Invalid array size for MathConvariance";
                return false;
            }

            int *arrX = new int[arr_size];
            int *arrY = new int[arr_size];

            for (int i = 0; i < arr_size; i++)
            {
                arrX[i] = static_cast<int>(a_val + i);
                arrY[i] = static_cast<int>(b_val + i);
            }

            long double result = __convariance(arrX, arrY, arr_size);
            delete[] arrX;
            delete[] arrY;

            std::vector<double> cov_array;
            cov_array.push_back(static_cast<double>(result));

            ArrayVariables::Variable var;
            var.type = "double";
            var.values = cov_array;
            array_store.variables[var_name] = var;

            return true;
        }
        return false;
    }

    /**
     *
     * @brief MathCorrelationCoefficient function.
     *
     */
    inline bool handle_math_correlation_coefficient(const std::string &line,
                                                    std::map<std::string, double> &double_vars,
                                                    std::map<std::string, int> &int_vars,
                                                    ArrayVariables::Store &array_store,
                                                    int line_num,
                                                    std::string &result_text,
                                                    Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                    bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathCorrelationCoefficient()");
            return false;
        }

        static const std::regex correlation_coefficient_re(
            "^Array\\s*<\\s*double\\s*>\\s*([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*"
            "MathCorrelationCoefficient\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^\\)]+)\\s*\\);$");
        std::smatch match;

        if (std::regex_search(line, match, correlation_coefficient_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "MathConvariance", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            int arr_size = static_cast<int>(c_val);
            if (arr_size <= 0)
            {
                result_text = "Error: Invalid array size for MathConvariance";
                return false;
            }

            int *arrX = new int[arr_size];
            int *arrY = new int[arr_size];

            for (int i = 0; i < arr_size; i++)
            {
                arrX[i] = static_cast<int>(a_val + i);
                arrY[i] = static_cast<int>(b_val + i);
            }

            long double result = __convariance(arrX, arrY, arr_size);
            delete[] arrX;
            delete[] arrY;

            std::vector<double> cov_array;
            cov_array.push_back(static_cast<double>(result));

            ArrayVariables::Variable var;
            var.type = "double";
            var.values = cov_array;
            array_store.variables[var_name] = var;

            return true;
        }

        return false;
    }

    /**
     *
     * @brief MathDifferentiate function
     *
     */
    inline bool handle_math_differentiate(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathDifferentiate()");
            return false;
        }

        static const std::regex differentiate_re(
            "^double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDifferentiate\\s*\\(\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*\\);$");
        std::smatch match;

        if (std::regex_search(line, match, differentiate_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            double a_val, b_val, c_val;

            if (!parse_differentiation_argument(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "MathDifferentiate", "'a'") ||
                !parse_differentiation_argument(double_vars, int_vars, b_str, b_val, line_num, result_text, buffer, "MathDifferentiate", "'b'") ||
                !parse_differentiation_argument(double_vars, int_vars, c_str, c_val, line_num, result_text, buffer, "MathDifferentiate", "'c'"))
            {
                return false;
            }

            constexpr double h = 0.01;
            if (!std::isfinite(a_val) || !std::isfinite(b_val) || !std::isfinite(c_val) ||
                a_val + h == a_val || a_val - h == a_val)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid argument or step size for MathDifferentiate");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double result = differentiate(differentiate_quadratic, a_val, h, b_val, c_val);
            if (!std::isfinite(result))
            {
                result_text += ErrorLogic::build_msg(line_num, "Non-finite result for MathDifferentiate");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double_vars[var_name] = result;
            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathDifferentiate");
        return false;
    }

    inline bool handle_math_double_differentiate(const std::string &line,
                                                 std::map<std::string, double> &double_vars,
                                                 std::map<std::string, int> &int_vars,
                                                 int line_num,
                                                 std::string &result_text,
                                                 Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                 bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathDoubleDifferentiate()");
            return false;
        }

        static const std::regex double_differentiate_re(
            "^\\s*double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDoubleDifferentiate\\s*\\(\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*,\\s*([^,()]+)\\s*\\);\\s*$");
        std::smatch match;

        if (std::regex_search(line, match, double_differentiate_re))
        {
            if (trim(match[2].str()) != "cubic")
            {
                result_text += ErrorLogic::build_msg(line_num, "Unknown function for MathDoubleDifferentiate; expected cubic");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double x, h;
            if (!parse_differentiation_argument(double_vars, int_vars, trim(match[3].str()), x, line_num, result_text, buffer, "MathDoubleDifferentiate", "'x'") ||
                !parse_differentiation_argument(double_vars, int_vars, trim(match[4].str()), h, line_num, result_text, buffer, "MathDoubleDifferentiate", "'h'"))
            {
                return false;
            }

            if (!std::isfinite(x) || !std::isfinite(h) || h == 0.0 ||
                !std::isfinite(h * h) || h * h == 0.0 ||
                !std::isfinite(x + h) || !std::isfinite(x - h) || x + h == x || x - h == x)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid argument or step size for MathDoubleDifferentiate");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double result = double_differentiate(double_differentiate_cubic, x, h);
            if (!std::isfinite(result))
            {
                result_text += ErrorLogic::build_msg(line_num, "Non-finite result for MathDoubleDifferentiate");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }
            double_vars[match[1].str()] = result;
            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathDoubleDifferentiate");
        return false;
    }

    /**
     *
     * @brief MathQuarticEquation function
     *
     */
    inline bool handle_math_quartic_equation(const std::string &line,
                                             std::map<std::string, double> &double_vars,
                                             std::map<std::string, int> &int_vars,
                                             int line_num,
                                             std::string &result_text,
                                             Glib::RefPtr<Gtk::TextBuffer> buffer,
                                             bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathQuarticEquation()");
            return false;
        }

        static const std::regex math_quartic_equation_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathQuarticEquation\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, math_quartic_equation_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            std::string d_str = trim(match[5].str());
            std::string e_str = trim(match[6].str());
            long long a_val, b_val, c_val, d_val, e_val;

            if (!math_arg_5(double_vars, int_vars, a_str, b_str, c_str, d_str, e_str, a_val, b_val, c_val, d_val, e_val, line_num, result_text, buffer, "MathQuarticEquation", "'a'", "'b'", "'c'", "'d'", "'e'"))
            {
                return false;
            }

            std::complex<double> roots[4];
            int status = QuarticEquation(a_val, b_val, c_val, d_val, e_val, roots);

            if (status != 0)
            {
                result_text += ErrorLogic::build_msg(line_num, "Failed to solve quartic equation");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            // Find the first real root
            double result = 0.0;
            bool found_real_root = false;
            for (int i = 0; i < 4; i++)
            {
                if (std::abs(roots[i].imag()) < 1e-10)
                {
                    result = roots[i].real();
                    found_real_root = true;
                    break;
                }
            }

            if (!found_real_root)
            {
                result_text += ErrorLogic::build_msg(line_num, "No real roots found for quartic equation");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double_vars[var_name] = result;
            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathQuarticEquation");
        return false;
    }

    /**
     *
     * @brief NormalDistributionPDF function
     *
     */
    inline bool handle_normal_distribution_pdf(const std::string &line,
                                               std::map<std::string, double> &double_vars,
                                               std::map<std::string, int> &int_vars,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathNormalDistributionPDF()");
            return false;
        }

        static const std::regex normal_distribution_pdf_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathNormalDistributionPDF\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, normal_distribution_pdf_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "MathNormalDistributionPDF", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            double result = __normal_distribution_pdf(a_val, b_val, c_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathNormalDistributionPDF");
        return false;
    }

    /**
     *
     * @brief MathNormalDistributionCDF function.
     *
     */
    inline bool handle_normal_distribution_cdf(const std::string &line,
                                               std::map<std::string, double> &double_vars,
                                               std::map<std::string, int> &int_vars,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathNormalDistributionCDF()");
            return false;
        }

        static const std::regex normal_distribution_cdf_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathNormalDistributionPDF\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, normal_distribution_cdf_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "MathDistributionCDF", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            double result = __normal_distribution_cdf(a_val, b_val, c_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathNormalDistributionCDF");
        return false;
    }

    /**
     *
     * @brief MathPoissonDistributionPMF function
     *
     */
    inline bool handle_math_poisson_distribution_pmf(const std::string &line,
                                                     std::map<std::string, double> &double_vars,
                                                     std::map<std::string, int> &int_vars,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathPoissonDistributionPMF()");
            return false;
        }

        static const std::regex poisson_distribution_pmf_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathNormalDistributionPDF\\s*\\(\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, poisson_distribution_pmf_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "MathPoissonDistributionPMF", "'a'", "'b'"))
            {
                return false;
            }

            double result = __poisson_distribution_pmf(a_val, b_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathPoissonDistribution");
        return false;
    }

    /**
     *
     * @brief MathGammaDistribution function
     *
     */
    inline bool handle_math_gamma_distribution(const std::string &line,
                                               std::map<std::string, double> &double_vars,
                                               std::map<std::string, int> &int_vars,
                                               int line_num,
                                               std::string &result_text,
                                               Glib::RefPtr<Gtk::TextBuffer> buffer,
                                               bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathGammaDistribution()");
            return false;
        }

        static const std::regex gamma_distribution_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathGammaDistribution\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, gamma_distribution_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "MathGammaDistribution", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            double result = __gamma_distribution(a_val, b_val, c_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathGammaDistribution");
        return false;
    }

    /**
     *
     * @brief MathBetaDistribution function
     *
     */
    inline bool handle_math_beta_distribution(const std::string &line,
                                              std::map<std::string, double> &double_vars,
                                              std::map<std::string, int> &int_vars,
                                              int line_num,
                                              std::string &result_text,
                                              Glib::RefPtr<Gtk::TextBuffer> buffer,
                                              bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathBetaDistribution()");
            return false;
        }

        static const std::regex beta_distirbution_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathGammaDistribution\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, beta_distirbution_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "MathBetaDistribution", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            double result = __beta_distirbution(a_val, b_val, c_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathBetaDistribution");
        return false;
    }

    /**
     *
     * @brief MathChiSquaredDistribution function
     *
     */
    inline bool handle_math_chi_squared_distribution(const std::string &line,
                                                     std::map<std::string, double> &double_vars,
                                                     std::map<std::string, int> &int_vars,
                                                     int line_num,
                                                     std::string &result_text,
                                                     Glib::RefPtr<Gtk::TextBuffer> buffer,
                                                     bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathChiSquaredDistribution()");
            return false;
        }

        static const std::regex chi_squared_distribution_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathChiSquaredDistribution\\s*\\(\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, chi_squared_distribution_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "MathChiSquaredDistribution", "'a'", "'b'"))
            {
                return false;
            }

            double result = __chi_squared_distribution_pdf(a_val, b_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathChiSquaredDistribution");
        return false;
    }

    /**
     *
     * @brief MathTDistribution function
     *
     */
    inline bool handle_math_t_distribution(const std::string &line,
                                           std::map<std::string, double> &double_vars,
                                           std::map<std::string, int> &int_vars,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathTDistribution()");
            return false;
        }

        static const std::regex math_t_distribution_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathTDistribution\\s*\\(\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, math_t_distribution_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            long long a_val, b_val;

            if (!math_arg_2(double_vars, int_vars, a_str, b_str, a_val, b_val, line_num, result_text, buffer, "MathTDistribution", "'a'", "'b'"))
            {
                return false;
            }

            double result = __t_distribution(a_val, b_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathTDistribution");
        return false;
    }

    /**
     *
     * @brief MathFDistribution function
     *
     */
    inline bool handle_math_f_distribution(const std::string &line,
                                           std::map<std::string, double> &double_vars,
                                           std::map<std::string, int> &int_vars,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathFDistribution()");
            return false;
        }

        static const std::regex math_f_distribution_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathFDistribution\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, math_f_distribution_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string c_str = trim(match[4].str());
            long long a_val, b_val, c_val;

            if (!math_arg_3(double_vars, int_vars, a_str, b_str, c_str, a_val, b_val, c_val, line_num, result_text, buffer, "MathFDistribution", "'a'", "'b'", "'c'"))
            {
                return false;
            }

            double result = __f_distribution(a_val, b_val, c_val);

            double_vars[var_name] = result;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathFDistribution");
        return false;
    }

    /**
     *
     * @brief MathNewtonMethod function
     *
     */
    inline bool handle_math_newton_method(const std::string &line,
                                          std::map<std::string, double> &double_vars,
                                          std::map<std::string, int> &int_vars,
                                          int line_num,
                                          std::string &result_text,
                                          Glib::RefPtr<Gtk::TextBuffer> buffer,
                                          bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathNewtonMethod()");
            return false;
        }

        static const std::regex newton_method_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathNewtonMethod\\s*\\(\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, newton_method_re))
        {
            std::string var_name = match[1].str();
            std::string initial_str = trim(match[2].str());
            std::string tolerance_str = trim(match[3].str());

            double initial_value, tolerance;

            if (!parse_differentiation_argument(double_vars, int_vars, initial_str, initial_value, line_num, result_text, buffer, "MathNewtonMethod", "'initial'") ||
                !parse_differentiation_argument(double_vars, int_vars, tolerance_str, tolerance, line_num, result_text, buffer, "MathNewtonMethod", "'tolerance'"))
            {
                return false;
            }

            if (!std::isfinite(initial_value) || !std::isfinite(tolerance) || tolerance <= 0.0)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid arguments for MathNewtonMethod: initial value and tolerance must be finite, and tolerance must be positive");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            const int max_iterations = 100;
            double x = initial_value;
            double h = 1e-5;
            bool converged = false;

            for (int i = 0; i < max_iterations; ++i)
            {
                double fx = x * x - 2.0;

                if (std::fabs(fx) < tolerance)
                {
                    converged = true;
                    break;
                }

                double derivative = (std::pow(x + h, 2) - 2.0 - (std::pow(x - h, 2) - 2.0)) / (2.0 * h);

                if (derivative == 0.0)
                {
                    break;
                }

                double next_x = x - fx / derivative;

                if (std::fabs(next_x - x) < tolerance)
                {
                    x = next_x;
                    converged = true;
                    break;
                }

                x = next_x;
            }

            if (!std::isfinite(x))
            {
                result_text += ErrorLogic::build_msg(line_num, "MathNewtonMethod: Non-finite result");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double_vars[var_name] = x;
            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathNewtonMethod");
        return false;
    }

    /**
     *
     * @brief MathDichotomy function
     *
     */
    inline bool handle_math_dichotomy(const std::string &line,
                                      std::map<std::string, double> &double_vars,
                                      std::map<std::string, int> &int_vars,
                                      int line_num,
                                      std::string &result_text,
                                      Glib::RefPtr<Gtk::TextBuffer> buffer,
                                      bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathDichotomy()");
            return false;
        }

        static const std::regex math_dichotomy_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathDichotomy\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);");
        std::smatch match;

        if (std::regex_search(line, match, math_dichotomy_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string tolerance_str = trim(match[4].str());
            double a_val, b_val, tolerance;

            if (!parse_differentiation_argument(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "MathDichotomy", "'a'") ||
                !parse_differentiation_argument(double_vars, int_vars, b_str, b_val, line_num, result_text, buffer, "MathDichotomy", "'b'") ||
                !parse_differentiation_argument(double_vars, int_vars, tolerance_str, tolerance, line_num, result_text, buffer, "MathDichotomy", "'tolerance'"))
            {
                return false;
            }

            if (!std::isfinite(a_val) || !std::isfinite(b_val) || !std::isfinite(tolerance))
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid arguments for MathDichotomy: a, b, and tolerance must be finite");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            if (tolerance <= 0.0)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid tolerance for MathDichotomy: tolerance must be positive");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            if (a_val == b_val)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid interval for MathDichotomy: a and b must be different");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            const int max_iterations = 100;
            double a = a_val;
            double b = b_val;
            double c = __dichotomy(a, b, max_iterations, tolerance, line_num, result_text, buffer);

            double_vars[var_name] = c;

            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathDichotomy");
        return false;
    }

    /**
     *
     * @brief MathSimpsonsMethod function
     *
     */
    inline bool handle_math_simpson_method(const std::string &line,
                                           std::map<std::string, double> &double_vars,
                                           std::map<std::string, int> &int_vars,
                                           int line_num,
                                           std::string &result_text,
                                           Glib::RefPtr<Gtk::TextBuffer> buffer,
                                           bool is_imported)
    {
        if (!is_imported)
        {
            ImportError::is_math_imported(line_num, result_text, buffer, is_imported, "MathSimpsonMethod()");
            return false;
        }

        static const std::regex math_simpson_re(
            "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathSimpsonMethod\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);"
        );
        std::smatch match;

        if (std::regex_search(line, match, math_simpson_re))
        {
            std::string var_name = match[1].str();
            std::string a_str = trim(match[2].str());
            std::string b_str = trim(match[3].str());
            std::string sub_str = trim(match[4].str());
            std::string tolerance_str = trim(match[5].str());
            
            double a_val, b_val, tolerance_val;
            long long sub_val = 0;

            if (!parse_differentiation_argument(double_vars, int_vars, a_str, a_val, line_num, result_text, buffer, "MathSimpsonMethod", "'a'") ||
                !parse_differentiation_argument(double_vars, int_vars, b_str, b_val, line_num, result_text, buffer, "MathSimpsonMethod", "'b'") ||
                !parse_differentiation_argument(double_vars, int_vars, tolerance_str, tolerance_val, line_num, result_text, buffer, "MathSimpsonMethod", "'tolerance'"))
            {
                return false;
            }

            try
            {
                if (int_vars.count(sub_str))
                {
                    sub_val = int_vars[sub_str];
                }
                else if (double_vars.count(sub_str))
                {
                    sub_val = static_cast<long long>(double_vars[sub_str]);
                }
                else
                {
                    std::size_t parsed = 0;
                    sub_val = std::stoll(sub_str, &parsed);
                    if (parsed != sub_str.size())
                    {
                        result_text += ErrorLogic::build_msg(line_num, "Invalid argument 'sub' for MathSimpsonMethod");
                        ErrorLogic::highlight_line(buffer, line_num);
                        return false;
                    }
                }
            }
            catch (const std::exception &)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid argument 'sub' for MathSimpsonMethod");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            if (!std::isfinite(a_val) || !std::isfinite(b_val) || !std::isfinite(tolerance_val))
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid arguments for MathSimpsonMethod: a, b, and tolerance must be finite");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            if (sub_val < 2 || sub_val % 2 != 0)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid subdivision count for MathSimpsonMethod: sub must be even and >= 2");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            if (a_val == b_val)
            {
                result_text += ErrorLogic::build_msg(line_num, "Invalid interval for MathSimpsonMethod: a and b must be different");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double result = __simpsons_method(a_val, b_val, sub_val);

            if (!std::isfinite(result))
            {
                result_text += ErrorLogic::build_msg(line_num, "MathSimpsonMethod: Non-finite result");
                ErrorLogic::highlight_line(buffer, line_num);
                return false;
            }

            double_vars[var_name] = result;
            return true;
        }

        MathError::handle_math_invalid_call(line_num, result_text, buffer, "MathSimpsonMethod");
        return false;
    }

    /**
     *
     *
     * @bug Mathematics
     *
     *
     */
}

#endif // MATHEMATICS_HPP