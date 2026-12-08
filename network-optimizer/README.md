# Network Optimizer – Thành viên 2

## Mục tiêu

Mô-đun C++17 tính cây khung nhỏ nhất (MST) cho đồ thị vô hướng bằng Kruskal và DSU. Chế độ `--floyd` tính đường đi ngắn nhất từ ma trận khoảng cách riêng; dữ liệu này độc lập với chi phí xây dựng của MST.

## Tệp trong dự án

- `dsu.h`: DSU với nén đường đi và hợp nhất theo kích thước.
- `kruskal.h`: chọn cạnh MST, nhận biết đồ thị không liên thông và tràn tổng chi phí `uint64_t`.
- `floyd_warshall.h`: Floyd–Warshall, bỏ qua đỉnh không tới được và phép cộng gây tràn.
- `main.cpp`: đọc/kiểm tra đầu vào và cung cấp hai chế độ chạy.
- `tests/`: tám test Kruskal và một test Floyd.

## Biên dịch trên Windows PowerShell (MSYS2 UCRT64)

```powershell
g++ --version
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o network_optimizer.exe
```

Chạy test Kruskal trong PowerShell:

```powershell
Get-Content -Raw .\tests\test01.txt | & .\network_optimizer.exe
```

Chạy Floyd:

```powershell
Get-Content -Raw .\tests\test_floyd.txt | & .\network_optimizer.exe --floyd
```

Có thể thay `test01.txt` bằng từng tệp `.txt` khác trong `tests`. Dùng pipeline PowerShell này thay cho toán tử `<` khi chạy chương trình native trong Windows PowerShell.

## Định dạng đầu vào

### Kruskal (mặc định)

Dòng đầu gồm `n m`, tiếp theo là `m` dòng `u v chi_phi`. Đỉnh đánh số từ 1 đến n; chi phí là số nguyên không âm trong phạm vi `uint64_t`. Giới hạn đầu vào: `1 <= n <= 500`, `m <= 2,000,000`. Cạnh tự nối và cạnh lặp được đọc nhưng không làm sai kết quả MST. Với một đỉnh, cây khung rỗng có tổng chi phí 0.

### Floyd (`--floyd`)

Nhập `n`, sau đó là ma trận `n x n`. Mỗi ô là số nguyên không âm hoặc `INF` (`inf`, `X`, `x` cũng được chấp nhận). Ma trận phải đối xứng và đường chéo chính phải bằng 0. `uint64_t` lớn nhất được dành riêng cho `INF`. Nếu phép cộng khoảng cách tràn hoặc bằng giá trị dành riêng cho `INF`, đường đi đó không được ghi nhận.

## Kết quả kiểm thử thực tế

Đã biên dịch bằng `g++ (Rev7, Built by MSYS2 project) 16.2.0` với `-std=c++17 -Wall -Wextra -pedantic`; biên dịch thành công, không có cảnh báo.

| Test | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
|---|---|---|---|
| `test01.txt` | MST 4 cạnh, tổng 8 | 4 cạnh, tổng 8 | PASS |
| `test02.txt` | Không tồn tại MST do không liên thông | Thông báo không tồn tại MST | PASS |
| `test03.txt` | MST 3 cạnh, tổng 7; bỏ tự nối/chu trình | 3 cạnh, tổng 7 | PASS |
| `test04.txt` | 1 đỉnh: 0 cạnh, tổng 0 | 0 cạnh, tổng 0 | PASS |
| `test05.txt` | Cạnh đồng giá/lặp; MST tổng 6 | 3 cạnh, tổng 6 | PASS |
| `test06.txt` | Đỉnh ngoài phạm vi: báo lỗi, mã thoát khác 0 | Báo lỗi, mã thoát 1 | PASS |
| `test07_negative.txt` | Chi phí âm: báo lỗi, mã thoát khác 0 | Báo lỗi, mã thoát 1 | PASS |
| `test08_overflow.txt` | Tổng MST tràn: báo tràn, mã thoát 2 | Báo tràn `uint64_t`, mã thoát 2 | PASS |
| `test_floyd.txt` với `--floyd` | Hàng đầu `0 5 8 9` | `0 5 8 9` | PASS |

Kiểm tra bổ sung đã chạy thực tế:

- DSU: hợp nhất, nhận biết hai đỉnh cùng tập, số thành phần còn lại; Kruskal với cạnh tự nối, cạnh lặp, chu trình và trọng số bằng nhau. Tất cả assertion thành công.
- Kruskal API: tổng tràn `uint64_t` được đánh dấu; danh sách cạnh đầu vào không bị sửa. Thành công.
- Floyd: khoảng cách `100` và `7` tạo đường đi `107`, chứng minh chế độ này dùng ma trận khoảng cách riêng; ma trận bất đối xứng bị từ chối với mã thoát 1.
- Floyd: đường đi có tổng vượt miền biểu diễn bị bỏ qua, không gây tràn số.

## Phạm vi và giới hạn

Floyd–Warshall có độ phức tạp `O(n^3)` và dự án giới hạn `n <= 500`. Chế độ này nhận ma trận khoảng cách, không tự chuyển danh sách cạnh MST sang ma trận. `uint64_t` lớn nhất là giá trị dành riêng cho `INF`, nên không thể biểu diễn như khoảng cách hữu hạn.

## Đánh giá nhiệm vụ Thành viên 2

Theo phạm vi thể hiện trong mã và tài liệu hiện có, các phần DSU, Kruskal, kiểm tra MST/đồ thị không liên thông/tràn tổng, cùng chế độ Floyd độc lập đều hoạt động và đã được chạy kiểm tra. Dự án sẵn sàng bàn giao trong phạm vi này.
