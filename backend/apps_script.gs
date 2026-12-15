/**
 * Samar Watch - Google Apps Script backend.
 * Paste this into Extensions > Apps Script in your Google Sheet, then Deploy > New deployment > Web app
 * (Execute as: Me, Who has access: Anyone). Copy the web app URL into the Streamlit secrets.
 *
 * The sheet needs 3 tabs with these exact names and header rows:
 *   saplings: tree_id | name | species | lat | lon | guard | olla | planted | notes
 *   readings: timestamp | tree_id | moisture_pct | soil_temp_c
 *   checks:   timestamp | tree_id | status | confidence | damage | source | notes | green_score
 */

const API_KEY = 'ghaf2026green';  // same value as API_KEY in Streamlit secrets and the ESP32 code

const COLUMNS = {
  saplings: ['tree_id', 'name', 'species', 'lat', 'lon', 'guard', 'olla', 'planted', 'notes'],
  readings: ['timestamp', 'tree_id', 'moisture_pct', 'soil_temp_c'],
  checks: ['timestamp', 'tree_id', 'status', 'confidence', 'damage', 'source', 'notes', 'green_score'],
};
const TAB_FOR_TYPE = { sapling: 'saplings', reading: 'readings', check: 'checks' };

function json_(obj) {
  return ContentService.createTextOutput(JSON.stringify(obj)).setMimeType(ContentService.MimeType.JSON);
}

function readTab_(name) {
  const sheet = SpreadsheetApp.getActive().getSheetByName(name);
  if (!sheet) return [];
  const values = sheet.getDataRange().getValues();
  if (values.length < 2) return [];
  const headers = values[0];
  return values.slice(1).map(row => {
    const obj = {};
    headers.forEach((h, i) => {
      const v = row[i];
      obj[h] = v instanceof Date ? v.toISOString() : v;
    });
    return obj;
  });
}

// GET: returns all data for the dashboard.
function doGet(e) {
  if (!e || e.parameter.key !== API_KEY) return json_({ error: 'wrong key' });
  return json_({
    saplings: readTab_('saplings'),
    readings: readTab_('readings'),
    checks: readTab_('checks'),
  });
}

// POST: adds one row. Body is JSON: {key, type: 'reading'|'check'|'sapling', ...fields}
function doPost(e) {
  let body;
  try {
    body = JSON.parse(e.postData.contents);
  } catch (err) {
    return json_({ error: 'bad JSON' });
  }
  if (body.key !== API_KEY) return json_({ error: 'wrong key' });
  const tab = TAB_FOR_TYPE[body.type];
  if (!tab) return json_({ error: 'unknown type' });

  if (tab !== 'saplings' && !body.timestamp) body.timestamp = new Date().toISOString();
  const sheet = SpreadsheetApp.getActive().getSheetByName(tab);
  const row = COLUMNS[tab].map(col => (body[col] === undefined ? '' : body[col]));

  const lock = LockService.getScriptLock();
  lock.waitLock(10000);
  try {
    sheet.appendRow(row);
  } finally {
    lock.releaseLock();
  }
  return json_({ ok: true });
}
