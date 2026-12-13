//
// Created by rodion on 10/19/26.
//

#ifndef PRAKTIKUM5_SMARTSOLVER_H
#define PRAKTIKUM5_SMARTSOLVER_H
#include "AbstractSolver.h"
#include "Pref2D.h"
class SmartSolver : public AbstractSolver {
    Pref2d pref;
    void step() override;
public:
    SmartSolver(int n0, int m0, int n1, int m1, const std::vector<std::vector<unsigned char>>& pic)
    : AbstractSolver(n0, m0, n1, m1, pic), pref(pic) {
        ops += (n0 + 1) * (m0 + 1);
    };
};
#endif //
PRAKTIKUM5_SMARTSOLVER_H