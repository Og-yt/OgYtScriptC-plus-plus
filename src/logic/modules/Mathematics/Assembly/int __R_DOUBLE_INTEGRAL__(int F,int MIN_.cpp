int __R_DOUBLE_INTEGRAL__(int F, int MIN_X, int MAX_X, int MIN_Y, int MAX_Y)
{
    double DX = (MAX_X - MIN_X) / 100;
    double DY = (MAX_Y - MIN_Y) / 100;
    double RESULT = 0.0;
    for (int I = 0; I < 100; I++)
    {
        for (int J = 0; J < 100; J++)
        {
            double X = MIN_X + (I + 0.5) * DX;
            double Y = MIN_Y + (J + 0.5) * DY;
            RESULT += F * X * F * Y * DX * DY;
        }
    }
    return RESULT;
}