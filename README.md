===================================================================
HỆ THỐNG QUẢN LÝ KẾT QUẢ HỌC TẬP SINH VIÊN
Project học phần: Cấu trúc dữ liệu và Giải thuật (ET2100) - Đề tài 02
===================================================================

1. GIỚI THIỆU PROJECT
-------------------------------------------------------------------
Đây là chương trình quản lý điểm sinh viên chạy trên cửa sổ Console,
viết bằng C++. Toàn bộ cấu trúc dữ liệu và thuật toán đều được tự
cài đặt, không dùng các thư viện có sẵn như std::vector, std::sort
hay std::map.

Các chức năng chính của chương trình:
- Quản lý cơ bản: Đọc/ghi file CSV, thêm, sửa, xóa và hiển thị danh
  sách sinh viên.
- Tính toán & thống kê: Tự động tính điểm trung bình, xếp loại học
  lực (Giỏi, Khá, Trung bình, Yếu), thống kê số lượng theo xếp loại
  và tìm sinh viên có điểm trung bình cao nhất từng lớp.
- Cấu trúc dữ liệu tự cài đặt:
  + Dynamic Array (Mảng động): Lưu trữ danh sách chính, hỗ trợ truy
    cập ngẫu nhiên nhanh để chạy sắp xếp và tìm kiếm nhị phân.
  + Binary Search Tree (BST): Lưu theo khóa StudentID, giúp tìm kiếm
    nhanh, thêm/xóa đồng bộ với mảng động và lọc theo khoảng điểm.
- Thuật toán sắp xếp & tìm kiếm:
  + Sắp xếp: Selection Sort, Merge Sort, Quick Sort (hỗ trợ sắp xếp
    theo điểm trung bình, họ tên, mã SV và xuất Top 10 sinh viên).
  + Tìm kiếm: Linear Search (theo mã SV, tên), Binary Search (theo
    mã SV) và tìm kiếm trên cây BST.
- Đo hiệu năng (Benchmark): Tự động sinh dữ liệu ngẫu nhiên và đo thời
  gian chạy (bằng thư viện <chrono>) trên 3 mốc: 100, 1.000 và
  10.000 sinh viên.


2. PHÂN CÔNG CÔNG VIỆC
-------------------------------------------------------------------
Project được chia thành 2 phần chính theo nhánh Git:

- Thành viên A (nhánh: feat/core-data)
  + File phụ trách: Student.h/.cpp, DynamicArray.h/.cpp, data/*.csv
  + Công việc: Thiết kế struct Student, công thức tính điểm TB và xếp
    loại; viết hàm đọc/ghi file CSV và tool sinh ngẫu nhiên 3 bộ dữ
    liệu (100, 1.000, 10.000 SV); cài đặt DynamicArray (thêm, sửa, xóa,
    hiển thị, thống kê xếp loại, tìm SV điểm cao nhất từng lớp).

- Thành viên B (nhánh: feat/bst-algo)
  + File phụ trách: BST.h/.cpp, Sorting.h/.cpp, Searching.h/.cpp
  + Công việc: Cài đặt cây BST (thêm, xóa, tìm theo mã SV, duyệt
    in-order, lọc khoảng điểm); cài đặt Selection Sort, Merge Sort,
    Quick Sort, hiển thị Top 10; cài đặt Linear Search, Binary Search
    và hàm đo hiệu năng <chrono>.

- Cả nhóm (nhánh: main)
  + Ghép menu trong src/main.cpp, kiểm thử đồng bộ dữ liệu giữa
    DynamicArray và BST, chạy benchmark và viết báo cáo.


3. CẤU TRÚC THƯ MỤC
-------------------------------------------------------------------
dsa-student-management/
  data/
    students_100.csv        (Dữ liệu test 100 sinh viên)
    students_1000.csv       (Dữ liệu test 1.000 sinh viên)
    students_10000.csv      (Dữ liệu test 10.000 sinh viên)
  include/
    Student.h               (Khai báo struct Student & hàm CSV)
    DynamicArray.h          (Khai báo mảng động tự cấp phát)
    BST.h                   (Khai báo cây nhị phân tìm kiếm)
    Sorting.h               (Khai báo các hàm sắp xếp)
    Searching.h             (Khai báo các hàm tìm kiếm)
  src/
    Student.cpp
    DynamicArray.cpp
    BST.cpp
    Sorting.cpp
    Searching.cpp
    main.cpp                (Menu chương trình chính & benchmark)
  .gitignore
  README.md


4. HƯỚNG DẪN BIÊN DỊCH VÀ CHẠY CHƯƠNG TRÌNH
-------------------------------------------------------------------
Yêu cầu: Máy đã cài đặt trình biên dịch g++ (hỗ trợ C++11 trở lên).

Các bước thực hiện trong CMD / Terminal tại thư mục gốc của project:

Bước 1: Tạo thư mục data để lưu file CSV (nếu chưa có)
  mkdir data

Bước 2: Biên dịch chương trình
  g++ -std=c++11 -Iinclude src/*.cpp -o student_mgmt

Bước 3: Chạy chương trình
- Trên Windows (CMD / PowerShell):  student_mgmt.exe
- Trên Linux / macOS / Git Bash:    ./student_mgmt

Lưu ý khi sử dụng menu:
- Chọn 1 để sinh tự động 3 file dữ liệu CSV vào thư mục data/.
- Chọn 2 để nạp dữ liệu từ file CSV vào DynamicArray và BST trước
  khi dùng các chức năng tìm kiếm, sắp xếp hay thống kê.
- Chọn 12 để chạy Benchmark và in bảng so sánh thời gian thực thi
  (đơn vị: microsecond) cho cả 3 mốc 100, 1.000 và 10.000 sinh viên.