// Point d'entrée du BACK : client MQTT TTN + API HTTP + envoi des fichiers du FRONT
require('dotenv').config();
const path = require('path');
const express = require('express');
const mqtt = require('mqtt');
const { processUplink, getLatest, getHistory } = require('./back/measurements');

// ---------- Configuration (jamais de clé écrite dans le code) ----------
const {
  TTN_HOST = 'eu1.cloud.thethings.network',
  TTN_APP_ID,
  TTN_API_KEY,
  TTN_TENANT = 'ttn',
  PORT = 3000,
} = process.env;

if (!TTN_APP_ID || !TTN_API_KEY) {
  console.error('Variables manquantes : TTN_APP_ID et TTN_API_KEY (fichier .env)');
  process.exit(1);
}

const username = `${TTN_APP_ID}@${TTN_TENANT}`;
const uplinkTopic = `v3/${username}/devices/+/up`;

// ---------- Client MQTT sécurisé (TLS, port 8883) ----------
const client = mqtt.connect(`mqtts://${TTN_HOST}:8883`, {
  username,
  password: TTN_API_KEY,
  rejectUnauthorized: true, // refuse tout certificat non valide
  reconnectPeriod: 5000,
  connectTimeout: 30000,
});

client.on('connect', () => {
  console.log('MQTT connecté à TTN (TLS)');
  client.subscribe(uplinkTopic, { qos: 0 }, (err, granted) => {
    if (err || granted?.[0]?.qos === 128) {
      console.error('Abonnement refusé :', err?.message ?? uplinkTopic);
      return;
    }
    console.log(`Abonné à ${uplinkTopic}`);
  });
});

client.on('message', (topic, message) => {
  try {
    const measurement = processUplink(JSON.parse(message.toString()));
    if (measurement) console.log('Mesure reçue :', measurement);
  } catch (err) {
    console.error(`Message invalide sur ${topic} :`, err.message);
  }
});

client.on('reconnect', () => console.log('Reconnexion MQTT...'));
client.on('error', (err) => console.error('Erreur MQTT :', err.message));

// ---------- Serveur HTTP ----------
const app = express();

// API (back)
app.get('/api/latest', (req, res) => res.json(getLatest()));
app.get('/api/history', (req, res) => res.json(getHistory()));

// Interface (front) : seul le dossier front/ est exposé au navigateur
app.use(express.static(path.join(__dirname, 'front')));

// Écoute locale uniquement : l'API n'a pas d'authentification
app.listen(PORT, '127.0.0.1', () => console.log(`http://localhost:${PORT}`));