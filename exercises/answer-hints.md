# Exercise answer hints

- Easy 1: change the `CLIENT_ID` or boot banner string.
- Easy 2: use an LED plus a suitable series resistor; do not connect an LED directly without current limiting.
- Easy 3: subscribe to a distinct topic such as `home/lab/light/availability`.
- Medium 1: choose another verified output pin from your exact board pinout and update wiring plus firmware.
- Medium 2: configure an MQTT Last Will message and test by disconnecting power unexpectedly.
- Medium 3: retained state is delivered to a new subscriber; explain why command topics are usually not retained.
- Challenge 1: configure TLS and validate the broker certificate; never disable certificate verification in a production design.
- Challenge 2: add watchdog/reconnect tests and document recovery observations.
- Challenge 3: store timestamp, client ID, topic and command in a database from Node-RED.
