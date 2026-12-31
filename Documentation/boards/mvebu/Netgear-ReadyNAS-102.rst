Netgear ReadyNAS 102
====================

This is a 2-bay NAS using a Marvell Armada 370 processor.

Booting from UART
-----------------

The UART pads (TX, RX, GND) are available on the mainboard. The SoC
UART uses 3.3V TTL levels.

``kwboot`` (built as part of barebox) can boot the kwbimage over UART:

.. code-block:: sh

  scripts/kwboot -b images/barebox-netgear-rn102.img -B 115200 -t /dev/ttyUSB0

If the board resets during the initial handshake, tell ``kwboot`` to
retry:

.. code-block:: sh

  scripts/kwboot -b images/barebox-netgear-rn102.img -n 15 -B 115200 -t /dev/ttyUSB0

The serial console runs at 115200 baud on the same UART.

Second stage
------------

``images/barebox-netgear-rn102-2nd.img`` is a raw PBL image without a
kwbimage header, intended for chainloading from the vendor U-Boot.

NAND layout
-----------

============= ======= =================== ==========
Name          Size    Offset              Usage
============= ======= =================== ==========
u-boot        1.5 MiB 0x0000000000000000  Vendor bootloader
u-boot-env    128 KiB 0x0000000000180000  U-Boot environment
uImage        6 MiB   0x0000000000200000  Linux kernel
minirootfs    4 MiB   0x0000000000800000  Initramfs
ubifs         116 MiB 0x0000000000c00000  Root filesystem
============= ======= =================== ==========
