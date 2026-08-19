SemaphoreHandle_t myMutex;

static int sharedCounter = 0;

void taskA(void* pvParameters) {

  while (true) {if (xSemaphoreTake(myMutex, portMAX_DELAY) == pdTRUE) {
        sharedCounter++;
        Serial.print("Task A incremented counter to: ");
        Serial.println(sharedCounter);

        xSemaphoreGive(myMutex);
    }

    vTaskDelay(pdMS_TO_TICKS(1000));}
    

}

void taskB(void* pvParameters) {

  while (true) {if (xSemaphoreTake(myMutex, portMAX_DELAY) == pdTRUE) {
        sharedCounter++;
        Serial.print("Task B ");
        Serial.println(sharedCounter);

        xSemaphoreGive(myMutex);
    }

    vTaskDelay(pdMS_TO_TICKS(500));}
}

void setup() {

  Serial.begin(115200);
  myMutex = xSemaphoreCreateMutex();
  Serial.println("Mutex Created");

  xTaskCreate(taskA, "TaskA", 2048, NULL, 1, NULL);
  xTaskCreate(taskB, "TaskB", 2048, NULL, 1, NULL);
}

void loop() {
}
