#pragma once

#include <Arduino.h>
#include <Wire.h>

#define RTC8564_ADDRESS								0x51

#define RTC8564_REG_CONTROL1                        0x00
#define RTC8564_REG_CONTROL2                        0x01
#define RTC8564_REG_SECONDS                         0x02
#define RTC8564_REG_MINUTES                         0x03
#define RTC8564_REG_HOURS                           0x04
#define RTC8564_REG_DAYS                            0x05
#define RTC8564_REG_WEEKDAYS                        0x06
#define RTC8564_REG_MONTHS                          0x07
#define RTC8564_REG_YEARS                           0x08
#define RTC8564_REG_MINUTE_ALARM                    0x09
#define RTC8564_REG_HOUR_ALARM                      0x0A
#define RTC8564_REG_DAY_ALARM                       0x0B
#define RTC8564_REG_WEEKDAY_ALARM                   0x0C
#define RTC8564_REG_CLKOUT_FREQ                     0x0D
#define RTC8564_REG_TIMER_CONTROL                   0x0E
#define RTC8564_REG_TIMER                           0x0F

struct DateTime {
    uint8_t second = 0;
    uint8_t minute = 0;
    uint8_t hour = 0;
    uint8_t day = 0;
    uint8_t month = 0;
    uint8_t year = 0;
};

class RTC8564
{
	TwoWire& _wire;

	const uint8_t read_byte(const uint8_t reg);

	void write_byte(const uint8_t reg, const uint8_t data);

	const uint8_t to_bcd(const uint8_t value);

	const uint8_t from_bcd(const uint8_t value);

public:
	RTC8564(TwoWire& wire) : _wire(wire)
	{

	}

	void init();

	const bool is_voltage_low();

	const DateTime get_date_time();

	void set_date_time(const DateTime& date_time);
};