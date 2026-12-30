#include <Wire.h>
// #include <driverlib.h>

#include <SparkFun_Qwiic_OLED.h>  //http://librarymanager/All#SparkFun_Qwiic_OLED
Qwiic1in3OLED myOLED;             // 128x64

// Fonts
#include <res/qw_fnt_5x7.h>
#include <res/qw_fnt_8x16.h>
#include <res/qw_fnt_31x48.h>
#include <res/qw_fnt_7segment.h>
#include <res/qw_fnt_largenum.h>


#define SAMPLE_RATE 5000 // takes 5000 voltage measurements every second
#define SAMPLE_PERIOD (1000000 / SAMPLE_RATE) // 1second = 1 million micro seconds    takes one sample every 200 microseconds

const int input = 34;  // ADC pin
const int size = 1000; // 1000 samples to analyze

float real_array[size];
float x1[1024];
float x2[1024];
const float alpha = 0.883f;
float frequency;



void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(input, INPUT);
  Wire.begin();
  delay(100);
  myOLED.begin();
  myOLED.erase();
  myOLED.setFont(QW_FONT_5X7);
  myOLED.text(0, 10, "-------------------------");
  myOLED.text(0, 22, "-------------------------");
  myOLED.text(0, 34, "-------------------------");
  myOLED.text(0, 46, "-------------------------");
  myOLED.text(0, 58, "-------------------------");
  myOLED.display();
}

void loop() {
  // sample
  unsigned long start_time = micros();  // --> unsigned means no negative
  for (int i = 0; i < size; i++) {
    int read = analogRead(input);
    real_array[i] = (read * 3.3) / 4095.0;
    // wait until next sample time
    while (micros() - start_time < SAMPLE_PERIOD) { //sample period = 1 sample eve
    }
    start_time += SAMPLE_PERIOD;
  }

  // highpass filter
  for (int c = 0; c < size; c++) {
    x1[c] = real_array[c];
  }
  x2[0] = x1[0];
  for (int c = 1; c < size; c++) {
    x2[c] = alpha * x2[c - 1] + alpha * (x1[c] - x1[c - 1]);
  }

  // get the frequency

  int zero_crossing = 0;

  for (int c = 1; c < size; c++) {
    if (x2[c] >= 0 && x2[c - 1] < 0) {
      zero_crossing++;
    }
  }

  frequency = 5 * zero_crossing;


  // filter the frequency

  Serial.println(frequency);
  // Serial.println("myOLED.setFont works");
  // myOLED.text(0,0,"working");
  // myOLED.display();

  const int offset = 5;

  if ((abs(frequency - 440) <= offset) || (abs(frequency - 220) <= offset) || (abs(frequency - 880) <= offset) || (abs(frequency - 1760) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "-------------------------");
    myOLED.text(0, 22, "-------------------------");
    myOLED.text(0, 34, "----------- -------------");
    myOLED.text(0, 40, "           A             ");
    myOLED.text(0, 46, "----------- -------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("A works");
  } else if ((abs(frequency - 466) <= offset)||(abs(frequency - 932) <= offset)||(abs(frequency - 233) <= offset) || (abs(frequency - 1864) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "-------------------------");
    myOLED.text(0, 22, "-------------------------");
    myOLED.text(0, 34, "-----------   -----------");
    myOLED.text(0, 40, "           A(s)          ");
    myOLED.text(0, 46, "-----------   -----------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("A# works");
  } else if ((abs(frequency - 494) <= offset)||(abs(frequency - 988) <= offset)||(abs(frequency - 247) <= offset) || (abs(frequency - 1975) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "-------------------------");
    myOLED.text(0, 22, "-------------------------");
    myOLED.text(0, 34, "----------- B -----------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("B works");
  } else if ((abs(frequency - 523) <= offset) || (abs(frequency - 1046) <= offset) || (abs(frequency - 261) <= offset)|| (abs(frequency - 2093) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "-------------------------");
    myOLED.text(0, 22, "----------- -------------");
    myOLED.text(0, 28, "           C             ");
    myOLED.text(0, 34, "----------- -------------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("C works");
  } else if ((abs(frequency - 554) <= offset) || (abs(frequency - 1109) <= offset) || (abs(frequency - 277) <= offset)|| (abs(frequency - 2217) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "-------------------------");
    myOLED.text(0, 22, "-----------   -----------");
    myOLED.text(0, 28, "           C(s)          ");
    myOLED.text(0, 34, "-----------   -----------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("C# works");
  } else if ((abs(frequency - 587) <= offset) || (abs(frequency - 1175) <= offset) || (abs(frequency - 294) <= offset)|| (abs(frequency - 2349) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "-------------------------");
    myOLED.text(0, 22, "------------ D ----------");
    myOLED.text(0, 34, "-------------------------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("D works");
  } else if ((abs(frequency - 622) <= offset) || (abs(frequency - 1244) <= offset) || (abs(frequency - 311) <= offset)|| (abs(frequency - 2489) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "------------    ---------");
    myOLED.text(0, 22, "----------- D(s) --------");
    myOLED.text(0, 34, "------------    ---------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("D# works");
  } else if ((abs(frequency - 659) <= offset) || (abs(frequency - 1318) <= offset) || (abs(frequency - 329) <= offset)|| (abs(frequency - 2637) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "----------- -------------");
    myOLED.text(0, 16, "           E             ");
    myOLED.text(0, 22, "----------- -------------");
    myOLED.text(0, 34, "-------------------------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("E works");
  } else if ((abs(frequency - 698) <= offset) || (abs(frequency - 1397) <= offset) || (abs(frequency - 349) <= offset)|| (abs(frequency - 2793) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "----------- F -----------");
    myOLED.text(0, 22, "------------ ------------");
    myOLED.text(0, 34, "-------------------------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("F works");
  } else if ((abs(frequency - 739) <= offset) || (abs(frequency - 1480) <= offset) || (abs(frequency - 370) <= offset)|| (abs(frequency - 2960) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 10, "----------- F(s) --------");
    myOLED.text(0, 22, "------------   ----------");
    myOLED.text(0, 34, "-------------------------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("F# works");
  } else if ((abs(frequency - 784) <= offset) || (abs(frequency - 1568) <= offset) || (abs(frequency - 392) <= offset)|| (abs(frequency - 3136) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 6,  "            G            ");
    myOLED.text(0, 10, "------------ ------------");
    myOLED.text(0, 22, "-------------------------");
    myOLED.text(0, 34, "-------------------------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("G works");
  } else if ((abs(frequency - 830) <= offset) || (abs(frequency - 1661) <= offset) || (abs(frequency - 415) <= offset)|| (abs(frequency - 3322) <= offset)) {
    myOLED.erase();
    myOLED.setFont(QW_FONT_5X7);
    myOLED.text(0, 6,  "            G(s)         ");
    myOLED.text(0, 10, "------------    ---------");
    myOLED.text(0, 22, "-------------------------");
    myOLED.text(0, 34, "-------------------------");
    myOLED.text(0, 46, "-------------------------");
    myOLED.text(0, 58, "-------------------------");
    myOLED.display();
    Serial.println("G# works");
  }


  delay(100);
}
