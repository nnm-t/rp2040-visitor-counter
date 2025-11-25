#include "rtc8564.hpp"

const uint8_t RTC8564::read_byte(const uint8_t reg)
{
	_wire.beginTransmission(RTC8564_ADDRESS);
	_wire.write(reg);
	_wire.endTransmission();

	_wire.requestFrom(RTC8564_ADDRESS, 1);

	if (Wire.available() == 1)
	{
		return Wire.read();
	}

	return 0;
}

void RTC8564::write_byte(const uint8_t reg, const uint8_t data)
{
	_wire.beginTransmission(RTC8564_ADDRESS);
	_wire.write(reg);
	_wire.write(data);
	_wire.endTransmission();
}

const uint8_t RTC8564::to_bcd(const uint8_t value)
{
    return ((value / 10) << 4) | (value % 10);
}

const uint8_t RTC8564::from_bcd(const uint8_t value)
{
    return ((value >> 4) * 10 + (value & 0x0F));
}

const bool RTC8564::is_voltage_low()
{
	return (read_byte(RTC8564_REG_SECONDS) >> 7) == 0x01;
}

void RTC8564::init()
{
	write_byte(RTC8564_REG_CONTROL1, 0x00);
	write_byte(RTC8564_REG_CONTROL2, 0x00);

	DateTime date_time;
	date_time.day = 1;
	date_time.month = 1;
	date_time.year = 25;

	set_date_time(date_time);

	write_byte(RTC8564_REG_MINUTE_ALARM, 0x00);
	write_byte(RTC8564_REG_HOUR_ALARM, 0x00);
	write_byte(RTC8564_REG_DAY_ALARM, 0x00);
	write_byte(RTC8564_REG_WEEKDAY_ALARM, 0x00);
	write_byte(RTC8564_REG_CLKOUT_FREQ, 0x00);
	write_byte(RTC8564_REG_TIMER_CONTROL, 0x00);
}

const DateTime RTC8564::get_date_time()
{
	DateTime date_time;

	const uint8_t second_bcd = read_byte(RTC8564_REG_SECONDS);
	const uint8_t minute_bcd = read_byte(RTC8564_REG_MINUTES);
	const uint8_t hour_bcd = read_byte(RTC8564_REG_HOURS);
	const uint8_t day_bcd = read_byte(RTC8564_REG_DAYS);
	const uint8_t month_bcd = read_byte(RTC8564_REG_MONTHS);
	const uint8_t year_bcd = read_byte(RTC8564_REG_YEARS);

	date_time.second = from_bcd(second_bcd & 0x7F);
	date_time.minute = from_bcd(minute_bcd & 0x7F);
	date_time.hour = from_bcd(hour_bcd & 0x3F);
	date_time.day = from_bcd(day_bcd & 0x3F);
	date_time.month = from_bcd(month_bcd & 0x1F);
	date_time.year = from_bcd(year_bcd);

	return date_time;
}

void RTC8564::set_date_time(const DateTime& date_time)
{
	write_byte(RTC8564_REG_CONTROL1, 0x20);

	const uint8_t second_bcd = to_bcd(date_time.second);
	write_byte(RTC8564_REG_SECONDS, second_bcd);

	const uint8_t minute_bcd = to_bcd(date_time.minute);
	write_byte(RTC8564_REG_MINUTES, minute_bcd);
	
	const uint8_t hour_bcd = to_bcd(date_time.hour);
	write_byte(RTC8564_REG_HOURS, hour_bcd);

	const uint8_t day_bcd = to_bcd(date_time.day);
	write_byte(RTC8564_REG_DAYS, day_bcd);

	const uint8_t month_bcd = to_bcd(date_time.month);
	write_byte(RTC8564_REG_MONTHS, month_bcd);
	
	const uint8_t year_bcd = to_bcd(date_time.year);
	write_byte(RTC8564_REG_YEARS, year_bcd);

	write_byte(RTC8564_REG_CONTROL1, 0x00);
}