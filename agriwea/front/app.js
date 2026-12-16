// FRONT : appelle l'API du back et affiche (aucun accès à TTN ni à la clé)
const rows = document.getElementById('rows');
const statusElement = document.getElementById('status');

async function refresh() {
  try {
    const res = await fetch('/api/latest');
    if (!res.ok) throw new Error(res.status);
    const data = await res.json();

    rows.replaceChildren(...data.map((m) => {
      const tr = document.createElement('tr');
      for (const v of [m.deviceId, m.temperature, m.humidity, m.pressure,
                       new Date(m.receivedAt).toLocaleString('fr-FR')]) {
        const td = document.createElement('td');
        td.textContent = v ?? '-'; // textContent : pas d'injection HTML
        tr.append(td);
      }
      return tr;
    }));
    statusElement.textContent = data.length ? `${data.length} capteur(s)` : 'En attente de mesures...';
  } catch {
    statusElement.textContent = 'Serveur injoignable';
  }
}

refresh();
setInterval(refresh, 10000);