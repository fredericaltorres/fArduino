using System;
using System.Collections.Generic;
using DynamicSugar;
using System.IO.Ports;
using System.Management;
using System.Text.RegularExpressions;
using System.Threading;

namespace fCrypt2026_Client
{
    /// <summary>
    /// Finds the Raspberry Pi (RP2040) board (USB vendor id VID_2E8A) on a serial port,
    /// sends the command "fCrypt2026_get" and prints the response.
    ///
    /// Exit codes:
    ///   0 = response received
    ///   1 = no device found
    ///   2 = communication error (port busy, timeout, ...)
    /// </summary>
    internal class Program
    {
        const string RP20240_VendorId     = "VID_2E8A";

        const string ESP32C3_VendorId = "VID_303A";
        const string Adafruit_ArduinoMetro_VendorId = "VID_0403";
        const string Arduino_VendorId = "VID_2341";

        public static bool RequireSerialPortSpecialConfiguration(string vendorId) => vendorId == RP20240_VendorId || vendorId == ESP32C3_VendorId;

        static Dictionary<string, string> VendorNames = new Dictionary<string, string>()
        {
            [RP20240_VendorId] = "Raspberry Pi (RP2040)",
            [ESP32C3_VendorId] = "ESP32 C3",
            [Adafruit_ArduinoMetro_VendorId] = "Adafruit Arduino Metro",
            [Arduino_VendorId] = "Arduino",
        };
        const string Command      = "fCrypt2026_get";
        const int    BaudRate     = 9600;
        const int    ReadTimeoutMs = 3000;

        static int Main(string[] args)
        {
            var devices = FindSerialDevices(RP20240_VendorId);
            if (devices.Count == 0)
            {
                devices = FindSerialDevices(ESP32C3_VendorId);
                if (devices.Count == 0)
                {
                    devices = FindSerialDevices(Adafruit_ArduinoMetro_VendorId);
                    if (devices.Count == 0)
                    {
                        devices = FindSerialDevices(Arduino_VendorId);
                    }
                }
            }

            if (devices.Count == 0)
            {
                Console.Error.WriteLine("No fCrypto2026 external MCU device found");
                return 1;
            }

            var device = devices[0];
            Console.WriteLine("Found {0}: {1} on {2}", VendorNames[device.VendorId], device.Name, device.Port);
            if (devices.Count > 1)
                Console.WriteLine("Note: {0} matching devices found, using the first one.", devices.Count);

            try
            {
                var response = SendCommand(device.Port, Command, RequireSerialPortSpecialConfiguration(device.VendorId));
                response = response.FromBase64X();
                Console.WriteLine("Sent     : {0}", Command);
                Console.WriteLine("Response : {0}", response);
                Console.ReadLine();

                return 0;
            }
            catch (TimeoutException)
            {
                Console.Error.WriteLine("No response from {0} within {1} ms.", device.Port, ReadTimeoutMs);
                return 2;
            }
            catch (UnauthorizedAccessException)
            {
                Console.Error.WriteLine("Cannot open {0}: the port is in use by another program (Serial Monitor?).", device.Port);
                return 2;
            }
            catch (Exception ex)
            {
                Console.Error.WriteLine("Error communicating with {0}: {1}", device.Port, ex.Message);
                return 2;
            }
        }

        /// <summary>
        /// Opens the port, sends the command terminated by a newline and returns the first line received.
        /// </summary>
        static string SendCommand(string portName, string command, bool isRP2040)
        {
            using (var port = new SerialPort(portName, BaudRate, Parity.None, 8, StopBits.One))
            {
                port.NewLine      = "\n";
                if (isRP2040)
                {
                    port.ReadTimeout = ReadTimeoutMs;
                    port.WriteTimeout = ReadTimeoutMs;
                    // The RP2040 USB CDC serial only transmits once the host asserts DTR.
                    port.DtrEnable = true;
                    port.RtsEnable = true;
                }

                port.Open();
                Thread.Sleep(200); // let the board notice the connection
                port.DiscardInBuffer();

                port.WriteLine(command);
                Thread.Sleep(12);

                // The sketch answers with Serial.println(), i.e. "...\r\n"
                return port.ReadLine().Trim();
            }
        }

        class SerialDevice
        {
            public string Name;
            public string Port;
            public string VendorId;
        }

        /// <summary>
        /// Lists present Plug and Play devices whose id contains the vendor id and that expose a COM port.
        /// </summary>
        static List<SerialDevice> FindSerialDevices(string vendorId)
        {
            var result = new List<SerialDevice>();
            var comPattern = new Regex(@"\((COM\d+)\)", RegexOptions.IgnoreCase);

            string query = "SELECT Name, PNPDeviceID FROM Win32_PnPEntity WHERE PNPDeviceID LIKE '%" + vendorId + "%'";
            using (var searcher = new ManagementObjectSearcher(query))
            using (var results = searcher.Get())
            {
                foreach (ManagementObject device in results)
                {
                    using (device)
                    {
                        string name = device["Name"] as string;
                        if (string.IsNullOrEmpty(name))
                            continue;

                        var match = comPattern.Match(name);
                        if (match.Success)
                            result.Add(new SerialDevice { Name = name, 
                                Port = match.Groups[1].Value.ToUpper(), VendorId = vendorId });
                    }
                }
            }
            return result;
        }
    }
}
