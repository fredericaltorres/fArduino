/*
  fCrypt2026_Arduino

  - Blinks LED_BUILTIN (toggles every 100 ms)
  - Listens on the serial port (9600 baud). When the command
    "fCrypt2026_get" is received, replies with the encoded payload.
    Any other command except "test" gets the reply "yes".

  Commands may be terminated by '\n' and/or '\r'. If no line ending is
  sent, the command is processed once no new character has arrived for
  SERIAL_IDLE_TIMEOUT_MS milliseconds.
*/

const unsigned long BLINK_INTERVAL_MS      = 500;
const unsigned long SERIAL_IDLE_TIMEOUT_MS = 50;
const size_t        MAX_COMMAND_LENGTH     = 64;

const char* COMMAND_GET  = "fCrypt2026_get";
const char* RESPONSE_GET = "";
const char* COMMAND_TEST = "test";
const char* RESPONSE_YES = "yes";
const char* RESPONSE_UNKNOWN = "Unknown command";

unsigned long lastBlinkMs    = 0;
bool          ledState       = false;

String        commandBuffer  = "";
unsigned long lastSerialRxMs = 0;

void setup()
{
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  commandBuffer.reserve(MAX_COMMAND_LENGTH);
}

void processCommand(String command)
{
  command.trim();
  if (command.length() == 0)
    return;

  if (command == COMMAND_GET)
  {
    Serial.println(RESPONSE_GET);
    Serial.flush();
  }
  else if (command == COMMAND_TEST)
  {
    Serial.println(RESPONSE_YES);
  }
  else
  {
    Serial.println(RESPONSE_UNKNOWN);
  }
}

void updateBlink()
{
  unsigned long now = millis();
  if (now - lastBlinkMs >= BLINK_INTERVAL_MS)
  {
    lastBlinkMs = now;
    ledState = !ledState;
    digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
  }
}

void updateSerial()
{
  // Read all available characters without blocking
  while (Serial.available() > 0)
  {
    char c = (char)Serial.read();
    lastSerialRxMs = millis();

    if (c == '\n' || c == '\r')
    {
      processCommand(commandBuffer);
      commandBuffer = "";
    }
    else if (commandBuffer.length() < MAX_COMMAND_LENGTH)
    {
      commandBuffer += c;
    }
  }

  // // No line ending received: process the command after an idle period
  // if (commandBuffer.length() > 0 && (millis() - lastSerialRxMs >= SERIAL_IDLE_TIMEOUT_MS))
  // {
  //   processCommand(commandBuffer);
  //   commandBuffer = "";
  // }
}

void loop()
{
  updateBlink();
  updateSerial();
}
