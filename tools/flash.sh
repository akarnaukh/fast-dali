#!/bin/sh

#./esptool --chip esp32s3 --before=default_reset --after=hard_reset write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB 0x0 bootloader.bin 0x8000 partition-table.bin 0x10000 fast-dali.bin
./esptool --chip esp32s3 --before=default-reset --after=hard-reset write_flash --flash-mode dio --flash-freq 80m --flash-size 4MB 0x0 merged-fast-dali.bin