let bluetoothDevice = null;
let bleServer = null;
let bleCharacteristic = null;
let holdInterval = null;
let isConnected = false;

// UUID thường gặp với module BLE UART kiểu HM-10 / AT-09 / JDY clone.
// Nếu HC-06 BLE của bạn không dùng UUID này, hãy quét bằng app nRF Connect.
const SERVICE_UUID = "0000ffe0-0000-1000-8000-00805f9b34fb";
const CHARACTERISTIC_UUID = "0000ffe1-0000-1000-8000-00805f9b34fb";

const statusBox = document.getElementById("status");
const logBox = document.getElementById("log");

function log(message) {
  const time = new Date().toLocaleTimeString();
  logBox.innerHTML += `[${time}] ${message}<br>`;
  logBox.scrollTop = logBox.scrollHeight;
}

function setStatus(text, connected) {
  statusBox.textContent = text;
  statusBox.classList.remove("connected", "disconnected");
  statusBox.classList.add(connected ? "connected" : "disconnected");
}

async function connectBLE() {
  try {
    if (!navigator.bluetooth) {
      alert("Trình duyệt này không hỗ trợ Web Bluetooth. Hãy dùng Chrome/Edge và mở bằng HTTPS hoặc localhost.");
      return;
    }

    // Trình duyệt không cho kết nối trực tiếp bằng MAC 17:B8:25:D1:C5:EE.
    // Vì vậy ta lọc theo tên HC-06 hoặc chọn tất cả BLE nếu cần.
    bluetoothDevice = await navigator.bluetooth.requestDevice({
      filters: [
        { name: "HC-06" },
        { namePrefix: "HC" }
      ],
      optionalServices: [SERVICE_UUID]
    });

    bluetoothDevice.addEventListener("gattserverdisconnected", onDisconnected);

    bleServer = await bluetoothDevice.gatt.connect();
    const service = await bleServer.getPrimaryService(SERVICE_UUID);
    bleCharacteristic = await service.getCharacteristic(CHARACTERISTIC_UUID);

    isConnected = true;
    setStatus("Đã kết nối " + (bluetoothDevice.name || "BLE"), true);
    log("Connected to: " + (bluetoothDevice.name || "Unknown device"));

  } catch (error) {
    console.error(error);
    setStatus("Kết nối thất bại", false);
    log("Connect error: " + error.message);
  }
}

async function connectAnyBLE() {
  try {
    if (!navigator.bluetooth) {
      alert("Trình duyệt này không hỗ trợ Web Bluetooth.");
      return;
    }

    bluetoothDevice = await navigator.bluetooth.requestDevice({
      acceptAllDevices: true,
      optionalServices: [SERVICE_UUID]
    });

    bluetoothDevice.addEventListener("gattserverdisconnected", onDisconnected);

    bleServer = await bluetoothDevice.gatt.connect();
    const service = await bleServer.getPrimaryService(SERVICE_UUID);
    bleCharacteristic = await service.getCharacteristic(CHARACTERISTIC_UUID);

    isConnected = true;
    setStatus("Đã kết nối " + (bluetoothDevice.name || "BLE"), true);
    log("Connected to: " + (bluetoothDevice.name || "Unknown device"));

  } catch (error) {
    console.error(error);
    setStatus("Kết nối thất bại", false);
    log("Connect error: " + error.message);
  }
}

function onDisconnected() {
  isConnected = false;
  bleCharacteristic = null;
  setStatus("Đã mất kết nối BLE", false);
  log("BLE disconnected");
}

async function disconnectBLE() {
  try {
    stopHoldCommand();

    if (isConnected) {
      await sendCommand("S");
    }

    if (bluetoothDevice && bluetoothDevice.gatt.connected) {
      bluetoothDevice.gatt.disconnect();
    }

    isConnected = false;
    bleCharacteristic = null;

    setStatus("Đã ngắt kết nối", false);
    log("Disconnected");

  } catch (error) {
    console.error(error);
    log("Disconnect error: " + error.message);
  }
}

async function sendCommand(cmd) {
  if (!isConnected || !bleCharacteristic) {
    log("Chưa kết nối, không gửi được lệnh: " + cmd);
    return;
  }

  try {
    const data = new TextEncoder().encode(cmd);

    if (bleCharacteristic.properties.writeWithoutResponse) {
      await bleCharacteristic.writeValueWithoutResponse(data);
    } else {
      await bleCharacteristic.writeValue(data);
    }

    log("Send: " + cmd);

  } catch (error) {
    console.error(error);
    log("Send error: " + error.message);
  }
}

function startHoldCommand(cmd) {
  stopHoldCommand();

  sendCommand(cmd);

  // Gửi lặp lại để Arduino không bị mất lệnh khi giữ nút.
  holdInterval = setInterval(() => {
    sendCommand(cmd);
  }, 250);
}

function stopHoldCommand() {
  if (holdInterval) {
    clearInterval(holdInterval);
    holdInterval = null;
  }

  if (isConnected) {
    sendCommand("S");
  }
}

const moveButtons = document.querySelectorAll(".move-btn");

moveButtons.forEach(button => {
  const cmd = button.dataset.cmd;

  button.addEventListener("pointerdown", event => {
    event.preventDefault();
    startHoldCommand(cmd);
  });

  button.addEventListener("pointerup", event => {
    event.preventDefault();
    stopHoldCommand();
  });

  button.addEventListener("pointerleave", event => {
    event.preventDefault();
    stopHoldCommand();
  });

  button.addEventListener("pointercancel", event => {
    event.preventDefault();
    stopHoldCommand();
  });
});

window.addEventListener("beforeunload", () => {
  if (isConnected) {
    sendCommand("S");
  }
});
