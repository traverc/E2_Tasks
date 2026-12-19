#include <Arduino.h>
#define LED 38
//Cherrice Traver
//Exercise 3 - print and blink tasks with same priority, pinned to different cores

// put function declarations or global variables here:
// Task handles (optional, useful if you need to pause, resume, or delete tasks later)
TaskHandle_t Task1Handle = NULL;
TaskHandle_t Task2Handle = NULL;


// Task 1: Runs on Core 0
//This task just prints "Core 0 doing the print tasks" to the monitor every second
void printTask(void *pvParameters) {
  while (1) { // Infinite loop required for FreeRTOS tasks
    Serial.print("[Core ");
    Serial.print(xPortGetCoreID()); //determine where this task is running
    Serial.println("] doing the print task");
    // Non-blocking delay (yields CPU to other tasks for 1000ms)
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}


// Task 2: Runs on Core 1
void blinkTask(void *pvParameters) {
  pinMode(LED_BUILTIN, OUTPUT); //LED_BUILTIN is the rgb_led on the board - pin38
  for (;;) { // Another way to set up an infinite loop
    rgbLedWrite(LED, 0, 20, 0);
    delay(500);
    rgbLedWrite(LED, 0, 0, 0);
    delay(500);
    Serial.print("[Core ");
    Serial.print(xPortGetCoreID());
    Serial.println("] Blinked LED");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}




void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(2000); // Allow time for serial connection
  Serial.println("Starting FreeRTOS Tasks on ESP32-S3...");


 // Create Task 1 pinned to Core 0
  xTaskCreatePinnedToCore(
    printTask,     // Task function
    "printTask",   // Name for debugging
    4096,           // Stack size in bytes (4096 is safe for Serial/Wi-Fi)
    NULL,           // Parameters passed to task
    1,              // Priority (1 = low, higher number = higher priority)
    &Task1Handle,   // Task handle
    0               // Core ID (0 or 1)
  );


// Create Task 2 pinned to Core 1
  xTaskCreatePinnedToCore(
    blinkTask,
    "BlinkTask",
    2048,
    NULL,
    1,
    &Task2Handle,
    1
  );
}


void loop() {
  // put your main code here, to run repeatedly:
  // Empty! Once tasks are running, loop() is not needed.
  // Delete the loop task so it doesn't waste RAM or CPU cycles:
  vTaskDelete(NULL);
}
