"""Publish simulated switch commands for students without ESP32 hardware."""
import argparse, time
import paho.mqtt.client as mqtt

parser = argparse.ArgumentParser()
parser.add_argument('--host', default='127.0.0.1', help='MQTT broker host')
parser.add_argument('--port', type=int, default=1883)
parser.add_argument('--count', type=int, default=10)
args = parser.parse_args()
client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id='smart-home-mock')
client.connect(args.host, args.port, 60)
client.loop_start()
try:
    for i in range(args.count):
        state = 'ON' if i % 2 == 0 else 'OFF'
        info = client.publish('home/lab/light/set', state, qos=1)
        info.wait_for_publish()
        print(f'Mock command {i+1}: {state}')
        time.sleep(2)
finally:
    client.loop_stop(); client.disconnect()
