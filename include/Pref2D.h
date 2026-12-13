#ifndef PRAKTIKUM5__2DPREFIXSUM_H
#define PRAKTIKUM5__2DPREFIXSUM_H
#include <vector>
using ull = unsigned long long;
struct Pref2d {
    ull n, m;
    std::vector <ull> pref;
    Pref2d(ull rows, ull cols) {
        this->n = rows + 1;
        this->m = cols + 1;
        pref.assign(n * m, 0ull);
    }

    explicit Pref2d(const std::vector<std::vector<unsigned char>>& grid) {
        this->n = grid.size() + 1;
        this->m = grid.empty() ? 1 : grid[0].size() + 1;
        pref.assign(n * m, 0ull);
        for (int i = 1; i < n; ++i) {
            for (int j = 1; j < m; ++j) {
                pref[i * m + j] = grid[i - 1][j - 1] + pref[(i - 1) * m + j] + pref[i * m + j - 1] - pref[(i - 1) * m + j - 1];
            }
        }
    }

    [[nodiscard]] ull get(ull x1, ull x2, ull y1, ull y2) const {
        if (x1 >= x2 or y1 >= y2) return 0;
        return pref[x2 * m + y2] + pref[x1 * m + y1] - pref[x2 * m + y1] - pref[x1 * m + y2];
    }
};
#endif //PRAKTIKUM5__2DPREFIXSUM_H