# Delivery Flow – Thành viên 3

## Mục tiêu

Mô-đun C++17 tính luồng cực đại trên sơ đồ có hướng bằng thuật toán Dinic. Đỉnh biểu diễn địa điểm, cạnh biểu diễn tuyến đường có sức chứa vận chuyển tối đa. Chương trình cho biết lượng hàng lớn nhất có thể chuyển từ địa điểm nguồn đến địa điểm đích. Sức chứa phải không âm.

## Trong dự án

- `main.cpp`: đọc đầu vào và hiển thị kết quả (chỉ dùng chạy thử độc lập).
- `delivery_flow.h`: khai báo kiểu dữ liệu và hàm giao diện `solveMaxFlow`.
- `delivery_flow.cpp`: cài đặt Dinic.
- `tests/`: các bộ dữ liệu kiểm thử và `stress_test.cpp`.

## Biên dịch và chạy trên Windows PowerShell (MSYS2 UCRT64)

```powershell
Set-Location delivery-flow
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp delivery_flow.cpp -o delivery_flow.exe
Get-Content -Raw .\tests\test01_basic.txt | & .\delivery_flow.exe
```

Có thể thay `test01_basic.txt` bằng tệp `.txt` khác trong `tests`.

## Định dạng đầu vào

Dòng đầu tiên `n m`, tiếp theo là `m` dòng `u v capacity`, cuối cùng là `source sink`. Đỉnh đánh số từ 1 đến `n`; tuyến `u → v` có hướng; capacity là số nguyên không âm. Ví dụ tính luồng cực đại từ đỉnh 1 đến đỉnh 5:

```
5 6
1 2 10
1 3 5
2 3 4
2 4 8
3 4 6
4 5 10
1 5
```

Chương trình in giá trị luồng cực đại (ví dụ trên là 10). Nếu không thể vận chuyển hàng đến đích, chương trình báo luồng bằng 0. Dữ liệu không hợp lệ trả về mã thoát 1; tổng luồng vượt phạm vi `long long` trả về mã 2.

## Kết quả kiểm thử

Biên dịch bằng `-std=c++17 -Wall -Wextra -pedantic` thành công, không có cảnh báo.

| Kiểm tra | Kết quả mong đợi | Trạng thái |
|---|---|---|
| Mạng đơn giản | Luồng 10 | ĐẠT |
| Nhiều tuyến vận chuyển | Luồng 23 | ĐẠT |
| Không có đường đến đích | Luồng 0 | ĐẠT |
| Dữ liệu không hợp lệ | Báo lỗi, mã 1 | ĐẠT |
| Tổng luồng tràn `long long` | Cảnh báo, mã 2 | ĐẠT |

## Phạm vi và giới hạn

Đồ thị có hướng; muốn tuyến hai chiều thì nhập thêm cạnh ngược. Chương trình chỉ in giá trị luồng cực đại, không in đường vận chuyển cụ thể.

## Độ phức tạp

Dinic: O(V² · E) trong trường hợp xấu nhất, trong đó `V` là số đỉnh và `E` là số cạnh.
