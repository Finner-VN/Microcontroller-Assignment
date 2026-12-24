# Hệ thống đèn giao thông 2 tuyến đường trên mạch XNUCLEO-F103RB

Bài tập lớn môn Vi xử lý – Vi điều khiển (`CO3009`), Khoa Khoa học và Kỹ thuật Máy tính, Trường Đại học Bách Khoa – ĐHQG TP.HCM.

- Giảng viên hướng dẫn: TS. Lê Trọng Nhân
- Lớp: `TN01`
- Kho mã nguồn: `https://github.com/Finner-VN/Microcontroller-Assignment`

| STT | Họ và tên | MSSV | Nhiệm vụ phụ trách |
| :---: | :--- | :---: | :--- |
| 1 | Nguyễn Thanh Duy | 2410536 | Core, Traffic Control & Integration |
| 2 | Nguyễn Cao Bình | 2410348 | Input, I2C Peripherals & Tuning/UI |

---

## 1. Mô tả dự án

Dự án hiện thực hệ thống điều khiển đèn giao thông cho ngã tư 2 tuyến đường trên nền tảng XNUCLEO-F103RB (STM32F103RB, xung nhịp hệ thống 64 MHz). Phần mềm được thiết kế theo kiến trúc phân lớp, điều phối toàn bộ tác vụ bằng scheduler hợp tác có `SCH_Update()` đạt độ phức tạp $O(1)$ (tick 10 ms từ ngắt `TIM2`), hỗ trợ one-shot task và tách biệt hoàn toàn giữa tầng phần cứng/driver với tầng máy trạng thái (FSM).

![Sơ đồ khối hệ thống](docs/diagrams/system_block_diagram.png)

### Các chức năng chính

- Chế độ tự động (`MODE_AUTOMATIC`): hai tuyến luân phiên 4 pha an toàn (`RED1_GREEN2` → `RED1_AMBER2` → `GREEN1_RED2` → `AMBER1_RED2`) với bộ thời gian mặc định `5 s / 3 s / 2 s`, đồng bộ đèn và bộ đếm ngược từng giây qua `SOFT_TIMER_AUTO_1S`.
- Chế độ bằng tay (`MODE_MANUAL`): cho phép đổi luồng ưu tiên qua pha đệm Vàng bắt buộc (bỏ qua `BUTTON_2` trong lúc đang đèn Vàng), bật/tắt cảnh báo nhấp nháy Vàng 2 Hz và dừng khẩn cấp cả hai tuyến Đỏ.
- Chế độ chỉnh thời gian (`MODE_TUNING`): điều chỉnh giá trị nháp cho Đỏ – Xanh – Vàng trong khoảng `[1, 99]` giây (nhấn đơn hoặc nhấn giữ lặp mỗi 1 s), chỉ lưu khi thỏa ràng buộc $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$ và hiển thị cảnh báo `ERR: R!=G+A!` trên LCD nếu không hợp lệ.
- Giám sát môi trường (DHT20 & LCD 16×2 I2C): đọc cảm biến DHT20 mỗi 2000 ms theo cơ chế 2 pha không chặn bằng one-shot task (chờ 80 ms), cập nhật nhiệt độ/độ ẩm và trạng thái đèn lên LCD mỗi 200 ms không dùng `HAL_Delay()`.

### Kết nối phần cứng

| Thiết bị | Chân Arduino | Chân STM32 | Chế độ GPIO | Tên (User Label) |
| :--- | :---: | :---: | :--- | :--- |
| Đèn giao thông 1 | D3 | PB3 | Output Push-Pull | `TL1_A` |
| Đèn giao thông 1 | D4 | PB5 | Output Push-Pull | `TL1_B` |
| Đèn giao thông 2 | D5 | PB4 | Output Push-Pull | `TL2_A` |
| Đèn giao thông 2 | D6 | PB10 | Output Push-Pull | `TL2_B` |
| Nút nhấn 1, 2 | D7, D8 | PA8, PA9 | Input, Pull-up (`GPIO_PULLUP`) | `BTN_1`, `BTN_2` |
| Nút nhấn 3, 4 | D9, D10 | PC7, PB6 | Input, Pull-up (`GPIO_PULLUP`) | `BTN_3`, `BTN_4` |
| LED trên mạch | – | PA5 | Output Push-Pull | `LD2 [Green Led]` |
| Nút USER | – | PC13 | Input / EXTI Rising (`GPIO_NOPULL`) | `B1 [Blue PushButton]` |
| DHT20, LCD (I2C) | Khe I2C | PB8 (SCL), PB9 (SDA) | I2C1 (100 kHz, Remap, AF Open-Drain) | DHT20: `0x38`<br>LCD: tự dò `0x20–0x27` / `0x39–0x3F` |

Bảng mã 2 tín hiệu điều khiển mỗi module đèn giao thông:

| `TLx_A` | `TLx_B` | Trạng thái đèn |
| :---: | :---: | :--- |
| 0 | 0 | Tắt (`LIGHT_OFF`) |
| 0 | 1 | Vàng (`LIGHT_AMBER`) |
| 1 | 0 | Xanh (`LIGHT_GREEN`) |
| 1 | 1 | Đỏ (`LIGHT_RED`) |

---

## 2. Cấu trúc thư mục

```text
Microcontroller-Assignment/
├── TrafficLight_F103RB/
│   └── trafficLight/
│       ├── Core/
│       │   ├── Inc/
│       │   │   ├── main.h, global.h, sch_port.h, timer_callback.h
│       │   │   ├── scheduler.h, software_timer.h, button.h, traffic_light.h
│       │   │   ├── dht20.h, lcd.h
│       │   │   ├── fsm_automatic.h, fsm_manual.h, fsm_tuning.h, mode_manager.h
│       │   │   └── stm32f1xx_hal_conf.h, stm32f1xx_it.h
│       │   └── Src/
│       │       ├── main.c, global.c, timer_callback.c
│       │       ├── scheduler.c, software_timer.c, button.c, traffic_light.c
│       │       ├── dht20.c, lcd.c
│       │       ├── fsm_automatic.c, fsm_manual.c, fsm_tuning.c, mode_manager.c
│       │       └── stm32f1xx_hal_msp.c, stm32f1xx_it.c, system_stm32f1xx.c
│       ├── Drivers/
│       ├── STM32F103RBTX_FLASH.ld
│       └── trafficLight.ioc
├── docs/
│   ├── Phan_Cong.md
│   ├── Template_Report_BTL_CO3009.md
│   ├── ThongBao_BTL_CO3009/
│   ├── images/
│   │   └── HeThongDenGiaoThong.jpg
│   └── diagrams/
│       ├── system_block_diagram.drawio / .png
│       ├── fsm_mode.drawio / .png
│       ├── fsm_automatic.drawio / .png
│       ├── fsm_manual.drawio / .png
│       └── fsm_tuning.drawio / .png
├── Template_Report_BTL_CO3009.docx
├── ThongBao_BTL_CO3009.docx
└── README.md
```

---

## 3. Hướng dẫn build và nạp chương trình

Yêu cầu: STM32CubeIDE, mạch XNUCLEO-F103RB (STM32F103RB) và cáp nạp/ST-Link tích hợp.

1. Clone kho mã nguồn:
   ```bash
   git clone https://github.com/Finner-VN/Microcontroller-Assignment.git
   ```
2. Mở STM32CubeIDE → File → Open Projects from File System → chọn thư mục `TrafficLight_F103RB/trafficLight`.
3. Kiểm tra cấu hình trong `trafficLight.ioc`:
   - Board `NUCLEO-F103RB`, SYS → Debug: Serial Wire.
   - `I2C1` remap `PB8` (SCL) / `PB9` (SDA), tốc độ 100 kHz.
   - `TIM2` với clock 64 MHz, `PSC = 6399`, `ARR = 99` (ngắt chu kỳ 10 ms), bật NVIC `TIM2_IRQn`.
   - `BTN_1..4` (`PA8, PA9, PC7, PB6`) cấu hình Input Pull-up (`GPIO_PULLUP`).
4. Build dự án (`Ctrl + B`) và nạp chương trình xuống mạch (Run).

---

## 4. Hướng dẫn vận hành

Khi cấp nguồn hoặc reset, hệ thống khởi động ở `MODE_AUTOMATIC` (`AUTO_RED1_GREEN2`) với thời gian mặc định `time_red = 5 s`, `time_green = 3 s`, `time_amber = 2 s`. Dòng 0 của LCD hiển thị chế độ cùng trạng thái và số đếm ngược 2 tuyến (`AUTO 1:R05 2:G03`), dòng 1 hiển thị nhiệt độ và độ ẩm từ DHT20.

| Nút nhấn | `MODE_AUTOMATIC` | `MODE_MANUAL` | `MODE_TUNING` |
| :--- | :--- | :--- | :--- |
| `BUTTON_1` (D7 / `PA8`) | Sang `MODE_MANUAL` | Sang `MODE_TUNING` | Hủy chỉnh sửa (không lưu) và về `MODE_AUTOMATIC` |
| `BUTTON_2` (D8 / `PA9`) | Không tác dụng | Đổi luồng ưu tiên qua pha đệm Vàng bắt buộc | Đổi mục chỉnh (`TUNE_RED` → `TUNE_GREEN` → `TUNE_AMBER` → `TUNE_RED`) |
| `BUTTON_3` (D9 / `PC7`) | Không tác dụng | Bật/tắt nhấp nháy Vàng 2 tuyến (2 Hz) | Tăng giá trị nháp (+1 s, nhấn giữ lặp mỗi 1 s, quay vòng `99 → 1`) |
| `BUTTON_4` (D10 / `PB6`) | Không tác dụng | Dừng khẩn cấp 2 tuyến Đỏ (`MAN_ALL_RED`) | Giảm giá trị nháp (-1 s, nhấn giữ lặp mỗi 1 s, quay vòng `1 → 99`) |
| `BUTTON_USER` (`PC13`) | Reset chu trình về đầu pha `AUTO_RED1_GREEN2` | Quay nhanh về `MODE_AUTOMATIC` | Xác nhận lưu (nếu hợp lệ `[1, 99]` và `R = G + A`) và về `MODE_AUTOMATIC` |

### Cơ chế an toàn chính

- Bảo vệ 2 lớp chống hai tuyến cùng bật đèn Xanh (tại tầng FSM và driver `traffic_light.c`).
- Trong `MODE_MANUAL`, các pha đệm Vàng bỏ qua `BUTTON_2` để tránh chuyển đột ngột từ Xanh sang Đỏ.
- Trong `MODE_TUNING`, cả hai tuyến giữ trạng thái Đỏ và giá trị chỉ được ghi nhận khi thỏa `[1, 99]` giây cùng ràng buộc $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$. Nếu không hợp lệ, hệ thống giữ nguyên bộ thời gian cũ và báo `ERR: R!=G+A!` trên LCD trong 1,2 s.

- Ảnh hệ thống phần cứng hoàn chỉnh: [HeThongDenGiaoThong.jpg](docs/images/HeThongDenGiaoThong.jpg)
- Video demo: https://drive.google.com/drive/folders/122mFkETYdqEhC4mXmMMyDVVjOEYvZPH_?usp=sharing

---

## 5. Tài liệu và sơ đồ thiết kế

- Báo cáo Word: [Template_Report_BTL_CO3009.docx](Template_Report_BTL_CO3009.docx)
- Bản Markdown báo cáo: [Template_Report_BTL_CO3009.md](docs/Template_Report_BTL_CO3009.md)
- Phân công công việc: [Phan_Cong.md](docs/Phan_Cong.md)
- Các sơ đồ thiết kế (Draw.io & PNG):
  - Sơ đồ khối hệ thống: [system_block_diagram.png](docs/diagrams/system_block_diagram.png) ([nguồn](docs/diagrams/system_block_diagram.drawio))
  - Máy trạng thái chuyển chế độ: [fsm_mode.png](docs/diagrams/fsm_mode.png) ([nguồn](docs/diagrams/fsm_mode.drawio))
  - Máy trạng thái tự động: [fsm_automatic.png](docs/diagrams/fsm_automatic.png) ([nguồn](docs/diagrams/fsm_automatic.drawio))
  - Máy trạng thái bằng tay: [fsm_manual.png](docs/diagrams/fsm_manual.png) ([nguồn](docs/diagrams/fsm_manual.drawio))
  - Máy trạng thái chỉnh thời gian: [fsm_tuning.png](docs/diagrams/fsm_tuning.png) ([nguồn](docs/diagrams/fsm_tuning.drawio))
