//
// Created by rodion on 10/19/26.
//

#ifndef PRAKTIKUM5_ABSTRACTSOLVER_H
#define PRAKTIKUM5_ABSTRACTSOLVER_H
#include <vector>
#include <chrono>
class AbstractSolver {
protected:
    unsigned long long ops = 0;
    int n0, m0, n1, m1;
    int xstep = 0, ystep = 0;
    std::vector<std::vector<unsigned char>> pic;
    std::vector<std::vector<unsigned char>> res;
    virtual void step() = 0;
    [[nodiscard]] const std::vector<std::vector<unsigned char>>& getPic() const {
        return pic;
    }
public:
    AbstractSolver(int n0, int m0, int n1, int m1, const std::vector<std::vector<unsigned char>>& pic)
    : n0(n0), m0(m0), n1(n1), m1(m1), pic(pic) {
        res.resize(n1);
        for (int i = 0; i < n1; ++i) {
            res[i].resize(m1);
        }
    };
    [[nodiscard]] std::vector<std::vector<unsigned char>> getRes() const {
        return res;
    }
    virtual void solve() {
        for (xstep = 0; xstep < n1; ++xstep) {
            for (ystep = 0; ystep < m1; ++ystep) {
                step();
            }
        }
    }
    [[nodiscard]] unsigned long long getOps() const {
        return ops;
    }
};
#endif //PRAKTIKUM5_ABSTRACTSOLVER_H