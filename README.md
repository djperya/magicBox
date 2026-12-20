# magicBox — Router UPS для ESP32-C3

Прошивка ДБЖ для резервного питания роутера и ONU. Измерения напряжения выполняются через INA3221; GPIO10 управляет зарядным MOSFET.

## Подключение

- INA3221: SDA — GPIO0, SCL — GPIO1, адрес `0x40`.
- CH1 — аккумулятор LiFePO₄ 4S2P.
- CH2 — общая шина питания.
- CH3 — выход зарядного устройства до зарядного MOSFET.
- GPIO10 — управление зарядным MOSFET.

## Локальные данные

Скопируйте `include/box3_secrets.example.h` в `include/box3_secrets.h` и задайте Wi-Fi и пароль веб-панели. Файл `box3_secrets.h` исключён из Git.

## Сборка

Основная прошивка: `pio run -e esp32-c3-devkitm-1`

Диагностика I²C: `pio run -e esp32-c3-i2c-scan`
