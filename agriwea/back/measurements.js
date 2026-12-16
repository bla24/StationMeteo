// BACK : traitement des mesures (aucun code d'affichage ici)
const MAX_HISTORY = 500;
const history = [];
const latest = {}; // dernière mesure de chaque capteur (deviceId)

// Adapter les noms et les bornes au décodeur configuré dans la console TTN
const FIELDS = {
  temperature: { min: -40, max: 85 },   // °C
  humidity:    { min: 0,   max: 100 },  // %
  pressure:    { min: 300, max: 1100 }, // hPa
};

function processUplink(uplink) {
  const deviceId = uplink?.end_device_ids?.device_id;
  const payload = uplink?.uplink_message?.decoded_payload;
  if (!deviceId || !payload) return null; // pas de décodeur ou message vide

  const values = {};
  for (const [name, { min, max }] of Object.entries(FIELDS)) {
    const value = payload[name];
    if (Number.isFinite(value) && value >= min && value <= max) values[name] = value;
  }
  if (Object.keys(values).length === 0) return null; // rien d'exploitable

  const measurement = {
    deviceId,
    receivedAt: uplink.received_at ?? new Date().toISOString(),
    ...values,
  };

  latest[deviceId] = measurement;
  history.push(measurement);
  if (history.length > MAX_HISTORY) history.shift();
  return measurement;
}

const getLatest = () => Object.values(latest);
const getHistory = () => history;

module.exports = { processUplink, getLatest, getHistory };