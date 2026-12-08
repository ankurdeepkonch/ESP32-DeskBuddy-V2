#ifndef WEB_UI_H
#define WEB_UI_H

#include <WebServer.h>
#include <ESPmDNS.h>
#include "config.h"
#include "pomodoro.h"

WebServer server(80);

// === [ADDED: Portfolio-Matched Glassmorphism UI + Custom Pomodoro + Auto Footer] ===
const char WEB_UI[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>DeskBuddy Control</title>
<link href="https://fonts.googleapis.com/css2?family=Orbitron:wght@500;700&family=Poppins:wght@400;500;600;700&display=swap" rel="stylesheet">
<style>
:root{
  --bg-color:#CBB3E8;
  --primary-glow:#E34234;
  --secondary-accent:#D4FF3F;
  --card-bg:rgba(255,255,255,0.65);
  --card-border:rgba(0,0,0,0.15);
  --text-main:#111111;
  --text-muted:#444444;
  --font-main:'Poppins',-apple-system,BlinkMacSystemFont,'Segoe UI',sans-serif;
  --font-head:'Orbitron','Segoe UI',sans-serif;
}
*{margin:0;padding:0;box-sizing:border-box;font-family:var(--font-main);-webkit-tap-highlight-color:transparent}
body{
  background-color:var(--bg-color);
  color:var(--text-main);
  background-image:radial-gradient(circle at 50% 30%,rgba(255,255,255,0.6) 0%,var(--bg-color) 60%);
  background-attachment:fixed;
  min-height:100vh;
  padding:20px 14px 36px;
}
.wrap{max-width:440px;margin:0 auto;display:flex;flex-direction:column;gap:14px}

/* Header */
.top{text-align:center;margin-bottom:4px}
.top h1{
  font-family:var(--font-head);
  font-size:1.45rem;
  letter-spacing:1.2px;
  text-transform:uppercase;
  color:var(--text-main);
}
.top-bar{
  margin-top:10px;
  display:flex;
  justify-content:center;
  align-items:center;
  gap:10px;
  flex-wrap:wrap;
}
.badge{
  background:var(--secondary-accent);
  color:#111;
  padding:5px 13px;
  border-radius:20px;
  font-size:0.78rem;
  font-weight:600;
  display:inline-flex;
  align-items:center;
  gap:7px;
  box-shadow:0 2px 10px rgba(0,0,0,0.06);
}
.dot{
  width:8px;height:8px;border-radius:50%;
  background:var(--primary-glow);
  animation:pulse 1.6s infinite;
}
@keyframes pulse{0%,100%{opacity:1;transform:scale(1)}50%{opacity:.4;transform:scale(.85)}}
.qr-btn{
  background:rgba(255,255,255,0.8);
  border:1px solid var(--card-border);
  color:var(--text-main);
  padding:5px 12px;
  border-radius:20px;
  font-size:0.76rem;
  font-weight:600;
  cursor:pointer;
  display:inline-flex;
  align-items:center;
  gap:5px;
  transition:all .2s ease;
}
.qr-btn:hover,.qr-btn.active{
  background:var(--primary-glow);
  color:#fff;
  border-color:var(--primary-glow);
}
.qr-btn svg{width:14px;height:14px;stroke:currentColor;fill:none;stroke-width:2}

/* Glass Card */
.glass-card{
  background:var(--card-bg);
  border:1px solid var(--card-border);
  border-radius:16px;
  backdrop-filter:blur(10px);
  -webkit-backdrop-filter:blur(10px);
  padding:16px;
  transition:box-shadow .25s ease,border-color .25s ease;
}
.glass-card:hover{
  box-shadow:0 6px 24px rgba(227,66,52,0.18);
  border-color:rgba(227,66,52,0.45);
}
.card-head{
  display:flex;
  justify-content:space-between;
  align-items:center;
  margin-bottom:12px;
}
.card-title{
  font-family:var(--font-head);
  font-size:0.85rem;
  letter-spacing:1px;
  text-transform:uppercase;
  color:var(--primary-glow);
}
.sub-pill{
  background:rgba(255,255,255,0.85);
  border:1px solid var(--card-border);
  border-radius:12px;
  padding:2px 9px;
  font-size:0.72rem;
  font-weight:600;
  color:var(--text-muted);
}

/* Grids & Tiles */
.grid-screens{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.grid-moods{display:grid;grid-template-columns:repeat(2,1fr);gap:8px}
.span-all{grid-column:1/-1}

.tile{
  background:rgba(255,255,255,0.85);
  border:1px solid rgba(0,0,0,0.14);
  border-radius:12px;
  padding:10px 6px;
  color:var(--text-main);
  font-size:0.82rem;
  font-weight:600;
  cursor:pointer;
  display:flex;
  flex-direction:column;
  align-items:center;
  justify-content:center;
  gap:5px;
  transition:all .2s ease;
}
.tile.row{flex-direction:row;gap:8px;padding:10px 12px}
.tile svg{
  width:18px;height:18px;
  stroke:var(--primary-glow);
  fill:none;stroke-width:2;stroke-linecap:round;stroke-linejoin:round;
  transition:stroke .2s ease;
}
.tile:hover{
  border-color:var(--primary-glow);
  transform:translateY(-2px);
  box-shadow:0 4px 12px rgba(227,66,52,0.2);
}
.tile:active{transform:scale(0.97)}
.tile.active{
  background:var(--primary-glow);
  color:#fff;
  border-color:var(--primary-glow);
  box-shadow:0 4px 14px rgba(227,66,52,0.38);
}
.tile.active svg{stroke:#fff}

/* Pomodoro */
.pomo-display{
  background:rgba(255,255,255,0.82);
  border:1px solid var(--card-border);
  border-radius:12px;
  padding:12px 14px;
  display:flex;
  justify-content:space-between;
  align-items:center;
  margin-bottom:12px;
}
.pomo-time{
  font-family:var(--font-head);
  font-size:1.7rem;
  font-weight:700;
  color:var(--text-main);
  letter-spacing:1px;
}
.pomo-meta{display:flex;flex-direction:column;align-items:flex-end;gap:4px}
.phase-tag{
  background:var(--secondary-accent);
  color:#111;
  font-size:0.7rem;
  font-weight:700;
  padding:2px 9px;
  border-radius:10px;
  letter-spacing:0.6px;
}
.pomo-state{font-size:0.74rem;color:var(--text-muted);font-weight:500}

.presets{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-bottom:10px}
.chip{
  background:rgba(255,255,255,0.85);
  border:1px solid var(--card-border);
  border-radius:9px;
  padding:6px 4px;
  font-size:0.75rem;
  font-weight:600;
  color:var(--text-main);
  cursor:pointer;
  transition:all .2s ease;
}
.chip:hover{background:var(--secondary-accent);border-color:var(--secondary-accent)}

.stepper-row{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:10px}
.step-box{
  background:rgba(255,255,255,0.82);
  border:1px solid var(--card-border);
  border-radius:10px;
  padding:8px;
  text-align:center;
}
.step-lbl{font-size:0.72rem;font-weight:600;color:var(--text-muted);margin-bottom:6px;display:block}
.step-ctrl{display:flex;align-items:center;justify-content:space-between;gap:4px}
.step-btn{
  width:30px;height:30px;border-radius:8px;
  border:1px solid var(--card-border);
  background:#fff;color:var(--text-main);
  font-size:1rem;font-weight:700;cursor:pointer;
}
.step-btn:active{background:var(--primary-glow);color:#fff;border-color:var(--primary-glow)}
.step-val{
  width:46px;text-align:center;border:none;background:transparent;
  font-size:0.98rem;font-weight:700;color:var(--text-main);outline:none;
}

/* Action Buttons */
.btn-row{display:flex;gap:8px}
.btn{
  flex:1;padding:10px 14px;border-radius:10px;
  font-size:0.86rem;font-weight:600;cursor:pointer;
  border:none;transition:all .2s ease;
  display:inline-flex;align-items:center;justify-content:center;gap:6px;
}
.btn-primary{background:var(--primary-glow);color:#fff}
.btn-primary:hover{background:#c83226;box-shadow:0 4px 14px rgba(227,66,52,0.4)}
.btn-outline{background:rgba(255,255,255,0.75);color:var(--text-main);border:2px solid var(--primary-glow)}
.btn-outline:hover{background:var(--secondary-accent);border-color:var(--secondary-accent);color:#111}
.btn-apply{
  width:100%;margin-bottom:10px;padding:8px;border-radius:10px;
  background:rgba(255,255,255,0.9);border:1px solid var(--card-border);
  color:var(--text-main);font-size:0.8rem;font-weight:600;cursor:pointer;
  transition:all .2s ease;
}
.btn-apply:hover{border-color:var(--primary-glow);color:var(--primary-glow)}

/* Message Input */
.msg-input{
  width:100%;padding:11px 12px;
  background:rgba(255,255,255,0.92);
  border:1px solid rgba(0,0,0,0.2);
  border-radius:10px;
  color:var(--text-main);
  font-size:0.88rem;outline:none;
  margin-bottom:10px;
}
.msg-input:focus{border-color:var(--primary-glow)}

/* Toast & Footer */
.toast{
  position:fixed;bottom:18px;left:50%;transform:translateX(-50%) translateY(20px);
  background:#111;color:#fff;padding:8px 16px;border-radius:20px;
  font-size:0.8rem;font-weight:500;opacity:0;pointer-events:none;
  transition:all .25s ease;z-index:99;white-space:nowrap;
  box-shadow:0 6px 20px rgba(0,0,0,0.25);
}
.toast.show{opacity:1;transform:translateX(-50%) translateY(0)}
footer{
  text-align:center;font-size:12.5px;font-weight:700;
  color:var(--text-muted);padding:16px 6px 4px;
}
</style>
</head>
<body>
<div class="wrap">
  <div class="top">
    <h1>DeskBuddy Control</h1>
    <div class="top-bar">
      <span class="badge"><span class="dot"></span><span id="statusTxt">Online</span></span>
      <button class="qr-btn" id="qrBtn" onclick="showQR()">
        <svg viewBox="0 0 24 24"><rect x="3" y="3" width="7" height="7"/><rect x="14" y="3" width="7" height="7"/><rect x="3" y="14" width="7" height="7"/><path d="M14 14h3v3h-3zm4 4h3v3h-3zm-4 3h2"/></svg>
        Show QR
      </button>
    </div>
  </div>

  <!-- Screens -->
  <div class="glass-card">
    <div class="card-head"><span class="card-title">Screens</span></div>
    <div class="grid-screens">
      <button class="tile row span-all" id="p0" onclick="setPage(0,'Eyes')">
        <svg viewBox="0 0 24 24"><path d="M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z"/><circle cx="12" cy="12" r="3"/></svg>
        Eyes (Companion)
      </button>
      <button class="tile" id="p1" onclick="setPage(1,'Clock')">
        <svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><polyline points="12 7 12 12 15 15"/></svg>
        Clock
      </button>
      <button class="tile" id="p2" onclick="setPage(2,'Weather')">
        <svg viewBox="0 0 24 24"><path d="M18 10h-1.26A8 8 0 1 0 9 20h9a5 5 0 0 0 0-10z"/></svg>
        Weather
      </button>
      <button class="tile" id="p3" onclick="setPage(3,'World Time')">
        <svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><line x1="3" y1="12" x2="21" y2="12"/><path d="M12 3a14 14 0 0 1 0 18M12 3a14 14 0 0 0 0 18"/></svg>
        World Time
      </button>
      <button class="tile" id="p4" onclick="setPage(4,'Forecast')">
        <svg viewBox="0 0 24 24"><rect x="3" y="4" width="18" height="17" rx="2"/><line x1="16" y1="2" x2="16" y2="6"/><line x1="8" y1="2" x2="8" y2="6"/><line x1="3" y1="10" x2="21" y2="10"/></svg>
        Forecast
      </button>
      <button class="tile" id="p5" onclick="setPage(5,'Pomodoro')">
        <svg viewBox="0 0 24 24"><circle cx="12" cy="13" r="8"/><path d="M12 9v4l2 2M9 2h6"/></svg>
        Pomodoro
      </button>
      <button class="tile" id="p6" onclick="setPage(6,'Message')">
        <svg viewBox="0 0 24 24"><path d="M21 15a2 2 0 0 1-2 2H7l-4 4V5a2 2 0 0 1 2-2h14a2 2 0 0 1 2 2z"/></svg>
        Message
      </button>
    </div>
  </div>

  <!-- Mood -->
  <div class="glass-card">
    <div class="card-head"><span class="card-title">Mood</span></div>
    <div class="grid-moods">
      <button class="tile row span-all" id="m-1" onclick="setMood(-1,'Auto Cycle')">
        <svg viewBox="0 0 24 24"><polyline points="23 4 23 10 17 10"/><polyline points="1 20 1 14 7 14"/><path d="M3.51 9a9 9 0 0 1 14.85-3.36L23 10M1 14l4.64 4.36A9 9 0 0 0 20.49 15"/></svg>
        Auto Cycle Moods
      </button>
      <button class="tile row" id="m1" onclick="setMood(1,'Happy')">
        <svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M8 14s1.5 2 4 2 4-2 4-2"/><line x1="9" y1="9" x2="9.01" y2="9"/><line x1="15" y1="9" x2="15.01" y2="9"/></svg>
        Happy
      </button>
      <button class="tile row" id="m3" onclick="setMood(3,'Sleepy')">
        <svg viewBox="0 0 24 24"><path d="M21 12.79A9 9 0 1 1 11.21 3 7 7 0 0 0 21 12.79z"/></svg>
        Sleepy
      </button>
      <button class="tile row" id="m4" onclick="setMood(4,'Angry')">
        <svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="9"/><path d="M16 16s-1.5-2-4-2-4 2-4 2"/><path d="M7.5 8l2.5 1.5M16.5 8L14 9.5"/></svg>
        Angry
      </button>
      <button class="tile row" id="m7" onclick="setMood(7,'Love')">
        <svg viewBox="0 0 24 24"><path d="M20.84 4.61a5.5 5.5 0 0 0-7.78 0L12 5.67l-1.06-1.06a5.5 5.5 0 0 0-7.78 7.78L12 21.23l8.84-8.84a5.5 5.5 0 0 0 0-7.78z"/></svg>
        Love
      </button>
    </div>
  </div>

  <!-- Pomodoro -->
  <div class="glass-card">
    <div class="card-head">
      <span class="card-title">Pomodoro</span>
      <span class="sub-pill" id="pomoDone">Done: 0</span>
    </div>
    <div class="pomo-display">
      <div class="pomo-time" id="pomoTime">25:00</div>
      <div class="pomo-meta">
        <span class="phase-tag" id="pomoPhase">FOCUS</span>
        <span class="pomo-state" id="pomoState">Paused</span>
      </div>
    </div>

    <div class="presets">
      <button class="chip" onclick="preset(15,5)">15 / 5</button>
      <button class="chip" onclick="preset(25,5)">25 / 5</button>
      <button class="chip" onclick="preset(45,10)">45 / 10</button>
      <button class="chip" onclick="preset(50,10)">50 / 10</button>
    </div>

    <div class="stepper-row">
      <div class="step-box">
        <span class="step-lbl">Focus (min)</span>
        <div class="step-ctrl">
          <button class="step-btn" onclick="step('fMin',-1,1,180)">-</button>
          <input class="step-val" id="fMin" type="number" min="1" max="180" value="25" oninput="dirty=true">
          <button class="step-btn" onclick="step('fMin',1,1,180)">+</button>
        </div>
      </div>
      <div class="step-box">
        <span class="step-lbl">Break (min)</span>
        <div class="step-ctrl">
          <button class="step-btn" onclick="step('bMin',-1,1,60)">-</button>
          <input class="step-val" id="bMin" type="number" min="1" max="60" value="5" oninput="dirty=true">
          <button class="step-btn" onclick="step('bMin',1,1,60)">+</button>
        </div>
      </div>
    </div>

    <button class="btn-apply" onclick="applyPomo()">Apply Custom Time</button>

    <div class="btn-row">
      <button class="btn btn-primary" id="pomoToggleBtn" onclick="pomoAct('toggle')">Start</button>
      <button class="btn btn-outline" onclick="pomoAct('reset')">Reset</button>
    </div>
  </div>

  <!-- Message -->
  <div class="glass-card">
    <div class="card-head">
      <span class="card-title">Send Message to OLED</span>
      <span class="sub-pill" id="charCnt">0/80</span>
    </div>
    <input class="msg-input" id="m" maxlength="80" placeholder="Type a message for DeskBuddy..." oninput="updCnt()">
    <div class="btn-row">
      <button class="btn btn-primary" onclick="sendMsg()">Send</button>
      <button class="btn btn-outline" onclick="clearMsg()">Clear</button>
    </div>
  </div>

  <footer>
    <p>Designed &amp; Developed by Ankur Deep Konch &copy; <span id="yr"></span>. All Rights Reserved.</p>
  </footer>
</div>

<div class="toast" id="toast"></div>

<script>
const PAGE_NAMES=['Eyes','Clock','Weather','World Time','Forecast','Pomodoro','Message'];
let dirty=false,toastTimer;
document.getElementById('yr').textContent=new Date().getFullYear();

function showToast(t){
  const el=document.getElementById('toast');
  el.textContent=t;el.classList.add('show');
  clearTimeout(toastTimer);
  toastTimer=setTimeout(()=>el.classList.remove('show'),1800);
}
function updCnt(){document.getElementById('charCnt').textContent=document.getElementById('m').value.length+'/80';}
function api(u,msg){
  fetch(u).then(()=>{if(msg)showToast(msg);sync();}).catch(()=>showToast('Connection error'));
}
function setPage(p,name){api('/api/page?p='+p,'Screen: '+name);}
function setMood(m,name){api('/api/mood?m='+m,'Mood: '+name);}
function showQR(){api('/api/qr','Showing QR on OLED');}
function pomoAct(a){api('/api/pomo?a='+a,a==='reset'?'Pomodoro reset':'Pomodoro updated');}
function step(id,d,mn,mx){
  const el=document.getElementById(id);
  let v=(parseInt(el.value,10)||mn)+d;
  el.value=Math.max(mn,Math.min(mx,v));
  dirty=true;
}
function preset(f,b){
  document.getElementById('fMin').value=f;
  document.getElementById('bMin').value=b;
  applyPomo();
}
function applyPomo(){
  const f=Math.max(1,Math.min(180,parseInt(document.getElementById('fMin').value,10)||25));
  const b=Math.max(1,Math.min(60,parseInt(document.getElementById('bMin').value,10)||5));
  document.getElementById('fMin').value=f;
  document.getElementById('bMin').value=b;
  dirty=false;
  api('/api/pomo?a=set&focus='+f+'&break='+b,'Timer set: '+f+'m / '+b+'m');
}
function sendMsg(){
  const v=document.getElementById('m').value.trim();
  api('/api/msg?t='+encodeURIComponent(v),v?'Message sent to OLED':'Cleared message');
}
function clearMsg(){
  document.getElementById('m').value='';updCnt();
  api('/api/msg?t=','Message cleared');
}
function fmt(s){
  const m=Math.floor(s/60),r=s%60;
  return (m<10?'0':'')+m+':'+(r<10?'0':'')+r;
}
function sync(){
  if(document.hidden)return;
  fetch('/api/status').then(r=>r.json()).then(d=>{
    document.getElementById('statusTxt').textContent=d.qr?'Online · QR Screen':'Online · '+(PAGE_NAMES[d.page]||'Ready');
    document.getElementById('qrBtn').classList.toggle('active',!!d.qr);
    for(let i=0;i<7;i++){
      const el=document.getElementById('p'+i);
      if(el)el.classList.toggle('active',!d.qr&&d.page===i);
    }
    ['-1','1','3','4','7'].forEach(k=>{
      const el=document.getElementById('m'+k);
      if(!el)return;
      const isAct=(k==='-1')?d.auto:(!d.auto&&String(d.mood)===k);
      el.classList.toggle('active',isAct);
    });
    document.getElementById('pomoTime').textContent=fmt(d.pomoRem);
    document.getElementById('pomoDone').textContent='Done: '+d.pomoDone;
    const ph=d.alert===1?'FOCUS DONE':(d.alert===2?'BREAK DONE':(d.pomoBreak?'BREAK':'FOCUS'));
    document.getElementById('pomoPhase').textContent=ph;
    document.getElementById('pomoState').textContent=d.pomoRun?'Running':(d.alert?'Alerting':'Paused');
    document.getElementById('pomoToggleBtn').textContent=d.pomoRun?'Pause':'Start';
    if(!dirty){
      document.getElementById('fMin').value=d.focusMin;
      document.getElementById('bMin').value=d.breakMin;
    }
  }).catch(()=>{});
}
sync();
setInterval(sync,1500);
</script>
</body>
</html>
)rawliteral";
// === [END: Portfolio-Matched Glassmorphism UI + Custom Pomodoro + Auto Footer] ===

void wakeScreenFromWeb() {
  wakeScreenNow();
}

void initWebServer() {
  MDNS.begin("deskbuddy"); // Open http://deskbuddy.local in browser

  server.on("/", []() {
    server.send_P(200, "text/html", WEB_UI);
  });

  server.on("/api/page", []() {
    if (server.hasArg("p")) {
      // === [ADDED: Exit Boot QR & Clear Break Banner When Switching from Web] ===
      showingBootQR = false;
      if (pomoAlertState == ALERT_BREAK_DONE) dismissBreakDoneAlert();
      // === [END: Exit Boot QR & Clear Break Banner When Switching from Web] ===
      currentPage = constrain(server.arg("p").toInt(), 0, TOTAL_PAGES - 1);
      wakeScreenFromWeb();
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/mood", []() {
    if (server.hasArg("m")) {
      // === [ADDED: Exit Boot QR When Selecting Mood from Web] ===
      showingBootQR = false;
      // === [END: Exit Boot QR When Selecting Mood from Web] ===
      int m = server.arg("m").toInt();
      if (m < 0) { moodAutoCycle = true; }
      else       { moodAutoCycle = false; currentMood = constrain(m, 0, 8); }
      currentPage = PAGE_EYES;
      wakeScreenFromWeb();
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/pomo", []() {
    if (server.hasArg("a")) {
      // === [ADDED: Exit Boot QR & Handle Custom Focus/Break Setting] ===
      showingBootQR = false;
      String act = server.arg("a");
      if (act == "toggle") {
        togglePomodoro();
      } else if (act == "reset") {
        resetPomodoro();
      } else if (act == "set") {
        int f = server.hasArg("focus") ? server.arg("focus").toInt() : (focusDurationSec / 60);
        int b = server.hasArg("break") ? server.arg("break").toInt() : (breakDurationSec / 60);
        setPomodoroDurations(f, b);
      }
      // === [END: Exit Boot QR & Handle Custom Focus/Break Setting] ===
      currentPage = PAGE_POMODORO;
      wakeScreenFromWeb();
    }
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/msg", []() {
    if (server.hasArg("t")) {
      // === [ADDED: Exit Boot QR When Pushing Custom Message] ===
      showingBootQR = false;
      // === [END: Exit Boot QR When Pushing Custom Message] ===
      customMessage = server.arg("t");
      currentPage = PAGE_MESSAGE;
      wakeScreenFromWeb();
    }
    server.send(200, "text/plain", "OK");
  });

  // === [ADDED: Show QR On-Demand & Live Status JSON Endpoints] ===
  server.on("/api/qr", []() {
    showingBootQR = true;
    wakeScreenFromWeb();
    server.send(200, "text/plain", "OK");
  });

  server.on("/api/status", []() {
    String json = "{";
    json += "\"page\":" + String(currentPage) + ",";
    json += "\"mood\":" + String(currentMood) + ",";
    json += "\"auto\":" + String(moodAutoCycle ? "true" : "false") + ",";
    json += "\"pomoRun\":" + String(pomoRunning ? "true" : "false") + ",";
    json += "\"pomoBreak\":" + String(pomoIsBreak ? "true" : "false") + ",";
    json += "\"pomoRem\":" + String(pomoRemaining) + ",";
    json += "\"pomoDone\":" + String(pomoCompleted) + ",";
    json += "\"focusMin\":" + String(focusDurationSec / 60) + ",";
    json += "\"breakMin\":" + String(breakDurationSec / 60) + ",";
    json += "\"alert\":" + String((int)pomoAlertState) + ",";
    json += "\"qr\":" + String(showingBootQR ? "true" : "false");
    json += "}";
    server.send(200, "application/json", json);
  });
  // === [END: Show QR On-Demand & Live Status JSON Endpoints] ===

  server.begin();
}

#endif