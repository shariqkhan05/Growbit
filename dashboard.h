#pragma once
/*
  Growbit web app, served by the device at http://growbit.local/
  Same app as Growbit_Website.html, but running on the device itself, so it
  is already connected (same origin, no browser security problems).
*/
#include <Arduino.h>

static const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(<!doctype html><html lang="en" dir="ltr"><head><meta charset="utf-8"><title>Growbit: Smart Rooftop Plant Care</title><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name="theme-color" content="#047857"><link href="https://fonts.googleapis.com/css2?family=Plus+Jakarta+Sans:wght@400;500;700;800&family=Noto+Naskh+Arabic:wght@400;600;700&display=swap" rel="stylesheet"><style>:root{--bg:#f3f8f4;--sf:#fff;--sf2:#eef5ef;--ink:#12261b;--mu:#566b5d;--ln:#d3e0d6;--ac:#047857;--ac2:#d1fae5;--on:#fff;--rd:#c62828;--am:#a85f00;--bl:#1565c0;--ok:#2e9e5b;--hero:linear-gradient(135deg,#064e3b,#047857);--sh:0 1px 2px rgba(18,38,27,.06),0 6px 20px rgba(18,38,27,.05);--f:"Plus Jakarta Sans","Segoe UI",system-ui,Arial,sans-serif}
@media(prefers-color-scheme:dark){:root:not([data-theme=light]){--bg:#0b140f;--sf:#14221a;--sf2:#1a2c21;--ink:#e5f2e8;--mu:#9ab3a1;--ln:#2a3d30;--ac:#34d399;--ac2:#12362a;--on:#06281c;--rd:#ef7373;--am:#f0b04a;--bl:#6aa9f0;--ok:#4cc27f;--hero:linear-gradient(135deg,#052e22,#065f46);--sh:none;color-scheme:dark}}
:root[data-theme=dark]{--bg:#0b140f;--sf:#14221a;--sf2:#1a2c21;--ink:#e5f2e8;--mu:#9ab3a1;--ln:#2a3d30;--ac:#34d399;--ac2:#12362a;--on:#06281c;--rd:#ef7373;--am:#f0b04a;--bl:#6aa9f0;--ok:#4cc27f;--hero:linear-gradient(135deg,#052e22,#065f46);--sh:none;color-scheme:dark}
*{box-sizing:border-box}[hidden]{display:none!important}html{scroll-behavior:smooth;scroll-padding-top:84px;-webkit-text-size-adjust:100%}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.6 var(--f)}
html[lang=ur] body{font-family:"Noto Naskh Arabic","Segoe UI",serif;line-height:1.95}
a{color:var(--ac)}button,input,select{font:inherit;color:inherit}
:focus-visible{outline:3px solid var(--bl);outline-offset:2px}
.wrap{max-width:1080px;margin:0 auto;padding-inline:max(16px,env(safe-area-inset-left,0px))}
header{position:sticky;top:0;z-index:20;background:var(--sf);border-bottom:1px solid var(--ln)}
.bar{display:flex;align-items:center;gap:10px;padding-block:9px;flex-wrap:wrap}
.logo{font-weight:800;font-size:22px;color:var(--ac);text-decoration:none;display:flex;align-items:center;gap:8px;margin-inline-end:auto}
.logo svg{width:26px;height:26px}
nav{display:flex;gap:2px;overflow-x:auto;scrollbar-width:none}nav a{padding:7px 12px;border-radius:20px;color:var(--mu);text-decoration:none;font-size:14px;white-space:nowrap;font-weight:600}nav a:hover{background:var(--ac2);color:var(--ink)}
.pill{padding:6px 14px;border:1px solid var(--ln);background:var(--sf);border-radius:20px;cursor:pointer;font-size:14px;font-weight:600;color:var(--ink)}
.pill:hover{background:var(--sf2)}
.chip{display:inline-flex;align-items:center;gap:8px;padding:6px 12px;border:1px solid var(--ln);border-radius:20px;background:var(--sf);font-size:13px;font-weight:700;cursor:pointer;color:var(--ink);text-decoration:none}
.dot{width:10px;height:10px;border-radius:50%;background:#8a8a8a;flex:none}.dot.on{background:var(--ok);box-shadow:0 0 0 3px color-mix(in srgb,var(--ok) 25%,transparent)}.dot.try{background:var(--am);animation:pulse 1.2s infinite}.dot.off{background:var(--rd)}
@keyframes pulse{50%{opacity:.35}}
.hero{background:var(--hero);color:#fff;padding:48px 0 56px}
.hero h1{font-size:clamp(30px,5.5vw,52px);line-height:1.12;margin:0 0 14px;font-weight:800;max-width:720px;text-wrap:balance}html[lang=ur] .hero h1{line-height:1.55}
.hero p{font-size:18px;max-width:640px;opacity:.93;margin:0 0 24px}
.btn{display:inline-flex;align-items:center;justify-content:center;gap:8px;padding:11px 22px;border-radius:26px;font-weight:700;text-decoration:none;border:2px solid currentColor;cursor:pointer;background:none;font-size:15px;margin-inline-end:10px;margin-block-end:6px;color:inherit}
.hero .btn.f{background:#fff;color:#064e3b;border-color:#fff}.hero .btn{color:#fff}.hero .btn.f{color:#064e3b}
.btn.p{background:var(--ac);color:var(--on);border-color:var(--ac)}.btn.s{border-color:var(--ln);color:var(--ink);padding:9px 16px;font-size:14px}.btn.s:hover{background:var(--sf2)}
.btn.p.s{color:var(--on)}.btn[disabled]{opacity:.55;cursor:not-allowed}
section{padding:44px 0}h2{font-size:clamp(24px,4vw,32px);margin:0 0 6px;font-weight:800;text-wrap:balance}.lead{color:var(--mu);margin:0 0 22px;max-width:680px}
.alt{background:var(--sf);border-block:1px solid var(--ln)}
.c{background:var(--sf);border:1px solid var(--ln);border-radius:14px;padding:18px;box-shadow:var(--sh)}
.alt .c{background:var(--bg);box-shadow:none}
.g{display:grid;gap:14px;grid-template-columns:repeat(auto-fit,minmax(240px,1fr))}
.lb{font-size:12px;color:var(--mu);font-weight:700;letter-spacing:.05em;text-transform:uppercase}html[lang=ur] .lb{letter-spacing:0;text-transform:none;font-size:14px}
/* connection */
details.conn{padding:0;margin-bottom:14px}details.conn summary{list-style:none;cursor:pointer;display:flex;align-items:center;gap:10px;padding:14px 18px;font-weight:700}
details.conn summary::-webkit-details-marker{display:none}.sp{flex:1}.chg{color:var(--ac);font-size:14px}
details.conn[open] summary{border-bottom:1px solid var(--ln)}.cb{padding:16px 18px 18px;display:grid;gap:12px}
.seg{display:inline-flex;border:1px solid var(--ln);border-radius:22px;padding:3px;background:var(--sf2);width:max-content;max-width:100%}.seg button{border:0;background:none;padding:7px 16px;border-radius:18px;cursor:pointer;font-weight:700;font-size:14px;color:var(--mu)}.seg button[aria-pressed=true]{background:var(--ac);color:var(--on)}
.fld{display:grid;gap:12px;grid-template-columns:repeat(auto-fit,minmax(200px,1fr))}.fld label{display:grid;gap:4px;font-size:13px;color:var(--mu);font-weight:600}
input[type=text],input[type=password],input[type=url],select{padding:9px 11px;border:1px solid var(--ln);background:var(--bg);border-radius:10px;width:100%;color:var(--ink)}
.steps{margin:0;padding-inline-start:20px;color:var(--mu);font-size:14px}.steps li{margin:2px 0}
.row{display:flex;gap:10px;flex-wrap:wrap;align-items:center}
.msg{min-height:1.4em;font-size:14px;margin:0}.msg.err{color:var(--rd)}.msg.ok{color:var(--ok)}
/* status */
.dash{display:grid;gap:14px;grid-template-columns:1.15fr 1fr;align-items:start}
.stat{display:grid;grid-template-columns:auto 1fr;gap:16px;align-items:center;padding:20px}
.led{width:54px;height:54px;border-radius:50%;background:#8a8a8a;color:#8a8a8a;box-shadow:0 0 0 6px color-mix(in srgb,currentColor 18%,transparent);transition:background .4s,color .4s}
.adv{font-size:clamp(22px,3.4vw,30px);font-weight:800;line-height:1.25;margin:0}.why{margin:4px 0 0;color:var(--mu);font-size:15px}
.meta{display:flex;flex-wrap:wrap;gap:6px 14px;font-size:12.5px;color:var(--mu);margin-top:10px}
.tag{display:inline-block;background:var(--ac2);color:var(--ink);font-size:12px;font-weight:700;padding:2px 10px;border-radius:12px}
.plants{display:flex;gap:8px;flex-wrap:wrap}.plants button{padding:8px 15px;border:1px solid var(--ln);background:var(--sf);border-radius:20px;cursor:pointer;font-weight:700;font-size:14px}
.plants button[aria-pressed=true]{background:var(--ac);color:var(--on);border-color:var(--ac)}.plants button.pend{opacity:.7}
.mets{display:grid;gap:12px;grid-template-columns:1fr 1fr}
.m{padding:14px}.m .top{display:flex;justify-content:space-between;align-items:center;gap:6px}
.st{font-size:11px;font-weight:800;padding:1px 8px;border-radius:10px;background:var(--ac2);color:var(--ink);font-style:normal}.st.w{background:color-mix(in srgb,var(--am) 22%,transparent)}.st.n{background:var(--sf2);color:var(--mu)}
.num{font-size:34px;font-weight:800;line-height:1.15;font-variant-numeric:tabular-nums}.num small{font-size:15px;color:var(--mu);font-weight:600;margin-inline-start:4px}
.track{position:relative;height:10px;border-radius:5px;background:var(--sf2);margin-top:8px;overflow:hidden;border:1px solid var(--ln)}
.band{position:absolute;top:0;bottom:0;background:var(--ac2)}.fill{position:absolute;top:0;bottom:0;inset-inline-start:0;background:var(--ac);border-radius:5px;transition:width .6s,background .3s}.fill.w{background:var(--am)}
.rng{font-size:12px;color:var(--mu);margin-top:6px}
.tabs{display:flex;gap:6px;flex-wrap:wrap;margin:8px 0 10px}.tabs button{padding:5px 12px;border:1px solid var(--ln);background:var(--sf);border-radius:16px;font-size:13px;font-weight:700;cursor:pointer}.tabs button[aria-pressed=true]{background:var(--ac);color:var(--on);border-color:var(--ac)}
#chart{width:100%;min-height:120px;direction:ltr}#chart svg{display:block;width:100%;height:auto}.note{font-size:12.5px;color:var(--mu);margin:6px 0 0}
.ctl{display:grid;gap:14px}.ctl hr{border:0;border-top:1px solid var(--ln);width:100%;margin:2px 0}
.sw{display:flex;align-items:center;gap:10px;font-weight:600;font-size:14px}.sw input{width:18px;height:18px;accent-color:var(--ac)}
.raw{font-size:13px;color:var(--mu);font-variant-numeric:tabular-nums}
#lg{list-style:none;margin:8px 0 0;padding:0;font-size:13px;color:var(--mu);max-height:150px;overflow:auto}#lg li{padding:4px 0;border-bottom:1px solid var(--ln)}
/* content */
.step{counter-increment:s}.step:before{content:counter(s);display:grid;place-items:center;width:36px;height:36px;border-radius:50%;background:var(--ac);color:var(--on);font-weight:800;margin-bottom:10px}
.step b{font-size:18px}.step p{margin:6px 0 0;color:var(--mu)}
table{border-collapse:collapse;width:100%;font-size:14px}th,td{text-align:start;padding:10px 12px;border-bottom:1px solid var(--ln);vertical-align:top}th{color:var(--mu);font-size:12px;text-transform:uppercase;letter-spacing:.05em}html[lang=ur] th{text-transform:none;letter-spacing:0;font-size:14px}
.tw{overflow-x:auto;border:1px solid var(--ln);border-radius:14px;background:var(--bg)}
.leds{display:grid;gap:8px}.leds div{display:flex;gap:12px;align-items:center;font-size:14px}.leds i{width:12px;height:12px;border-radius:50%;flex:none}
.pr{font-size:30px;font-weight:800;color:var(--ac);font-variant-numeric:tabular-nums}.pr small{font-size:15px;color:var(--mu)}
.c ul{padding-inline-start:20px;margin:10px 0 0;color:var(--mu);font-size:14px}
.ppl{display:grid;gap:6px;font-size:14.5px;margin-top:10px}.ppl a,.ppl span{overflow-wrap:anywhere}
footer{padding:26px 0;text-align:center;color:var(--mu);font-size:13px;border-top:1px solid var(--ln)}
#toast{position:fixed;inset-inline:0;bottom:max(18px,env(safe-area-inset-bottom,0px));display:flex;justify-content:center;pointer-events:none;z-index:50}
#toast div{background:var(--ink);color:var(--bg);padding:10px 18px;border-radius:24px;font-size:14px;font-weight:600;box-shadow:0 6px 24px rgba(0,0,0,.25);max-width:92vw;opacity:0;transform:translateY(10px);transition:.25s}
#toast div.show{opacity:1;transform:none}#toast div.err{background:var(--rd);color:#fff}
@media(max-width:860px){.dash{grid-template-columns:1fr}.stat{grid-template-columns:1fr;text-align:center;justify-items:center}}
@media(max-width:460px){.mets{grid-template-columns:1fr 1fr;gap:10px}.num{font-size:28px}.hero{padding:36px 0 44px}}
@media(prefers-reduced-motion:reduce){*{transition:none!important;animation:none!important;scroll-behavior:auto!important}}
</style></head><body><header><div class="wrap bar">
<a class="logo" href="#top"><svg viewBox="0 0 32 32" aria-hidden="true"><path d="M16 29V15" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" fill="none"/><path d="M16 17C16 10 11 6 4 6c0 7 4 11 12 11Z" fill="currentColor"/><path d="M16 14c0-6 4-10 12-10 0 6-4 10-12 10Z" fill="currentColor" opacity=".7"/></svg>Growbit</a>
<nav aria-label="Main"><a href="#dash" data-i="nDash"></a><a href="#how" data-i="nHow"></a><a href="#ver" data-i="nVer"></a><a href="#team" data-i="nTeam"></a></nav>
<a class="chip" id="hchip" href="#dash"><span class="dot" id="hdot"></span><span id="htxt"></span></a>
<button class="pill" id="lang" aria-label="Language">اردو</button><button class="pill" id="th" aria-label="Theme"><svg width="16" height="16" viewBox="0 0 16 16" aria-hidden="true" style="vertical-align:-2px"><circle cx="8" cy="8" r="6.5" fill="none" stroke="currentColor" stroke-width="1.6"/><path d="M8 1.5a6.5 6.5 0 0 1 0 13Z" fill="currentColor"/></svg></button>
</div></header>
<main id="top">
<div class="hero"><div class="wrap"><h1 data-i="h1"></h1><p data-i="h2"></p><a class="btn f" href="#dash" data-i="b1"></a><a class="btn" href="#how" data-i="b2"></a></div></div>

<section id="dash"><div class="wrap">
<h2 data-i="dTitle"></h2><p class="lead" data-i="dLead"></p>

<details class="c conn" id="conn"><summary><span class="dot" id="cdot"></span><span id="cstat"></span><span class="sp"></span><span class="chg" data-i="cnChange"></span></summary>
<div class="cb">
<p class="msg" id="chere" hidden data-i="cnHere"></p>
<div class="seg" id="cseg"><button type="button" data-mode="local" aria-pressed="true" data-i="cnWifi"></button><button type="button" data-mode="cloud" aria-pressed="false" data-i="cnCloud"></button></div>
<div class="fld" id="rowL"><label id="lhost"><span data-i="cnHost"></span><input id="chost" type="text" inputmode="url" autocomplete="off" autocapitalize="off" spellcheck="false" data-ph="cnHostPh"></label><label><span data-i="cnKey"></span><input id="ckey" type="password" autocomplete="off"></label></div>
<div class="fld" id="rowC" hidden><label><span data-i="cnFb"></span><input id="cfb" type="url" autocomplete="off" placeholder="https://xxxx-default-rtdb.firebaseio.com"></label><label><span data-i="cnAuth"></span><input id="cauth" type="password" autocomplete="off"></label><label><span data-i="cnDev"></span><input id="cdev" type="text" autocomplete="off"></label></div>
<div class="row"><button class="btn p s" id="cfind" type="button" data-i="cnFind"></button><button class="btn s" id="csave" type="button" data-i="cnSave"></button></div>
<p class="msg" id="cmsg" role="status"></p>
<ol class="steps" id="csteps"></ol>
</div></details>

<div class="dash">
<div style="display:grid;gap:14px">
<div class="c stat" aria-live="polite"><div class="led" id="led"></div><div><h3 class="adv" id="adv"></h3><p class="why" id="why"></p><div class="meta" id="meta"></div></div></div>
<div class="c"><div class="lb" data-i="plant"></div><div class="plants" id="plants" style="margin-top:10px"></div></div>
<div class="mets" id="mets"></div>
<div class="c"><div class="lb" data-i="hist"></div><div class="tabs" id="tabs"></div><div id="chart"></div><p class="note" id="hnote"></p></div>
</div>
<div style="display:grid;gap:14px">
<div class="c ctl"><div class="lb" data-i="ctl"></div>
<div class="row"><button class="btn p s" id="ms" type="button" data-i="measure"></button><span class="raw" id="rawv"></span></div>
<label class="fld" style="grid-template-columns:1fr"><span class="lb" data-i="every"></span><select id="ivl"></select></label>
<label class="sw"><input type="checkbox" id="led2"><span data-i="ledOn"></span></label>
<hr><div class="lb" data-i="calT"></div><p class="why" id="calst" style="margin:0"></p>
<ol class="steps" id="calsteps"></ol>
<div class="row"><button class="btn s" id="cd" type="button" data-i="setDry"></button><button class="btn s" id="cw" type="button" data-i="setWet"></button><button class="btn s" id="cr" type="button" data-i="resetCal"></button></div>
</div>
<div class="c"><div class="lb" data-i="evt"></div><ul id="lg"></ul></div>
</div></div>
</div></section>

<section id="how" class="alt"><div class="wrap">
<h2 data-i="wTitle"></h2><p class="lead" data-i="wLead"></p>
<div class="g" style="counter-reset:s" id="wsteps"></div>
<h3 style="margin:30px 0 10px" data-i="partsT"></h3><div class="tw"><table><thead><tr><th data-i="thPart"></th><th data-i="thDoes"></th></tr></thead><tbody id="parts"></tbody></table></div>
<div class="g" style="margin-top:20px;grid-template-columns:repeat(auto-fit,minmax(300px,1fr))">
<div class="c"><b data-i="decT"></b><p class="why" data-i="dec"></p></div>
<div class="c"><b data-i="ledT"></b><div class="leds" id="ledg" style="margin-top:10px"></div></div></div>
</div></section>

<section id="ver"><div class="wrap">
<h2 data-i="vTitle"></h2><p class="lead" data-i="vLead"></p><div class="g" id="vg"></div><p class="note" data-i="vNote"></p>
</div></section>

<section id="team" class="alt"><div class="wrap">
<h2 data-i="tTitle"></h2><p class="lead" data-i="tLead"></p>
<div class="g">
<div class="c"><b>Shariq Khan</b> <span class="tag" data-i="lead"></span><div class="ppl"><span><span data-i="idl"></span> 2600795</span><a href="tel:+923005224129" dir="ltr">0300 5224129</a><a href="mailto:shariq.mechtro@gmail.com">shariq.mechtro@gmail.com</a><a href="https://github.com/shariqkhan05" target="_blank" rel="noopener" dir="ltr">github.com/shariqkhan05</a></div></div>
<div class="c"><b>Rai Taimoor Ali Khan</b> <span class="tag" data-i="member"></span><div class="ppl"><span><span data-i="idl"></span> 2600780</span><a href="tel:+923001061490" dir="ltr">0300 1061490</a><a href="mailto:raitaimoor.mechtro@gmail.com">raitaimoor.mechtro@gmail.com</a><a href="https://github.com/raitaimoormechtro" target="_blank" rel="noopener" dir="ltr">github.com/raitaimoormechtro</a></div></div>
<div class="c"><b data-i="uni"></b><div class="ppl"><span data-i="sup"></span><span data-i="proj"></span><a href="https://claude.ai/artifact/QYGH7ZpDcJwHnAPfM7wBAT" target="_blank" rel="noopener" data-i="doc"></a></div></div>
</div></div></section>
</main>
<footer><div class="wrap" data-i="ft"></div></footer>
<div id="toast" aria-live="polite"><div id="toastb"></div></div>
<script>(function(){
'use strict';
var DEVICE_BUILD=true;
var $=function(i){return document.getElementById(i)};
var PLANTS=[['basil','Basil / Tulsi','تلسی'],['mint','Mint','پودینہ'],['chilli','Chilli','مرچ'],['tomato','Tomato','ٹماٹر'],['moneyplant','Money plant','منی پلانٹ'],['aloe','Aloe vera','ایلو ویرا']];
const T={
en:{
nDash:'Dashboard',nHow:'How it works',nVer:'Versions',nTeam:'Team',
h1:'Know exactly what your rooftop plants need',
h2:'Growbit measures your soil and the air, compares them with your plant, and tells you in English or Urdu when to water, shade, or leave it alone.',
b1:'Open dashboard',b2:'How it works',
dTitle:'Live dashboard',dLead:'Readings from your own Growbit device, refreshed every few seconds.',
cnChange:'Connection',cnOn:'Connected',cnOff:'Not connected',cnTry:'Connecting...',cnWifi:'Home Wi-Fi',cnCloud:'Cloud',
cnHost:'Device address',cnHostPh:'192.168.x.x or growbit.local',cnKey:'Control key',cnFb:'Firebase database URL',cnAuth:'Database secret (optional)',cnDev:'Device ID',
cnFind:'Find my device',cnSave:'Save and connect',
cnHere:'This page is served by your Growbit, so it is already connected. Enter the control key to change settings.',
cnSteps:['Power the Growbit from USB and wait about 15 seconds.','Join this phone or computer to the same Wi-Fi or hotspot as the device.','Press Find my device. If it is not found, type the IP address shown in the Arduino Serial Monitor.'],
m_find:'Looking for your device...',m_found:'Found your device at {x}.',m_none:'No device found. Check the three steps above, or type its IP address.',
m_key:'Wrong control key. Use the key from config.h.',m_mixed:'This page is on https, so the browser blocks direct access to the device. Open the downloaded file instead, or use Cloud mode.',
m_stale:'The device has not reported for over 3 minutes.',m_nofb:'Enter your Firebase database URL first.',m_saved:'Saved.',m_unreach:'Cannot reach the device.',
m_sent:'Sent. The device applies it within about 20 seconds.',m_done:'Done.',m_plant:'Plant changed: {x}',
a_water:'Water now',a_shade:'Move to shade',a_ok:'All good, leave it',a_wet:'Too wet: hold watering',a_fault:'Sensor fault: check wiring',a_cold:'Too cold: shelter the plant',a_dry:'Air is dry: mist nearby',a_dark:'Not enough light: move it',a_off:'Cannot reach the device',a_wait:'Connecting...',
y_water:'Soil is below this plant’s ideal range.',y_shade:'Too hot or too bright for this plant.',y_ok:'Everything is within the ideal range.',y_wet:'Soil holds more water than the plant needs.',y_fault:'A sensor gives a wrong reading. Check its wires.',y_cold:'Temperature is below what this plant likes.',y_dry:'Humidity is below the plant’s comfortable level.',y_dark:'The plant needs more light than it gets here.',y_off:'Check that this phone or computer and the device are on the same Wi-Fi, then open Connection.',y_wait:'The first reading takes a few seconds.',
plant:'Plant',soil:'Soil moisture',temp:'Temperature',hum:'Humidity',light:'Sunlight',stLow:'Low',stHigh:'High',stOk:'In range',
rng:'Ideal {a}–{b} {u}',rngAbove:'Ideal above {a} {u}',
hist:'History',histNote:'Last {n} readings, one every {m} min',histNone:'Collecting history. A reading is saved every 10 minutes.',now:'now',ago:'{x} ago',
ctl:'Controls',measure:'Measure now',every:'Measure every',ledOn:'Status light on',
calT:'Calibrate soil sensor',calYes:'Calibrated (dry {d}, wet {w}).',calNo:'Not calibrated yet. Moisture is approximate.',
calSteps:['Hold the probe in dry air, then press Set dry.','Put the probe in a glass of water up to the line, then press Set wet.'],
setDry:'Set dry',setWet:'Set wet',resetCal:'Reset',raw:'Sensor value: {x}',evt:'Recent events',
upd:'Updated {x} s ago',sig:'Signal {x} dBm',needCal:'Needs calibration',s:'s',min:'min',hr:'hour',
wTitle:'How it works',wLead:'Three steps, no technical skills needed.',
wSteps:[['Place','Push the probe into the soil of your pot. Keep the box beside it, out of sun and rain.'],['Sense','Every 30 seconds (adjustable in the app) it measures soil moisture, air temperature, humidity and light.'],['Advise','The app compares the readings with your plant’s ideal range and says what to do. The LED shows the same message without a phone.']],
partsT:'What is inside',thPart:'Part',thDoes:'What it does',
parts:[['Capacitive soil probe','Measures how much water is in the soil. It has no exposed metal, so it resists corrosion, and it is powered only while measuring.'],['DHT22','Measures air temperature and humidity.'],['Light sensor (LDR)','Tells how bright the spot is.'],['ESP32','The brain: reads the sensors, decides the advice and serves this dashboard over Wi-Fi.'],['Status LED','Shows the state of the device without a phone.']],
decT:'How the advice is decided',dec:'Every plant has an ideal range for soil moisture, temperature, humidity and light. A reading outside the range creates advice. To stop it flickering, advice clears only after the reading moves a little back inside the range, and the device does not complain about darkness at night. If a sensor fails, it reports a fault instead of showing a wrong number.',
ledT:'What the LED means',
ledg:[['var(--ok)','One short flash every 3 seconds: all good'],['var(--bl)','Double flash: needs water'],['var(--am)','Slow blink: another warning (heat, cold, light, wetness)'],['var(--rd)','Fast blink: sensor fault'],['#8a8a8a','Medium blink: no Wi-Fi']],
vTitle:'Choose your Growbit',vLead:'Local parts, no hub and no subscription. A worn probe costs about Rs 350 to replace.',
vNote:'Prices are estimated retail prices. Basic is built and tested. Plus and Auto are planned.',
vers:[['Basic','4,500','Built and tested',['Soil, air and light sensing','English and Urdu advice','Status LED','Live dashboard over Wi-Fi','USB powered']],['Plus','6,900','Planned',['Everything in Basic','Solar panel and battery','More accurate air sensor']],['Auto','7,600','Planned',['Everything in Plus','Automatic watering pump','Skips watering when rain is due']]],
tTitle:'Team and contact',tLead:'Questions or feedback? Reach us anytime.',lead:'Group leader',member:'Team member',idl:'ID',
uni:'Air University, Islamabad',sup:'Supervisor: Sir Umer Farooq',proj:'ICT End Semester Project',doc:'Open the engineering design document',
ft:'Growbit · ICT End Semester Project · Air University, Islamabad · Prices are estimates'},
ur:{
nDash:'ڈیش بورڈ',nHow:'کیسے کام کرتا ہے',nVer:'ورژنز',nTeam:'ٹیم',
h1:'جانیں کہ آپ کے چھت کے پودوں کو بالکل کیا چاہیے',
h2:'گروبٹ مٹی اور ہوا کو ناپتا ہے، آپ کے پودے سے موازنہ کرتا ہے اور اردو یا انگریزی میں بتاتا ہے کہ کب پانی دینا ہے، کب سایہ کرنا ہے اور کب کچھ نہیں کرنا۔',
b1:'ڈیش بورڈ کھولیں',b2:'کیسے کام کرتا ہے',
dTitle:'لائیو ڈیش بورڈ',dLead:'آپ کے اپنے گروبٹ ڈیوائس کی ریڈنگز، ہر چند سیکنڈ میں اپڈیٹ۔',
cnChange:'کنکشن',cnOn:'جڑا ہوا',cnOff:'جڑا نہیں',cnTry:'جڑ رہا ہے...',cnWifi:'گھر کا وائی فائی',cnCloud:'کلاؤڈ',
cnHost:'ڈیوائس کا پتہ',cnHostPh:'192.168.x.x یا growbit.local',cnKey:'کنٹرول کی',cnFb:'فائر بیس ڈیٹا بیس یو آر ایل',cnAuth:'ڈیٹا بیس سیکرٹ (اختیاری)',cnDev:'ڈیوائس آئی ڈی',
cnFind:'میرا ڈیوائس تلاش کریں',cnSave:'محفوظ کریں اور جڑیں',
cnHere:'یہ صفحہ آپ کے گروبٹ ہی سے چل رہا ہے، اس لیے پہلے سے جڑا ہوا ہے۔ سیٹنگز بدلنے کے لیے کنٹرول کی درج کریں۔',
cnSteps:['گروبٹ کو یو ایس بی سے بجلی دیں اور تقریباً 15 سیکنڈ انتظار کریں۔','اس فون یا کمپیوٹر کو ڈیوائس والے وائی فائی یا ہاٹ سپاٹ سے جوڑیں۔','"میرا ڈیوائس تلاش کریں" دبائیں۔ نہ ملے تو آرڈوینو سیریل مانیٹر میں دکھائی دینے والا آئی پی ایڈریس لکھیں۔'],
m_find:'ڈیوائس تلاش ہو رہا ہے...',m_found:'ڈیوائس مل گیا: {x}',m_none:'ڈیوائس نہیں ملا۔ اوپر کے تین مراحل دیکھیں یا اس کا آئی پی ایڈریس لکھیں۔',
m_key:'کنٹرول کی غلط ہے۔ config.h والی کی استعمال کریں۔',m_mixed:'یہ صفحہ https پر ہے اس لیے براؤزر ڈیوائس تک براہ راست رسائی روکتا ہے۔ ڈاؤن لوڈ کی ہوئی فائل کھولیں یا کلاؤڈ موڈ استعمال کریں۔',
m_stale:'ڈیوائس نے 3 منٹ سے زیادہ سے کوئی ریڈنگ نہیں بھیجی۔',m_nofb:'پہلے اپنا فائر بیس ڈیٹا بیس یو آر ایل لکھیں۔',m_saved:'محفوظ ہو گیا۔',m_unreach:'ڈیوائس سے رابطہ نہیں ہو رہا۔',
m_sent:'بھیج دیا۔ ڈیوائس تقریباً 20 سیکنڈ میں لاگو کرے گی۔',m_done:'ہو گیا۔',m_plant:'پودا تبدیل: {x}',
a_water:'ابھی پانی دیں',a_shade:'سائے میں منتقل کریں',a_ok:'سب ٹھیک ہے، کچھ نہ کریں',a_wet:'پانی زیادہ ہے، رک جائیں',a_fault:'سینسر میں خرابی، تاریں چیک کریں',a_cold:'بہت ٹھنڈ ہے، پودے کو پناہ دیں',a_dry:'ہوا خشک ہے، آس پاس چھڑکاؤ کریں',a_dark:'روشنی کم ہے، جگہ بدلیں',a_off:'ڈیوائس سے رابطہ نہیں ہو رہا',a_wait:'جڑ رہا ہے...',
y_water:'مٹی اس پودے کی مناسب حد سے خشک ہے۔',y_shade:'اس پودے کے لیے گرمی یا دھوپ بہت زیادہ ہے۔',y_ok:'سب کچھ مناسب حد میں ہے۔',y_wet:'مٹی میں پودے کی ضرورت سے زیادہ پانی ہے۔',y_fault:'کسی سینسر کی ریڈنگ غلط ہے۔ اس کی تاریں دیکھیں۔',y_cold:'درجہ حرارت اس پودے کی پسند سے کم ہے۔',y_dry:'ہوا کی نمی پودے کے لیے کم ہے۔',y_dark:'پودے کو یہاں ملنے والی روشنی سے زیادہ چاہیے۔',y_off:'یقینی بنائیں کہ یہ فون یا کمپیوٹر اور ڈیوائس ایک ہی وائی فائی پر ہیں، پھر کنکشن کھولیں۔',y_wait:'پہلی ریڈنگ میں چند سیکنڈ لگتے ہیں۔',
plant:'پودا',soil:'مٹی کی نمی',temp:'درجہ حرارت',hum:'ہوا میں نمی',light:'دھوپ',stLow:'کم',stHigh:'زیادہ',stOk:'مناسب',
rng:'مناسب حد {a}–{b} {u}',rngAbove:'مناسب حد: {a} {u} سے اوپر',
hist:'تاریخ',histNote:'آخری {n} ریڈنگز، ہر {m} منٹ بعد',histNone:'تاریخ جمع ہو رہی ہے۔ ریڈنگ ہر 10 منٹ بعد محفوظ ہوتی ہے۔',now:'اب',ago:'{x} پہلے',
ctl:'کنٹرول',measure:'ابھی ناپیں',every:'ناپنے کا وقفہ',ledOn:'اسٹیٹس لائٹ آن',
calT:'مٹی کے سینسر کی کیلیبریشن',calYes:'کیلیبریٹڈ (خشک {d}، گیلا {w})۔',calNo:'ابھی کیلیبریٹ نہیں ہوا۔ نمی اندازاً ہے۔',
calSteps:['پروب کو خشک ہوا میں رکھیں، پھر "خشک سیٹ کریں" دبائیں۔','پروب کو پانی کے گلاس میں لکیر تک ڈبوئیں، پھر "گیلا سیٹ کریں" دبائیں۔'],
setDry:'خشک سیٹ کریں',setWet:'گیلا سیٹ کریں',resetCal:'ری سیٹ',raw:'سینسر ویلیو: {x}',evt:'حالیہ واقعات',
upd:'اپڈیٹ: {x} سیکنڈ پہلے',sig:'سگنل {x} dBm',needCal:'کیلیبریشن درکار',s:'سیکنڈ',min:'منٹ',hr:'گھنٹہ',
wTitle:'کیسے کام کرتا ہے',wLead:'تین آسان مراحل، کسی تکنیکی مہارت کی ضرورت نہیں۔',
wSteps:[['لگائیں','پروب کو گملے کی مٹی میں دبائیں۔ ڈبہ دھوپ اور بارش سے بچا کر اس کے قریب رکھیں۔'],['ناپیں','ہر 30 سیکنڈ بعد (ایپ سے بدلا جا سکتا ہے) یہ مٹی کی نمی، درجہ حرارت، ہوا کی نمی اور روشنی ناپتا ہے۔'],['مشورہ لیں','ایپ ریڈنگز کو آپ کے پودے کی مناسب حد سے ملا کر بتاتی ہے کہ کیا کرنا ہے۔ ایل ای ڈی فون کے بغیر وہی پیغام دکھاتی ہے۔']],
partsT:'اندر کیا ہے',thPart:'پرزہ',thDoes:'کام',
parts:[['کیپیسیٹو مٹی پروب','مٹی میں پانی کی مقدار ناپتا ہے۔ کھلی دھات نہیں ہوتی اس لیے زنگ کم لگتا ہے، اور یہ صرف ناپتے وقت چلتا ہے۔'],['DHT22','ہوا کا درجہ حرارت اور نمی ناپتا ہے۔'],['روشنی کا سینسر (LDR)','بتاتا ہے کہ جگہ کتنی روشن ہے۔'],['ESP32','ڈیوائس کا دماغ: سینسر پڑھتا ہے، مشورہ طے کرتا ہے اور وائی فائی پر یہ ڈیش بورڈ دیتا ہے۔'],['اسٹیٹس ایل ای ڈی','فون کے بغیر ڈیوائس کی حالت دکھاتی ہے۔']],
decT:'مشورہ کیسے طے ہوتا ہے',dec:'ہر پودے کی مٹی کی نمی، درجہ حرارت، ہوا کی نمی اور روشنی کی ایک مناسب حد ہے۔ ریڈنگ حد سے باہر ہو تو مشورہ بنتا ہے۔ بار بار بدلنے سے بچنے کے لیے مشورہ تب ہٹتا ہے جب ریڈنگ حد کے اندر تھوڑا واپس آ جائے، اور رات کو اندھیرے کی شکایت نہیں کی جاتی۔ سینسر خراب ہو تو غلط نمبر دکھانے کے بجائے خرابی بتاتا ہے۔',
ledT:'ایل ای ڈی کا مطلب',
ledg:[['var(--ok)','ہر 3 سیکنڈ بعد ایک مختصر چمک: سب ٹھیک ہے'],['var(--bl)','دوہری چمک: پانی کی ضرورت ہے'],['var(--am)','آہستہ جھپکنا: دوسری تنبیہ (گرمی، سردی، روشنی، نمی)'],['var(--rd)','تیز جھپکنا: سینسر میں خرابی'],['#8a8a8a','درمیانی جھپکنا: وائی فائی نہیں']],
vTitle:'اپنا گروبٹ منتخب کریں',vLead:'مقامی پرزے، کوئی ہب نہیں اور کوئی سبسکرپشن نہیں۔ خراب پروب بدلنے کا خرچ تقریباً 350 روپے ہے۔',
vNote:'قیمتیں تخمینی ریٹیل قیمتیں ہیں۔ بیسک تیار اور آزمایا جا چکا ہے، پلس اور آٹو منصوبے میں ہیں۔',
vers:[['بیسک','4,500','تیار اور آزمایا ہوا',['مٹی، ہوا اور روشنی کی پیمائش','اردو اور انگریزی مشورہ','اسٹیٹس ایل ای ڈی','وائی فائی پر لائیو ڈیش بورڈ','یو ایس بی سے چلتا ہے']],['پلس','6,900','منصوبے میں',['بیسک کی تمام خصوصیات','سولر پینل اور بیٹری','زیادہ درست ہوا کا سینسر']],['آٹو','7,600','منصوبے میں',['پلس کی تمام خصوصیات','خودکار پانی کا پمپ','بارش متوقع ہو تو پانی نہیں دیتا']]],
tTitle:'ٹیم اور رابطہ',tLead:'سوال یا رائے؟ کسی بھی وقت رابطہ کریں۔',lead:'گروپ لیڈر',member:'ٹیم ممبر',idl:'آئی ڈی',
uni:'ایئر یونیورسٹی، اسلام آباد',sup:'نگران: سر عمر فاروق',proj:'آئی سی ٹی اینڈ سمسٹر پروجیکٹ',doc:'انجینئرنگ ڈیزائن دستاویز کھولیں',
ft:'گروبٹ · آئی سی ٹی اینڈ سمسٹر پروجیکٹ · ایئر یونیورسٹی، اسلام آباد · قیمتیں تخمینی ہیں'}};

var L='en',S={ok:false,tried:false,fails:0,data:null,fetchedAt:0,pending:null,pendUntil:0,lastLevel:'',tab:'soil',userOpened:false,inflight:false,busy:{}};
var H={n:0,interval:600,soil:[],temp:[],hum:[],light:[]};
var CFG={mode:'local',host:'',fb:'',auth:'',dev:'growbit-1',key:'',last:''};
try{Object.assign(CFG,JSON.parse(localStorage.getItem('gbcfg')||'{}'))}catch(e){}
var HAS_CFG=!!(CFG.host||CFG.fb);
function saveCfg(){try{localStorage.setItem('gbcfg',JSON.stringify(CFG))}catch(e){}}
function t(k,v){var s=T[L][k];if(s==null)s=T.en[k];if(s==null)return k;if(v)for(var x in v)s=s.split('{'+x+'}').join(v[x]);return s}
function setText(el,v){if(el&&el.textContent!==v)el.textContent=v}
function esc(n){return n}
/* ---------- toast ---------- */
var toastTimer;
function toast(m,err){var b=$('toastb');b.textContent=m;b.className='show'+(err?' err':'');clearTimeout(toastTimer);toastTimer=setTimeout(function(){b.className=''},err?5000:2800)}
/* ---------- transport ---------- */
function normBase(h){h=(h||'').trim();if(!/^https?:\/\//.test(h))h='http://'+h;return h.replace(/\/+$/,'')}
function origin(){return DEVICE_BUILD?'':normBase(CFG.host)}
function blocked(){return !DEVICE_BUILD&&CFG.mode==='local'&&location.protocol==='https:'&&!/^https:/.test((CFG.host||'').trim())}
function req(url,opt,ms){var c=new AbortController(),tm=setTimeout(function(){c.abort()},ms||6000);
return fetch(url,Object.assign({cache:'no-store',signal:c.signal},opt||{})).then(function(r){clearTimeout(tm);return r},function(e){clearTimeout(tm);throw e})}
function getJSON(url,ms){return req(url,null,ms).then(function(r){if(!r.ok)throw new Error('http'+r.status);return r.json()})}
function fbu(node,q){return (CFG.fb||'').trim().replace(/\/+$/,'')+'/growbit/'+encodeURIComponent(CFG.dev||'growbit-1')+'/'+node+'.json?'+(CFG.auth?'auth='+encodeURIComponent(CFG.auth)+'&':'')+(q||'')}
function isCloud(){return !DEVICE_BUILD&&CFG.mode==='cloud'}
function fetchStatus(){
 if(isCloud()){if(!CFG.fb)return Promise.reject(new Error('nofb'));
  return getJSON(fbu('latest')).then(function(j){if(!j||!j.readings)throw new Error('empty');if(j.ts&&Date.now()-j.ts>180000)throw new Error('stale');return j})}
 if(blocked())return Promise.reject(new Error('mixed'));
 if(!DEVICE_BUILD&&!CFG.host)return Promise.reject(new Error('nohost'));
 return getJSON(origin()+'/api/status')}
function fetchHist(){
 if(isCloud()){if(!CFG.fb)return Promise.reject(0);
  return getJSON(fbu('history','orderBy=%22%24key%22&limitToLast=24')).then(function(o){var k=Object.keys(o||{}).sort(),r={interval:600,soil:[],temp:[],hum:[],light:[]};
   k.forEach(function(x){var p=o[x];r.soil.push(p.soil<0?null:p.soil);r.temp.push(p.temp);r.hum.push(p.hum);r.light.push(p.light)});return r})}
 if(blocked()||(!DEVICE_BUILD&&!CFG.host))return Promise.reject(0);
 return getJSON(origin()+'/api/history?n=24').then(function(j){var r={interval:j.interval_s||600,soil:[],temp:[],hum:[],light:[]};
  j.points.forEach(function(p){r.soil.push(p.soil_pct);r.temp.push(p.temp_c);r.hum.push(p.hum_pct);r.light.push(p.light_pct)});return r})}
/* send(kind,params) -> Promise<{ok,msg,key}> */
function send(kind,p){
 p=p||{};
 if(isCloud()){
  if(!CFG.fb)return Promise.resolve({ok:false,msg:t('m_nofb')});
  var c={};
  if(kind==='plant')c.plant=p.id;else if(kind==='measure')c.action='measure';
  else if(kind==='settings'){if(p.interval!=null)c.interval=+p.interval;if(p.led!=null)c.led=!!+p.led}
  else c.action='calibrate_'+kind;
  return req(fbu('command'),{method:'PATCH',body:JSON.stringify(c)}).then(function(r){return r.ok?{ok:true,msg:t('m_sent')}:{ok:false,msg:t('m_unreach')}},function(){return {ok:false,msg:t('m_unreach')}})}
 if(blocked())return Promise.resolve({ok:false,msg:t('m_mixed')});
 var path=kind==='plant'?'/api/plant':kind==='measure'?'/api/measure':kind==='settings'?'/api/settings':'/api/calibrate';
 var q={key:CFG.key||''};for(var x in p)q[x]=p[x];if(kind==='dry'||kind==='wet'||kind==='reset')q.point=kind;
 return req(origin()+path,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(q)},8000)
  .then(function(r){return r.json().catch(function(){return {}}).then(function(j){
    if(r.status===401)return {ok:false,key:true,msg:t('m_key')};
    return j.ok?{ok:true,msg:t('m_done')}:{ok:false,msg:j.error||t('m_unreach')}})},
  function(){return {ok:false,msg:t('m_unreach')}})}
/* ---------- connection UI ---------- */
function setConn(state,detail){
 S.conn=state;
 var txt=state==='on'?t('cnOn')+(detail?' · '+detail:''):state==='try'?t('cnTry'):t('cnOff');
 ['hdot','cdot'].forEach(function(i){$(i).className='dot '+(state==='on'?'on':state==='try'?'try':'off')});
 setText($('cstat'),txt);setText($('htxt'),state==='on'?t('cnOn'):state==='try'?t('cnTry'):t('cnOff'))}
function cmsg(m,cls){var e=$('cmsg');e.textContent=m||'';e.className='msg'+(cls?' '+cls:'')}
function openConn(open){var d=$('conn');if(d.open!==open){S.prog=true;d.open=open;setTimeout(function(){S.prog=false},0)}}
function showMode(){var c=CFG.mode==='cloud';$('rowL').hidden=c;$('rowC').hidden=!c;$('cfind').hidden=c;
 [].forEach.call($('cseg').children,function(b){b.setAttribute('aria-pressed',String(b.dataset.mode===CFG.mode))});
 if(!c&&blocked())cmsg(t('m_mixed'),'err')}
function loadFields(){$('chost').value=CFG.host;$('ckey').value=CFG.key;$('cfb').value=CFG.fb;$('cauth').value=CFG.auth;$('cdev').value=CFG.dev;showMode()}
function readFields(){CFG.host=$('chost').value.trim();CFG.key=$('ckey').value;CFG.fb=$('cfb').value.trim();CFG.auth=$('cauth').value;CFG.dev=$('cdev').value.trim()||'growbit-1'}
function firstOk(ps){return new Promise(function(res,rej){var n=ps.length,done=false;if(!n)return rej();ps.forEach(function(p){p.then(function(v){if(!done){done=true;res(v)}},function(){if(--n===0&&!done)rej()})})})}
function findDevice(){
 if(location.protocol==='https:'){cmsg(t('m_mixed'),'err');return Promise.resolve(false)}
 cmsg(t('m_find'));setConn('try');
 var seen={},c=[CFG.host,CFG.last,'growbit.local','192.168.4.1'].filter(function(h){h=(h||'').trim();if(!h||seen[h])return false;seen[h]=1;return true});
 return firstOk(c.map(function(h){return getJSON(normBase(h)+'/api/status',2500).then(function(j){if(!j||!j.readings)throw 0;return {h:h,j:j}})}))
 .then(function(r){CFG.host=r.h;if(r.j.wifi&&r.j.wifi.ip)CFG.last=r.j.wifi.ip;CFG.mode='local';saveCfg();loadFields();cmsg(t('m_found',{x:r.h}),'ok');S.fails=0;schedule(0);return true},
  function(){setConn('off');cmsg(t('m_none'),'err');openConn(true);return false})}
function saveConnect(){readFields();if(CFG.mode==='cloud'&&!CFG.fb){cmsg(t('m_nofb'),'err');return}
 saveCfg();cmsg(t('m_saved'),'ok');S.tried=false;S.ok=false;S.fails=0;setConn('try');schedule(0);loadHist()}
/* ---------- plant data helpers ---------- */
var MET=[
 {k:'soil',u:'%',min:0,max:100,v:function(d){return d.readings.soil_pct},lo:function(p){return p.moist_min},hi:function(p){return p.moist_max}},
 {k:'temp',u:'°C',min:0,max:50,v:function(d){return d.readings.temp_c},lo:function(p){return p.temp_min},hi:function(p){return p.temp_max}},
 {k:'hum',u:'%',min:0,max:100,v:function(d){return d.readings.hum_pct},lo:function(p){return p.hum_min},hi:function(){return 100}},
 {k:'light',u:'%',min:0,max:100,v:function(d){return d.readings.light_pct},lo:function(p){return p.light_min},hi:function(p){return p.light_max}}];
var MAP={soil_fault:'fault',dht_fault:'fault',water:'water',too_wet:'wet',hot:'shade',bright:'shade',cold:'cold',dry_air:'dry',dark:'dark'};
var COLORS={water:'#d32f2f',shade:'#f9a825',ok:'#2e9e5b',wet:'#1e88e5',fault:'#d32f2f',cold:'#1e88e5',dry:'#f9a825',dark:'#f9a825',off:'#8a8a8a',wait:'#8a8a8a'};
function stateOf(d){var rd=d.readings,st=d.status,k='ok',idx=-1,i;
 if(!rd.valid)return {k:'wait',adv:''};
 for(i=0;i<st.codes.length;i++){if(MAP[st.codes[i]]){k=MAP[st.codes[i]];idx=i;break}}
 return {k:k,adv:idx>=0?st.advice[idx]:''}}
function curPlant(){var d=S.data;if(S.pending&&Date.now()<S.pendUntil)return S.pending;S.pending=null;return d?d.plant.id:null}
/* ---------- build static UI ---------- */
function mk(tag,cls,html){var e=document.createElement(tag);if(cls)e.className=cls;if(html!=null)e.innerHTML=html;return e}
function buildStatic(){
 document.querySelectorAll('[data-i]').forEach(function(e){setText(e,t(e.dataset.i))});
 document.querySelectorAll('[data-ph]').forEach(function(e){e.placeholder=t(e.dataset.ph)});
 var ol=$('csteps');ol.innerHTML='';T[L].cnSteps.forEach(function(s){ol.appendChild(mk('li','',null)).textContent=s});
 ol=$('calsteps');ol.innerHTML='';T[L].calSteps.forEach(function(s){ol.appendChild(mk('li','',null)).textContent=s});
 var pl=$('plants');pl.innerHTML='';PLANTS.forEach(function(p){var b=mk('button','',null);b.type='button';b.dataset.id=p[0];b.textContent=L==='ur'?p[2]:p[1];b.onclick=function(){choosePlant(p[0])};pl.appendChild(b)});
 var ms=$('mets');ms.innerHTML='';MET.forEach(function(m){var c=mk('div','c m',
  '<div class="top"><span class="lb"></span><em class="st n"></em></div><div class="num"><span>--</span><small>'+m.u+'</small></div><div class="track"><b class="band"></b><i class="fill"></i></div><div class="rng"></div>');
  c.id='mc_'+m.k;c.querySelector('.lb').textContent=t(m.k);ms.appendChild(c)});
 var tb=$('tabs');tb.innerHTML='';MET.forEach(function(m){var b=mk('button','',null);b.type='button';b.textContent=t(m.k);b.dataset.k=m.k;b.setAttribute('aria-pressed',String(S.tab===m.k));b.onclick=function(){S.tab=m.k;[].forEach.call(tb.children,function(x){x.setAttribute('aria-pressed',String(x.dataset.k===S.tab))});drawChart()};tb.appendChild(b)});
 var ws=$('wsteps');ws.innerHTML='';T[L].wSteps.forEach(function(s){var c=mk('div','c step','<b></b><p></p>');c.children[0].textContent=s[0];c.children[1].textContent=s[1];ws.appendChild(c)});
 var pt=$('parts');pt.innerHTML='';T[L].parts.forEach(function(r){var tr=mk('tr','','<td><b></b></td><td></td>');tr.querySelector('b').textContent=r[0];tr.children[1].textContent=r[1];pt.appendChild(tr)});
 var lg=$('ledg');lg.innerHTML='';T[L].ledg.forEach(function(r){var d=mk('div','','<i></i><span></span>');d.children[0].style.background=r[0];d.children[1].textContent=r[1];lg.appendChild(d)});
 var vg=$('vg');vg.innerHTML='';T[L].vers.forEach(function(v,i){var c=mk('div','c','<span class="tag"></span><h3 style="margin:10px 0 0;font-size:22px"></h3><div class="pr"><small>Rs</small> <span></span></div><ul></ul>');
  c.querySelector('.tag').textContent=v[2];c.querySelector('h3').textContent=v[0];c.querySelector('.pr span').textContent=v[1];
  var u=c.querySelector('ul');v[3].forEach(function(f){u.appendChild(mk('li','',null)).textContent=f});vg.appendChild(c)});
 var iv=$('ivl'),cur=iv.value;iv.innerHTML='';[10,30,60,300,900,3600].forEach(function(s){iv.add(new Option(fmtSec(s),s))});if(cur)iv.value=cur;
 $('lang').textContent=L==='en'?'اردو':'English';
 document.documentElement.lang=L;document.documentElement.dir=L==='ur'?'rtl':'ltr';
 $('chere').hidden=!DEVICE_BUILD;
 if(DEVICE_BUILD){['cseg','lhost','cfind','csave','csteps','rowC'].forEach(function(i){$(i).hidden=true});$('csave').hidden=false}
 setConn(S.conn||'try',S.detail);S.last={};render()}
function fmtSec(s){return s<60?s+' '+t('s'):s<3600?(s/60)+' '+t('min'):(s/3600)+' '+t('hr')}
/* ---------- render ---------- */
function setIv(sec){var iv=$('ivl');if(![].some.call(iv.options,function(o){return +o.value===sec})){iv.add(new Option(fmtSec(sec),sec))}iv.value=sec}
function render(){
 var d=S.data,ok=S.ok&&d,k,st;
 if(ok){st=stateOf(d);k=st.k}else k=S.tried?'off':'wait';
 var led=$('led');led.style.background=led.style.color=COLORS[k];
 setText($('adv'),t('a_'+k));
 var why=ok&&st.adv&&L==='en'?st.adv:t('y_'+k);
 if(!ok&&S.errKey)why=t(S.errKey);
 setText($('why'),why);
 // plant chips
 var cp=curPlant();[].forEach.call($('plants').children,function(b){var on=b.dataset.id===cp;if(b.getAttribute('aria-pressed')!==String(on))b.setAttribute('aria-pressed',String(on));b.className=(S.pending&&on&&d&&d.plant.id!==cp)?'pend':''});
 // metrics
 var p=ok?d.plant:null;
 MET.forEach(function(m){var c=$('mc_'+m.k),v=ok?m.v(d):null,num=c.querySelector('.num span'),fill=c.querySelector('.fill'),band=c.querySelector('.band'),stt=c.querySelector('.st'),rg=c.querySelector('.rng');
  setText(num,v==null||!ok?'--':String(v));
  var pct=v==null||!ok?0:Math.max(0,Math.min(100,(v-m.min)/(m.max-m.min)*100));fill.style.width=pct+'%';
  if(p){var lo=m.lo(p),hi=m.hi(p),a=(Math.max(lo,m.min)-m.min)/(m.max-m.min)*100,b=(Math.min(hi,m.max)-m.min)/(m.max-m.min)*100;
   band.style.insetInlineStart=a+'%';band.style.width=Math.max(0,b-a)+'%';
   setText(rg,hi>=m.max&&m.k==='hum'?t('rngAbove',{a:lo,u:m.u}):t('rng',{a:lo,b:hi,u:m.u}));
   if(v==null){setText(stt,'');stt.className='st n';fill.className='fill'}
   else if(v<lo){setText(stt,t('stLow'));stt.className='st '+(m.k==='light'?'n':'w');fill.className='fill'+(m.k==='light'?'':' w')}
   else if(v>hi){setText(stt,t('stHigh'));stt.className='st w';fill.className='fill w'}
   else{setText(stt,t('stOk'));stt.className='st';fill.className='fill'}}
  else{setText(rg,'');setText(stt,'');band.style.width='0'}
  c.querySelector('.lb').textContent!==t(m.k)&&(c.querySelector('.lb').textContent=t(m.k))});
 // meta
 var meta=$('meta');var parts=[];
 if(ok){parts.push(t('upd',{x:ageNow()}));parts.push(t('sig',{x:d.wifi.rssi}));if(!d.calibration.calibrated)parts.push(t('needCal'))}
 var mt=parts.join('  ·  ');setText(meta,mt);
 // controls
 if(ok){setText($('rawv'),t('raw',{x:d.readings.soil_raw==null?'--':d.readings.soil_raw}));
  if(document.activeElement!==$('ivl')&&!S.busy.settings)setIv(d.settings.interval_s);
  if(document.activeElement!==$('led2')&&!S.busy.settings)$('led2').checked=!!d.settings.led;
  setText($('calst'),d.calibration.calibrated?t('calYes',{d:d.calibration.dry,w:d.calibration.wet}):t('calNo'))}
 else{setText($('rawv'),'');setText($('calst'),'')}
 // connection labels
 if(ok){var det=isCloud()?(CFG.dev||''):(DEVICE_BUILD?(d.wifi.ip||location.hostname):CFG.host);S.detail=det;setConn('on',det)}
 else if(S.tried){S.detail='';setConn('off')}
 // events
 var key=ok?k+'|'+d.plant.id:'';
 if(ok&&key!==S.lastLevel){if(S.lastLevel!==''||true){logEvent(t('a_'+k))}S.lastLevel=key}
 [].forEach.call(document.querySelectorAll('#plants button, #ms, #cd, #cw, #cr'),function(b){b.disabled=!ok&&b.id!==''&&false});
 drawChart()}
function ageNow(){var d=S.data;return Math.max(0,Math.round((d.readings.age_s||0)+(Date.now()-S.fetchedAt)/1000))}
function logEvent(m){var li=document.createElement('li'),n=new Date();li.textContent=n.toLocaleTimeString([],{hour:'2-digit',minute:'2-digit'})+'  ·  '+m;var lg=$('lg');lg.insertBefore(li,lg.firstChild);while(lg.children.length>20)lg.removeChild(lg.lastChild)}
/* ---------- chart ---------- */
var lastChartKey='';
function drawChart(){
 var el=$('chart'),m=MET.filter(function(x){return x.k===S.tab})[0],arr=(H[S.tab]||[]).map(function(v){return v==null?null:+v});
 var vals=arr.filter(function(v){return v!=null}),p=S.data&&S.ok?S.data.plant:null;
 var w=Math.max(260,el.clientWidth||320),h=140,key=[w,S.tab,arr.join(','),p?m.lo(p)+'-'+m.hi(p):'',L,document.documentElement.getAttribute('data-theme')].join('|');
 if(key===lastChartKey)return;lastChartKey=key;
 if(vals.length<2){el.innerHTML='';setText($('hnote'),t('histNone'));return}
 setText($('hnote'),t('histNote',{n:arr.length,m:Math.round(H.interval/60)}));
 var pl=34,pr=10,pt=10,pb=22,iw=w-pl-pr,ih=h-pt-pb,lo=m.min,hi=m.max;
 if(S.tab==='temp'){var mx=Math.max.apply(null,vals),mn=Math.min.apply(null,vals);hi=Math.max(40,Math.ceil(mx/5)*5+5);lo=Math.min(0,Math.floor(mn/5)*5)}
 function X(i){return pl+(arr.length===1?0:i/(arr.length-1)*iw)}function Y(v){return pt+ih-(v-lo)/(hi-lo)*ih}
 var s='<svg viewBox="0 0 '+w+' '+h+'" role="img" aria-label="'+t(S.tab)+'">';
 if(p){var a=Y(Math.min(m.hi(p),hi)),b=Y(Math.max(m.lo(p),lo));s+='<rect x="'+pl+'" y="'+a.toFixed(1)+'" width="'+iw+'" height="'+Math.max(0,b-a).toFixed(1)+'" style="fill:var(--ac2)"/>'}
 for(var g=0;g<=2;g++){var gv=lo+(hi-lo)*g/2,gy=Y(gv).toFixed(1);s+='<line x1="'+pl+'" x2="'+(w-pr)+'" y1="'+gy+'" y2="'+gy+'" style="stroke:var(--ln)" stroke-width="1"/><text x="'+(pl-6)+'" y="'+(+gy+4)+'" text-anchor="end" font-size="11" style="fill:var(--mu)">'+Math.round(gv)+'</text>'}
 var pts=[],seg=[];arr.forEach(function(v,i){if(v==null){if(seg.length)pts.push(seg);seg=[]}else seg.push(X(i).toFixed(1)+','+Y(v).toFixed(1))});if(seg.length)pts.push(seg);
 pts.forEach(function(sg){if(sg.length>1)s+='<polyline points="'+sg.join(' ')+'" fill="none" stroke-width="2.4" stroke-linejoin="round" stroke-linecap="round" style="stroke:var(--ac)"/>'});
 var li=arr.length-1;while(li>0&&arr[li]==null)li--;if(arr[li]!=null)s+='<circle cx="'+X(li).toFixed(1)+'" cy="'+Y(arr[li]).toFixed(1)+'" r="4" style="fill:var(--ac)"/>';
 var span=Math.round((arr.length-1)*H.interval/60);
 s+='<text x="'+pl+'" y="'+(h-5)+'" font-size="11" style="fill:var(--mu)">'+(span>=60?Math.round(span/60)+' '+t('hr'):span+' '+t('min'))+'</text><text x="'+(w-pr)+'" y="'+(h-5)+'" text-anchor="end" font-size="11" style="fill:var(--mu)">'+t('now')+'</text></svg>';
 el.innerHTML=s}
function loadHist(){fetchHist().then(function(r){H=r;H.n=r.soil.length;lastChartKey='';drawChart()}).catch(function(){})}
/* ---------- polling ---------- */
var timer=null;
function schedule(ms){clearTimeout(timer);timer=setTimeout(poll,ms)}
function poll(){
 if(S.inflight)return;if(document.hidden){schedule(3000);return}
 S.inflight=true;
 fetchStatus().then(function(j){S.data=j;S.ok=true;S.fails=0;S.errKey='';S.fetchedAt=Date.now();
   if(S.pending&&j.plant.id===S.pending)S.pending=null;
   if(!S.firstOk){S.firstOk=true;if(!S.userOpened)openConn(false);if(!DEVICE_BUILD&&!CFG.last&&j.wifi&&j.wifi.ip){CFG.last=j.wifi.ip;saveCfg()}loadHist()}},
  function(e){S.ok=false;S.fails++;var m=e&&e.message;S.errKey=m==='stale'?'m_stale':m==='mixed'?'m_mixed':'';
   if(S.fails===1&&S.tried&&!DEVICE_BUILD&&!isCloud()&&CFG.host&&!S.autoFound){S.autoFound=true;findDevice()}})
 .then(function(){S.inflight=false;S.tried=true;render();schedule(S.ok?3000:Math.min(15000,Math.round(3000*Math.pow(1.6,S.fails))))})}
document.addEventListener('visibilitychange',function(){if(!document.hidden){schedule(0);loadHist()}});
setInterval(function(){if(S.ok&&S.data)setText($('meta'),[t('upd',{x:ageNow()}),t('sig',{x:S.data.wifi.rssi})].concat(S.data.calibration.calibrated?[]:[t('needCal')]).join('  ·  '))},1000);
setInterval(function(){if(!document.hidden&&S.ok)loadHist()},60000);
/* ---------- actions ---------- */
function busy(id,on){var b=$(id);if(b)b.disabled=on}
function afterSend(r,okMsg){
 if(r.ok){toast(okMsg||r.msg)}else{toast(r.msg,true);if(r.key){openConn(true);S.userOpened=true;setTimeout(function(){$('ckey').focus()},50)}}
 return r}
function choosePlant(id){
 var d=S.data;if(d&&curPlant()===id)return;
 var name=PLANTS.filter(function(p){return p[0]===id})[0];name=L==='ur'?name[2]:name[1];
 S.pending=id;S.pendUntil=Date.now()+(isCloud()?90000:8000);render();
 send('plant',{id:id}).then(function(r){
  if(!r.ok){S.pending=null;afterSend(r);render();return}
  afterSend(r,isCloud()?r.msg:t('m_plant',{x:name}));S.pendUntil=Date.now()+(isCloud()?90000:6000);schedule(isCloud()?3000:150)})}
function act(btnId,kind,params,okMsg,after){busy(btnId,true);return send(kind,params).then(function(r){busy(btnId,false);afterSend(r,okMsg);if(r.ok&&after)after();return r})}
$('ms').onclick=function(){act('ms','measure',{},t('m_done'),function(){setTimeout(function(){schedule(0)},isCloud()?500:2600)})};
$('cd').onclick=function(){act('cd','dry',{},null,function(){schedule(300)})};
$('cw').onclick=function(){act('cw','wet',{},null,function(){schedule(300)})};
$('cr').onclick=function(){act('cr','reset',{},null,function(){schedule(300)})};
$('ivl').onchange=function(){S.busy.settings=true;send('settings',{interval:this.value}).then(function(r){S.busy.settings=false;afterSend(r);if(r.ok)schedule(isCloud()?5000:200)})};
$('led2').onchange=function(){var on=this.checked;S.busy.settings=true;send('settings',{led:on?1:0}).then(function(r){S.busy.settings=false;afterSend(r);if(!r.ok)$('led2').checked=!on})};
$('cfind').onclick=function(){readFields();findDevice()};
$('csave').onclick=saveConnect;
$('ckey').onchange=function(){CFG.key=this.value;saveCfg()};
[].forEach.call($('cseg').children,function(b){b.onclick=function(){CFG.mode=b.dataset.mode;showMode();cmsg('')}});
$('conn').addEventListener('toggle',function(){if(!S.prog)S.userOpened=true});
$('hchip').onclick=function(){if(S.conn!=='on')openConn(true)};
['chost','ckey','cfb','cauth','cdev'].forEach(function(i){$(i).addEventListener('keydown',function(e){if(e.key==='Enter')saveConnect()})});
$('lang').onclick=function(){L=L==='en'?'ur':'en';try{localStorage.setItem('gbl',L)}catch(e){}lastChartKey='';buildStatic()};
$('th').onclick=function(){var r=document.documentElement,x=r.getAttribute('data-theme')||(matchMedia('(prefers-color-scheme:dark)').matches?'dark':'light');x=x==='dark'?'light':'dark';r.setAttribute('data-theme',x);try{localStorage.setItem('gbt',x)}catch(e){}lastChartKey='';drawChart()};
var rz;window.addEventListener('resize',function(){clearTimeout(rz);rz=setTimeout(drawChart,150)});
/* ---------- start ---------- */
try{var q=localStorage.getItem('gbl');if(q==='ur'||q==='en')L=q;var th=localStorage.getItem('gbt');if(th==='dark'||th==='light')document.documentElement.setAttribute('data-theme',th)}catch(e){}
loadFields();buildStatic();
openConn(!DEVICE_BUILD&&!HAS_CFG);
if(!DEVICE_BUILD&&!HAS_CFG&&location.protocol!=='https:'){S.autoFound=true;findDevice()}
poll();
})();
</script></body></html>
)rawliteral";
