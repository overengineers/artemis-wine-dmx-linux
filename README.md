# artemis-wine-dmx-linux

A drop-in `ftd2xx.dll` shim that lets the Windows game **Artemis** (tested with
2.8) drive DMX lighting hardware (Entec Open DMX, FTDI FT232R) when running
under **Wine on Linux**, without any Windows FTDI driver.

## Build

```sh
sudo apt install gcc-mingw-w64   # once, on Linux Mint
./build.sh                        # produces ftd2xx.dll (32-bit)
```

`build.sh` contents:

```sh
#!/bin/sh
set -e
i686-w64-mingw32-gcc -shared -O2 -Wl,--enable-stdcall-fixup \
    -o ftd2xx.dll ftd2xx_stub.c ftd2xx_w32.c ftd2xx.def
echo "built ftd2xx.dll"
```

## Installation

In the game directory:

```sh
mv ftd2xx.dll ftd2xx.dll.original   	# keep the original
cp {path to built dll}/ftd2xx.dll .	# place the shim next to Artemis.exe
```

Map a COM port to the DMX interface in the Wine prefix:
My OpenDMX was mapped to /dev/ttyUSB0 - this may differ on your system.

```sh
ls -l /dev/ttyUSB0                   # Entec Open DMX (FTDI FT232R)
ln -sf /dev/ttyUSB0 ~/.wine/dosdevices/com1
wine reg add 'HKLM\Software\Wine\Ports' /v COM1 /d /dev/ttyUSB0 /f
```

Run the game:

```sh
wine Artemis.exe
```


## The problem in Detail, for those interested

The game ships a native `ftd2xx.dll` that talks to the Windows kernel driver
`FTDIBUS.sys`. Under Wine that driver does not exist, so DMX output silently
fails. Wine has no builtin `ftd2xx.dll`, so we provide our own.

Reverse engineering findings (from import-table analysis and a logging stub):

- The game imports `FTD2XX.dll` **by ordinal only**: 28, 42, 45, 47, 49, 51,
  54, 55, 57. The original DLL's export base is **1**, i.e.
  28=`FT_ListDevices`, 42=`FT_W32_CreateFile`, 45=`FT_W32_WriteFile`,
  47=`FT_W32_ClearCommBreak`, 49=`FT_W32_EscapeCommFunction`,
  51=`FT_W32_GetCommState`, 54=`FT_W32_PurgeComm`, 55=`FT_W32_SetCommMask`,
  57=`FT_W32_SetCommState`.
- The game opens the device with `FT_W32_CreateFile("Open DMX")` (an FTDI
  device description, not a COM port), configures it via
  `FT_W32_SetCommState` (250000 baud, 8N2), sends the DMX break via
  `FT_W32_ClearCommBreak`, and writes frames with `FT_W32_WriteFile`.

## The shim

`ftd2xx.dll` is built from two sources plus a `.def` that reproduces the
original ordinal table:

- `ftd2xx_stub.c` – D2XX-side functions, logging no-ops.
- `ftd2xx_w32.c` – `FT_W32_*` functions forwarded to the real kernel32 serial
  API, so under Wine they operate on a real `/dev/ttyUSBx` node.
  `FT_W32_CreateFile` ignores the FTDI description string and opens
  `\\.\COM1` instead.
- `ftd2xx.def` – exports with the original ordinals (base 1). Do not add
  `__declspec(dllexport)`; with a `.def` present, dllexport makes the linker
  auto-assign ordinals and breaks the mapping.

All output-pointer writes are guarded with `IsBadWritePtr` — the game passes
bogus pointers when no device is present, and the original DLL simply returns
an error there instead of crashing.

Every call is logged to `ftdi_trace.log` next to the game.



## Multiple instances

A global named mutex (`Global\ArtemisDMX`) in `FT_W32_CreateFile` implements
first-come-first-served DMX access: the first game instance gets the device,
later instances receive `INVALID_HANDLE_VALUE` and run without DMX output, so
frames from two instances never interleave on the wire.

## License

See LICENSE. The game binary and its original `ftd2xx.dll` are not included.
