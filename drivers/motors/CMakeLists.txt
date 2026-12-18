# SPDX-License-Identifier: AGPL-3.0

zephyr_library()
zephyr_library_sources_ifdef(CONFIG_DRV8844 DRV8844/DRV8844.cpp)
zephyr_library_sources_ifdef(CONFIG_I2C_CUSTOM_DRIVER i2c-custom-driver/i2c-custom-driver.cpp)

