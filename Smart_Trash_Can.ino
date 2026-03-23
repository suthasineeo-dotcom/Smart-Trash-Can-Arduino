#include <Servo.h>

// กำหนดขาของ Ultrasonic Sensor (อัปเดตตามที่คุณต่อจริง)
const int trigPin = 5;  
const int echoPin = 6;  

// กำหนดขาของ Servo Motor (อัปเดตตามที่คุณต่อจริง)
const int servoPin = 9; 

// กำหนดระยะทางที่จะให้ฝาเปิด (เซนติเมตร)
const int triggerDistance = 20; 

// กำหนดองศาการเปิด-ปิดของฝา (อาจต้องปรับให้เข้ากับกลไกจริง)
const int closeAngle = 90;   // องศาตอนปิดฝา
const int openAngle = 0;   // องศาตอนเปิดฝา

// ตัวแปรสำหรับคำนวณระยะทาง
long duration;
int distance;

// สร้างออบเจกต์ Servo
Servo myServo;

void setup() {
  Serial.begin(9600);       // เปิดใช้งานหน้าจอ Serial Monitor เพื่อดูระยะทาง
  
  pinMode(trigPin, OUTPUT); // กำหนดขา Trig เป็นตัวส่งคลื่น
  pinMode(echoPin, INPUT);  // กำหนดขา Echo เป็นตัวรับคลื่น
  
  myServo.attach(servoPin);  // แจ้งให้บอร์ดรู้ว่า Servo ต่ออยู่กับขา 9
  myServo.write(closeAngle); // สั่งให้ตอนเปิดเครื่องฝาต้องปิดอยู่
  delay(1000);
}

void loop() {
  // 1. สั่งให้ Ultrasonic Sensor ยิงคลื่นเสียงออกไป
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. รับระยะเวลาที่คลื่นเสียงสะท้อนกลับมา
  duration = pulseIn(echoPin, HIGH);

  // 3. คำนวณเป็นระยะทาง (เซนติเมตร)
  distance = duration * 0.034 / 2;
  
  // พิมพ์ค่าออกทางหน้าจอ Serial Monitor เพื่อทดสอบ
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 4. ตรวจสอบเงื่อนไขการเปิดฝา (ถ้าระยะน้อยกว่าหรือเท่ากับ 20 ซม.)
  if (distance > 0 && distance <= triggerDistance) {
    myServo.write(openAngle); // สั่งให้ Servo หมุนเพื่อเปิดฝา
    delay(3000);              // เปิดฝาค้างไว้ 3 วินาที
  } else {
    myServo.write(closeAngle); // ปิดฝากลับ
  }

  delay(100); // หน่วงเวลาเล็กน้อยก่อนวัดรอบถัดไป
}