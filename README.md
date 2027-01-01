# TMD-56 Temperature Logger

Logs both channels of an Amprobe TMD-56 thermometer, with a live graph, alarms, CSV recording, replay and a simulator. Not an official Amprobe product.

![Main window](docs/interface-instrument.png)

## Download

Get the latest version from [Releases](https://github.com/RoelofduToit/TMD56Monitor/releases/latest).

| System | File |
| --- | --- |
| Windows 10/11 installer | `TMD56Monitor-Setup-x64.exe` |
| Windows portable | `TMD56Monitor-Windows-x64.zip` (unzip, run `tmd56-monitor.exe`) |
| Linux | `TMD56Monitor-x86_64.AppImage` (`chmod +x`, then run) |
| Debian/Ubuntu | `.deb` package |

The Windows files are not code signed, so Windows may show a warning. Choose **More info**, then **Run anyway**.

Recordings are saved in `%LOCALAPPDATA%\TMD56Monitor\logs` on Windows and `~/.local/share/TMD56Monitor/logs` on Linux.

## Connect the meter

1. Set the meter to °C.
2. Hold **Power** and **T1−T2** while switching on, until the display shows channel 0.
3. Choose the port in the app and press **Connect**.

Reading from the meter is experimental and has not been checked on every TMD-56. On Linux, add your user to the `dialout` group if the port will not open.

No meter? Turn on simulation from the menu (☰).

More on the controls: [docs/INTERFACE.md](docs/INTERFACE.md).

## Build

C11, CMake, GTK 4, Cairo and libserialport. On Windows, use an MSYS2 UCRT64 shell with the packages listed in [release.yml](.github/workflows/release.yml), and add `-G Ninja`.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Pushing a `v*` tag builds and publishes a release.

## License

MIT. See [LICENSE](LICENSE) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
