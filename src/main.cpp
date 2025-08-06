#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "logo.h"

// DFPlayer
HardwareSerial mySerial(1);
DFRobotDFPlayerMini myDFPlayer;

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pines de botones
#define BUTTON_NEXT     33
#define BUTTON_PREV     32

int contador = 1;
bool botonAvanzarPresionado = false;
bool botonRetrocederPresionado = false;

void reproducirCancion(uint8_t num) {
  Serial.print("🎵 Reproduciendo canción ");
  Serial.println(num);
  myDFPlayer.play(num);
}

void mostrarImagen(uint8_t num) {
  display.clearDisplay();
  switch (num) {
    case 1: display.drawBitmap(25, 5, Goku,     logo_width, logo_height, SSD1306_WHITE); break;
    case 2: display.drawBitmap(25, 5, Agumon,logo_width, logo_height, SSD1306_WHITE); break;
    case 3: display.drawBitmap(25, 5, Spiderman,   logo_width, logo_height, SSD1306_WHITE); break;
    case 4: display.drawBitmap(25, 5, Pikachu,  logo_width, logo_height, SSD1306_WHITE); break;
    case 5: display.drawBitmap(25, 5, Seiya,    logo_width, logo_height, SSD1306_WHITE); break;
  }
  display.display();
  Serial.print("🖼️ Mostrando imagen ");
  Serial.println(num);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Iniciando...");

  pinMode(BUTTON_NEXT, INPUT_PULLDOWN);
  pinMode(BUTTON_PREV, INPUT_PULLDOWN);

  mySerial.begin(9600, SERIAL_8N1, 16, 17);
  if (!myDFPlayer.begin(mySerial)) {
    Serial.println("❌ No se detectó DFPlayer Mini");
    while (true);
  }

  Serial.println("✅ DFPlayer listo");
  myDFPlayer.volume(20);

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("❌ Error con OLED");
    while (true);
  }

  display.clearDisplay();
  mostrarImagen(contador);
  reproducirCancion(contador);
}

void loop() {
  // Botón de avanzar
  if (digitalRead(BUTTON_NEXT) == HIGH) {
    if (!botonAvanzarPresionado) {
      botonAvanzarPresionado = true;

      contador++;
      if (contador > 5) contador = 1;

      mostrarImagen(contador);
      reproducirCancion(contador);
    }
  } else {
    botonAvanzarPresionado = false;
  }

  // Botón de retroceder
  if (digitalRead(BUTTON_PREV) == HIGH) {
    if (!botonRetrocederPresionado) {
      botonRetrocederPresionado = true;

      contador--;
      if (contador < 1) contador = 5;

      mostrarImagen(contador);
      reproducirCancion(contador);
    }
  } else {
    botonRetrocederPresionado = false;
  }

  delay(50); // antirebote
}
