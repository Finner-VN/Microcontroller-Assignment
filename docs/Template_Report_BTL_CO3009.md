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

![Hình 1.2: Sơ đồ khối kiến trúc phân lớp hệ thống](diagrams/system_block_diagram.png)

*Hình 1.2: Sơ đồ khối kiến trúc phân lớp hệ thống ([nguồn Draw.io](diagrams/system_block_diagram.drawio))*

---

## 2. Thiết kế dự án

### 2.1 Tổng quan các chế độ hoạt động

Hệ thống hoạt động theo 3 chế độ lớn được quản lý qua biến dùng chung `system_mode` (`SystemMode_t` trong `global.h`):

- **`MODE_AUTOMATIC` (Chế độ tự động):** Hai tuyến đèn Đỏ – Xanh – Vàng luân phiên theo 4 pha an toàn (`RED1_GREEN2` → `RED1_AMBER2` → `GREEN1_RED2` → `AMBER1_RED2`). LCD hiển thị đếm ngược từng giây của 2 tuyến cùng nhiệt độ/độ ẩm từ DHT20.
- **`MODE_MANUAL` (Chế độ bằng tay):** Cho phép người vận hành chủ động đổi luồng ưu tiên (luôn đi qua pha đệm Vàng an toàn), bật cảnh báo nhấp nháy Vàng 2 tuyến (2 Hz), hoặc dừng khẩn cấp Đỏ 2 tuyến.
- **`MODE_TUNING` (Chế độ chỉnh thời gian):** Cho phép chọn loại đèn (`RED`, `GREEN`, `AMBER`), tăng/giảm thời gian hiển thị trực tiếp trên LCD và xác nhận lưu sau khi kiểm tra ràng buộc hợp lệ *(phần chi tiết UI và kiểm tra biên do Người 2 hoàn thiện)*.

**Trạng thái khởi động sau khi cấp nguồn/reset:** Hệ thống vào `MODE_AUTOMATIC` ở pha khởi tạo `AUTO_INIT` rồi chuyển ngay sang `AUTO_RED1_GREEN2` với bộ thời gian mặc định trong `global.c`: `time_red = 5 s`, `time_green = 3 s`, `time_amber = 2 s` (thỏa mãn $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$).

| Nút nhấn | Chế độ tự động (`MODE_AUTOMATIC`) | Chế độ bằng tay (`MODE_MANUAL`) | Chế độ chỉnh thời gian (`MODE_TUNING`) |
| :--- | :--- | :--- | :--- |
| Nút 1 (D7 / `PA8` – `BUTTON_1`) | Chuyển sang `MODE_MANUAL` | Chuyển sang `MODE_TUNING` | Chuyển về `MODE_AUTOMATIC` (thoát/hủy hoặc kiểm tra theo quy ước Tuning) |
| Nút 2 (D8 / `PA9` – `BUTTON_2`) | Không tác dụng | Chuyển luồng ưu tiên qua pha đệm Vàng (`RED1_GREEN2 → RED1_AMBER2 → GREEN1_RED2 → AMBER1_RED2 → RED1_GREEN2`) | Chọn loại đèn cần chỉnh (`RED → GREEN → AMBER`) *(Người 2 xác nhận)* |
| Nút 3 (D9 / `PC7` – `BUTTON_3`) | Không tác dụng | Bật/tắt cảnh báo nhấp nháy Vàng 2 tuyến (`MAN_BLINK_AMBER`, 2 Hz) | Tăng thời gian (+1 s; nhấn giữ tăng liên tục) *(Người 2 xác nhận)* |
| Nút 4 (D10 / `PB6` – `BUTTON_4`) | Không tác dụng | Dừng khẩn cấp 2 tuyến Đỏ (`MAN_ALL_RED`) | Giảm thời gian (-1 s) *(Người 2 xác nhận)* |
| Nút USER (`PC13` – `BUTTON_USER`) | Reset chu trình tự động về đầu pha `AUTO_RED1_GREEN2` | Quay nhanh về `MODE_AUTOMATIC` | Xác nhận lưu thời gian mới (nếu hợp lệ) và về `MODE_AUTOMATIC` *(Người 2 xác nhận)* |

### 2.2 Máy trạng thái chuyển chế độ

![Hình 2.1: Máy trạng thái chuyển đổi giữa các chế độ](diagrams/fsm_mode.png)

*Hình 2.1: Máy trạng thái chuyển đổi giữa các chế độ ([nguồn Draw.io](diagrams/fsm_mode.drawio))*

| Chế độ hiện tại | Sự kiện | Chế độ kế tiếp | Hành động khi chuyển |
| :--- | :--- | :--- | :--- |
| `MODE_AUTOMATIC` | `isButtonPressed(BUTTON_1)` | `MODE_MANUAL` | Hủy/reset `SOFT_TIMER_AUTO_PHASE`, `SOFT_TIMER_AUTO_1S`, `SOFT_TIMER_BLINK`; đưa đèn về trạng thái an toàn (`MAN_INIT`); reset `counter_lane1/2 = 0`; đặt `system_mode = MODE_MANUAL`; nạp `SOFT_TIMER_MODE_TIMEOUT` nếu bật auto-return. |
| `MODE_MANUAL` | `isButtonPressed(BUTTON_1)` | `MODE_TUNING` | Dừng `SOFT_TIMER_BLINK`, `SOFT_TIMER_MODE_TIMEOUT`; đưa đèn về trạng thái an toàn (`traffic_all_red()` hoặc nhấp nháy Vàng cảnh báo); nạp bản sao tạm `time_red/green/amber` cho `fsm_tuning`; đặt `system_mode = MODE_TUNING`. |
| `MODE_MANUAL` | `isButtonPressed(BUTTON_USER)` hoặc `SOFT_TIMER_MODE_TIMEOUT` hết hạn *(tùy chọn)* | `MODE_AUTOMATIC` | Dừng `SOFT_TIMER_BLINK`, `SOFT_TIMER_MODE_TIMEOUT`; đặt `system_mode = MODE_AUTOMATIC`; khởi động lại `fsm_automatic` từ `AUTO_INIT` (`AUTO_RED1_GREEN2`). |
| `MODE_TUNING` | `isButtonPressed(BUTTON_USER)` (hoặc `BUTTON_1`) | `MODE_AUTOMATIC` | Kiểm tra hợp lệ `min <= T <= max` và $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$; chỉ ghi đè `time_red/green/amber` nếu hợp lệ (nếu sai thì giữ bộ thời gian cũ và cảnh báo LCD); dừng `SOFT_TIMER_BLINK`; đặt `system_mode = MODE_AUTOMATIC`; chạy lại từ `AUTO_INIT`. |

### 2.3 Phân tích chuyển đổi giữa các chế độ lớn

Trong toàn bộ hệ thống, giao diện LCD được cập nhật tập trung qua task định kỳ `lcd_update()` (đọc trực tiếp `system_mode`, `lane1_state`, `lane2_state`, `counter_lane1`, `counter_lane2`, `tuning_target`, `tuning_value`, `dht20_data` từ `global.h`), nhờ đó các FSM không gọi trực tiếp API `lcd_*` hay `HAL_*`. Việc đảm bảo an toàn **không bao giờ để 2 tuyến cùng bật đèn Xanh** được thực thi theo **2 lớp độc lập**:
1. **Lớp FSM:** Thiết kế chuyển trạng thái chỉ dùng các tổ hợp hợp lệ và luôn có pha đệm Vàng/Đỏ khi đổi luồng ưu tiên.
2. **Lớp Driver (`traffic_light.c`):** `traffic_set()` tự động chuyển tuyến đối diện về `LIGHT_RED` trước khi bật `LIGHT_GREEN`, còn `traffic_set_both()` từ chối tổ hợp `(LIGHT_GREEN, LIGHT_GREEN)` và chuyển sang fallback an toàn `(LIGHT_RED, LIGHT_RED)`; đồng thời luôn ghi tuyến rời `LIGHT_GREEN` trước tuyến vào `LIGHT_GREEN`.

#### 2.3.1 Từ chế độ tự động sang chế độ bằng tay (`MODE_AUTOMATIC` → `MODE_MANUAL`)

1. **Trạng thái đèn của 2 tuyến ngay sau khi chuyển:**
   - Nếu rời `MODE_AUTOMATIC` khi đang ở pha **Vàng** (`AUTO_RED1_AMBER2` hoặc `AUTO_AMBER1_RED2`), hệ thống **không nhảy thẳng sang Xanh ngược lại** mà chuyển về trạng thái an toàn **`MAN_ALL_RED`** (cả 2 tuyến cùng Đỏ) để xe trong giao lộ thoát hết.
   - Nếu rời `MODE_AUTOMATIC` khi đang ở pha `AUTO_RED1_GREEN2` hoặc `AUTO_GREEN1_RED2`, `MAN_INIT` có thể giữ đúng pha an toàn tương ứng (`MAN_RED1_GREEN2` hoặc `MAN_GREEN1_RED2`) hoặc chuyển về `MAN_ALL_RED` tùy chính sách chốt cuối của nhóm; trong thiết kế mặc định của Người 1, **pha Vàng luôn vào `MAN_ALL_RED`**, các pha còn lại giữ nguyên pha hiện tại để không cắt đột ngột luồng đang Xanh.
2. **Software timer và task trong scheduler:**
   - Gọi `software_timer_reset(SOFT_TIMER_AUTO_PHASE)`, `software_timer_reset(SOFT_TIMER_AUTO_1S)` và `software_timer_reset(SOFT_TIMER_BLINK)` để đảm bảo timer đếm pha của chế độ tự động không kích hoạt trễ sau khi đã sang `MANUAL`.
   - Các task định kỳ trên scheduler (`software_timer_run`, `button_reading`, `fsm_run`, `lcd_update`, `dht20_trigger`) giữ nguyên; **không cần xóa/thêm task** vì `mode_manager` điều phối theo `system_mode`, giúp tránh rủi ro tràn mảng task hay lệch lịch.
   - Nếu bật cơ chế tự quay về `AUTOMATIC` khi không thao tác, nạp `software_timer_set(SOFT_TIMER_MODE_TIMEOUT, MODE_IDLE_TIMEOUT_MS)`.
3. **Các biến đếm thời gian:**
   - `time_red`, `time_green`, `time_amber` được **giữ nguyên** không bị thay đổi.
   - `counter_lane1`, `counter_lane2` được đặt về `0` (không còn đếm ngược pha tự động).
4. **Nội dung hiển thị trên LCD:**
   - `system_mode` chuyển sang `MODE_MANUAL`; ở chu kỳ `lcd_update()` kế tiếp (200–500 ms), LCD đổi nhãn chế độ từ `AUTO` sang `MAN`, hiển thị trạng thái đèn hiện tại (`RED`/`GRN`/`AMB`/`BLINK AMB`/`ALL RED`) cùng nhiệt độ và độ ẩm từ `dht20_data`.
5. **Đảm bảo an toàn (không để 2 tuyến cùng Xanh):**
   - Áp dụng cơ chế bảo vệ 2 lớp ở trên; mọi thao tác rời pha Vàng đều đi qua `MAN_ALL_RED`, không tồn tại đường chuyển trực tiếp từ `GREEN1` sang `GREEN2` mà không qua pha đệm.

#### 2.3.2 Từ chế độ bằng tay sang chế độ chỉnh thời gian (`MODE_MANUAL` → `MODE_TUNING`)

1. **Trạng thái đèn của 2 tuyến ngay sau khi chuyển:**
   - Hệ thống chuyển đèn 2 tuyến sang trạng thái an toàn (`traffic_all_red()` hoặc nhấp nháy màu đèn đang chọn ở tần số 2 Hz qua `traffic_blink_start()` — tránh giữ `LIGHT_GREEN` tĩnh trong lúc người vận hành cấu hình thời gian).
   - Lưu ý: khi dùng `traffic_blink_start(LIGHT_GREEN)` (nếu Người 2 muốn nhấp nháy đèn Xanh khi chỉnh $T_{\text{Xanh}}$), `traffic_blink_both()` gọi `traffic_set_both(LIGHT_GREEN, LIGHT_GREEN)` và lớp bảo vệ trong `traffic_light.c` sẽ tự động fallback sang `LIGHT_RED` — **do đó trong `MODE_TUNING` nên nhấp nháy Vàng cảnh báo hoặc giữ `ALL_RED`** để đúng nghĩa an toàn và không gây nhầm lẫn *(Người 2 rà soát thêm khi hiện thực `fsm_tuning`)*.
2. **Software timer và task trong scheduler:**
   - Gọi `software_timer_reset(SOFT_TIMER_BLINK)` và `software_timer_reset(SOFT_TIMER_MODE_TIMEOUT)`; sau đó `fsm_tuning` tự khởi tạo lại `SOFT_TIMER_BLINK` nếu dùng chế độ nhấp nháy báo hiệu thông số đang chỉnh.
   - Các task định kỳ trên scheduler giữ nguyên; `dht20` vẫn đọc không chặn bình thường.
3. **Các biến đếm thời gian:**
   - `time_red`, `time_green`, `time_amber` **chưa bị sửa trực tiếp** khi mới vào `MODE_TUNING`.
   - `fsm_tuning` sao chép giá trị hiện tại sang biến đệm chỉnh sửa (`tuning_target = LIGHT_RED`, `tuning_value = time_red` trong `global.h`) để nếu người dùng hủy hoặc nhập sai thì bộ thời gian gốc vẫn nguyên vẹn.
4. **Nội dung hiển thị trên LCD:**
   - `lcd_update()` nhận `system_mode == MODE_TUNING`, chuyển giao diện sang menu chỉnh thời gian (`TUNING`), hiển thị loại đèn (`tuning_target`), giá trị tạm (`tuning_value`) và thông số môi trường nếu còn dòng trống.
5. **Đảm bảo an toàn:**
   - Hai tuyến không ở trạng thái đối lập Xanh/Đỏ hoạt động nửa chừng; nếu hệ thống đang nhấp nháy Vàng/Đỏ khẩn cấp từ `MANUAL` thì được reset timer sạch sẽ trước khi `TUNING` điều khiển đèn.

#### 2.3.3 Từ chế độ chỉnh thời gian về chế độ tự động (`MODE_TUNING` → `MODE_AUTOMATIC`)

1. **Kiểm tra hợp lệ & xử lý biến thời gian:**
   - Trước khi áp dụng bộ thời gian mới, kiểm tra đồng thời:
     - Ngưỡng biên hợp lệ `[min, max]` của từng đèn (`time_red`, `time_green`, `time_amber` — ngưỡng cụ thể do Người 2 chốt trong `fsm_tuning`).
     - Ràng buộc cân bằng chu kỳ: $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$.
   - Nếu **hợp lệ**: cập nhật vào `time_red`, `time_green`, `time_amber`.
   - Nếu **không hợp lệ**: tuyệt đối không ghi đè; giữ nguyên bộ thời gian hợp lệ trước đó và hiển thị cảnh báo lên LCD *(quy tắc chuẩn hóa/từ chối cụ thể do Người 2 chốt trong `fsm_tuning`)*.
2. **Trạng thái đèn của 2 tuyến ngay sau khi chuyển:**
   - Sau khi `fsm_tuning` hoàn tất xác nhận, `mode_manager` đặt `system_mode = MODE_AUTOMATIC` và đưa `fsm_automatic` về **`AUTO_INIT`** để bắt đầu chu trình mới an toàn từ `AUTO_RED1_GREEN2` (`traffic_set_both(LIGHT_RED, LIGHT_GREEN)`).
3. **Software timer và task trong scheduler:**
   - Gọi `software_timer_reset(SOFT_TIMER_BLINK)` để ngắt nhấp nháy của chế độ chỉnh thời gian.
   - `AUTO_INIT` nạp lại `SOFT_TIMER_AUTO_PHASE = time_green * 1000 ms` và `SOFT_TIMER_AUTO_1S = 1000 ms`.
4. **Nội dung hiển thị trên LCD:**
   - `lcd_update()` chuyển từ màn hình `TUNING` về màn hình `AUTO`, hiển thị đếm ngược theo bộ thời gian mới (`counter_lane1 = time_red`, `counter_lane2 = time_green`).
5. **Đảm bảo an toàn:**
   - Nhờ ràng buộc $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$, hai tuyến không bao giờ bị lệch pha gây cùng Xanh ở các chu kỳ tiếp theo; việc khởi động lại từ `AUTO_INIT` đảm bảo timer và đèn luôn đồng bộ ngay từ giây đầu tiên.

#### 2.3.4 Từ chế độ bằng tay về chế độ tự động (`MODE_MANUAL` → `MODE_AUTOMATIC`)

1. **Sự kiện kích hoạt:** Người vận hành nhấn `BUTTON_USER` (quay nhanh về tự động) hoặc `SOFT_TIMER_MODE_TIMEOUT` hết hạn *(nếu nhóm bật auto-return)*.
2. **Trạng thái đèn:** Chuyển qua `AUTO_INIT` vào pha `AUTO_RED1_GREEN2` bằng `traffic_set_both(LIGHT_RED, LIGHT_GREEN)`. Nếu đang từ `MAN_GREEN1_RED2`, hàm `traffic_set_both()` đảm bảo tắt `GREEN1` trước khi bật `GREEN2`.
3. **Software timer & task:** Gọi `software_timer_reset(SOFT_TIMER_BLINK)` và `software_timer_reset(SOFT_TIMER_MODE_TIMEOUT)`; sau đó `AUTO_INIT` nạp `SOFT_TIMER_AUTO_PHASE` và `SOFT_TIMER_AUTO_1S`.
4. **Biến thời gian & LCD:** Giữ nguyên `time_red`, `time_green`, `time_amber`; đặt lại `counter_lane1/2` theo pha khởi đầu và để `lcd_update()` cập nhật giao diện `AUTO`.
5. **Đảm bảo an toàn:** Nếu rời `MAN_BLINK_AMBER` hoặc `MAN_ALL_RED`, mọi timer nhấp nháy đã bị dừng trước khi `fsm_automatic` ghi trạng thái mới, tránh việc `SOFT_TIMER_BLINK` ghi đè `LIGHT_OFF` vào pha tự động.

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

| Task | Delay (ms) | Period (ms) | Mô tả |
| :--- | :---: | :---: | :--- |
| `software_timer_run` | 0 | 10 | Đã gắn trong `main.c` (`DELAY = 0U, PERIOD = 1U`): cập nhật các kênh `software_timer`. |
| `button_reading` | 0 | 10 | Đã gắn trong `main.c` (`DELAY = 0U, PERIOD = 1U`): quét và chống dội 5 nút nhấn. |
| `fsm_run` *(dự kiến)* | 0 | 10–20 | Chạy `mode_manager` và FSM tương ứng với `system_mode`. |
| `lcd_update` *(dự kiến)* | 0 | 200–500 | Đọc tập trung trạng thái từ `global.h` và cập nhật nội dung LCD I2C. |
| `dht20_trigger` *(dự kiến)* | 0 | 2000 | Gửi lệnh kích đo DHT20 (`0xAC, 0x33, 0x00`) và đặt one-shot đọc kết quả. |
| `dht20_read_result` *(one-shot, dự kiến)* | 80 | 0 | Đọc kết quả nhiệt độ/độ ẩm sau 80 ms (`DELAY = 8U, PERIOD = 0U`), tự xóa sau khi chạy. |

**Cấu hình ngắt timer tick (`TIM2`):**
Hệ thống cấu hình `SYSCLK = 64 MHz` (từ `HSI/2 * PLL16`), `APB1 Prescaler = /2` (32 MHz) nên clock cấp cho `TIM2` là $f_{\text{TIM2}} = 64\text{ MHz}$. Trong `MX_TIM2_Init()` (`main.c`), chọn `Prescaler (PSC) = 6399` và `Period (ARR) = 99`:

$$T = \frac{(PSC + 1) \times (ARR + 1)}{f_{\text{TIM2}}} = \frac{(6399 + 1) \times (99 + 1)}{64\,000\,000} = \frac{640\,000}{64\,000\,000} = 0{,}01\text{ s} = 10\text{ ms}$$

### 3.3 Hiện thực các module phụ trợ

> **[Hướng dẫn]** Mỗi module trình bày: chức năng, giao diện hàm (API) trong file `.h`, giải thích phần hiện thực quan trọng. Đây thường là các module phụ thuộc phần cứng.

#### 3.3.1 Software Timer

Module `software_timer` (`Core/Inc/software_timer.h`, `Core/Src/software_timer.c`) cung cấp 4 kênh timer phần mềm độc lập chạy theo nhịp `SOFT_TIMER_TICK_MS = 10U` (được cập nhật bởi task `software_timer_run` trên scheduler mỗi 10 ms):

- `SOFT_TIMER_AUTO_PHASE`: đếm thời gian còn lại của pha đèn hiện tại trong `MODE_AUTOMATIC`.
- `SOFT_TIMER_AUTO_1S`: nhịp 1 giây phục vụ cập nhật bộ đếm ngược.
- `SOFT_TIMER_BLINK`: chu kỳ nhấp nháy đèn phản hồi trong `MODE_MANUAL` / `MODE_TUNING` (250 ms ON / 250 ms OFF = 2 Hz).
- `SOFT_TIMER_MODE_TIMEOUT`: đếm thời gian chờ (idle timeout) để tự quay về `MODE_AUTOMATIC` khi không thao tác.

**Đặc điểm cài đặt chính:**
- `software_timer_set(timer_id, duration_ms)` kiểm tra biên `timer_id`, làm tròn lên bội số của 10 ms (`ticks = duration_ms / 10`, cộng 1 nếu có dư); nếu `duration_ms == 0` thì bật cờ hết hạn ngay.
- `software_timer_reset(timer_id)` đưa cả `timer_counter` và `timer_flag` về `0`, dùng khi chuyển chế độ để tránh timer cũ gây tác động ngoài ý muốn.
- `software_timer_is_expired(timer_id)` tự động xóa cờ `timer_flag` về `0` khi trả về `1`, đảm bảo mỗi lần timeout chỉ kích hoạt đúng một lần.
- `software_timer_get_remaining_ms(timer_id)` trả về thời gian còn lại (làm tròn xuống theo bội số 10 ms) để FSM tính bộ đếm ngược hiển thị lên LCD.

#### 3.3.2 Button
> **[Hướng dẫn]** Giải thích cơ chế chống dội (debounce), phát hiện nhấn giữ (long press) nếu có.

`[Nội dung]`

#### 3.3.3 Module điều khiển đèn giao thông

Module `traffic_light` (`Core/Inc/traffic_light.h`, `Core/Src/traffic_light.c`) đóng gói hoàn toàn việc điều khiển 2 module đèn giao thông 2 chân tín hiệu (`TL1_A/B` = `PB3/PB5`, `TL2_A/B` = `PB4/PB10`), giúp các file FSM không gọi trực tiếp `HAL_GPIO_WritePin`.

- **Tái sử dụng kiểu dữ liệu chung:** Dùng trực tiếp `TrafficState_t` từ `global.h` (`LIGHT_OFF`, `LIGHT_RED`, `LIGHT_GREEN`, `LIGHT_AMBER`) và đồng bộ biến `lane1_state`, `lane2_state` cho `lcd_update()`.
- **Bảng mã 2 chân dễ cấu hình:** Ánh xạ 4 trạng thái qua 8 macro `TRAFFIC_CODE_{OFF,RED,GREEN,AMBER}_{A,B}` trong `traffic_light.h`; sau khi đo kiểm thực tế trên mạch chỉ cần cập nhật các macro này mà không phải sửa logic driver hay FSM.
- **Cache trạng thái (tránh ghi GPIO dư thừa):** Duy trì `prev_lane_state[2]` khởi tạo bằng giá trị sentinel `0xFFU` (học theo mẫu `LAB_3`). Khi FSM gọi lại cùng một trạng thái đèn thì bỏ qua lệnh ghi GPIO; riêng `traffic_init()` reset cache và ép xuất `LIGHT_OFF` cho cả 2 tuyến.
- **Cơ chế bảo vệ an toàn hai tuyến không cùng `LIGHT_GREEN`:**
  - `traffic_set(lane, state)`: nếu yêu cầu bật `LIGHT_GREEN` trong khi tuyến đối diện đang `LIGHT_GREEN`, driver tự chuyển tuyến đối diện về `LIGHT_RED` trước.
  - `traffic_set_both(lane1, lane2)`: nếu cả hai cùng yêu cầu `LIGHT_GREEN`, driver fallback an toàn về `(LIGHT_RED, LIGHT_RED)`; nếu hoán đổi `LIGHT_GREEN` giữa 2 tuyến thì luôn ghi tuyến rời `LIGHT_GREEN` trước để không xuất hiện xung trùng Xanh thoáng qua.
- **Helper nhấp nháy không chặn (2 Hz):** `traffic_blink_both(state, turn_on)`, `traffic_blink_start(state)` và `traffic_blink_run(state)` dùng `SOFT_TIMER_BLINK` với chu kỳ `TRAFFIC_BLINK_PERIOD_MS = 250U`.

#### 3.3.4 DHT20 và LCD (I2C)
> **[Hướng dẫn]** Trình bày địa chỉ I2C, trình tự giao tiếp đọc dữ liệu DHT20, công thức chuyển đổi nhiệt độ/độ ẩm, và các hàm hiển thị LCD.

`[Nội dung]`

| Module | File | Các hàm chính (API) |
| :--- | :--- | :--- |
| Software Timer | `software_timer.h` / `.c` | `software_timer_init`, `software_timer_set`, `software_timer_reset`, `software_timer_is_expired`, `software_timer_get_remaining_ms`, `software_timer_run` |
| Button | `button.h` / `.c` | `button_init`, `button_reading`, `isButtonPressed`, `isButtonLongPressed` |
| Traffic light | `traffic_light.h` / `.c` | `traffic_init`, `traffic_set`, `traffic_set_both`, `traffic_get`, `traffic_all_off`, `traffic_all_red`, `traffic_blink_both`, `traffic_blink_start`, `traffic_blink_run` |
| DHT20 | `[...].h` / `.c` | [...] |
| LCD | `[...].h` / `.c` | [...] |

### 3.4 Thiết kế máy trạng thái

> **[Hướng dẫn]** Vẽ chi tiết từng máy trạng thái. Mỗi trạng thái ghi rõ trạng thái đèn của 2 tuyến; mỗi cung ghi rõ sự kiện và hành động. Kèm bảng chuyển trạng thái.

#### 3.4.1 Máy trạng thái chế độ tự động

![Hình 3.1: Máy trạng thái chế độ tự động](diagrams/fsm_automatic.png)

*Hình 3.1: Máy trạng thái chế độ tự động ([nguồn Draw.io](diagrams/fsm_automatic.drawio))*

| Trạng thái | Tuyến 1 | Tuyến 2 | Sự kiện | Trạng thái kế | Hành động |
| :--- | :---: | :---: | :--- | :--- | :--- |
| `AUTO_INIT` | – | – | Khởi tạo / quay về từ mode khác | `AUTO_RED1_GREEN2` | `traffic_set_both(LIGHT_RED, LIGHT_GREEN)`; đặt `SOFT_TIMER_AUTO_PHASE = time_green * 1000 ms`, `SOFT_TIMER_AUTO_1S = 1000 ms`. |
| `AUTO_RED1_GREEN2` | Đỏ | Xanh | `SOFT_TIMER_AUTO_PHASE` hết hạn | `AUTO_RED1_AMBER2` | `traffic_set_both(LIGHT_RED, LIGHT_AMBER)`; đặt `SOFT_TIMER_AUTO_PHASE = time_amber * 1000 ms`. |
| `AUTO_RED1_AMBER2` | Đỏ | Vàng | `SOFT_TIMER_AUTO_PHASE` hết hạn | `AUTO_GREEN1_RED2` | `traffic_set_both(LIGHT_GREEN, LIGHT_RED)`; đặt `SOFT_TIMER_AUTO_PHASE = time_green * 1000 ms`. |
| `AUTO_GREEN1_RED2` | Xanh | Đỏ | `SOFT_TIMER_AUTO_PHASE` hết hạn | `AUTO_AMBER1_RED2` | `traffic_set_both(LIGHT_AMBER, LIGHT_RED)`; đặt `SOFT_TIMER_AUTO_PHASE = time_amber * 1000 ms`. |
| `AUTO_AMBER1_RED2` | Vàng | Đỏ | `SOFT_TIMER_AUTO_PHASE` hết hạn | `AUTO_RED1_GREEN2` | `traffic_set_both(LIGHT_RED, LIGHT_GREEN)`; đặt `SOFT_TIMER_AUTO_PHASE = time_green * 1000 ms`. |
| Mọi pha `AUTO_*` | Theo pha | Theo pha | `isButtonPressed(BUTTON_USER)` | `AUTO_INIT` | Reset chu trình tự động về đầu pha `AUTO_RED1_GREEN2`. |

**Cách tính bộ đếm ngược (`counter_lane1`, `counter_lane2`) hiển thị LCD:**
Từ `remaining_ms = software_timer_get_remaining_ms(SOFT_TIMER_AUTO_PHASE)`, làm tròn lên giây nguyên (`ceil(remaining_ms / 1000)`):
- Ở `AUTO_RED1_GREEN2`: `counter_lane1 = ceil(remaining_ms / 1000) + time_amber`, `counter_lane2 = ceil(remaining_ms / 1000)`.
- Ở `AUTO_RED1_AMBER2` và `AUTO_AMBER1_RED2`: `counter_lane1 = counter_lane2 = ceil(remaining_ms / 1000)`.
- Ở `AUTO_GREEN1_RED2`: `counter_lane1 = ceil(remaining_ms / 1000)`, `counter_lane2 = ceil(remaining_ms / 1000) + time_amber`.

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
| `MAN_BLINK_AMBER` | Nhấp nháy Vàng (2 Hz) | Nhấp nháy Vàng (2 Hz) | `BUTTON_3` (từ `MAN_CYCLE` / `MAN_ALL_RED`) / `BUTTON_3` hoặc `BUTTON_4` (tắt) / `BUTTON_2` | `MAN_BLINK_AMBER` / `MAN_ALL_RED` / `MAN_RED1_GREEN2` | Gọi `traffic_blink_start(LIGHT_AMBER)` khi vào và `traffic_blink_run(LIGHT_AMBER)` trong vòng chạy; dừng `SOFT_TIMER_BLINK` khi rời trạng thái. |
| `MAN_ALL_RED` | Đỏ | Đỏ | `BUTTON_4` (từ `MAN_CYCLE` / `MAN_BLINK_AMBER`) / `BUTTON_3` / `BUTTON_2` | `MAN_ALL_RED` / `MAN_BLINK_AMBER` / `MAN_RED1_GREEN2` | Gọi `traffic_all_red()` và `software_timer_reset(SOFT_TIMER_BLINK)` — trạng thái dừng khẩn cấp an toàn. |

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