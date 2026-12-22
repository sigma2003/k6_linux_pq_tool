::SPDX-FileCopyrightText: 2023 Unisoc (Shanghai) Technologies Co., Ltd
::SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
::Copyright 2023 Unisoc (Shanghai) Technologies Co., Ltd.
::Licensed under the Unisoc General Software License, version 1.0 (the License);
::you may not use this file except in compliance with the License.
::You may obtain a copy of the License at
::https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
::Software distributed under the License is distributed on an "AS IS" BASIS,
::WITHOUT WARRANTIES OF ANY KIND, either express or implied.
::See the Unisoc General Software License, version 1.0 for more details.
adb root
adb remount

timeout /nobreak /t 5
adb shell setprop persist.vendor.sys.modem.diag ,vser
timeout /nobreak /t 5
adb shell cplogctl setlog wcn usb
adb shell setprop persist.vendor.modem.log_dest 1
adb shell setprop ro.boot.product.vendor.sku 1H01
adb shell stop vendor.engpcclientlte
adb shell start vendor.engpcclientlte
::adb pull /vendor/etc/enhance/ .\template\
adb pull /mnt/vendor/prodnv/enhance/ .\template\