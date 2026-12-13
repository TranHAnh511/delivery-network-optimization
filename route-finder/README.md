# Route Finder – Thành viên 1

## Mục tiêu

Mô-đun C++17 tìm đường trên đồ thị vô hướng, trong đó đỉnh biểu diễn địa điểm và cạnh biểu diễn tuyến đường. BFS tìm đường có ít cạnh nhất; DFS duyệt đồ thị và kiểm tra khả năng kết nối; Dijkstra tìm đường có tổng khoảng cách hoặc thời gian nhỏ nhất. Trọng số cạnh phải không âm.

## Tệp trong dự án

- `main.cpp`: đọc đầu vào, cho phép chọn thuật toán và hiển thị kết quả.
- `route_finder.h`: khai báo kiểu dữ liệu và giao diện các hàm.
- `route_finder.cpp`: cài đặt xây dựng đồ thị, BFS, DFS và Dijkstra.
- `tests/run_scenario_matrix.ps1`: tạo và chạy 120 ca kiểm thử.
- `tests/scenario_test_manifest.json`: mô tả các ca kiểm thử.
- `tests/scenario_cases/`: đầu vào `.in` và kết quả mong đợi `.expected.txt` cho từng ca.
- `test_results/scenario_matrix_report.txt`: báo cáo lần chạy gần nhất.

## Biên dịch và chạy trên Windows PowerShell (MSYS2 UCRT64)

Yêu cầu GCC hỗ trợ C++17. Từ thư mục gốc của repository, chuyển vào mô-đun:

```powershell
Set-Location route-finder
g++ --version
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp route_finder.cpp -o route_finder.exe
```

Chạy chương trình bằng:

```powershell
.\route_finder.exe
```

Chương trình đọc dữ liệu từ đầu vào chuẩn theo thứ tự:

1. Số đỉnh `n` và số cạnh `m`.
2. `m` dòng cạnh `u v w`, trong đó `u`, `v` là hai đầu mút và `w` là trọng số không âm.
3. Thuật toán: `1` cho BFS, `2` cho DFS, `3` cho Dijkstra.
4. Đỉnh bắt đầu.
5. Đỉnh đích; với DFS, đây là đỉnh cần kiểm tra khả năng kết nối.

Đỉnh được đánh số từ `1` đến `n`. Ví dụ sau tìm đường Dijkstra từ đỉnh 1 đến đỉnh 5:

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

Chương trình in đường đi và tổng trọng số đối với Dijkstra, hoặc số cạnh đối với BFS. DFS in thứ tự duyệt và kết quả kiểm tra kết nối. Nếu có nhiều đường tối ưu, chương trình có thể in ra bất kỳ đường nào có cùng giá trị tối ưu.

Dijkstra hỗ trợ từng trọng số trong phạm vi `long long`. Nếu đích có thể tới nhưng mọi đường đi đều có tổng vượt phạm vi `long long`, chương trình báo tràn tổng thay vì báo nhầm là không có đường đi.

## Kết quả kiểm thử thực tế

Chạy ma trận bằng GCC C++17 (`-Wall -Wextra -O2`): **120 PASS, 0 FAIL**. Lần chạy gần nhất gồm biên dịch và toàn bộ kiểm thử mất **21,672 giây**.

| Nhóm tình huống | Ca | Số ca | Kết quả |
|---|---:|---:|---|
| BFS: đồ thị thường, ít cạnh nhất, không có đường đi, đầu trùng đích | S01–S04 | 20 | PASS |
| DFS: liên thông, không liên thông, đầu trùng đích, đồ thị không cạnh | S05–S08 | 20 | PASS |
| Dijkstra: trọng số lớn, đường nhiều cạnh nhẹ hơn, trọng số 0, nhiều đường tối ưu, không có đường, đầu trùng đích | S09–S14 | 30 | PASS |
| Một đỉnh, không có cạnh | S15 | 5 | PASS |
| Dữ liệu lỗi: trọng số âm, đỉnh ngoài phạm vi, lựa chọn sai, đỉnh bắt đầu/đích sai | S16–S20 | 25 | PASS |
| Cạnh song song, cạnh tự nối, đồ thị nhiều nhánh | S21–S23 | 15 | PASS |
| Tổng đường đi vượt phạm vi `long long` | S24 | 5 | PASS |

Các đồ thị được tăng đến 100.000 đỉnh. DFS được kiểm tra trên chuỗi sâu đến 100.000 đỉnh. Runner xác minh các đỉnh liên tiếp trong đường trả về có cạnh thật, đồng thời tính lại số cạnh BFS hoặc tổng trọng số Dijkstra. Trường hợp một đỉnh không cạnh được lặp ở năm mức vì không thể tăng kích thước mà vẫn giữ nguyên tình huống đó. Báo cáo chi tiết được lưu ở `test_results/scenario_matrix_report.txt`.

Để tạo lại dữ liệu test và chạy toàn bộ ma trận, từ thư mục `route-finder/` chạy:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests/run_scenario_matrix.ps1
```

## Phạm vi và giới hạn

- Đồ thị là vô hướng; mỗi cạnh được xem là đi được theo cả hai chiều.
- Trọng số âm bị từ chối khi đọc đồ thị, kể cả khi chọn BFS hoặc DFS.
- Nếu tổng đường Dijkstra vượt `long long`, chương trình báo tràn và trả mã thoát 2.
- BFS tối ưu số cạnh, không tối ưu tổng trọng số. Dijkstra yêu cầu trọng số không âm.

## Độ phức tạp

- BFS: `O(V + E)`.
- DFS: `O(V + E)`.
- Dijkstra với priority queue: `O((V + E) log V)`.

Trong đó `V` là số đỉnh và `E` là số cạnh.
