//
// Created by rodion on 10/19/26.
//

#ifndef PRAKTIKUM5_SMARTSOLVER_H
#define PRAKTIKUM5_SMARTSOLVER_H
#include "AbstractSolver.h"
#include "Pref2D.h"
class SmartSolver : public AbstractSolver {
    std::vector <ull> pref;
    void step() override;
    ull get(ull x1, ull x2, ull y1, ull y2) {
        if (x1 >= x2 or y1 >= y2) return 0;
        return pref[x2 * (m0 + 1) + y2] + pref[x1 * (m0 + 1) + y1] - pref[x2 * (m0 + 1) + y1] - pref[x1 * (m0 + 1) + y2];
    }
public:
    SmartSolver(int n0, int m0, int n1, int m1, const std::vector<std::vector<unsigned char>>& pic)
    : AbstractSolver(n0, m0, n1, m1, pic) {
        int n = n0 + 1, m = m0 + 1;
        pref.assign(n * m, 0ull);
        for (int i = 1; i < n; i++) {
            ull row_sum = 0ull;
            for (int j = 1; j < m; j++) {
                row_sum += pic[i - 1][j - 1];
                pref[i * m + j] = pref[(i - 1) * m + j] + row_sum;
                ops += 2;
            }
        }
    };
};
#endif //
PRAKTIKUM5_SMARTSOLVER_H