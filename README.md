# esp32-iot-monitor-nassiri-chaimae

Station IoT de surveillance de température avec ESP32 simulé dans Wokwi.

## Matériel simulé
- ESP32 DevKit
- Capteur DHT22 (GPIO 4)
- LED verte (GPIO 2) et LED rouge (GPIO 5), avec 2 résistances de 220 Ω
- Bouton poussoir (GPIO 15)

## Fonctionnement
- Lecture de la température et de l'humidité toutes les 2 secondes
- LED verte allumée entre 20 °C et 30 °C
- LED rouge et message d'alerte au-dessus de 30 °C
- Le bouton bascule entre le mode normal et le mode test d'alerte
- Publication en JSON via MQTT sur broker.hivemq.com (port 1883)

## Liens
- Projet Wokwi : https://wokwi.com/projects/482582393398430721
- Topic MQTT : iotmonitor/nassiri-chaimae/temperature

## Fichiers
- `sketch.ino` : programme Arduino
- `diagram.json` : schéma du montage Wokwi
- `libraries.txt` : bibliothèques utilisées (DHT, Adafruit Unified Sensor, PubSubClient)
