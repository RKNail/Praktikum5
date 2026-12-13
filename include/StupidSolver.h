//
// Created by rodion on 10/19/26.
//

#ifndef PRAKTIKUM5_STUPIDSOLVER_H
#define PRAKTIKUM5_STUPIDSOLVER_H
#include "AbstractSolver.h"

class StupidSolver : public AbstractSolver {
    void step() override;
public:
    StupidSolver(int n0, int m0, int n1, int m1, std::vector<std::vector<unsigned char>>& pic) : AbstractSolver(n0, m0, n1, m1, pic) {};
};
#endif //PRAKTIKUM5_STUPIDSOLVER_H