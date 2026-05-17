# Liquid Detection Example

## ESP-NOW Driver

ESPNOW driver implement both reciever and sender parts in components/espnow_driver. Current part of the project expects to have sender part of the protocol, but it can be changed using sdkconfig.

## How to use

Follow the [Quick Start](../../README.md#quick-start).

```
idf.py -DSDKCONFIG_DEFAULTS=sdkconfig.bsp.esp32_s3_eye set-target esp32s3
```