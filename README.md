# Проектирование вычислительных систем

## ЛР1 — GPIO, вариант 1 «Светофор»

В `lab1/` находится итоговый проект второй части для стенда SDK-1.1M с STM32F427VIT6. Кнопка подключена к PC15, зелёный индикатор — к PD13, двухцветный индикатор — к PD14 и PD15. Прикладная логика находится в `traffic_lights.c`. Кнопка и индикаторы работают через `gpio_driver.c`, который обращается к регистрам STM32.

1. В STM32CubeIDE выберите **File → Import → General → Existing Projects into Workspace** и укажите папку `lab1`.
2. Соберите проект **Lab1_TrafficLight** через **Project → Build Project**. Исходная конфигурация создана в STM32CubeIDE 1.9.0 с пакетом STM32CubeF4 1.27.0.
3. Подключите стенд через **DBG USB**. Для встроенного FTDI-отладчика используйте конфигурацию **Lab1_TrafficLight Debug** с `sdk11m_f427.cfg`. На Windows для канала отладки FTDI (Interface 0) используется WinUSB.

Условия поставки компонентов STM32CubeF4 приведены в `lab1/Package_license.md` и файлах лицензий в `lab1/Drivers/`.
