#ifndef PINS_H
#define PINS_H

// ==================== SENSOR PINS ====================
// DS18B20 DATA wire
#define ONE_WIRE_BUS 23

// DHT Sensor
#define DHTPIN 15           // DHT22 data pin
#define DHTTYPE DHT22       // DHT22 sensor type

// I2C bus shared by ADS1115 and optional BH1750
#define I2C_SDA 21
#define I2C_SCL 22

// ==================== DC812 RELAY BOARD ====================
// The eight relays are driven through a 74HC595 shift register.
#define RELAY_SHIFT_CLOCK_PIN 26
#define RELAY_SHIFT_LATCH_PIN 25
#define RELAY_SHIFT_DATA_PIN 33
#define RELAY_OUTPUT_ENABLE_PIN 13
#define RELAY_INPUT_DATA_PIN 27

// Logical relay channels, numbered from 0 to 7 on the board example.
#define PUMP_RELAY_CHANNEL 0
#define AERATOR_RELAY_CHANNEL 1
#define CIRCULATION_RELAY_CHANNEL 2
#define FEEDER_RELAY_CHANNEL 3

// Status LED (Optional)
#define LED_PIN 2           // Built-in LED for status

// ==================== SPI PINS (Optional - Reserved) ====================
// #define SPI_MOSI 23
// #define SPI_MISO 19
// #define SPI_CLK 18

#endif // PINS_H
