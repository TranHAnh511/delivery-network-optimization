# Delivery Flow – Luồng cực đại (Dinic)

## Mô hình hóa
- Mỗi địa điểm là một đỉnh (đánh số 1..n), mỗi tuyến đường là một **cạnh có hướng** u → v với sức chứa `capacity` ≥ 0.
- Cần tính lượng hàng lớn nhất chuyển được từ `source` đến `sink` mà không tuyến nào vượt sức chứa.

## Thuật toán Dinic
1. **BFS** từ source trên các cạnh còn sức chứa để chia tầng (level graph).
2. **DFS** chỉ đi từ tầng i sang tầng i+1, đẩy luồng chặn (blocking flow); dùng con trỏ `it[u]` để không duyệt lại cạnh vô ích.
3. Mỗi cạnh có cạnh ngược (sức chứa 0) để hoàn lại luồng khi cần.
4. Lặp lại đến khi BFS không còn tới được sink. Tổng luồng đẩy được là luồng cực đại.

Độ phức tạp: O(V²·E) trong trường hợp xấu nhất (thực tế chạy nhanh hơn nhiều).

## Giao diện (delivery_flow.h)
```cpp
FlowResult solveMaxFlow(int n, const std::vector<FlowEdge>& edges, int source, int sink);
```
Trả về `ok`, `error`, `maxFlow`; hàm không in ra màn hình. Dữ liệu không hợp lệ (đỉnh ngoài 1..n, capacity âm, source == sink) → `ok = false`.

## Cách chạy thử độc lập
```
g++ -std=c++17 -O2 -o delivery_flow main_test_delivery_flow.cpp delivery_flow.cpp
./delivery_flow < test_data/flow_01_basic.txt
```
Định dạng đầu vào:
```
n m
u1 v1 capacity1
...
um vm capacitym
source sink
```

## Dữ liệu kiểm thử
| File | Mô tả | Kết quả mong đợi |
|---|---|---|
| flow_01_basic.txt | Mạng đơn giản (ví dụ trong quy ước) | 10 |
| flow_02_multi_route.txt | Nhiều tuyến, có cạnh ngược chiều | 23 |
| flow_03_no_path.txt | Không có đường tới đích | 0 (thông báo không vận chuyển được) |

> `main_test_delivery_flow.cpp` chỉ dùng để test riêng, **không** đưa vào chương trình tích hợp.
