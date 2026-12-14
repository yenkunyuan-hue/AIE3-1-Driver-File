# AIE3-1 Driver File

ROS 2 workspace for an underwater data-collection rig. It records time-matched samples from an optical camera, a forward-looking sonar and a set of environmental sensors, while stepping an underwater light through fixed brightness levels and moving a linear actuator between positions.

Each sample contains one camera frame, one sonar point cloud (raw and rendered) and the latest environmental readings, so the dataset can be used for camera–sonar fusion under known turbidity and light conditions.

## Example output

Two complete, consecutive samples recorded by this rig are provided in [`example_output/0046/`](example_output/0046/) and [`example_output/0047/`](example_output/0047/) (~10 s apart across a light step from 11.92 lux to 14.21 lux). Running this workspace on the rig produces output with the same folder layout and file contents: one optical `.png`, one raw sonar `.npz` point cloud (`N × 4`), one rendered sonar `.png`, and one environmental `.json`.

**Environmental sensor JSON excerpt ([`example_output/0046/env_0046.json`](example_output/0046/env_0046.json)):**

> Note: The environmental sensor message fields and output format come directly from Christian Mai's [`AAU-Underwater-Robot-Lab/env_sensor`](https://github.com/AAU-Underwater-Robot-Lab/env_sensor) repository. We use those ROS 2 messages directly without modification—the `reader` node simply serializes each received message into JSON together with its relative timestamp.

```json
{
  "lux": [
    459.662,
    { "header": { "frame_id": "veml7700", "..." : "..." }, "illuminance": 11.9232, "variance": NaN }
  ],
  "spectral": [
    459.671,
    { "header": { "frame_id": "as7341", "..." : "..." }, "channel_name": ["F1_415", "...", "CLEAR", "NIR"], "raw": [26, 38, 54, "..."] }
  ],
  "turbidity":    [459.929, { "header": { "frame_id": "aanderaa_turbidity_link" }, "ntu": 0.07 }],
  "temperature":  [459.931, { "header": { "frame_id": "aanderaa_turbidity_link" }, "temperature": 19.114 }],
  "conductivity": [458.576, { "header": { "frame_id": "aanderaa_conductivity_link" }, "conductivity": 0.4184, "salinity": 0.2292 }],
  "sound_speed":  [458.577, { "header": { "frame_id": "aanderaa_conductivity_link" }, "sound_speed": 1479.609 }]
}
```

**Paired optical and sonar frames (`0046` & `0047`):**

<table>
  <thead>
    <tr>
      <th>Optical Camera (Left)</th>
      <th>Sonar Fan Preview (Right)</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td align="center">
        <img src="example_output/0046/optical_0046_459.6143567562103.png" height="260" alt="Optical 0046" /><br />
        <sub><code>0046</code> — <a href="example_output/0046/optical_0046_459.6143567562103.png">optical</a> · 11.92 lux</sub>
      </td>
      <td align="center">
        <img src="example_output/0046/sonar_0046_459.98916721343994.png" height="260" alt="Sonar 0046" /><br />
        <sub><code>0046</code> — <a href="example_output/0046/sonar_0046_459.98916721343994.png">sonar png</a> · <a href="example_output/0046/sonar_0046_459.98916721343994.npz">sonar npz</a></sub>
      </td>
    </tr>
    <tr>
      <td align="center">
        <img src="example_output/0047/optical_0047_469.61236786842346.png" height="260" alt="Optical 0047" /><br />
        <sub><code>0047</code> — <a href="example_output/0047/optical_0047_469.61236786842346.png">optical</a> · 14.21 lux</sub>
      </td>
      <td align="center">
        <img src="example_output/0047/sonar_0047_469.99103260040283.png" height="260" alt="Sonar 0047" /><br />
        <sub><code>0047</code> — <a href="example_output/0047/sonar_0047_469.99103260040283.png">sonar png</a> · <a href="example_output/0047/sonar_0047_469.99103260040283.npz">sonar npz</a></sub>
      </td>
    </tr>
  </tbody>
</table>

## Code sources

Only the `src/rig` package is written for this project. Everything under `src/external/` is third-party code, copied into this repository unchanged in purpose so that the workspace builds in one step. All credit for those packages goes to their original authors, and each keeps its own licence.

| Folder | Source | Authors / maintainers | Licence |
|---|---|---|---|
| `external/oculus_sonar_driver` | [AAU-Underwater-Robot-Lab/oculus_sonar_driver](https://github.com/AAU-Underwater-Robot-Lab/oculus_sonar_driver), a fork of the APL Ocean Engineering driver | Aaron Marburg (APL-UW), Christian Mai (AAU) | BSD |
| `external/liboculus` | [AAU-Underwater-Robot-Lab/liboculus](https://github.com/AAU-Underwater-Robot-Lab/liboculus), a fork of [apl-ocean-engineering/liboculus](https://github.com/apl-ocean-engineering/liboculus) | Aaron Marburg (APL-UW) | BSD |
| `external/marine_msgs` | [apl-ocean-engineering/marine_msgs](https://github.com/apl-ocean-engineering/marine_msgs), `ros2` branch | Laura Lindzey, Roland Arsenault and others | BSD-3-Clause |
| `external/sonar_image_proc` | Christian Mai (AAU Underwater Robot Lab, internal); a ROS 2 port of [apl-ocean-engineering/sonar_image_proc](https://github.com/apl-ocean-engineering/sonar_image_proc) | Christian Mai (AAU); original by APL-UW | LGPL-3 |
| `external/env_sensor` | [AAU-Underwater-Robot-Lab/env_sensor](https://github.com/AAU-Underwater-Robot-Lab/env_sensor) | Christian Mai (AAU) | MIT for the AS7341 and VEML7700 packages; not declared for the others |
| `external/blueros2_oceantool_camera` | AAU Underwater Robot Lab (internal) | AAU Underwater Robot Lab | not declared |

Inside `src/rig`, two files are also derived from third-party code: `rig/sonar_pointcloud.py` and `rig/sonar_msg_metadata.py` are adapted from the point-cloud script in `sonar_image_proc` (LGPL-3).

## Hardware

| Part | Device | Connection |
|---|---|---|
| Computer | Jetson Nano, ROS 2 Rolling in Docker | – |
| Sonar | Blueprint Oculus M3000d | Ethernet, auto-detected |
| Camera | Hikvision IP camera (RTSP, H.264) | Ethernet, `192.168.200.65` |
| Light | Blue Robotics Lumen | Arduino D9, servo PWM 1100–1900 µs |
| Actuator | LINAK LA36 | two relays on Arduino D3 (extend) and D4 (retract), active LOW |
| Controller | Arduino UNO | USB serial, 9600 baud, `/dev/arduino` |
| Environmental sensors | VEML7700, AS7341, Aanderaa turbidity and conductivity | separate Radxa board running its own ROS 2 drivers on the same network |

## Repository layout

```
example_output/                   two real sample folders recorded by this rig (0046, 0047)
src/
├── rig/                          this project's package
│   ├── rig/
│   │   ├── data_collector.py     node "reader": gates, buffers and saves samples
│   │   ├── arudino.py            node "arduino": ROS topics <-> Arduino serial
│   │   ├── sonar_pointcloud.py   node "sonar_cloud": sonar image -> PointCloud2
│   │   └── sonar_msg_metadata.py helper for sonar_pointcloud.py
│   ├── arduino_code/main.ino     Arduino sketch (light + actuator)
│   ├── config/*.yaml             one parameter file per node
│   └── launch/launch.xml         starts everything
└── external/                     third-party packages, vendored
    ├── oculus_sonar_driver/      Oculus ROS 2 driver (apl-ocean-engineering)
    ├── liboculus/                Oculus protocol library (apl-ocean-engineering)
    ├── marine_msgs/              marine_acoustic_msgs, marine_sensor_msgs
    ├── sonar_image_proc/         origin of the point-cloud conversion
    ├── blueros2_oceantool_camera/ RTSP camera node
    └── env_sensor/               message packages for the environmental sensors
```

In `env_sensor`, only the message packages are built on the Jetson (`as7341_msgs`, `aanderaa_smart_sensor`, `marine_environment_msgs`). The driver packages `as7341_ros2` and `veml7700_ros2` carry a `COLCON_IGNORE` because the drivers run on the Radxa.

## Nodes and topics

`ros2 launch rig launch.xml` starts five nodes:

| Node | Package / executable | Publishes | Subscribes |
|---|---|---|---|
| `oculus_driver` | `oculus_sonar_driver` | `sonar_image` (`marine_acoustic_msgs/ProjectedSonarImage`) | – |
| `sonar_cloud` | `rig` / `sonar_cloud` | `sonar_cloud` (`sensor_msgs/PointCloud2`, x y z intensity) | `sonar_image` |
| `camera_node` | `blueros2_oceantool_camera` | `oceantool/image_raw` (`sensor_msgs/Image`) | – |
| `arduino` | `rig` / `arduino` | `motor/stop`, `light/stop` (`std_msgs/Int8`) | `motor/start` (`Int8`), `light/start` (`Float32`, 0–1) |
| `reader` | `rig` / `reader` | `motor/start`, `light/start` | `motor/stop`, `light/stop`, `sonar_cloud`, `oceantool/image_raw`, environmental topics |

Environmental topics read by `reader` (published by the Radxa):

| Key in JSON | Topic | Type |
|---|---|---|
| `lux` | `/veml7700/illuminance` | `sensor_msgs/Illuminance` |
| `spectral` | `/as7341/spectral` | `as7341_msgs/SpectralReading` |
| `turbidity` | `/aanderaa/turbidity/turbidity` | `aanderaa_smart_sensor/Turbidity` |
| `temperature` | `/aanderaa/turbidity/temperature` | `sensor_msgs/Temperature` |
| `conductivity` | `/aanderaa/conductivity/conductivity` | `aanderaa_smart_sensor/Conductivity` |
| `sound_speed` | `/aanderaa/conductivity/sound_speed` | `aanderaa_smart_sensor/SoundSpeed` |

## How collection works

`reader` only buffers data while the rig is at rest. Two flags, `motor_status` and `light_status`, form a gate: both must be true before camera, sonar and environmental messages are kept. Each flag becomes true when the Arduino reports that the action has finished (`motor/stop`, `light/stop`), and is cleared when `reader` sends the next command.

Every 10 seconds `reader` runs `store()`:

1. If the gate is closed, it logs `motor/light is working` and waits for the next tick.
2. Otherwise it saves the newest camera frame, the newest sonar cloud and the newest reading of each environmental topic, then clears the buffers.
3. It moves to the next light level and closes the light gate.
4. After the last light level it goes back to the first level, waits 0.5 s, sends one actuator step and closes both gates.

With the default five light levels, each actuator position yields five samples. The Arduino sketch extends for five steps and then retracts for five steps (3 s of travel per step).

## Output format

Samples are written to the `path` parameter (default `/home/yen/dataset`), one numbered folder per sample:

```
dataset/
└── 0001/
    ├── optical_0001_<t_cam>.png    camera frame (BGR)
    ├── sonar_0001_<t_son>.npz      point cloud, N x 4 array: x, y, z, intensity
    ├── sonar_0001_<t_son>.png      fan-shaped rendering of the cloud (inferno colour map)
    └── env_0001.json               latest reading per environmental topic, or null
```

`<t_cam>` and `<t_son>` are seconds since the `reader` node started. Each JSON entry is a pair of that same relative time and the unmodified ROS 2 message defined by Christian Mai's [`AAU-Underwater-Robot-Lab/env_sensor`](https://github.com/AAU-Underwater-Robot-Lab/env_sensor) package, serialized directly to JSON without altering any message fields. See [Example output](#example-output) at the top of this README for two complete sample folders (`0046` and `0047`) recorded by the rig.

## Serial protocol

9600 baud, newline-terminated ASCII.

| Direction | Message | Meaning |
|---|---|---|
| Jetson → Arduino | `L<us>L` | set light PWM, `us = 1100 + 800 × level` |
| Jetson → Arduino | `M1M` | move the actuator one step |
| Jetson → Arduino | `R` | acknowledge a report |
| Arduino → Jetson | `LF` | light set |
| Arduino → Jetson | `MF` | actuator step finished |

The Arduino repeats `LF` or `MF` every 200 ms until it receives `R`. While it waits it discards any other incoming bytes, so two commands must not be sent back to back; this is why `reader` sleeps 0.5 s between the light and motor commands. At power-up the sketch sends `MF`, then switches the light off and sends `LF`.

## Setup

### Build

```bash
cd ~/rig_ws
colcon build --symlink-install
source install/setup.bash
```

With `--symlink-install`, edits to Python files and YAML files take effect on the next launch without rebuilding. To rebuild only this project's package:

```bash
colcon build --symlink-install --packages-select rig
```

### Arduino

Open `src/rig/arduino_code/main.ino` in the Arduino IDE and upload it to the UNO. It needs the built-in `Servo` library. Stop the launch before uploading, because both use the same serial port.

The config expects the board at `/dev/arduino`. Create that name on the Jetson host with a udev rule matching your board's IDs (find them with `udevadm info -a -n /dev/ttyACM0`):

```
# /etc/udev/rules.d/99-arduino.rules
SUBSYSTEM=="tty", ATTRS{idVendor}=="2341", ATTRS{idProduct}=="0043", ATTRS{serial}=="<your serial>", SYMLINK+="arduino", MODE="0666"
```

### Network

The Jetson needs an address in each device's subnet on the same Ethernet interface: the camera's (`192.168.200.x`), the sonar's, and the Radxa's. The sonar is found automatically (`ip_address: "auto"`).

### Run

```bash
ros2 launch rig launch.xml
```

Check that it is working:

```bash
ros2 node list                       # oculus_driver, sonar_cloud, camera_node, arduino, reader
ros2 topic hz /sonar_cloud
ros2 topic hz /oceantool/image_raw
```

The log should show `motor done` and `light done` from `arduino`, after which `reader` stops printing `motor/light is working` and folders appear in the dataset path.

## Configuration

| File | Node | Main parameters |
|---|---|---|
| `reader_params.yaml` | `reader` | `path` (output folder), `light_levels` (list of 0–1 values) |
| `arduino_params.yaml` | `arduino` | `serial`, `baud_rate` |
| `camera_params.yaml` | `camera_node` | `rtsp_url`, `camera_topic`, `frame`, `fps` |
| `oculus_params.yaml` | `oculus_driver` | `range` (m), `gain`, `gamma`, `ping_rate`, `freq_mode` (1 low, 2 high), `num_beams`, `data_size` |
| `point_cloud_params.yaml` | `sonar_cloud` | `threshold`, `cmin`, `elev_steps`, `min_elev_deg`, `max_elev_deg`, `use_intensity` |

The first key of each YAML file must match the node name given in `launch.xml`.
