// V2 with EEPROM calibration, restored from the build notes.
// Not yet re-tested on the robot.
#include <EEPROM.h>

// EEPROM map: 0 = magic byte, 1 = boot flag, 2-17 = eight int thresholds
#define ADDR_MAGIC  0
#define ADDR_BOOT   1
#define ADDR_THRESH 2
#define MAGIC       0xA5

// CD74HC4067 Multiplexer Pins (S3 & EN tied to GND)
#define s0 A0
#define s1 A1
#define s2 A2
#define SIG_pin A3

// TB6612FNG Motor Driver Pins
#define STBY 12
#define PWMA 9
#define AIN1 8
#define AIN2 7
#define PWMB 10
#define BIN1 4
#define BIN2 5

#define led 13

int last_dir = 1;           // -1 = line last seen on Left | +1 = line last seen on Right
float left_motor_scale  = 0.95;
float right_motor_scale = 1;

// Sensor & Calibration Arrays
int sensor_raw[8];
int sensor[8];
int sensor_min[8];
int sensor_max[8];
int sensor_threshold[8];
int sensor_weight[8] = { 10, 20, 30, 40, 50, 60, 70, 80 };

int sum = 0;
int count = 0;
int line_position = 45;
int error = 0;
int previous_error = 0;

// PID Gains & Speed Limits (Tune these for 600 RPM @ 10.2V)
float kp = 5.2;
float ki = 0.0;
float kd = 20;

float P = 0;
float I = 0;
float D = 0;
int PID_value = 0;

int base_speed = 215;   // Forward cruise PWM (0-255)
int max_speed  = 255;  // Upper PWM clamp during turns
int turn_speed = 145;  // Pivot PWM when line is lost (count == 0)

// Polarity & Calibration Settings
bool line_reads_high = true;  // true = black line gives higher ADC than white floor
int cal_speed = 100;           // In-place spin PWM during calibration

void setup() {
  pinMode(s0, OUTPUT);
  pinMode(s1, OUTPUT);
  pinMode(s2, OUTPUT);
  pinMode(SIG_pin, INPUT);

  pinMode(STBY, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(led, OUTPUT);
  ADCSRA = (ADCSRA & 0b11111000) | 0x04;
  digitalWrite(STBY, HIGH);
  motor(0, 0);

  // Reset pressed again during the blink window = recalibrate
  bool double_reset = (EEPROM.read(ADDR_BOOT) == 1);
  EEPROM.update(ADDR_BOOT, double_reset ? 0 : 1);

  // 4-second startup wait with 1 Hz LED blink
  for (int i = 0; i < 4; i++) {
    digitalWrite(led, HIGH);
    delay(500);
    digitalWrite(led, LOW);
    delay(500);
  }
  EEPROM.update(ADDR_BOOT, 0);

  if (double_reset || EEPROM.read(ADDR_MAGIC) != MAGIC) {
    SensorCalibration();
    saveThresholds();
  } else {
    loadThresholds();
    for (int i = 0; i < 3; i++) {
      digitalWrite(led, HIGH);
      delay(100);
      digitalWrite(led, LOW);
      delay(100);
    }
  }

  // Settle pause before launching
  delay(3000);
}

void loop() {
  read_sensor();
  PID_Controller();
}

void saveThresholds() {
  for (int i = 0; i < 8; i++) {
    EEPROM.put(ADDR_THRESH + i * sizeof(int), sensor_threshold[i]);
  }
  EEPROM.update(ADDR_MAGIC, MAGIC);
}

void loadThresholds() {
  for (int i = 0; i < 8; i++) {
    EEPROM.get(ADDR_THRESH + i * sizeof(int), sensor_threshold[i]);
  }
}
