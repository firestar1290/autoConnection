Project to demonstrate knowledge of SPI and I2C on STM32U545RE-Q

This connects I2C1 and I2C2 to each other as master and slave repesctively, and connects SPI1 and SPI3 as master and slave respectively.
Then it sends an 11-byte string from master to slave
The I2C slave address is 0x20, the SPI mode is 0 with an 8 bit data size