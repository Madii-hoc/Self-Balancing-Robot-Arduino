// #define PRINT_DEBUG_BUILD  // Uncomment to debug MPU output via Serial Monitor

#include <PID_v1.h>
#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps20.h"

#if I2CDEV_IMPLEMENTATION == I2CDEV_ARDUINO_WIRE
  #include "Wire.h"
#endif

MPU6050 mpu;

// === PIN DEFINITIONS ===
#define MPU_INTERRUPT_PIN 2  // MPU INT connected to D2

// Motor A (Left)
#define ENA 9
#define IN1 5
#define IN2 6

// Motor B (Right)
#define IN3 7
#define IN4 8
#define ENB 10

// MPU DMP control vars
bool dmpReady = false;
uint8_t mpuIntStatus;
uint8_t devStatus;
uint16_t packetSize;
uint16_t fifoCount;
uint8_t fifoBuffer[64];

// MPU orientation/motion vars
Quaternion q;
VectorFloat gravity;
float ypr[3];
VectorInt16 gy;

volatile bool mpuInterrupt = false;
void dmpDataReady() {
  mpuInterrupt = true;
}

// === PID CONFIG ===
#define PID_MIN_LIMIT -100
#define PID_MAX_LIMIT 100
#define PID_SAMPLE_TIME_IN_MILLI 10

#define SETPOINT_PITCH_ANGLE_OFFSET -6.14
#define MIN_ABSOLUTE_SPEED 0

double setpointPitchAngle = SETPOINT_PITCH_ANGLE_OFFSET;
double pitchGyroAngle = 0;
double pitchPIDOutput = 0;

double setpointYawRate = 0;
double yawGyroRate = 0;
double yawPIDOutput = 0;

#define PID_PITCH_KP 40
#define PID_PITCH_KI 1.2
#define PID_PITCH_KD 2

#define PID_YAW_KP 0
#define PID_YAW_KI 0
#define PID_YAW_KD 0

PID pitchPID(&pitchGyroAngle, &pitchPIDOutput, &setpointPitchAngle, PID_PITCH_KP, PID_PITCH_KI, PID_PITCH_KD, DIRECT);
PID yawPID(&yawGyroRate, &yawPIDOutput, &setpointYawRate, PID_YAW_KP, PID_YAW_KI, PID_YAW_KD, DIRECT);

void setupPID() {
  pitchPID.SetOutputLimits(PID_MIN_LIMIT, PID_MAX_LIMIT);
  pitchPID.SetMode(AUTOMATIC);
  pitchPID.SetSampleTime(PID_SAMPLE_TIME_IN_MILLI);

  yawPID.SetOutputLimits(PID_MIN_LIMIT, PID_MAX_LIMIT);
  yawPID.SetMode(AUTOMATIC);
  yawPID.SetSampleTime(PID_SAMPLE_TIME_IN_MILLI);
}

void setupMotors() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  rotateMotor(0, 0);
}

void setupMPU() {
  #if I2CDEV_IMPLEMENTATION == I2CDEV_ARDUINO_WIRE
    Wire.begin(); // uses A4 (SDA), A5 (SCL)
    Wire.setClock(400000);
  #endif

  mpu.initialize();
  pinMode(MPU_INTERRUPT_PIN, INPUT);
  devStatus = mpu.dmpInitialize();


//Send any character to begin DMP programming and demo: 
//Initializing DMP...
//>**......>......-1982.00000,	735.00000,	5042.00000,	26.00000,	16.00000,	11.00000

  mpu.setXAccelOffset(-2082); 
  mpu.setYAccelOffset(739); 
  mpu.setZAccelOffset(5042);   
  mpu.setXGyroOffset(27);
  mpu.setYGyroOffset(15);
  mpu.setZGyroOffset(13);  

  if (devStatus == 0) {
    mpu.setDMPEnabled(true);
    mpuIntStatus = mpu.getIntStatus();
    dmpReady = true;
    packetSize = mpu.dmpGetFIFOPacketSize();
  }
}

void setup() {
  setupMotors();
  setupMPU();
  setupPID();

  #ifdef PRINT_DEBUG_BUILD
    Serial.begin(115200);
    while (!Serial); // wait for serial monitor
  #endif
}

void loop() {
  if (!dmpReady) return;

  if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) {
    mpu.dmpGetQuaternion(&q, fifoBuffer);
    mpu.dmpGetGravity(&gravity, &q);
    mpu.dmpGetYawPitchRoll(ypr, &q, &gravity);
    mpu.dmpGetGyro(&gy, fifoBuffer);

    yawGyroRate = gy.z;
    pitchGyroAngle = ypr[1] * 180 / M_PI;

    pitchPID.Compute();
    yawPID.Compute();

    // rotateMotor(pitchPIDOutput + yawPIDOutput, pitchPIDOutput - yawPIDOutput);
    rotateMotor(pitchPIDOutput, pitchPIDOutput);

    #ifdef PRINT_DEBUG_BUILD
      Serial.print("Pitch: ");
      Serial.print(pitchGyroAngle);
      Serial.print(" | yawGyroRate: ");
      Serial.println(yawGyroRate);
      Serial.print(" | PID Output: ");
      Serial.println(pitchPIDOutput);
      
      // Serial.print(" | PID Output: ");
      // Serial.println(pitchPIDOutput);
      delay(500);
    #endif
  }
}

void rotateMotor(int speed1, int speed2) {
  if (speed1 > 0) {
    digitalWrite(IN2, HIGH);
    digitalWrite(IN1, LOW);
  } else {
    digitalWrite(IN2, LOW);
    digitalWrite(IN1, HIGH);
  }

  if (speed2 > 0) {
    digitalWrite(IN4, HIGH);
    digitalWrite(IN3, LOW);
  } else {
    digitalWrite(IN4, LOW);
    digitalWrite(IN3, HIGH);
  }

  speed1 = constrain(abs(speed1) + MIN_ABSOLUTE_SPEED, MIN_ABSOLUTE_SPEED, 255);
  speed2 = constrain(abs(speed2) + MIN_ABSOLUTE_SPEED, MIN_ABSOLUTE_SPEED, 255);

  analogWrite(ENA, speed1);
  analogWrite(ENB, speed2);
}
