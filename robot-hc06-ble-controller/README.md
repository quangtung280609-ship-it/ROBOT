# Robot HC-06 BLE Controller

Dự án gồm:

```text
robot-hc06-ble-controller/
├── index.html
├── style.css
├── script.js
├── README.md
└── arduino/
    └── robot_manual_hc06.ino
```

## 1. Lệnh điều khiển

```text
F : Tiến
B : Lùi
L : Rẽ trái
R : Rẽ phải
S : Dừng

0 : Khóa robot
1 : Mở robot

2 hoặc + : Tăng tốc
3 hoặc - : Giảm tốc
4 : Tốc độ tối đa

5 : Relay 1 ON
7 : Relay 1 OFF
8 : Relay 2 ON
9 : Relay 2 OFF
```

Code Arduino cũng nhận thêm bộ lệnh cũ:

```text
G : Tiến
H : Lùi
I : Trái
J : Phải
K : Dừng
```

## 2. Kết nối phần cứng

```text
Module TX  -> Arduino D8
Module RX  -> Arduino D9 qua chia áp nếu RX module chỉ chịu 3.3V
Module VCC -> 5V hoặc 3.3V tùy module
Module GND -> GND
```

BTS7960:

```text
BTS1_LPWM -> D2
BTS1_RPWM -> D3
BTS2_LPWM -> D4
BTS2_RPWM -> D5
```

Relay:

```text
Relay 1 -> D6
Relay 2 -> D7
```

Nếu module BTS7960 có chân `R_EN` và `L_EN`, cần nối lên mức HIGH hoặc 5V.

## 3. Lưu ý về PWM

Nếu dùng Arduino Uno/Nano, chân D2 và D4 không phải PWM thật.
Nếu motor điều tốc không mượt, nên đổi sang các chân PWM như:

```text
D3, D5, D10, D11
```

Sau đó sửa lại define trong file Arduino.

## 4. Chạy giao diện web

Web Bluetooth yêu cầu mở bằng HTTPS hoặc localhost.

Cách đơn giản trên máy tính:

```bash
cd robot-hc06-ble-controller
python -m http.server 8000
```

Sau đó mở Chrome/Edge:

```text
http://localhost:8000
```

Bấm `Kết nối HC-06`, chọn thiết bị tên HC-06.

## 5. Cảnh báo quan trọng

Tên HC-06 thường là Bluetooth Classic SPP, không phải BLE.
Nếu web không tìm thấy thiết bị, có thể module của bạn không phải BLE thật.

- HC-06 Classic: nên dùng App Inventor BluetoothClient hoặc Web Serial trên máy tính.
- HC-06 BLE / HM-10 / JDY / AT-09: có thể dùng Web Bluetooth.

UUID mặc định trong `script.js`:

```text
Service UUID        : 0000ffe0-0000-1000-8000-00805f9b34fb
Characteristic UUID : 0000ffe1-0000-1000-8000-00805f9b34fb
```

Nếu không đúng, hãy dùng app nRF Connect để quét UUID thật rồi sửa lại.
