#pragma once

#include <Arduino.h>

static const char kIndexHtml[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="pl">
<head>
  <meta charset="utf-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1" />
  <title>light_dimmer</title>
  <link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Ccircle cx='16' cy='16' r='12' fill='%23f59e0b'/%3E%3Cpath d='M16 4a12 12 0 0 1 0 24z' fill='%2338bdf8'/%3E%3C/svg%3E" />
  <style>
    :root {
      color-scheme: dark;
      --bg: #0f1117;
      --card: #181b24;
      --card-2: #202532;
      --border: #2c3345;
      --text: #eef1f6;
      --muted: #9aa3b2;
      --warm: #f59e0b;
      --cool: #38bdf8;
      --accent: #3b82f6;
      --ok: #22c55e;
      --err: #ef4444;
    }
    * { box-sizing: border-box; }
    body {
      margin: 0;
      padding: 14px;
      font-family: system-ui, -apple-system, Segoe UI, Roboto, sans-serif;
      background: var(--bg);
      color: var(--text);
      line-height: 1.4;
    }
    .wrap { max-width: 960px; margin: 0 auto; display: flex; flex-direction: column; gap: 14px; }
    header {
      display: flex; flex-wrap: wrap; align-items: center; justify-content: space-between;
      gap: 10px; padding: 10px 14px; background: var(--card); border: 1px solid var(--border); border-radius: 12px;
    }
    .brand { display: flex; align-items: baseline; gap: 10px; }
    .brand h1 { margin: 0; font-size: 18px; letter-spacing: 0.2px; }
    .meta { display: flex; flex-wrap: wrap; align-items: center; gap: 10px; font-size: 13px; color: var(--muted); }
    .badge {
      padding: 3px 8px; border-radius: 999px; background: var(--card-2); border: 1px solid var(--border);
      font-variant-numeric: tabular-nums;
    }
    .badge.ok { color: var(--ok); border-color: rgba(34,197,94,0.35); }
    .badge.warn { color: var(--warm); border-color: rgba(245,158,11,0.35); }
    a.nav-link {
      color: var(--cool); text-decoration: none; font-size: 13px; padding: 3px 8px;
      border-radius: 8px; border: 1px solid var(--border); background: var(--card-2);
    }
    a.nav-link:hover { border-color: var(--cool); }
    .lang-switch {
      display: inline-flex; align-items: center; gap: 2px;
      padding: 2px; border-radius: 8px;
      background: var(--card-2); border: 1px solid var(--border);
    }
    .lang-btn {
      display: inline-flex; align-items: center; gap: 5px;
      padding: 3px 7px; border: 1px solid transparent; border-radius: 6px;
      background: transparent; color: var(--muted); font-size: 12px; font-weight: 500;
      line-height: 1; cursor: pointer;
    }
    .lang-btn:hover { color: var(--text); border-color: transparent; background: rgba(255,255,255,0.05); }
    .lang-btn.active {
      background: var(--accent); border-color: var(--accent); color: #fff; font-weight: 600;
    }
    .flag-ico {
      width: 18px; height: 12px; border-radius: 2px; display: block; flex-shrink: 0;
      box-shadow: 0 0 0 1px rgba(255,255,255,0.18);
    }
    .card {
      background: var(--card); border: 1px solid var(--border); border-radius: 12px;
      padding: 14px; display: flex; flex-direction: column; gap: 12px;
    }
    .card-head {
      display: flex; flex-wrap: wrap; align-items: center; justify-content: space-between; gap: 8px;
    }
    .card-head h2 { margin: 0; font-size: 15px; font-weight: 600; }
    .card-sub { margin: 2px 0 0; font-size: 12px; color: var(--muted); }
    .btn-group { display: flex; flex-wrap: wrap; align-items: center; gap: 6px; }
    .group-lbl { font-size: 12px; color: var(--muted); margin-right: 2px; }
    button {
      font: inherit; font-size: 13px; padding: 7px 12px; border-radius: 8px;
      border: 1px solid var(--border); background: var(--card-2); color: var(--text);
      cursor: pointer; transition: 0.15s border-color, 0.15s background;
    }
    button:hover { border-color: #4b556d; }
    button:disabled { opacity: 0.35; cursor: not-allowed; }
    button.active { background: var(--accent); border-color: var(--accent); color: #fff; font-weight: 600; }
    button.primary { background: var(--ok); border-color: var(--ok); color: #052e16; font-weight: 600; }
    button.danger { color: #fca5a5; border-color: rgba(239,68,68,0.4); }
    button.sm { padding: 5px 9px; font-size: 12px; }
    button.xs { padding: 4px 7px; font-size: 11px; min-height: 30px; line-height: 1; }
    button.active-warm {
      border-color: var(--warm); color: var(--warm);
      background: rgba(245,158,11,0.14); font-weight: 600;
    }
    button.active-cool {
      border-color: var(--cool); color: var(--cool);
      background: rgba(56,189,248,0.14); font-weight: 600;
    }
    .kel-ctrl { display: inline-flex; align-items: center; gap: 4px; }
    .cell-bri input[type="number"] { width: 64px; }
    .cell-kel input[type="number"] { width: 76px; }
    .row-actions { display: inline-flex; align-items: center; gap: 4px; }
    .cell-offset span { margin-left: 5px; color: var(--muted); }
    .metrics {
      display: grid; grid-template-columns: repeat(auto-fit, minmax(130px, 1fr)); gap: 8px;
    }
    .metric {
      background: var(--card-2); border: 1px solid var(--border); border-radius: 10px;
      padding: 8px 10px;
    }
    .metric .lbl { font-size: 11px; color: var(--muted); text-transform: uppercase; letter-spacing: 0.4px; }
    .metric .val { font-size: 18px; font-weight: 700; font-variant-numeric: tabular-nums; margin-top: 2px; }
    .val.warm { color: var(--warm); }
    .val.cool { color: var(--cool); }
    #manualPanel {
      border-top: 1px solid var(--border); padding-top: 12px;
      display: flex; flex-direction: column; gap: 10px;
    }
    .hidden { display: none !important; }
    .slider-row { display: flex; flex-direction: column; gap: 4px; }
    .slider-top { display: flex; justify-content: space-between; font-size: 13px; }
    .slider-top b { font-variant-numeric: tabular-nums; }
    input[type="range"] { width: 100%; accent-color: var(--accent); cursor: pointer; }
    #brightnessRange { accent-color: var(--cool); }
    #kelvinRange { accent-color: var(--warm); }
    .canvas-wrap {
      width: 100%; position: relative; background: #12151e; border: 1px solid var(--border);
      border-radius: 10px; overflow: hidden;
    }
    canvas { display: block; width: 100%; height: 270px; cursor: pointer; }
    .legend {
      display: flex; flex-wrap: wrap; gap: 14px; font-size: 12px; color: var(--muted);
    }
    .legend span { display: inline-flex; align-items: center; gap: 6px; }
    .dot { width: 10px; height: 3px; border-radius: 2px; display: inline-block; }
    .table-wrap { overflow-x: auto; }
    table { width: 100%; border-collapse: collapse; font-size: 13px; min-width: 560px; }
    th, td { padding: 7px 6px; border-bottom: 1px solid var(--border); text-align: left; }
    th { color: var(--muted); font-weight: 500; font-size: 12px; }
    tr.selected-row { background: rgba(59,130,246,0.16); }
    select, input[type="number"], input[type="time"], input[type="text"] {
      font: inherit; font-size: 13px; padding: 5px 8px; border-radius: 7px; min-height: 32px;
      border: 1px solid var(--border); background: #12151e; color: var(--text);
    }
    select:focus, input[type="number"]:focus, input[type="time"]:focus, input[type="text"]:focus {
      outline: 2px solid rgba(59,130,246,0.55); outline-offset: 0; border-color: var(--accent);
    }
    input[type="time"]::-webkit-calendar-picker-indicator {
      cursor: pointer; opacity: 0.85;
    }
    input[type="time"]::-webkit-calendar-picker-indicator:hover {
      opacity: 1;
    }
    input[type="number"] { width: 88px; }
    .res-cell { font-variant-numeric: tabular-nums; color: #cbd5e1; font-weight: 500; }
    .settings-grid {
      display: grid; grid-template-columns: repeat(4, minmax(0, 1fr)); gap: 10px;
    }
    .field { display: flex; flex-direction: column; gap: 4px; font-size: 12px; color: var(--muted); }
    .field input { width: 100%; color: var(--text); }
    @media (max-width: 780px) {
      .settings-grid { grid-template-columns: repeat(2, minmax(0, 1fr)); }
    }
    @media (max-width: 480px) {
      .settings-grid { grid-template-columns: 1fr; }
    }
    @media (max-width: 640px) {
      .table-wrap { overflow-x: visible; }
      table { min-width: 0; }
      thead { display: none; }
      #pointsBody { display: flex; flex-direction: column; gap: 10px; }
      #pointsBody tr {
        display: flex; flex-wrap: wrap; align-items: flex-end; gap: 8px 10px;
        background: var(--card-2); border: 1px solid var(--border);
        border-radius: 10px; padding: 10px;
      }
      #pointsBody tr.selected-row { border-color: var(--accent); background: rgba(59,130,246,0.12); }
      #pointsBody td {
        border: none; padding: 0; display: flex; flex-direction: column; gap: 3px; min-width: 0;
      }
      #pointsBody td::before {
        content: attr(data-label); font-size: 11px; color: var(--muted);
      }
      #pointsBody td.cell-anchor { flex: 1 1 140px; }
      #pointsBody td.cell-offset {
        flex: 1 1 130px; flex-direction: row; flex-wrap: wrap; align-items: center; gap: 6px;
      }
      #pointsBody td.cell-offset::before { flex-basis: 100%; }
      #pointsBody td.cell-offset span { margin-left: 0; }
      #pointsBody td.cell-bri, #pointsBody td.cell-kel { flex: 1 1 148px; }
      #pointsBody .kel-ctrl { width: 100%; }
      #pointsBody .kel-ctrl input[type="number"] { flex: 1 1 56px; width: auto; min-width: 52px; }
      #pointsBody td.res-cell {
        flex: 1 1 auto; flex-direction: row; align-items: center; gap: 6px;
        border-top: 1px solid var(--border); padding-top: 8px; min-height: 36px;
      }
      #pointsBody td.res-cell::before { content: attr(data-label) ': '; }
      #pointsBody td.cell-actions {
        flex: 0 0 auto; flex-direction: row; justify-content: flex-end; align-items: center;
        border-top: 1px solid var(--border); padding-top: 8px; min-height: 36px;
      }
      #pointsBody td.cell-actions::before { display: none; }
      #pointsBody select, #pointsBody input[type="number"], #pointsBody input[type="time"] {
        width: 100%; max-width: 100%;
      }
      #pointsBody td.cell-offset input[type="number"] { flex: 1 1 72px; width: auto; min-width: 0; }
    }
    #toast {
      position: fixed; bottom: 16px; right: 16px; padding: 10px 14px; border-radius: 10px;
      background: var(--card-2); border: 1px solid var(--border); font-size: 13px;
      box-shadow: 0 8px 24px rgba(0,0,0,0.4); opacity: 0; transform: translateY(8px);
      pointer-events: none; transition: 0.2s opacity, 0.2s transform; z-index: 20;
    }
    #toast.show { opacity: 1; transform: translateY(0); }
    #toast.ok { border-color: var(--ok); color: var(--ok); }
    #toast.err { border-color: var(--err); color: #fca5a5; }
    @media (max-width: 600px) {
      body { padding: 10px; }
      canvas { height: 220px; }
    }
  </style>
</head>
<body>
<div class="wrap">
  <header>
    <div class="brand">
      <h1>light_dimmer</h1>
      <span id="timeBadge" class="badge warn" data-i18n="ntpWaiting">Oczekiwanie na NTP...</span>
    </div>
    <div class="meta">
      <span id="rssiBadge" class="badge">Wi-Fi: -- dBm</span>
      <a id="navUpdate" class="nav-link" href="/update" data-i18n="navUpdate">Aktualizacja (/update)</a>
      <div class="lang-switch" role="group" aria-label="Language">
        <button id="langPl" type="button" class="lang-btn active" onclick="setLang('pl')" title="Polski">
          <svg class="flag-ico" viewBox="0 0 18 12" aria-hidden="true">
            <rect width="18" height="6" fill="#fff"/>
            <rect y="6" width="18" height="6" fill="#dc143c"/>
          </svg>
          <span>PL</span>
        </button>
        <button id="langEn" type="button" class="lang-btn" onclick="setLang('en')" title="English">
          <svg class="flag-ico" viewBox="0 0 18 12" aria-hidden="true">
            <rect width="18" height="12" fill="#012169"/>
            <path d="M0 0 L18 12 M18 0 L0 12" stroke="#fff" stroke-width="2.4"/>
            <path d="M0 0 L18 12 M18 0 L0 12" stroke="#c8102e" stroke-width="1.2"/>
            <path d="M9 0 V12 M0 6 H18" stroke="#fff" stroke-width="3.6"/>
            <path d="M9 0 V12 M0 6 H18" stroke="#c8102e" stroke-width="2.0"/>
          </svg>
          <span>EN</span>
        </button>
      </div>
    </div>
  </header>

  <section class="card">
    <div class="card-head">
      <h2 data-i18n="liveTitle">Stan na żywo i tryb pracy</h2>
      <div class="btn-group">
        <button id="btnAuto" class="active" onclick="setMode(false)" data-i18n="btnAuto">Harmonogram (auto)</button>
        <button id="btnManual" onclick="setMode(true)" data-i18n="btnManual">Tryb ręczny (test / pomiary)</button>
      </div>
    </div>

    <div class="metrics">
      <div class="metric">
        <div class="lbl" data-i18n="lblBrightness">Jasność</div>
        <div id="mBri" class="val cool">--%</div>
      </div>
      <div class="metric">
        <div class="lbl" data-i18n="lblColor">Barwa</div>
        <div id="mKel" class="val warm">---- K</div>
      </div>
      <div class="metric">
        <div class="lbl" data-i18n="lblWarmPwm">Ciepły PWM (D23)</div>
        <div id="mWarm" class="val warm">--%</div>
      </div>
      <div class="metric">
        <div class="lbl" data-i18n="lblCoolPwm">Zimny PWM (D22)</div>
        <div id="mCool" class="val cool">--%</div>
      </div>
      <div class="metric">
        <div class="lbl" data-i18n="lblSunToday">Wschód / Zachód dziś</div>
        <div id="mSun" class="val" style="font-size:15px;">--:-- / --:--</div>
      </div>
    </div>

    <div id="manualPanel" class="hidden">
      <div class="slider-row">
        <div class="slider-top">
          <span data-i18n="lblBrightness">Jasność</span>
          <b id="lblBri">50%</b>
        </div>
        <input id="brightnessRange" type="range" min="0" max="100" step="1" value="50" />
      </div>
      <div class="slider-row">
        <div class="slider-top">
          <span data-i18n="lblColorTemp">Temperatura barwowa</span>
          <b id="lblKel">4500 K</b>
        </div>
        <input id="kelvinRange" type="range" min="2700" max="6000" step="10" value="4500" />
      </div>
      <div class="btn-group">
        <button id="presetWarm" class="sm" onclick="applyPreset(100, config.warmK)">100% Ciepły (2700 K)</button>
        <button id="presetMid" class="sm" onclick="applyPreset(100, Math.round((config.warmK + config.coolK) / 2))">50/50 (4350 K)</button>
        <button id="presetCool" class="sm" onclick="applyPreset(100, config.coolK)">100% Zimny (6000 K)</button>
        <button id="presetNight" class="sm" onclick="applyPreset(10, config.warmK)">Noc 10% (2700 K)</button>
        <button class="sm danger" onclick="applyPreset(0, config.warmK)" data-i18n="btnOff">Wyłącz</button>
      </div>
    </div>
  </section>

  <section class="card">
    <div class="card-head">
      <div>
        <h2 data-i18n="chartTitle">Wykres dobowy (24h)</h2>
        <p class="card-sub" data-i18n="chartSub">Jeden wspólny harmonogram na cały rok - przyciski zmieniają tylko podgląd daty.</p>
      </div>
      <div class="btn-group">
        <span class="group-lbl" data-i18n="previewLbl">Podgląd:</span>
        <button id="seasonToday" class="sm active" onclick="setSeason('today')" data-i18n="seasonToday">Dziś</button>
        <button id="seasonSummer" class="sm" onclick="setSeason('summer')" data-i18n="seasonSummer">Lato (21.06)</button>
        <button id="seasonWinter" class="sm" onclick="setSeason('winter')" data-i18n="seasonWinter">Zima (21.12)</button>
      </div>
    </div>

    <div class="canvas-wrap">
      <canvas id="chart"></canvas>
    </div>

    <div class="legend">
      <span><i class="dot" style="background:var(--cool);"></i><span data-i18n="legBri">Jasność (%)</span></span>
      <span><i class="dot" style="background:var(--warm);"></i><span data-i18n="legKel">Barwa (K)</span></span>
      <span><i class="dot" style="background:#a78bfa;"></i><span data-i18n="legSun">Wschód / zachód</span></span>
      <span id="legendNow"><i class="dot" style="background:var(--ok);"></i><span data-i18n="legNow">Teraz</span></span>
    </div>
  </section>

  <section class="card">
    <div class="card-head">
      <h2 data-i18n="pointsTitle">Punkty harmonogramu</h2>
      <div class="btn-group">
        <button class="sm" onclick="addPoint()" data-i18n="btnAddPt">+ Dodaj punkt</button>
        <button class="sm" onclick="sortPointsByTime()" data-i18n="btnSortPt">Sortuj wg czasu</button>
        <button class="sm primary" onclick="saveConfig()" data-i18n="btnSaveFlash">Zapisz w Flash</button>
        <button class="sm danger" onclick="restoreDefault()" data-i18n="btnResetDef">Przywróć domyślny</button>
      </div>
    </div>

    <div class="table-wrap">
      <table>
        <thead>
          <tr>
            <th data-i18n="thAnchor">Kotwica</th>
            <th data-i18n="thTimeOffset">Godzina / przesunięcie (min)</th>
            <th id="thBrightness">Jasność (60-100%)</th>
            <th id="thKelvin">Barwa (2700-6000 K)</th>
            <th data-i18n="thResolved">Wynik</th>
            <th></th>
          </tr>
        </thead>
        <tbody id="pointsBody"></tbody>
      </table>
    </div>
  </section>

  <section class="card">
    <div class="card-head">
      <div>
        <h2 data-i18n="settingsTitle">Ustawienia lokalizacji i paska</h2>
        <p class="card-sub" data-i18n="settingsSub">Barwy Min/Max K to fizyczna kalibracja diod paska (100% ciepły / 100% zimny). Docelową barwę dnia (np. 4500 K) ustaw w tabeli punktów wyżej.</p>
      </div>
      <button class="sm primary" onclick="saveSettings()" data-i18n="btnSaveSettings">Zapisz ustawienia</button>
    </div>

    <div class="settings-grid">
      <label class="field"><span data-i18n="fLat">Szerokość geograficzna (lat)</span>
        <input id="sLat" type="number" step="0.0001" min="-89" max="89" />
      </label>
      <label class="field"><span data-i18n="fLon">Długość geograficzna (lon)</span>
        <input id="sLon" type="number" step="0.0001" min="-180" max="180" />
      </label>
      <label class="field"><span data-i18n="fTz">Strefa czasowa (POSIX TZ)</span>
        <input id="sTz" type="text" />
      </label>
      <label class="field"><span data-i18n="fMaxPwr">Limit mocy (%)</span>
        <input id="sMaxPwr" type="number" step="1" min="10" max="100" />
      </label>
      <label class="field"><span data-i18n="fWarmK">Ciepłe diody paska (100% ciepły, K)</span>
        <input id="sWarmK" type="number" step="10" min="1800" max="5000" />
      </label>
      <label class="field"><span data-i18n="fCoolK">Zimne diody paska (100% zimny, K)</span>
        <input id="sCoolK" type="number" step="10" min="2000" max="9000" />
      </label>
      <label class="field"><span data-i18n="fMinBri">Min jasność harmonogramu (%)</span>
        <input id="sMinBri" type="number" step="1" min="0" max="99" />
      </label>
      <label class="field"><span data-i18n="fMaxBri">Max jasność harmonogramu (%)</span>
        <input id="sMaxBri" type="number" step="1" min="1" max="100" />
      </label>
    </div>
  </section>
</div>

<div id="toast"></div>

<script>
  const I18N = {
    pl: {
      ntpWaiting: 'Oczekiwanie na NTP...',
      disconnected: 'Brak połączenia',
      navUpdate: 'Aktualizacja (/update)',
      liveTitle: 'Stan na żywo i tryb pracy',
      btnAuto: 'Harmonogram (auto)',
      btnManual: 'Tryb ręczny (test / pomiary)',
      lblBrightness: 'Jasność',
      lblColor: 'Barwa',
      lblWarmPwm: 'Ciepły PWM (D23)',
      lblCoolPwm: 'Zimny PWM (D22)',
      lblSunToday: 'Wschód / Zachód dziś',
      lblColorTemp: 'Temperatura barwowa',
      presetWarm: '100% Ciepły',
      presetCool: '100% Zimny',
      presetNight: 'Noc 10%',
      btnOff: 'Wyłącz',
      chartTitle: 'Wykres dobowy (24h)',
      chartSub: 'Jeden wspólny harmonogram na cały rok - przyciski zmieniają tylko podgląd daty.',
      previewLbl: 'Podgląd:',
      seasonToday: 'Dziś',
      seasonSummer: 'Lato (21.06)',
      seasonWinter: 'Zima (21.12)',
      legBri: 'Jasność (%)',
      legKel: 'Barwa (K)',
      legSun: 'Wschód / zachód',
      legNow: 'Teraz',
      canvasSunrise: 'Wschód',
      canvasSunset: 'Zachód',
      canvasNow: 'Teraz',
      pointsTitle: 'Punkty harmonogramu',
      btnAddPt: '+ Dodaj punkt',
      btnSortPt: 'Sortuj wg czasu',
      btnSaveFlash: 'Zapisz w Flash',
      btnResetDef: 'Przywróć domyślny',
      thAnchor: 'Kotwica',
      thTimeOffset: 'Godzina / przesunięcie (min)',
      dlTimeOffset: 'Godzina / offset',
      thResolved: 'Wynik',
      optFixed: 'Stała godzina',
      optSunrise: 'Wschód słońca',
      optSunset: 'Zachód słońca',
      titleBriMin: 'Minimum harmonogramu',
      titleBriMax: 'Maksimum harmonogramu',
      titleKelMin: 'Minimum paska',
      titleKelMax: 'Maksimum paska',
      titleMoveUp: 'Przesuń wyżej',
      titleMoveDown: 'Przesuń niżej',
      titleRemove: 'Usuń',
      settingsTitle: 'Ustawienia lokalizacji i paska',
      settingsSub: 'Barwy Min/Max K to fizyczna kalibracja diod paska (100% ciepły / 100% zimny). Docelową barwę dnia (np. 4500 K) ustaw w tabeli punktów wyżej.',
      btnSaveSettings: 'Zapisz ustawienia',
      fLat: 'Szerokość geograficzna (lat)',
      fLon: 'Długość geograficzna (lon)',
      fTz: 'Strefa czasowa (POSIX TZ)',
      fMaxPwr: 'Limit mocy (%)',
      fWarmK: 'Ciepłe diody paska (100% ciepły, K)',
      fCoolK: 'Zimne diody paska (100% zimny, K)',
      fMinBri: 'Min jasność harmonogramu (%)',
      fMaxBri: 'Max jasność harmonogramu (%)',
      toastSorted: 'Posortowano punkty według czasu - kliknij Zapisz w Flash',
      toastMaxPts: 'Maksymalnie 16 punktów',
      toastMinPts: 'Zostaw co najmniej 1 punkt',
      toastRestored: 'Przywrócono domyślny harmonogram - kliknij Zapisz w Flash',
      toastSaved: 'Zapisano harmonogram w pamięci Flash',
      toastErr: 'Błąd: ',
      toastSaveErr: 'Błąd zapisu: '
    },
    en: {
      ntpWaiting: 'Waiting for NTP...',
      disconnected: 'Disconnected',
      navUpdate: 'Firmware (/update)',
      liveTitle: 'Live status & mode',
      btnAuto: 'Schedule (auto)',
      btnManual: 'Manual mode (test)',
      lblBrightness: 'Brightness',
      lblColor: 'Color temp',
      lblWarmPwm: 'Warm PWM (D23)',
      lblCoolPwm: 'Cool PWM (D22)',
      lblSunToday: 'Sunrise / Sunset today',
      lblColorTemp: 'Color temperature',
      presetWarm: '100% Warm',
      presetCool: '100% Cool',
      presetNight: 'Night 10%',
      btnOff: 'Turn off',
      chartTitle: 'Daily schedule (24h)',
      chartSub: 'One shared schedule for the whole year - buttons only switch the date preview.',
      previewLbl: 'Preview:',
      seasonToday: 'Today',
      seasonSummer: 'Summer (Jun 21)',
      seasonWinter: 'Winter (Dec 21)',
      legBri: 'Brightness (%)',
      legKel: 'Color temp (K)',
      legSun: 'Sunrise / sunset',
      legNow: 'Now',
      canvasSunrise: 'Sunrise',
      canvasSunset: 'Sunset',
      canvasNow: 'Now',
      pointsTitle: 'Schedule points',
      btnAddPt: '+ Add point',
      btnSortPt: 'Sort by time',
      btnSaveFlash: 'Save to Flash',
      btnResetDef: 'Reset defaults',
      thAnchor: 'Anchor',
      thTimeOffset: 'Time / offset (min)',
      dlTimeOffset: 'Time / offset',
      thResolved: 'Resolved',
      optFixed: 'Fixed time',
      optSunrise: 'Sunrise',
      optSunset: 'Sunset',
      titleBriMin: 'Schedule minimum',
      titleBriMax: 'Schedule maximum',
      titleKelMin: 'Strip minimum',
      titleKelMax: 'Strip maximum',
      titleMoveUp: 'Move up',
      titleMoveDown: 'Move down',
      titleRemove: 'Remove',
      settingsTitle: 'Location & LED strip settings',
      settingsSub: 'Min/Max K sets the physical LED strip calibration (100% warm / 100% cool). Set target daytime color temp (e.g. 4500 K) in the schedule table above.',
      btnSaveSettings: 'Save settings',
      fLat: 'Latitude (lat)',
      fLon: 'Longitude (lon)',
      fTz: 'Timezone (POSIX TZ)',
      fMaxPwr: 'Power limit (%)',
      fWarmK: 'Warm LEDs (100% warm, K)',
      fCoolK: 'Cool LEDs (100% cool, K)',
      fMinBri: 'Min schedule brightness (%)',
      fMaxBri: 'Max schedule brightness (%)',
      toastSorted: 'Points sorted by time - click Save to Flash',
      toastMaxPts: 'Maximum 16 points',
      toastMinPts: 'Keep at least 1 point',
      toastRestored: 'Default schedule restored - click Save to Flash',
      toastSaved: 'Schedule saved to Flash',
      toastErr: 'Error: ',
      toastSaveErr: 'Save error: '
    }
  };

  function detectInitialLang() {
    try {
      const q = new URLSearchParams(window.location.search).get('lang');
      if (q === 'pl' || q === 'en') return q;
    } catch (_) {}
    try {
      const saved = localStorage.getItem('ld_lang');
      if (saved === 'pl' || saved === 'en') return saved;
    } catch (_) {}
    return 'pl';
  }

  let currentLang = detectInitialLang();
  function t(key) {
    return (I18N[currentLang] && I18N[currentLang][key]) || I18N.pl[key] || key;
  }

  function applyLanguage(lang, rerender = true) {
    currentLang = (lang === 'en') ? 'en' : 'pl';
    document.documentElement.lang = currentLang;
    const btnPl = document.getElementById('langPl');
    const btnEn = document.getElementById('langEn');
    if (btnPl) btnPl.classList.toggle('active', currentLang === 'pl');
    if (btnEn) btnEn.classList.toggle('active', currentLang === 'en');
    document.querySelectorAll('[data-i18n]').forEach(el => {
      const key = el.getAttribute('data-i18n');
      if (key) el.textContent = t(key);
    });
    const tb = document.getElementById('timeBadge');
    if (tb && !statusData.timeSynced) {
      tb.textContent = t('ntpWaiting');
    }
    if (rerender) {
      syncSettingsUI();
      renderPoints();
      drawChart();
    }
  }

  function setLang(lang) {
    const valid = (lang === 'en') ? 'en' : 'pl';
    try { localStorage.setItem('ld_lang', valid); } catch (_) {}
    applyLanguage(valid, true);
  }

  let config = {
    lat: 50.0647,
    lon: 19.9450,
    tz: 'CET-1CEST,M3.5.0,M10.5.0/3',
    warmK: 2700,
    coolK: 6000,
    minBrightness: 60,
    maxBrightness: 100,
    maxPowerPct: 100,
    points: []
  };

  let statusData = {
    timeSynced: false,
    localTime: '--:--:--',
    minuteOfDay: 720,
    sunriseMin: 450,
    sunsetMin: 950,
    summerSunriseMin: 270,
    summerSunsetMin: 1250,
    winterSunriseMin: 460,
    winterSunsetMin: 940,
    manual: false,
    brightness: 50,
    kelvin: 4500,
    warmPct: 25,
    coolPct: 25,
    rssi: -60
  };

  let season = 'today';
  let selectedIdx = -1;
  let plottedHandles = [];
  let manualTimer = null;
  let isDraggingSlider = false;
  let lastSolarKey = '';

  const toastEl = document.getElementById('toast');
  let toastTimer = null;
  function showToast(msg, type = 'ok') {
    toastEl.textContent = msg;
    toastEl.className = 'show ' + type;
    clearTimeout(toastTimer);
    toastTimer = setTimeout(() => { toastEl.className = ''; }, 2400);
  }

  function clamp(v, lo, hi) { return Math.max(lo, Math.min(hi, v)); }
  function fmtMin(m) {
    m = clamp(Math.round(m), 0, 1439);
    const h = String(Math.floor(m / 60)).padStart(2, '0');
    const mn = String(m % 60).padStart(2, '0');
    return h + ':' + mn;
  }
  function parseTimeStr(s) {
    const parts = (s || '12:00').split(':');
    const h = parseInt(parts[0], 10) || 0;
    const m = parseInt(parts[1], 10) || 0;
    return clamp(h * 60 + m, 0, 1439);
  }

  function getActiveSolar() {
    if (season === 'summer') return { sr: statusData.summerSunriseMin, ss: statusData.summerSunsetMin };
    if (season === 'winter') return { sr: statusData.winterSunriseMin, ss: statusData.winterSunsetMin };
    return { sr: statusData.sunriseMin, ss: statusData.sunsetMin };
  }

  function resolvePtMinute(pt, sol) {
    let base = 0;
    if (pt.anchor === 'sunrise') base = sol.sr;
    else if (pt.anchor === 'sunset') base = sol.ss;
    return clamp(Math.round(base + Number(pt.offsetMin || 0)), 0, 1439);
  }

  function evalScheduleAt(minute, sol) {
    const pts = config.points.map(p => ({
      m: resolvePtMinute(p, sol),
      b: Number(p.brightness),
      k: Number(p.kelvin)
    })).sort((a, b) => a.m - b.m);

    if (pts.length === 0) return { b: 50, k: (config.warmK + config.coolK) / 2 };
    if (pts.length === 1) return { b: pts[0].b, k: pts[0].k };

    let a = pts[pts.length - 1], b = pts[0];
    let aMin = a.m, bMin = b.m + 1440;
    let q = minute < pts[0].m ? minute + 1440 : minute;

    for (let i = 0; i + 1 < pts.length; i++) {
      if (minute >= pts[i].m && minute <= pts[i + 1].m) {
        a = pts[i]; b = pts[i + 1];
        aMin = a.m; bMin = b.m; q = minute;
        break;
      }
    }
    const span = bMin - aMin;
    if (span <= 0.001) return { b: b.b, k: b.k };
    const t = clamp((q - aMin) / span, 0, 1);
    return { b: a.b + (b.b - a.b) * t, k: a.k + (b.k - a.k) * t };
  }

  function setSeason(s) {
    season = s;
    document.getElementById('seasonToday').classList.toggle('active', s === 'today');
    document.getElementById('seasonSummer').classList.toggle('active', s === 'summer');
    document.getElementById('seasonWinter').classList.toggle('active', s === 'winter');
    const legendNow = document.getElementById('legendNow');
    if (legendNow) legendNow.classList.toggle('hidden', s !== 'today');
    renderPoints();
    drawChart();
  }

  function updateResolvedTimes() {
    const sol = getActiveSolar();
    const cells = document.querySelectorAll('#pointsBody .res-cell');
    config.points.forEach((pt, idx) => {
      if (cells[idx]) {
        cells[idx].textContent = fmtMin(resolvePtMinute(pt, sol));
      }
    });
  }

  function syncSettingsUI() {
    document.getElementById('sLat').value = config.lat;
    document.getElementById('sLon').value = config.lon;
    document.getElementById('sTz').value = config.tz;
    document.getElementById('sWarmK').value = config.warmK;
    document.getElementById('sCoolK').value = config.coolK;
    document.getElementById('sMinBri').value = config.minBrightness;
    document.getElementById('sMaxBri').value = config.maxBrightness;
    document.getElementById('sMaxPwr').value = config.maxPowerPct;

    const kRange = document.getElementById('kelvinRange');
    kRange.min = config.warmK;
    kRange.max = config.coolK;
    kRange.value = clamp(Number(kRange.value), config.warmK, config.coolK);
    document.getElementById('lblKel').textContent = Math.round(kRange.value) + ' K';

    const thBri = document.getElementById('thBrightness');
    if (thBri) thBri.textContent = `${t('lblBrightness')} (${config.minBrightness}-${config.maxBrightness}%)`;
    const thKel = document.getElementById('thKelvin');
    if (thKel) thKel.textContent = `${t('lblColor')} (${config.warmK}-${config.coolK} K)`;

    const midK = Math.round((config.warmK + config.coolK) / 2);
    const pWarm = document.getElementById('presetWarm');
    const pMid = document.getElementById('presetMid');
    const pCool = document.getElementById('presetCool');
    const pNight = document.getElementById('presetNight');
    if (pWarm) pWarm.textContent = `${t('presetWarm')} (${config.warmK} K)`;
    if (pMid) pMid.textContent = `50/50 (${midK} K)`;
    if (pCool) pCool.textContent = `${t('presetCool')} (${config.coolK} K)`;
    if (pNight) pNight.textContent = `${t('presetNight')} (${config.warmK} K)`;
  }

  function renderPoints() {
    const tbody = document.getElementById('pointsBody');
    const sol = getActiveSolar();
    tbody.innerHTML = '';

    config.points.forEach((pt, idx) => {
      const tr = document.createElement('tr');
      if (idx === selectedIdx) tr.className = 'selected-row';

      const anchorSel = `<select id="pt-anchor-${idx}" name="pt-anchor-${idx}" onchange="updateAnchor(${idx}, this.value)">
        <option value="fixed" ${pt.anchor === 'fixed' ? 'selected' : ''}>${t('optFixed')}</option>
        <option value="sunrise" ${pt.anchor === 'sunrise' ? 'selected' : ''}>${t('optSunrise')}</option>
        <option value="sunset" ${pt.anchor === 'sunset' ? 'selected' : ''}>${t('optSunset')}</option>
      </select>`;

      const offsetCtrl = pt.anchor === 'fixed'
        ? `<input id="pt-offset-${idx}" name="pt-offset-${idx}" type="time" value="${fmtMin(pt.offsetMin)}" onchange="updateField(${idx}, 'offsetMin', parseTimeStr(this.value))" />`
        : `<input id="pt-offset-${idx}" name="pt-offset-${idx}" type="number" min="-360" max="360" step="5" value="${pt.offsetMin}" onchange="updateField(${idx}, 'offsetMin', clamp(parseInt(this.value,10)||0, -360, 360))" /><span>min</span>`;

      const resMin = resolvePtMinute(pt, sol);

      const isBriMin = Number(pt.brightness) === Number(config.minBrightness);
      const isBriMax = Number(pt.brightness) === Number(config.maxBrightness);
      const isMin = Number(pt.kelvin) === Number(config.warmK);
      const isMax = Number(pt.kelvin) === Number(config.coolK);

      tr.innerHTML = `
        <td data-label="${t('thAnchor')}" class="cell-anchor">${anchorSel}</td>
        <td data-label="${t('dlTimeOffset')}" class="cell-offset">${offsetCtrl}</td>
        <td data-label="${t('lblBrightness')} (${config.minBrightness}-${config.maxBrightness}%)" class="cell-bri">
          <div class="kel-ctrl">
            <input id="pt-bri-${idx}" name="pt-bri-${idx}" type="number" min="${config.minBrightness}" max="${config.maxBrightness}" step="1" value="${pt.brightness}" onchange="updatePointBrightness(${idx}, this.value)" />
            <button type="button" class="xs ${isBriMin ? 'active-cool' : ''}" onclick="setPointBrightness(${idx}, config.minBrightness)" title="${t('titleBriMin')} (${config.minBrightness}%)">Min</button>
            <button type="button" class="xs ${isBriMax ? 'active-cool' : ''}" onclick="setPointBrightness(${idx}, config.maxBrightness)" title="${t('titleBriMax')} (${config.maxBrightness}%)">Max</button>
          </div>
        </td>
        <td data-label="${t('lblColor')} (${config.warmK}-${config.coolK} K)" class="cell-kel">
          <div class="kel-ctrl">
            <input id="pt-kel-${idx}" name="pt-kel-${idx}" type="number" min="${config.warmK}" max="${config.coolK}" step="10" value="${pt.kelvin}" onchange="updateField(${idx}, 'kelvin', clamp(parseInt(this.value,10)||config.warmK, config.warmK, config.coolK))" />
            <button type="button" class="xs ${isMin ? 'active-warm' : ''}" onclick="setPointKelvin(${idx}, config.warmK)" title="${t('titleKelMin')} (${config.warmK} K)">Min</button>
            <button type="button" class="xs ${isMax ? 'active-cool' : ''}" onclick="setPointKelvin(${idx}, config.coolK)" title="${t('titleKelMax')} (${config.coolK} K)">Max</button>
          </div>
        </td>
        <td data-label="${t('thResolved')}" class="res-cell">${fmtMin(resMin)}</td>
        <td class="cell-actions">
          <div class="row-actions">
            <button type="button" class="xs" onclick="movePoint(${idx}, -1)" ${idx === 0 ? 'disabled' : ''} title="${t('titleMoveUp')}">&uarr;</button>
            <button type="button" class="xs" onclick="movePoint(${idx}, 1)" ${idx === config.points.length - 1 ? 'disabled' : ''} title="${t('titleMoveDown')}">&darr;</button>
            <button type="button" class="xs danger" onclick="removePoint(${idx})" title="${t('titleRemove')}">&times;</button>
          </div>
        </td>
      `;
      tr.onclick = (e) => {
        if (['INPUT', 'SELECT', 'BUTTON'].includes(e.target.tagName)) return;
        selectedIdx = idx;
        renderPoints();
        const solarKey = [
        statusData.sunriseMin, statusData.sunsetMin,
        statusData.summerSunriseMin, statusData.summerSunsetMin,
        statusData.winterSunriseMin, statusData.winterSunsetMin
      ].join(',');
      if (solarKey !== lastSolarKey) {
        lastSolarKey = solarKey;
        updateResolvedTimes();
      }
      drawChart();
      };
      tbody.appendChild(tr);
    });
  }

  function updateAnchor(idx, val) {
    const pt = config.points[idx];
    pt.anchor = val;
    pt.offsetMin = val === 'fixed' ? 720 : 0;
    renderPoints();
    drawChart();
  }

  function updateField(idx, field, val) {
    config.points[idx][field] = val;
    renderPoints();
    drawChart();
  }

  function setPointBrightness(idx, val) {
    updateField(idx, 'brightness', clamp(Math.round(val), config.minBrightness, config.maxBrightness));
  }

  function updatePointBrightness(idx, raw) {
    const parsed = parseInt(raw, 10);
    const val = Number.isNaN(parsed) ? config.minBrightness : parsed;
    setPointBrightness(idx, val);
  }

  function setPointKelvin(idx, val) {
    updateField(idx, 'kelvin', clamp(Math.round(val), config.warmK, config.coolK));
  }

  function movePoint(idx, dir) {
    const target = idx + dir;
    if (target < 0 || target >= config.points.length) return;
    const tmp = config.points[idx];
    config.points[idx] = config.points[target];
    config.points[target] = tmp;
    if (selectedIdx === idx) selectedIdx = target;
    else if (selectedIdx === target) selectedIdx = idx;
    renderPoints();
    drawChart();
  }

  function sortPointsByTime() {
    const sol = getActiveSolar();
    const selObj = (selectedIdx >= 0 && selectedIdx < config.points.length)
      ? config.points[selectedIdx]
      : null;
    config.points.sort((a, b) => resolvePtMinute(a, sol) - resolvePtMinute(b, sol));
    selectedIdx = selObj ? config.points.indexOf(selObj) : -1;
    renderPoints();
    drawChart();
    showToast(t('toastSorted'), 'ok');
  }

  function addPoint() {
    if (config.points.length >= 16) {
      showToast(t('toastMaxPts'), 'err');
      return;
    }
    config.points.push({
      anchor: 'fixed',
      offsetMin: 720,
      brightness: clamp(70, config.minBrightness, config.maxBrightness),
      kelvin: Math.round((config.warmK + config.coolK) / 2)
    });
    selectedIdx = config.points.length - 1;
    renderPoints();
    drawChart();
  }

  function removePoint(idx) {
    if (config.points.length <= 1) {
      showToast(t('toastMinPts'), 'err');
      return;
    }
    config.points.splice(idx, 1);
    if (selectedIdx === idx) selectedIdx = -1;
    else if (selectedIdx > idx) selectedIdx--;
    renderPoints();
    drawChart();
  }

  function restoreDefault() {
    const minB = config.minBrightness;
    const maxB = config.maxBrightness;
    const spanB = maxB - minB;
    config.points = [
      { anchor: 'fixed', offsetMin: 0, brightness: minB, kelvin: config.warmK },
      { anchor: 'sunrise', offsetMin: -60, brightness: minB, kelvin: config.warmK },
      { anchor: 'sunrise', offsetMin: 0, brightness: maxB, kelvin: clamp(4500, config.warmK, config.coolK) },
      { anchor: 'sunset', offsetMin: -15, brightness: maxB, kelvin: clamp(4500, config.warmK, config.coolK) },
      { anchor: 'fixed', offsetMin: 1260, brightness: Math.round(minB + spanB * 2 / 3), kelvin: config.warmK },
      { anchor: 'fixed', offsetMin: 1320, brightness: Math.round(minB + spanB * 1 / 3), kelvin: config.warmK }
    ];
    selectedIdx = -1;
    renderPoints();
    drawChart();
    showToast(t('toastRestored'), 'ok');
  }

  function drawChart() {
    const canvas = document.getElementById('chart');
    const rect = canvas.getBoundingClientRect();
    if (rect.width < 10) return;
    const dpr = window.devicePixelRatio || 1;
    canvas.width = Math.round(rect.width * dpr);
    canvas.height = Math.round(rect.height * dpr);
    const ctx = canvas.getContext('2d');
    ctx.scale(dpr, dpr);

    const w = rect.width, h = rect.height;
    const padL = 44, padR = 52, padT = 26, padB = 28;
    const cw = w - padL - padR, ch = h - padT - padB;
    const xOf = m => padL + (m / 1440) * cw;
    const yBri = b => padT + (1 - clamp(b, 0, 100) / 100) * ch;
    const kSpan = Math.max(100, config.coolK - config.warmK);
    const yKel = k => padT + (1 - clamp((k - config.warmK) / kSpan, 0, 1)) * ch;

    ctx.clearRect(0, 0, w, h);

    // Grid
    ctx.strokeStyle = 'rgba(255,255,255,0.07)';
    ctx.lineWidth = 1;
    ctx.font = '11px system-ui, sans-serif';
    ctx.fillStyle = '#a8b3c7';

    for (let p = 0; p <= 100; p += 25) {
      const y = yBri(p);
      ctx.beginPath(); ctx.moveTo(padL, y); ctx.lineTo(w - padR, y); ctx.stroke();
      ctx.textAlign = 'right';
      ctx.fillText(p + '%', padL - 6, y + 4);
      ctx.textAlign = 'left';
      const kVal = Math.round(config.warmK + (p / 100) * kSpan);
      ctx.fillText(kVal + 'K', w - padR + 6, y + 4);
    }

    const xStep = w < 460 ? 6 : 3;
    for (let hr = 0; hr <= 24; hr += xStep) {
      const x = xOf(hr * 60);
      ctx.beginPath(); ctx.moveTo(x, padT); ctx.lineTo(x, h - padB); ctx.stroke();
      ctx.textAlign = 'center';
      ctx.fillText(String(hr).padStart(2, '0') + ':00', x, h - 9);
    }

    const sol = getActiveSolar();

    // Sunrise / sunset markers with collision-free top margin labels
    ctx.save();
    ctx.font = '11px system-ui, sans-serif';
    const srX = xOf(sol.sr);
    const ssX = xOf(sol.ss);
    const srLbl = t('canvasSunrise') + ' ' + fmtMin(sol.sr);
    const ssLbl = t('canvasSunset') + ' ' + fmtMin(sol.ss);
    const srW = ctx.measureText(srLbl).width;
    const ssW = ctx.measureText(ssLbl).width;
    const srAlign = (srX - padL >= 82) ? 'right' : 'left';
    const ssAlign = ((w - padR) - ssX >= 82) ? 'left' : 'right';
    const srTextX = srAlign === 'right' ? srX - 4 : srX + 4;
    const ssTextX = ssAlign === 'left' ? ssX + 4 : ssX - 4;
    const srLeft = srAlign === 'right' ? srTextX - srW : srTextX;
    const srRight = srLeft + srW;
    const ssLeft = ssAlign === 'left' ? ssTextX : ssTextX - ssW;
    const ssRight = ssLeft + ssW;
    const labelsOverlap = !(srRight + 6 < ssLeft || ssRight + 6 < srLeft);

    ctx.setLineDash([4, 4]);
    ctx.strokeStyle = '#a78bfa';
    ctx.lineWidth = 1.4;
    ctx.beginPath(); ctx.moveTo(srX, padT); ctx.lineTo(srX, h - padB); ctx.stroke();
    ctx.beginPath(); ctx.moveTo(ssX, padT); ctx.lineTo(ssX, h - padB); ctx.stroke();

    ctx.fillStyle = '#c4b5fd';
    ctx.textAlign = srAlign;
    ctx.fillText(srLbl, srTextX, 14);
    ctx.textAlign = ssAlign;
    ctx.fillText(ssLbl, ssTextX, labelsOverlap ? 24 : 14);
    ctx.restore();

    // Exact piecewise-linear vertices for crisp curves through every handle
    const rawMins = [0, ...config.points.map(p => resolvePtMinute(p, sol)), 1440].sort((a, b) => a - b);
    const xMins = rawMins.filter((m, i) => i === 0 || m !== rawMins[i - 1]);

    // Brightness area + line
    ctx.beginPath();
    xMins.forEach((m, i) => {
      const v = evalScheduleAt(m, sol);
      const x = xOf(m), y = yBri(v.b);
      if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    });
    ctx.lineTo(xOf(1440), yBri(0));
    ctx.lineTo(xOf(0), yBri(0));
    ctx.closePath();
    ctx.fillStyle = 'rgba(56, 189, 248, 0.14)';
    ctx.fill();

    ctx.beginPath();
    xMins.forEach((m, i) => {
      const v = evalScheduleAt(m, sol);
      const x = xOf(m), y = yBri(v.b);
      if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    });
    ctx.strokeStyle = '#38bdf8';
    ctx.lineWidth = 2.4;
    ctx.stroke();

    // Kelvin line
    ctx.beginPath();
    xMins.forEach((m, i) => {
      const v = evalScheduleAt(m, sol);
      const x = xOf(m), y = yKel(v.k);
      if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    });
    ctx.strokeStyle = '#f59e0b';
    ctx.lineWidth = 2.2;
    ctx.stroke();

    // Current time marker ("Teraz")
    const legendNow = document.getElementById('legendNow');
    if (legendNow) legendNow.classList.toggle('hidden', season !== 'today');
    if (season === 'today' && statusData.timeSynced) {
      const x = xOf(statusData.minuteOfDay);
      ctx.strokeStyle = '#22c55e';
      ctx.lineWidth = 2;
      ctx.beginPath(); ctx.moveTo(x, padT); ctx.lineTo(x, h - padB); ctx.stroke();

      const lbl = t('canvasNow');
      ctx.font = '600 10px system-ui, sans-serif';
      const tw = ctx.measureText(lbl).width;
      const pillW = tw + 10;
      const pillH = 16;
      const rawPx = statusData.minuteOfDay < 1200 ? x + 4 : x - pillW - 4;
      const px = clamp(rawPx, padL + 2, w - padR - pillW - 2);
      const py = h - padB - 22 - pillH;
      const r = 4;

      ctx.fillStyle = 'rgba(15, 17, 23, 0.92)';
      ctx.strokeStyle = '#22c55e';
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.moveTo(px + r, py);
      ctx.lineTo(px + pillW - r, py);
      ctx.quadraticCurveTo(px + pillW, py, px + pillW, py + r);
      ctx.lineTo(px + pillW, py + pillH - r);
      ctx.quadraticCurveTo(px + pillW, py + pillH, px + pillW - r, py + pillH);
      ctx.lineTo(px + r, py + pillH);
      ctx.quadraticCurveTo(px, py + pillH, px, py + pillH - r);
      ctx.lineTo(px, py + r);
      ctx.quadraticCurveTo(px, py, px + r, py);
      ctx.closePath();
      ctx.fill();
      ctx.stroke();

      ctx.fillStyle = '#4ade80';
      ctx.textAlign = 'left';
      ctx.textBaseline = 'middle';
      ctx.fillText(lbl, px + 5, py + pillH / 2 + 0.5);
      ctx.textBaseline = 'alphabetic';
    }

    // Clickable point handles
    plottedHandles = [];
    config.points.forEach((pt, idx) => {
      const m = resolvePtMinute(pt, sol);
      const x = xOf(m);
      const yb = yBri(pt.brightness);
      const yk = yKel(pt.kelvin);
      const sel = idx === selectedIdx;

      ctx.fillStyle = '#38bdf8';
      ctx.beginPath(); ctx.arc(x, yb, sel ? 6.5 : 4.5, 0, Math.PI * 2); ctx.fill();
      if (sel) { ctx.strokeStyle = '#fff'; ctx.lineWidth = 2; ctx.stroke(); }

      ctx.fillStyle = '#f59e0b';
      ctx.beginPath(); ctx.arc(x, yk, sel ? 6.5 : 4.5, 0, Math.PI * 2); ctx.fill();
      if (sel) { ctx.strokeStyle = '#fff'; ctx.lineWidth = 2; ctx.stroke(); }

      plottedHandles.push({ idx, x, yb, yk });
    });
  }

  document.getElementById('chart').addEventListener('click', (e) => {
    const rect = e.target.getBoundingClientRect();
    const mx = e.clientX - rect.left, my = e.clientY - rect.top;
    let best = -1, bestDist = 18;
    plottedHandles.forEach(h => {
      const db = Math.hypot(mx - h.x, my - h.yb);
      const dk = Math.hypot(mx - h.x, my - h.yk);
      const d = Math.min(db, dk);
      if (d < bestDist) { bestDist = d; best = h.idx; }
    });
    if (best !== -1) {
      selectedIdx = best;
      renderPoints();
      const solarKey = [
        statusData.sunriseMin, statusData.sunsetMin,
        statusData.summerSunriseMin, statusData.summerSunsetMin,
        statusData.winterSunriseMin, statusData.winterSunsetMin
      ].join(',');
      if (solarKey !== lastSolarKey) {
        lastSolarKey = solarKey;
        updateResolvedTimes();
      }
      drawChart();
    }
  });

  function sendManual(manual, bri, kel) {
    return fetch('/api/manual', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ manual, brightness: Number(bri), kelvin: Number(kel) })
    }).then(r => {
      if (!r.ok) throw new Error('HTTP ' + r.status);
      return r.json();
    }).then(() => fetchStatus()).catch(err => showToast(t('toastErr') + err.message, 'err'));
  }

  function setMode(manual) {
    statusData.manual = manual;
    document.getElementById('btnAuto').classList.toggle('active', !manual);
    document.getElementById('btnManual').classList.toggle('active', manual);
    document.getElementById('manualPanel').classList.toggle('hidden', !manual);

    if (manual) {
      const bri = Math.round(statusData.brightness);
      const kel = clamp(Math.round(statusData.kelvin), config.warmK, config.coolK);
      document.getElementById('brightnessRange').value = bri;
      document.getElementById('kelvinRange').value = kel;
      document.getElementById('lblBri').textContent = bri + '%';
      document.getElementById('lblKel').textContent = kel + ' K';
      sendManual(true, bri, kel);
    } else {
      sendManual(false, 0, config.warmK);
    }
  }

  function applyPreset(bri, kel) {
    bri = clamp(bri, 0, 100);
    kel = clamp(kel, config.warmK, config.coolK);
    document.getElementById('brightnessRange').value = bri;
    document.getElementById('kelvinRange').value = kel;
    document.getElementById('lblBri').textContent = bri + '%';
    document.getElementById('lblKel').textContent = kel + ' K';
    sendManual(true, bri, kel);
  }

  function onSliderInput() {
    isDraggingSlider = true;
    const bri = Number(document.getElementById('brightnessRange').value);
    const kel = Number(document.getElementById('kelvinRange').value);
    document.getElementById('lblBri').textContent = bri + '%';
    document.getElementById('lblKel').textContent = kel + ' K';
    clearTimeout(manualTimer);
    manualTimer = setTimeout(() => {
      sendManual(true, bri, kel).finally(() => { isDraggingSlider = false; });
    }, 80);
  }

  document.getElementById('brightnessRange').addEventListener('input', onSliderInput);
  document.getElementById('kelvinRange').addEventListener('input', onSliderInput);

  async function saveConfig() {
    try {
      const res = await fetch('/api/config', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(config)
      });
      if (!res.ok) throw new Error('HTTP ' + res.status);
      config = await res.json();
      syncSettingsUI();
      renderPoints();
      await fetchStatus();
      const solarKey = [
        statusData.sunriseMin, statusData.sunsetMin,
        statusData.summerSunriseMin, statusData.summerSunsetMin,
        statusData.winterSunriseMin, statusData.winterSunsetMin
      ].join(',');
      if (solarKey !== lastSolarKey) {
        lastSolarKey = solarKey;
        updateResolvedTimes();
      }
      drawChart();
      showToast(t('toastSaved'), 'ok');
    } catch (err) {
      showToast(t('toastSaveErr') + err.message, 'err');
    }
  }

  async function saveSettings() {
    const prevWarmK = Number(config.warmK);
    const prevMinBri = Number(config.minBrightness);
    const prevMaxBri = Number(config.maxBrightness);

    const parsedMinBri = parseInt(document.getElementById('sMinBri').value, 10);
    const parsedMaxBri = parseInt(document.getElementById('sMaxBri').value, 10);

    config.lat = parseFloat(document.getElementById('sLat').value) || 50.0647;
    config.lon = parseFloat(document.getElementById('sLon').value) || 19.9450;
    config.tz = document.getElementById('sTz').value.trim() || 'CET-1CEST,M3.5.0,M10.5.0/3';
    config.warmK = clamp(parseInt(document.getElementById('sWarmK').value, 10) || 2700, 1800, 5000);
    config.coolK = clamp(parseInt(document.getElementById('sCoolK').value, 10) || 6000, config.warmK + 200, 9000);
    config.minBrightness = clamp(Number.isNaN(parsedMinBri) ? 60 : parsedMinBri, 0, 99);
    config.maxBrightness = clamp(Number.isNaN(parsedMaxBri) ? 100 : parsedMaxBri, config.minBrightness + 1, 100);
    config.maxPowerPct = clamp(parseInt(document.getElementById('sMaxPwr').value, 10) || 100, 10, 100);

    config.points.forEach(pt => {
      const b = Number(pt.brightness);
      if (b === prevMinBri) pt.brightness = config.minBrightness;
      else if (b === prevMaxBri) pt.brightness = config.maxBrightness;
      else pt.brightness = clamp(b, config.minBrightness, config.maxBrightness);

      const k = Number(pt.kelvin);
      if (k === prevWarmK) pt.kelvin = config.warmK;
      else pt.kelvin = clamp(k, config.warmK, config.coolK);
    });

    await saveConfig();
  }

  async function fetchConfig() {
    const res = await fetch('/api/config');
    config = await res.json();
    syncSettingsUI();
    renderPoints();
    drawChart();
  }

  async function fetchStatus() {
    try {
      const res = await fetch('/api/status');
      statusData = await res.json();

      const tb = document.getElementById('timeBadge');
      if (statusData.timeSynced) {
        tb.textContent = statusData.date + ' ' + statusData.localTime;
        tb.className = 'badge ok';
      } else {
        tb.textContent = t('ntpWaiting');
        tb.className = 'badge warn';
      }
      document.getElementById('rssiBadge').textContent = 'Wi-Fi: ' + statusData.rssi + ' dBm';
      document.getElementById('mBri').textContent = Math.round(statusData.brightness) + '%';
      document.getElementById('mKel').textContent = Math.round(statusData.kelvin) + ' K';
      document.getElementById('mWarm').textContent = statusData.warmPct.toFixed(1) + '%';
      document.getElementById('mCool').textContent = statusData.coolPct.toFixed(1) + '%';
      document.getElementById('mSun').textContent = fmtMin(statusData.sunriseMin) + ' / ' + fmtMin(statusData.sunsetMin);

      document.getElementById('btnAuto').classList.toggle('active', !statusData.manual);
      document.getElementById('btnManual').classList.toggle('active', statusData.manual);
      document.getElementById('manualPanel').classList.toggle('hidden', !statusData.manual);

      if (statusData.manual && !isDraggingSlider) {
        document.getElementById('brightnessRange').value = Math.round(statusData.brightness);
        document.getElementById('kelvinRange').value = clamp(Math.round(statusData.kelvin), config.warmK, config.coolK);
        document.getElementById('lblBri').textContent = Math.round(statusData.brightness) + '%';
        document.getElementById('lblKel').textContent = Math.round(statusData.kelvin) + ' K';
      }

      const solarKey = [
        statusData.sunriseMin, statusData.sunsetMin,
        statusData.summerSunriseMin, statusData.summerSunsetMin,
        statusData.winterSunriseMin, statusData.winterSunsetMin
      ].join(',');
      if (solarKey !== lastSolarKey) {
        lastSolarKey = solarKey;
        updateResolvedTimes();
      }
      drawChart();
    } catch (_) {
      document.getElementById('rssiBadge').textContent = t('disconnected');
    }
  }

  window.addEventListener('resize', drawChart);
  applyLanguage(currentLang, false);
  fetchConfig().then(fetchStatus);
  setInterval(fetchStatus, 1000);
</script>
</body>
</html>
)rawliteral";
