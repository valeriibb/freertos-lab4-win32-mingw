#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

static SemaphoreHandle_t alarmSem, slots, consoleMutex;
static int activeCars = 0;

static void logLine(const char *name, const char *event, int value)
{
    xSemaphoreTake(consoleMutex, portMAX_DELAY);
    printf("[%s] %s value=%d tick=%lu\n", name, event, value,
           (unsigned long)xTaskGetTickCount());
    fflush(stdout);
    xSemaphoreGive(consoleMutex);
}

static void sensor(void *arg)
{
    (void)arg;
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(700));
        xSemaphoreGive(alarmSem);
        logLine("BOVA_AlarmSensor", "ALARM SENT", 1);
    }
}

static void handler(void *arg)
{
    (void)arg;
    for (;;) {
        xSemaphoreTake(alarmSem, portMAX_DELAY);
        logLine("BOVA_AlarmHandler", "ALARM RECEIVED", 1);
    }
}

static void car(void *arg)
{
    int id = (int)(size_t)arg;
    for (;;) {
        logLine("BOVA_Car", "waiting", id);
        xSemaphoreTake(slots, portMAX_DELAY);
        xSemaphoreTake(consoleMutex, portMAX_DELAY);
        ++activeCars;
        printf("[BOVA_Car%d] enter active=%d tick=%lu\n", id, activeCars,
               (unsigned long)xTaskGetTickCount());
        fflush(stdout);
        xSemaphoreGive(consoleMutex);
        configASSERT(activeCars <= 3);
        vTaskDelay(pdMS_TO_TICKS(1000));
        xSemaphoreTake(consoleMutex, portMAX_DELAY);
        --activeCars;
        printf("[BOVA_Car%d] leave active=%d tick=%lu\n", id, activeCars,
               (unsigned long)xTaskGetTickCount());
        fflush(stdout);
        xSemaphoreGive(consoleMutex);
        xSemaphoreGive(slots);
        vTaskDelay(pdMS_TO_TICKS(100 + id * 40));
    }
}

void main_blinky(void)
{
    int i;
    consoleMutex = xSemaphoreCreateMutex();
    alarmSem = xSemaphoreCreateBinary();
    slots = xSemaphoreCreateCounting(3, 3);
    configASSERT(consoleMutex && alarmSem && slots);
    printf("Lab 4 variant 1: binary alarm, 3-slot counting pool, console mutex\n");
    configASSERT(xTaskCreate(sensor, "BOVA_AlarmSensor", 1024, NULL, 2, NULL) == pdPASS);
    configASSERT(xTaskCreate(handler, "BOVA_AlarmHandler", 1024, NULL, 3, NULL) == pdPASS);
    for (i = 1; i <= 5; ++i)
        configASSERT(xTaskCreate(car, "BOVA_Car", 1024, (void *)(size_t)i, 1, NULL) == pdPASS);
    vTaskStartScheduler();
    for (;;) {}
}

void vBlinkyKeyboardInterruptHandler(int key) { (void)key; }
