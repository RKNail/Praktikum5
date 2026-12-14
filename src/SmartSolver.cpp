#include "../include/SmartSolver.h"


void SmartSolver::step() {
    const borders xb = x_bounds[xstep];
    const borders yb = y_bounds[ystep];

    ull sum = get(
        xb.inner_beg, xb.inner_end,
        yb.inner_beg, yb.inner_end
    ) * n1 * m1;

    // Верхняя и нижняя полосы.
    for (long long x = xb.beg; x < xb.end; ++x) {
        const long long wx =
            (x == xb.beg) ? xb.left_weight :
            (x == xb.end - 1) ? xb.right_weight : n1;

        for (long long y = yb.beg; y < yb.inner_beg; ++y) {
            const long long hy =
                (y == yb.beg) ? yb.left_weight : m1;

            sum += pic[x][y] * wx * hy;
            ++ops;
        }

        for (long long y = yb.inner_end; y < yb.end; ++y) {
            const long long hy =
                (y == yb.end - 1) ? yb.right_weight : m1;

            sum += pic[x][y] * wx * hy;
            ++ops;
        }
    }

    // Левая и правая полосы.
    for (long long y = yb.inner_beg; y < yb.inner_end; ++y) {
        const long long hy =
            (y == yb.beg) ? yb.left_weight :
            (y == yb.end - 1) ? yb.right_weight : m1;

        for (long long x = xb.beg; x < xb.inner_beg; ++x) {
            const long long wx =
                (x == xb.beg) ? xb.left_weight : n1;

            sum += pic[x][y] * wx * hy;
            ++ops;
        }

        for (long long x = xb.inner_end; x < xb.end; ++x) {
            const long long wx =
                (x == xb.end - 1) ? xb.right_weight : n1;

            sum += pic[x][y] * wx * hy;
            ++ops;
        }
    }

    res[xstep][ystep] = (2 * sum >= 1ll * n0 * m0);
    ++ops;
}
