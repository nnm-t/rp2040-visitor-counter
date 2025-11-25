#include <Arduino.h>
#include <Wire.h>
#include <SD.h>

#include "rtc8564.hpp"

#define GPIO_LED_RED                    26
#define GPIO_LED_GREEN                  27
#define GPIO_SW0                        28
#define GPIO_SW1                        29

#define GPIO_LED_RGB_RED                17
#define GPIO_LED_RGB_GREEN              16
#define GPIO_LED_RGB_BLUE               25

#define GPIO_SPI_SS                     1

#define SERIAL_BUFFER_SIZE              128
#define TIMER_TICK_MS                   10

enum class PressedSwitch
{
    NONE = 0,
    SW0 = GPIO_SW0,
    SW1 = GPIO_SW1
};

namespace {
    struct repeating_timer timer;
    RTC8564 rtc8564(Wire);

    bool is_sd_available = false;
    bool is_date_time_set = false;

    char serial_buffer[SERIAL_BUFFER_SIZE] = { 0 };
    uint8_t serial_buffer_len = 0;

    volatile PressedSwitch pressed_switch = PressedSwitch::NONE;
    volatile bool is_pressed = false;
    volatile uint16_t pressed_ms = 0;
}

void on_sw0_pressed()
{
    if (pressed_switch == PressedSwitch::NONE && !is_pressed)
    {
        pressed_switch = PressedSwitch::SW0;
    }
}

void on_sw1_pressed()
{
    if (pressed_switch == PressedSwitch::NONE && !is_pressed)
    {
        pressed_switch = PressedSwitch::SW1;
    }
}

bool on_timer_ticked(struct repeating_timer* t)
{
    if (is_pressed)
    {
        pressed_ms += TIMER_TICK_MS;
    }

    return true;
}

bool write_csv(const PressedSwitch pressed_switch)
{
    // 日時未設定
    if (!is_date_time_set)
    {
        return false;
    }

    if (!is_sd_available)
    {
        return false;
    }

    // 書込中は緑色LED点灯
    digitalWrite(GPIO_LED_RGB_GREEN, LOW);

    // 日時を取得
    DateTime date_time = rtc8564.get_date_time();

    // 日付.csv でファイルを開き、末尾に書き込む
    char file_name[15];
    snprintf(file_name, sizeof(file_name), "20%02d_%02d_%02d.csv", date_time.year, date_time.month, date_time.day);

    File file = SD.open(file_name, FILE_WRITE);

    // 時刻,SW番号 の形式で1行ずつ書き込む
    char line_str[12];
    const uint8_t sw_number = pressed_switch == PressedSwitch::SW0 ? 0 : 1;
    snprintf(line_str, sizeof(line_str), "%02d:%02d:%02d,%d\n", date_time.hour, date_time.minute, date_time.second, sw_number);
    file.write(line_str, strlen(line_str));

    file.close();

    delay(50);
    digitalWrite(GPIO_LED_RGB_GREEN, HIGH);

    return true;
}

void parse_command()
{
    // 完全一致
    if(strcmp(serial_buffer, "get") == 0)
    {
        // 日時をUARTへ出力
        const DateTime date_time = rtc8564.get_date_time();
        Serial.printf("DateTime: 20%02d/%02d/%02d %02d:%02d:%02d\n", date_time.year, date_time.month, date_time.day, date_time.hour, date_time.minute, date_time.second);
        return;
    }

    // 前方3文字一致
    if(strncmp(serial_buffer, "set", 3) == 0)
    {
        // 日時抜き出し
        String str(serial_buffer);
        String year_str = str.substring(4, 8);
        String month_str = str.substring(9, 11);
        String day_str = str.substring(12, 14);

        String hour_str = str.substring(15, 17);
        String minute_str = str.substring(18, 20);
        String second_str = str.substring(21, 23);

        DateTime date_time;
        date_time.year = year_str.toInt() - 2000;
        date_time.month = month_str.toInt();
        date_time.day = day_str.toInt();

        date_time.hour = hour_str.toInt();
        date_time.minute = minute_str.toInt();
        date_time.second = second_str.toInt();

        rtc8564.set_date_time(date_time);

        // 日付設定フラグを立てる
        is_date_time_set = true;
        digitalWrite(GPIO_LED_RGB_RED, HIGH);

        Serial.printf("Set datetime: 20%02d/%02d/%02d %02d:%02d:%02d\n", date_time.year, date_time.month, date_time.day, date_time.hour, date_time.minute, date_time.second);

        return;
    }

    Serial.println("Invalid command");
}

void setup()
{
    pinMode(GPIO_LED_RED, OUTPUT);
    pinMode(GPIO_LED_GREEN, OUTPUT);
    
    pinMode(GPIO_LED_RGB_RED, OUTPUT);
    pinMode(GPIO_LED_RGB_GREEN, OUTPUT);
    pinMode(GPIO_LED_RGB_BLUE, OUTPUT);

    pinMode(GPIO_SW0, INPUT_PULLUP);
    pinMode(GPIO_SW1, INPUT_PULLUP);

    // スイッチ用LEDはLOW
    digitalWrite(GPIO_LED_RED, LOW);
    digitalWrite(GPIO_LED_GREEN, LOW);

    // RGB LEDはシンク駆動なのでHIGHにする
    digitalWrite(GPIO_LED_RGB_RED, HIGH);
    digitalWrite(GPIO_LED_RGB_GREEN, HIGH);
    digitalWrite(GPIO_LED_RGB_BLUE, HIGH);

    // GPIO割り込み
    attachInterrupt(GPIO_SW0, on_sw0_pressed, RISING);
    attachInterrupt(GPIO_SW1, on_sw1_pressed, RISING);
    
    // タイマー割り込み (10ms)
    add_repeating_timer_ms(TIMER_TICK_MS, on_timer_ticked, nullptr, &timer);

    // RTC8564 I2C
    Wire.begin();

    // バックアップ電源断を検出時、赤色LEDを点灯
    if (rtc8564.is_voltage_low())
    {
        digitalWrite(GPIO_LED_RGB_RED, LOW);
        is_date_time_set = false;
    }
    else
    {
        is_date_time_set = true;
    }

    // SD初期化、カードあれば青色LEDを点灯
    is_sd_available = SD.begin(GPIO_SPI_SS);
    if (is_sd_available)
    {
        digitalWrite(GPIO_LED_RGB_BLUE, LOW);
    }

    // UART
    Serial.begin(115200);
}

void loop()
{
    // const DateTime date_time = rtc8564.get_date_time();

    // Serial.printf("20%02d/%02d/%02d %02d:%02d:%02d\n", date_time.year, date_time.month, date_time.day, date_time.hour, date_time.minute, date_time.second);
    while (Serial.available())
    {
        const char c = Serial.read();

        // 改行コード検出でコマンド実行
        if (c == '\n')
        {
            // コマンド解釈
            parse_command();

            // バッファ消去
            memset(serial_buffer, 0x00, SERIAL_BUFFER_SIZE);
            serial_buffer_len = 0;

            continue;
        }

        // バッファあふれの場合は読み込まない
        if (serial_buffer_len >= SERIAL_BUFFER_SIZE - 1)
        {
            continue;
        }

        // 1文字ずつバッファに追加
        serial_buffer[serial_buffer_len] = c;
        serial_buffer_len++;
    }

    // スイッチ押下検出
    switch (pressed_switch)
    {
        case PressedSwitch::SW0:
            digitalWrite(GPIO_LED_RED, HIGH);

            // 時刻をCSV書き出し
            write_csv(PressedSwitch::SW0);

            pressed_switch = PressedSwitch::NONE;
            is_pressed = true;
            break;
        case PressedSwitch::SW1:
            digitalWrite(GPIO_LED_GREEN, HIGH);

            // 時刻をCSV書き出し
            write_csv(PressedSwitch::SW1);

            pressed_switch = PressedSwitch::NONE;
            is_pressed = true;
            break;
    }

    // 1000ms経過後にフラグを降ろす (チャタリング防止)
    if (pressed_ms > 1000)
    {
        digitalWrite(GPIO_LED_RED, LOW);
        digitalWrite(GPIO_LED_GREEN, LOW);

        is_pressed = false;
        pressed_ms = 0;
    }
}
