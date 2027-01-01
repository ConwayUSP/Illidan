#pragma once
#include <vector>
#include <Eigen/Dense>

using Matrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;

class MDP {
public:
    std::vector<Matrix> P;  // A matrizes (S, S)
    std::vector<Matrix> R;  // A matrizes (S, S)
    double gamma;

    MDP(const double* P_data, const double* R_data, Eigen::Index A, Eigen::Index S, double gamma): gamma(gamma){
        P.reserve(A);
        R.reserve(A);
        for (Eigen::Index a = 0; a < A; ++a) {
            P.emplace_back(Eigen::Map<const Matrix>(P_data + a * S * S, S, S));
            R.emplace_back(Eigen::Map<const Matrix>(R_data + a * S * S, S, S));
        }
    }
};
