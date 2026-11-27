#define __R_TRIPLE_INTEGRAL__(F, MIN_X, MAX_X, MIN_Y, MAX_Y, MIN_Z, MAX_Z) \
    [&]() {\
    double DX = (MAX_X - MIN_X) / __INTEGRAL_NX; double DY = (MAX_Y - MIN_Y) / __INTEGRAL_NY; double DZ = (MAX_Z - MIN_Z) / __INTEGRAL_NZ; double RESULT = 0.0;\
        for (int I = 0; I < __INTEGRAL_NX; I++) { for (int J = 0; J < __INTEGRAL_NY; J++) { for (int K = 0; K < __INTEGRAL_NZ; K++) {\
            double X = MIN_X + (I + 0.5) * DX; double Y = MIN_Y + (J + 0.5) * DY; double Z = MIN_Z + (K + 0.5) * DZ; RESULT += F(X, Y, Z) * DX * DY * DZ;}}} return RESULT; }()