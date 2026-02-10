#include <Arduino.h>
#include <Bluepad32.h>

ControllerPtr myController = nullptr;

void onConnectedController(ControllerPtr ctl) {
    Serial.println("--- КЕРУВАННЯ РОБОТОМ: ПІДКЛЮЧЕНО ---");
    myController = ctl;
}

void onDisconnectedController(ControllerPtr ctl) {
    Serial.println("--- КЕРУВАННЯ РОБОТОМ: ВІДКЛЮЧЕНО ---");
    myController = nullptr;
}

void setup() {
    Serial.begin(115200);
    // Ініціалізація Bluepad32
    BP32.setup(&onConnectedController, &onDisconnectedController);
}


void loop() {
    BP32.update();

    if (myController && myController->isConnected()) {
        // --- Дані стіків (вже працюють) ---
        int32_t lx = myController->axisX();
        int32_t ly = myController->axisY();
        int32_t rx = myController->axisRX(); 
        int32_t ry = myController->axisRY();

        // --- Дані кнопок та хрестовини ---
        uint16_t b = myController->buttons();
        uint8_t misc = myController->miscButtons();
        uint8_t dpad = myController->dpad();

        // --- Перевірка активності ---
        bool hasStick = (abs(lx) > 30 || abs(ly) > 30 || abs(rx) > 30 || abs(ry) > 30);
        bool hasAnyButton = (b != 0 || misc != 0 || dpad != 0);

        if (hasStick || hasAnyButton) {
            Serial.print(">>> ");

            // Основні кнопки
            if (b & BUTTON_A) Serial.print("A ");
            if (b & BUTTON_B) Serial.print("B ");
            if (b & BUTTON_X) Serial.print("X ");
            if (b & BUTTON_Y) Serial.print("Y ");

            // БАМПЕРИ (L1 / R1)
            if (b & BUTTON_SHOULDER_L) Serial.print("L1 ");
            if (b & BUTTON_SHOULDER_R) Serial.print("R1 ");

            // КУРКИ (L2 / R2) - у деяких геймпадах вони тут
            if (b & BUTTON_TRIGGER_L)  Serial.print("L2 ");
            if (b & BUTTON_TRIGGER_R)  Serial.print("R2 ");

            // СТРІЛКИ (D-Pad)
            if (dpad & DPAD_UP)    Serial.print("UP ");
            if (dpad & DPAD_DOWN)  Serial.print("DOWN ");
            if (dpad & DPAD_LEFT)  Serial.print("LEFT ");
            if (dpad & DPAD_RIGHT) Serial.print("RIGHT ");

            // СЕРВІСНІ (Home / Start / Select)
            if (misc & MISC_BUTTON_SYSTEM) Serial.print("HOME ");
            if (misc & MISC_BUTTON_SELECT) Serial.print("SELECT ");
            if (misc & MISC_BUTTON_START)  Serial.print("START ");
            if (misc & 0x08) Serial.print("MICRO ");

            if (b & BUTTON_THUMB_L) Serial.print("L3 ");
            if (b & BUTTON_THUMB_R) Serial.print("R3 ");

            // СТІКИ
            Serial.printf("| L:%d,%d | R:%d,%d\n", lx, ly, rx, ry);
        }
    }
    delay(10);
}