#include <SPI.h>

/*
----------------------------------------------------
MCP23S17 SPI Hall Sensor Matrix Scanner
MCU : ESP32
Sensors : 6 Hall switches
Matrix  : 2 Rows × 3 Columns
----------------------------------------------------
*/

#define MCP_CS 5   // Chip Select pin for MCP23S17


/*--------------------------------------------------
MCP23S17 SPI OPCODES
--------------------------------------------------*/

#define MCP_WRITE 0x40
#define MCP_READ  0x41


/*--------------------------------------------------
MCP23S17 REGISTER MAP
--------------------------------------------------*/

#define IODIRA 0x00   // Port A direction
#define IODIRB 0x01   // Port B direction

#define GPPUB  0x0D   // Pull-up enable register (Port B)

#define GPIOA  0x12   // Port A data register
#define GPIOB  0x13   // Port B data register


/*--------------------------------------------------
ROW DEFINITIONS (Outputs)
--------------------------------------------------*/

#define ROW1 (1 << 4)   // GPA4
#define ROW2 (1 << 5)   // GPA5


/*--------------------------------------------------
COLUMN DEFINITIONS (Inputs)
--------------------------------------------------*/

#define COL1 (1 << 4)   // GPB4
#define COL2 (1 << 5)   // GPB5
#define COL3 (1 << 6)   // GPB6


/*--------------------------------------------------
Write data to MCP23S17 register
--------------------------------------------------*/

void mcpWrite(uint8_t reg, uint8_t data)
{
  digitalWrite(MCP_CS, LOW);

  SPI.transfer(MCP_WRITE);   // Send write opcode
  SPI.transfer(reg);         // Register address
  SPI.transfer(data);        // Data byte

  digitalWrite(MCP_CS, HIGH);
}


/*--------------------------------------------------
Read data from MCP23S17 register
--------------------------------------------------*/

uint8_t mcpRead(uint8_t reg)
{
  digitalWrite(MCP_CS, LOW);

  SPI.transfer(MCP_READ);    // Send read opcode
  SPI.transfer(reg);         // Register address

  uint8_t val = SPI.transfer(0x00);  // Read byte

  digitalWrite(MCP_CS, HIGH);

  return val;
}


/*--------------------------------------------------
SYSTEM INITIALIZATION
--------------------------------------------------*/

void setup()
{
  Serial.begin(115200);
  delay(1000);

  pinMode(MCP_CS, OUTPUT);
  digitalWrite(MCP_CS, HIGH);

  /*
    SPI configuration
    SCK  = GPIO18
    MISO = GPIO19
    MOSI = GPIO23
  */

  SPI.begin(18, 19, 23, MCP_CS);
  SPI.beginTransaction(SPISettings(10000000, MSBFIRST, SPI_MODE0));

  Serial.println("MCP23S17 Hall Sensor Matrix Scanner");


  /*
    Configure PORT A

    GPA4 = OUTPUT (Row1)
    GPA5 = OUTPUT (Row2)
  */

  mcpWrite(IODIRA, 0b11001111);


  /*
    Configure PORT B

    GPB4 GPB5 GPB6 = INPUT
  */

  mcpWrite(IODIRB, 0b01110000);


  /*
    Enable INTERNAL pull-up resistors
    for column pins
  */

  mcpWrite(GPPUB, 0b01110000);


  /*
    Initialize rows to LOW
  */

  mcpWrite(GPIOA, 0x00);
}


/*--------------------------------------------------
MAIN LOOP
--------------------------------------------------*/

void loop()
{
  uint8_t colState;


  /*
    Scan ROW1 sensors
    (HAL1 HAL2 HAL3)
  */

  mcpWrite(GPIOA, ROW1);

  delayMicroseconds(50);

  colState = mcpRead(GPIOB);

  if (!(colState & COL1)) Serial.println("HAL1 detected");
  if (!(colState & COL2)) Serial.println("HAL2 detected");
  if (!(colState & COL3)) Serial.println("HAL3 detected");


  /*
    Scan ROW2 sensors
    (HAL4 HAL5 HAL6)
  */

  mcpWrite(GPIOA, ROW2);

  delayMicroseconds(50);

  colState = mcpRead(GPIOB);

  if (!(colState & COL1)) Serial.println("HAL4 detected");
  if (!(colState & COL2)) Serial.println("HAL5 detected");
  if (!(colState & COL3)) Serial.println("HAL6 detected");


  delay(200);
}