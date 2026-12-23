const int trigPin = 9;
const int echoPin = 10;
const int irPin = 2;
const int buzzerPin = 3;

// Минорная пентатоника на 2 октавы (10 нот: A3, C4, D4, E4, G4, A4, C5, D5, E5, G5)
const int notes[] = {220, 262, 294, 330, 392, 440, 523, 587, 659, 784};
const int numNotes = 10;

int currentNoteIndex = -1;
unsigned long lastValidTime = 0;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(irPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  // 1. Замер расстояния
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 15000);
  float distance = duration * 0.034 / 2.0;

  // 2. Рабочая зона от 5 до 45 см (ровно по 4 см на каждую ноту)
  if (distance >= 5.0 && distance <= 45.0) {
    lastValidTime = millis();

    // Вычисляем индекс ноты с плавающей точкой для защиты от дребезга
    float exactPos = (45.0 - distance) / 4.0; 
    int newIndex = constrain((int)exactPos, 0, numNotes - 1);

    // Гистерезис: переключаем ноту только если рука сдвинулась уверенно (за порог 0.25 от ширины зоны)
    if (currentNoteIndex == -1 || abs(exactPos - (currentNoteIndex + 0.5)) > 0.75) {
      currentNoteIndex = newIndex;
    }

    int freq = notes[currentNoteIndex];

    // Если сработал ИК-датчик — поднимаем ноту ровно на октаву вверх
    if (digitalRead(irPin) == LOW) {
      freq = freq * 2;
    }

    tone(buzzerPin, freq);
  } else {
    // Выключаем звук через 200 мс после ухода руки
    if (millis() - lastValidTime > 200) {
      noTone(buzzerPin);
      currentNoteIndex = -1;
    }
  }

  delay(25);
}
