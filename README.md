# CH32V003 Modbus RTU

First implementation: UART 115200 8N1, slave 1, functions 03/04/06/10. Import firmware sources into a WCH CH32V003 NoOS MounRiver project (standard peripheral library required). Linux test: `python3 tools/test_modbus.py /dev/ttyACM0`. Timing and hardware validation pending.
