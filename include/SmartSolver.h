//
// Created by rodion on 10/19/26.
//

#ifndef PRAKTIKUM5_SMARTSOLVER_H
#define PRAKTIKUM5_SMARTSOLVER_H
#include "AbstractSolver.h"
#include "Pref2D.h"

struct borders {
    long long beg;
    long long end;
    long long inner_beg;
    long long inner_end;
    long long left_weight;
    long long right_weight;
};

class SmartSolver : public AbstractSolver {
    std::vector <ull> pref;
    std::vector<borders> x_bounds;
    std::vector<borders> y_bounds;
    void step() override;
    ull get(ull x1, ull x2, ull y1, ull y2) {
        if (x1 >= x2 or y1 >= y2) return 0;
        return pref[x2 * (m0 + 1) + y2] + pref[x1 * (m0 + 1) + y1] - pref[x2 * (m0 + 1) + y1] - pref[x1 * (m0 + 1) + y2];
    }
public:
    SmartSolver(int n0, int m0, int n1, int m1, const std::vector<std::vector<unsigned char>>& pic)
    : AbstractSolver(n0, m0, n1, m1, pic) {};
    void solve() override {

        const long long n = n0 + 1, m = m0 + 1;
        pref.assign(n * m, 0ull);
        for (int i = 1; i < n; ++i) {
            long long grid_sum = 0;
            for (int j = 1; j < m; ++j) {
                grid_sum += pic[i - 1][j - 1];
                pref[i * m + j] = pref[(i - 1) * m + j] + grid_sum;
                ops += 2;
            }
        }

        x_bounds.resize(n1);
        for (long long i = 0; i < n1; ++i) {
            const long long L = 1ll * i * n0;
            const long long R = 1ll * (i + 1) * n0;

            const long long beg = L / n1;
            const long long end = (R + n1 - 1) / n1;

            const long long inner_beg = (L + n1 - 1) / n1;
            const long long inner_end = R / n1;

            const long long first_weight =
                std::min(R, (beg + 1) * n1) - L;

            const long long last_weight =
                R - std::max(L, (end - 1) * n1);

            x_bounds[i] = {beg, end, inner_beg, inner_end, first_weight, last_weight};
        }

        y_bounds.resize(m1);
        for (long long j = 0; j < m1; ++j) {
            const long long L = 1ll * j * m0;
            const long long R = 1ll * (j + 1) * m0;

            const long long beg = L / m1;
            const long long end = (R + m1 - 1) / m1;

            const long long inner_beg = (L + m1 - 1) / m1;
            const long long inner_end = R / m1;

            const long long first_weight = std::min(R, (beg + 1) * m1) - L;

            const long long last_weight = R - std::max(L, (end - 1) * m1);

            y_bounds[j] = {beg, end, inner_beg, inner_end, first_weight, last_weight};
        }
        for (; xstep < n1; ++xstep) {
            for (ystep = 0; ystep < m1; ++ystep) {
                step();
            }
        }
    }
};
#endif //
PRAKTIKUM5_SMARTSOLVER_H