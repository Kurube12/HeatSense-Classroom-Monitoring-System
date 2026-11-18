#pragma once
// Generated from index.html: this is the HeatSense web app that the ESP32 serves at its own address.
// If you edit index.html, this file must be regenerated.
const char INDEX_HTML[] PROGMEM = R"HW(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="color-scheme" content="light dark">
<title>HeatSense</title>
<style>
/* Colors. The five --l0 to --l4 colors are the heat levels, from normal to extreme danger. */
:root {
  --bg: #eef1f5;
  --panel: #ffffff;
  --ink: #14202b;
  --muted: #5b6b79;
  --line: #d5dce3;
  --accent: #0b5cad;

  --l0: #1e9e85;
  --l1: #e3b923;
  --l2: #ee8420;
  --l3: #d6342b;
  --l4: #7a1e5a;

  --display: "Bahnschrift", "DIN Alternate", "Avenir Next Condensed", "Arial Narrow", system-ui, sans-serif;
  --body: system-ui, -apple-system, "Segoe UI", Roboto, "Helvetica Neue", Arial, sans-serif;
  --radius: 12px;
}

@media (prefers-color-scheme: dark) {
  :root {
    --bg: #0d1720;
    --panel: #15222d;
    --ink: #e7edf1;
    --muted: #8fa1af;
    --line: #2a3b48;
    --accent: #6db3f2;
  }
}

* { box-sizing: border-box; }

body {
  margin: 0;
  background: var(--bg);
  color: var(--ink);
  font: 15px/1.5 var(--body);
}

.wrap {
  max-width: 1040px;
  margin: 0 auto;
  padding: 20px 18px 56px;
}

/* Header and connection status */
header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  flex-wrap: wrap;
  margin-bottom: 16px;
}

.brand {
  font: 700 22px/1 var(--display);
}

.conn {
  display: inline-flex;
  align-items: center;
  gap: 8px;
  padding: 6px 12px;
  border: 1px solid var(--line);
  border-radius: 999px;
  background: var(--panel);
  font-size: 13px;
  color: var(--muted);
}

.dot {
  width: 9px;
  height: 9px;
  border-radius: 50%;
  background: var(--muted);
}
.dot.live { background: var(--l0); }
.dot.off  { background: var(--l3); }
.dot.demo { background: var(--accent); }

/* Main reading. The tint and the top bar follow the current heat level. */
.hero {
  display: flex;
  flex-direction: row-reverse;
  align-items: center;
  justify-content: flex-end;
  gap: 12px 36px;
  flex-wrap: wrap;
  padding: 24px 28px;
  border: 1px solid var(--line);
  border-top: 10px solid var(--lvl, var(--line));
  border-radius: var(--radius);
  background: color-mix(in srgb, var(--lvl, var(--line)) 11%, var(--panel));
}

.hero h1 {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 10px;
  margin: 0 0 6px;
  font: 700 30px/1.1 var(--display);
}

.hero p {
  margin: 0;
  max-width: 56ch;
  font-size: 16px;
}

.tier {
  padding: 4px 10px;
  border-radius: 999px;
  background: var(--ink);
  color: var(--panel);
  font: 500 13px/1.2 var(--body);
}
.tier[hidden] { display: none; }

.big {
  font: 700 84px/1 var(--display);
  font-variant-numeric: tabular-nums;
}
.big small {
  display: block;
  margin-top: 6px;
  font: 400 13px/1.3 var(--body);
  color: var(--muted);
}

/* Heat index scale with "now" and forecast markers */
.ruler {
  position: relative;
  margin-top: 26px;
  padding-top: 62px;
}
.marks {
  position: absolute;
  top: 0;
  left: 0;
  right: 0;
  height: 62px;
}
.stem {
  position: absolute;
  bottom: 0;
  width: 2px;
  transform: translateX(-50%);
  background: var(--ink);
}
.stem.now { height: 32px; }
.stem.fc  { height: 56px; opacity: .55; }

.lab {
  position: absolute;
  transform: translateX(-50%);
  padding: 1px 6px;
  background: var(--bg);
  font-size: 12.5px;
  white-space: nowrap;
}
.lab.now { top: 24px; }
.lab.fc  { top: 0; color: var(--muted); }

.track {
  display: flex;
  height: 16px;
  border-radius: 8px;
  overflow: hidden;
}
.seg { height: 100%; }

.ticks {
  position: relative;
  height: 20px;
  margin-top: 4px;
  font-size: 12px;
  color: var(--muted);
}
.ticks span { position: absolute; transform: translateX(-50%); }

.legend {
  display: flex;
  flex-wrap: wrap;
  gap: 6px 18px;
  margin: 6px 0 0;
  padding: 0;
  list-style: none;
  font-size: 13px;
  color: var(--muted);
}
.legend i {
  display: inline-block;
  width: 10px;
  height: 10px;
  margin-right: 6px;
  border-radius: 50%;
  vertical-align: -1px;
}

/* Temperature, humidity and heat index in one strip */
.readouts {
  display: grid;
  grid-template-columns: repeat(4, 1fr);
  margin-top: 22px;
  border: 1px solid var(--line);
  border-radius: var(--radius);
  background: var(--panel);
}
.ro {
  padding: 14px 18px;
  border-left: 1px solid var(--line);
}
.ro:first-child { border-left: 0; }
.ro .v {
  font: 700 30px/1.1 var(--display);
  font-variant-numeric: tabular-nums;
}
.ro .k {
  font-size: 13px;
  color: var(--muted);
}

/* Headings and text */
h2 {
  margin: 36px 0 4px;
  font: 700 21px/1.2 var(--display);
}
.sub {
  margin: 0 0 12px;
  font-size: 14px;
  color: var(--muted);
}

/* Sensor cards. They sit in the same order as in the room: left, up, right. The average goes below. */
.sengrid {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  grid-template-areas:
    "left up right"
    "avg  avg avg";
  gap: 12px;
}
.sengrid.stale { opacity: .5; }

.sen:nth-child(1) { grid-area: right; }
.sen:nth-child(2) { grid-area: up; }
.sen:nth-child(3) { grid-area: left; }
.sen.avg          { grid-area: avg; }

.sen {
  min-width: 0;
  padding: 14px 18px 16px;
  border: 1px solid var(--line);
  border-top: 6px solid var(--lvl, var(--line));
  border-radius: var(--radius);
  background: var(--panel);
}
.sen.avg {
  display: grid;
  grid-template-columns: 1.1fr 1fr 1fr 1fr auto;
  align-items: end;
  gap: 0 20px;
  border-color: var(--ink);
  border-top-color: var(--lvl, var(--ink));
}
.sen.avg .sen-h { margin: 0; flex-direction: column; gap: 2px; }
.sen.avg .sen-r { flex-direction: column; align-items: flex-start; gap: 0; border-top: 0; padding: 0; }
.sen.avg .chip  { margin: 0; }

.sen-h {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  flex-wrap: wrap;
  gap: 8px;
  margin-bottom: 8px;
}
.sen-t { font: 700 18px/1.2 var(--display); }
.sen-p { font-size: 13px; color: var(--muted); }

.sen-r {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  gap: 8px;
  padding: 5px 0;
  border-top: 1px solid var(--line);
}
.sen-r span { font-size: 13px; color: var(--muted); }
.sen-r b {
  font: 700 22px/1.2 var(--display);
  font-variant-numeric: tabular-nums;
}
.sen .none {
  margin: 6px 0 0;
  font-size: 14px;
  color: var(--muted);
}

/* Level label: a pill with a dot in the level's color */
.chip {
  display: inline-block;
  margin-top: 8px;
  padding: 2px 10px 2px 8px;
  border: 1px solid var(--line);
  border-radius: 999px;
  font-size: 13px;
}
.chip::before {
  content: "";
  display: inline-block;
  width: 8px;
  height: 8px;
  margin-right: 6px;
  border-radius: 50%;
  background: var(--lvl, var(--line));
}

/* Chart and forecast */
canvas {
  display: block;
  width: 100%;
  height: 320px;
  border: 1px solid var(--line);
  border-radius: var(--radius);
  background: var(--panel);
}

.fcgrid {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 12px;
}
.fcc {
  padding: 14px 18px;
  border: 1px solid var(--line);
  border-radius: var(--radius);
  background: var(--panel);
}
.fcc .when,
.fcc .rng { font-size: 13px; color: var(--muted); }
.fcc .val {
  font: 700 30px/1.2 var(--display);
  font-variant-numeric: tabular-nums;
}

dl.facts {
  display: grid;
  grid-template-columns: max-content 1fr;
  gap: 6px 22px;
  margin: 16px 0 0;
}
dl.facts dt { color: var(--muted); }
dl.facts dd { margin: 0; }

.advice { margin: 10px 0 0; padding-left: 20px; }
.advice li { margin: 3px 0; }

/* Connect and test panel */
details {
  margin-top: 36px;
  padding: 16px 18px;
  border: 1px solid var(--line);
  border-radius: var(--radius);
  background: var(--panel);
}
summary {
  cursor: pointer;
  font: 700 18px/1.2 var(--display);
}
.ctl {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(260px, 1fr));
  gap: 18px 28px;
  margin-top: 14px;
}
.ctl fieldset { margin: 0; padding: 0; border: 0; }
.ctl legend   { margin-bottom: 6px; padding: 0; font-weight: 600; }

.row {
  display: flex;
  align-items: center;
  flex-wrap: wrap;
  gap: 8px;
}

input[type=text],
select {
  flex: 1;
  min-width: 0;
  padding: 8px 10px;
  border: 1px solid var(--line);
  border-radius: 8px;
  background: var(--bg);
  color: var(--ink);
  font: inherit;
}

button {
  padding: 8px 14px;
  border: 1px solid var(--line);
  border-radius: 8px;
  background: var(--panel);
  color: var(--ink);
  font: inherit;
  cursor: pointer;
}
button:hover { border-color: var(--ink); }
button.primary {
  border-color: var(--accent);
  background: var(--accent);
  color: #fff;
}
:focus-visible { outline: 3px solid var(--accent); outline-offset: 2px; }

.hint { margin: 6px 0 0; font-size: 13px; color: var(--muted); }
#logDot { display: inline-block; margin-right: 6px; }

footer {
  max-width: 80ch;
  margin-top: 34px;
  font-size: 13px;
  color: var(--muted);
}

/* Bar that asks for a tap, so the browser allows sound */
.enable {
  margin: 0 0 14px;
  padding: 10px 14px;
  border-radius: 8px;
  background: var(--ink);
  color: var(--panel);
  font-size: 14px;
}
.enable[hidden] { display: none; }

/* Short Danger notice. It stays at the top of the page and does not block anything. */
.notice {
  position: sticky;
  top: 0;
  z-index: 40;
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  padding: 12px 18px;
  border-bottom: 4px solid var(--l3);
  background: #000;
  color: #fff;
  font-weight: 600;
}
.notice[hidden] { display: none; }
.notice strong { display: block; }
.notice .notice-tips { display: block; font-weight: 500; margin-top: 2px; }
.notice small { display: block; margin-top: 2px; font-weight: 400; opacity: .75; }
.notice button {
  padding: 0 8px;
  border: 0;
  background: transparent;
  color: #fff;
  font-size: 26px;
  line-height: 1;
}

/* Full-screen alarm */
.ovl {
  position: fixed;
  inset: 0;
  z-index: 50;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 24px;
  background: var(--l3);
  color: #fff;
  text-align: center;
}
.ovl[hidden] { display: none; }
.ovl-box { max-width: 620px; }
.ovl-t { margin-bottom: 12px; font: 700 44px/1.1 var(--display); }
.ovl p { margin: 0 0 22px; font-size: 20px; }
.ovl button {
  padding: 12px 22px;
  border-color: #fff;
  background: #fff;
  color: #7a1e1e;
  font-size: 18px;
}

@keyframes ovlflash {
  0%, 100% { background: var(--l3); }
  50%      { background: #000; }
}
@media (prefers-reduced-motion: no-preference) {
  .ovl { animation: ovlflash .8s steps(1) infinite; }
}
@media (prefers-reduced-motion: reduce) {
  * { transition: none !important; }
}

/* Phones */
@media (max-width: 680px) {
  .hero { padding: 18px; }
  .big  { font-size: 64px; }
  .hero h1 { font-size: 26px; }

  .readouts { grid-template-columns: repeat(2, 1fr); }
  .ro:nth-child(3) { border-left: 0; }
  .ro:nth-child(n+3) { border-top: 1px solid var(--line); }

  .sengrid {
    grid-template-columns: repeat(2, 1fr);
    grid-template-areas:
      "up   up"
      "left right"
      "avg  avg";
    gap: 10px;
  }
  .sen { padding: 10px 12px 12px; }
  .sen-r { flex-direction: column; align-items: flex-start; gap: 0; }
  .sen-r b { font-size: 21px; }
  .sen.avg { display: block; }
  .sen.avg .sen-h { flex-direction: row; margin-bottom: 8px; }
  .sen.avg .sen-r { padding: 5px 0; border-top: 1px solid var(--line); }
  .sen.avg .chip { margin-top: 8px; }

  .fcgrid { grid-template-columns: 1fr; }
}
</style>
</head>
<body>
<div class="notice" id="notice" role="alert" hidden>
  <span id="noticeText"></span>
  <button type="button" id="noticeX" aria-label="Close this notice">&times;</button>
</div>

<div class="wrap">

<header>
  <div class="brand">HeatSense</div>
  <div class="conn" role="status"><span class="dot" id="dot"></span><span id="connText">Not connected</span></div>
</header>

<div class="enable" id="enableBar" role="note">Tap anywhere on this page to turn on the alarm sound and vibration for this device.</div>

<section class="hero" id="hero" aria-live="polite">
  <div>
    <h1><span id="levelName">Waiting for data</span> <span class="tier" id="tier" hidden></span></h1>
    <p id="headline">Enter your ESP32’s address under “Connect and test”, or start the demo to see how the warnings work.</p>
  </div>
  <div class="big"><span id="hiNow">--</span><small>Heat index now (°C)</small></div>
</section>

<section class="ruler" aria-label="Heat index scale">
  <div class="marks">
    <div class="stem now" id="stemNow" hidden></div><div class="lab now" id="labNow" hidden></div>
    <div class="stem fc" id="stemFc" hidden></div><div class="lab fc" id="labFc" hidden></div>
  </div>
  <div class="track" id="track"></div>
  <div class="ticks" id="ticks"></div>
  <ul class="legend" id="legend"></ul>
</section>

<section class="readouts" aria-label="Current readings">
  <div class="ro"><div class="v" id="roT">--</div><div class="k">Temperature</div></div>
  <div class="ro"><div class="v" id="roH">--</div><div class="k">Humidity</div></div>
  <div class="ro"><div class="v" id="roHI">--</div><div class="k">Heat index</div></div>
  <div class="ro"><div class="v" id="roU">--</div><div class="k">Last reading</div></div>
</section>

<section id="senSec" hidden>
  <h2>Sensor readings</h2>
  <p class="sub">Each sensor on its own, and the average of the three. The big reading at the top, the chart and the forecast use the average.</p>
  <div class="sengrid" id="sengrid"></div>
</section>

<h2>Heat index and forecast</h2>
<p class="sub">The forecast model learns from the last 20 minutes of readings and looks 60 minutes ahead. The shaded area is its 95% range.</p>
<canvas id="chart" role="img" aria-label="Chart of heat index history and forecast"></canvas>

<h2>Early warning forecast</h2>
<p class="sub" id="fcSub">The forecast appears after about 4 minutes of readings.</p>
<div class="fcgrid" id="fcgrid">
  <div class="fcc"><div class="when">In 15 minutes</div><div class="val" id="f15">--</div><div class="rng" id="r15">&nbsp;</div><span class="chip" id="c15" hidden></span></div>
  <div class="fcc"><div class="when">In 30 minutes</div><div class="val" id="f30">--</div><div class="rng" id="r30">&nbsp;</div><span class="chip" id="c30" hidden></span></div>
  <div class="fcc"><div class="when">In 60 minutes</div><div class="val" id="f60">--</div><div class="rng" id="r60">&nbsp;</div><span class="chip" id="c60" hidden></span></div>
</div>
<dl class="facts">
  <dt>Trend</dt><dd id="fTrend">--</dd>
  <dt>Time to Danger (42°C)</dt><dd id="fDanger">--</dd>
  <dt>Forecast confidence</dt><dd id="fConf">--</dd>
</dl>

<h2>What to do</h2>
<ul class="advice" id="advice"><li>Waiting for readings.</li></ul>

<details id="ctl" open>
  <summary>Connect and test</summary>
  <div class="ctl">
    <fieldset>
      <legend>ESP32 address</legend>
      <form class="row" id="connForm">
        <input type="text" id="addr" placeholder="192.168.1.50 or heatsense.local" autocomplete="off" aria-label="ESP32 address">
        <button class="primary" type="submit">Connect</button>
      </form>
      <p class="hint">The address is shown on the ESP32’s LCD and in the Serial Monitor. Your computer or phone must be on the same WiFi.</p>
    </fieldset>
    <fieldset>
      <legend>Demo without hardware</legend>
      <div class="row">
        <select id="scen" aria-label="Demo scenario">
          <option value="wave">Heat wave (rising)</option>
          <option value="steady">Steady room</option>
          <option value="cool">Cooling down</option>
        </select>
        <button id="demoBtn" type="button">Start demo</button>
      </div>
      <p class="hint">The demo plays 1 minute of simulated time every second, so you can watch the warnings appear.</p>
    </fieldset>
    <fieldset>
      <legend>Alerts on this device</legend>
      <div class="row">
        <label><input type="checkbox" id="snd" checked> Sound and vibration</label>
        <button id="testAlert" type="button">Test the alert</button>
      </div>
      <div class="row">
        <button id="notifOn" type="button" hidden>Turn on device notifications</button>
        <button id="testNotif" type="button">Test device notification</button>
      </div>
      <p class="hint" id="notifStat"></p>
      <p class="hint">When the heat index reaches Danger, this page gives a short beep. If it stays in Danger for 2 minutes, it shows a flashing red and black alert and sounds a siren until you press “I understand”. Danger alerts also show a short notice with what to do, based on PAGASA and DOH guidance, and a notification in the device’s notification bar when device notifications are on. Keep this page open and the screen on. A phone cannot sound a web page that is closed or locked, and iPhones do not allow vibration from a web page.</p>
    </fieldset>
    <fieldset id="logSet" hidden>
      <legend>Google Sheet</legend>
      <p class="hint" id="logStat" hidden><span class="dot" id="logDot"></span><span id="logText"></span></p>
    </fieldset>
  </div>
</details>

<footer>
  Heat index levels follow PAGASA: Caution 27–32°C, Extreme caution 33–41°C, Danger 42–51°C, Extreme danger 52°C and above.
  The reading is taken where the sensor sits, so direct sunlight on a person can feel hotter. This is a learning prototype, not a medical device.
</footer>
</div>

<div class="ovl" id="ovl" role="alertdialog" aria-modal="true" aria-labelledby="ovlT" aria-describedby="ovlB" hidden>
  <div class="ovl-box">
    <div class="ovl-t" id="ovlT">Heat index is dangerous</div>
    <p id="ovlB"></p>
    <button id="ovlX" type="button">I understand</button>
  </div>
</div>

<script>
// ===== AI START =====
const LEVELS = [
  { name: 'Safe',          min: -Infinity, range: 'below 27°C' },
  { name: 'Normal',         min: 27,        range: '27–32°C' },
  { name: 'Caution',      min: 33,        range: '33–39°C' },
  { name: 'Danger',          min: 40,        range: '40–51°C' },
  { name: 'Extreme Danger',  min: 52,        range: '52°C and above' }
];
const clamp = (v, a, b) => Math.min(b, Math.max(a, v));

function levelOf(hi) {
  for (let i = LEVELS.length - 1; i > 0; i--) if (hi >= LEVELS[i].min) return i;
  return 0;
}

// Heat index in Celsius from temperature (C) and relative humidity (%).
// Same Rothfusz regression the ESP32 library uses, so the two always agree.
function heatIndexC(tC, rh) {
  const T = tC * 9 / 5 + 32;
  let hi = 0.5 * (T + 61.0 + (T - 68.0) * 1.2 + rh * 0.094);
  if (hi > 79) {
    hi = -42.379 + 2.04901523 * T + 10.14333127 * rh - 0.22475541 * T * rh
       - 0.00683783 * T * T - 0.05481717 * rh * rh + 0.00122874 * T * T * rh
       + 0.00085282 * T * rh * rh - 0.00000199 * T * T * rh * rh;
    if (rh < 13 && T >= 80 && T <= 112) hi -= ((13 - rh) / 4) * Math.sqrt((17 - Math.abs(T - 95)) / 17);
    else if (rh > 85 && T >= 80 && T <= 87) hi += ((rh - 85) / 10) * ((87 - T) / 5);
  }
  return (hi - 32) * 5 / 9;
}

// Learns the recent trend: weighted least-squares line through the last windowMin minutes.
// Newer readings count more (weight halves every halfLife minutes).
function fitTrend(pts, nowM, windowMin = 20, halfLife = 6) {
  const use = pts.filter(p => p.m >= nowM - windowMin && p.m <= nowM + 1e-6);
  const n = use.length;
  if (n < 12) return null;
  if (use[n - 1].m - use[0].m < 2) return null;
  let Sw = 0, Sx = 0, Sy = 0, Sxx = 0, Sxy = 0;
  for (const p of use) {
    const x = p.m - nowM;
    const w = Math.pow(0.5, -x / halfLife);
    Sw += w; Sx += w * x; Sy += w * p.v; Sxx += w * x * x; Sxy += w * x * p.v;
  }
  const xbar = Sx / Sw, ybar = Sy / Sw;
  const Sxxc = Sxx - Sx * Sx / Sw;
  if (Sxxc < 1e-9) return null;
  const slope = clamp((Sxy - Sx * Sy / Sw) / Sxxc, -0.6, 0.6);   // degrees C per minute
  const level = ybar + slope * (0 - xbar);                        // smoothed value right now
  let ssr = 0;
  for (const p of use) {
    const x = p.m - nowM;
    const w = Math.pow(0.5, -x / halfLife);
    const r = p.v - (ybar + slope * (x - xbar));
    ssr += w * r * r;
  }
  const sigma = Math.max(0.25, Math.sqrt(ssr / Math.max(Sw - 2, 1)));
  return { n, slope, level, sigma, Sw, xbar, Sxxc, tau: 30 };
}

// Damped trend: the current slope fades out with a 30 minute time constant,
// so a short spike cannot be extrapolated to an absurd value.
function predict(model, h) {
  const g = model.tau * (1 - Math.exp(-h / model.tau));
  const v = model.level + model.slope * g;
  const varFit = model.sigma * model.sigma * (1 + 1 / model.Sw + Math.pow(g - model.xbar, 2) / model.Sxxc);
  const extra = 0.15 * Math.sqrt(h);   // real heat can change faster than a straight trend
  const sd = Math.sqrt(varFit + extra * extra);
  return { h, v, lo: v - 1.96 * sd, hi: v + 1.96 * sd };
}

// Minutes until the forecast crosses a threshold, or null if it is not expected to.
function timeToReach(model, thr, maxMin = 180) {
  const need = thr - model.level;
  if (need <= 0) return 0;
  const maxRise = model.slope * model.tau;
  if (model.slope <= 0 || need >= maxRise * 0.98) return null;
  const h = -model.tau * Math.log(1 - need / maxRise);
  return h <= maxMin ? h : null;
}

function assess(series) {
  const last = series[series.length - 1];
  const level = levelOf(last.hi);
  const model = fitTrend(series.map(p => ({ m: p.m, v: p.hi })), last.m);
  const out = { curHI: last.hi, level, model, ready: !!model, tier: level >= 3 ? 'danger' : 'normal',
                preds: [], tDanger: null, tEC: null, slope10: 0, confidence: 'Learning' };
  if (!model) return out;
  out.slope10 = model.slope * 10;
  out.preds = [15, 30, 60].map(h => predict(model, h));
  const p30 = out.preds[1], p60 = out.preds[2];
  out.tDanger = level >= 3 ? 0 : timeToReach(model, LEVELS[3].min);
  out.tEC = level >= 2 ? 0 : timeToReach(model, LEVELS[2].min);
  if (level >= 3) out.tier = 'danger';
  else if (levelOf(p30.v) >= 3 || (out.tDanger !== null && out.tDanger <= 30)) out.tier = 'warning';
  else if (levelOf(p60.v) >= 3 || (out.tDanger !== null && out.tDanger <= 60) || (level < 2 && levelOf(p30.v) >= 2)) out.tier = 'watch';
  const width30 = p30.hi - p30.lo;
  out.confidence = model.n < 24 ? 'Low' : width30 <= 3 ? 'High' : width30 <= 6 ? 'Medium' : 'Low';
  return out;
}
// ===== AI END =====

const $ = id => document.getElementById(id);
const state = { series: [], sensors: null, avg: null, log: null, base: '', demo: null, conn: 'idle', fails: 0, timer: null, lastRank: 0, audio: null, alertsOn: true, audioReady: false, testing: false, fullAlert: false, dangerEndedAt: null, dangerStart: null, espDangerSecs: null, lastA: null, titleBase: '' };
const MAX_POINTS = 4000;

// Danger alerts follow the same rules as the ESP32 buzzer: a short alert each time the heat index
// reaches Danger, and the full alarm only after it has stayed in Danger for 2 minutes without a break.
const FULL_ALERT_AFTER_MS = 2 * 60 * 1000;
const FULL_ALERT_HOLD_MS = 30 * 1000;   // the full alarm stays this long after it drops below Danger
// What to do at Danger and Extreme Danger. Based on PAGASA's heat index categories and the DOH heat advisories:
// move to a cool, shaded or ventilated place, drink water often, avoid caffeine, alcohol and sugary drinks,
// and limit time outdoors from 10 AM to 4 PM. Emergency numbers: 911, DOH 1555, Philippine Red Cross 143.
const DANGER_TIPS = {
  3: 'Heat exhaustion is likely and heat stroke is probable with continued activity. Move to a cool, shaded or air-conditioned place, drink water regularly (avoid coffee, soda and alcohol), and stay out of the sun from 10 AM to 4 PM.',
  4: 'Heat stroke is imminent. Get to a cool, air-conditioned place now and stop all activity. If someone is confused, faints, or has hot, dry skin, call 911, DOH 1555 or Red Cross 143 and cool them with wet cloths and fanning.'
};
const ADVICE = [
  ['Conditions are comfortable.', 'Keep drinking water regularly.'],
  ['Fatigue is possible with prolonged exposure.', 'Drink water often and take breaks in the shade.'],
  ['Heat cramps and heat exhaustion are possible, and continued activity could lead to heat stroke.',
   'Limit strenuous activity, rest somewhere cool, drink water, and check on others.'],
  ['Heat exhaustion is likely, and heat stroke is possible with continued exposure.',
   'Stop strenuous activity, move to a cool or shaded place, and drink water.'],
  ['Heat stroke is a serious risk.',
   'Get out of the heat now. If someone is confused, faints, or has hot, dry skin, call emergency services (911 in the Philippines).']
];

function fmtMin(m) {
  if (m < 1) return 'less than a minute';
  if (m < 90) return Math.round(m) + ' min';
  return (m / 60).toFixed(1) + ' h';
}

function describe(A) {
  if (!A.ready) {
    return A.level >= 3
      ? 'The heat index is already in the ' + LEVELS[A.level].name + ' range. Cool down now.'
      : 'Learning the trend. The forecast starts after about 4 minutes of readings.';
  }
  if (A.tier === 'danger') return 'The heat index is in the ' + LEVELS[A.level].name + ' range. Stop activity, move somewhere cool, and drink water.';
  if (A.tier === 'warning') {
    return 'Early warning: the heat index is forecast to reach Danger (42°C) ' +
      (A.tDanger !== null ? 'in about ' + fmtMin(A.tDanger) : 'within 30 minutes') + '.';
  }
  if (A.tier === 'watch') {
    if (A.tDanger !== null && A.tDanger <= 60) return 'Heat is building: the heat index is forecast to reach Danger (42°C) in about ' + fmtMin(A.tDanger) + '.';
    return 'Heat is building: the heat index is forecast to reach Extreme caution (33°C) ' +
      (A.tEC !== null ? 'in about ' + fmtMin(A.tEC) : 'within 30 minutes') + '.';
  }
  return 'No dangerous heat is forecast for the next hour.' + (A.slope10 > 0.3 ? ' The heat index is rising slowly.' : '');
}

// Data
// hi is optional: when the ESP32 sends its own heat index we use it, so this page always matches the LCD.
// sens is optional: [[t, h, hi] or null for each sensor].
function addReading(ms, t, h, hi, sens) {
  if (!isFinite(t) || !isFinite(h)) return;
  const last = state.series[state.series.length - 1];
  if (last && Math.abs(ms - last.ms) < 3000) return;
  state.series.push({ ms, m: ms / 60000, t, h, hi: isFinite(hi) ? hi : heatIndexC(t, h), s: Array.isArray(sens) ? sens : null });
  if (state.series.length > MAX_POINTS) state.series.splice(0, state.series.length - MAX_POINTS);
}

function saveSeries() {
  if (state.demo) return;
  try { localStorage.setItem('hs_series', JSON.stringify(state.series.map(p => [Math.round(p.ms / 1000), p.t, p.h, p.hi, p.s]))); } catch (e) {}
}

function loadSeries() {
  try {
    const raw = JSON.parse(localStorage.getItem('hs_series') || '[]');
    const cutoff = Date.now() - 6 * 3600 * 1000;
    for (const r of raw) if (r[0] * 1000 >= cutoff) addReading(r[0] * 1000, r[1], r[2], r[3], r[4]);
  } catch (e) {}
}

async function fetchJSON(url, ms = 4000) {
  const ctl = new AbortController();
  const id = setTimeout(() => ctl.abort(), ms);
  try {
    const r = await fetch(url + (url.includes('?') ? '&' : '?') + '_=' + Date.now(), { signal: ctl.signal });
    if (!r.ok) throw new Error('HTTP ' + r.status);
    return await r.json();
  } finally { clearTimeout(id); }
}

function normBase(s) {
  s = s.trim();
  if (!s) return '';
  if (!/^https?:\/\//i.test(s)) s = 'http://' + s;
  return s.replace(/\/+$/, '');
}

// Average of the sensors that are working (same maths the ESP32 uses for the LCD).
function averageOf(list) {
  const ok = (list || []).filter(x => x && x.ok !== false && isFinite(x.t) && isFinite(x.h) && isFinite(x.hi));
  if (!ok.length) return null;
  const mean = k => ok.reduce((a, x) => a + x[k], 0) / ok.length;
  const hi = mean('hi');
  return { t: mean('t'), h: mean('h'), hi, level: levelOf(hi), n: ok.length };
}

// [[t, h, hi] or null] for each sensor, the small form that is saved with every reading.
function packSensors(list) {
  if (!Array.isArray(list)) return null;
  return list.map(x => (x && x.ok !== false && isFinite(x.t) && isFinite(x.h) && isFinite(x.hi)) ? [x.t, x.h, x.hi] : null);
}

// Keeps the three sensors and the average from the ESP32's /api answer.
function setSensors(r) {
  const list = Array.isArray(r.sensors) ? r.sensors : null;
  state.sensors = list;
  state.avg = r.avg || (list ? averageOf(list) : null);
  state.log = r.log || null;       // Google Sheet saving status from the ESP32
  state.espDangerSecs = r.danger ? r.danger.secs : null;   // seconds in Danger, counted by the ESP32
}

function mergeHistory(h) {
  if (!h || !h.t || !h.h || !h.t.length) return;
  const n = Math.min(h.t.length, h.h.length), nowMs = Date.now(), step = (h.interval || 10) * 1000;
  const firstMs = nowMs - (n - 1) * step;
  state.series = state.series.filter(p => p.ms < firstMs - 5000);
  for (let i = 0; i < n; i++) addReading(nowMs - (n - 1 - i) * step, h.t[i] / 10, h.h[i] / 10);
}

function setConn(kind, extra) {
  state.conn = kind;
  const dot = $('dot'), txt = $('connText');
  dot.className = 'dot';
  if (kind === 'live') { dot.classList.add('live'); txt.textContent = 'Live from ' + state.base.replace(/^https?:\/\//, ''); }
  else if (kind === 'connecting') { txt.textContent = 'Connecting…'; }
  else if (kind === 'offline') { dot.classList.add('off'); txt.textContent = 'Cannot reach the ESP32' + (extra ? ' (' + extra + ')' : '') + '. Retrying.'; }
  else if (kind === 'demo') { dot.classList.add('demo'); txt.textContent = 'Demo running (1 s = 1 min)'; }
  else { txt.textContent = extra || 'Not connected'; }
}

function explain(e) {
  if (location.protocol === 'https:') return 'this page is on https, which browsers block from http devices';
  return e && e.name === 'AbortError' ? 'timed out' : 'blocked or unreachable';
}

function schedulePoll() {
  clearTimeout(state.timer);
  state.timer = setTimeout(pollLoop, 10000);
}

async function pollLoop() {
  if (state.demo || !state.base) return;
  try {
    const r = await fetchJSON(state.base + '/api');
    addReading(Date.now(), r.t, r.h, r.hi, packSensors(r.sensors));
    setSensors(r);
    state.fails = 0; setConn('live'); saveSeries();
  } catch (e) {
    state.fails++;
    if (state.fails >= 2) setConn('offline', explain(e));
  }
  render(); schedulePoll();
}

async function connect() {
  stopDemo(true);
  const base = normBase($('addr').value);
  if (!base) { setConn('idle', 'Enter the ESP32 address first'); render(); return; }
  state.base = base;
  try { localStorage.setItem('hs_addr', $('addr').value.trim()); } catch (e) {}
  setConn('connecting');
  try {
    try { mergeHistory(await fetchJSON(base + '/history', 6000)); } catch (e) {}
    const cur = await fetchJSON(base + '/api');
    addReading(Date.now(), cur.t, cur.h, cur.hi, packSensors(cur.sensors));
    setSensors(cur);
    state.fails = 0; setConn('live'); saveSeries();
  } catch (e) { setConn('offline', explain(e)); }
  render(); schedulePoll();
}

// Demo
const smooth = s => s * s * (3 - 2 * s);
const SCEN = {
  wave:   m => { const e = smooth(clamp((m + 15) / 75, 0, 1)); return { t: 29 + 8 * e, h: 70 - 20 * e }; },
  steady: m => ({ t: 28.5, h: 65 }),
  cool:   m => { const e = smooth(clamp((m + 15) / 60, 0, 1)); return { t: 36 - 7 * e, h: 50 + 15 * e }; }
};
const noise = a => (Math.random() * 2 - 1) * a;
// Demo sensors: right, up, left. The offsets add up to zero, so the average follows the scenario.
const DEMO_SENSORS = [
  { name: 'Right', dt: 0.8,  dh: -2 },
  { name: 'Up',    dt: 1.2,  dh: -3 },
  { name: 'Left',  dt: -2.0, dh: 5 }
];

function startDemo() {
  clearTimeout(state.timer); state.base = ''; state.series = []; state.sensors = null; state.avg = null; state.log = null; state.espDangerSecs = null; state.dangerStart = null;
  const f = SCEN[$('scen').value], start = Date.now();
  const step = m => {
    const v = f(m);
    const list = DEMO_SENSORS.map((d, i) => {
      const t = v.t + d.dt + noise(0.12), h = clamp(v.h + d.dh + noise(0.6), 0, 100), hi = heatIndexC(t, h);
      return { id: i + 1, name: d.name, ok: true, t, h, hi, level: levelOf(hi) };
    });
    const avg = averageOf(list);
    addReading(start + m * 60000, avg.t, avg.h, avg.hi, packSensors(list));
    state.sensors = list; state.avg = avg;
  };
  for (let k = 0; k < 90; k++) step(-15 + k / 6);
  const d = { simMin: 0, id: 0 };
  d.id = setInterval(() => {
    for (let k = 0; k < 6; k++) { d.simMin += 1 / 6; step(d.simMin); }
    if (d.simMin > 150) stopDemo(false);
    render();
  }, 1000);
  state.demo = d;
  setConn('demo'); $('demoBtn').textContent = 'Stop demo';
  render();
}

function stopDemo(clearSeries) {
  if (state.demo) { clearInterval(state.demo.id); state.demo = null; if (clearSeries) { state.series = []; state.sensors = null; state.avg = null; state.log = null; } }
  $('demoBtn').textContent = 'Start demo';
  if (state.conn === 'demo') setConn('idle');
}

// Sound
function beep(times) {
  if (!state.audio || !state.alertsOn) return;
  const ctx = state.audio;
  for (let i = 0; i < times; i++) {
    const o = ctx.createOscillator(), g = ctx.createGain();
    o.frequency.value = 880; o.connect(g); g.connect(ctx.destination);
    const t0 = ctx.currentTime + i * 0.35;
    g.gain.setValueAtTime(0.0001, t0); g.gain.exponentialRampToValueAtTime(0.25, t0 + 0.02); g.gain.exponentialRampToValueAtTime(0.0001, t0 + 0.2);
    o.start(t0); o.stop(t0 + 0.22);
  }
}

// Alerts on this device
let sirenTimer = null;

function sirenOnce() {
  if (!state.alertsOn) return;
  if (state.audio) {
    const ctx = state.audio, t0 = ctx.currentTime;
    const o = ctx.createOscillator(), g = ctx.createGain();
    o.type = 'square';
    o.frequency.setValueAtTime(650, t0);
    o.frequency.linearRampToValueAtTime(1250, t0 + 0.6);
    o.frequency.linearRampToValueAtTime(650, t0 + 1.2);
    g.gain.setValueAtTime(0.0001, t0);
    g.gain.exponentialRampToValueAtTime(0.3, t0 + 0.05);
    g.gain.setValueAtTime(0.3, t0 + 1.1);
    g.gain.exponentialRampToValueAtTime(0.0001, t0 + 1.2);
    o.connect(g); g.connect(ctx.destination);
    o.start(t0); o.stop(t0 + 1.25);
  }
  if (navigator.vibrate) navigator.vibrate([400, 100, 400, 100, 400]);
}
function stopSiren() {
  if (!sirenTimer) return;
  clearInterval(sirenTimer);
  sirenTimer = null;
  if (navigator.vibrate) navigator.vibrate(0);
}

function startSiren() {
  stopSiren();
  sirenOnce();
  sirenTimer = setInterval(sirenOnce, 1500);
}

function showOverlay(title, body) {
  $('ovlT').textContent = title;
  $('ovlB').textContent = body;
  $('ovl').hidden = false;
  $('ovlX').focus();
  startSiren();
}

function hideOverlay() {
  $('ovl').hidden = true;
  stopSiren();
}

// A notification in the phone or computer's notification bar. Browsers only allow this on secure pages
// (https, or localhost). Android Chrome also needs a service worker (sw.js, registered below) to show it.
async function notify(title, body) {
  try {
    if (!window.isSecureContext || !('Notification' in window) || Notification.permission !== 'granted') return false;
    const opts = { body: body, tag: 'heatsense', renotify: true, requireInteraction: true, vibrate: [300, 150, 300] };
    if (navigator.serviceWorker) {
      const reg = await navigator.serviceWorker.getRegistration();
      if (reg && reg.active) { await reg.showNotification(title, opts); return true; }
    }
    new Notification(title, opts);
    return true;
  } catch (e) { return false; }
}

function notifyStatus() {
  const el = $('notifStat'), btn = $('notifOn');
  if (!el) return;
  btn.hidden = true;
  if (!('Notification' in window)) el.textContent = 'This browser cannot show device notifications.';
  else if (!window.isSecureContext) el.textContent = 'Device notifications are blocked because this page is on http. They work when the page is opened over https or localhost.';
  else if (Notification.permission === 'granted') el.textContent = 'Device notifications are on. Danger alerts will also appear in the notification bar.';
  else if (Notification.permission === 'denied') el.textContent = 'Device notifications are blocked. Allow notifications for this site in the browser settings.';
  else { el.textContent = 'Device notifications are off.'; btn.hidden = false; }
}

if (window.isSecureContext && 'serviceWorker' in navigator) navigator.serviceWorker.register('sw.js').catch(() => {});

function dangerText(A) {
  return 'Heat index ' + A.curHI.toFixed(1) + '°C (' + LEVELS[A.level].name + '). ' + DANGER_TIPS[A.level >= 4 ? 4 : 3];
}

// Heat is building but not dangerous yet
function earlyWarningAlert(A) {
  if (state.alertsOn) {
    beep(2);
    if (navigator.vibrate) navigator.vibrate([300, 150, 300]);
  }
  notify('HeatSense: Early warning, heat is building', describe(A));
}

// The notice at the top of the page. It works on any page, unlike the system notification,
// which browsers only allow on secure (https) pages.
function showNotice(head, tips) {
  const box = $('noticeText');
  box.textContent = '';
  const h = document.createElement('strong');
  h.textContent = head;
  box.appendChild(h);
  if (tips) {
    const t = document.createElement('span');
    t.className = 'notice-tips';
    t.textContent = tips;
    box.appendChild(t);
    const src = document.createElement('small');
    src.textContent = 'Based on PAGASA and DOH guidance.';
    box.appendChild(src);
  }
  $('notice').hidden = false;
}

function hideNotice() {
  $('notice').hidden = true;
}

// Short alert, every time the heat index reaches Danger: 3 beeps and a notice, no alarm screen
function shortDangerAlert(A) {
  if (state.alertsOn) {
    beep(3);
    if (navigator.vibrate) navigator.vibrate([300, 150, 300]);
  }
  showNotice('Heat index ' + A.curHI.toFixed(1) + '°C: ' + LEVELS[A.level].name, DANGER_TIPS[A.level >= 4 ? 4 : 3]);
  notify('HeatSense: ' + LEVELS[A.level].name + ' heat index', dangerText(A));
}

// Full alarm: the flashing red and black screen with the siren
function fullDangerAlert(A) {
  state.testing = false;
  state.fullAlert = true;
  hideNotice();
  showOverlay('Heat index is dangerous', dangerText(A) + ' It has stayed in the Danger range for 2 minutes.');
  notify('HeatSense: Still in Danger', dangerText(A));
}

function updateEnableBar() { $('enableBar').hidden = !(state.alertsOn && !state.audioReady); }

// Browsers only allow sound and vibration after the person has touched the page once.
function unlockAudio() {
  if (!state.alertsOn) return;
  try {
    state.audio = state.audio || new (window.AudioContext || window.webkitAudioContext)();
    if (state.audio.state === 'suspended') state.audio.resume();
    state.audioReady = true;
  } catch (e) {}
  if (navigator.vibrate) navigator.vibrate(1);
  try { if (window.isSecureContext && 'Notification' in window && Notification.permission === 'default') Notification.requestPermission().then(notifyStatus); } catch (e) {}
  updateEnableBar();
}

// Drawing
const SC_MIN = 24, SC_MAX = 56;
const pct = v => clamp((v - SC_MIN) / (SC_MAX - SC_MIN), 0, 1) * 100;

function buildRuler() {
  const b = [SC_MIN, 27, 33, 42, 52, SC_MAX];
  $('track').innerHTML = b.slice(0, -1).map((v, i) =>
    '<div class="seg" style="width:' + ((b[i + 1] - v) / (SC_MAX - SC_MIN) * 100) + '%;background:var(--l' + i + ')"></div>').join('');
  $('ticks').innerHTML = [27, 33, 42, 52].map(v => '<span style="left:' + pct(v) + '%">' + v + '</span>').join('');
  $('legend').innerHTML = LEVELS.map((l, i) => '<li><i style="background:var(--l' + i + ')"></i>' + l.name + ' ' + l.range + '</li>').join('');
}

function placeMark(stem, lab, value, text) {
  const left = pct(value);
  stem.style.left = left + '%'; lab.style.left = clamp(left, 8, 92) + '%'; lab.textContent = text;
  stem.hidden = false; lab.hidden = false;
}

function drawChart(A) {
  const cv = $('chart'), ctx = cv.getContext('2d');
  const dpr = window.devicePixelRatio || 1, W = cv.clientWidth, H = cv.clientHeight;
  if (!W || !H) return;
  if (cv.width !== Math.round(W * dpr) || cv.height !== Math.round(H * dpr)) { cv.width = Math.round(W * dpr); cv.height = Math.round(H * dpr); }
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0); ctx.clearRect(0, 0, W, H);
  const css = getComputedStyle(document.documentElement), col = n => css.getPropertyValue(n).trim();
  const ink = col('--ink'), muted = col('--muted'), line = col('--line');
  ctx.font = '12px ' + getComputedStyle(document.body).fontFamily;
  const s = state.series;
  if (!s.length) { ctx.fillStyle = muted; ctx.fillText('No readings yet.', 16, 30); return; }
  const nowM = s[s.length - 1].m, span = nowM - s[0].m;
  const past = clamp(span, 10, 60), fut = (A && A.ready) ? 60 : 0;
  const t0 = nowM - past, t1 = nowM + fut;
  const pts = s.filter(p => p.m >= t0);
  const L = 46, R = 14, T = 14, B = 28, pw = W - L - R, ph = H - T - B;
  let lo = Infinity, hi = -Infinity;
  for (const p of pts) { lo = Math.min(lo, p.hi, p.t); hi = Math.max(hi, p.hi, p.t); }
  const fcs = [];
  if (fut) { for (let h = 0; h <= fut; h += 2) fcs.push(predict(A.model, h)); for (const f of fcs) { lo = Math.min(lo, f.lo); hi = Math.max(hi, f.hi); } }
  lo = Math.floor(lo - 2); hi = Math.ceil(hi + 2);
  if (hi - lo < 12) { const mid = (hi + lo) / 2; lo = Math.floor(mid - 6); hi = Math.ceil(mid + 6); }
  const X = m => L + (m - t0) / (t1 - t0) * pw, Y = v => T + (1 - (v - lo) / (hi - lo)) * ph;

  for (let i = 0; i < LEVELS.length; i++) {
    const a = i === 0 ? lo : Math.max(lo, LEVELS[i].min), b = i === LEVELS.length - 1 ? hi : Math.min(hi, LEVELS[i + 1].min);
    if (b > a) { ctx.globalAlpha = 0.14; ctx.fillStyle = col('--l' + i); ctx.fillRect(L, Y(b), pw, Y(a) - Y(b)); ctx.globalAlpha = 1; }
  }
  ctx.strokeStyle = line; ctx.fillStyle = muted; ctx.lineWidth = 1; ctx.textAlign = 'right'; ctx.textBaseline = 'middle';
  const stepY = (hi - lo) > 24 ? 6 : (hi - lo) > 12 ? 3 : 2;
  for (let v = Math.ceil(lo / stepY) * stepY; v <= hi; v += stepY) {
    ctx.beginPath(); ctx.moveTo(L, Y(v)); ctx.lineTo(L + pw, Y(v)); ctx.globalAlpha = 0.6; ctx.stroke(); ctx.globalAlpha = 1;
    ctx.fillText(v + '°', L - 8, Y(v));
  }
  ctx.textAlign = 'center'; ctx.textBaseline = 'top';
  for (const k of [-60, -45, -30, -15, 0, 15, 30, 45, 60]) {
    const m = nowM + k;
    if (m < t0 - 1e-6 || m > t1 + 1e-6) continue;
    ctx.fillText(k === 0 ? 'now' : (k > 0 ? '+' + k : '' + k), X(m), T + ph + 8);
  }
  const path = key => { ctx.beginPath(); pts.forEach((p, i) => { const x = X(p.m), y = Y(p[key]); i ? ctx.lineTo(x, y) : ctx.moveTo(x, y); }); ctx.stroke(); };
  ctx.lineJoin = 'round';
  ctx.strokeStyle = muted; ctx.lineWidth = 1.2; path('t');
  ctx.strokeStyle = ink; ctx.lineWidth = 2.2; path('hi');
  if (fut) {
    ctx.beginPath();
    fcs.forEach((f, i) => { const x = X(nowM + f.h), y = Y(f.hi); i ? ctx.lineTo(x, y) : ctx.moveTo(x, y); });
    for (let i = fcs.length - 1; i >= 0; i--) ctx.lineTo(X(nowM + fcs[i].h), Y(fcs[i].lo));
    ctx.closePath(); ctx.globalAlpha = 0.14; ctx.fillStyle = ink; ctx.fill(); ctx.globalAlpha = 1;
    ctx.setLineDash([6, 5]); ctx.strokeStyle = ink; ctx.lineWidth = 2;
    ctx.beginPath(); fcs.forEach((f, i) => { const x = X(nowM + f.h), y = Y(f.v); i ? ctx.lineTo(x, y) : ctx.moveTo(x, y); }); ctx.stroke(); ctx.setLineDash([]);
  }
  ctx.setLineDash([2, 4]); ctx.strokeStyle = muted; ctx.lineWidth = 1;
  ctx.beginPath(); ctx.moveTo(X(nowM), T); ctx.lineTo(X(nowM), T + ph); ctx.stroke(); ctx.setLineDash([]);
  const lp = pts[pts.length - 1]; ctx.fillStyle = ink; ctx.beginPath(); ctx.arc(X(lp.m), Y(lp.hi), 4, 0, 6.2832); ctx.fill();
  ctx.textAlign = 'left'; ctx.textBaseline = 'middle'; ctx.fillStyle = ink;
  const lg = (x, y, dash, w, c, txt) => { ctx.setLineDash(dash); ctx.strokeStyle = c; ctx.lineWidth = w; ctx.beginPath(); ctx.moveTo(x, y); ctx.lineTo(x + 22, y); ctx.stroke(); ctx.setLineDash([]); ctx.fillStyle = ink; ctx.fillText(txt, x + 28, y); };
  lg(L + 10, T + 12, [], 2.2, ink, 'Heat index'); lg(L + 110, T + 12, [6, 5], 2, ink, 'Forecast'); lg(L + 200, T + 12, [], 1.2, muted, 'Temperature');
}

// Sensor cards
const esc = v => String(v).replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));

function senCard(title, sub, d, isAvg) {
  const ok = !!d && d.ok !== false && isFinite(d.t) && isFinite(d.h) && isFinite(d.hi);
  const lv = ok ? clamp(d.level != null ? d.level : levelOf(d.hi), 0, 4) : 0;
  const head = '<div class="sen-h"><span class="sen-t">' + esc(title) + '</span><span class="sen-p">' + esc(sub) + '</span></div>';
  if (!ok) return '<div class="sen' + (isAvg ? ' avg' : '') + '">' + head + '<p class="none">No reading. Check the wiring.</p></div>';
  return '<div class="sen' + (isAvg ? ' avg' : '') + '" style="--lvl:var(--l' + lv + ')">' + head +
    '<div class="sen-r"><span>Temperature</span><b>' + d.t.toFixed(1) + '°C</b></div>' +
    '<div class="sen-r"><span>Humidity</span><b>' + d.h.toFixed(0) + '%</b></div>' +
    '<div class="sen-r"><span>Heat index</span><b>' + d.hi.toFixed(1) + '°C</b></div>' +
    '<span class="chip">' + LEVELS[lv].name + '</span></div>';
}

function renderSensors(stale) {
  const sec = $('senSec'), list = state.sensors;
  if (!list || !list.length) { sec.hidden = true; return; }
  const total = list.length, n = state.avg ? (state.avg.n || total) : 0;
  const avgSub = n === total ? 'all ' + total + ' sensors' : n + ' of ' + total + ' sensors';
  $('sengrid').innerHTML =
    list.map((d, i) => senCard('Sensor ' + (d.id || i + 1), d.name || '', d, false)).join('') +
    senCard('Average', avgSub, state.avg, true);
  $('sengrid').classList.toggle('stale', !!stale);
  sec.hidden = false;
}

// Shows whether the ESP32 is saving the readings to the Google Sheet.
function renderLog() {
  const p = $('logStat'), L = state.log;
  if (!L || !L.on || state.demo) { p.hidden = true; $('logSet').hidden = true; return; }
  const ago = sec => sec < 90 ? Math.round(sec) + ' sec' : fmtMin(sec / 60);
  let cls = 'dot', txt;
  if (L.fails > 0) {
    cls += ' off';
    txt = 'Google Sheet: could not save (' + L.fails + (L.fails === 1 ? ' try' : ' tries') + ' failed). Check the internet and the script link.' +
          (L.pending ? ' ' + L.pending + ' rows are waiting.' : '');
  } else if (L.last < 0) {
    txt = 'Google Sheet: waiting for the first save (one row every minute).';
  } else {
    cls += ' live';
    txt = 'Google Sheet: last saved ' + ago(L.last) + ' ago' + (L.pending ? ', ' + L.pending + ' waiting' : '') + '. One row is saved every minute.';
  }
  $('logDot').className = cls;
  $('logText').textContent = txt;
  p.hidden = false;
  $('logSet').hidden = false;
}

// Render
function render() {
  const series = state.series;
  const stale = !state.demo && series.length && (Date.now() - series[series.length - 1].ms) > 2 * 60 * 1000;

  renderSensors(stale);
  renderLog();

  const A = series.length ? assess(series) : null;
  if (!A) {
    renderEmpty();
    return;
  }
  renderHero(A, series[series.length - 1], stale);
  renderForecast(A);
  renderAdvice(A);
  checkAlerts(A, series);
  drawChart(A);
}

// Nothing to show yet
function renderEmpty() {
  $('hero').style.setProperty('--lvl', 'var(--line)');
  $('levelName').textContent = 'Waiting for data';
  $('tier').hidden = true;
  $('hiNow').textContent = '--';
  for (const id of ['stemNow', 'labNow', 'stemFc', 'labFc']) $(id).hidden = true;
  for (const id of ['roT', 'roH', 'roHI', 'roU']) $(id).textContent = '--';
  drawChart(null);
}

// Big reading, headline, scale markers and the readings strip
function renderHero(A, last, stale) {
  $('hero').style.setProperty('--lvl', 'var(--l' + A.level + ')');
  $('levelName').textContent = LEVELS[A.level].name;

  const tierText = { watch: 'Watch', warning: 'Early warning', danger: 'Danger now' }[A.tier];
  $('tier').hidden = !tierText;
  $('tier').textContent = tierText || '';

  const staleNote = stale ? 'No new reading for over 2 minutes, so this may be out of date. ' : '';
  $('headline').textContent = staleNote + describe(A);
  $('hiNow').textContent = A.curHI.toFixed(1);

  placeMark($('stemNow'), $('labNow'), A.curHI, 'Now ' + A.curHI.toFixed(1));
  if (A.ready) {
    placeMark($('stemFc'), $('labFc'), A.preds[1].v, 'In 30 min ' + A.preds[1].v.toFixed(1));
  } else {
    $('stemFc').hidden = true;
    $('labFc').hidden = true;
  }

  $('roT').textContent = last.t.toFixed(1) + '°C';
  $('roH').textContent = last.h.toFixed(0) + '%';
  $('roHI').textContent = A.curHI.toFixed(1) + '°C';
  $('roU').textContent = state.demo ? 'demo' : new Date(last.ms).toLocaleTimeString();

  state.titleBase = A.curHI.toFixed(1) + '°C ' + LEVELS[A.level].name + ' | HeatSense';
  document.title = state.titleBase;
}

// The 15, 30 and 60 minute cards, then trend, time to danger and confidence
function renderForecast(A) {
  ['15', '30', '60'].forEach((minutes, i) => {
    const p = A.preds[i];
    const chip = $('c' + minutes);
    if (!p) {
      $('f' + minutes).textContent = '--';
      $('r' + minutes).innerHTML = '&nbsp;';
      chip.hidden = true;
      return;
    }
    const level = levelOf(p.v);
    $('f' + minutes).textContent = p.v.toFixed(1) + '°C';
    $('r' + minutes).textContent = 'range ' + p.lo.toFixed(1) + ' to ' + p.hi.toFixed(1);
    chip.hidden = false;
    chip.textContent = LEVELS[level].name;
    chip.style.setProperty('--lvl', 'var(--l' + level + ')');
  });

  $('fcSub').textContent = A.ready
    ? 'Forecast heat index, with the level it would fall in.'
    : 'The forecast appears after about 4 minutes of readings.';

  let trend = 'Learning';
  if (A.ready) {
    const change = Math.abs(A.slope10).toFixed(1) + '°C per 10 minutes';
    trend = Math.abs(A.slope10) < 0.05 ? 'Steady' : (A.slope10 > 0 ? 'Rising ' : 'Falling ') + change;
  }
  $('fTrend').textContent = trend;

  let danger = 'Learning';
  if (A.ready) {
    if (A.level >= 3) danger = 'Already in the Danger range';
    else if (A.tDanger === null) danger = 'Not expected within 3 hours';
    else danger = 'About ' + fmtMin(A.tDanger);
  }
  $('fDanger').textContent = danger;
  $('fConf').textContent = A.confidence;
}

// "What to do" list, based on the worse of now and 30 minutes ahead
function renderAdvice(A) {
  const level = A.ready ? Math.max(A.level, levelOf(A.preds[1].v)) : A.level;
  $('advice').innerHTML = ADVICE[level].map(text => '<li>' + text + '</li>').join('');
}

// After the heat index drops below Danger, the full alarm stays on a little longer (like the buzzer).
function endFullAlert(nowMs) {
  if (state.testing) return;
  if (!state.fullAlert) {
    hideOverlay();
    return;
  }
  if (state.dangerEndedAt === null) state.dangerEndedAt = nowMs;
  if (nowMs - state.dangerEndedAt >= FULL_ALERT_HOLD_MS) {
    state.fullAlert = false;
    state.dangerEndedAt = null;
    hideOverlay();
  }
}

// The 2 minutes are counted in real time (the clock of this device), never from the saved readings.
// When the ESP32 reports how long it has been in Danger, we follow it, so the phone and the buzzer agree.
// In the demo (no ESP32) the count simply starts when this page first sees Danger.
function updateDangerClock() {
  const esp = state.espDangerSecs;
  if (esp !== null && esp >= 0) state.dangerStart = Date.now() - esp * 1000;
  else if (state.dangerStart === null) state.dangerStart = Date.now();
}

function checkFullAlert(A) {
  if (state.fullAlert || state.dangerStart === null) return;
  if (Date.now() - state.dangerStart >= FULL_ALERT_AFTER_MS) fullDangerAlert(A);
}

// Decide which alert to give on this device
function checkAlerts(A, series) {
  const rank = A.tier === 'danger' ? (A.level >= 4 ? 4 : 3) : { normal: 0, watch: 1, warning: 2 }[A.tier];
  state.lastA = A;

  if (A.tier === 'danger') {
    if (state.lastRank < 3) shortDangerAlert(A);       // it just reached Danger
    state.dangerEndedAt = null;
    updateDangerClock();
    checkFullAlert(A);
  } else {
    state.dangerStart = null;                          // it went down: the 2 minutes start over
    if (rank > state.lastRank && rank >= 2) earlyWarningAlert(A);
    hideNotice();
    endFullAlert(Date.now());
  }
  state.lastRank = rank;
}

// Once a second, so the full alert comes at exactly 2 minutes and not at the next reading
setInterval(() => {
  if (state.lastA && state.dangerStart !== null && (state.demo || state.fails === 0)) checkFullAlert(state.lastA);
}, 1000);

// Setup
buildRuler();
try { $('addr').value = localStorage.getItem('hs_addr') || ''; } catch (e) {}
loadSeries();
$('connForm').addEventListener('submit', e => { e.preventDefault(); connect(); });
$('demoBtn').addEventListener('click', () => { if (state.demo) { stopDemo(true); render(); } else startDemo(); });
$('snd').addEventListener('change', e => {
  state.alertsOn = e.target.checked;
  if (state.alertsOn) unlockAudio(); else stopSiren();
  updateEnableBar();
});
['pointerdown', 'keydown', 'touchstart'].forEach(ev => window.addEventListener(ev, unlockAudio, { once: true, passive: true }));
$('noticeX').addEventListener('click', hideNotice);
$('notifOn').addEventListener('click', () => {
  try { Notification.requestPermission().then(notifyStatus); } catch (e) {}
});
$('testNotif').addEventListener('click', async () => {
  const ok = await notify('HeatSense: Test notification', 'This is only a test. A real alert shows the heat index and what to do.');
  if (!ok) { notifyStatus(); showNotice('Device notification not sent', $('notifStat').textContent); }
});
notifyStatus();
$('ovlX').addEventListener('click', () => { state.testing = false; hideOverlay(); });
$('testAlert').addEventListener('click', () => {
  state.testing = true;
  showOverlay('Test alert', 'This is only a test of the alarm on this device. A real alert shows the heat index here.');
});
let flip = false;
setInterval(() => {
  flip = !flip;
  document.title = (state.lastRank >= 3 && flip ? '!! DANGER !! ' : '') + (state.titleBase || 'HeatSense');
}, 1000);
updateEnableBar();
if (window.ResizeObserver) new ResizeObserver(() => drawChart(state.series.length ? assess(state.series) : null)).observe($('chart'));

// When the ESP32 itself serves this page (for example http://192.168.4.1), connect to it automatically.
async function runsOnEsp32() {
  if (!/^https?:$/.test(location.protocol)) return false;
  try {
    const r = await fetch('/api?_=' + Date.now());
    const j = await r.json();
    return !!j && ('t' in j || 'error' in j);
  } catch (e) { return false; }
}
render();
runsOnEsp32().then(onEsp => {
  if (onEsp) { $('addr').value = location.host; connect(); }
  else if ($('addr').value) connect();
});
</script>
</body>
</html>
)HW";
