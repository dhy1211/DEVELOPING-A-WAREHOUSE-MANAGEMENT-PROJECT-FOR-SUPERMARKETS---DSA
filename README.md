# Developing a Warehouse Management Project for Supermarkets (DSA)
Đồ án môn Cấu trúc dữ liệu và giải thuật, viết bằng **C++**.
Thực hiện bởi **Nhóm 4TL**, Trường Đại học Giao thông Vận tải TP. Hồ Chí Minh.

## Giới thiệu
Hệ thống quản lý kho siêu thị, kết hợp thuật toán **QuickSort**, hàng đợi **FIFO** và cấu trúc cây **B-Tree**.

## Cấu trúc dữ liệu và thuật toán
| Thành phần | Mục đích |
|---|---|
| QuickSort | Phân loại và sắp xếp lô sản phẩm theo hạn sử dụng |
| FIFO (hàng đợi) | Xuất hàng theo nguyên tắc lô nhập trước xuất trước |
| B-Tree | Lưu trữ và tra cứu mặt hàng; người dùng chọn bậc 3, 5 hoặc 7 |

## Chức năng

**Quản lý mặt hàng**
- Thêm, xóa, tìm kiếm mặt hàng theo mã vạch
- Tìm theo tên
- Liệt kê theo nhóm hàng

**Nhập – xuất kho**
- Lập phiếu nhập (tạo lô mới)
- Lập phiếu xuất (lấy từ lô cũ nhất)
- Cập nhật tồn kho

**Cảnh báo và báo cáo**
- Cảnh báo hàng sắp hết (tồn dưới ngưỡng)
- Cảnh báo hàng sắp hết hạn trong 7 ngày (sắp xếp theo hạn sử dụng)
- Báo cáo giá trị tồn kho theo nhóm
- Top 10 mặt mặt hàng bán chạy nhất trong tháng
## Thành viên nhóm
Bành Đức Huy,
Nguyễn Hữu Hậu,
Lê Đức Chức,
Nguyễn Gia Bảo.
