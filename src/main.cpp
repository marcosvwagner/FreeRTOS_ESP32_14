#include <Arduino.h>

#define ANALOG_PIN 34
#define LED_PIN 19

int adcValue = 0;
SemaphoreHandle_t xMutex;

void TaskReadADC(void *pvParameters) {
  while (true) {
    int value = analogRead(ANALOG_PIN);

    xSemaphoreTake(xMutex, portMAX_DELAY);
    adcValue = value;
    xSemaphoreGive(xMutex);

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void TaskBlinkLED(void *pvParameters) {
  pinMode(LED_PIN, OUTPUT);

  while (true) {
    digitalWrite(LED_PIN, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));

    digitalWrite(LED_PIN, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void TaskPrintSerial(void *pvParameters) {
  while (true) {
    int localADC;

    xSemaphoreTake(xMutex, portMAX_DELAY);
    localADC = adcValue;
    xSemaphoreGive(xMutex);

    Serial.print("ADC: ");
    Serial.println(localADC);

    vTaskDelay(pdMS_TO_TICKS(300));
  }
}

void setup() {
  Serial.begin(115200);

  xMutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(TaskReadADC, "ReadADC", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(TaskBlinkLED, "BlinkLED", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(TaskPrintSerial, "PrintSerial", 2048, NULL, 1, NULL, 1);
}

void loop() {
  // Tudo é feito nas tarefas!
}
