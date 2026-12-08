#include "floyd_warshall.h"
#include "kruskal.h"

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace {
constexpr std::size_t MAX_VERTICES = 500;

bool readUnsigned(std::uint64_t& value) {
    std::string token;
    if (!(std::cin >> token) || token.empty()) return false;
    std::uint64_t parsed = 0;
    const auto result = std::from_chars(token.data(), token.data() + token.size(), parsed);
    if (result.ec != std::errc{} || result.ptr != token.data() + token.size()) return false;
    value = parsed;
    return true;
}

int runKruskal() {
    std::uint64_t nInput = 0, mInput = 0;
    if (!readUnsigned(nInput) || !readUnsigned(mInput) || nInput == 0) {
        std::cerr << "Loi: can nhap n > 0 va m khong am, dung dinh dang.\n";
        return 1;
    }
    if (nInput > MAX_VERTICES || mInput > 2'000'000) {
        std::cerr << "Loi: kich thuoc dau vao vuot gioi han (n <= 500, m <= 2000000).\n";
        return 1;
    }
    const auto n = static_cast<std::size_t>(nInput);
    const auto m = static_cast<std::size_t>(mInput);
    std::vector<Edge> edges;
    edges.reserve(m);
    for (std::size_t i = 0; i < m; ++i) {
        std::uint64_t u = 0, v = 0, cost = 0;
        if (!readUnsigned(u) || !readUnsigned(v) || !readUnsigned(cost) ||
            u == 0 || v == 0 || u > n || v > n) {
            std::cerr << "Loi: canh " << (i + 1)
                      << " khong hop le; dinh nam trong [1,n], chi phi la so nguyen khong am.\n";
            return 1;
        }
        edges.push_back({static_cast<std::size_t>(u - 1), static_cast<std::size_t>(v - 1), cost});
    }

    const MSTResult result = kruskal(n, edges);
    if (result.overflow) {
        std::cout << "Khong the bieu dien tong chi phi MST bang uint64_t (tran so).\n";
        return 2;
    }
    if (!result.connected) {
        std::cout << "Khong ton tai MST: do thi khong lien thong.\n";
        return 0;
    }
    std::cout << "Cac canh thuoc MST (u v chi_phi):\n";
    for (const Edge& edge : result.edges)
        std::cout << edge.u + 1 << ' ' << edge.v + 1 << ' ' << edge.cost << '\n';
    std::cout << "So canh duoc chon: " << result.edges.size() << '\n';
    std::cout << "Tong chi phi nho nhat: " << result.totalCost << '\n';
    return 0;
}

int runFloyd() {
    std::uint64_t nInput = 0;
    if (!readUnsigned(nInput) || nInput == 0 || nInput > MAX_VERTICES) {
        std::cerr << "Loi: kich thuoc Floyd phai nam trong [1, " << MAX_VERTICES << "].\n";
        return 1;
    }
    const auto n = static_cast<std::size_t>(nInput);
    std::vector<std::vector<Distance>> distance(n, std::vector<Distance>(n, DISTANCE_INF));
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            std::string token;
            if (!(std::cin >> token)) {
                std::cerr << "Loi: ma tran khoang cach chua du " << n << " x " << n << " gia tri.\n";
                return 1;
            }
            if (token == "INF" || token == "inf" || token == "X" || token == "x") continue;
            std::uint64_t value = 0;
            const auto parsed = std::from_chars(token.data(), token.data() + token.size(), value);
            if (parsed.ec != std::errc{} || parsed.ptr != token.data() + token.size()) {
                std::cerr << "Loi: khoang cach phai la so khong am hoac INF.\n";
                return 1;
            }
            if (value == DISTANCE_INF) {
                std::cerr << "Loi: gia tri uint64_t lon nhat duoc danh rieng lam INF.\n";
                return 1;
            }
            distance[i][j] = value;
        }
    }
    for (std::size_t i = 0; i < n; ++i) {
        if (distance[i][i] != 0) {
            std::cerr << "Loi: cac phan tu tren duong cheo chinh phai bang 0.\n";
            return 1;
        }
        for (std::size_t j = i + 1; j < n; ++j) {
            if (distance[i][j] != distance[j][i]) {
                std::cerr << "Loi: ma tran do thi vo huong phai doi xung.\n";
                return 1;
            }
        }
    }
    distance = floydWarshall(std::move(distance));
    std::cout << "Ma tran khoang cach ngan nhat (INF = khong den duoc):\n";
    for (const auto& row : distance) {
        for (std::size_t j = 0; j < row.size(); ++j) {
            if (j) std::cout << ' ';
            if (row[j] == DISTANCE_INF) std::cout << "INF";
            else std::cout << row[j];
        }
        std::cout << '\n';
    }
    return 0;
}
} // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--floyd") return runFloyd();
    if (argc != 1) {
        std::cerr << "Cach dung: network_optimizer [--floyd]\n";
        return 1;
    }
    return runKruskal();
}
