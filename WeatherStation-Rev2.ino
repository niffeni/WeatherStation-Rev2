//WeatherStation-Rev2
#define SOFTWARE_VERSION "0.1.1"

#include <Wire.h>                 // Библиотека для работы I2C
#include <OneWire.h>              // Библиотека для работы OneWire

#include <DallasTemperature.h>    // Библиотека для работы DS18B20
#include <DHT.h>                  // Библиотека для работы DHT22

#include <Adafruit_SSD1306.h>     // Библиотеки для работы OLED 0.96
#include <Adafruit_GFX.h>

#define DS18B20PIN 3              // Сигнальный пин DS18B20
#define DHT22PIN 4                // Сигнальный пин DHT22

#define I2C_SDA 6                 // Пины для I2C
#define I2C_SCL 5

#define SCREEN_WIDTH  128         // Разрешение дисплея
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1          // Нет пина Reset
#define SCREEN_ADDRESS 0x3C       // Адрес дисплея


OneWire oneWire(DS18B20PIN);      // Создание объектов датчиков и дисплея
DallasTemperature sensor(&oneWire);
DHT dht(DHT22PIN, DHT22);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int LED_GREEN = 10;
const int LED_RED = 7;
const int LED_ONBOARD = 8;

bool error = false;

int DisplayMode = 0;

float TempOut;
float TempIn;
float HumIn;

const unsigned long SensorInterval = 2500;       // Переменные для таймера отображения и опроса
const unsigned long DisplayInterval = 10000;
unsigned long PreviousMillis = 0;
unsigned long PreviousDisplayMillis = 0;

float ReadTempOut(){                   // Функция опроса температуры с датчика DS18B20
  sensor.requestTemperatures();
  return sensor.getTempCByIndex(0);
}

float ReadTempIn(){                    // Функция опроса температуры с датчика DHT22
  return dht.readTemperature();
}

float ReadHumIn(){                     // Функция опроса влажности с датчика DHT22
  return dht.readHumidity();
}

void DisplayStartup(){                 // Функция вывода стартового сообщения на дисплей
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Weather Station");
  display.drawFastHLine(0, 11, 128, SSD1306_WHITE);
  
  display.setTextSize(1);
  display.setCursor(0, 16);
  display.println("Starting...");

  display.setTextSize(1);
  display.setCursor(0, 56);
  display.println("Firmware v" SOFTWARE_VERSION);
  display.display();
}

void DisplayInternalSensorError(){             // Функция вывода сообщения об ошибке внутреннего датчика на дисплей
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Error");
  display.drawFastHLine(0, 11, 128, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 16);
  display.println("Internal sensor error");

  display.setTextSize(1);
  display.setCursor(0, 56);
  display.println("Firmware v" SOFTWARE_VERSION);
  display.display();
}

void DisplayExternalSensorError(){             // Функция вывода сообщения об ошибке внешнего датчика на дисплей
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Error");
  display.drawFastHLine(0, 11, 128, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 16);
  display.println("External sensor error");

  display.setTextSize(1);
  display.setCursor(0, 56);
  display.println("Firmware v" SOFTWARE_VERSION);
  display.display();
}

void DisplayIndoorsTemp(){             // Функция отображения температуры в помещении
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Indoors");
  display.drawFastHLine(0, 11, 128, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 16);
  display.println("Temperature");

  display.setTextSize(2);
  display.setCursor(0, 36);
  display.print(TempIn, 1);
  display.println(" C");
  display.display();
}

void DisplayIndoorsHum(){              // Функция отображения влажности в помещении
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Indoors");
  display.drawFastHLine(0, 11, 128, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 16);
  display.println("Humidity");

  display.setTextSize(2);
  display.setCursor(0, 36);
  display.print(HumIn, 1);
  display.println(" %");
  display.display();
}

void DisplayOutdoorsTemp(){            // Функция отображения температуры на улице
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Outdoors");
  display.drawFastHLine(0, 11, 128, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 16);
  display.println("Temperature");

  display.setTextSize(2);
  display.setCursor(0, 36);
  display.print(TempOut, 1);
  display.println(" C");
  display.display();
}

void setup(){
  Serial.begin(115200);

  sensor.begin();                      // Инициализация DS18B20
  sensor.setResolution(12);            // Разрешение датчика 12 бит
  dht.begin();                         // Инициализация DHT22

  Wire.begin(I2C_SDA, I2C_SCL);        // Инициализация I2C

  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);     // Инициализация дисплея
  display.setTextColor(SSD1306_WHITE);                     // Установка цвета дисплея

  DisplayStartup();

  for(int i = 0; i < 3; i++){          // Прогрев датчиков - 3 холостых опроса.
    TempOut = ReadTempOut();
    TempIn = ReadTempIn();
    HumIn = ReadHumIn();
    delay(2000);
  }

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_ONBOARD, OUTPUT);
  
  digitalWrite(LED_ONBOARD, LOW);
}

void loop() {
  unsigned long CurrentMillis = millis();

  if (CurrentMillis - PreviousMillis >= SensorInterval){                       // Опрос датчиков раз в 2.5 секунды без delay
    PreviousMillis = CurrentMillis;

    TempOut = ReadTempOut();
    TempIn = ReadTempIn();
    HumIn = ReadHumIn();

    if (TempOut == DEVICE_DISCONNECTED_C || isnan(TempIn) || isnan(HumIn)) {   // Обработка ошибок
      error = true;

      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_RED, HIGH);

      if(TempOut == DEVICE_DISCONNECTED_C){      // Обработка ошибки DS18B20
        Serial.println("Error: Check DS18B20");
        DisplayExternalSensorError();
      }

      if (isnan(TempIn) || isnan(HumIn)){        // Обработка ошибки DHT22
        Serial.println("Error: Check DHT22");
        DisplayInternalSensorError();
      }
    }

    else{                                        // Если ошибок нет
      error = false;

      switch (DisplayMode){                      // Отображаемый режим дисплея, в зависимости от режима
        case 0:
          DisplayIndoorsTemp();
          break;
        
        case 1:
          DisplayIndoorsHum();
          break;
        
        case 2:
          DisplayOutdoorsTemp();
          break;
      }


      digitalWrite(LED_GREEN, HIGH);
      digitalWrite(LED_RED, LOW);

      Serial.print("TempOut: ");
      Serial.println(TempOut);
      Serial.print("TempIn: ");
      Serial.println(TempIn);
      Serial.print("HumIn: ");
      Serial.println(HumIn);
      Serial.println(" ");

      if (millis() - PreviousDisplayMillis >= DisplayInterval){      // Увеличение переменной режима дисплея раз в 10 секунд без delay 
        PreviousDisplayMillis = millis();

        DisplayMode++;

        if(DisplayMode > 2){
          DisplayMode = 0;
        }
      }
    }
  }
}