#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int m, n;
    if (!(std::cin >> m >> n)) return 0;
    std::vector<std::vector<int>> pixels(m, std::vector<int>(n));
    for (auto& row : pixels) {
        for (int& value : row) std::cin >> value;
    }

    for (int row = 0; row < 3 * m; ++row) {
        for (int col = 0; col < 3 * n; ++col) {
            int value;
            if (row % 3 == 1 && col % 3 == 1) {
                value = pixels[row / 3][col / 3];
            } else {
                int sum[3] = {}, count[3] = {};
                // Only the radius-two Manhattan neighborhood can contribute.
                for (int dr = -2; dr <= 2; ++dr) {
                    for (int dc = -2; dc <= 2; ++dc) {
                        const int distance = std::abs(dr) + std::abs(dc);
                        if (distance < 1 || distance > 2) continue;
                        const int r = row + dr, c = col + dc;
                        if (r < 0 || r >= 3 * m || c < 0 || c >= 3 * n)
                            continue;
                        if (r % 3 != 1 || c % 3 != 1) continue;
                        sum[distance] += pixels[r / 3][c / 3];
                        ++count[distance];
                    }
                }
                if (count[1] == 0) {
                    value = sum[2] / count[2];
                } else if (count[2] == 0) {
                    value = sum[1] / count[1];
                } else {
                    // Combine the two means before flooring, using exact 4/5 and 1/5.
                    value = (4 * sum[1] * count[2] + sum[2] * count[1]) /
                            (5 * count[1] * count[2]);
                }
            }
            if (col != 0) std::cout << ' ';
            std::cout << value;
        }
        std::cout << '\n';
    }
}
