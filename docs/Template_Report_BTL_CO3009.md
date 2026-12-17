<div align="center">

**ĐẠI HỌC QUỐC GIA TP. HỒ CHÍ MINH**  
**TRƯỜNG ĐẠI HỌC BÁCH KHOA**  
**KHOA KHOA HỌC VÀ KỸ THUẬT MÁY TÍNH**

---

# BÁO CÁO BÀI TẬP LỚN
### MÔN: VI XỬ LÝ – VI ĐIỀU KHIỂN (CO3009)

## ĐỀ TÀI
# HỆ THỐNG ĐÈN GIAO THÔNG 2 TUYẾN ĐƯỜNG TRÊN MẠCH XNUCLEO-F103RB

</div>

- **Giảng viên hướng dẫn:** TS. Lê Trọng Nhân
- **Lớp:** `[L0x]`
- **Nhóm:** `[XX]`

### THÀNH VIÊN NHÓM

| STT | Họ và tên | MSSV | Nhóm | Nhiệm vụ phụ trách | Đóng góp |
| :---: | :--- | :---: | :---: | :--- | :---: |
| 1 | [Họ và tên] | [MSSV] | [Nhóm] | [Nhiệm vụ chính] | [..]% |
| 2 | [Họ và tên] | [MSSV] | [Nhóm] | [Nhiệm vụ chính] | [..]% |
| 3 | [Họ và tên] | [MSSV] | [Nhóm] | [Nhiệm vụ chính] | [..]% |

### MÃ NGUỒN DỰ ÁN

| Thông tin | Chi tiết |
| :--- | :--- |
| **Link GitHub dự án** | `https://github.com/<tai-khoan>/<ten-repo>` |
| **Nhánh / Tag nộp bài** | `[ví dụ: main / v1.0-final]` |
| **Commit hash cuối** | `[7 ký tự đầu của commit, ví dụ: a1b2c3d]` |

<div align="center">

*TP. Hồ Chí Minh, tháng ... năm ....*

</div>

---

## MỤC LỤC

> **[Hướng dẫn]** Nhấp chuột phải vào mục lục $\rightarrow$ Update Field $\rightarrow$ Update entire table để cập nhật số trang sau khi hoàn thành báo cáo. Xóa toàn bộ các đoạn `[Hướng dẫn]` trước khi xuất PDF nộp bài.

1. [Giới thiệu dự án](#1-giới-thiệu-dự-án)
   - [1.1 Tổng quan](#11-tổng-quan)
   - [1.2 Các chức năng của hệ thống](#12-các-chức-năng-của-hệ-thống)
   - [1.3 Sơ đồ khối hệ thống](#13-sơ-đồ-khối-hệ-thống)
2. [Thiết kế dự án](#2-thiết-kế-dự-án)
   - [2.1 Tổng quan các chế độ hoạt động](#21-tổng-quan-các-chế-độ-hoạt-động)
   - [2.2 Máy trạng thái chuyển chế độ](#22-máy-trạng-thái-chuyển-chế-độ)
   - [2.3 Phân tích chuyển đổi giữa các chế độ lớn](#23-phân-tích-chuyển-đổi-giữa-các-chế-độ-lớn)
3. [Hiện thực dự án](#3-hiện-thực-dự-án)
   - [3.1 Kết nối phần cứng](#31-kết-nối-phần-cứng)
   - [3.2 Hiện thực scheduler](#32-hiện-thực-scheduler)
   - [3.3 Hiện thực các module phụ trợ](#33-hiện-thực-các-module-phụ-trợ)
   - [3.4 Thiết kế máy trạng thái](#34-thiết-kế-máy-trạng-thái)
   - [3.5 Hiện thực máy trạng thái](#35-hiện-thực-máy-trạng-thái)
4. [Tổng kết](#4-tổng-kết)
   - [4.1 Kết quả đạt được](#41-kết-quả-đạt-được)
   - [4.2 Hạn chế và hướng phát triển](#42-hạn-chế-và-hướng-phát-triển)
   - [4.3 Phân công và đóng góp](#43-phân-công-và-đóng-góp)
5. [Hướng dẫn sử dụng mã nguồn](#5-hướng-dẫn-sử-dụng-mã-nguồn)
   - [5.1 Cấu trúc thư mục](#51-cấu-trúc-thư-mục)
   - [5.2 Build và nạp chương trình](#52-build-và-nạp-chương-trình)
   - [5.3 Hướng dẫn vận hành](#53-hướng-dẫn-vận-hành)
- [Tài liệu tham khảo](#tài-liệu-tham-khảo)

---

## 1. Giới thiệu dự án

### 1.1 Tổng quan

> **[Hướng dẫn]** Mô tả ngắn gọn bài toán: hệ thống đèn giao thông cho ngã tư 2 tuyến đường, nền tảng phần cứng (XNUCLEO-F103RB), các thiết bị ngoại vi sử dụng (2 module đèn, 2 module nút nhấn, DHT20, LCD I2C) và mục tiêu của dự án.

`[Nội dung]`

| `[Chèn ảnh chụp hệ thống phần cứng hoàn chỉnh của nhóm]` |
| :---: |
| *Hình 1.1: Hệ thống phần cứng hoàn chỉnh* |

### 1.2 Các chức năng của hệ thống

> **[Hướng dẫn]** Liệt kê đầy đủ các chức năng mà nhóm đã hiện thực. Có thể bổ sung chức năng mở rộng (nếu có).

| STT | Chức năng | Mô tả | Thao tác / Nút nhấn |
| :---: | :--- | :--- | :--- |
| 1 | Chế độ tự động | [Mô tả] | [...] |
| 2 | Chế độ bằng tay | [Mô tả] | [...] |
| 3 | Chế độ chỉnh thời gian | [Mô tả: chỉnh thời gian Đỏ – Xanh – Vàng] | [...] |
| 4 | Hiển thị nhiệt độ, độ ẩm | [Mô tả: chu kỳ đọc DHT20, định dạng hiển thị LCD] | [...] |
| 5 | [Chức năng mở rộng] | [Mô tả] | [...] |

### 1.3 Sơ đồ khối hệ thống

> **[Hướng dẫn]** Vẽ sơ đồ khối thể hiện các lớp của hệ thống: lớp phần cứng (GPIO, I2C, Timer), lớp driver/module (button, software timer, DHT20, LCD, traffic light), lớp scheduler và lớp ứng dụng (các máy trạng thái).

| `[Chèn sơ đồ khối hệ thống]` |
| :---: |
| *Hình 1.2: Sơ đồ khối hệ thống* |

---

## 2. Thiết kế dự án

### 2.1 Tổng quan các chế độ hoạt động

> **[Hướng dẫn]** Trình bày 3 chế độ lớn: Tự động – Bằng tay – Chỉnh thời gian. Nêu rõ trạng thái khởi động của hệ thống sau khi cấp nguồn/reset và chức năng của từng nút nhấn trong mỗi chế độ.

| Nút nhấn | Chế độ tự động | Chế độ bằng tay | Chế độ chỉnh thời gian |
| :--- | :--- | :--- | :--- |
| Nút 1 (D7) | [...] | [...] | [...] |
| Nút 2 (D8) | [...] | [...] | [...] |
| Nút 3 (D9) | [...] | [...] | [...] |
| Nút 4 (D10) | [...] | [...] | [...] |
| Nút USER (PC13) | [...] | [...] | [...] |

### 2.2 Máy trạng thái chuyển chế độ

> **[Hướng dẫn]** Vẽ máy trạng thái ở mức cao nhất, mỗi trạng thái là một chế độ lớn. Ghi rõ sự kiện (nút nhấn, nhấn giữ, timeout…) trên mỗi cung chuyển.

| `[Chèn sơ đồ máy trạng thái chuyển chế độ]` |
| :---: |
| *Hình 2.1: Máy trạng thái chuyển đổi giữa các chế độ* |

| Chế độ hiện tại | Sự kiện | Chế độ kế tiếp | Hành động khi chuyển |
| :--- | :--- | :--- | :--- |
| `AUTOMATIC` | [...] | `MANUAL` | [...] |
| `MANUAL` | [...] | `TUNING` | [...] |
| `TUNING` | [...] | `AUTOMATIC` | [...] |
| [...] | [...] | [...] | [...] |

### 2.3 Phân tích chuyển đổi giữa các chế độ lớn

> **[Hướng dẫn]** Đây là phần trọng tâm của báo cáo. Với mỗi cung chuyển giữa các chế độ lớn (ví dụ: từ tự động sang bằng tay), giải thích kỹ:
> 1. Trạng thái đèn của 2 tuyến ngay sau khi chuyển;
> 2. Các software timer và task trong scheduler được thêm/xóa/khởi tạo lại như thế nào;
> 3. Các biến đếm thời gian được xử lý ra sao;
> 4. Nội dung hiển thị trên LCD thay đổi thế nào;
> 5. Cách hệ thống đảm bảo an toàn (không để 2 tuyến cùng đèn Xanh).

#### 2.3.1 Từ chế độ tự động sang chế độ bằng tay
`[Nội dung]`

#### 2.3.2 Từ chế độ bằng tay sang chế độ chỉnh thời gian
`[Nội dung]`

#### 2.3.3 Từ chế độ chỉnh thời gian về chế độ tự động
> **[Hướng dẫn]** Giải thích cách kiểm tra tính hợp lệ của thời gian mới (ví dụ: ràng buộc giữa thời gian Đỏ, Xanh, Vàng) và cách áp dụng thời gian mới vào chu kỳ tự động.

`[Nội dung]`

---

## 3. Hiện thực dự án

### 3.1 Kết nối phần cứng

> **[Hướng dẫn]** Tra cứu schematic của mạch XNUCLEO-F103RB để điền chân STM32 tương ứng với từng chân Arduino. Trình bày mã nguồn cấu hình GPIO (trích từ `MX_GPIO_Init` hoặc file `.ioc`).

| Thiết bị | Chân Arduino | Chân STM32 | Chế độ GPIO | Tên (User Label) |
| :--- | :---: | :---: | :--- | :--- |
| Đèn giao thông 1 | D3 | PB3 | Output Push-Pull | `TL1_A` |
| Đèn giao thông 1 | D4 | PB5 | Output Push-Pull | `TL1_B` |
| Đèn giao thông 2 | D5 | PB4 | Output Push-Pull | `TL2_A` |
| Đèn giao thông 2 | D6 | PB10 | Output Push-Pull | `TL2_B` |
| Nút nhấn 1, 2 | D7, D8 | PA8, PA9 | Input, No Pull (`GPIO_NOPULL`) | `BTN_1`, `BTN_2` |
| Nút nhấn 3, 4 | D9, D10 | PC7, PB6 | Input, No Pull (`GPIO_NOPULL`) | `BTN_3`, `BTN_4` |
| LED trên mạch | – | PA5, PC9 | Output PP (PA5; PC9 chưa cấu hình trong `.ioc`) | `LD2 [Green Led]` |
| Nút USER | – | PC13 | Input / EXTI Rising (`GPIO_MODE_IT_RISING`, `GPIO_NOPULL`) | `B1 [Blue PushButton]` |
| DHT20, LCD (I2C) | Khe I2C | PB8 (SCL), PB9 (SDA) | I2C1 | [Địa chỉ: 0x.., 0x..] |

> **[Hướng dẫn]** Trình bày kết quả kiểm thử để xác định tổ hợp 2 tín hiệu điều khiển mỗi module đèn.

| Tín hiệu 1 | Tín hiệu 2 | Trạng thái đèn |
| :---: | :---: | :--- |
| 0 | 0 | [...] |
| 0 | 1 | [...] |
| 1 | 0 | [...] |
| 1 | 1 | [...] |

```c
/* Trích đoạn cấu hình GPIO (main.c – MX_GPIO_Init) */
static void MX_GPIO_Init(void) {
    // TODO: dán mã nguồn của nhóm
}
```

### 3.2 Hiện thực scheduler

#### 3.2.1 Lựa chọn cấu trúc dữ liệu

> **[Hướng dẫn]** Trình bày lựa chọn Array hay Linked List, so sánh ưu/nhược điểm và lý do lựa chọn. Giải thích cách tổ chức danh sách task (ví dụ: sắp xếp theo Delay tương đối) để `SCH_Update` đạt $O(1)$.

```c
typedef struct {
    void   (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint8_t  RunMe;
    uint32_t TaskID;
} sTask;

// TODO: khai báo cấu trúc dữ liệu của nhóm
```

#### 3.2.2 Hiện thực các hàm

> **[Hướng dẫn]** Với mỗi hàm, trình bày mã nguồn và giải thích giải thuật. Riêng `SCH_Add_Task` cần giải thích cách chèn task vào đúng vị trí và cập nhật Delay tương đối của các task phía sau; `SCH_Dispatch_Tasks` cần giải thích cách xử lý one-shot task (`Period = 0`) và task tuần hoàn.

| Hàm | Độ phức tạp | Giải thích |
| :--- | :---: | :--- |
| `SCH_Init` | [...] | [...] |
| `SCH_Add_Task` | [$O(n)$] | [...] |
| `SCH_Delete_Task` | [...] | [...] |
| `SCH_Update` | $O(1)$ | [...] |
| `SCH_Dispatch_Tasks` | [...] | [...] |

```c
void SCH_Update(void) {
    // TODO: dán mã nguồn của nhóm
}
```

#### 3.2.3 Danh sách task trong hệ thống

| Task | Delay (ms) | Period (ms) | Mô tả |
| :--- | :---: | :---: | :--- |
| `[button_reading]` | [...] | [10] | [Đọc trạng thái nút nhấn] |
| `[fsm_run]` | [...] | [...] | [...] |
| `[dht20_read]` | [...] | [...] | [...] |
| `[lcd_update]` | [...] | [...] | [...] |
| `[one-shot task]` | [...] | 0 | [...] |

> **[Hướng dẫn]** Nêu chu kỳ ngắt timer (tick) dùng cho `SCH_Update` và cách tính Prescaler/Counter Period tương ứng.

### 3.3 Hiện thực các module phụ trợ

> **[Hướng dẫn]** Mỗi module trình bày: chức năng, giao diện hàm (API) trong file `.h`, giải thích phần hiện thực quan trọng. Đây thường là các module phụ thuộc phần cứng.

#### 3.3.1 Software Timer
`[Nội dung]`

#### 3.3.2 Button
> **[Hướng dẫn]** Giải thích cơ chế chống dội (debounce), phát hiện nhấn giữ (long press) nếu có.

`[Nội dung]`

#### 3.3.3 Module điều khiển đèn giao thông
`[Nội dung]`

#### 3.3.4 DHT20 và LCD (I2C)
> **[Hướng dẫn]** Trình bày địa chỉ I2C, trình tự giao tiếp đọc dữ liệu DHT20, công thức chuyển đổi nhiệt độ/độ ẩm, và các hàm hiển thị LCD.

`[Nội dung]`

| Module | File | Các hàm chính (API) |
| :--- | :--- | :--- |
| Software Timer | `software_timer.h` / `.c` | [...] |
| Button | `button.h` / `.c` | [...] |
| Traffic light | `[...].h` / `.c` | [...] |
| DHT20 | `[...].h` / `.c` | [...] |
| LCD | `[...].h` / `.c` | [...] |

### 3.4 Thiết kế máy trạng thái

> **[Hướng dẫn]** Vẽ chi tiết từng máy trạng thái. Mỗi trạng thái ghi rõ trạng thái đèn của 2 tuyến; mỗi cung ghi rõ sự kiện và hành động. Kèm bảng chuyển trạng thái.

#### 3.4.1 Máy trạng thái chế độ tự động

| `[Chèn sơ đồ máy trạng thái chế độ tự động]` |
| :---: |
| *Hình 3.1: Máy trạng thái chế độ tự động* |

| Trạng thái | Tuyến 1 | Tuyến 2 | Sự kiện | Trạng thái kế |
| :--- | :---: | :---: | :--- | :--- |
| `[RED1_GREEN2]` | Đỏ | Xanh | `[timeout]` | `[RED1_AMBER2]` |
| [...] | [...] | [...] | [...] | [...] |

#### 3.4.2 Máy trạng thái chế độ bằng tay

| `[Chèn sơ đồ máy trạng thái chế độ bằng tay]` |
| :---: |
| *Hình 3.2: Máy trạng thái chế độ bằng tay* |

#### 3.4.3 Máy trạng thái chế độ chỉnh thời gian

| `[Chèn sơ đồ máy trạng thái chế độ chỉnh thời gian]` |
| :---: |
| *Hình 3.3: Máy trạng thái chế độ chỉnh thời gian* |

### 3.5 Hiện thực máy trạng thái

> **[Hướng dẫn]** Trình bày mã nguồn các file `fsm_*.c` và giải thích. Chứng minh rằng máy trạng thái không chứa lệnh truy xuất phần cứng – mọi thao tác điều khiển đèn, đọc nút, hiển thị LCD đều gọi qua module ở mục 3.3. Trình bày quy ước đặt tên file, hàm, biến mà nhóm sử dụng.

```c
/* fsm_automatic.c */
#include "fsm_automatic.h"

void fsm_automatic_run(void) {
    switch (status) {
    case INIT:
        // TODO
        break;
    // ...
    default:
        break;
    }
}
```

---

## 4. Tổng kết

### 4.1 Kết quả đạt được

| STT | Yêu cầu | Mức độ | Ghi chú |
| :---: | :--- | :---: | :--- |
| 1 | Scheduler $O(1)$, đầy đủ Add/Delete/Update/Dispatch | [Hoàn thành / Một phần / Chưa] | [...] |
| 2 | Hỗ trợ one-shot task | [...] | [...] |
| 3 | Chế độ tự động | [...] | [...] |
| 4 | Chế độ bằng tay | [...] | [...] |
| 5 | Chế độ chỉnh thời gian Đỏ – Xanh – Vàng | [...] | [...] |
| 6 | Hiển thị nhiệt độ, độ ẩm trên LCD | [...] | [...] |
| 7 | Máy trạng thái độc lập với phần cứng | [...] | [...] |

### 4.2 Hạn chế và hướng phát triển
`[Nội dung]`

### 4.3 Phân công và đóng góp
> **[Hướng dẫn]** Mô tả cụ thể phần việc của từng thành viên; phần trăm đóng góp phải khớp với bảng ở trang bìa và lịch sử commit trên GitHub.

`[Nội dung]`

---

## 5. Hướng dẫn sử dụng mã nguồn

### 5.1 Cấu trúc thư mục

```text
<ten-repo>/
├── Core/
│   ├── Inc/   global.h, software_timer.h, button.h, scheduler.h,
│   │          fsm_automatic.h, fsm_manual.h, fsm_tuning.h, ...
│   └── Src/   global.c, software_timer.c, button.c, scheduler.c,
│              fsm_automatic.c, fsm_manual.c, fsm_tuning.c, ...
├── <ten-du-an>.ioc
└── README.md
```

> **[Hướng dẫn]** Cập nhật đúng theo cấu trúc thực tế của repo nhóm.

### 5.2 Build và nạp chương trình

1. Clone mã nguồn:
   ```bash
   git clone https://github.com/<tai-khoan>/<ten-repo>.git
   ```
2. Mở **STM32CubeIDE** $\rightarrow$ **File** $\rightarrow$ **Open Projects from File System** $\rightarrow$ chọn thư mục dự án.
3. Kiểm tra cấu hình: board `NUCLEO-F103RB`, **SYS** $\rightarrow$ **Debug: Serial Wire**.
4. Build (`Ctrl + B`) và nạp chương trình xuống mạch (**Run**).

### 5.3 Hướng dẫn vận hành

> **[Hướng dẫn]** Mô tả cách thao tác với hệ thống sau khi nạp: trạng thái khởi động, các nút cần nhấn để chuyển chế độ và chỉnh thời gian. Có thể kèm link video demo.

- **Link video demo (nếu có):** `[https://...]`

---

## Tài liệu tham khảo

1. `[Tài liệu 1]`
2. `[Tài liệu 2]`