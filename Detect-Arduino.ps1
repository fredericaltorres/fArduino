<#
.SYNOPSIS
    Detects Arduino (and Arduino-compatible) boards connected to this computer.

.DESCRIPTION
    Scans present Plug and Play devices for USB vendor IDs used by Arduino boards
    and the USB-serial chips common on compatible boards (FTDI, CH340, CP210x, ...).
    Reports each board's COM port, and warns about boards whose driver is missing.

    Exit codes:
      0 = at least one board found with a usable COM port
      1 = no board found
      2 = a board was found, but its driver is not working (no usable COM port)

.EXAMPLE
    .\Detect-Arduino.ps1
.EXAMPLE
    .\Detect-Arduino.ps1 -Quiet; if ($LASTEXITCODE -eq 0) { "Arduino ready" }
#>
[CmdletBinding()]
param(
    # Only set the exit code; print nothing.
    [switch]$Quiet
)

# USB vendor IDs -> description. "Official" vendors are definitely Arduino-family;
# the others are generic USB-serial chips used on many Arduino clones.
$KnownVendors = @{
    '2341' = @{ Name = 'Arduino';                 Official = $true  }
    '2A03' = @{ Name = 'Arduino (arduino.org)';   Official = $true  }
    '239A' = @{ Name = 'Adafruit';                Official = $true  }
    '1B4F' = @{ Name = 'SparkFun';                Official = $true  }
    '1A86' = @{ Name = 'WCH CH340/CH341';         Official = $false }
    '10C4' = @{ Name = 'Silicon Labs CP210x';     Official = $false }
    '0403' = @{ Name = 'FTDI';                    Official = $false }
    '303A' = @{ Name = 'Espressif (ESP32)';       Official = $false }
    '2E8A' = @{ Name = 'Raspberry Pi (RP2040)';   Official = $false }
    '16C0' = @{ Name = 'PJRC (Teensy)';           Official = $false }
}

function Write-Info([string]$Text, [string]$Color = 'Gray') {
    if (-not $Quiet) { Write-Host $Text -ForegroundColor $Color }
}

# Matches both "USB\VID_0403&PID_6015\..." and "FTDIBUS\VID_0403+PID_6015+...".
$idPattern = 'VID_([0-9A-F]{4})[&+]PID_([0-9A-F]{4})'

$matched = foreach ($dev in Get-PnpDevice -PresentOnly -ErrorAction SilentlyContinue) {
    if ($dev.InstanceId -notmatch $idPattern) { continue }
    $vid = $Matches[1].ToUpper()
    $pid_ = $Matches[2].ToUpper()
    if (-not $KnownVendors.ContainsKey($vid)) { continue }

    $port = $null
    if ($dev.FriendlyName -match '\((COM\d+)\)') { $port = $Matches[1] }

    [pscustomobject]@{
        Name       = $dev.FriendlyName
        Port       = $port
        Status     = $dev.Status
        Problem    = $dev.Problem
        Class      = $dev.Class
        VID        = $vid
        PID        = $pid_
        Vendor     = $KnownVendors[$vid].Name
        Official   = $KnownVendors[$vid].Official
        InstanceId = $dev.InstanceId
    }
}

$ready    = @($matched | Where-Object { $_.Class -eq 'Ports' -and $_.Status -eq 'OK' -and $_.Port })
$problems = @($matched | Where-Object { $_.Status -ne 'OK' })

if ($ready.Count -gt 0) {
    Write-Info "Arduino-compatible board(s) detected:" 'Green'
    foreach ($b in $ready) {
        $kind = if ($b.Official) { 'Arduino-family vendor' } else { 'USB-serial chip, likely a clone' }
        Write-Info ("  {0}  {1}  [{2}, VID {3} PID {4}, {5}]" -f $b.Port, $b.Name, $b.Vendor, $b.VID, $b.PID, $kind) 'White'
    }
}

if ($problems.Count -gt 0) {
    Write-Info "Device(s) found with a driver problem:" 'Yellow'
    foreach ($p in $problems) {
        Write-Info ("  {0}  [{1}, VID {2} PID {3}]  {4}" -f $p.Name, $p.Vendor, $p.VID, $p.PID, $p.Problem) 'Yellow'
    }
    if ($ready.Count -eq 0) {
        Write-Info "  Windows may still be installing the driver: wait a few seconds and run again," 'Yellow'
        Write-Info "  or install the driver for the board's USB chip (e.g. FTDI VCP, CH340, CP210x)." 'Yellow'
    }
}

if ($ready.Count -gt 0) { exit 0 }
if ($problems.Count -gt 0) { exit 2 }

Write-Info "No Arduino detected. Check the USB cable (it must carry data, not just power) and the port." 'Red'
exit 1
