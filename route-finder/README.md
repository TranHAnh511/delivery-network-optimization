# Route Finder – Nhiệm vụ 1

## 1. Giới thiệu và mục tiêu

Route Finder là mô-đun C++17 của dự án Tối ưu mạng lưới giao hàng. Chương trình mô hình hóa các địa điểm thành đỉnh và các tuyến đường thành cạnh của đồ thị vô hướng. Mục tiêu là hỗ trợ khảo sát kết nối giữa các địa điểm và tìm đường theo số chặng hoặc theo tổng khoảng cách/thời gian.

## 2. Chức năng và thuật toán

- **BFS (Breadth-First Search):** tìm đường có ít cạnh nhất. Thuật toán chỉ xét kết nối giữa các địa điểm, không dùng trọng số.
- **DFS (Depth-First Search):** duyệt các địa điểm có thể tới từ điểm bắt đầu và kiểm tra khả năng kết nối với điểm đích. Thuật toán không dùng trọng số.
- **Dijkstra:** tìm đường có tổng trọng số nhỏ nhất từ điểm bắt đầu đến điểm đích. Trọng số biểu diễn khoảng cách hoặc thời gian và phải không âm.

Khi có nhiều đường cùng tối ưu, chương trình có thể in ra bất kỳ một đường tối ưu nào. Nếu không có đường đi, BFS và Dijkstra thông báo rằng không tồn tại đường đi.

## 3. Cấu trúc dự án

- `main.cpp`: đọc dữ liệu đầu vào, nhận lựa chọn thuật toán và hiển thị kết quả.
- `route_finder.h`: khai báo cấu trúc dữ liệu và giao diện các hàm của mô-đun.
- `route_finder.cpp`: xây dựng đồ thị và cài đặt BFS, DFS, Dijkstra.
- `tests/run_scenario_matrix.ps1`: tạo và chạy ma trận kiểm thử gồm 115 ca.
- `tests/scenario_test_manifest.json`: danh sách mô tả các ca kiểm thử.
- `tests/scenario_cases/`: các tệp đầu vào `.in` và kết quả mong đợi `.expected.txt` được tạo bởi runner.
- `test_results/scenario_matrix_report.txt`: báo cáo lần chạy kiểm thử gần nhất.

## 4. Yêu cầu, biên dịch và chạy

### Yêu cầu

- GCC hỗ trợ C++17.
- PowerShell trên Windows để chạy script kiểm thử.

### Biên dịch chương trình

Mở terminal tại thư mục gốc của repository rồi chuyển vào mô-đun:

```powershell
Set-Location route-finder
```

Tại đây, biên dịch chương trình:

```powershell
g++ -std=c++17 -Wall -Wextra -g main.cpp route_finder.cpp -o main.exe
```

### Định dạng đầu vào

Nhập lần lượt:

1. Số đỉnh `n` và số cạnh `m`.
2. `m` dòng cạnh theo dạng `u v w`, với `u`, `v` là hai đầu mút và `w` là trọng số không âm.
3. Lựa chọn thuật toán: `1` cho BFS, `2` cho DFS, `3` cho Dijkstra.
4. Đỉnh bắt đầu.
5. Đỉnh đích; với DFS, đây là đỉnh cần kiểm tra khả năng kết nối.

Các đỉnh được đánh số từ `1` đến `n`. Ví dụ, dữ liệu sau chạy Dijkstra từ đỉnh 1 đến đỉnh 5:

```text
5 6
1 2 4
1 3 2
2 4 1
3 4 7
3 5 3
4 5 2
3
1
5
```

Chương trình in đường đi và tổng trọng số. Khi chạy tương tác trong terminal, chương trình chờ Enter sau khi hiện kết quả; khi đầu vào được chuyển hướng, chương trình tự kết thúc.

### Chạy bộ kiểm thử

Từ thư mục `route-finder/`, chạy lệnh sau để biên dịch và chạy 115 ca kiểm thử, bao gồm 23 tình huống ở 5 mức quy mô:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_scenario_matrix.ps1
```

Runner tự tạo lại các tệp đầu vào và expected trong `tests/scenario_cases/`. Kết quả được lưu trong `test_results/scenario_matrix_report.txt`.
