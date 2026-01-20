#include <ModbusRTU.h>

#define RXD2 16
#define TXD2 17
#define RTS  18   // RE + DE tied together

ModbusRTU mb;

uint16_t holdingReg = 123;  // test value

void setup() {
  Serial.begin(115200);

  // RS485 direction control
  pinMode(RTS, OUTPUT);
  digitalWrite(RTS, LOW); // receive mode

  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  mb.begin(&Serial2, RTS);
  mb.slave(1);  // Slave ID = 1

  // Add Holding Register
  mb.addHreg(0, holdingReg);

  Serial.println("Modbus RTU Slave Started");
}

void loop() {
  mb.task();

  // Update register value (optional test)
  static uint32_t last = 0;
  if (millis() - last > 2000) {
    last = millis();
    holdingReg++;
    mb.Hreg(0, holdingReg);
    Serial.print("Holding Register updated: ");
    Serial.println(holdingReg);
  }
}
