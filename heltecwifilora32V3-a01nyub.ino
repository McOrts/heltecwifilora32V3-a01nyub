#include "Arduino.h"
#include "softSerial.h"

// CubeCell softSerial constructor = TX, RX
softSerial rs485(GPIO1, GPIO2);

// Modbus request:
// Slave address: 1
// Function: 03
// Register: 0x0101
// Quantity: 1
//
// 01 03 01 01 00 01 D4 36
uint8_t request[] = {
  0x01, 0x03, 0x01, 0x01,
  0x00, 0x01, 0xD4, 0x36
};

uint8_t response[7];


void setup()
{
  Serial.begin(38400);

  rs485.begin(9600);

  Serial.println("RS485 ultrasonic sensor test");
}


void loop()
{
  // Remove old data
  while (rs485.available()) {
    rs485.read();
  }


  // Send Modbus request
  for (int i = 0; i < 8; i++) {
    rs485.write(request[i]);
  }


  // Wait for sensor response
  delay(200);


  // Read 7-byte Modbus response
  if (rs485.available() >= 7) {

    for (int i = 0; i < 7; i++) {
      response[i] = rs485.read();
    }


    // Response:
    //
    // 01 03 02 HIGH LOW CRC CRC
    //
    // Distance = HIGH + LOW, in millimetres

    uint16_t distance =
      ((uint16_t)response[3] << 8) |
       response[4];


    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" mm");
  }
  else {
    Serial.println("No response");
  }


  delay(1000);
}