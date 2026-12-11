# Smart Home Automation with ESP32, MQTT and Node-RED

Build a low-voltage smart-home demonstrator: an ESP32 receives MQTT commands, switches a relay module and publishes its state.

**Difficulty:** Beginner–Intermediate · **Estimated build time:** 3–5 hours

> **Safety first:** This classroom build is designed for a low-voltage DC lamp/load. Do not connect household mains wiring on a student breadboard. Mains switching must be designed, enclosed, fused and inspected by a qualified electrician using a correctly rated certified module.

## 1. What you will learn
- Configure an ESP32 Wi-Fi connection and MQTT client.
- Publish and subscribe to MQTT topics.
- Drive a relay module using a safe GPIO output.
- Build a simple Node-RED dashboard and understand retained state.
- Simulate MQTT messages without physical hardware.

## 2. Prerequisites
- Basic C/C++ and Python; basic digital I/O knowledge.
- Arduino IDE 2.x or PlatformIO; Python 3.10+.
- Wi-Fi network, MQTT broker (local Mosquitto recommended), Node-RED.
- Git and a GitHub account for version control.

## 3. Parts required

| Component | Qty | Purpose | Approx. cost (INR) | Where to buy |
|---|---:|---|---:|---|
| ESP32 DevKit V1 (classic ESP32-WROOM-32) | 1 | Wi-Fi controller | ₹450–700 | [Add local supplier link] |
| 1-channel 3.3 V-compatible opto-isolated relay module | 1 | Low-voltage load switching | ₹100–250 | [Add local supplier link] |
| 5 V DC lamp/load and suitable supply | 1 | Demonstration load | ₹100–250 | [Add local supplier link] |
| USB data cable | 1 | Programming/power | ₹100–200 | [Add local supplier link] |
| Breadboard and jumper wires | 1 set | Prototyping | ₹150–250 | [Add local supplier link] |

Costs are indicative Indian retail estimates and vary by supplier. Check the relay input logic and coil supply requirements before purchase.

## 4. Introduction and theory

The ESP32 connects to Wi-Fi and an MQTT broker. MQTT is a lightweight publish/subscribe messaging protocol: a publisher sends a message to a topic, and subscribers receive messages for topics to which they subscribe. Node-RED provides a visual dashboard and sends `ON` or `OFF` commands.

```mermaid
flowchart LR
  UI[Node-RED dashboard] -->|home/lab/light/set| Broker[(MQTT broker)]
  Broker --> ESP[ESP32]
  ESP --> Relay[Relay module]
  Relay --> Load[5 V DC load]
  ESP -->|home/lab/light/state| Broker
  Broker --> UI
```

**Figure 1.** System concept: Node-RED, MQTT broker, ESP32 and a low-voltage relay load.

## 5. Circuit diagram and wiring

The repository includes a reproducible connection drawing source in `docs/diagrams/src/wiring.py`. It is a labelled schematic-style teaching sketch, not a Fritzing breadboard rendering. Real Fritzing part assets are not bundled; do not interpret the sketch as a physical PCB layout.

| Relay/module pin | ESP32 / supply connection |
|---|---|
| IN | GPIO 26 |
| GND (logic side) | ESP32 GND (only if required by module design) |
| VCC (logic) | 3V3 only if module explicitly supports 3.3 V logic; otherwise use its specified logic supply |
| Relay coil supply | External supply per module specification; do not power an unsuitable coil from ESP32 3V3 |
| Load contacts | Switch a low-voltage DC load using correctly rated supply and wiring |

**GPIO choice:** GPIO26 is a general-purpose output on the classic ESP32-WROOM-32 and is not a boot-strapping pin. Board variants differ; verify the exact board pinout. No ADC is used. Avoid GPIOs 0, 2, 5, 12 and 15 for this beginner relay output because they are strapping pins on common ESP32 variants. Never assume every ESP32-family board has identical pin mapping.

**Safety:** Use a relay module with documented 3.3 V-compatible input. Keep relay contacts physically separated from ESP32 logic. Do not place mains on a breadboard. For isolated modules, follow the manufacturer's isolation and supply instructions; do not add a logic common-ground connection if it defeats the isolation design.

```mermaid
flowchart LR
  subgraph Left[ESP32 DevKit]
    G[GPIO26]
    V[Module logic supply]
    Z[GND]
  end
  subgraph Right[Relay module]
    IN[IN]
    RV[VCC]
    RG[GND]
    C[COM / NO]
  end
  G -->|signal| IN
  V -->|red: specified VCC| RV
  Z -->|black: only if required| RG
  C --> LOAD[5 V DC load circuit]
```

**Figure 2.** Functional wiring sketch; confirm the relay module's exact pin labels and supply requirements.

## 6. Software setup

### Arduino IDE
1. Install Arduino IDE 2.x from [arduino.cc](https://www.arduino.cc/en/software/).
2. Add Espressif's ESP32 board package using the official Arduino-ESP32 installation guide: [docs.espressif.com](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html).
3. Select the exact ESP32 Dev Module matching your board.
4. Install **PubSubClient 2.8.0** from Library Manager.
5. Open `firmware/smart_home_mqtt.ino`, edit Wi-Fi and broker settings, select the correct COM port and upload.

Versions are pinned in `firmware/platformio.ini` for reproducibility. They have not been tested against every board revision in this package; verify compile/upload on your hardware before teaching.

### Broker and Node-RED
- Install Mosquitto using the official [Mosquitto download page](https://mosquitto.org/download/).
- Install Node-RED using its [official Windows guide](https://nodered.org/docs/getting-started/windows).
- Install the Node-RED dashboard package (`node-red-dashboard`) from the Palette Manager, then import `software/node_red_flow.json` in Node-RED (Menu → Import). The supplied flow uses the classic dashboard nodes.
- Set the MQTT broker host in the flow to the broker reachable from your ESP32. Do not use `localhost` on the ESP32; use the broker computer's LAN IP.

## 7. Step-by-step build procedure

1. **Goal: identify the board.** Read the ESP32 module marking and compare it with the board pinout. **Action:** confirm GPIO26 exists. **Expected result:** board model and pin are recorded. **Check yourself:** is your board a classic ESP32-WROOM-32 or another ESP32 family?
2. **Goal: prepare MQTT.** Start Mosquitto and test a subscriber. **Action:** run `mosquitto_sub -h <broker-ip> -t 'home/lab/#' -v`. **Expected result:** terminal waits for messages. **Check yourself:** can a second terminal publish a test message?
3. **Goal: wire safely.** Connect GPIO26 to relay IN and connect the specified module supply. **Expected result:** no loose wires or exposed mains. **Check yourself:** does the relay datasheet permit 3.3 V logic?
4. **Goal: configure firmware.** Edit `WIFI_SSID`, `WIFI_PASSWORD`, and `MQTT_HOST`. **Expected result:** configuration matches your LAN. **Check yourself:** is the broker address reachable from the ESP32 network?
5. **Goal: upload.** Compile and upload the sketch. **Expected result:** Serial Monitor reports Wi-Fi and MQTT connection. **Check yourself:** does the serial output show a valid IP address?
6. **Goal: command the relay.** Publish `ON` and `OFF` to `home/lab/light/set`. **Expected result:** relay state changes and state topic is published. **Check yourself:** does the reported state match the physical output?
7. **Goal: operate the dashboard.** Import the Node-RED flow and deploy. **Expected result:** dashboard switch sends MQTT commands and state text updates. **Check yourself:** does the dashboard recover after an ESP32 restart?

## 8. Full code

See [`firmware/smart_home_mqtt.ino`](firmware/smart_home_mqtt.ino). Replace credentials and broker address before upload. The relay is configured active-low by default; change `RELAY_ACTIVE_LOW` if your module uses active-high logic.

### How the code works
- `connectWiFi()` joins the selected wireless network.
- `connectMqtt()` connects to the broker and subscribes to the command topic.
- `mqttCallback()` accepts only `ON` and `OFF`, then updates the relay output.
- `publishState()` reports the resulting state so dashboards can display confirmed state rather than assuming a command succeeded.
- `loop()` maintains MQTT keep-alive and retries connections without blocking for long delays.

## 9. Demonstration

Expected Serial Monitor pattern (IP and timing vary):

```text
Booting Smart Home MQTT demo
WiFi connected; IP=192.168.1.xxx
MQTT connected
Subscribed: home/lab/light/set
Command=ON; relay=ON
Published: home/lab/light/state ON
```

Dashboard layout: one toggle labelled **Lab Light**, one text indicator showing the reported state, and a connection/status indicator.

The included `wokwi.toml` is a PlatformIO build configuration pointer; a complete Wokwi circuit simulation is not supplied because the external MQTT broker and relay module are not represented by a verified Wokwi circuit. Use the Python MQTT simulator for broker practice.

Screenshots to add after testing:
- `images/serial-monitor.png` — ESP32 serial output.
- `images/node-red-dashboard.png` — dashboard with state indicator.
- `images/bench-setup.png` — low-voltage bench wiring.

## 10. Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| ESP32 cannot join Wi-Fi | Wrong SSID/password or 5 GHz-only network | Use 2.4 GHz Wi-Fi and recheck credentials |
| MQTT connection fails | Wrong broker IP, firewall, broker stopped | Verify broker service and LAN firewall; test with `mosquitto_sub` |
| Relay never activates | Wrong active level or incompatible input | Check relay datasheet; change active-low setting only after confirming |
| ESP32 resets when relay switches | Supply droop or coil noise | Use suitable separate relay supply and module protection; inspect wiring |
| Dashboard commands but state does not update | Topic mismatch or stale flow config | Confirm exact topic strings and redeploy Node-RED |

## 11. Practice exercises

- **Easy:** (1) Change the device name in Serial output. (2) Add an LED state indicator. (3) Subscribe to a second read-only status topic.
- **Medium:** (1) Add a second relay on a verified safe GPIO. (2) Add MQTT Last Will and Testament. (3) Add a retained state message and explain restart behaviour.
- **Challenge:** (1) Add authenticated MQTT over TLS. (2) Add a watchdog and offline recovery test. (3) Add a per-user command audit log in Node-RED.

Hints are in [`exercises/answer-hints.md`](exercises/answer-hints.md).

## 12. Viva / quiz questions with answers

1. **What is MQTT?** A lightweight publish/subscribe messaging protocol.
2. **What is a broker?** A server that routes messages between MQTT clients.
3. **What is a topic?** A hierarchical string used to route messages.
4. **What does QoS mean?** Quality of Service; it controls delivery assurance.
5. **Why use a state topic?** To report the device's actual state to clients.
6. **What is a retained message?** A broker-stored last message delivered to new subscribers.
7. **Why is GPIO26 selected?** It is a general-purpose output on the classic ESP32-WROOM-32 and avoids common strapping pins.
8. **Can ESP32 GPIO drive a relay coil directly?** No; use a suitable driver/relay module and supply.
9. **What is Node-RED?** A flow-based programming tool for wiring devices, services and dashboards.
10. **Why isolate mains from logic?** To reduce electric-shock, fire and equipment-damage risks.

## 13. Extensions / future work
- Add secure MQTT authentication and TLS certificate validation.
- Add multiple rooms, schedules and energy-aware automation.
- Add Home Assistant integration and device discovery.
- Add a mobile-friendly dashboard and role-based access.

## 14. References
- [Espressif Arduino-ESP32 documentation](https://docs.espressif.com/projects/arduino-esp32/)
- [PubSubClient documentation](https://pubsubclient.knolleary.net/)
- [MQTT standard overview](https://mqtt.org/)
- [Node-RED documentation](https://nodered.org/docs/)
- [Mosquitto documentation](https://mosquitto.org/documentation/)

## 15. License and author
MIT License. Author: **bpn80**. Educational demonstration only; verify all hardware ratings and safety requirements before classroom use.

## Diagram index
- Figure 1: System concept (Mermaid above).
- Figure 2: Functional wiring sketch (Mermaid above; source also in `docs/diagrams/src/`).
- Figure 3: Firmware flowchart (`docs/diagrams/firmware-flow.mmd`).
- Figure 4: MQTT sequence (`docs/diagrams/mqtt-sequence.mmd`).
- Figure 5: Network/topic topology (`docs/diagrams/topic-topology.mmd`).
- Figure 6: Data flow (`docs/diagrams/data-flow.mmd`).
