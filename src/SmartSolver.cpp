#include "../include/SmartSolver.h"


void SmartSolver::step() {
    const long long Lx = n0 * 1ll * xstep, Rx = n0 * 1ll  * (xstep + 1);
    const long long Ly = 1ll * m0 * ystep, Ry = 1ll * m0 * (ystep + 1);
    const long long x_beg = Lx / n1, x_end = (Rx + n1 - 1) / n1;
    const long long y_beg = Ly / m1, y_end = (Ry + m1 - 1) / m1;
    const long long x1 = (Lx + n1 - 1) / n1, x2 = Rx / n1;
    const long long y1 = (Ly + m1 - 1) / m1, y2 = Ry / m1;
    ops += 12;
    ull sum = pref.get(x1, x2, y1, y2) * n1 * m1;
    sum += (x_beg == x1 ? 0 : pref.get(x_beg, x_beg + 1, y1, y2) * m1 * std::max(0ll, std::min(Rx * 1ll, n1 * (x_beg + 1ll)) - std::max(Lx * 1ll, n1 * 1ll * x_beg)));
    sum += (x_end == x2 ? 0 : pref.get(x_end - 1, x_end, y1, y2) * m1 * std::max(0ll, std::min(Rx * 1ll, n1 * x_end * 1ll) - std::max(Lx * 1ll, n1 * (x_end - 1ll))));
    sum += (y_beg == y1 ? 0 : pref.get(x1, x2, y_beg, y_beg + 1) * n1 * std::max(0ll, std::min(Ry * 1ll, m1 * (y_beg + 1ll)) - std::max(Ly * 1ll, m1 * 1ll * y_beg)));
    sum += (y_end == y2 ? 0 : pref.get(x1, x2, y_end - 1, y_end) * n1 * std::max(0ll, std::min(Ry * 1ll, m1 * y_end * 1ll) - std::max(Ly * 1ll, m1 * 1ll * (y_end - 1ll))));
    ops += 5;

    for (auto& x : {x_beg, x_end - 1}) {
        if (x == x_end - 1 && x_beg == x_end - 1) continue;

        for (auto& y : {y_beg, y_end - 1}) {
            if (y == y_end - 1 && y_beg == y_end - 1) continue;

            if ((x >= x1 && x < x2) || (y >= y1 && y < y2)) continue;

            const ull wx = std::max(0ll, std::min(Rx * 1ll, n1 * (x + 1ll)) - std::max(Lx * 1ll, n1 * x * 1ll));
            const ull hy = std::max(0ll, std::min(Ry * 1ll, m1 * (y + 1ll)) - std::max(Ly * 1ll, m1 * y * 1ll));
            sum += 1ll * pic[x][y] * wx * hy;
            ++ops;
        }
    }
    res[xstep][ystep] = 2 * sum >= 1ll * n0 * m0;
    ++ops;
}
