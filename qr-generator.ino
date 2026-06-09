#include <qrcodeoled.h>
#include <SH1106Wire.h>

SH1106Wire display(0x3c, SDA, SCL);
QRcodeOled qrcode(&display);

const int PIN_POT = A1;
int lastDigit = -1;

void setup() {
  qrcode.init();
}

void loop() {
  int potValue = analogRead(PIN_POT);
  int digit = map(potValue, 0, 4095, 0, 9);

  if (digit != lastDigit) {
    char text[2];
    sprintf(text, "%d", digit);
    qrcode.create(text);
    lastDigit = digit;
  }

  delay(200);
}
