# Using the interface

![Simulation mode](interface-instrument.png)

## Layout

- **Title bar:** source, serial port, sample interval, one Connect / Disconnect button, and a menu with Simulation and About.
- **Readout:** T1, T2 and T1 − T2, with minimum, maximum and average. `--.-` means no valid reading. The caption shows the connection or replay state, and says so if the meter stops replying and the values are the last ones received.
- **Graph:** temperature against elapsed time. The T1, T2 and ΔT checkboxes show or hide traces and are colour-matched to them.
- **Session panel:** logging, export, opening earlier recordings, experiment notes, plot settings and the spike filter. In replay mode the recording is opened from the title bar. Drag the divider to resize it.
- **Bottom bar:** appears only for warnings and errors.

The serial port, sample interval, time range, spike filter and alarm settings are remembered between runs.

## Alarms

Press **Alarms** above the readings to set a high and a low limit for T1 and T2, in °C.

- A channel past its limit changes colour and says HIGH ALARM or LOW ALARM. It clears once the reading is 0.5 °C back inside.
- A channel with a limit also alarms (NO READING) if its reading is missing for 5 seconds, or if acquisition ends by itself.
- With **Play a sound** ticked, the sound repeats every 3 seconds until you press **Silence** or the alarm clears. A new alarm sounds again.
- Pressing Disconnect clears the alarms. Replay shows limit colours but makes no sound.

Alarms only work while the program is running and the computer is awake. Do not rely on them for safety protection.

## Graph controls

| Action | Mouse | Keyboard (graph focused) |
| --- | --- | --- |
| Zoom in time | Scroll | `+` / `−` |
| Pan | Drag | Left / Right |
| Fit all data | Reset view | Home |
| Read a sample | Hover | |

Choosing a time range button also leaves a zoomed or panned view.

## Logging and export

**Start logging** writes a CSV file while acquisition runs. A session name is optional: left blank, the file is named `Session` followed by the date and time. **Export session CSV…** is available after stopping and saves every sample still held in memory, with the data source and your notes as comment lines. Both formats can be reopened with **Open recording…**.

Starting a new session or closing the window asks first if the current data has not been exported.

## Simulation

The menu (☰) → Simulation turns it on. A banner stays visible, log files are prefixed `SIMULATION_`, and exports record that the data was simulated.

![Compact window](interface-compact.png)
