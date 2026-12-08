#ifndef NETWORK_OPTIMIZER_DSU_H
#define NETWORK_OPTIMIZER_DSU_H

#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

// Cấu trúc tập hợp rời nhau, dùng nén đường đi và hợp nhất theo kích thước.
class DSU {
public:
    explicit DSU(std::size_t n) : parent_(n), size_(n, 1), components_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    // Trả về đại diện của tập chứa x.
    std::size_t find(std::size_t x) {
        if (x >= parent_.size()) throw std::out_of_range("Chi so DSU vuot pham vi");
        if (parent_[x] != x) parent_[x] = find(parent_[x]);
        return parent_[x];
    }

    // Hợp nhất hai tập; false nghĩa là hai đỉnh đã cùng tập (tạo chu trình).
    bool unite(std::size_t a, std::size_t b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        --components_;
        return true;
    }

    std::size_t components() const noexcept { return components_; }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> size_;
    std::size_t components_;
};

#endif
