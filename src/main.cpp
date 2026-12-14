#include <iostream>
#include "../include/SmartSolver.h"
#include "../include/StupidSolver.h"
#include <random>
#include <chrono>
using namespace std;

int main() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> pxs(0, 1);
    uniform_int_distribution<unsigned long long> sizes(10, 2e3);
    ull n0 = sizes(gen), m0 = sizes(gen);
    ull n1 = sizes(gen), m1 = sizes(gen);
    vector<vector<unsigned char>> pic(n0, vector<unsigned char>(m0, false));
    for (int i = 0; i < n0; ++i) {
        for (int j = 0; j < m0; ++j) {
            pic[i][j] = pxs(gen);
        }
    }
    // ull n0 = 2, m0 = 2, n1 = 3, m1 = 3;
    // vector<vector<unsigned char>> pic = {{1, 1}, {1, 1}};
    SmartSolver solve1(n0, m0, n1, m1, pic);
    StupidSolver solve2(n0, m0, n1, m1, pic);
    // for (auto& line : pic) {
    //     for (auto val : line) {
    //         cout << val;
    //     }
    //     cout << endl;
    // }
    // cout << endl;
    chrono::steady_clock::time_point t1 = chrono::steady_clock::now();
    solve1.solve();
    chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
    solve2.solve();
    chrono::steady_clock::time_point t3 = chrono::steady_clock::now();
    vector<vector<unsigned char>> res1 = solve1.getRes();
    vector<vector<unsigned char>> res2 = solve1.getRes();
    int n = res1.size(), m = res1[0].size();
    // for (int i = 0; i < n; ++i) {
    //     for (int j = 0; j < m; ++j) {
    //         cout << res1[i][j];
    //     }
    //     cout << endl;
    // }
    // cout << endl;
    // for (int i = 0; i < n; ++i) {
    //     for (int j = 0; j < m; ++j) {
    //         cout << res2[i][j];
    //     }
    //     cout << endl;
    // }


    // for (int i = 0; i < n1; ++i) {
    //     for (int j = 0; j < m1; ++j) {
    //         cout << (char)('0' + res1[i][j]);
    //     }
    //     cout << endl;
    // }
    auto check = [&]() -> bool {
        for (int i = 0; i < n1; ++i) {
            for (int j = 0; j < m1; ++j) {
                if (res1[i][j] != res2[i][j]) return false;
            }
        }
        return true;
    };
    bool ok = check();
    long long ops1 = solve1.getOps();
    long long ops2 = solve2.getOps();
    cout << (ok == true ? "Ok" : "Not OK") << endl;
    cout << n0 << "x" << m0 << " to " << n1 << "x" << m1 << endl;
    cout << "K = " << (1.0 * n0) / n1 * (1.0 * m0) / m1 << endl;
    std::cout << ops1 << " vs " << ops2 << std::endl;
    cout << ops2 - ops1 << endl;
    cout << std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1) << " vs " << std::chrono::duration_cast<std::chrono::milliseconds>(t3 - t2) << endl;
    cout << endl;
    return 0;
}