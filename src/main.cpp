#include <Arduino.h>
#include <TFT_eSPI.h>
#include <CST820.h>

TFT_eSPI tft;
CST820 touch(33, 32, 25, 21);

#define LED_R 4
#define LED_G 16
#define LED_B 17
#define BTN_BOOT 0
#define PIN_BL 27

static const uint16_t W = 240;
static const uint16_t H = 320;

void led_set(uint8_t r, uint8_t g, uint8_t b) {
    ledcWrite(0, 255 - r);
    ledcWrite(1, 255 - g);
    ledcWrite(2, 255 - b);
}

void bl_set(uint8_t v) {
    ledcWrite(3, v);
}

void demo_bars() {
    tft.fillScreen(TFT_BLACK);
    uint16_t colors[8] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW,
                          TFT_CYAN, TFT_MAGENTA, TFT_ORANGE, TFT_WHITE};
    int bh = H / 8;
    for (int i = 0; i < 8; i++) {
        tft.fillRect(0, i * bh, W, bh, colors[i]);
        delay(150);
    }
    delay(800);
}

void demo_shapes() {
    tft.fillScreen(TFT_BLACK);
    tft.fillRect(10, 10, 100, 80, TFT_RED);
    tft.fillRoundRect(130, 10, 100, 80, 10, TFT_GREEN);
    tft.fillCircle(60, 170, 50, TFT_BLUE);
    tft.fillTriangle(120, 120, 200, 200, 120, 200, TFT_YELLOW);
    tft.drawRect(10, 220, 100, 80, TFT_CYAN);
    tft.drawRoundRect(130, 220, 100, 80, 10, TFT_MAGENTA);
    delay(1200);
}

void demo_text() {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextFont(2);
    tft.setCursor(0, 10);
    tft.println("JC2432W328");
    tft.setTextFont(4);
    tft.setTextColor(TFT_CYAN);
    tft.println("ST7789");
    tft.setTextFont(2);
    tft.setTextColor(TFT_YELLOW);
    tft.print("240 x ");
    tft.setTextColor(TFT_GREEN);
    tft.println("320");
    tft.setTextFont(7);
    tft.setTextColor(TFT_RED);
    tft.print("88:88");
    delay(1200);
}

void demo_gradient() {
    for (int x = 0; x < W; x++) {
        uint8_t r = (x * 255) / W;
        uint8_t g = 255 - r;
        uint8_t b = (x < W / 2) ? (x * 2 * 255) / W : ((W - x) * 2 * 255) / W;
        tft.drawFastVLine(x, 0, H, tft.color565(r, g, b));
    }
    delay(1000);
}

void demo_touch() {
    tft.fillScreen(TFT_BLACK);
    tft.setTextFont(2);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(0, 5);
    tft.println("Touch screen (8s)");
    tft.setCursor(0, 25);
    tft.print("X:        Y:");
    unsigned long start = millis();
    uint16_t x, y;
    uint8_t gesture;
    while (millis() - start < 8000) {
        if (touch.getTouch(&x, &y, &gesture)) {
            tft.fillCircle(x, y, 3, TFT_CYAN);
            tft.setCursor(20, 25);
            tft.setTextColor(TFT_YELLOW, TFT_BLACK);
            tft.printf("%4d  ", x);
            tft.setCursor(100, 25);
            tft.printf("%4d  ", y);
            led_set(map(x, 0, W, 0, 255), map(y, 0, H, 0, 255), 128);
        }
        delay(10);
    }
    led_set(0, 0, 0);
}

void demo_led_fade() {
    tft.fillScreen(TFT_BLACK);
    tft.setTextFont(2);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(30, 140);
    tft.print("RGB LED Fade");
    for (int i = 0; i < 256; i += 2) { led_set(i, 0, 0);    delay(5); }
    for (int i = 0; i < 256; i += 2) { led_set(255, i, 0);  delay(5); }
    for (int i = 255; i >= 0; i -= 2) { led_set(i, 255, 0); delay(5); }
    for (int i = 0; i < 256; i += 2) { led_set(0, 255, i);  delay(5); }
    for (int i = 255; i >= 0; i -= 2) { led_set(0, i, 255); delay(5); }
    for (int i = 0; i < 256; i += 2) { led_set(i, 0, 255);  delay(5); }
    for (int i = 255; i >= 0; i -= 2) { led_set(0, 0, i);   delay(5); }
    led_set(0, 0, 0);
}

void demo_backlight() {
    tft.fillScreen(TFT_WHITE);
    tft.setTextFont(4);
    tft.setTextColor(TFT_BLACK);
    tft.setCursor(40, 140);
    tft.print("Backlight");
    for (int i = 255; i >= 0; i -= 3) { bl_set(i); delay(10); }
    for (int i = 0; i <= 255; i += 3) { bl_set(i); delay(10); }
    bl_set(255);
}

void demo_button() {
    int step = 0;
    uint8_t cols[7][3] = {{255,0,0},{0,255,0},{0,0,255},
                          {255,255,0},{0,255,255},{255,0,255},{255,255,255}};
    unsigned long start = millis();
    while (millis() - start < 8000) {
        tft.fillScreen(tft.color565(cols[step][0], cols[step][1], cols[step][2]));
        tft.setTextFont(2);
        tft.setTextColor(TFT_BLACK);
        tft.setCursor(0, 10);
        tft.println("Press BOOT (GPIO0)");
        tft.setCursor(0, 30);
        tft.println("to change color");
        delay(100);
        if (digitalRead(BTN_BOOT) == LOW) {
            while (digitalRead(BTN_BOOT) == LOW) delay(10);
            step = (step + 1) % 7;
        }
    }
    led_set(0, 0, 0);
}

void setup() {
    Serial.begin(115200);
    Serial.println("JC2432W328 Demo Start");

    ledcSetup(0, 5000, 8);
    ledcSetup(1, 5000, 8);
    ledcSetup(2, 5000, 8);
    ledcSetup(3, 5000, 8);
    ledcAttachPin(LED_R, 0);
    ledcAttachPin(LED_G, 1);
    ledcAttachPin(LED_B, 2);
    ledcAttachPin(PIN_BL, 3);
    bl_set(255);

    pinMode(BTN_BOOT, INPUT_PULLUP);

    tft.begin();
    tft.setRotation(0);
    touch.begin();

    tft.fillScreen(TFT_RED);
    delay(500);
    tft.fillScreen(TFT_GREEN);
    delay(500);
    tft.fillScreen(TFT_BLUE);
    delay(500);
    tft.fillScreen(TFT_BLACK);

    Serial.println("Setup complete");
}

void loop() {
    demo_bars();
    demo_shapes();
    demo_text();
    demo_gradient();
    demo_touch();
    demo_led_fade();
    demo_backlight();
    demo_button();
}
