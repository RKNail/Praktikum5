#include "../include/StupidSolver.h"

using namespace std;

void StupidSolver::step() {
    const long long Lx = n0 * 1ll * xstep, Rx = n0 * 1ll  * (xstep + 1);
    const long long Ly = 1ll * m0 * ystep, Ry = 1ll * m0 * (ystep + 1);
    const long long x_beg = Lx / n1, x_end = (Rx + n1 - 1) / n1;
    const long long y_beg = Ly / m1, y_end = (Ry + m1 - 1) / m1;
    const long long x1 = (Lx + n1 - 1) / n1, x2 = Rx / n1;
    const long long y1 = (Ly + m1 - 1) / m1, y2 = Ry / m1;
    ops += 12;
    unsigned long long sum = 0;
    for (long long i = x_beg; i < x_end; ++i) {
        for (long long j = y_beg; j < y_end; ++j) {
            const long long wx = max(0ll, min(Rx, n1 * (i + 1)) - max(Lx, n1 * i));
            const long long hy = max(0ll, min(Ry, m1 * (j + 1)) - max(Ly, m1 * j));
            sum += 1ll * pic[i][j] * wx * hy;
            ops += 3;
        }
    }
    res[xstep][ystep] = 2 * sum >= 1ll * n0 * m0;
    ++ops;
}
