#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    void rotate(std::vector<std::vector<int>>& matrix) {
        const int n = static_cast<int>(matrix.size());

        // Transpose: swap matrix[i][j] with matrix[j][i].
        // After this, each original row becomes a column.
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                std::swap(matrix[i][j], matrix[j][i]);
            }
        }

        // Reverse each row. Combined with the transpose, this is a
        // clockwise 90-degree rotation: (i, j) -> (j, n - 1 - i).
        for (int i = 0; i < n; ++i) {
            std::reverse(matrix[i].begin(), matrix[i].end());
        }
    }
};

namespace {

void expectEqual(const std::string& name,
                 const std::vector<std::vector<int>>& got,
                 const std::vector<std::vector<int>>& want) {
    if (got != want) {
        auto print = [](const std::vector<std::vector<int>>& m) {
            std::cerr << "[";
            for (size_t i = 0; i < m.size(); ++i) {
                if (i) std::cerr << ",";
                std::cerr << "[";
                for (size_t j = 0; j < m[i].size(); ++j) {
                    if (j) std::cerr << ",";
                    std::cerr << m[i][j];
                }
                std::cerr << "]";
            }
            std::cerr << "]";
        };
        std::cerr << "FAIL " << name << "\n  got:  ";
        print(got);
        std::cerr << "\n  want: ";
        print(want);
        std::cerr << "\n";
        std::exit(1);
    }
    std::cout << "PASS " << name << "\n";
}

std::vector<std::vector<int>> copyRotate(Solution& sol,
                                         std::vector<std::vector<int>> matrix) {
    sol.rotate(matrix);
    return matrix;
}

}  // namespace

int main() {
    Solution sol;

    expectEqual("example1",
                copyRotate(sol, {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}),
                {{7, 4, 1}, {8, 5, 2}, {9, 6, 3}});

    expectEqual("example2",
                copyRotate(sol, {{5, 1, 9, 11},
                                 {2, 4, 8, 10},
                                 {13, 3, 6, 7},
                                 {15, 14, 12, 16}}),
                {{15, 13, 2, 5},
                 {14, 3, 4, 1},
                 {12, 6, 8, 9},
                 {16, 7, 10, 11}});

    expectEqual("n1", copyRotate(sol, {{42}}), {{42}});

    expectEqual("n2",
                copyRotate(sol, {{1, 2}, {3, 4}}),
                {{3, 1}, {4, 2}});

    expectEqual("negatives",
                copyRotate(sol, {{-1, -2}, {-3, -4}}),
                {{-3, -1}, {-4, -2}});

    expectEqual("all-same",
                copyRotate(sol, {{7, 7, 7}, {7, 7, 7}, {7, 7, 7}}),
                {{7, 7, 7}, {7, 7, 7}, {7, 7, 7}});

    // Four clockwise rotations restore the original matrix.
    {
        std::vector<std::vector<int>> original = {
            {1, 2, 3, 4, 5},
            {6, 7, 8, 9, 10},
            {11, 12, 13, 14, 15},
            {16, 17, 18, 19, 20},
            {21, 22, 23, 24, 25},
        };
        auto matrix = original;
        for (int k = 0; k < 4; ++k) {
            sol.rotate(matrix);
        }
        expectEqual("four-rotations", matrix, original);
    }

    // n = 20 upper bound: first row should become the last column.
    {
        const int n = 20;
        std::vector<std::vector<int>> matrix(n, std::vector<int>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                matrix[i][j] = i * n + j;
            }
        }
        sol.rotate(matrix);
        std::vector<std::vector<int>> want(n, std::vector<int>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                want[j][n - 1 - i] = i * n + j;
            }
        }
        expectEqual("n20", matrix, want);
    }

    std::cout << "All tests passed.\n";
    return 0;
}
