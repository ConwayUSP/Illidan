#pragma once
#include <vector>
#include <Eigen/Dense>

using Matrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;

class MDP {
public:
    std::vector<Matrix> P;  // A matrizes (S, S)
    std::vector<Matrix> R;  // A matrizes (S, S)
    double gamma;
};
