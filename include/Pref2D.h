#ifndef PRAKTIKUM5__2DPREFIXSUM_H
#define PRAKTIKUM5__2DPREFIXSUM_H
#include <vector>
using ull = unsigned long long;
struct Pref2d {
    ull n, m;
    std::vector <std::vector<ull>> pref;
    Pref2d(ull rows, ull cols) {
        this->n = rows + 1;
        this->m = cols + 1;
        pref.assign(n, std::vector<ull>(m, 0));
    }

    explicit Pref2d(const std::vector<std::vector<unsigned char>>& grid) {
        this->n = grid.size() + 1;
        this->m = grid.empty() ? 1 : grid[0].size() + 1;
        pref.assign(n, std::vector<ull>(m, 0));
        for (ull i = 1; i < n; ++i) {
            for (ull j = 1; j < m; ++j) {
                pref[i][j] = static_cast<ull> (grid[i - 1][j - 1]) + pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1];
            }
        }
    }

    [[nodiscard]] ull get(ull x1, ull x2, ull y1, ull y2) const {
        if (x1 >= x2 or y1 >= y2) return 0;
        return pref[x2][y2] + pref[x1][y1] - pref[x2][y1] - pref[x1][y2];
    }
};
#endif //PRAKTIKUM5__2DPREFIXSUM_H