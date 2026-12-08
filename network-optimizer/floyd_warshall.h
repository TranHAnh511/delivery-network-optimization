#ifndef NETWORK_OPTIMIZER_FLOYD_WARSHALL_H
#define NETWORK_OPTIMIZER_FLOYD_WARSHALL_H

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

// INF biểu diễn không có đường đi; ma trận đầu vào là khoảng cách riêng, không phải chi phí xây dựng.
using Distance = std::uint64_t;
constexpr Distance DISTANCE_INF = std::numeric_limits<Distance>::max();

inline std::vector<std::vector<Distance>> floydWarshall(
    std::vector<std::vector<Distance>> distance) {
    const std::size_t n = distance.size();
    for (const auto& row : distance) {
        if (row.size() != n) {
            throw std::invalid_argument("Ma tran Floyd-Warshall phai vuong");
        }
    }
    for (std::size_t k = 0; k < n; ++k) {
        for (std::size_t i = 0; i < n; ++i) {
            if (distance[i][k] == DISTANCE_INF) continue;
            for (std::size_t j = 0; j < n; ++j) {
                if (distance[k][j] == DISTANCE_INF) continue;
                // Bỏ qua phép cộng nếu vượt phạm vi kiểu số.
                if (distance[i][k] > DISTANCE_INF - distance[k][j]) continue;
                const Distance candidate = distance[i][k] + distance[k][j];
                if (candidate < distance[i][j]) distance[i][j] = candidate;
            }
        }
    }
    return distance;
}

#endif
