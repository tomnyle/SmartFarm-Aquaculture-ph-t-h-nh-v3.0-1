#ifndef PINS_H
#define PINS_H

#include <stdint.h>

// ESP32 Relay X8 uses a shared 74HC595/74HC165 bus for relays and inputs.
constexpr uint8_t NUM_RELAYS = 8;
constexpr uint8_t NUM_INPUTS = 8;

constexpr uint8_t SHIFT_REGISTER_OE_PIN = 13;     // Active low
constexpr uint8_t SHIFT_REGISTER_LATCH_PIN = 25;
constexpr uint8_t SHIFT_REGISTER_CLOCK_PIN = 26;
constexpr uint8_t RELAY_SHIFT_DATA_PIN = 33;
constexpr uint8_t INPUT_SHIFT_DATA_PIN = 27;

static const uint8_t INPUT_BIT_MAP[NUM_INPUTS] = {4, 3, 5, 2, 6, 1, 7, 0};

// Sensor pins follow the existing Aquaculture wiring.
#define RS485_RX_PIN 18
#define RS485_TX_PIN 19
#define RS485_DE_PIN 32
#define PH_ADC_CHANNEL 0
#define DO_ADC_CHANNEL 1
#define ADS1115_I2C_ADDRESS 0x48
#define ONE_WIRE_BUS 4
#define DHTPIN 5
#define DHTTYPE DHT22
#define I2C_SDA 21
#define I2C_SCL 22

// RelayManager indexes are zero-based; these match the PCB relay labels 1-8.
constexpr uint8_t PUMP_RELAY = 0;
constexpr uint8_t AERATOR_RELAY = 1;
constexpr uint8_t CIRCULATION_RELAY = 2;
constexpr uint8_t FEEDER_RELAY = 3;
constexpr uint8_t VALVE_RELAY = 4;
constexpr uint8_t LIGHT_RELAY = 5;
constexpr uint8_t SPARE1_RELAY = 6;
constexpr uint8_t SPARE2_RELAY = 7;

#endif // PINS_H
