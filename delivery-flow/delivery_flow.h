#ifndef DELIVERY_FLOW_H
#define DELIVERY_FLOW_H

#include <string>
#include <vector>

// Một tuyến đường có hướng u -> v với sức chứa capacity (địa điểm đánh số 1..n)
struct FlowEdge {
    int u;
    int v;
    long long capacity;
};

// Kết quả của mô-đun Delivery Flow
struct FlowResult {
    bool ok;             // false nếu dữ liệu đầu vào không hợp lệ
    std::string error;   // mô tả lỗi khi ok == false
    long long maxFlow;   // giá trị luồng cực đại (0 nghĩa là không thể vận chuyển đến đích)
};

// Tính luồng cực đại từ source đến sink bằng thuật toán Dinic.
// Không in ra màn hình; chương trình gọi tự hiển thị kết quả.
FlowResult solveMaxFlow(int n, const std::vector<FlowEdge>& edges, int source, int sink);

#endif
