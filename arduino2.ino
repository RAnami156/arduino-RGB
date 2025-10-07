const int pinLedGreen = 7;
const int pinLedRed = 5;
const int pinLedBlue = 4;

const int pinButton = 6;

// Переменные для состояния кнопки
bool lastButtonState = HIGH;
bool buttonState = HIGH;

// Счётчик состояний RGB диода (0-4)
int ledMode = 0;

void setup() {
  Serial.begin(9600);
  
  // Настройка пинов светодиодов как выход
  pinMode(pinLedGreen, OUTPUT);
  pinMode(pinLedRed, OUTPUT);
  pinMode(pinLedBlue, OUTPUT);

  // Настройка пина кнопки как вход с подтяжкой
  pinMode(pinButton, INPUT_PULLUP);
  
  // Начальное мигание белым цветом 3 раза
  for (int i = 0; i < 3; i++) {
    // Включить белый (все три цвета)
    digitalWrite(pinLedRed, HIGH);
    digitalWrite(pinLedGreen, HIGH);
    digitalWrite(pinLedBlue, HIGH);
    delay(200);  // Короткая задержка
    
    // Выключить все
    digitalWrite(pinLedRed, LOW);
    digitalWrite(pinLedGreen, LOW);
    digitalWrite(pinLedBlue, LOW);
    delay(200);  // Короткая задержка
  }
}

void loop() {
  // Считываем текущее состояние кнопки
  bool reading = digitalRead(pinButton);

  // Проверяем, изменилось ли состояние кнопки
  if (reading != lastButtonState) {
    delay(50);  // Антидребезг
    reading = digitalRead(pinButton);
  }

  // Если кнопка нажата (переход с HIGH на LOW)
  if (reading == LOW && lastButtonState == HIGH) {
    // Переходим к следующему состоянию
    ledMode++;
    if (ledMode > 4) {
      ledMode = 0;  // Возврат к исходному состоянию
    }
    
    // Устанавливаем цвет в зависимости от режима
    switch (ledMode) {
      case 0:  // Выключено
        digitalWrite(pinLedRed, LOW);
        digitalWrite(pinLedGreen, LOW);
        digitalWrite(pinLedBlue, LOW);
        Serial.println("Выключено");
        break;
        
      case 1:  // Красный
        digitalWrite(pinLedRed, HIGH);
        digitalWrite(pinLedGreen, LOW);
        digitalWrite(pinLedBlue, LOW);
        Serial.println("Красный");
        break;
        
      case 2:  // Зелёный
        digitalWrite(pinLedRed, LOW);
        digitalWrite(pinLedGreen, HIGH);
        digitalWrite(pinLedBlue, LOW);
        Serial.println("Зелёный");
        break;
        
      case 3:  // Синий
        digitalWrite(pinLedRed, LOW);
        digitalWrite(pinLedGreen, LOW);
        digitalWrite(pinLedBlue, HIGH);
        Serial.println("Синий");
        break;
        
      case 4:  // Белый
        digitalWrite(pinLedRed, HIGH);
        digitalWrite(pinLedGreen, HIGH);
        digitalWrite(pinLedBlue, HIGH);
        Serial.println("Белый");
        break;
    }
  }
  
  // Сохраняем текущее состояние для следующей итерации
  lastButtonState = reading;
}