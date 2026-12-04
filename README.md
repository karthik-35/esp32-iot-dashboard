# ESP32 IoT Dashboard

ESP32/DHT22 telemetry sketch publishing temperature and humidity to an MQTT broker.

## Local configuration

Copy `secrets.example.h` to `secrets.h` only if the local file does not already
exist. Fill in the Wi-Fi and MQTT settings privately. `secrets.h` is ignored by
Git; never commit it or paste its contents into logs or issues. Existing settings
have been preserved locally during the current-code remediation.

Install the ESP32 Arduino board support and the DHT and PubSubClient libraries
before compiling/uploading `sketch_apr21a.ino` with your Arduino environment.

## TLS configuration required

The sketch connects on port 8883 and requires `mqtt_root_ca` to contain the trusted
root CA PEM supplied or documented by your MQTT broker provider. No CA certificate
is bundled. Obtain the correct trust anchor for your broker hostname and paste it
into the local header (a C++ raw string can hold a multiline PEM certificate).
Configure any clock synchronization required by your ESP32 core for certificate
validity checks, then verify the connection with the actual broker and hardware.

The sketch uses `setCACert`, never `setInsecure`, and stops before connecting if
any required local setting or CA is empty. With the intentionally empty CA
placeholder, telemetry will not start. Do not bypass verification to make it run.

## Remaining manual security work

Previously committed credentials remain in Git history. Revoke/rotate any valid
exposed Wi-Fi/MQTT passwords separately, update `secrets.h` privately, and verify
the device account can publish only to its intended MQTT topics. Current-code
cleanup neither rotates credentials nor rewrites history. Firmware binaries can
also contain credentials; do not commit or publicly distribute local builds.
