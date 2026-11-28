#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

double a3 = 0.0, a2 = 0.0, a1 = 0.0, a0 = 0.0;

double poly3(double x)
{
    return ((a3 * x + a2) * x + a1) * x + a0;
}

double bisection(double a, double b, double eps, double (*fp)(double))
{
    double fa = fp(a);
    double fb = fp(b);
    double mid, fmid;

    if (fa == 0.0) return a;
    if (fb == 0.0) return b;

    if (fa * fb > 0.0) 
    {
        printf("경고: 지정한 구간 [%.4f, %.4f]에서 부호 변화가 없습니다.\n", a, b);
    }

    while (fabs(b - a) > eps) 
    {
        mid = (a + b) / 2.0;
        fmid = fp(mid);

        if (fmid == 0.0) 
        {
            return mid;
        }
        else if (fa * fmid < 0.0) 
        {
            b = mid;
            fb = fmid;
        }
        else
        {
            a = mid;
            fa = fmid;
        }
    }

    return (a + b) / 2.0;
}

int main(void)
{
    double (*fp)(double) = poly3;
    double a, b, eps = 1e-6;
    double root;

    printf("3차항, 2차항, 1차항, 상수항 계수를 차례로 입력하세요: ");
    scanf("%lf %lf %lf %lf", &a3, &a2, &a1, &a0);

    printf("근을 탐색할 구간 [시작 끝]을 입력하세요: ");
    scanf("%lf %lf", &a, &b);

    root = bisection(a, b, eps, fp);
    printf("구한 근: %.6f (f(근) = %.6e)\n", root, fp(root));

    return 0;
}