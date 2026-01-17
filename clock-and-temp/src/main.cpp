#include <Arduino.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <time.h>

// time and date
#define GMTOFFSET 7200  // +2GMT in seconds
#define SERVER "pool.ntp.org"
#define DAYLIGHTOFFSET 0
#define UNIT 3  // num chars in a unit of time/date

// wifi
#define SSID    // insert wifi ssid
#define PW      // insert wifi password

// lcd
#define DHT_PIN 15
DHT dht(DHT_PIN, 11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// globals
struct display {
  char year[UNIT];
  char month[UNIT];
  char day[UNIT];
  char hour[UNIT];
  char minute[UNIT];
  char second[UNIT];
  // use int to save space on display
  int temperature;
  int humidity;
};

// prototypes
struct display get_data(void);
void connect_wifi(void);

void setup()
{
  lcd.init();
  lcd.backlight();
  connect_wifi();
  
  lcd.setCursor(14, 0);
  lcd.print((char) 0xDF);   // °
  lcd.print("C");
  lcd.setCursor(15, 1);
  lcd.print("%");

  dht.begin();  
}

void loop()
{
  // use int for temp and humid to save space on lcd
  struct display data;
  
  data = get_data();

  // print date
  lcd.setCursor(0, 0);
  lcd.print(data.year);
  lcd.print("/");
  lcd.print(data.month);
  lcd.print("/");
  lcd.print(data.day);

  // print time
  lcd.setCursor(0, 1);
  lcd.print(data.hour);
  lcd.print(":");
  lcd.print(data.minute);
  lcd.print(":");
  lcd.print(data.second);

  // print temp and humid
  lcd.setCursor(12, 0);
  lcd.print(data.temperature);
  lcd.setCursor(13, 1);
  lcd.print(data.humidity);

  delay(1000);
}

struct display get_data(void)
{
  struct display data;
  struct tm time_info;

  configTime(GMTOFFSET, DAYLIGHTOFFSET, SERVER);
  getLocalTime(&time_info);

  strftime(data.day, UNIT, "%d", &time_info);
  strftime(data.month, UNIT, "%m", &time_info);
  strftime(data.year, UNIT, "%y", &time_info);
  strftime(data.hour, UNIT, "%H", &time_info);
  strftime(data.minute, UNIT, "%M", &time_info);
  strftime(data.second, UNIT, "%S", &time_info);

  data.humidity = dht.readHumidity();
  data.temperature = dht.readTemperature();

  return data;
}

void connect_wifi(void)
{
  lcd.setCursor(0, 0);
  lcd.print("Connecting to");
  lcd.setCursor(0, 1);
  lcd.print(SSID);

  WiFi.begin(SSID, PW);
  while (WiFi.status() != WL_CONNECTED);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Connected to");
  lcd.setCursor(0, 1);
  lcd.print(SSID);
  delay(1000);

  lcd.clear();
}