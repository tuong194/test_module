idf_component_register(SRCS "main.cpp"
                            "rd_peripheral/rd_gpio.c"
                            "rd_peripheral/rd_i2c.c"
                            "rd_peripheral/rd_adc.c"
                            "rd_peripheral/rd_spi.cpp"
                            "CAN/mcp2515.cpp"
                            "sensor/ds1337.c"
                    INCLUDE_DIRS ".")
