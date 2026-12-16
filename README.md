# Лабораторна робота №4 — семафори та м’ютекс FreeRTOS

Бокоч Валерій, група 1, варіант 1. Проєкт використовує офіційне демо WIN32-MingW і містить лише власний код.

| Механізм | Демонстрація |
| --- | --- |
| Binary semaphore | `BOVA_AlarmSensor` подає тривогу кожні 700 мс, `BOVA_AlarmHandler` реагує. |
| Counting semaphore | П’ять автомобілів ділять три місця; лічильник `active` не перевищує 3. |
| Mutex | Усі задачі друкують цілі рядки в консоль під м’ютексом. |

## Збірка і запуск

1. Встановіть Git та MinGW-w64 (`gcc`, `make`). Клонуйте FreeRTOS:

   ```sh
   git clone --recursive https://github.com/FreeRTOS/FreeRTOS.git
   ```

2. У PowerShell із каталогу цього репозиторію виконайте:

   ```powershell
   .\prepare.ps1 -FreeRTOSRoot 'C:\path\to\FreeRTOS'
   ```

3. У MinGW shell відкрийте `FreeRTOS/FreeRTOS/Demo/WIN32-MingW`, виконайте `make` і запустіть `build/RTOSDemo.exe`.

У консолі мають з’являтися `ALARM SENT`, `ALARM RECEIVED`, `waiting`, `enter` і `leave` із tick.
