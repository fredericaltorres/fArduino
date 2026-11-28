update arduino file "fCrypt2026_Arduino.ino" to execute the following

- initialize the serial port to 9600 baud
- initialize gpio LED_BUILTIN as output
- In the loop function, blink the LED_BUILTIN on and off every 100 milli-second
- In the loop function, wait for characters coming from the serial port, if characters are ready read the string
  if the string is "fCrypt2026_get" then send to the serial port the string "661DCC94CCEF"
  

if the command received is not "fCrypt2026_get" send "Unknown command"

Create a C# application using .NET Framework 4.8 which using the serial port
will for vendor id "VID_2E8A", name "Raspberry Pi (RP2040)"
connect to it using the serial port and send the command "fCrypt2026_get" and read from
the serial port the response.