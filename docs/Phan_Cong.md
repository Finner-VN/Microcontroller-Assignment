# PHÂN CÔNG CÔNG VIỆC VÀ NGUYÊN TẮC PHỐI HỢP

**Môn học:** Vi xử lý – Vi điều khiển (CO3009)  
**Đề tài:** Hệ thống đèn giao thông 2 tuyến đường trên mạch XNUCLEO-F103RB  
**Nhóm:** [XX]  
**Thành viên:**
- **Người 1 – Core, Traffic Control & Integration:** Nguyễn Thanh Duy
- **Người 2 – Input, I2C Peripherals & Tuning/UI:** Nguyễn Cao Bình

> Tài liệu này quy định người chịu trách nhiệm chính, đầu ra cần bàn giao và cách phối hợp giữa hai thành viên. Đây là kế hoạch phân công tối ưu dựa trên mức độ phụ thuộc phần cứng thực tế và việc tái sử dụng nền tảng Scheduler/FSM từ các bài thí nghiệm trước; các thông số phần cứng, API và hành vi chưa được nhóm kiểm chứng phải được cập nhật theo kết quả triển khai thực tế.

---

## 1. Mục tiêu và nguyên tắc phân công

Nhóm chia công việc theo **module độc lập và chuỗi phụ thuộc phần cứng** để hạn chế sửa trùng file, tránh nút thắt chờ đợi khi gỡ lỗi I2C/LCD và tối ưu thời gian kiểm thử trên mạch thật:

- **Người 1** phụ trách nền tảng thời gian thực và khối điều khiển đèn cốt lõi: cấu hình dự án `.ioc`, `scheduler` $O(1)$, `software_timer`, `traffic_light`, `fsm_automatic`, `fsm_manual` và bộ điều phối chuyển chế độ (Mode Manager).
- **Người 2** phụ trách khối tương tác người dùng, ngoại vi I2C và cấu hình thông số: đo đạc phần cứng ban đầu, `button` (ưu tiên làm trước để mở khóa FSM), `dht20` (đọc 2 pha không chặn), `lcd` I2C và `fsm_tuning`.
- **Cả hai** cùng thống nhất kiến trúc, hợp đồng giao diện trong `global.h` và các file `.h`, quy tắc an toàn khi chuyển chế độ (30% trọng số điểm), kiểm thử biên, demo và rà soát báo cáo.

Phân công chính không có nghĩa thành viên còn lại không cần hiểu module. Mỗi module đều có bước review chéo để bảo đảm cả hai nắm vững bản chất thuật toán và thiết kế tổng thể khi bảo vệ.

---

## 2. Bảng phân công tổng quan

| Hạng mục | Người chịu trách nhiệm chính | Người phối hợp/review | Đầu ra cần có |
| :--- | :--- | :--- | :--- |
| Rà soát project STM32CubeIDE hiện có (`TrafficLight_F103RB/trafficLight`), kiểm tra board `NUCLEO-F103RB`, `SYS > Debug = Serial Wire`, tạo nhánh `dev` | **Người 1** | Người 2 kiểm tra | Project gốc build sạch, nạp ổn định, giải phóng chân JTAG (`PB3`, `PB4`), đã có nhánh `dev` |
| Rà soát & sửa cấu hình `.ioc`: GPIO, remap `I2C1` (`PB8/PB9`), sửa `TIM2` đúng **10 ms** theo `f_TIM = 64 MHz` và bật `TIM2_IRQn` trong NVIC | **Người 1** | Người 2 kiểm tra mapping chân | File `.ioc` chuẩn (`PSC/ARR` đúng 10 ms, đã bật NVIC `TIM2`), `stm32f1xx_it.c` có `TIM2_IRQHandler` |
| Kiểm thử phần cứng ban đầu: LED (`PA5` / kiểm tra `PC9` nếu có), 4 tổ hợp 2 module đèn, 4–5 nút nhấn (`D7–D10`, `PC13`), I2C scan | **Người 2** tổng hợp kết quả ngoại vi | Người 1 hỗ trợ cấu hình/debug | Bảng chân D3–D10, mức logic nút (xác nhận Pull), bảng tổ hợp 2 chân đèn, địa chỉ I2C DHT20 & LCD |
| Scheduler $O(1)$ (có hỗ trợ one-shot task) | **Người 1** | Người 2 review và chạy test | `scheduler.h/.c`, kiểm thử Add/Delete/Update/Dispatch và one-shot |
| Software Timer | **Người 1** | Người 2 review API | `software_timer.h/.c`, API và quy ước đơn vị thời gian rõ ràng |
| Traffic Light | **Người 1** | Người 2 đối chiếu bảng tổ hợp đèn | `traffic_light.h/.c`, API điều khiển độc lập 2 tuyến đèn |
| Button (Ưu tiên hoàn thành sớm) | **Người 2** | Người 1 review & tích hợp FSM | `button.h/.c`, debounce, nhấn/nhấn giữ, cơ chế clear cờ sự kiện |
| DHT20 (Non-blocking) | **Người 2** | Người 1 hỗ trợ tích hợp one-shot task | `dht20.h/.c`, đọc nhiệt độ/độ ẩm 2 pha không dùng `HAL_Delay()` trong vòng lặp |
| LCD I2C | **Người 2** | Người 1 thống nhất bố cục hiển thị | `lcd.h/.c`, API hiển thị chuỗi/số, đếm ngược, nhiệt độ/độ ẩm và giao diện từng mode |
| FSM Automatic | **Người 1** | Người 2 review tình huống đèn/an toàn | `fsm_automatic.h/.c`, sơ đồ và bảng chuyển trạng thái |
| FSM Manual | **Người 1** | Người 2 review thao tác nút | `fsm_manual.h/.c`, sơ đồ và bảng chuyển trạng thái bằng tay |
| FSM Tuning | **Người 2** | Người 1 review ràng buộc thời gian | `fsm_tuning.h/.c`, sơ đồ, quy tắc tăng/giảm/kiểm tra hợp lệ & cập nhật thời gian |
| Điều phối ba chế độ lớn và tích hợp luồng chuyển chế độ | **Người 1** điều phối tích hợp; **cả hai cùng thiết kế quy tắc** | Người 2 kiểm thử các tình huống biên | Sơ đồ chuyển chế độ, bảng sự kiện/hành động an toàn, code Mode Manager |
| Kiểm thử module độc lập & test biên | Mỗi người test module phụ trách; **Người 2** chủ trì bộ test biên | Người còn lại test chéo | Kết quả test từng module và biên bản xử lý lỗi biên |
| Kiểm thử hệ thống ổn định & Demo | **Cả hai** | — | Checklist nghiệm thu, kịch bản demo trực tiếp trên mạch XNUCLEO-F103RB |
| Báo cáo theo template CO3009 | Mỗi người viết phần tương ứng; **cả hai rà soát** | — | File `CO3009_Nhom<XX>_Report.pdf` thống nhất với code và lịch sử commit |
| README, GitHub, tag/commit nộp bài | **Người 1** tổng hợp; **Người 2** kiểm tra | Cả hai xác nhận bản cuối | `README.md`, repo sạch, tag `v1.0-final` và commit hash cuối |

---

## 3. Chi tiết nhiệm vụ và tiêu chí hoàn thành

### 3.1. Người 1 – Core, Traffic Control & Integration

#### A. Rà soát cấu hình dự án và nền tảng thời gian

**Công việc**
- Kiểm tra project hiện có (`TrafficLight_F103RB/trafficLight/trafficLight.ioc`): đúng board **NUCLEO-F103RB** và `System Core > SYS > Debug = Serial Wire` (giải phóng chân `PB3`, `PB4` và tránh khóa nạp sau lần đầu).
- Rà soát cấu hình GPIO cho 2 module đèn (`D3–D6`: `TL1_A/B`, `TL2_A/B`), 4 nút nhấn (`D7–D10`: `BTN_1..BTN_4`) và nút `USER` (`PC13` – thống nhất với Người 2 để chuyển về `GPIO_Input` nếu đọc polling chung trong `button.c`, và chỉnh Pull-up/Pull-down cho `BTN_1..4` nếu mạch không có điện trở kéo ngoài).
- Kiểm tra `I2C1` đã **remap sang `PB8` (SCL) / `PB9` (SDA)** để khớp khe Grove I2C và tránh đụng chân `PB6` của `BTN_4` (`D10`).
- **Sửa lại cấu hình `TIM2` về đúng 10 ms:** hiện tại `SystemClock_Config` chạy ở `64 MHz` (`APB1TimFreq_Value = 64 MHz`) nhưng `.ioc` đang để `PSC = 7999`, `ARR = 9` (tạo chu kỳ `1.25 ms`). Cần tính lại về `10 ms` (ví dụ `PSC = 6399, ARR = 99` hoặc `PSC = 7999, ARR = 79`), **bật ngắt `TIM2_IRQn` trong NVIC** (hiện chưa bật trong `.ioc`) và gọi `HAL_TIM_Base_Start_IT(&htim2)` trong `main.c`.
- Tạo nhánh `dev` từ `main` để làm nhánh tích hợp chung cho các nhánh `feature/*`.

**Đầu ra**
- Project STM32CubeIDE build không lỗi và nạp ổn định nhiều lần.
- File `.ioc`, `main.c`, `stm32f1xx_it.c` đã cấu hình đúng `TIM2` 10 ms + NVIC và ghi lại thông số clock/timer đầy đủ.

#### B. Scheduler $O(1)$ và Software Timer

**File phụ trách**
- `Core/Inc/scheduler.h`, `Core/Src/scheduler.c`
- `Core/Inc/software_timer.h`, `Core/Src/software_timer.c`

**Công việc**
- Port và hoàn thiện các hàm `SCH_Init`, `SCH_Add_Task`, `SCH_Delete_Task`, `SCH_Update`, `SCH_Dispatch_Tasks`.
- Tổ chức danh sách task theo **Delay tương đối** để `SCH_Update()` chỉ xử lý phần tử đầu danh sách, bảo đảm độ phức tạp **$O(1)$**.
- Hỗ trợ đầy đủ task tuần hoàn (`Period > 0`) và **one-shot task (`Period = 0`)** tự xóa/không lập lịch lại sau khi chạy.
- Hiện thực `software_timer` được cập nhật bởi một task chu kỳ 10 ms trên scheduler; cung cấp API `setTimer`, kiểm tra cờ timeout và reset cờ cho các FSM.

**Tiêu chí hoàn thành**
- Chạy đồng thời nhiều task khác chu kỳ, chèn đầu/giữa/cuối và xóa task bất kỳ không làm lệch thời điểm các task còn lại.
- One-shot task chạy đúng 1 lần duy nhất.

#### C. Traffic Light

**File phụ trách**
- `Core/Inc/traffic_light.h`, `Core/Src/traffic_light.c`

**Công việc**
- Đóng gói thao tác ghi 2 chân GPIO cho mỗi tuyến đèn thành các API mức logic (`traffic_set(lane, state)`, `traffic_init()`, ...).
- Ánh xạ các trạng thái `RED`, `GREEN`, `AMBER`, `OFF` theo đúng bảng tổ hợp 2 tín hiệu do Người 2 đo kiểm thực tế trên mạch.
- Bảo đảm các file FSM không gọi trực tiếp `HAL_GPIO_WritePin`.

#### D. FSM Automatic, FSM Manual và điều phối chuyển chế độ

**File phụ trách**
- `Core/Inc/fsm_automatic.h`, `Core/Src/fsm_automatic.c`
- `Core/Inc/fsm_manual.h`, `Core/Src/fsm_manual.c`
- `Core/Inc/global.h`, `Core/Src/global.c` và file điều phối chế độ (Mode Manager).

**Công việc**
- **FSM Automatic:** Hiện thực chu trình 4 pha cơ bản (`RED1_GREEN2` $\rightarrow$ `RED1_AMBER2` $\rightarrow$ `GREEN1_RED2` $\rightarrow$ `AMBER1_RED2`), chuyển trạng thái bằng software timer và cập nhật biến đếm ngược từng giây cho LCD hiển thị.
- **FSM Manual:** Hiện thực chuyển trạng thái đèn bằng tay thông qua API của module `button` (do Người 2 cung cấp), bảo đảm không bao giờ tạo tổ hợp hai tuyến cùng bật đèn Xanh.
- **Mode Manager:** Quản lý luồng chuyển đổi giữa `AUTOMATIC` $\leftrightarrow$ `MANUAL` $\leftrightarrow$ `TUNING`, khởi tạo lại timer/trạng thái đèn an toàn tại mọi điểm chuyển.

---

### 3.2. Người 2 – Input, I2C Peripherals & Tuning/UI

#### A. Kiểm thử và ghi nhận phần cứng ban đầu

**Công việc**
- Đối chiếu schematic XNUCLEO-F103RB và xác minh thực tế trên board khớp với `trafficLight.ioc`:
  - Cặp chân điều khiển Đèn 1 (`D3–D4` $\rightarrow$ `PB3`, `PB5` / `TL1_A`, `TL1_B`) và Đèn 2 (`D5–D6` $\rightarrow$ `PB4`, `PB10` / `TL2_A`, `TL2_B`).
  - Các chân Nút nhấn 1–4 (`D7–D10` $\rightarrow$ `PA8`, `PA9`, `PC7`, `PB6` / `BTN_1..BTN_4`) và nút `USER` (`PC13` / `B1`).
  - Xác nhận thực tế xem mạch có sử dụng LED `PC9` ngoài `PA5` (`LD2`) hay không (hiện `.ioc` mới cấu hình `PA5`).
- Chạy test xuất 4 tổ hợp `(0,0)`, `(0,1)`, `(1,0)`, `(1,1)` cho cả 2 module đèn để lập bảng ánh xạ màu chính xác.
- Kiểm tra mức logic khi nhấn/nhả của các nút nhấn và xác nhận mạch nút `D7–D10` đã có điện trở kéo ngoài chưa (vì `.ioc` hiện đang để `GPIO_NOPULL`).
- Chạy đoạn mã I2C scan trên `I2C1` để xác nhận thiết bị và ghi lại địa chỉ 7-bit của **DHT20** và **LCD**.

**Đầu ra**
- Hoàn thiện các bảng phần cứng dùng trực tiếp cho Mục 3.1 của báo cáo.

#### B. Button (Ưu tiên triển khai đầu tiên ở GĐ 2)

**File phụ trách**
- `Core/Inc/button.h`, `Core/Src/button.c`

**Công việc**
- Viết task đọc nút nhấn định kỳ mỗi 10 ms chạy trên scheduler.
- Hiện thực chống dội phím (debounce) bằng thanh ghi dịch/đếm mẫu liên tiếp; hỗ trợ sự kiện nhấn đơn (`isButtonPressed`) và nhấn giữ (`isButtonLongPressed`) theo thiết kế nhóm.
- Quy định cơ chế tự động xóa cờ sự kiện ngay khi hàm đọc trả về `1` để tránh một lần nhấn bị kích hoạt nhiều lần.

**Tiêu chí hoàn thành**
- Bàn giao sớm header `button.h` ổn định để Người 1 tích hợp vào `fsm_manual` và Mode Manager.

#### C. DHT20 và LCD I2C

**File phụ trách**
- `Core/Inc/dht20.h`, `Core/Src/dht20.c`
- `Core/Inc/lcd.h`, `Core/Src/lcd.c`

**Công việc DHT20**
- Giao tiếp cảm biến qua `I2C1` theo đúng quy trình khởi tạo và đọc thanh ghi trạng thái của DHT20.
- **Quy tắc bắt buộc (Non-blocking):** Chỉ được dùng `HAL_Delay()` trong hàm `dht20_init()` trước khi chạy scheduler. Trong quá trình vận hành, tách việc đọc thành 2 pha:
  1. Task định kỳ (ví dụ mỗi 2 giây) gửi lệnh kích đo (`0xAC, 0x33, 0x00`), sau đó gọi `SCH_Add_Task(dht20_read_result, 8, 0)` (one-shot task 80 ms với tick 10 ms); bảo đảm không xếp chồng nhiều one-shot task nếu lần đọc trước chưa hoàn tất.
  2. Hàm `dht20_read_result` đọc 6–7 byte dữ liệu, kiểm tra bit busy/CRC và cập nhật biến nhiệt độ, độ ẩm dùng chung.
- Dùng timeout `HAL_I2C_*` ngắn (ví dụ 5–10 ms) và xử lý lỗi khi cảm biến chưa sẵn sàng để tránh làm trễ nhịp scheduler 10 ms.

**Công việc LCD**
- Hiện thực khởi tạo LCD I2C (chip mở rộng PCF8574), xóa màn hình, định vị con trỏ, in chuỗi và số nguyên/thập phân.
- Xây dựng task `lcd_update()` chạy định kỳ (200–500 ms), **đọc tập trung trạng thái từ `global.h`** (`system_mode`, trạng thái đèn 2 tuyến, `counter_lane1/2`, `dht20_data`, thông số tuning) để hiển thị nội dung phù hợp cho cả 3 chế độ (`AUTOMATIC`, `MANUAL`, `TUNING`). Nhờ đó các FSM của Người 1 không cần gọi trực tiếp `lcd_*` và tránh xung đột bus `I2C1`.
- Hạn chế gọi lệnh clear toàn màn hình (`0x01`) trong chu kỳ cập nhật thường xuyên (chỉ ghi đè vị trí cần cập nhật hoặc clear khi đổi mode) để tránh nháy màn hình và tốn thời gian blocking.

#### D. FSM Tuning

**File phụ trách**
- `Core/Inc/fsm_tuning.h`, `Core/Src/fsm_tuning.c`

**Công việc**
- Hiện thực luồng chọn loại đèn cần chỉnh (`RED`, `GREEN`, `AMBER`), tăng/giảm giá trị thời gian bằng nút nhấn (và nhấn giữ nếu có), hiển thị trực tiếp giá trị đang điều chỉnh lên LCD.
- Kiểm tra tính hợp lệ của bộ thời gian mới trước khi lưu và thoát về `AUTOMATIC` (ví dụ: giới hạn `[min, max]` và ràng buộc cân bằng chu kỳ $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$).
- Xử lý rõ ràng trường hợp người dùng xác nhận giá trị không hợp lệ (cảnh báo trên LCD / tự động cân bằng hoặc khôi phục giá trị hợp lệ trước đó, tuyệt đối không áp dụng giá trị lỗi gây lệch pha 2 tuyến).

---

## 4. Các quyết định kỹ thuật phải chốt trước khi code FSM

Hai thành viên thống nhất và điền vào bảng này ngay sau khi hoàn tất kiểm thử phần cứng ban đầu:

| Chủ đề | Nội dung cần chốt | Người đề xuất |
| :--- | :--- | :--- |
| **Mapping chức năng nút & Pull** | Quy định rõ chức năng của Nút 1 (`D7`), Nút 2 (`D8`), Nút 3 (`D9`), Nút 4 (`D10`) và `USER` (`PC13`) trong từng chế độ (đối chiếu tài liệu đặc tả nhóm / `ThongBao_BTL_CO3009.md`); chốt cấu hình `PC13` (polling hay EXTI) và Pull-up/down của `D7–D10` | Cả hai |
| **Hợp đồng `global.h`** | Tên và kiểu dữ liệu của biến `system_mode`, trạng thái đèn hiện tại 2 tuyến, thời gian `time_red`, `time_green`, `time_amber` (đơn vị thống nhất là `ms` hoặc `giây`), biến đếm ngược `counter_lane1`, `counter_lane2`, struct `dht20_data`, thông số đang chỉnh ở `TUNING` | Người 1 soạn; cả hai duyệt |
| **Chu kỳ các task** | Tick scheduler = `10 ms`; `button_reading` = `10 ms`; `software_timer` = `10 ms`; `fsm_run` = `10–20 ms`; `lcd_update` = `200–500 ms`; `dht20_trigger` = `2000 ms` | Người 1 |
| **Kiến trúc LCD & Timeout I2C** | Chốt mô hình `lcd_update()` đọc tập trung state từ `global.h` (không gọi `lcd_*` rải rác trong từng pha FSM) và mức timeout I2C ngắn (5–10 ms) để bảo toàn nhịp 10 ms | Người 2 đề xuất; cả hai duyệt |
| **Quy tắc chuyển mode** | Với từng cung chuyển hợp lệ mà thiết kế hỗ trợ (`AUTO -> MAN`, `MAN -> TUNING`, `TUNING -> AUTO` và các cung quay lại/hai chiều nếu có): trạng thái đèn ngay sau khi chuyển, timer nào bị dừng/reset, LCD hiển thị gì | Cả hai (trọng tâm 30% điểm) |
| **Ràng buộc Tuning** | Ngưỡng `[min, max]` của từng đèn; quy tắc bắt buộc $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$ và cách xử lý khi nhập sai | Người 2 đề xuất; cả hai duyệt |

### 4.1. Quy tắc tách lớp API (Bắt buộc)

1. Các file `fsm_automatic.c`, `fsm_manual.c`, `fsm_tuning.c` **tuyệt đối không chứa** bất kỳ lệnh `HAL_GPIO_*`, `HAL_I2C_*`, `HAL_Delay()` hay truy cập thanh ghi nào.
2. Mọi thao tác phần cứng trong FSM phải đi qua các hàm khai báo trong `button.h`, `traffic_light.h`, `software_timer.h`, `lcd.h`, `dht20.h`.
3. Không tự ý đổi chữ ký hàm (tên hàm, tham số, kiểu trả về) trong file `.h` sau khi đã merge vào `dev` mà chưa thông báo cho người còn lại.

---

## 5. Lộ trình triển khai song song (4 Giai đoạn)

| Giai đoạn | Người 1 | Người 2 | Điều kiện chuyển giai đoạn (Gate) |
| :--- | :--- | :--- | :--- |
| **GĐ 1: Rà soát mạch & Project** | Rà soát `trafficLight.ioc`: xác nhận `NUCLEO-F103RB`, `Serial Wire`, `I2C1` (`PB8/PB9`), sửa `TIM2` từ `1.25 ms` về đúng **10 ms** (`f_TIM = 64 MHz`), bật `TIM2_IRQn`, thống nhất `PC13`/Pull nút và tạo nhánh `dev` | Đo chân D3–D10, test 4 tổ hợp 2 chân đèn, kiểm tra mức logic nút (có/không cần pull nội), kiểm tra `PC9`, chạy I2C scan tìm địa chỉ DHT20 & LCD | Nạp code ổn định nhiều lần; tick `TIM2` đúng 10 ms; chốt bảng mapping phần cứng và khung `global.h` |
| **GĐ 2: Lõi & Giao tiếp cơ bản** | Port & test `scheduler` ($O(1)$ + one-shot), `software_timer`, viết `traffic_light` | Viết & test **`button`** trước (debounce, nhấn/nhấn giữ), sau đó dựng khung `lcd` I2C | Scheduler pass test chèn/xóa/one-shot; `button` và `traffic_light` chạy độc lập trên mạch |
| **GĐ 3: Song song FSM & I2C** | Hiện thực `fsm_automatic`, `fsm_manual` và Mode Manager | Hoàn thiện `lcd`, viết `dht20` 2 pha non-blocking (dùng one-shot task 80 ms) và `fsm_tuning` | 3 FSM chạy riêng ổn định; LCD hiển thị đúng thông số và menu Tuning |
| **GĐ 4: Tích hợp, Test biên & Nộp** | Tích hợp toàn bộ vào `dev`, kiểm tra sạch lệnh `HAL_*` trong FSM và `HAL_Delay()` | Chạy bộ test case biên (chuyển mode lúc đèn Vàng, nhấn nút liên tục, nhập thời gian sai), test chạy ổn định liên tục | Merge `main`, gắn tag `v1.0-final`, hoàn thiện báo cáo PDF & kịch bản demo |

---

## 6. Nguyên tắc phối hợp Git và quản lý file dùng chung

### 6.1. Cấu trúc nhánh và Commit

```text
main (nhánh nộp bài ổn định)
  └── dev (nhánh tích hợp chung)
       ├── feature/scheduler-timer      (Người 1)
       ├── feature/traffic-light        (Người 1)
       ├── feature/fsm-auto-manual      (Người 1)
       ├── feature/button               (Người 2)
       ├── feature/dht20-lcd            (Người 2)
       └── feature/fsm-tuning           (Người 2)
```

- Mỗi thành viên bắt buộc commit bằng **tài khoản GitHub cá nhân** để làm căn cứ đánh giá đóng góp.
- Commit chia nhỏ theo từng chức năng hoàn chỉnh với message rõ ràng (ví dụ: `scheduler: implement O(1) relative-delay update`, `dht20: add non-blocking two-phase read via one-shot task`).
- Kiểm tra file `.gitignore` đã loại bỏ `Debug/`, `Release/`, `*.o`, `*.d`, `*.elf`, `*.map`, `*.su`, `.metadata/` trước khi push; không commit các thay đổi nhiễu tự sinh trong `.settings/` của STM32CubeIDE nếu không đổi cấu hình build.
- Lưu ý: Repo hiện mới có nhánh `main`, cần tạo nhánh `dev` từ `main` ngay ở GĐ 1 trước khi mở các nhánh `feature/*`.

### 6.2. Quản lý file dùng chung & Review

- **Người 1** là đầu mối quản lý trực tiếp các file dùng chung: `*.ioc`, `Core/Src/main.c`, `Core/Inc/global.h`, `Core/Src/global.c`.
- Khi Người 2 cần thêm biến dùng chung hoặc chỉnh cấu hình chân, hai người thống nhất trước rồi cập nhật đồng bộ để tránh xung đột `.ioc`.
- Mọi nhánh `feature/*` phải build sạch và được người còn lại review trước khi merge vào `dev`. Không sửa code trực tiếp trên `main`.

---

## 7. Phân công viết báo cáo theo mẫu CO3009

*(Lưu ý: Xóa hàng thành viên thứ 3 ở bảng trang bìa trong file `Template_Report_BTL_CO3009.md` và cập nhật tỷ lệ đóng góp khớp với lịch sử commit GitHub).*

| Mục báo cáo | Người viết chính | Người review/phối hợp |
| :--- | :--- | :--- |
| Trang bìa, Link GitHub, Tag/Commit hash cuối | **Người 1** tổng hợp | Người 2 xác nhận thông tin và tỷ lệ đóng góp |
| 1.1 Tổng quan (kèm ảnh chụp hệ thống thật), 1.2 Các chức năng | **Cả hai** | Cả hai đối chiếu với chức năng thực tế |
| 1.3 Sơ đồ khối hệ thống | **Người 1** dựng bản đầu | Người 2 review khối ngoại vi I2C/Input |
| 2.1 Tổng quan chế độ & chức năng nút, 2.2 FSM chuyển chế độ | **Cả hai** | Cả hai thống nhất sơ đồ và bảng chuyển |
| 2.3 Phân tích chuyển đổi giữa các chế độ lớn *(Phần trọng tâm)* | **Người 1** viết luồng `AUTO <-> MAN` & quản lý timer/task; **Người 2** viết luồng liên quan `TUNING` & cập nhật LCD | Cả hai duyệt chéo toàn bộ 5 tiêu chí an toàn |
| 3.1 Kết nối phần cứng (bảng chân D3–D10, tổ hợp đèn, địa chỉ I2C) | **Người 2** tổng hợp kết quả đo | Người 1 đối chiếu code `MX_GPIO_Init` / `.ioc` |
| 3.2 Hiện thực Scheduler $O(1)$ | **Người 1** | Người 2 review bảng độ phức tạp & kết quả test |
| 3.3.1 Software Timer & 3.3.3 Module điều khiển đèn giao thông | **Người 1** | Người 2 review API |
| 3.3.2 Button & 3.3.4 DHT20 và LCD (I2C) | **Người 2** | Người 1 review cơ chế non-blocking |
| 3.4.1–3.4.2 Thiết kế FSM Automatic & FSM Manual | **Người 1** | Người 2 review |
| 3.4.3 Thiết kế FSM Tuning | **Người 2** | Người 1 review |
| 3.5 Hiện thực máy trạng thái & chứng minh độc lập phần cứng | Mỗi người trích giải thích FSM mình viết | Người 1 tổng hợp quy ước đặt tên |
| 4.1 Kết quả đạt được, 4.2 Hạn chế & hướng phát triển | **Cả hai** | Đối chiếu biên bản kiểm thử thực tế |
| 4.3 Phân công và đóng góp | **Người 1** tổng hợp | Người 2 xác nhận khớp với trang bìa & Git |
| 5.1 Cấu trúc thư mục, 5.2 Build và nạp chương trình | **Người 1** | Người 2 kiểm tra lại theo hướng dẫn |
| 5.3 Hướng dẫn vận hành & kịch bản demo | **Người 2** | Người 1 review |
| Tài liệu tham khảo | **Cả hai** | Cả hai kiểm tra nguồn trích dẫn |

---

## 8. Kế hoạch kiểm thử tích hợp và nghiệm thu

### 8.1. Bộ test case tích hợp & tình huống biên (Cả hai cùng thực hiện)

1. **Khởi động / Reset:** Trạng thái ban đầu của chế độ, đèn 2 tuyến, bộ đếm ngược và nội dung LCD đúng thiết kế.
2. **Chu trình Automatic:** Đèn 2 tuyến luân phiên đúng thứ tự và thời gian cài đặt; đếm ngược trên LCD khớp với thời điểm chuyển đèn.
3. **Chuyển chế độ lúc đèn đang Vàng:** Nhấn nút chuyển từ `AUTOMATIC` sang `MANUAL` đúng lúc một tuyến đang bật đèn Vàng $\rightarrow$ kiểm tra timer cũ đã bị hủy/reset, đèn không tự nhảy sai pha và hai tuyến không bao giờ cùng Xanh.
4. **Chuyển sang Tuning & kiểm tra ràng buộc:** Điều chỉnh thời gian tăng/giảm chạm ngưỡng biên (`min`/`max`), thử xác nhận bộ thời gian vi phạm $T_{\text{Đỏ}} = T_{\text{Xanh}} + T_{\text{Vàng}}$ $\rightarrow$ hệ thống từ chối hoặc chuẩn hóa đúng quy tắc, không áp dụng giá trị lỗi sang `AUTOMATIC`.
5. **Nhấn nút nhanh / nhấn giữ / dội phím:** Nhấn liên tục các nút D7–D10 trong lúc chuyển trạng thái không làm treo hệ thống hoặc nhảy cóc 2 trạng thái.
6. **Cập nhật môi trường không chặn:** DHT20 đọc định kỳ mỗi 2 giây và cập nhật lên LCD mượt mà, không làm khựng nhịp đếm giây đèn giao thông hay trễ phản hồi nút nhấn.
7. **Kiểm thử ổn định liên tục:** Cho hệ thống chạy liên tục tối thiểu [15–30] phút và ghi nhận kết quả vào báo cáo.

### 8.2. Checklist trước khi nộp bài

- [ ] Project chọn đúng `NUCLEO-F103RB`, `SYS > Debug = Serial Wire`, `I2C1` remap `PB8/PB9`.
- [ ] `TIM2` tính đúng `PSC/ARR` cho chu kỳ **10 ms** theo `f_TIM` thực tế (`64 MHz`), đã bật `TIM2_IRQn` trong NVIC và gọi `HAL_TIM_Base_Start_IT(&htim2)`.
- [ ] `SCH_Update()` đạt $O(1)$, hỗ trợ đầy đủ `SCH_Add_Task`, `SCH_Delete_Task`, `SCH_Dispatch_Tasks` và one-shot task.
- [ ] Không còn lệnh `HAL_*` trong `fsm_*.c` và không còn `HAL_Delay()` trong luồng chạy scheduler.
- [ ] Cả 2 thành viên đều có lịch sử commit rõ ràng bằng tài khoản GitHub cá nhân.
- [ ] Nhánh `main` chứa bản chạy ổn định cuối cùng, đã gắn tag nộp bài (`v1.0-final`) và ghi commit hash lên trang bìa báo cáo.
- [ ] Báo cáo xuất PDF đúng tên `CO3009_Nhom<XX>_Report.pdf`, đã xóa toàn bộ ghi chú `[Hướng dẫn]` của template và cập nhật lại mục lục.

---

## 9. Thông số thực tế & Xác nhận phân công

| Hạng mục | Giá trị chốt / Thực tế |
| :--- | :--- |
| Nhánh phát triển / Tag nộp bài | `dev` $\rightarrow$ `main` / `v1.0-final` |
| Timer tick scheduler | `TIM2` – `10 ms` (`f_TIM = 64 MHz`, `PSC = ...`, `ARR = ...`) |
| Địa chỉ I2C DHT20 / LCD | `[0x..]` / `[0x..]` |
| Tỉ lệ đóng góp dự kiến / thực tế | Người 1: `[..]%` – Người 2: `[..]%` *(đối chiếu commit thực tế)* |

| Thành viên | Họ tên – MSSV | Vai trò | Ngày xác nhận |
| :--- | :--- | :--- | :--- |
| Người 1 | [Họ tên – MSSV] | Core, Traffic Control & Integration | [dd/mm/yyyy] |
| Người 2 | [Họ tên – MSSV] | Input, I2C Peripherals & Tuning/UI | [dd/mm/yyyy] |