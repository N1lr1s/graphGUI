#include "GoldenSection.h"

std::vector<Iteration> GoldenSection::Run(
    const Function& function,
    double a,
    double b,
    double eps) const
{

    std::vector<Iteration> history;
    int index = 0;
	bool side = false;

    while (fabs(b - a) > eps)
    {
        double c = a + 0.382 * (b - a);

        if (function.Parabola(a) * function.Parabola(c) < 0) {
			side = false;
        }
        else {
			side = true;
        }

        history.push_back(
            {
                index++,
                a,
                b,
                c,
                side
            });

        if (function.Parabola(a) * function.Parabola(c) < 0) {
            b = c;
        }
        else {
            a = c;
        }
    }

    return history;
}