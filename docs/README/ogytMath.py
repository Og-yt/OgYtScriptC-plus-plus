# import "math"

MATH_FUNCTIONS = [
    {
        "category": "三角関数",
        "name": "MathSin",
        "description": "sin(x) を求めます。",
        "example": 'double x = MathSin(5);\nprint(x);\n\nint a = 10;\ndouble y = MathSin(a);\nprint(y);',
    },
    {
        "category": "三角関数",
        "name": "MathCos",
        "description": "cos(x) を求めます。",
        "example": 'double x = MathCos(5);\nprint(x);\n\nint a = 10;\ndouble y = MathCos(a);\nprint(y);',
    },
    {
        "category": "三角関数",
        "name": "MathTan",
        "description": "tan(x) を求めます。",
        "example": 'double x = MathTan(5);\nprint(x);\n\nint a = 10;\ndouble y = MathTan(a);\nprint(y);',
    },
    {
        "category": "逆三角関数",
        "name": "MathASin",
        "description": "asin(x) を求めます。",
        "example": 'double x = MathASin(1);\nprint(x);\n\nint a = 0;\ndouble y = MathASin(a);\nprint(y);',
    },
    {
        "category": "逆三角関数",
        "name": "MathACos",
        "description": "acos(x) を求めます。",
        "example": 'double x = MathACos(-1);\nprint(x);\n\nint a = -1;\ndouble y = MathACos(a);\nprint(y);',
    },
    {
        "category": "逆三角関数",
        "name": "MathATan",
        "description": "atan(x) を求めます。",
        "example": 'double x = MathATan(5);\nprint(x);\n\nint a = 10;\ndouble y = MathATan(a);\nprint(y);',
    },
    {
        "category": "円",
        "name": "MathPI",
        "description": "pi, π を求めます。",
        "example": 'double x = MathPI();\nprint(x);',
    },
    {
        "category": "対数",
        "name": "MathLog2",
        "description": "log2(x) を求めます。",
        "example": 'double x = MathLog2(5);\nprint(x);\n\nint a = 10;\ndouble y = MathLog2(a);\nprint(y);',
    },
    {
        "category": "対数",
        "name": "MathLog3",
        "description": "log3(x) を求めます。",
        "example": 'double x = MathLog3(5);\nprint(x);\n\nint a = 10;\ndouble y = MathLog3(a);\nprint(y);',
    },
    {
        "category": "対数",
        "name": "MathLog4",
        "description": "log4(x) を求めます。",
        "example": 'double x = MathLog4(5);\nprint(x);\n\nint a = 10;\ndouble y = MathLog4(a);\nprint(y);',
    },
    {
        "category": "根",
        "name": "MathSqrt",
        "description": "sqrt(x), √x を求めます。",
        "example": 'double x = MathSqrt(5);\nprint(x);\n\nint a = 10;\ndouble y = MathSqrt(a);\nprint(y);',
    },
    {
        "category": "根",
        "name": "MathCbrt",
        "description": "cbrt(x), 3√x を求めます。",
        "example": 'double x = MathCbrt(5);\nprint(x);\n\nint a = 10;\ndouble y = MathCbrt(a);\nprint(y);',
    },
    {
        "category": "累乗",
        "name": "MathPower",
        "description": "power(x, y), x^y を求めます。",
        "example": 'int, double, long long x = MathPower(2, 10);\nprint(x);\n\nint a = 10;\nlong long y = MathPower(2, a);\nprint(y);',
    },
    {
        "category": "累乗",
        "name": "MathPower2",
        "description": "power(x, 2), x^2, 平方数を求めます。",
        "example": 'int, double, long long x = MathPower2(5);\nprint(x);\n\nint a = 10;\nlong long y = MathPower2(a);\nprint(y);',
    },
    {
        "category": "累乗",
        "name": "MathPower3",
        "description": "power(x, 3), x^3, 立法数を求めます。",
        "example": 'int, double, long long x = MathPower3(5);\nprint(x);\n\nint a = 10;\nlong long y = MathPower3(a);\nprint(y);',
    },
    {
        "category": "次数",
        "name": "MathPower4",
        "description": "power(x, 4), x^4, 4次関数を求めます。",
        "example": 'int, double, long long x = MathPower4(5);\nprint(x);\n\nint a = 10;\nlong long y = MathPower4(a);\nprint(y);',
    },
    {
        "category": "次数",
        "name": "MathPower5",
        "description": "power(x, 5), x^5, 5次関数を求めます。",
        "example": 'int, double, long long x = MathPower5(5);\nprint(x);\n\nint a = 10;\nlong long y = MathPower5(a);\nprint(y);',
    },
    {
        "category": "階乗",
        "name": "MathFact",
        "description": "fact(n), n! を求めます。",
        "example": 'int, double, long long x = MathFact(5);\nprint(x);\n\nint a = 9;\nlong long y = MathFact(a);\nprint(y);',
    },
    {
        "category": "順列",
        "name": "MathPermutation",
        "description": "n P r を求めます。",
        "example": 'int double, long long x = MathPermutation(9, 7);\nprint(x);\n\nint a = 9;\nint b = 8;\nlong long y = MathPermutation(a, b);',
    },
    {
        "category": "組合",
        "name": "MathCombination",
        "description": "n C r を求めます。",
        "example": 'int, double, long long x = MathCombination(9, 7);\nprint(x);\n\nint a = 9;\nint b = 8;\nlong long y = MathCombination(a, b);',
    },
    {
        "category": "積分",
        "name": "MathIntegral",
        "description": "Integral(min, max, dx) を求めます。",
        "example": 'double x = MathIntegral(1, 4, 2);\nprint(x);\n\nint a = 5;\ndouble y = MathIntegral(1, 10, a);\nprint(y);',
    },
    {
        "category": "積分",
        "name": "MathDoubleIntegral",
        "description": "DoubleIntegral(min, max, min, max, dx, dy) を求めます。",
        "example": 'double x = MathDoubleIntegral(1, 4, 2, 6, 2, 3);\nprint(x);\n\nint a = 5;\nint b = 6;\ndouble y = MathDoubleIntegral(1, 10, 2, 11, a, b);\nprint(y);',
    },
    {
        "category": "積分",
        "name": "MathTripleIntegral",
        "description": "TripleIntegral(min, max, min, max, min, max, dx, dy, dz) を求めます。",
        "example": 'double x = MathTripleIntegral(1, 4, 2, 6, 3, 8, 2, 3, 4);\nprint(x);\n\nint a = 5;\nint b = 6;\nint c = 7;\ndouble y = MathTripleIntegral(1, 10, 2, 11, 3, 12, a, b, c);\nprint(y);',
    },
    {
        "category": "積分",
        "name": "MathTetraIntegral",
        "description": "TetraIntegral(min, max, min, max, min, max, min, max, dx, dy, dz, dw) を求めます。",
        "example": 'double x = MathTetralIntegral(1, 4, 2, 6, 3, 8, 4, 10, 2, 3, 4, 5);\nprint(x);\nint a = 5;\nint b = 6;\nint c = 7;\nint d = 8;\ndouble y = MathTetraIntegral(1, 10, 2, 11, 3, 12, 4, 13, a, b, c, d);\nprint(y);',
    },
    {
        "category": "積分",
        "name": "MathPentaIntegral",
        "description": "PentaIntegral(min, max, min, max, min, max, min, max, min, max, dx, dy, dz, dw, dv) を求めます。",
        "example": 'double x = MathPentaIntegral(1, 4, 2, 6, 3, 8, 4, 10, 5, 12, 2, 3, 4, 5, 6);\nprint(x);\nint a = 5;\nint b = 6;\nint c = 7;\nint d = 8:\nint e = 9;\ndouble y = MathPentaIntegral(1, 10, 2, 11, 3, 12, 4, 13, 5, 14, a, b, c, d, e);\nprint(y);',
    }
]