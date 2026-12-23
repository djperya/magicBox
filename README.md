# magicBox — ДБЖ маршрутизатора та ONU термінала на ESP32-C3

Прошивка ДБЖ для резервного живлення роутера та ONU. Виміри нвиконуються через INA3221; GPIO10 управляє зарядним MOSFET ключем.

## Підключення

- INA3221: SDA — GPIO0, SCL — GPIO1, адрес `0x40`.
- CH1 — аккумулятор LiFePO₄ 4S2P.
- CH2 — спільна шина живлення.
- CH3 — вихід зарядного пристрію до зарядного MOSFET.
- GPIO10 — управління зарядним MOSFET.

## Локальні дані

Скопіюйте `include/box3_secrets.example.h` в `include/box3_secrets.h` та задайте Wi-Fi и пароль веб-панелі. Файл `box3_secrets.h` виключен з Git.

## Збірка

Основна прошивка: `pio run -e esp32-c3-devkitm-1`

Діагностика I²C: `pio run -e esp32-c3-i2c-scan`

![Вебінтерфейс magicBox](web.png)
![Схематика підключення](schematic.png)
![Світлина magicBox](MagicBox.png)
