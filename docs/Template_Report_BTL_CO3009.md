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
| 1 | Nguyễn Thanh Duy | [MSSV] | [Nhóm] | Core, Traffic Control & Integration | [..]% |
| 2 | Nguyễn Cao Bình | [MSSV] | [Nhóm] | Input, I2C Peripherals & Tuning/UI | [..]% |

### MÃ NGUỒN DỰ ÁN

| Thông tin | Chi tiết |
| :--- | :--- |
| **Link GitHub dự án** | `https://github.com/Finner-VN/Microcontroller-Assignment` |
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

Dự án hiện thực **hệ thống điều khiển đèn giao thông cho ngã tư 2 tuyến đường** trên nền tảng vi điều khiển **XNUCLEO-F103RB (STM32F103RB, xung nhịp hệ thống 64 MHz)**. Hệ thống sử dụng kiến trúc phân lớp rõ ràng, toàn bộ tác vụ được điều phối bởi **Scheduler hợp tác đạt độ phức tạp $O(1)$** (chu kỳ tick 10 ms từ ngắt `TIM2`), tách biệt hoàn toàn giữa tầng phần cứng/driver và tầng máy trạng thái (FSM).

Các thiết bị ngoại vi sử dụng gồm:
- **2 module đèn giao thông 2 tín hiệu** (`D3–D4` / `PB3, PB5` và `D5–D6` / `PB4, PB10`), cho 4 trạng thái: Đỏ, Xanh, Vàng, Tắt.
- **4 nút nhấn rời** (`D7–D10` / `PA8, PA9, PC7, PB6`) và **1 nút `USER`** tích hợp sẵn trên board (`PC13`).
- **Cảm biến nhiệt độ – độ ẩm DHT20** (địa chỉ 7-bit `0x38`) đọc theo cơ chế 2 pha không chặn qua **one-shot task** trên `I2C1` (`PB8` SCL / `PB9` SDA).
- **Màn hình LCD 16×2 I2C (PCF8574)** tự dò địa chỉ trong dải `0x20–0x27` / `0x39–0x3F`, cập nhật tập trung mỗi 200 ms không dùng `HAL_Delay()`.

![Hình 1.1: Hệ thống phần cứng hoàn chỉnh](images/HeThongDenGiaoThong.jpg)

*Hình 1.1: Hệ thống phần cứng hoàn chỉnh*

### 1.2 Các chức năng của hệ thống

| STT | Chức năng | Mô tả | Thao tác / Nút nhấn |
| :---: | :--- | :--- | :--- |
| 1 | Chế độ tự động (`MODE_AUTOMATIC`) | Hai tuyến luân phiên 4 pha an toàn theo `time_red`, `time_green`, `time_amber` (mặc định `5s / 3s / 2s`); đồng bộ đèn và đếm ngược từng giây bằng `SOFT_TIMER_AUTO_1S`. | `BUTTON_USER`: reset chu trình về `AUTO_RED1_GREEN2`. `BUTTON_1`: sang `MANUAL`. |
| 2 | Chế độ bằng tay (`MODE_MANUAL`) | Chuyển luồng ưu tiên có **pha đệm Vàng bắt buộc** (bỏ qua `BUTTON_2` trong lúc đang đèn Vàng để chống nhảy cóc); hỗ trợ dừng khẩn cấp `ALL_RED` và cảnh báo nhấp nháy Vàng 2 Hz. | `BUTTON_2`: đổi pha. `BUTTON_3`: bật/tắt nhấp nháy Vàng. `BUTTON_4`: `ALL_RED`. `BUTTON_USER`: về `AUTO`. `BUTTON_1`: sang `TUNING`. |
| 3 | Chế độ chỉnh thời gian (`MODE_TUNING`) | Chỉnh giá trị nháp cho Đỏ – Xanh – Vàng trong `[1, 99]` giây (nhấn đơn hoặc nhấn giữ lặp mỗi 1 s), kiểm tra ràng buộc $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$ trước khi lưu; báo lỗi `ERR: R!=G+A!` trên LCD nếu không hợp lệ. | `BUTTON_2`: đổi mục (`RED → GREEN → AMBER`). `BUTTON_3`: +1 s. `BUTTON_4`: -1 s. `BUTTON_USER`: lưu & về `AUTO`. `BUTTON_1`: hủy & về `AUTO`. |
| 4 | Hiển thị môi trường (DHT20 & LCD I2C) | Đọc DHT20 mỗi 2000 ms (2 pha, chờ 80 ms bằng one-shot task) và hiển thị nhiệt độ/độ ẩm, trạng thái đèn, bộ đếm ngược lên LCD 16×2 mỗi 200 ms bằng kỹ thuật ghi đè 16 cột không chặn. | Tự động cập nhật định kỳ theo lịch scheduler. |
| 5 | An toàn & Chẩn đoán phần cứng *(mở rộng)* | Bảo vệ 2 lớp chống hai tuyến cùng Xanh (tại FSM và `traffic_light.c`); tự phát hiện sự hiện diện của DHT20 và tự dò địa chỉ LCD qua `HAL_I2C_IsDeviceReady()` để không treo khi thiếu thiết bị I2C. | Tự động thực thi. |

### 1.3 Sơ đồ khối hệ thống

![Hình 1.2: Sơ đồ khối kiến trúc phân lớp hệ thống](diagrams/system_block_diagram.png)

*Hình 1.2: Sơ đồ khối kiến trúc phân lớp hệ thống ([nguồn Draw.io](diagrams/system_block_diagram.drawio))*

---

## 2. Thiết kế dự án

### 2.1 Tổng quan các chế độ hoạt động

Hệ thống hoạt động theo 3 chế độ lớn được quản lý qua biến dùng chung `system_mode` (`SystemMode_t` trong `global.h`):

- **`MODE_AUTOMATIC` (Chế độ tự động):** Hai tuyến đèn Đỏ – Xanh – Vàng luân phiên theo 4 pha an toàn (`RED1_GREEN2` → `RED1_AMBER2` → `GREEN1_RED2` → `AMBER1_RED2`). LCD hiển thị đếm ngược từng giây của 2 tuyến cùng nhiệt độ/độ ẩm từ DHT20.
- **`MODE_MANUAL` (Chế độ bằng tay):** Cho phép người vận hành chủ động đổi luồng ưu tiên (luôn đi qua pha đệm Vàng an toàn), bật cảnh báo nhấp nháy Vàng 2 tuyến (2 Hz), hoặc dừng khẩn cấp Đỏ 2 tuyến.
- **`MODE_TUNING` (Chế độ chỉnh thời gian):** Gồm 3 trạng thái chỉnh tường minh (`TUNE_RED`, `TUNE_GREEN`, `TUNE_AMBER`), cho phép tăng/giảm giá trị nháp trong khoảng `[1, 99]` giây (hỗ trợ nhấn đơn và nhấn giữ), kiểm tra ràng buộc $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$ khi xác nhận lưu và báo lỗi `ERR: R!=G+A!` trên LCD nếu nhập sai.

**Trạng thái khởi động sau khi cấp nguồn/reset:** Hệ thống vào `MODE_AUTOMATIC` ở pha khởi tạo `AUTO_INIT` rồi chuyển ngay sang `AUTO_RED1_GREEN2` với bộ thời gian mặc định trong `global.c`: `time_red = 5 s`, `time_green = 3 s`, `time_amber = 2 s` (thỏa mãn $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$).

| Nút nhấn | Chế độ tự động (`MODE_AUTOMATIC`) | Chế độ bằng tay (`MODE_MANUAL`) | Chế độ chỉnh thời gian (`MODE_TUNING`) |
| :--- | :--- | :--- | :--- |
| Nút 1 (D7 / `PA8` – `BUTTON_1`) | Chuyển sang `MODE_MANUAL` | Chuyển sang `MODE_TUNING` | Hủy chỉnh sửa (không lưu) và quay về `MODE_AUTOMATIC` |
| Nút 2 (D8 / `PA9` – `BUTTON_2`) | Không tác dụng | Chuyển luồng ưu tiên qua pha đệm Vàng (`RED1_GREEN2 → RED1_AMBER2 → GREEN1_RED2 → AMBER1_RED2 → RED1_GREEN2`) | Chuyển mục đang chỉnh (`TUNE_RED → TUNE_GREEN → TUNE_AMBER → TUNE_RED`) |
| Nút 3 (D9 / `PC7` – `BUTTON_3`) | Không tác dụng | Bật/tắt cảnh báo nhấp nháy Vàng 2 tuyến (`MAN_BLINK_AMBER`, 2 Hz) | Tăng thời gian nháp (+1 s; nhấn giữ lặp mỗi 1 s; quay vòng `99 → 1`) |
| Nút 4 (D10 / `PB6` – `BUTTON_4`) | Không tác dụng | Dừng khẩn cấp 2 tuyến Đỏ (`MAN_ALL_RED`) | Giảm thời gian nháp (-1 s; nhấn giữ lặp mỗi 1 s; quay vòng `1 → 99`) |
| Nút USER (`PC13` – `BUTTON_USER`) | Reset chu trình tự động về đầu pha `AUTO_RED1_GREEN2` | Quay nhanh về `MODE_AUTOMATIC` | Xác nhận lưu thời gian mới (nếu hợp lệ `[1, 99]` và $R = G + A$) và về `MODE_AUTOMATIC` |

### 2.2 Máy trạng thái chuyển chế độ

![Hình 2.1: Máy trạng thái chuyển đổi giữa các chế độ](diagrams/fsm_mode.png)

*Hình 2.1: Máy trạng thái chuyển đổi giữa các chế độ ([nguồn Draw.io](diagrams/fsm_mode.drawio))*

| Chế độ hiện tại | Sự kiện | Chế độ kế tiếp | Hành động khi chuyển |
| :--- | :--- | :--- | :--- |
| `MODE_AUTOMATIC` | `isButtonPressed(BUTTON_1)` | `MODE_MANUAL` | Hủy/reset `SOFT_TIMER_AUTO_PHASE`, `SOFT_TIMER_AUTO_1S`, `SOFT_TIMER_BLINK`; đưa đèn về trạng thái an toàn (`MAN_INIT`); reset `counter_lane1/2 = 0`; đặt `system_mode = MODE_MANUAL`; nạp `SOFT_TIMER_MODE_TIMEOUT` nếu bật auto-return. |
| `MODE_MANUAL` | `isButtonPressed(BUTTON_1)` | `MODE_TUNING` | Gọi `fsm_manual_exit()`; đưa đèn về `traffic_all_red()`; đặt `system_mode = MODE_TUNING`; gọi `fsm_tuning_enter()` (nạp bản sao `draft_red/green/amber` từ `time_red/green/amber`, xóa cờ nút cũ `BUTTON_2/3/4`). |
| `MODE_MANUAL` | `isButtonPressed(BUTTON_USER)` hoặc `SOFT_TIMER_MODE_TIMEOUT` hết hạn *(tùy chọn)* | `MODE_AUTOMATIC` | Gọi `fsm_manual_exit()`, reset `SOFT_TIMER_BLINK` và `SOFT_TIMER_MODE_TIMEOUT`; đặt `system_mode = MODE_AUTOMATIC`; gọi `fsm_automatic_init()` (bắt đầu lại từ `AUTO_INIT`). |
| `MODE_TUNING` | `isButtonPressed(BUTTON_USER)` *(xác nhận)* hoặc `isButtonPressed(BUTTON_1)` *(hủy)* | `MODE_AUTOMATIC` | Gọi `fsm_tuning_exit(confirm)` (`1` nếu `BUTTON_USER`, `0` nếu `BUTTON_1`): chỉ lưu `time_red/green/amber` khi `confirm == 1` và hợp lệ (`[1, 99]`, $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$); nếu sai thì giữ giá trị cũ và bật `TUNING_STATUS_INVALID` để LCD báo `ERR: R!=G+A!`. Reset `SOFT_TIMER_BLINK`, `SOFT_TIMER_MODE_TIMEOUT`; đặt `system_mode = MODE_AUTOMATIC`; gọi `fsm_automatic_init()`. |

### 2.3 Phân tích chuyển đổi giữa các chế độ lớn

Trong toàn bộ hệ thống, giao diện LCD được cập nhật tập trung qua task định kỳ `lcd_update()` (đọc trực tiếp `system_mode`, `lane1_state`, `lane2_state`, `counter_lane1`, `counter_lane2`, `tuning_target`, `tuning_value`, `dht20_data` từ `global.h`), nhờ đó các FSM không gọi trực tiếp API `lcd_*` hay `HAL_*`. Việc đảm bảo an toàn **không bao giờ để 2 tuyến cùng bật đèn Xanh** được thực thi theo **2 lớp độc lập**:
1. **Lớp FSM:** Thiết kế chuyển trạng thái chỉ dùng các tổ hợp hợp lệ và luôn có pha đệm Vàng/Đỏ khi đổi luồng ưu tiên.
2. **Lớp Driver (`traffic_light.c`):** `traffic_set()` tự động chuyển tuyến đối diện về `LIGHT_RED` trước khi bật `LIGHT_GREEN`, còn `traffic_set_both()` từ chối tổ hợp `(LIGHT_GREEN, LIGHT_GREEN)` và chuyển sang fallback an toàn `(LIGHT_RED, LIGHT_RED)`; đồng thời luôn ghi tuyến rời `LIGHT_GREEN` trước tuyến vào `LIGHT_GREEN`.

#### 2.3.1 Từ chế độ tự động sang chế độ bằng tay (`MODE_AUTOMATIC` → `MODE_MANUAL`)

1. **Trạng thái đèn của 2 tuyến ngay sau khi chuyển:**
   - Nếu rời `MODE_AUTOMATIC` khi đang ở pha **Vàng** (`AUTO_RED1_AMBER2` hoặc `AUTO_AMBER1_RED2`) hoặc trạng thái không xác định, `fsm_manual_enter()` chuyển thẳng về trạng thái an toàn **`MAN_ALL_RED`** (cả 2 tuyến cùng Đỏ) để xe trong giao lộ thoát hết.
   - Nếu rời `MODE_AUTOMATIC` khi đang ở pha **Xanh** (`AUTO_RED1_GREEN2` hoặc `AUTO_GREEN1_RED2`), `fsm_manual_enter()` giữ nguyên pha Xanh an toàn tương ứng (`MAN_RED1_GREEN2` hoặc `MAN_GREEN1_RED2`) để không cắt đột ngột luồng xe đang lưu thông.
2. **Software timer và task trong scheduler:**
   - Gọi `software_timer_reset(SOFT_TIMER_AUTO_PHASE)`, `software_timer_reset(SOFT_TIMER_AUTO_1S)` và `software_timer_reset(SOFT_TIMER_BLINK)` để đảm bảo timer đếm pha của chế độ tự động không kích hoạt trễ sau khi đã sang `MANUAL`.
   - Các task định kỳ trên scheduler (`software_timer_run`, `button_reading`, `mode_manager_run`, `lcd_update`, `dht20_task_trigger`) giữ nguyên; **không cần xóa/thêm task** vì `mode_manager_run()` điều phối theo `system_mode`, giúp tránh rủi ro tràn mảng task hay lệch lịch.
   - Nếu bật cơ chế tự quay về `AUTOMATIC` khi không thao tác (`MANUAL_IDLE_TIMEOUT_MS > 0`), nạp `software_timer_set(SOFT_TIMER_MODE_TIMEOUT, MANUAL_IDLE_TIMEOUT_MS)`.
3. **Các biến đếm thời gian:**
   - `time_red`, `time_green`, `time_amber` được **giữ nguyên** không bị thay đổi.
   - `counter_lane1`, `counter_lane2` được đặt về `0` (không còn đếm ngược pha tự động).
4. **Nội dung hiển thị trên LCD:**
   - `system_mode` chuyển sang `MODE_MANUAL`; ở chu kỳ `lcd_update()` kế tiếp (200 ms), LCD đổi nhãn chế độ từ `AUTO` sang `MAN`, hiển thị trạng thái đèn hiện tại (`RED`/`GRN`/`AMB`/`BLINK AMB`/`ALL RED`) cùng nhiệt độ và độ ẩm từ `dht20_data`.
5. **Đảm bảo an toàn (không để 2 tuyến cùng Xanh):**
   - Áp dụng cơ chế bảo vệ 2 lớp ở trên; mọi thao tác rời pha Vàng đều đi qua `MAN_ALL_RED`, không tồn tại đường chuyển trực tiếp từ `GREEN1` sang `GREEN2` mà không qua pha đệm.

#### 2.3.2 Từ chế độ bằng tay sang chế độ chỉnh thời gian (`MODE_MANUAL` → `MODE_TUNING`)

1. **Trạng thái đèn của 2 tuyến ngay sau khi chuyển:**
   - Hệ thống gọi `traffic_all_red()` đưa cả 2 tuyến về **Đỏ** an toàn (không giữ đèn Xanh hay nhấp nháy trong lúc người vận hành cấu hình thời gian).
2. **Software timer và task trong scheduler:**
   - Gọi `fsm_manual_exit()` để reset `SOFT_TIMER_AUTO_PHASE`, `SOFT_TIMER_BLINK` và `SOFT_TIMER_MODE_TIMEOUT`; xóa các cờ nút cũ `BUTTON_2/3/4` trong `fsm_tuning_enter()`.
   - Các task định kỳ trên scheduler giữ nguyên; `dht20_task_trigger` và `lcd_update` vẫn chạy lệch pha không chặn bình thường.
3. **Các biến đếm thời gian:**
   - `time_red`, `time_green`, `time_amber` **chưa bị sửa trực tiếp** khi mới vào `MODE_TUNING`.
   - `fsm_tuning_enter()` sao chép giá trị hiện tại sang 3 biến nháp riêng (`draft_red`, `draft_green`, `draft_amber`), đặt `tuning_state = TUNE_RED`, `tuning_target = LIGHT_RED`, `tuning_value = draft_red` và `tuning_status = TUNING_STATUS_IDLE`.
4. **Nội dung hiển thị trên LCD:**
   - `lcd_update()` nhận `system_mode == MODE_TUNING`, ghi đè dòng 0 thành `TUNE:RED  V:05s ` (đệm đủ 16 cột, không gọi `lcd_clear()`).
5. **Đảm bảo an toàn:**
   - Cả 2 tuyến cố định ở `LIGHT_RED` trong suốt quá trình chỉnh; mọi timer nhấp nháy/đếm pha cũ đã được dừng sạch trước khi vào `MODE_TUNING`.

#### 2.3.3 Từ chế độ chỉnh thời gian về chế độ tự động (`MODE_TUNING` → `MODE_AUTOMATIC`)

1. **Kiểm tra hợp lệ & xử lý biến thời gian:**
   - Khi nhấn `BUTTON_1` (hủy): gọi `fsm_tuning_exit(0)`, giữ nguyên bộ thời gian cũ và đặt `tuning_status = TUNING_STATUS_IDLE`.
   - Khi nhấn `BUTTON_USER` (xác nhận): gọi `fsm_tuning_exit(1)`, kiểm tra đồng thời qua `fsm_tuning_is_valid()`:
     - Ngưỡng biên hợp lệ: `TUNING_MIN_SEC = 1` ≤ `draft_red`, `draft_green`, `draft_amber` ≤ `TUNING_MAX_SEC = 99`.
     - Ràng buộc cân bằng chu kỳ: $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$.
   - Nếu **hợp lệ**: cập nhật vào `time_red`, `time_green`, `time_amber` và đặt `tuning_status = TUNING_STATUS_SAVED`.
   - Nếu **không hợp lệ**: tuyệt đối không ghi đè; giữ nguyên bộ thời gian hợp lệ trước đó và đặt `tuning_status = TUNING_STATUS_INVALID`.
2. **Trạng thái đèn của 2 tuyến ngay sau khi chuyển:**
   - `mode_manager_run()` đặt `system_mode = MODE_AUTOMATIC` và gọi `fsm_automatic_init()` để bắt đầu chu trình mới an toàn từ `AUTO_INIT` → `AUTO_RED1_GREEN2` (`traffic_set_both(LIGHT_RED, LIGHT_GREEN)`).
3. **Software timer và task trong scheduler:**
   - Gọi `software_timer_reset(SOFT_TIMER_BLINK)` và `software_timer_reset(SOFT_TIMER_MODE_TIMEOUT)`.
   - Khi vào `AUTO_INIT`, `fsm_automatic_run()` nạp `counter_lane1 = time_red`, `counter_lane2 = time_green` và khởi động `software_timer_set(SOFT_TIMER_AUTO_1S, 1000U)`.
4. **Nội dung hiển thị trên LCD:**
   - `lcd_update()` chuyển dòng 0 về màn hình `AUTO 1:R05 2:G03` theo bộ thời gian đang áp dụng.
   - Nếu `fsm_tuning_get_status() == TUNING_STATUS_INVALID`, dòng 1 tạm thời hiển thị cảnh báo **`ERR: R!=G+A!    `** trong **6 tick** (`6 × 200 ms = 1,2 s`), sau đó tự gọi `fsm_tuning_clear_status()` để trả lại hiển thị nhiệt độ/độ ẩm từ DHT20.
5. **Đảm bảo an toàn:**
   - Nhờ ràng buộc $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$, hai tuyến không bao giờ bị lệch pha gây cùng Xanh ở các chu kỳ tiếp theo; việc khởi động lại từ `AUTO_INIT` đảm bảo timer, đèn và bộ đếm ngược luôn đồng bộ ngay từ giây đầu tiên.

#### 2.3.4 Từ chế độ bằng tay về chế độ tự động (`MODE_MANUAL` → `MODE_AUTOMATIC`)

1. **Sự kiện kích hoạt:** Người vận hành nhấn `BUTTON_USER` (quay nhanh về tự động) hoặc `SOFT_TIMER_MODE_TIMEOUT` hết hạn *(khi bật tùy chọn biên dịch `MANUAL_IDLE_TIMEOUT_MS > 0`)*.
2. **Trạng thái đèn:** Gọi `fsm_automatic_init()` để vào `AUTO_INIT` → `AUTO_RED1_GREEN2` bằng `traffic_set_both(LIGHT_RED, LIGHT_GREEN)`. Nếu đang từ `MAN_GREEN1_RED2`, hàm `traffic_set_both()` đảm bảo tắt `GREEN1` trước khi bật `GREEN2`.
3. **Software timer & task:** Gọi `fsm_manual_exit()`, `software_timer_reset(SOFT_TIMER_BLINK)` và `software_timer_reset(SOFT_TIMER_MODE_TIMEOUT)`; ở `AUTO_INIT`, `fsm_automatic_run()` nạp `SOFT_TIMER_AUTO_1S = 1000U`.
4. **Biến thời gian & LCD:** Giữ nguyên `time_red`, `time_green`, `time_amber`; đặt lại `counter_lane1 = time_red`, `counter_lane2 = time_green` và để `lcd_update()` ghi đè giao diện `AUTO`.
5. **Đảm bảo an toàn:** Nếu rời `MAN_BLINK_AMBER` hoặc `MAN_ALL_RED`, mọi timer nhấp nháy đã bị dừng trước khi `fsm_automatic` ghi trạng thái mới, tránh việc `SOFT_TIMER_BLINK` ghi đè `LIGHT_OFF` vào pha tự động.

---

## 3. Hiện thực dự án

### 3.1 Kết nối phần cứng

| Thiết bị | Chân Arduino | Chân STM32 | Chế độ GPIO | Tên (User Label) |
| :--- | :---: | :---: | :--- | :--- |
| Đèn giao thông 1 | D3 | PB3 | Output Push-Pull | `TL1_A` |
| Đèn giao thông 1 | D4 | PB5 | Output Push-Pull | `TL1_B` |
| Đèn giao thông 2 | D5 | PB4 | Output Push-Pull | `TL2_A` |
| Đèn giao thông 2 | D6 | PB10 | Output Push-Pull | `TL2_B` |
| Nút nhấn 1, 2 | D7, D8 | PA8, PA9 | Input, No Pull (`GPIO_NOPULL`) | `BTN_1`, `BTN_2` |
| Nút nhấn 3, 4 | D9, D10 | PC7, PB6 | Input, No Pull (`GPIO_NOPULL`) | `BTN_3`, `BTN_4` |
| LED trên mạch | – | PA5 | Output Push-Pull (PC9 không sử dụng) | `LD2 [Green Led]` |
| Nút USER | – | PC13 | Input / EXTI Rising (`GPIO_MODE_IT_RISING`, `GPIO_NOPULL`) | `B1 [Blue PushButton]` |
| DHT20, LCD (I2C) | Khe I2C | PB8 (SCL), PB9 (SDA) | I2C1 (100 kHz, Remap, AF Open-Drain) | DHT20: `0x38`; LCD: tự dò `0x20–0x27` / `0x39–0x3F` (mặc định `0x27`) |

> *Cấu hình GPIO:*
> - **`BTN_1..4` & `B1` (`PC13`)** dùng `GPIO_NOPULL` do trên board Nucleo-F103RB và các module nút nhấn rời đã có sẵn điện trở kéo lên ngoài (không bị thả nổi); phần mềm vẫn quét mức chân định kỳ mỗi 10 ms trong `button.c`.
> - **`I2C1` (`PB8/PB9`)** được cấu hình `GPIO_MODE_AF_OD` (Alternate Function Open-Drain) trong `HAL_I2C_MspInit()` (`stm32f1xx_hal_msp.c`) để dùng chung bus I2C với DHT20 và LCD.

Bảng tổ hợp 2 tín hiệu điều khiển mỗi module đèn giao thông đã kiểm chứng thực tế trên mạch (khai báo trong `traffic_light.h`):

| Tín hiệu A (`TLx_A`) | Tín hiệu B (`TLx_B`) | Trạng thái đèn |
| :---: | :---: | :--- |
| 0 (`RESET`) | 0 (`RESET`) | Tắt (`LIGHT_OFF`) |
| 0 (`RESET`) | 1 (`SET`) | Vàng (`LIGHT_AMBER`) |
| 1 (`SET`) | 0 (`RESET`) | Xanh (`LIGHT_GREEN`) |
| 1 (`SET`) | 1 (`SET`) | Đỏ (`LIGHT_RED`) |

```c
/* Trích đoạn cấu hình GPIO (TrafficLight_F103RB/trafficLight/Core/Src/main.c – MX_GPIO_Init) */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, TL2_B_Pin|TL1_A_Pin|TL2_A_Pin|TL1_B_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : TL2_B_Pin TL1_A_Pin TL2_A_Pin TL1_B_Pin */
  GPIO_InitStruct.Pin = TL2_B_Pin|TL1_A_Pin|TL2_A_Pin|TL1_B_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : BTN_3_Pin */
  GPIO_InitStruct.Pin = BTN_3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BTN_3_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : BTN_1_Pin BTN_2_Pin */
  GPIO_InitStruct.Pin = BTN_1_Pin|BTN_2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BTN_4_Pin */
  GPIO_InitStruct.Pin = BTN_4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BTN_4_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}
```

### 3.2 Hiện thực scheduler

#### 3.2.1 Lựa chọn cấu trúc dữ liệu

Nhóm lựa chọn **mảng tĩnh sắp xếp theo thời điểm chạy (`sTask SCH_tasks_G[SCH_MAX_TASKS]` với `SCH_MAX_TASKS = 40U`)** thay vì Linked List động vì các lý do sau:

| Tiêu chí | Mảng tĩnh (đã chọn) | Danh sách liên kết (Linked List) |
| :--- | :--- | :--- |
| Bộ nhớ RAM | Cấp phát tĩnh cố định, không phân mảnh heap, an toàn cho STM32F103RB (20 KB RAM) | Cần cấp phát động (`malloc`/`free`) hoặc memory pool phức tạp hơn |
| Truy cập phần tử đầu | Truy cập trực tiếp `SCH_tasks_G[0]` trong $O(1)$ | Truy cập qua con trỏ `head` trong $O(1)$ |
| Chèn / xóa | Dịch phần tử kề nhau, chi phí rất nhỏ với `SCH_MAX_TASKS = 40` | Cập nhật con trỏ, không cần dịch mảng nhưng tốn thêm RAM cho con trỏ `next` |
| Độ tin cậy thời gian thực | Xác định trước giới hạn bộ nhớ và thời gian chạy tối đa | Dễ gặp lỗi con trỏ treo hoặc rò rỉ bộ nhớ nếu quản lý không chặt |

Mỗi phần tử lưu `Delay` **tương đối** so với task đứng ngay trước nó, đồng thời danh sách luôn được sắp xếp tăng dần theo thời điểm đến hạn. Nhờ vậy, trong ngắt `TIM2`, hàm `SCH_Update()` chỉ cần kiểm tra và giảm `SCH_tasks_G[0].Delay` nên đạt độ phức tạp **$O(1)$**. Các thao tác thay đổi mảng được bảo vệ vùng găng bằng `SCH_Lock()` / `SCH_Unlock()` (lưu và khôi phục `PRIMASK` trong `sch_port.h`, an toàn cho lời gọi lồng nhau).

```c
/* Core/Src/scheduler.c */
typedef struct {
    void     (*pTask)(void);
    uint32_t Delay;   /* Relative delay from the preceding task (in ticks) */
    uint32_t Period;  /* 0 = one-shot task */
    uint8_t  RunMe;   /* Meaningful only for the head task */
    uint32_t TaskID;
} sTask;

static sTask    SCH_tasks_G[SCH_MAX_TASKS]; /* Always sorted by due time */
static uint8_t  SCH_count = 0U;
static uint32_t SCH_next_id = 1U;
```

#### 3.2.2 Hiện thực các hàm

| Hàm | Độ phức tạp | Giải thích |
| :--- | :---: | :--- |
| `SCH_Init` | $O(N_{\max})$ | Khóa ngắt, xóa toàn bộ mảng `SCH_tasks_G` bằng `memset`, đặt lại `SCH_count = 0U` và `SCH_next_id = 1U`. |
| `SCH_Add_Task` | $O(n)$ | Cấp `TaskID` mới (tránh giá trị `NO_TASK_ID = 0U` khi tràn), gọi `Insert()` tìm vị trí chèn sao cho tổng `Delay` các phần tử trước $\le$ `delay` (dùng `<=` giữ thứ tự FIFO khi trùng thời điểm), dịch mảng sang phải, đặt `t->Delay = delay - sum`, trừ bớt `t->Delay` khỏi task kế sau (nếu có). |
| `SCH_Delete_Task` | $O(n)$ | Tìm task theo `TaskID`. Nếu tồn tại, cộng dồn `Delay` còn lại của nó vào phần tử kế tiếp (`SCH_tasks_G[i + 1].Delay += SCH_tasks_G[i].Delay`), cập nhật lại cờ `RunMe` nếu phần tử kế lên đầu mảng và `Delay == 0`, rồi dịch mảng sang trái. |
| `SCH_Update` | $O(1)$ | Gọi trong ngắt `TIM2` mỗi `10 ms`. Chỉ kiểm tra `SCH_count` và phần tử đầu `SCH_tasks_G[0]`: giảm `Delay` nếu `> 0`, bật `RunMe = 1U` khi `Delay == 0`. |
| `SCH_Dispatch_Tasks` | $O(k \cdot n)$ | Vòng lặp trong `while(1)`: sao chép `SCH_tasks_G[0]` dưới vùng khóa ngắt, mở khóa ngắt rồi thực thi `t.pTask()`. Sau khi chạy xong, gọi `SCH_Delete_Task(t.TaskID)`; nếu xóa thành công (task chưa tự xóa chính mình) **và** `t.Period > 0U` thì chèn lại với `delay = t.Period`; ngược lại nếu `t.Period == 0U` (**one-shot task**) thì không chèn lại. |

```c
/* ISR: inspects only the head element -> O(1) (Core/Src/scheduler.c) */
void SCH_Update(void)
{
    if (SCH_count == 0U) {
        return;
    }
    if (SCH_tasks_G[0].Delay > 0U) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0U) {
        SCH_tasks_G[0].RunMe = 1U;
    }
}
```

```c
/* Core/Src/timer_callback.c */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2) {
        SCH_Update();
    }
}
```

#### 3.2.3 Danh sách task trong hệ thống

Các task được đăng ký trong `main()` (`USER CODE BEGIN 2`) theo đơn vị tick `10 ms`:

| Task | Delay (tick / ms) | Period (tick / ms) | Mô tả |
| :--- | :---: | :---: | :--- |
| `software_timer_run` | `0` / 0 ms | `1` / 10 ms | Cập nhật cả 4 kênh `software_timer`. |
| `button_reading` | `0` / 0 ms | `1` / 10 ms | Quét, chống dội 3 mẫu và bắt nhấn đơn/nhấn giữ 5 nút nhấn. |
| `mode_manager_run` | `0` / 0 ms | `1` / 10 ms | Điều phối chuyển chế độ và chạy FSM tương ứng `system_mode`. |
| `lcd_update` | `5` / 50 ms | `20` / 200 ms | Đọc tập trung `global.h`, ghi đè đủ 16 cột cho 2 dòng LCD (không dùng `HAL_Delay()`). |
| `dht20_task_trigger` | `10` / 100 ms | `200` / 2000 ms | Gửi lệnh kích đo DHT20 (`0xAC, 0x33, 0x00`) và đặt one-shot đọc kết quả. |
| `dht20_task_read` *(one-shot)* | `8` / 80 ms *(sau trigger)* | `0` / 0 ms | Đọc 7 byte kết quả nhiệt độ/độ ẩm sau 80 ms, tự xóa sau khi chạy. |

**Tránh va chạm bus `I2C1` bằng lập lịch lệch pha:** Vì `lcd_update` (`P = 20`) và `dht20_task_trigger` (`P = 200`) dùng chung bus `I2C1` với $\gcd(20, 200) = 20$, các thời điểm chạy được chọn lệch số dư modulo 20: `lcd_update` rơi vào tick $\equiv 5 \pmod{20}$, `dht20_task_trigger` rơi vào tick $\equiv 10 \pmod{20}$, và one-shot `dht20_task_read` (+8 tick) rơi vào tick $\equiv 18 \pmod{20}$. Nhờ `5 ≠ 10 ≠ 18 (mod 20)`, hai thiết bị I2C không bao giờ tranh bus trong cùng một tick 10 ms.

**Cấu hình ngắt timer tick (`TIM2`):**
Hệ thống cấu hình `SYSCLK = 64 MHz` (từ `HSI/2 * PLL16`), `APB1 Prescaler = /2` (32 MHz) nên clock cấp cho `TIM2` là $f_{\text{TIM2}} = 64\text{ MHz}$. Trong `MX_TIM2_Init()` (`main.c`), chọn `Prescaler (PSC) = 6399` và `Period (ARR) = 99`:

$$T = \frac{(PSC + 1) \times (ARR + 1)}{f_{\text{TIM2}}} = \frac{(6399 + 1) \times (99 + 1)}{64\,000\,000} = \frac{640\,000}{64\,000\,000} = 0{,}01\text{ s} = 10\text{ ms}$$

### 3.3 Hiện thực các module phụ trợ

#### 3.3.1 Software Timer

Module `software_timer` (`Core/Inc/software_timer.h`, `Core/Src/software_timer.c`) cung cấp 4 kênh timer phần mềm độc lập chạy theo nhịp `SOFT_TIMER_TICK_MS = 10U` (được cập nhật bởi task `software_timer_run` trên scheduler mỗi 10 ms):

- `SOFT_TIMER_AUTO_PHASE`: đếm thời gian pha đệm Vàng an toàn trong `MODE_MANUAL` (`time_amber * 1000 ms`).
- `SOFT_TIMER_AUTO_1S`: nhịp chuẩn **1 giây (1000 ms)** điều khiển đồng thời cả việc giảm `counter_lane1`/`counter_lane2` lẫn chuyển pha trong `MODE_AUTOMATIC`.
- `SOFT_TIMER_BLINK`: chu kỳ nhấp nháy đèn cảnh báo trong `MODE_MANUAL` (250 ms ON / 250 ms OFF = 2 Hz).
- `SOFT_TIMER_MODE_TIMEOUT`: đếm thời gian chờ (idle timeout) để tự quay về `MODE_AUTOMATIC` nếu bật `MANUAL_IDLE_TIMEOUT_MS > 0`.

**Đặc điểm cài đặt chính:**
- `software_timer_set(timer_id, duration_ms)` kiểm tra biên `timer_id`, làm tròn lên bội số của 10 ms (`ticks = duration_ms / 10`, cộng 1 nếu có dư); nếu `duration_ms == 0` thì bật cờ hết hạn ngay.
- `software_timer_reset(timer_id)` đưa cả `timer_counter` và `timer_flag` về `0`, dùng khi chuyển chế độ để tránh timer cũ gây tác động ngoài ý muốn.
- `software_timer_is_expired(timer_id)` tự động xóa cờ `timer_flag` về `0` khi trả về `1`, đảm bảo mỗi lần timeout chỉ kích hoạt đúng một lần.
- `software_timer_get_remaining_ms(timer_id)` trả về thời gian còn lại tính theo ms (`timer_counter * 10`).

#### 3.3.2 Button

Module `button` (`Core/Inc/button.h`, `Core/Src/button.c`) đọc 5 nút nhấn (`BUTTON_1..4` tại `D7–D10` và `BUTTON_USER` tại `PC13`, mức nhấn `BUTTON_PRESSED_STATE = GPIO_PIN_RESET`) thông qua task `button_reading()` chạy mỗi 10 ms trên scheduler:

- **Chống dội (debounce) 3 mẫu liên tiếp:** Sử dụng 4 thanh ghi trạng thái (`key_reg0`, `key_reg1`, `key_reg2`, `key_reg3`). Chỉ chấp nhận mức logic mới khi cả 3 lần đọc liên tiếp giống nhau (ổn định tối thiểu 20–30 ms).
- **Phát hiện nhấn đơn & nhấn giữ (long press):** Khi chuyển từ trạng thái nhả sang nhấn, bật cờ `button_flag[i] = 1` và nạp bộ đếm `BUTTON_LONG_PRESS_TICKS = 100U` (`100 × 10 ms = 1000 ms`). Nếu nút tiếp tục được giữ, mỗi 1000 ms lại bật cờ `button_long_flag[i] = 1` để hỗ trợ tăng/giảm liên tục trong `MODE_TUNING`.
- **Tự động xóa cờ sự kiện:** `isButtonPressed(index)` và `isButtonLongPressed(index)` kiểm tra biên `index < NUM_BUTTONS` và tự động reset cờ về `0` ngay khi trả về `1`, tránh một lần nhấn kích hoạt nhiều lần.

#### 3.3.3 Module điều khiển đèn giao thông

Module `traffic_light` (`Core/Inc/traffic_light.h`, `Core/Src/traffic_light.c`) đóng gói hoàn toàn việc điều khiển 2 module đèn giao thông 2 chân tín hiệu (`TL1_A/B` = `PB3/PB5`, `TL2_A/B` = `PB4/PB10`), giúp các file FSM không gọi trực tiếp `HAL_GPIO_WritePin`.

- **Tái sử dụng kiểu dữ liệu chung:** Dùng trực tiếp `TrafficState_t` từ `global.h` (`LIGHT_OFF`, `LIGHT_RED`, `LIGHT_GREEN`, `LIGHT_AMBER`) và đồng bộ biến `lane1_state`, `lane2_state` cho `lcd_update()`.
- **Bảng mã 2 chân đã kiểm chứng thực tế:** Ánh xạ qua 8 macro `TRAFFIC_CODE_*` trong `traffic_light.h` (`00` = `LIGHT_OFF`, `01` = `LIGHT_AMBER`, `10` = `LIGHT_GREEN`, `11` = `LIGHT_RED`).
- **Cache trạng thái (tránh ghi GPIO dư thừa):** Duy trì `prev_lane_state[2]` khởi tạo bằng giá trị sentinel `0xFFU`. Khi FSM gọi lại cùng một trạng thái đèn thì bỏ qua lệnh ghi GPIO; riêng `traffic_init()` reset cache và ép xuất `LIGHT_OFF` cho cả 2 tuyến.
- **Cơ chế bảo vệ an toàn hai tuyến không cùng `LIGHT_GREEN`:**
  - `traffic_set(lane, state)`: nếu yêu cầu bật `LIGHT_GREEN` trong khi tuyến đối diện đang `LIGHT_GREEN`, driver tự chuyển tuyến đối diện về `LIGHT_RED` trước.
  - `traffic_set_both(lane1, lane2)`: nếu cả hai cùng yêu cầu `LIGHT_GREEN`, driver fallback an toàn về `(LIGHT_RED, LIGHT_RED)`; nếu hoán đổi `LIGHT_GREEN` giữa 2 tuyến thì luôn ghi tuyến rời `LIGHT_GREEN` trước để không xuất hiện xung trùng Xanh thoáng qua.
- **Helper nhấp nháy không chặn (2 Hz):** `traffic_blink_both(state, turn_on)`, `traffic_blink_start(state)` và `traffic_blink_run(state)` dùng `SOFT_TIMER_BLINK` với chu kỳ `TRAFFIC_BLINK_PERIOD_MS = 250U`.

#### 3.3.4 DHT20 và LCD (I2C)

**1. Cảm biến DHT20 (`Core/Inc/dht20.h`, `Core/Src/dht20.c`):**
- Địa chỉ I2C 7-bit: `0x38` (`DHT20_I2C_ADDR = 0x38U << 1`), timeout ngắn `10 ms` (`DHT20_I2C_TIMEOUT_MS`).
- **Tự phát hiện thiết bị:** Trong `dht20_init(&hi2c1)` (trước khi chạy scheduler), gọi `HAL_I2C_IsDeviceReady()` để đặt cờ `dht20_present`; nếu không cắm cảm biến thì các task sau bỏ qua ngay, tránh nghẽn bus I2C. `HAL_Delay(100)` chỉ xuất hiện duy nhất trong `dht20_init()`.
- **Đọc 2 pha không chặn qua one-shot task:**
  1. `dht20_task_trigger()` (mỗi 2000 ms) gọi `dht20_trigger_measurement()` gửi `{0xAC, 0x33, 0x00}`, rồi gọi `SCH_Add_Task(dht20_task_read, 8U, 0U)` để chờ 80 ms; nếu hàng đợi task đầy (`NO_TASK_ID`) thì tự hạ `dht20_busy = 0U`.
  2. `dht20_task_read()` gọi `dht20_read_result()` đọc 7 byte, kiểm tra bit bận (`buf[0] & 0x80U == 0`) rồi tính giá trị 20-bit vào `dht20_data`:
     $$\text{RH}(\%) = \frac{\text{raw\_hum}}{2^{20}} \times 100, \qquad T(^\circ\text{C}) = \frac{\text{raw\_temp}}{2^{20}} \times 200 - 50$$

**2. Màn hình LCD 16×2 I2C (`Core/Inc/lcd.h`, `Core/Src/lcd.c`):**
- Giao tiếp PCF8574 chế độ 4-bit trên `I2C1` (timeout `10 ms`). Trong `lcd_init(&hi2c1)`, hàm tự quét `0x20–0x27` và `0x39–0x3F` bằng `HAL_I2C_IsDeviceReady()` để tìm đúng địa chỉ module và bật cờ `lcd_present`.
- **Hiển thị tập trung & không chặn (`lcd_update()`):** Chạy mỗi 200 ms, tự đọc `system_mode`, `lane1_state`, `lane2_state`, `counter_lane1/2`, `tuning_target`, `tuning_value`, `dht20_data` và `fsm_tuning_get_status()` để xuất đúng 2 dòng.
- **Loại bỏ `HAL_Delay(2)` lúc chạy scheduler:** Thay vì gọi `lcd_clear()` khi đổi mode (vốn cần `HAL_Delay(2)` theo datasheet HD44780), `lcd_update()` dùng helper `lcd_print_line16()` đệm khoảng trắng `' '` đủ 16 cột để ghi đè sạch toàn bộ dòng mà không gây chớp màn hình hay chặn CPU (`lcd_clear()` chỉ còn dùng trong `lcd_init()` trước khi start scheduler).
- **Cảnh báo lỗi Tuning:** Khi `fsm_tuning_get_status() == TUNING_STATUS_INVALID`, dòng 1 tạm hiển thị `ERR: R!=G+A!` trong 6 tick (`1,2 s`), sau đó tự xóa trạng thái lỗi qua `fsm_tuning_clear_status()`.

| Module | File | Các hàm chính (API) |
| :--- | :--- | :--- |
| Software Timer | `software_timer.h` / `.c` | `software_timer_init`, `software_timer_set`, `software_timer_reset`, `software_timer_is_expired`, `software_timer_get_remaining_ms`, `software_timer_run` |
| Button | `button.h` / `.c` | `button_init`, `button_reading`, `isButtonPressed`, `isButtonLongPressed` |
| Traffic light | `traffic_light.h` / `.c` | `traffic_init`, `traffic_set`, `traffic_set_both`, `traffic_get`, `traffic_all_off`, `traffic_all_red`, `traffic_blink_both`, `traffic_blink_start`, `traffic_blink_run` |
| DHT20 | `dht20.h` / `.c` | `dht20_init`, `dht20_trigger_measurement`, `dht20_read_result`, `dht20_task_trigger`, `dht20_task_read`, `dht20_is_busy`, `dht20_get_data` |
| LCD | `lcd.h` / `.c` | `lcd_init`, `lcd_clear`, `lcd_set_cursor`, `lcd_print_str`, `lcd_print_int`, `lcd_print_float`, `lcd_update` |

### 3.4 Thiết kế máy trạng thái

#### 3.4.1 Máy trạng thái chế độ tự động

![Hình 3.1: Máy trạng thái chế độ tự động](diagrams/fsm_automatic.png)

*Hình 3.1: Máy trạng thái chế độ tự động ([nguồn Draw.io](diagrams/fsm_automatic.drawio))*

| Trạng thái | Tuyến 1 | Tuyến 2 | Sự kiện | Trạng thái kế | Hành động |
| :--- | :---: | :---: | :--- | :--- | :--- |
| `AUTO_INIT` | – | – | Khởi tạo / quay về từ mode khác | `AUTO_RED1_GREEN2` | `traffic_set_both(LIGHT_RED, LIGHT_GREEN)`; đặt `counter_lane1 = time_red`, `counter_lane2 = time_green`, `SOFT_TIMER_AUTO_1S = 1000 ms`. |
| `AUTO_RED1_GREEN2` | Đỏ | Xanh | `SOFT_TIMER_AUTO_1S` hết hạn & `counter_lane2 == 0` | `AUTO_RED1_AMBER2` | `traffic_set_both(LIGHT_RED, LIGHT_AMBER)`; đặt `counter_lane1 = counter_lane2 = time_amber`. |
| `AUTO_RED1_AMBER2` | Đỏ | Vàng | `SOFT_TIMER_AUTO_1S` hết hạn & `counter_lane2 == 0` | `AUTO_GREEN1_RED2` | `traffic_set_both(LIGHT_GREEN, LIGHT_RED)`; đặt `counter_lane1 = time_green`, `counter_lane2 = time_red`. |
| `AUTO_GREEN1_RED2` | Xanh | Đỏ | `SOFT_TIMER_AUTO_1S` hết hạn & `counter_lane1 == 0` | `AUTO_AMBER1_RED2` | `traffic_set_both(LIGHT_AMBER, LIGHT_RED)`; đặt `counter_lane1 = counter_lane2 = time_amber`. |
| `AUTO_AMBER1_RED2` | Vàng | Đỏ | `SOFT_TIMER_AUTO_1S` hết hạn & `counter_lane1 == 0` | `AUTO_RED1_GREEN2` | `traffic_set_both(LIGHT_RED, LIGHT_GREEN)`; đặt `counter_lane1 = time_red`, `counter_lane2 = time_green`. |
| Mọi pha `AUTO_*` | Theo pha | Theo pha | `isButtonPressed(BUTTON_USER)` | `AUTO_INIT` | Reset `SOFT_TIMER_AUTO_PHASE`, `SOFT_TIMER_AUTO_1S` và khởi động lại chu trình. |

**Cơ chế đếm ngược đồng bộ bằng duy nhất `SOFT_TIMER_AUTO_1S`:**
Ở bản hiện thực cuối, nhóm không dùng `software_timer_get_remaining_ms(SOFT_TIMER_AUTO_PHASE)` kèm làm tròn `ceil()` để tránh sai số lệch tick và lóe số `0` trên LCD. Thay vào đó, **mỗi 1000 ms** khi `SOFT_TIMER_AUTO_1S` hết hạn, hệ thống nạp lại `1000 ms`, giảm `counter_lane1--` và `counter_lane2--`, rồi chuyển pha ngay khi bộ đếm tuyến Xanh/Vàng chạm `0`. Nhờ đó thời điểm đổi màu đèn và số đếm LCD luôn khớp nhau tuyệt đối.

#### 3.4.2 Máy trạng thái chế độ bằng tay

![Hình 3.2: Máy trạng thái chế độ bằng tay](diagrams/fsm_manual.png)

*Hình 3.2: Máy trạng thái chế độ bằng tay ([nguồn Draw.io](diagrams/fsm_manual.drawio))*

| Trạng thái | Tuyến 1 | Tuyến 2 | Sự kiện | Trạng thái kế | Hành động / Ghi chú an toàn |
| :--- | :---: | :---: | :--- | :--- | :--- |
| `MAN_INIT` | – | – | Vào từ `MODE_AUTOMATIC` | `MAN_ALL_RED` / `MAN_RED1_GREEN2` / `MAN_GREEN1_RED2` | Nếu rời `AUTO` lúc đang pha Vàng hoặc không xác định thì ép vào `MAN_ALL_RED`; nếu đang `RED1_GREEN2` hoặc `GREEN1_RED2` thì giữ nguyên pha Xanh an toàn tương ứng. Reset `counter_lane1/2 = 0`. |
| `MAN_RED1_GREEN2` | Đỏ | Xanh | `BUTTON_2` | `MAN_RED1_AMBER2` | Đưa Tuyến 2 qua pha đệm Vàng an toàn (`traffic_set_both(LIGHT_RED, LIGHT_AMBER)`), nạp `SOFT_TIMER_AUTO_PHASE = time_amber * 1000 ms`. |
| `MAN_RED1_AMBER2` | Đỏ | Vàng | `SOFT_TIMER_AUTO_PHASE` hết hạn *(bỏ qua `BUTTON_2`)* | `MAN_GREEN1_RED2` | Hoàn tất đệm Vàng an toàn, chuyển sang `traffic_set_both(LIGHT_GREEN, LIGHT_RED)`; không cho nhấn nút nhảy cóc qua pha Vàng. |
| `MAN_GREEN1_RED2` | Xanh | Đỏ | `BUTTON_2` | `MAN_AMBER1_RED2` | Đưa Tuyến 1 qua pha đệm Vàng an toàn (`traffic_set_both(LIGHT_AMBER, LIGHT_RED)`), nạp `SOFT_TIMER_AUTO_PHASE = time_amber * 1000 ms`. |
| `MAN_AMBER1_RED2` | Vàng | Đỏ | `SOFT_TIMER_AUTO_PHASE` hết hạn *(bỏ qua `BUTTON_2`)* | `MAN_RED1_GREEN2` | Hoàn tất đệm Vàng an toàn, chuyển sang `traffic_set_both(LIGHT_RED, LIGHT_GREEN)`; không cho nhấn nút nhảy cóc qua pha Vàng. |
| `MAN_BLINK_AMBER` | Nhấp nháy Vàng (2 Hz) | Nhấp nháy Vàng (2 Hz) | `BUTTON_3` (tắt)<br>`BUTTON_4`<br>`BUTTON_2` | `MAN_ALL_RED`<br>`MAN_ALL_RED`<br>`MAN_RED1_GREEN2` | Gọi `traffic_blink_start(LIGHT_AMBER)` khi vào và `traffic_blink_run(LIGHT_AMBER)` trong vòng chạy; dừng `SOFT_TIMER_BLINK` khi rời trạng thái. |
| `MAN_ALL_RED` | Đỏ | Đỏ | `BUTTON_4`<br>`BUTTON_3`<br>`BUTTON_2` | `MAN_ALL_RED`<br>`MAN_BLINK_AMBER`<br>`MAN_RED1_GREEN2` | Gọi `traffic_all_red()` và `software_timer_reset(SOFT_TIMER_BLINK)` — trạng thái dừng khẩn cấp an toàn. |

#### 3.4.3 Máy trạng thái chế độ chỉnh thời gian

![Hình 3.3: Máy trạng thái chế độ chỉnh thời gian](diagrams/fsm_tuning.png)

*Hình 3.3: Máy trạng thái chế độ chỉnh thời gian ([nguồn Draw.io](diagrams/fsm_tuning.drawio))*

| Trạng thái | Tuyến 1 / 2 | Sự kiện | Trạng thái kế | Hành động / Ghi chú |
| :--- | :---: | :--- | :--- | :--- |
| `TUNE_INIT` | Đỏ / Đỏ | Vào từ `MODE_MANUAL` (`fsm_tuning_enter()`) | `TUNE_RED` | Gọi `traffic_all_red()`, sao chép `time_red/green/amber` sang `draft_*`, xóa cờ nút cũ, đặt `tuning_target = LIGHT_RED`, `tuning_value = draft_red`. |
| `TUNE_RED` | Đỏ / Đỏ | `BUTTON_3` *(ngắn/giữ)*<br>`BUTTON_4` *(ngắn/giữ)*<br>`BUTTON_2` | `TUNE_RED`<br>`TUNE_RED`<br>`TUNE_GREEN` | Tăng/giảm `draft_red` vòng `[1, 99]`; nhấn `BUTTON_2` chuyển sang chỉnh `draft_green`, cập nhật `tuning_target` & `tuning_value`. |
| `TUNE_GREEN` | Đỏ / Đỏ | `BUTTON_3` *(ngắn/giữ)*<br>`BUTTON_4` *(ngắn/giữ)*<br>`BUTTON_2` | `TUNE_GREEN`<br>`TUNE_GREEN`<br>`TUNE_AMBER` | Tăng/giảm `draft_green` vòng `[1, 99]`; nhấn `BUTTON_2` chuyển sang chỉnh `draft_amber`, cập nhật `tuning_target` & `tuning_value`. |
| `TUNE_AMBER` | Đỏ / Đỏ | `BUTTON_3` *(ngắn/giữ)*<br>`BUTTON_4` *(ngắn/giữ)*<br>`BUTTON_2` | `TUNE_AMBER`<br>`TUNE_AMBER`<br>`TUNE_RED` | Tăng/giảm `draft_amber` vòng `[1, 99]`; nhấn `BUTTON_2` quay lại `TUNE_RED`. |
| Mọi trạng thái `TUNE_*` | Đỏ / Đỏ | `BUTTON_USER` *(xác nhận)*<br>`BUTTON_1` *(hủy)* | Thoát về `MODE_AUTOMATIC` (`AUTO_INIT`) | `fsm_tuning_exit(1)` lưu nếu `1 <= R, G, A <= 99` và `R == G + A` (`TUNING_STATUS_SAVED`); ngược lại giữ thời gian cũ và báo `ERR: R!=G+A!` (`TUNING_STATUS_INVALID`). `fsm_tuning_exit(0)` hủy không lưu. |

### 3.5 Hiện thực máy trạng thái

Tầng ứng dụng được tổ chức theo mô hình **máy trạng thái phân cấp (Hierarchical FSM)** gồm bộ điều phối chế độ `mode_manager.c` và 3 máy trạng thái con (`fsm_automatic.c`, `fsm_manual.c`, `fsm_tuning.c`). Mỗi máy trạng thái đóng gói biến trạng thái nội bộ bằng từ khóa `static`, hiện thực bằng cấu trúc `switch-case` tường minh và cung cấp giao diện thống nhất (`init`/`enter`/`run`/`exit`).

#### 3.5.1 Tính độc lập với phần cứng

Toàn bộ 4 module tầng ứng dụng không truy xuất trực tiếp thanh ghi hay gọi bất kỳ hàm STM32 HAL nào. Mọi thao tác điều khiển đèn, đọc nút nhấn và định thời đều đi qua giao diện của các driver ở mục 3.3; việc cập nhật LCD được tách riêng vào task `lcd_update()` đọc dữ liệu dùng chung từ `global.h`:

| File mã nguồn | API driver sử dụng |
| :--- | :--- |
| `mode_manager.c` | `isButtonPressed()`, `software_timer_*()` |
| `fsm_automatic.c` | `traffic_set_both()`, `isButtonPressed()`, `software_timer_*()` |
| `fsm_manual.c` | `traffic_set_both()`, `traffic_all_red()`, `traffic_blink_*()`, `isButtonPressed()`, `software_timer_*()` |
| `fsm_tuning.c` | `traffic_all_red()`, `isButtonPressed()`, `isButtonLongPressed()`, `software_timer_reset()` |

#### 3.5.2 Quy ước đặt tên và tổ chức mã nguồn

| Thành phần | Quy ước | Ví dụ |
| :--- | :--- | :--- |
| Tên file | Chữ thường, phân cách bằng gạch dưới (`snake_case`) | `fsm_automatic.c`, `traffic_light.h` |
| Tên hàm | `<module>_<hành_động>()` | `traffic_set_both()`, `fsm_manual_run()` |
| Kiểu `enum` / `struct` | `PascalCase` kèm hậu tố `_t` | `SystemMode_t`, `AutoState_t`, `TuningState_t` |
| Biến cục bộ / toàn cục | Chữ thường, `snake_case` | `auto_state`, `counter_lane1`, `time_red` |
| Hằng số / macro / giá trị `enum` | Chữ IN HOA (`UPPER_SNAKE_CASE`) | `MODE_AUTOMATIC`, `AUTO_RED1_GREEN2`, `TUNING_MAX_SEC` |
| Thứ tự `#include` | Các header `fsm_*.h` không include `global.h` để tránh phụ thuộc vòng tròn; file `.c` luôn `#include "global.h"` trước `"fsm_*.h"` | `#include "global.h"` rồi `#include "fsm_manual.h"` |

#### 3.5.3 Hiện thực tiêu biểu các module FSM

- **`mode_manager.c`:** Điều phối chuyển đổi giữa `MODE_AUTOMATIC`, `MODE_MANUAL` và `MODE_TUNING` thông qua `switch (system_mode)`. Trước khi gọi hàm khởi tạo/chạy của chế độ đích, bộ điều phối đảm bảo reset các `software_timer` liên quan và gọi hàm dọn dẹp `exit()` của chế độ cũ.
- **`fsm_automatic.c`:** Quản lý 4 pha luân phiên đồng bộ bằng duy nhất timer `SOFT_TIMER_AUTO_1S` (1000 ms), tự động xả cờ nút `BUTTON_2/3/4` không dùng để tránh sự kiện tồn đọng lọt sang chế độ khác.
- **`fsm_manual.c`:** Ưu tiên xử lý sự kiện khẩn cấp `BUTTON_4` (`MAN_ALL_RED`) và `BUTTON_3` (`MAN_BLINK_AMBER`, 2 Hz) trước `switch (manual_state)`; bỏ qua `BUTTON_2` trong hai pha đệm Vàng để ngăn chuyển thẳng từ Xanh sang Đỏ không an toàn.
- **`fsm_tuning.c`:** Sử dụng 3 biến nháp độc lập (`draft_red`, `draft_green`, `draft_amber`) trong suốt quá trình chỉnh; chỉ cập nhật vào `time_red/green/amber` trong `fsm_tuning_exit(1)` khi thỏa mãn biên `[1, 99]` và $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$.

```c
/* Trích đoạn Core/Src/fsm_automatic.c – chuyển pha đồng bộ bằng SOFT_TIMER_AUTO_1S */
	switch (auto_state) {
	case AUTO_INIT:
		traffic_set_both(LIGHT_RED, LIGHT_GREEN);
		counter_lane1 = time_red;
		counter_lane2 = time_green;
		software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
		auto_state = AUTO_RED1_GREEN2;
		break;

	case AUTO_RED1_GREEN2:
		traffic_set_both(LIGHT_RED, LIGHT_GREEN);
		if (software_timer_is_expired(SOFT_TIMER_AUTO_1S) != 0U) {
			software_timer_set(SOFT_TIMER_AUTO_1S, 1000U);
			if (counter_lane1 > 0U) {
				counter_lane1--;
			}
			if (counter_lane2 > 0U) {
				counter_lane2--;
			}
			if (counter_lane2 == 0U) {
				traffic_set_both(LIGHT_RED, LIGHT_AMBER);
				counter_lane1 = time_amber;
				counter_lane2 = time_amber;
				auto_state = AUTO_RED1_AMBER2;
			}
		}
		break;
	// ... các pha AUTO_RED1_AMBER2, AUTO_GREEN1_RED2, AUTO_AMBER1_RED2 tương tự
	}
```

```c
/* Trích đoạn Core/Src/fsm_manual.c – ưu tiên an toàn và pha đệm Vàng bắt buộc */
	/* Priority 1: Emergency all-red stop (BUTTON_4) from any manual state. */
	if (btn4 != 0U) {
		software_timer_reset(SOFT_TIMER_AUTO_PHASE);
		software_timer_reset(SOFT_TIMER_BLINK);
		traffic_all_red();
		manual_state = MAN_ALL_RED;
		return;
	}

	/* Priority 2: Toggle 2 Hz amber warning blink (BUTTON_3). */
	if (btn3 != 0U) {
		if (manual_state == MAN_BLINK_AMBER) {
			software_timer_reset(SOFT_TIMER_AUTO_PHASE);
			software_timer_reset(SOFT_TIMER_BLINK);
			traffic_all_red();
			manual_state = MAN_ALL_RED;
		} else {
			software_timer_reset(SOFT_TIMER_AUTO_PHASE);
			traffic_blink_start(LIGHT_AMBER);
			manual_state = MAN_BLINK_AMBER;
		}
		return;
	}

	switch (manual_state) {
	case MAN_RED1_GREEN2:
		if (btn2 != 0U) {
			traffic_set_both(LIGHT_RED, LIGHT_AMBER);
			software_timer_set(SOFT_TIMER_AUTO_PHASE, (uint32_t)time_amber * 1000U);
			manual_state = MAN_RED1_AMBER2;
		}
		break;

	case MAN_RED1_AMBER2:
		/* Ignore BUTTON_2 during amber clearance buffer for safety. */
		if (software_timer_is_expired(SOFT_TIMER_AUTO_PHASE) != 0U) {
			traffic_set_both(LIGHT_GREEN, LIGHT_RED);
			manual_state = MAN_GREEN1_RED2;
		}
		break;
	// ... MAN_GREEN1_RED2, MAN_AMBER1_RED2, MAN_BLINK_AMBER, MAN_ALL_RED tương tự
	}
```

```c
/* Trích đoạn Core/Src/fsm_tuning.c – chỉnh giá trị nháp và kiểm tra ràng buộc khi lưu */
	switch (tuning_state) {
	case TUNE_RED:
		if (btn_inc != 0U) {
			draft_red = (draft_red < TUNING_MAX_SEC) ? (draft_red + 1U) : TUNING_MIN_SEC;
			tuning_value = draft_red;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn_dec != 0U) {
			draft_red = (draft_red > TUNING_MIN_SEC) ? (draft_red - 1U) : TUNING_MAX_SEC;
			tuning_value = draft_red;
			tuning_status = TUNING_STATUS_IDLE;
		}
		if (btn2 != 0U) {
			tuning_state = TUNE_GREEN;
			tuning_target = LIGHT_GREEN;
			tuning_value = draft_green;
			tuning_status = TUNING_STATUS_IDLE;
		}
		break;
	// ... TUNE_GREEN và TUNE_AMBER tương tự
	}

void fsm_tuning_exit(uint8_t confirm)
{
	software_timer_reset(SOFT_TIMER_BLINK);
	if (confirm != 0U) {
		if (fsm_tuning_is_valid(draft_red, draft_green, draft_amber) != 0U) {
			time_red = draft_red;
			time_green = draft_green;
			time_amber = draft_amber;
			tuning_status = TUNING_STATUS_SAVED;
		} else {
			tuning_status = TUNING_STATUS_INVALID;
		}
	} else {
		tuning_status = TUNING_STATUS_IDLE;
	}
}
```

```c
/* Trích đoạn Core/Src/mode_manager.c – điều phối chuyển chế độ an toàn */
void mode_manager_run(void)
{
	uint8_t btn1 = isButtonPressed(BUTTON_1);

	switch (system_mode) {
	case MODE_AUTOMATIC:
		if (btn1 != 0U) {
			AutoState_t prev_auto = fsm_automatic_get_state();
			software_timer_reset(SOFT_TIMER_AUTO_PHASE);
			software_timer_reset(SOFT_TIMER_AUTO_1S);
			software_timer_reset(SOFT_TIMER_BLINK);
			system_mode = MODE_MANUAL;
			fsm_manual_enter(prev_auto);
			break;
		}
		fsm_automatic_run();
		break;

	case MODE_MANUAL:
		if (btn1 != 0U) {
			fsm_manual_exit();
			system_mode = MODE_TUNING;
			fsm_tuning_enter();
			break;
		}
		// ... BUTTON_USER / timeout quay về MODE_AUTOMATIC
		fsm_manual_run();
		break;

	case MODE_TUNING:
		if (btn1 != 0U) {
			fsm_tuning_exit(0U);
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			break;
		}
		if (isButtonPressed(BUTTON_USER) != 0U) {
			fsm_tuning_exit(1U);
			software_timer_reset(SOFT_TIMER_BLINK);
			software_timer_reset(SOFT_TIMER_MODE_TIMEOUT);
			system_mode = MODE_AUTOMATIC;
			fsm_automatic_init();
			break;
		}
		fsm_tuning_run();
		break;
	}
}
```

---

## 4. Tổng kết

### 4.1 Kết quả đạt được

| STT | Yêu cầu | Mức độ | Ghi chú |
| :---: | :--- | :---: | :--- |
| 1 | Scheduler $O(1)$, đầy đủ Add/Delete/Update/Dispatch | Hoàn thành | Mảng tĩnh 40 task, Delay tương đối, khóa `PRIMASK`; `TIM2` 10 ms ở `64 MHz`. |
| 2 | Hỗ trợ one-shot task | Hoàn thành | Áp dụng thực tế cho `dht20_task_read` (chờ 80 ms sau trigger). |
| 3 | Chế độ tự động | Hoàn thành | 4 pha đồng bộ đèn & đếm ngược bằng `SOFT_TIMER_AUTO_1S`; reset bằng `BUTTON_USER`. |
| 4 | Chế độ bằng tay | Hoàn thành | Có đệm Vàng bắt buộc, dừng khẩn cấp `ALL_RED` (`BUTTON_4`), cảnh báo 2 Hz (`BUTTON_3`). |
| 5 | Chế độ chỉnh thời gian Đỏ – Xanh – Vàng | Hoàn thành | 3 trạng thái `TUNE_RED/GREEN/AMBER`, nhấn giữ, kiểm tra `[1, 99]` & `R = G + A`, báo `ERR: R!=G+A!`. |
| 6 | Hiển thị nhiệt độ, độ ẩm trên LCD | Hoàn thành | Tự dò I2C, đọc DHT20 2 pha không chặn, ghi đè 16 cột không dùng `HAL_Delay()` lúc chạy. |
| 7 | Máy trạng thái độc lập với phần cứng | Hoàn thành | Đã kiểm chứng 0 lệnh `HAL_*` / `GPIO_PIN_*` trong `fsm_*.c` và `mode_manager.c`; biên dịch 15 file `.c` với `-Wall -Wextra -Werror` đạt 0 lỗi, 0 cảnh báo. |

*(Ghi chú: bổ sung kết quả chạy ổn định liên tục `[15–30]` phút trên mạch thật trước khi xuất PDF nộp bài.)*

### 4.2 Hạn chế và hướng phát triển

- **Hạn chế hiện tại:**
  - Bộ thời gian cài đặt trong `MODE_TUNING` chưa lưu vào bộ nhớ không bay hơi (Flash/EEPROM), nên khi mất nguồn/reset sẽ quay về mặc định `5 s / 3 s / 2 s`.
  - Hai tuyến đang dùng chung một bộ thời gian đối xứng (`time_red`, `time_green`, `time_amber`).
  - `dht20.c` mới kiểm tra bit busy (`buf[0] & 0x80`), chưa kiểm tra byte CRC-8 của khung 7 byte.
  - Tính năng tự quay về `MODE_AUTOMATIC` khi không thao tác (`MANUAL_IDLE_TIMEOUT_MS`) đang để `0U` (tắt mặc định).
- **Hướng phát triển:**
  - Lưu cấu hình thời gian vào Flash nội của STM32F103RB và bổ sung kiểm tra CRC-8 cho DHT20.
  - Hỗ trợ thời gian bất đối xứng cho 2 tuyến (6 biến với ràng buộc chéo $R_1 = G_2 + A_2$, $R_2 = G_1 + A_1$).
  - Tận dụng `USART2` (`PA2/PA3`) đã cấu hình sẵn để gửi log giám sát trạng thái và nhiệt độ/độ ẩm lên máy tính.

### 4.3 Phân công và đóng góp

*(Điền tỷ lệ `%` cuối cùng khớp với trang bìa và lịch sử commit GitHub trước khi nộp bài.)*

| Thành viên | Phần việc chính đã thực hiện | Đóng góp |
| :--- | :--- | :---: |
| **Nguyễn Thanh Duy** *(Người 1)* | Cấu hình `.ioc` (`TIM2` 10 ms / 64 MHz + NVIC `TIM2_IRQn`), `scheduler` $O(1)$, `software_timer`, `traffic_light`, `fsm_automatic` (`SOFT_TIMER_AUTO_1S`), `fsm_manual`, `mode_manager`, tích hợp toàn bộ vào `main.c`/`global.h`, bỏ `HAL_Delay(2)` khỏi `lcd_update()`, vẽ sơ đồ khối & 4 sơ đồ FSM Draw.io, tổng hợp báo cáo & README. | `[..]%` |
| **Nguyễn Cao Bình** *(Người 2)* | Driver `button` (debounce 3 mẫu, nhấn đơn/giữ), `dht20` (đọc 2 pha non-blocking + kiểm tra hiện diện I2C), `lcd` (PCF8574, tự dò địa chỉ, `lcd_update()` + cảnh báo `ERR: R!=G+A!`), `fsm_tuning` (kiểm tra `[1, 99]` & `R = G + A`), xác nhận bảng mã màu đèn thực tế trên mạch. | `[..]%` |

---

## 5. Hướng dẫn sử dụng mã nguồn

### 5.1 Cấu trúc thư mục

```text
Microcontroller-Assignment/
├── TrafficLight_F103RB/trafficLight/
│   ├── Core/
│   │   ├── Inc/
│   │   │   ├── main.h, global.h, sch_port.h, timer_callback.h
│   │   │   ├── scheduler.h, software_timer.h, button.h, traffic_light.h
│   │   │   ├── dht20.h, lcd.h
│   │   │   ├── fsm_automatic.h, fsm_manual.h, fsm_tuning.h, mode_manager.h
│   │   │   └── stm32f1xx_hal_conf.h, stm32f1xx_it.h
│   │   └── Src/
│   │       ├── main.c, global.c, timer_callback.c
│   │       ├── scheduler.c, software_timer.c, button.c, traffic_light.c
│   │       ├── dht20.c, lcd.c
│   │       ├── fsm_automatic.c, fsm_manual.c, fsm_tuning.c, mode_manager.c
│   │       └── stm32f1xx_hal_msp.c, stm32f1xx_it.c, system_stm32f1xx.c
│   ├── Drivers/
│   └── trafficLight.ioc
├── docs/
│   ├── Phan_Cong.md
│   ├── Template_Report_BTL_CO3009.md
│   ├── ThongBao_BTL_CO3009/
│   └── diagrams/   (system_block_diagram, fsm_mode, fsm_automatic, fsm_manual, fsm_tuning .drawio/.png)
└── README.md
```

### 5.2 Build và nạp chương trình

1. Clone mã nguồn:
   ```bash
   git clone https://github.com/Finner-VN/Microcontroller-Assignment.git
   ```
2. Mở **STM32CubeIDE** $\rightarrow$ **File** $\rightarrow$ **Open Projects from File System** $\rightarrow$ chọn thư mục `TrafficLight_F103RB/trafficLight`.
3. Kiểm tra cấu hình: board `NUCLEO-F103RB`, **SYS** $\rightarrow$ **Debug: Serial Wire**, `I2C1` remap `PB8/PB9`, `TIM2` (`PSC = 6399`, `ARR = 99`, bật NVIC `TIM2_IRQn`).
4. Build (`Ctrl + B`) và nạp chương trình xuống mạch (**Run**).

### 5.3 Hướng dẫn vận hành

1. **Khởi động:** Sau khi cấp nguồn/reset, hệ thống vào `MODE_AUTOMATIC` (`AUTO_RED1_GREEN2`) với `time_red = 5 s`, `time_green = 3 s`, `time_amber = 2 s`. LCD dòng 0 hiển thị `AUTO 1:R05 2:G03`, dòng 1 hiển thị nhiệt độ/độ ẩm từ DHT20.
2. **Chế độ tự động (`MODE_AUTOMATIC`):**
   - `BUTTON_1` (`D7`): chuyển sang `MODE_MANUAL`.
   - `BUTTON_USER` (`PC13`): reset chu trình tự động về đầu pha `AUTO_RED1_GREEN2`.
3. **Chế độ bằng tay (`MODE_MANUAL`):**
   - `BUTTON_2` (`D8`): chuyển luồng ưu tiên qua pha đệm Vàng bắt buộc (nhấn khi đang đèn Vàng bị bỏ qua để đảm bảo an toàn).
   - `BUTTON_3` (`D9`): bật/tắt cảnh báo nhấp nháy Vàng 2 tuyến (2 Hz).
   - `BUTTON_4` (`D10`): dừng khẩn cấp Đỏ 2 tuyến (`MAN_ALL_RED`).
   - `BUTTON_USER` (`PC13`): quay nhanh về `MODE_AUTOMATIC`.
   - `BUTTON_1` (`D7`): chuyển sang `MODE_TUNING`.
4. **Chế độ chỉnh thời gian (`MODE_TUNING`):**
   - `BUTTON_2` (`D8`): chuyển mục cần chỉnh (`TUNE_RED` → `TUNE_GREEN` → `TUNE_AMBER` → `TUNE_RED`).
   - `BUTTON_3` (`D9`): tăng giá trị (+1 s, nhấn giữ lặp mỗi 1 s).
   - `BUTTON_4` (`D10`): giảm giá trị (-1 s, nhấn giữ lặp mỗi 1 s).
   - `BUTTON_USER` (`PC13`): xác nhận lưu (chỉ áp dụng nếu `[1, 99]` và $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$; nếu sai LCD hiện `ERR: R!=G+A!` trong 1,2 s và giữ giá trị cũ) và quay về `MODE_AUTOMATIC`.
   - `BUTTON_1` (`D7`): hủy thay đổi và quay về `MODE_AUTOMATIC`.

- **Link video demo (nếu có):** https://drive.google.com/drive/folders/122mFkETYdqEhC4mXmMMyDVVjOEYvZPH_?usp=sharing

---

## Tài liệu tham khảo

1. STMicroelectronics, *RM0008: STM32F101xx, STM32F102xx, STM32F103xx, STM32F105xx and STM32F107xx advanced Arm®-based 32-bit MCUs Reference Manual*.
2. STMicroelectronics, *UM1724: STM32 Nucleo-64 boards (MB1136) User Manual*.
3. Guangzhou Aosong Electronics Co., Ltd., *DHT20 Digital Temperature and Humidity Sensor Datasheet*.
4. Hitachi Ltd., *HD44780U (LCD-II) Dot Matrix Liquid Crystal Display Controller/Driver Datasheet* & NXP *PCF8574 Remote 8-bit I/O Expander Datasheet*.
5. Bộ môn Kỹ thuật Máy tính, Trường ĐH Bách Khoa – ĐHQG TP.HCM, *Tài liệu thông báo và hướng dẫn Bài tập lớn môn Vi xử lý – Vi điều khiển (CO3009)*.