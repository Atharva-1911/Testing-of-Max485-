START

DEFINE RS485 RX pin
DEFINE RS485 TX pin
DEFINE RS485 DE/RE control pin

CREATE Modbus object

INITIALIZE holding register variable

FUNCTION setup:
    BEGIN serial communication for debugging
    SET DE/RE pin as OUTPUT
    SET DE/RE pin LOW (receive mode)

    BEGIN RS485 serial communication with baud rate
    INITIALIZE Modbus with RS485 serial and DE/RE pin
    SET Modbus slave ID
    ADD holding register to Modbus memory
END FUNCTION

FUNCTION loop:
    PROCESS Modbus requests continuously
END FUNCTION

END
