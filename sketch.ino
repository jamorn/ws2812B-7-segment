#include <Adafruit_NeoPixel.h>

// ==========================================
// 1. ตั้งค่าฮาร์ดแวร์ (Hardware Configuration)
// ==========================================
constexpr uint8_t  LED_PIN        = 4;   // ขา GPIO ที่ต่อเข้า DIN ของหลอดแรก
constexpr uint8_t  LEDS_PER_SEG   = 5;   // จำนวนหลอดต่อ 1 ขีด (Segment)
constexpr uint8_t  SEGMENTS_COUNT = 7;   // 1 หลักมี 7 ขีด
constexpr uint8_t  NUM_DIGITS     = 1;   // จำนวนหลักตัวเลข (เปลี่ยนเป็น 2, 3, 4 ได้)
constexpr uint16_t LEDS_PER_DIGIT = LEDS_PER_SEG * SEGMENTS_COUNT;
constexpr uint16_t TOTAL_LEDS     = LEDS_PER_DIGIT * NUM_DIGITS;

// สร้างออบเจกต์ควบคุมไฟเส้น WS2812B
Adafruit_NeoPixel strip(TOTAL_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// ตารางเปิด-ปิดไฟสำหรับตัวเลข 0-9 เรียงตามลำดับการบัดกรีแบบ S-Curve: {F, A, B, G, E, D, C}
constexpr uint8_t DIGIT_MAP[10][SEGMENTS_COUNT] = {
  // F, A, B, G, E, D, C
  {1, 1, 1, 0, 1, 1, 1}, // 0
  {0, 0, 1, 0, 0, 0, 1}, // 1
  {0, 1, 1, 1, 1, 1, 0}, // 2
  {0, 1, 1, 1, 0, 1, 1}, // 3
  {1, 0, 1, 1, 0, 0, 1}, // 4
  {1, 1, 0, 1, 0, 1, 1}, // 5
  {1, 1, 0, 1, 1, 1, 1}, // 6
  {0, 1, 1, 0, 0, 0, 1}, // 7
  {1, 1, 1, 1, 1, 1, 1}, // 8
  {1, 1, 1, 1, 0, 1, 1}  // 9
};

// ==========================================
// 2. ฟังก์ชันควบคุมการแสดงผล (Display Functions)
// ==========================================

/**
 * ปรับระดับความสว่างสไตล์ MAX7219 (ระดับ 0 - 15)
 * @param level ระดับความสว่าง 0 (สว่างน้อยสุด ไม่ดับสนิท) ถึง 15 (สว่างสูงสุด 100%)
 */
void setIntensity(uint8_t level) {
  if (level > 15) {
    level = 15;
  }
  // แปลงสเกล 0-15 เป็นค่า PWM 2-255 (เริ่มที่ 2 เพื่อให้ค่า 0 ยังสว่างเรืองๆ เหมือน MAX7219)
  uint8_t brightness = map(level, 0, 15, 2, 255);
  strip.setBrightness(brightness);
}

/**
 * เติมสีให้ขีด (Segment) ที่ระบุในหลักนั้นๆ
 */
void fillSegment(uint16_t digitOffset, uint8_t segIndex, uint32_t color) {
  uint16_t startLed = digitOffset + (segIndex * LEDS_PER_SEG);
  for (uint8_t i = 0; i < LEDS_PER_SEG; i++) {
    strip.setPixelColor(startLed + i, color);
  }
}

/**
 * กำหนดตัวเลขและสีให้กับหลักที่ต้องการ (ยังไม่สั่งแสดงผลจนกว่าจะเรียก strip.show())
 * @param digitPos ตำแหน่งหลัก (0 = หลักแรก)
 * @param number   ตัวเลข 0 - 9
 * @param onColor  สีของขีดที่ติดสว่าง
 * @param offColor สีของขีดที่ปิด (ค่าเริ่มต้นคือ 0 = ดับสนิท)
 */
void setDigit(uint8_t digitPos, uint8_t number, uint32_t onColor, uint32_t offColor = 0) {
  if (digitPos >= NUM_DIGITS || number > 9) return;

  uint16_t offset = digitPos * LEDS_PER_DIGIT;

  for (uint8_t seg = 0; seg < SEGMENTS_COUNT; seg++) {
    uint32_t colorToApply = (DIGIT_MAP[number][seg] == 1) ? onColor : offColor;
    fillSegment(offset, seg, colorToApply);
  }
}

/**
 * สั่งดับไฟทั้งหมดทุกดวง
 */
void clearDisplay() {
  strip.clear();
  strip.show();
}

// ==========================================
// 3. โปรแกรมหลัก (Main Setup & Loop)
// ==========================================
void setup() {
  strip.begin();
  setIntensity(0); // ตั้งค่าความสว่างระดับ 0 (สว่างน้อยๆ แบบ MAX7219)
  clearDisplay();
}

void loop() {
  uint32_t activeColor = strip.Color(0, 255, 180); // สีเขียวอมฟ้า (Cyan)

  // นับเลข 0 ถึง 9 วนซ้ำทุกๆ 1 วินาที
  for (uint8_t count = 0; count <= 9; count++) {
    setDigit(0, count, activeColor);
    strip.show();
    delay(1000);
  }
}
