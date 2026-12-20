#include "WebPages.h"

const char MAIN_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="uk">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#0b1220">
<title>Центр керування ДБЖ</title>
<style>
:root{color-scheme:dark;--bg:#0b1220;--panel:#121d2e;--panel2:#17243a;--line:#26364d;--text:#e7edf6;--muted:#8fa1b8;--cyan:#53d7e8;--green:#53d6a1;--amber:#f1bb65;--red:#ff737d;--blue:#80a9ff}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 50% -15%,#1b3451 0,transparent 52%),var(--bg);color:var(--text);font:15px/1.45 system-ui,-apple-system,"Segoe UI",sans-serif;min-height:100vh}button,input{font:inherit}button{cursor:pointer}.shell{max-width:1180px;margin:auto;padding:28px 24px 42px}.top{display:flex;align-items:center;justify-content:space-between;gap:20px;margin-bottom:24px}.brand{display:flex;align-items:center;gap:14px}.mark{width:44px;height:44px;border-radius:13px;background:#163549;color:var(--cyan);display:grid;place-items:center;border:1px solid #275366}.brand h1{font-size:20px;line-height:1.1;margin:0;letter-spacing:.01em}.brand p{margin:5px 0 0;color:var(--muted);font-size:13px}.connection{display:flex;gap:10px;align-items:center;flex-wrap:wrap;justify-content:flex-end}.pill{display:inline-flex;align-items:center;gap:7px;border:1px solid var(--line);background:#111b2b;padding:7px 10px;border-radius:99px;color:#b9c8d9;font-size:12px;white-space:nowrap}.dot{width:8px;height:8px;border-radius:50%;background:#738399}.dot.online{background:var(--green);box-shadow:0 0 10px #53d6a155}.dot.offline{background:var(--red)}.wifi-quality{display:inline-block;width:30px;height:4px;background:#26364d;border-radius:4px;overflow:hidden;vertical-align:middle}.wifi-quality i{display:block;height:100%;width:0;background:var(--green)}.layout{display:grid;grid-template-columns:repeat(12,minmax(0,1fr));gap:16px}.card{background:linear-gradient(145deg,#152238,#111b2b 70%);border:1px solid var(--line);border-radius:16px;padding:20px;box-shadow:0 12px 35px #03091430;min-width:0}.hero{grid-column:span 12;display:flex;justify-content:space-between;align-items:center;gap:22px;padding:24px 26px}.eyebrow,.label{color:var(--muted);text-transform:none;letter-spacing:.015em;font-size:12px;font-weight:600}.hero h2{font-size:24px;margin:6px 0 3px}.hero p{margin:0;color:var(--muted);font-size:13px}.state{display:flex;align-items:center;gap:10px;padding:12px 15px;border-radius:12px;background:#1b2a3d;color:#dce8f4;font-size:13px;font-weight:700;letter-spacing:.04em}.state .dot{background:var(--amber)}.voltage{grid-column:span 4;min-height:174px}.energy-overview,.channel-heading,.channel-name{display:none}.cardhead{display:flex;justify-content:space-between;align-items:center;gap:8px}.cardhead h3{font-size:14px;margin:0;font-weight:650}.icon{width:34px;height:34px;border-radius:10px;display:grid;place-items:center;background:#203147;color:var(--cyan)}.reading{font-size:36px;font-weight:650;letter-spacing:-.04em;margin:22px 0 2px;font-variant-numeric:tabular-nums}.soc{margin:7px 0 10px}.soc-head{display:flex;justify-content:space-between;align-items:center;gap:8px;color:var(--muted);font-size:12px}.soc-head strong{color:var(--cyan);font-size:14px;font-variant-numeric:tabular-nums}.soc-track{height:6px;margin-top:6px;border-radius:99px;background:#26364d;overflow:hidden}.soc-track i{display:block;width:0;height:100%;border-radius:inherit;background:linear-gradient(90deg,#53d7e8,#53d6a1);transition:width .3s ease}.soc-note{margin-top:4px;color:var(--muted);font-size:10px}.unit{font-size:14px;color:var(--muted);letter-spacing:0;margin-left:3px}.sub{color:var(--muted);font-size:12px}.status{display:inline-flex;align-items:center;gap:6px;font-size:11px;color:var(--amber);margin-top:10px}.status.ok{color:var(--green)}.status.error{color:var(--red)}.status .dot{width:6px;height:6px;background:currentColor}.wide{grid-column:span 7}.side{grid-column:span 4}.section-title{font-size:14px;margin:0 0 16px}.energy-card{grid-column:span 12;padding:22px}.energy-head{display:flex;align-items:center;justify-content:space-between;gap:12px}.energy-head .section-title{margin:4px 0 14px}.energy-frame{width:100%;overflow:hidden;border:1px solid #22344a;border-radius:14px;background:radial-gradient(ellipse at 50% 45%,#12243a,#0d1726 78%)}.energy-svg{display:block;width:100%;height:auto}.mobile-energy{display:none}.energy-node{fill:url(#panelD);stroke:#304761;stroke-width:2}.energy-svg .node-title{fill:#e8f0fa;font:700 16px system-ui,sans-serif}.energy-svg .small-title{font-size:14px}.energy-svg .node-value{fill:#66e0ee;font:700 24px ui-monospace,monospace}.energy-svg .node-caption{fill:#91a6be;font:12px system-ui,sans-serif;letter-spacing:.02em}.energy-svg .node-icon{fill:none;stroke:#62d8e8;stroke-width:3;stroke-linecap:round;stroke-linejoin:round}.energy-svg .battery-icon,.energy-svg .device-icon{fill:#172b40;stroke:#62d8e8;stroke-width:2}.energy-svg .energy-line{fill:none;stroke:#2a3d54;stroke-width:8;stroke-linecap:round;transition:stroke .2s,opacity .2s,filter .2s}.energy-svg .charge-line{stroke:#334257}.energy-svg .battery-line,.energy-svg .load-line,.energy-svg .charger-bus-line{stroke:#334257}.energy-svg .bus-junction{fill:#f1bb65;stroke:#fff0cf;stroke-width:2}.energy-svg .motion-path{fill:none;stroke:none}.energy-svg .particle{r:5;display:none;opacity:0;transition:opacity .2s;fill:#bcf8ff;filter:drop-shadow(0 0 5px #53d7e8)}.energy-svg .charge-particle{fill:#a8f6ff}.energy-svg .battery-particle,.energy-svg .load-particle{fill:#a9c9ff;filter:drop-shadow(0 0 5px #80a9ff)}.energy-svg .fet-chip{fill:#20334a;stroke:#66809c;stroke-width:1.5}.energy-svg .fet-label{fill:#c4d2e1;font:700 12px system-ui,sans-serif}.energy-svg .branch-status{fill:#b6c5d7;font:600 12px system-ui,sans-serif;letter-spacing:0}.energy-svg .state-value{fill:#f1bb65;font-size:18px}.energy-svg.charge-active .charge-line{stroke:#53d7e8;filter:drop-shadow(0 0 8px #53d7e866)}.energy-svg.charge-active .charge-particle{display:block;opacity:1}.energy-svg.battery-active .battery-line,.energy-svg.battery-active .load-line{stroke:#80a9ff;filter:drop-shadow(0 0 8px #80a9ff66)}.energy-svg.charger-bus-active .charger-bus-line{stroke:#f1bb65;filter:drop-shadow(0 0 8px #f1bb6566)}.energy-svg.charger-bus-active .charger-bus-particle{display:block;opacity:1}.energy-svg.charger-bus-active .bus-junction{filter:drop-shadow(0 0 7px #f1bb65)}.energy-svg.battery-active .battery-particle,.energy-svg.battery-active .load-particle{display:block;opacity:1}.energy-svg.charger-no-power .charge-line{stroke:#6c3e4a;opacity:.8}.energy-svg.control-error .mosfet-node{stroke:#ff737d;filter:drop-shadow(0 0 7px #ff737d66)}.energy-note{margin:12px 2px 0;color:#9aacc2;font-size:12px}.energy-card .pill{white-space:normal;text-align:center}
@media(max-width:650px){.desktop-energy{display:none}.mobile-energy{display:block;max-width:400px;margin:0 auto}.energy-head{align-items:flex-start;flex-direction:column}.energy-card{padding:16px}}
@media(prefers-reduced-motion:reduce){.energy-svg .particle{display:none!important}.energy-svg .energy-line,.energy-svg .energy-node{transition:none}}
.energy-svg.mobile-energy .energy-node{fill:url(#panelM)}
.flow{display:grid;grid-template-columns:1fr auto 1fr auto 1fr auto 1fr;gap:8px;align-items:center}.node{min-height:84px;border:1px solid var(--line);border-radius:12px;background:#101a29;padding:12px 8px;text-align:center;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:6px;color:#c5d1df;font-size:12px}.node svg{color:var(--muted)}.arrow{text-align:center;color:#62758c;font-size:20px}.note{color:var(--muted);font-size:12px;margin:14px 0 0}.control-line{display:flex;justify-content:space-between;align-items:center;gap:12px}.control-value{font-size:21px;font-weight:650}.buttons{display:flex;gap:8px;margin-top:17px}.btn{border:1px solid #344964;border-radius:10px;padding:10px 14px;background:#1b2b41;color:var(--text);font-weight:650}.btn:hover{filter:brightness(1.12)}.btn.primary{background:#145365;border-color:#237487;color:#d9fbff}.btn.danger{background:#41242c;border-color:#70404a;color:#ffc6ca}.btn:disabled{opacity:.5;cursor:wait}.rgbCard{grid-column:span 12}.rgbGrid{display:grid;grid-template-columns:repeat(6,minmax(0,1fr));gap:12px;margin:14px 0}.rgbGrid label{font-size:11px;color:var(--muted)}.rgbGrid input{display:block;width:100%;height:38px;margin-top:6px;padding:3px;border:1px solid var(--line);border-radius:8px;background:#0e1929}.rgbPolarity{display:block;margin:12px 0;color:var(--muted);font-size:12px}.rgbPolarity select{display:block;margin-top:6px;padding:9px;border:1px solid var(--line);border-radius:8px;background:#0e1929;color:var(--text)}.history{grid-column:span 8}.chart-wrap{height:220px;position:relative}.chart{width:100%;height:100%;display:block}.legend{display:flex;gap:16px;flex-wrap:wrap;color:var(--muted);font-size:11px;margin-top:8px}.legend span{display:flex;align-items:center;gap:6px}.swatch{width:8px;height:8px;border-radius:50%}.system{grid-column:span 4}.info{display:grid;grid-template-columns:1fr auto;gap:11px 8px;font-size:12px}.info span:nth-child(odd){color:var(--muted)}.info span:nth-child(even){text-align:right;color:#d7e1ed}.restore,.firmwareCard{grid-column:span 4}.restore .unavailable{color:var(--muted);font-size:13px}.restore strong{display:block;color:#c2d0df;margin:7px 0 4px;font-size:14px}.footer{color:#667991;text-align:center;font-size:11px;padding-top:22px}.ssid{max-width:160px;overflow:hidden;text-overflow:ellipsis}.hidden{display:none!important}
@media(max-width:800px){.rgbGrid{grid-template-columns:repeat(3,minmax(0,1fr))}.voltage{grid-column:span 6}.wide,.side{grid-column:span 12}.history{grid-column:span 12}.system,.restore,.firmwareCard{grid-column:span 6}}
@media(max-width:560px){.rgbGrid{grid-template-columns:repeat(2,minmax(0,1fr))}.shell{padding:18px 14px 30px}.top{align-items:flex-start;flex-direction:column}.connection{justify-content:flex-start}.hero{align-items:flex-start;flex-direction:column}.hero h2{font-size:21px}.voltage,.system,.restore,.firmwareCard{grid-column:span 12}.flow{grid-template-columns:1fr}.node{min-height:62px}.arrow{transform:rotate(90deg);height:18px}.reading{font-size:33px}.card{padding:17px}.chart-wrap{height:190px}}
@media(prefers-reduced-motion:no-preference){.card,.pill,.state{transition:border-color .2s ease,background-color .2s ease}.reading{transition:color .25s ease}.reading.changed{color:var(--cyan)}}
body[data-design="energy"]{--bg:#11171b;--panel:#192126;--panel2:#202a30;--line:#2b3b43;--text:#e4ebef;--muted:#82939c;--cyan:#55d2d7;--green:#61c99c;--amber:#e6b65d;--red:#ef777d;--blue:#8eb8da;background:#11171b}
body[data-design="energy"] .shell{max-width:1120px;padding:18px 20px 36px}
body[data-design="energy"] .top{padding-bottom:16px;border-bottom:1px solid #2b3b43;margin-bottom:18px}
body[data-design="energy"] .brand h1{font-size:18px;letter-spacing:.055em}
body[data-design="energy"] .brand p{font-size:11px;letter-spacing:.04em;text-transform:uppercase}
body[data-design="energy"] .card{background:#192126;border-color:#2b3b43;border-radius:9px;box-shadow:none;padding:17px}
body[data-design="energy"] .hero{padding:13px 17px;background:#171f23}
body[data-design="energy"] .hero h2{font-size:18px}
body[data-design="energy"] .mark,body[data-design="energy"] .icon{background:#162328;border-color:#31535a;color:#55d2d7;border-radius:8px}
body[data-design="energy"] .pill,body[data-design="energy"] .state{background:#172126;border-color:#2b3b43;color:#b9c8ce;border-radius:7px}
body[data-design="energy"] .reading{font-family:ui-monospace,SFMono-Regular,Menlo,monospace;font-size:31px;color:#e3eaee}
body[data-design="energy"] .energy-overview{display:block;order:2;grid-column:span 12;padding:18px}
body[data-design="energy"] .overview-label,body[data-design="energy"] .channel-heading{color:#91a3ac;font-size:11px;font-weight:700;letter-spacing:.12em;text-transform:uppercase}
body[data-design="energy"] .flow-cards{display:grid;grid-template-columns:minmax(0,1fr) 42px minmax(0,1.2fr) 42px minmax(0,1fr);align-items:center;gap:8px;margin-top:14px}
body[data-design="energy"] .flow-item{min-width:0;min-height:142px;padding:15px 16px;border:1px solid #2b3b43;border-radius:9px;background:#1b2429;display:flex;flex-direction:column;justify-content:center}
body[data-design="energy"] .flow-item.battery{background:#1b272b;border-color:#31535a}
body[data-design="energy"] .flow-meta{display:flex;align-items:center;gap:7px;color:#91a3ac;font-size:10px;letter-spacing:.1em;text-transform:uppercase}
body[data-design="energy"] .flow-meta .flow-status{margin-left:auto;white-space:nowrap;letter-spacing:.03em}
body[data-design="energy"] .flow-reading{display:block;margin:15px 0 1px;color:#e4ebef;font:31px/1.1 ui-monospace,SFMono-Regular,Menlo,monospace;font-variant-numeric:tabular-nums}
body[data-design="energy"] .flow-caption{color:#82939c;font-size:11px}
body[data-design="energy"] .flow-arrow{color:#6e8993;text-align:center;font-size:24px}
body[data-design="energy"] .flow-battery-main{display:flex;align-items:center;gap:14px;margin-top:11px}
body[data-design="energy"] .flow-battery-symbol{position:relative;display:block;flex:0 0 38px;height:65px;border:2px solid #597983;border-radius:6px;padding:4px}
body[data-design="energy"] .flow-battery-symbol:before{content:"";position:absolute;top:-6px;left:11px;width:12px;height:4px;border-radius:3px 3px 0 0;background:#597983}
body[data-design="energy"] .flow-battery-symbol i{position:absolute;left:4px;right:4px;bottom:4px;height:0;border-radius:2px;background:linear-gradient(180deg,#66d3b0,#338c81);transition:height .3s ease}
body[data-design="energy"] .flow-battery-main .flow-reading{margin:0 0 4px}
body[data-design="energy"] .flow-battery-main .flow-caption{display:block}
body[data-design="energy"] .flow-battery-detail{display:flex;align-items:center;justify-content:space-between;gap:10px;margin-top:8px;color:#91a3ac;font-size:11px}
body[data-design="energy"] .flow-battery-detail strong{color:#61c99c;font-size:13px}
body[data-design="energy"] .flow-soc-track{height:5px;margin-top:6px;background:#2a3a40;border-radius:99px;overflow:hidden}
body[data-design="energy"] .flow-soc-track i{display:block;width:0;height:100%;background:#61c99c;border-radius:inherit;transition:width .3s ease}
body[data-design="energy"] .mosfet-strip{display:flex;align-items:center;justify-content:space-between;gap:10px;margin-top:14px;padding:11px 13px;border:1px solid #2b3b43;border-radius:7px;color:#91a3ac;font-size:11px;letter-spacing:.04em;text-transform:uppercase}
body[data-design="energy"] .mosfet-strip strong{display:flex;align-items:center;gap:7px;color:#82939c;font-size:12px}
body[data-design="energy"] .mosfet-strip .dot{width:7px;height:7px;background:#82939c}
body[data-design="energy"] .mosfet-strip.is-on strong{color:#61c99c}
body[data-design="energy"] .mosfet-strip.is-on .dot{background:#61c99c}
body[data-design="energy"] .mosfet-strip.is-error strong{color:#ef777d}
body[data-design="energy"] .mosfet-strip.is-error .dot{background:#ef777d}
body[data-design="energy"] .flow-note{margin:9px 2px 0;color:#82939c;font-size:10px}
body[data-design="energy"] .channel-heading{display:block;order:3;grid-column:span 12;margin:2px 0 -7px}
body[data-design="energy"] .voltage{order:4;min-height:135px}
body[data-design="energy"] .channel-name{display:block;margin-bottom:10px;color:#91a3ac;font-size:10px;letter-spacing:.08em;text-transform:uppercase}
body[data-design="energy"] .voltage .cardhead h3,body[data-design="energy"] .voltage .cardhead .icon{display:none}
body[data-design="energy"] .voltage .reading{margin:0 0 5px}
body[data-design="energy"] .voltage .soc{display:none}
body[data-design="energy"] .energy-card{display:none}
body[data-design="energy"] .side{order:5;grid-column:span 7}
body[data-design="energy"] .system{order:6;grid-column:span 5}
body[data-design="energy"] .history{order:7;grid-column:span 7}
body[data-design="energy"] .restore{order:8;grid-column:span 5}
body[data-design="energy"] .firmwareCard{order:9;grid-column:span 12}
body[data-design="energy"] .btn{background:#1d292e;border-color:#34474f;border-radius:7px}
body[data-design="energy"] .btn.primary{background:#16353a;border-color:#315e62;color:#c7f3f1}
body[data-design="energy"] .info span:nth-child(even){color:#b7c5ca}
@media(max-width:800px){body[data-design="energy"] .flow-cards{grid-template-columns:1fr 28px 1.2fr 28px 1fr}body[data-design="energy"] .side,body[data-design="energy"] .system,body[data-design="energy"] .history,body[data-design="energy"] .restore{grid-column:span 12}}
@media(max-width:620px){body[data-design="energy"] .flow-cards{grid-template-columns:1fr;gap:7px}body[data-design="energy"] .flow-item{min-height:112px}body[data-design="energy"] .flow-arrow{height:20px;line-height:20px;transform:rotate(90deg)}body[data-design="energy"] .shell{padding:16px 12px 28px}body[data-design="energy"] .hero{align-items:flex-start;flex-direction:column}body[data-design="energy"] .voltage{grid-column:span 12}body[data-design="energy"] .flow-reading{font-size:28px}}

/* Технічна схема вмикається окремо; інші теми використовують наявну діаграму. */
.energy-svg.technical-svg{display:none}
body.theme-loading{visibility:hidden}

/* === Телеметрія ДБЖ Obsidian (схема та анімовані потоки) === */
body[data-design="obsidian"]{--bg:#0c1116;--panel:#121a22;--panel2:#17212b;--line:#263442;--text:#e6eef7;--muted:#8295a9;--cyan:#38bdf8;--green:#34d399;--amber:#f59e0b;--red:#f87171;--blue:#60a5fa;background:#0c1116;font-family:"Inter",system-ui,-apple-system,"Segoe UI",sans-serif}
body[data-design="obsidian"] .shell{max-width:1300px;padding:18px 20px 34px}
body[data-design="obsidian"] .top{padding-bottom:14px;border-bottom:1px solid #263442;margin-bottom:12px}
body[data-design="obsidian"] .mark{width:38px;height:38px;border:1px solid #263c50;border-radius:8px;background:#121a22;color:#38bdf8}
body[data-design="obsidian"] .brand h1{font-size:17px;font-weight:700;letter-spacing:.035em;text-transform:uppercase}
body[data-design="obsidian"] .brand p{font:10px "JetBrains Mono",ui-monospace,monospace;color:#8295a9}
body[data-design="obsidian"] .connection{gap:6px}
body[data-design="obsidian"] .pill,body[data-design="obsidian"] .state{background:#121a22;border:1px solid #263442;border-radius:6px;font:10px "JetBrains Mono",ui-monospace,monospace;padding:5px 8px}
body[data-design="obsidian"] .hero{order:1;padding:8px 12px;border-radius:0;background:#10171e;border-color:#263442}
body[data-design="obsidian"] .hero h2{display:inline;font:600 11px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.04em;text-transform:uppercase;margin:0 8px}
body[data-design="obsidian"] .hero .eyebrow{display:inline;font:10px "JetBrains Mono",ui-monospace,monospace;text-transform:uppercase;letter-spacing:.08em}
body[data-design="obsidian"] .hero p{display:inline;color:#8295a9;font:10px "JetBrains Mono",ui-monospace,monospace}
body[data-design="obsidian"] .hero .state{padding:0;border:0;background:transparent;color:#8295a9}
body[data-design="obsidian"] .card{background:#121a22;border:1px solid #263442;border-radius:8px;box-shadow:none;padding:14px 16px}
body[data-design="obsidian"] .voltage{order:2;min-height:100px;padding:12px 14px}
body[data-design="obsidian"] .channel-name{display:block;color:#91a3b5;font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.04em;text-transform:uppercase}
body[data-design="obsidian"] .voltage .cardhead{display:none}
body[data-design="obsidian"] .voltage .reading{margin:6px 0 3px;color:#38bdf8;font:600 26px/1.1 "JetBrains Mono",ui-monospace,monospace;letter-spacing:-.02em}
body[data-design="obsidian"] #busValue{color:#60a5fa}
body[data-design="obsidian"] #chargerValue{color:#f59e0b}
body[data-design="obsidian"] .unit{font:10px "JetBrains Mono",ui-monospace,monospace;color:#8295a9}
body[data-design="obsidian"] .voltage .soc{margin:3px 0 5px}
body[data-design="obsidian"] .soc-head{font:9px "JetBrains Mono",ui-monospace,monospace;flex-wrap:wrap}
body[data-design="obsidian"] .soc-head strong{font-size:10px;color:#34d399;white-space:nowrap}
body[data-design="obsidian"] .soc-track{height:4px;margin-top:3px;background:#1e2a36;border-radius:2px}
body[data-design="obsidian"] .soc-track i{background:linear-gradient(90deg,#38bdf8,#34d399)}
body[data-design="obsidian"] .soc-note{display:none}
body[data-design="obsidian"] .status{margin-top:3px;font:9px "JetBrains Mono",ui-monospace,monospace}
body[data-design="obsidian"] .sub{font:9px "JetBrains Mono",ui-monospace,monospace;color:#8295a9}
body[data-design="obsidian"] .energy-overview,body[data-design="obsidian"] .channel-heading{display:none}
body[data-design="obsidian"] .energy-card{display:block;order:3;grid-column:span 12;padding:0;overflow:hidden}
body[data-design="obsidian"] .energy-head{padding:12px 14px 9px;border-bottom:1px solid #263442}
body[data-design="obsidian"] .energy-head .eyebrow{font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.06em;text-transform:uppercase}
body[data-design="obsidian"] .energy-head .section-title{margin:3px 0 0;font-size:12px}
body[data-design="obsidian"] .energy-head .pill{max-width:280px;text-align:center;white-space:normal}
body[data-design="obsidian"] .energy-frame{border:0;border-radius:0;background:#0c1116;background-image:linear-gradient(to right,#15202a 1px,transparent 1px),linear-gradient(to bottom,#15202a 1px,transparent 1px);background-size:28px 28px}
body[data-design="obsidian"] .energy-svg.desktop-energy,body[data-design="obsidian"] .energy-svg.mobile-energy{display:none}
body[data-design="obsidian"] .energy-svg.technical-svg{display:block;width:100%;height:auto}
body[data-design="obsidian"] .technical-svg .energy-node{fill:#121a22;stroke:#2a3a4b;stroke-width:1.5}
body[data-design="obsidian"] .technical-svg .node-title{fill:#e6eef7;font:600 13px "Inter",system-ui,sans-serif}
body[data-design="obsidian"] .technical-svg .node-caption{fill:#8295a9;font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:0}
body[data-design="obsidian"] .technical-svg .node-value{fill:#38bdf8;font:600 17px "JetBrains Mono",ui-monospace,monospace}
body[data-design="obsidian"] .technical-svg .state-value{fill:#f59e0b;font-size:13px}
body[data-design="obsidian"] .technical-svg .node-icon{fill:none;stroke:#60a5fa;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
body[data-design="obsidian"] .technical-svg .tech-battery-shell{fill:#101922;stroke:#5d7f9c;stroke-width:1.5}
body[data-design="obsidian"] .technical-svg .tech-battery-cap{fill:#5d7f9c}
body[data-design="obsidian"] .technical-svg .tech-battery-fill{fill:#34d399;transition:width .3s ease,fill .25s ease}
body[data-design="obsidian"] .technical-svg .tech-battery-fill.is-low{fill:#f59e0b}
body[data-design="obsidian"] .technical-svg .tech-battery-fill.is-crit{fill:#f87171}
body[data-design="obsidian"] .technical-svg .fet-chip{fill:#17212b;stroke:#38516a;stroke-width:1.2}
body[data-design="obsidian"] .technical-svg .fet-label{fill:#91a3b5;font:10px "JetBrains Mono",ui-monospace,monospace}
body[data-design="obsidian"] .technical-svg .energy-line{fill:none;stroke:#2a3a4b;stroke-width:3;stroke-linecap:round;transition:stroke .2s,opacity .2s}
body[data-design="obsidian"] .technical-svg .charge-line{stroke:#38566b}
body[data-design="obsidian"] .technical-svg .battery-line{stroke:#34536b}
body[data-design="obsidian"] .technical-svg .charger-bus-line{stroke:#664d29}
body[data-design="obsidian"] .technical-svg .load-line{stroke:#38516a}
body[data-design="obsidian"] .technical-svg .bus-junction{fill:#f59e0b;stroke:#0c1116;stroke-width:2}
body[data-design="obsidian"] .technical-svg .particle{r:4;display:none;opacity:0;transition:opacity .2s}
body[data-design="obsidian"] .technical-svg.charge-active .charge-line{stroke:#38bdf8;filter:drop-shadow(0 0 6px #38bdf866)}
body[data-design="obsidian"] .technical-svg.charge-active .charge-particle{display:block;opacity:1;fill:#7dd3fc}
body[data-design="obsidian"] .technical-svg.battery-active .battery-line{stroke:#60a5fa;filter:drop-shadow(0 0 6px #60a5fa66)}
body[data-design="obsidian"] .technical-svg.battery-active .battery-particle{display:block;opacity:1;fill:#93c5fd}
body[data-design="obsidian"] .technical-svg.charger-bus-active .charger-bus-line{stroke:#f59e0b;filter:drop-shadow(0 0 6px #f59e0b66)}
body[data-design="obsidian"] .technical-svg.charger-bus-active .charger-bus-particle{display:block;opacity:1;fill:#fcd34d}
body[data-design="obsidian"] .technical-svg.battery-active .load-line,body[data-design="obsidian"] .technical-svg.charger-bus-active .load-line{stroke:#38bdf8;filter:drop-shadow(0 0 6px #38bdf855)}
body[data-design="obsidian"] .technical-svg.battery-active .load-particle,body[data-design="obsidian"] .technical-svg.charger-bus-active .load-particle{display:block;opacity:1;fill:#7dd3fc}
body[data-design="obsidian"] .technical-svg.control-error .mosfet-node{stroke:#f87171}
body[data-design="obsidian"] .energy-note{margin:0;padding:8px 14px 10px;color:#8295a9;font:9px "JetBrains Mono",ui-monospace,monospace}
body[data-design="obsidian"] .side{order:5;grid-column:span 3}
body[data-design="obsidian"] .history{order:4;grid-column:span 6}
body[data-design="obsidian"] .chart-wrap{height:170px}
body[data-design="obsidian"] .system{order:6;grid-column:span 3}
body[data-design="obsidian"] .restore{order:7;grid-column:span 6}
body[data-design="obsidian"] .firmwareCard{order:8;grid-column:span 6}
body[data-design="obsidian"] .section-title{font:600 11px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.06em;text-transform:uppercase;color:#91a3b5}
body[data-design="obsidian"] .control-value,body[data-design="obsidian"] .info span:nth-child(even){font-family:"JetBrains Mono",ui-monospace,monospace;font-variant-numeric:tabular-nums}
body[data-design="obsidian"] .info span:nth-child(even){color:#e6eef7}
body[data-design="obsidian"] .btn{background:#16202c;border:1px solid #2a3a4e;border-radius:6px;font:10px "JetBrains Mono",ui-monospace,monospace;text-transform:uppercase;letter-spacing:.04em}
body[data-design="obsidian"] .btn.primary{background:#0f2a3d;border-color:#38bdf8;color:#38bdf8}
body[data-design="obsidian"] .btn.danger{background:#2c1619;border-color:#f87171;color:#f87171}
body[data-design="obsidian"] .footer{font:9px "JetBrains Mono",ui-monospace,monospace;color:#5d7188}
@media(max-width:900px){body[data-design="obsidian"] .side,body[data-design="obsidian"] .history,body[data-design="obsidian"] .system{grid-column:span 12}body[data-design="obsidian"] .restore,body[data-design="obsidian"] .firmwareCard{grid-column:span 6}}
@media(max-width:620px){body[data-design="obsidian"] .shell{padding:16px 12px 28px}body[data-design="obsidian"] .voltage,body[data-design="obsidian"] .restore,body[data-design="obsidian"] .firmwareCard{grid-column:span 12}body[data-design="obsidian"] .hero{align-items:flex-start;flex-direction:column}body[data-design="obsidian"] .technical-svg .node-title{font-size:11px}body[data-design="obsidian"] .technical-svg .node-caption{font-size:8px}}

/* === Технічна схема енергопотоків === */
body[data-design="technical"]{--bg:#0c1116;--panel:#121a22;--panel2:#17212b;--line:#263442;--text:#e6eef7;--muted:#8295a9;--cyan:#38bdf8;--green:#34d399;--amber:#f59e0b;--red:#f87171;--blue:#60a5fa;background:#0c1116;font-family:"Inter",system-ui,-apple-system,"Segoe UI",sans-serif}
body[data-design="technical"] .shell{max-width:1300px;padding:18px 20px 34px}
body[data-design="technical"] .top{padding-bottom:14px;border-bottom:1px solid #263442;margin-bottom:12px}
body[data-design="technical"] .mark{width:38px;height:38px;border:1px solid #263c50;border-radius:8px;background:#121a22;color:#38bdf8}
body[data-design="technical"] .brand h1{font-size:17px;font-weight:700;letter-spacing:.035em;text-transform:uppercase}
body[data-design="technical"] .brand p{font:10px "JetBrains Mono",ui-monospace,monospace;color:#8295a9}
body[data-design="technical"] .connection{gap:6px}
body[data-design="technical"] .pill,body[data-design="technical"] .state{background:#121a22;border:1px solid #263442;border-radius:6px;font:10px "JetBrains Mono",ui-monospace,monospace;padding:5px 8px}
body[data-design="technical"] .hero{order:1;padding:8px 12px;border-radius:0;background:#10171e;border-color:#263442}
body[data-design="technical"] .hero h2{display:inline;font:600 11px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.04em;text-transform:uppercase;margin:0 8px}
body[data-design="technical"] .hero .eyebrow{display:inline;font:10px "JetBrains Mono",ui-monospace,monospace;text-transform:uppercase;letter-spacing:.08em}
body[data-design="technical"] .hero p{display:inline;color:#8295a9;font:10px "JetBrains Mono",ui-monospace,monospace}
body[data-design="technical"] .hero .state{padding:0;border:0;background:transparent;color:#8295a9}
body[data-design="technical"] .card{background:#121a22;border:1px solid #263442;border-radius:8px;box-shadow:none;padding:14px 16px}
body[data-design="technical"] .voltage{order:2;min-height:100px;padding:12px 14px}
body[data-design="technical"] .channel-name{display:block;color:#91a3b5;font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.04em;text-transform:uppercase}
body[data-design="technical"] .voltage .cardhead{display:none}
body[data-design="technical"] .voltage .reading{margin:6px 0 3px;color:#38bdf8;font:600 26px/1.1 "JetBrains Mono",ui-monospace,monospace;letter-spacing:-.02em}
body[data-design="technical"] #busValue{color:#60a5fa}
body[data-design="technical"] #chargerValue{color:#f59e0b}
body[data-design="technical"] .unit{font:10px "JetBrains Mono",ui-monospace,monospace;color:#8295a9}
body[data-design="technical"] .voltage .soc{margin:3px 0 5px}
body[data-design="technical"] .soc-head{font:9px "JetBrains Mono",ui-monospace,monospace}
body[data-design="technical"] .soc-head strong{font-size:10px;color:#38bdf8}
body[data-design="technical"] .soc-track{height:4px;margin-top:3px;background:#1e2a36;border-radius:2px}
body[data-design="technical"] .soc-track i{background:#38bdf8}
body[data-design="technical"] .soc-note{display:none}
body[data-design="technical"] .status{margin-top:3px;font:9px "JetBrains Mono",ui-monospace,monospace}
body[data-design="technical"] .sub{font:9px "JetBrains Mono",ui-monospace,monospace;color:#8295a9}
body[data-design="technical"] .energy-overview,body[data-design="technical"] .channel-heading{display:none}
body[data-design="technical"] .energy-card{display:block;order:3;grid-column:span 12;padding:0;overflow:hidden}
body[data-design="technical"] .energy-head{padding:12px 14px 9px;border-bottom:1px solid #263442}
body[data-design="technical"] .energy-head .eyebrow{font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.06em;text-transform:uppercase}
body[data-design="technical"] .energy-head .section-title{margin:3px 0 0;font-size:12px}
body[data-design="technical"] .energy-head .pill{max-width:280px;text-align:center;white-space:normal}
body[data-design="technical"] .energy-frame{border:0;border-radius:0;background:#0c1116;background-image:linear-gradient(to right,#15202a 1px,transparent 1px),linear-gradient(to bottom,#15202a 1px,transparent 1px);background-size:28px 28px}
body[data-design="technical"] .energy-svg.desktop-energy,body[data-design="technical"] .energy-svg.mobile-energy{display:none}
body[data-design="technical"] .energy-svg.technical-svg{display:block;width:100%;height:auto}
body[data-design="technical"] .technical-svg .energy-node{fill:#121a22;stroke:#2a3a4b;stroke-width:1.5}
body[data-design="technical"] .technical-svg .node-title{fill:#e6eef7;font:600 13px "Inter",system-ui,sans-serif}
body[data-design="technical"] .technical-svg .node-caption{fill:#8295a9;font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:0}
body[data-design="technical"] .technical-svg .node-value{fill:#38bdf8;font:600 17px "JetBrains Mono",ui-monospace,monospace}
body[data-design="technical"] .technical-svg .state-value{fill:#f59e0b;font-size:13px}
body[data-design="technical"] .technical-svg .node-icon{fill:none;stroke:#60a5fa;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}
body[data-design="technical"] .technical-svg .tech-battery-shell{fill:#101922;stroke:#5d7f9c;stroke-width:1.5}
body[data-design="technical"] .technical-svg .tech-battery-cap{fill:#5d7f9c}
body[data-design="technical"] .technical-svg .tech-battery-track{fill:#1e2a36}
body[data-design="technical"] .technical-svg .tech-battery-fill{fill:#34d399;transition:y .3s ease,height .3s ease,fill .25s ease}
body[data-design="technical"] .technical-svg .tech-battery-level{fill:#34d399;font:700 23px "JetBrains Mono",ui-monospace,monospace}
body[data-design="technical"] .technical-svg .tech-battery-fill.is-low{fill:#f59e0b}
body[data-design="technical"] .technical-svg .tech-battery-fill.is-crit{fill:#f87171}
body[data-design="technical"] .technical-svg .fet-chip{fill:#17212b;stroke:#38516a;stroke-width:1.2}
body[data-design="technical"] .technical-svg .diode-chip{transition:fill .2s,stroke .2s,filter .2s}
body[data-design="technical"] .technical-svg .diode-icon{transition:stroke .2s}
body[data-design="technical"] .technical-svg.battery-diode-active .battery-diode .diode-chip{fill:#142b40;stroke:#60a5fa;filter:drop-shadow(0 0 7px #60a5fa88)}
body[data-design="technical"] .technical-svg.battery-diode-active .battery-diode .diode-icon{stroke:#60a5fa}
body[data-design="technical"] .technical-svg.charger-diode-active .charger-diode .diode-chip{fill:#342a17;stroke:#f59e0b;filter:drop-shadow(0 0 7px #f59e0b88)}
body[data-design="technical"] .technical-svg.charger-diode-active .charger-diode .diode-icon{stroke:#f59e0b}
body[data-design="technical"] .technical-svg .fet-label{fill:#91a3b5;font:10px "JetBrains Mono",ui-monospace,monospace}
body[data-design="technical"] .technical-svg .energy-line{fill:none;stroke:#2a3a4b;stroke-width:3;stroke-linecap:round;transition:stroke .2s,opacity .2s}
body[data-design="technical"] .technical-svg .charge-line{stroke:#38566b}
body[data-design="technical"] .technical-svg .battery-line{stroke:#34536b}
body[data-design="technical"] .technical-svg .charger-bus-line{stroke:#664d29}
body[data-design="technical"] .technical-svg .load-line{stroke:#38516a}
body[data-design="technical"] .technical-svg .bus-junction{fill:#f59e0b;stroke:#0c1116;stroke-width:2}
body[data-design="technical"] .technical-svg .particle{r:4;display:none;opacity:0;transition:opacity .2s}
body[data-design="technical"] .technical-svg.charge-active .charge-line{stroke:#38bdf8}
body[data-design="technical"] .technical-svg.charge-active .charge-particle{display:block;opacity:1;fill:#7dd3fc}
body[data-design="technical"] .technical-svg.battery-active .battery-line{stroke:#60a5fa}
body[data-design="technical"] .technical-svg.battery-diode-active .battery-line{stroke:#60a5fa}
body[data-design="technical"] .technical-svg.battery-active .battery-particle{display:block;opacity:1;fill:#93c5fd}
body[data-design="technical"] .technical-svg.charger-bus-active .charger-bus-line{stroke:#f59e0b}
body[data-design="technical"] .technical-svg.charger-diode-active .charger-bus-line{stroke:#f59e0b}
body[data-design="technical"] .technical-svg.charger-bus-active .charger-bus-particle{display:block;opacity:1;fill:#fcd34d}
body[data-design="technical"] .technical-svg.battery-active .load-line,body[data-design="technical"] .technical-svg.charger-bus-active .load-line{stroke:#38bdf8}
body[data-design="technical"] .technical-svg.battery-active .load-particle,body[data-design="technical"] .technical-svg.charger-bus-active .load-particle{display:block;opacity:1;fill:#7dd3fc}
body[data-design="technical"] .technical-svg.control-error .mosfet-node{stroke:#f87171}
body[data-design="technical"] .energy-note{margin:0;padding:8px 14px 10px;color:#8295a9;font:9px "JetBrains Mono",ui-monospace,monospace}
body[data-design="technical"] .side{order:5;grid-column:span 3}
body[data-design="technical"] .history{order:4;grid-column:span 6}
body[data-design="technical"] .chart-wrap{height:170px}
body[data-design="technical"] .system{order:6;grid-column:span 3}
body[data-design="technical"] .restore{order:7;grid-column:span 6}
body[data-design="technical"] .firmwareCard{order:8;grid-column:span 6}
body[data-design="technical"] .section-title{font:600 11px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.06em;text-transform:uppercase;color:#91a3b5}
body[data-design="technical"] .control-value,body[data-design="technical"] .info span:nth-child(even){font-family:"JetBrains Mono",ui-monospace,monospace;font-variant-numeric:tabular-nums}
body[data-design="technical"] .info span:nth-child(even){color:#e6eef7}
body[data-design="technical"] .btn{background:#16202c;border:1px solid #2a3a4e;border-radius:6px;font:10px "JetBrains Mono",ui-monospace,monospace;text-transform:uppercase;letter-spacing:.04em}
body[data-design="technical"] .btn.primary{background:#0f2a3d;border-color:#38bdf8;color:#38bdf8}
body[data-design="technical"] .btn.danger{background:#2c1619;border-color:#f87171;color:#f87171}
body[data-design="technical"] .footer{font:9px "JetBrains Mono",ui-monospace,monospace;color:#5d7188}
.firmware-actions{margin:8px 0 10px}
.firmware-actions .btn{display:block;width:fit-content;max-width:100%;white-space:normal;line-height:1.35;text-align:center}
@media(max-width:900px){body[data-design="technical"] .side,body[data-design="technical"] .history,body[data-design="technical"] .system{grid-column:span 12}body[data-design="technical"] .restore,body[data-design="technical"] .firmwareCard{grid-column:span 6}}
@media(max-width:620px){body[data-design="technical"] .shell{padding:16px 12px 28px}body[data-design="technical"] .voltage,body[data-design="technical"] .restore,body[data-design="technical"] .firmwareCard{grid-column:span 12}body[data-design="technical"] .hero{align-items:flex-start;flex-direction:column}body[data-design="technical"] .technical-svg .node-title{font-size:11px}body[data-design="technical"] .technical-svg .node-caption{font-size:8px}}
</style>
</head>
<body data-design="technical" class="theme-loading">
<main class="shell">
  <header class="top">
    <div class="brand"><div class="mark" aria-hidden="true"><svg width="25" height="25" viewBox="0 0 24 24" fill="none"><path d="M13.2 2.8 5.8 13h5.1l-.5 8.2L18.2 11h-5.1l.1-8.2Z" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"/></svg></div><div><h1>Центр керування ДБЖ</h1><p>Резервне живлення роутера й ONU</p></div></div>
    <div class="connection"><span class="pill"><i id="espDot" class="dot"></i><span id="espState">Підключення…</span></span><span class="pill"><i id="wifiDot" class="dot"></i><span id="wifiState">Wi-Fi —</span><i class="wifi-quality"><i id="wifiQuality"></i></i></span><span class="pill"><i id="inaDot" class="dot"></i><span id="inaState">INA3221 —</span></span><span class="pill" id="ipAddress">IP —</span><a class="pill" href="/settings">Налаштування</a></div>
  </header>

  <section class="layout">
    <article class="card hero"><div><div class="eyebrow">Стан системи</div><h2 id="mainState">Запуск</h2><p id="mainHint">Очікування даних контролера.</p></div><div class="state"><i class="dot"></i><span id="lastUpdate">Даних ще немає</span></div></article>

    <article class="card energy-overview">
      <div class="overview-label">Енергетична схема</div>
      <div class="flow-cards">
        <div class="flow-item">
          <div class="flow-meta"><span>Вхід живлення</span><span id="flowChargerStatus" class="flow-status">—</span></div>
          <strong class="flow-reading" data-ref="chargerValue">—</strong>
          <span class="flow-caption">LiitoKala · до MOSFET · CH3</span>
        </div>
        <div class="flow-arrow" aria-hidden="true">→</div>
        <div class="flow-item battery">
          <div class="flow-meta"><span>Акумулятор</span><span id="flowBatteryStatus" class="flow-status">—</span></div>
          <div class="flow-battery-main"><span class="flow-battery-symbol" aria-hidden="true"><i id="flowBatteryLevel"></i></span><div><strong class="flow-reading" data-ref="batteryValue">—</strong><span class="flow-caption">LiFePO₄ · 4S2P</span></div></div>
          <div class="flow-battery-detail"><span>Орієнтовний заряд</span><strong data-ref="batterySoc">—</strong></div>
          <div class="flow-soc-track" role="progressbar" aria-label="Орієнтовний заряд акумулятора" aria-valuemin="0" aria-valuemax="100"><i data-ref="batterySocBar"></i></div>
        </div>
        <div class="flow-arrow" aria-hidden="true">→</div>
        <div class="flow-item">
          <div class="flow-meta"><span>Шина живлення</span><span id="flowBusStatus" class="flow-status">—</span></div>
          <strong class="flow-reading" data-ref="busValue">—</strong>
          <span class="flow-caption">Роутер + ONU · навантаження 12 В · CH2</span>
        </div>
      </div>
      <div id="flowMosfetStrip" class="mosfet-strip"><span>Зарядний MOSFET · GPIO10</span><strong><i class="dot"></i><span id="flowMosfetState">—</span></strong></div>
      <p class="flow-note">Схема умовна: CH3 вимірює вихід зарядного до MOSFET, CH2 — загальну шину. Струм і напрямок потоку не вимірюються.</p>
    </article>
    <div class="channel-heading">Вимірювання · INA3221</div>

    <article class="card voltage"><div class="channel-name">Канал 1 · Акумулятор</div><div class="cardhead"><h3>Акумулятор</h3><span class="icon"><svg width="19" height="19" viewBox="0 0 24 24" fill="none"><rect x="3" y="7" width="17" height="10" rx="2" stroke="currentColor" stroke-width="1.6"/><path d="M21 10v4M7 10v4m4-4v4m4-4v4" stroke="currentColor" stroke-width="1.6"/></svg></span></div><div id="batteryValue" class="reading">—<span class="unit">V</span></div><div class="soc"><div class="soc-head"><span>Орієнтовний заряд</span><strong id="batterySoc">—</strong></div><div class="soc-track" role="progressbar" aria-label="Орієнтовний заряд акумулятора" aria-valuemin="0" aria-valuemax="100"><i id="batterySocBar"></i></div><div class="soc-note">Значення визначається за напругою й може бути неточним під час заряджання або навантаження</div></div><div id="batteryStatus" class="status"><i class="dot"></i><span>НЕМАЄ ДАНИХ</span></div><div id="batteryTime" class="sub">Немає вимірювань</div><div id="batteryRaw" class="sub"></div></article>
    <article class="card voltage"><div class="channel-name">Канал 2 · Шина живлення</div><div class="cardhead"><h3>Шина живлення</h3><span class="icon"><svg width="19" height="19" viewBox="0 0 24 24" fill="none"><path d="M4 7h16M4 12h16M4 17h16M8 4v6m8 4v6" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"/></svg></span></div><div id="busValue" class="reading">—<span class="unit">V</span></div><div id="busStatus" class="status"><i class="dot"></i><span>НЕМАЄ ДАНИХ</span></div><div id="busTime" class="sub">Немає вимірювань</div><div id="busRaw" class="sub"></div></article>
    <article class="card voltage"><div class="channel-name">Канал 3 · Зарядний пристрій</div><div class="cardhead"><h3>Зарядний пристрій</h3><span class="icon"><svg width="19" height="19" viewBox="0 0 24 24" fill="none"><path d="M13.2 2.8 5.8 13h5.1l-.5 8.2L18.2 11h-5.1l.1-8.2Z" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round"/></svg></span></div><div id="chargerValue" class="reading">—<span class="unit">V</span></div><div id="chargerStatus" class="status"><i class="dot"></i><span>НЕМАЄ ДАНИХ</span></div><div id="chargerTime" class="sub">Немає вимірювань</div><div id="chargerPowerPresence" class="sub">Стан зарядного пристрою: невідомий</div><div id="chargerRaw" class="sub"></div></article>

    <article class="card energy-card"><div class="energy-head"><div><div class="eyebrow">Архітектура живлення</div><h3 class="section-title">Потоки живлення</h3></div><span class="pill" data-ref="flowSummary">Напрямок живлення не підтверджено</span></div>
      <div class="energy-frame">
        <svg class="energy-svg desktop-energy" viewBox="0 0 1080 510" role="img" aria-label="Ілюстративна схема живлення ДБЖ">
          <defs><filter id="energyGlowD" x="-40%" y="-40%" width="180%" height="180%"><feGaussianBlur stdDeviation="5" result="blur"/><feMerge><feMergeNode in="blur"/><feMergeNode in="SourceGraphic"/></feMerge></filter><linearGradient id="panelD" x2="0" y2="1"><stop stop-color="#1b2b43"/><stop offset="1" stop-color="#111b2b"/></linearGradient></defs>
          <path id="chargePathD" class="motion-path" d="M220 178H650"/><path id="batteryPathD" class="motion-path" d="M745 260V335"/><path id="loadPathD" class="motion-path" d="M840 405H880"/><path id="chargerBusPathD" class="motion-path" d="M300 178V290H570V405H650"/>
          <path class="energy-line charge-line" d="M220 178H330M520 178H650"/><path class="energy-line battery-line" d="M745 260V335"/><path class="energy-line load-line" d="M840 405H880"/><path class="energy-line charger-bus-line" d="M300 178V290H570V405H650"/><circle class="bus-junction" cx="300" cy="178" r="6"/>
          <circle class="particle charge-particle"><animateMotion dur="2.5s" repeatCount="indefinite"><mpath href="#chargePathD"/></animateMotion></circle><circle class="particle charge-particle"><animateMotion dur="2.5s" begin="-1.25s" repeatCount="indefinite"><mpath href="#chargePathD"/></animateMotion></circle>
          <circle class="particle battery-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#batteryPathD"/></animateMotion></circle><circle class="particle load-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#loadPathD"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" repeatCount="indefinite"><mpath href="#chargerBusPathD"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" begin="-1.6s" repeatCount="indefinite"><mpath href="#chargerBusPathD"/></animateMotion></circle>
          <g><rect class="energy-node" x="30" y="95" width="190" height="165" rx="17"/><path class="node-icon" d="M125 116l-18 28h14l-4 22 25-32h-14l3-18Z"/><text class="node-title" x="125" y="188" text-anchor="middle">Зарядний пристрій</text><text class="node-value" data-ref="chargerValue" x="125" y="218" text-anchor="middle">—</text><text class="node-caption" x="125" y="242" text-anchor="middle">Вихід до MOSFET</text></g>
          <g class="mosfet-visual" data-ref="mosfetVisual"><rect class="energy-node mosfet-node" x="330" y="100" width="190" height="155" rx="17"/><rect class="fet-chip" x="372" y="119" width="42" height="35" rx="6"/><rect class="fet-chip" x="436" y="119" width="42" height="35" rx="6"/><text class="fet-label" x="393" y="142" text-anchor="middle">Q1</text><text class="fet-label" x="457" y="142" text-anchor="middle">Q2</text><path class="node-icon" d="M414 137h22"/><text class="node-title small-title" x="425" y="181" text-anchor="middle">Зарядний MOSFET</text><text class="node-caption" x="425" y="202" text-anchor="middle">2 × HYG210P06 · пара</text><text class="node-value state-value" data-ref="mosfetState" x="425" y="232" text-anchor="middle">ПОМИЛКА</text></g>
          <g><rect class="energy-node" x="650" y="80" width="190" height="180" rx="17"/><rect class="battery-icon" x="713" y="101" width="65" height="36" rx="5"/><path class="node-icon" d="M778 112h7v14h-7M724 111v16m17-16v16m17-16v16"/><text class="node-title" x="745" y="170" text-anchor="middle">Акумулятор LiFePO₄</text><text class="node-caption" x="745" y="191" text-anchor="middle">4S2P</text><text class="node-value" data-ref="batteryValue" x="745" y="229" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="650" y="335" width="190" height="140" rx="17"/><path class="node-icon" d="M700 365h90m-90 12h90m-90 12h90"/><text class="node-title" x="745" y="423" text-anchor="middle">Шина живлення</text><text class="node-value" data-ref="busValue" x="745" y="454" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="880" y="335" width="170" height="140" rx="17"/><rect class="device-icon" x="930" y="359" width="70" height="40" rx="6"/><path class="node-icon" d="M941 371h48m-48 10h31"/><text class="node-title" x="965" y="426" text-anchor="middle">Роутер + ONU</text><text class="node-caption" x="965" y="450" text-anchor="middle">Навантаження 12 В</text></g>
          <text class="branch-status" data-ref="chargerBusStatus" x="440" y="317" text-anchor="middle">Шлях до шини: невідомо</text><text class="branch-status" data-ref="branchStatus" x="425" y="285" text-anchor="middle">Стан невідомий</text><text class="branch-status" data-ref="busSupplyStatus" x="745" y="315" text-anchor="middle">Джерело невідоме</text>
        </svg>
        <svg class="energy-svg mobile-energy" viewBox="0 0 400 900" role="img" aria-label="Ілюстративна схема живлення ДБЖ">
          <defs><linearGradient id="panelM" x2="0" y2="1"><stop stop-color="#1b2b43"/><stop offset="1" stop-color="#111b2b"/></linearGradient><filter id="energyGlowM" x="-40%" y="-40%" width="180%" height="180%"><feGaussianBlur stdDeviation="5" result="blur"/><feMerge><feMergeNode in="blur"/><feMergeNode in="SourceGraphic"/></feMerge></filter></defs>
          <path id="chargePathM" class="motion-path" d="M200 128V400"/><path id="batteryPathM" class="motion-path" d="M200 522V595"/><path id="loadPathM" class="motion-path" d="M200 716V785"/><path id="chargerBusPathM" class="motion-path" d="M200 190H35V650H70"/>
          <path class="energy-line charge-line" d="M200 128V215M200 330V400"/><path class="energy-line battery-line" d="M200 522V595"/><path class="energy-line load-line" d="M200 716V785"/><path class="energy-line charger-bus-line" d="M200 190H35V650H70"/><circle class="bus-junction" cx="200" cy="190" r="6"/>
          <circle class="particle charge-particle"><animateMotion dur="2.5s" repeatCount="indefinite"><mpath href="#chargePathM"/></animateMotion></circle><circle class="particle charge-particle"><animateMotion dur="2.5s" begin="-1.25s" repeatCount="indefinite"><mpath href="#chargePathM"/></animateMotion></circle>
          <circle class="particle battery-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#batteryPathM"/></animateMotion></circle><circle class="particle load-particle"><animateMotion dur="1.8s" repeatCount="indefinite"><mpath href="#loadPathM"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" repeatCount="indefinite"><mpath href="#chargerBusPathM"/></animateMotion></circle><circle class="particle charger-bus-particle"><animateMotion dur="3.2s" begin="-1.6s" repeatCount="indefinite"><mpath href="#chargerBusPathM"/></animateMotion></circle>
          <g><rect class="energy-node" x="70" y="20" width="260" height="110" rx="16"/><path class="node-icon" d="M190 37l-16 22h13l-3 19 23-26h-13l3-15Z"/><text class="node-title" x="200" y="92" text-anchor="middle">Зарядний пристрій LiitoKala</text><text class="node-value" data-ref="chargerValue" x="200" y="117" text-anchor="middle">—</text></g>
          <g class="mosfet-visual" data-ref="mosfetVisual"><rect class="energy-node mosfet-node" x="70" y="215" width="260" height="115" rx="16"/><rect class="fet-chip" x="139" y="230" width="42" height="32" rx="5"/><rect class="fet-chip" x="219" y="230" width="42" height="32" rx="5"/><text class="fet-label" x="160" y="251" text-anchor="middle">Q1</text><text class="fet-label" x="240" y="251" text-anchor="middle">Q2</text><text class="node-title small-title" x="200" y="282" text-anchor="middle">Модуль зарядного MOSFET</text><text class="node-caption" x="200" y="302" text-anchor="middle">2 × HYG210P06 · GPIO10</text><text class="node-value state-value" data-ref="mosfetState" x="200" y="322" text-anchor="middle">ПОМИЛКА</text></g>
          <g><rect class="energy-node" x="70" y="400" width="260" height="125" rx="16"/><rect class="battery-icon" x="170" y="414" width="60" height="30" rx="4"/><path class="node-icon" d="M230 422h7v13h-7m-49-7v14m16-14v14m16-14v14"/><text class="node-title" x="200" y="473" text-anchor="middle">Акумулятор LiFePO₄</text><text class="node-caption" x="200" y="490" text-anchor="middle">4S2P</text><text class="node-value" data-ref="batteryValue" x="200" y="507" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="70" y="595" width="260" height="125" rx="16"/><path class="node-icon" d="M150 618h100m-100 10h100m-100 10h100"/><text class="node-title" x="200" y="674" text-anchor="middle">Шина живлення · 12 В</text><text class="node-value" data-ref="busValue" x="200" y="704" text-anchor="middle">—</text></g>
          <g><rect class="energy-node" x="70" y="785" width="260" height="100" rx="16"/><rect class="device-icon" x="165" y="799" width="70" height="34" rx="5"/><path class="node-icon" d="M175 810h50m-50 9h31"/><text class="node-title" x="200" y="861" text-anchor="middle">Роутер + ONU</text></g>
          <text class="branch-status" data-ref="chargerBusStatus" x="18" y="466" text-anchor="middle" transform="rotate(-90 18 466)">Шлях до шини: невідомо</text><text class="branch-status" data-ref="branchStatus" x="200" y="366" text-anchor="middle">Стан невідомий</text><text class="branch-status" data-ref="busSupplyStatus" x="200" y="585" text-anchor="middle">Джерело невідоме</text>
        </svg>
        <svg class="energy-svg technical-svg" viewBox="0 0 1480 350" role="img" aria-label="Технічна схема ДБЖ: зарядний пристрій, MOSFET, акумулятор, діодні гілки, Buck-Boost і роутер">
          <defs><pattern id="techGrid" width="28" height="28" patternUnits="userSpaceOnUse"><path d="M28 0H0V28" fill="none" stroke="#15202a" stroke-width="1"/></pattern></defs>
          <rect width="1480" height="350" fill="url(#techGrid)"/>
          <path id="chargePathT" class="motion-path" d="M195 178H220V115H250M435 115H510"/>
          <path id="batteryPathT" class="motion-path" d="M700 115H770M970 115H1000V175H1035"/>
          <path id="chargerBusPathT" class="motion-path" d="M195 195V272H770M970 272H1000V175H1035"/>
          <path id="loadPathT" class="motion-path" d="M1225 175H1280"/>
          <path class="energy-line charge-line" d="M195 178H220V115H250M435 115H510"/>
          <path class="energy-line battery-line" d="M700 115H770M970 115H1000V175H1035"/>
          <path class="energy-line charger-bus-line" d="M195 195V272H770M970 272H1000V175H1035"/>
          <path class="energy-line load-line" d="M1225 175H1280"/>
          <circle class="bus-junction" cx="1000" cy="175" r="5"/>
          <circle class="particle charge-particle"><animateMotion dur="2.2s" repeatCount="indefinite"><mpath href="#chargePathT"/></animateMotion></circle>
          <circle class="particle charge-particle"><animateMotion dur="2.2s" begin="-1.1s" repeatCount="indefinite"><mpath href="#chargePathT"/></animateMotion></circle>
          <circle class="particle battery-particle"><animateMotion dur="2.0s" repeatCount="indefinite"><mpath href="#batteryPathT"/></animateMotion></circle>
          <circle class="particle charger-bus-particle"><animateMotion dur="2.8s" repeatCount="indefinite"><mpath href="#chargerBusPathT"/></animateMotion></circle>
          <circle class="particle charger-bus-particle"><animateMotion dur="2.8s" begin="-1.4s" repeatCount="indefinite"><mpath href="#chargerBusPathT"/></animateMotion></circle>
          <circle class="particle load-particle"><animateMotion dur="1.4s" repeatCount="indefinite"><mpath href="#loadPathT"/></animateMotion></circle>

          <!-- Зарядний пристрій -->
          <g>
            <rect class="energy-node" x="20" y="130" width="175" height="108" rx="8"/>
            <path class="node-icon" d="M44 146l-9 14h7l-2 12 13-17h-7l2-9Z"/>
            <text class="node-title" x="66" y="162">Зарядний пристрій</text>
            <text class="node-caption" x="38" y="194">LiitoKala · CH3</text>
            <text class="node-value" data-ref="chargerValue" x="38" y="222">—</text>
          </g>

          <!-- Ключ MOSFET (2x HYG210P06, P-канал з боді-діодом) -->
          <g class="mosfet-visual" data-ref="mosfetVisual">
            <rect class="energy-node mosfet-node" x="250" y="48" width="185" height="136" rx="8"/>
            <text class="node-title" x="266" y="71">Ключ MOSFET</text>
            <text class="node-value state-value" data-ref="mosfetState" x="421" y="71" text-anchor="end">ПОМИЛКА</text>
            <!-- Q1 -->
            <g class="node-icon" transform="translate(274,88)">
              <line x1="0" y1="28" x2="10" y2="28"/>
              <line x1="10" y1="6" x2="10" y2="28"/>
              <line x1="15" y1="4" x2="15" y2="11"/>
              <line x1="15" y1="15" x2="15" y2="22"/>
              <line x1="15" y1="26" x2="15" y2="33"/>
              <line x1="15" y1="7" x2="30" y2="7"/>
              <line x1="30" y1="7" x2="30" y2="0"/>
              <line x1="15" y1="18" x2="30" y2="18"/>
              <line x1="30" y1="18" x2="30" y2="37"/>
              <line x1="15" y1="29" x2="30" y2="29"/>
              <polyline points="22,14 28,18 22,22" fill="none"/>
              <line x1="30" y1="7" x2="40" y2="7"/>
              <line x1="30" y1="29" x2="40" y2="29"/>
              <line x1="40" y1="7" x2="40" y2="14"/>
              <line x1="40" y1="22" x2="40" y2="29"/>
              <line x1="35" y1="14" x2="45" y2="14"/>
              <polygon points="35,22 45,22 40,14" fill="none"/>
            </g>
            <!-- Q2 -->
            <g class="node-icon" transform="translate(352,88)">
              <line x1="0" y1="28" x2="10" y2="28"/>
              <line x1="10" y1="6" x2="10" y2="28"/>
              <line x1="15" y1="4" x2="15" y2="11"/>
              <line x1="15" y1="15" x2="15" y2="22"/>
              <line x1="15" y1="26" x2="15" y2="33"/>
              <line x1="15" y1="7" x2="30" y2="7"/>
              <line x1="30" y1="7" x2="30" y2="0"/>
              <line x1="15" y1="18" x2="30" y2="18"/>
              <line x1="30" y1="18" x2="30" y2="37"/>
              <line x1="15" y1="29" x2="30" y2="29"/>
              <polyline points="22,14 28,18 22,22" fill="none"/>
              <line x1="30" y1="7" x2="40" y2="7"/>
              <line x1="30" y1="29" x2="40" y2="29"/>
              <line x1="40" y1="7" x2="40" y2="14"/>
              <line x1="40" y1="22" x2="40" y2="29"/>
              <line x1="35" y1="14" x2="45" y2="14"/>
              <polygon points="35,22 45,22 40,14" fill="none"/>
            </g>
            <text class="node-caption" x="342" y="148" text-anchor="middle">2 × HYG210P06 · GPIO10</text>
            <text class="node-caption" x="342" y="168" text-anchor="middle">Q1 · Q2</text>
          </g>

          <!-- Акумулятор LiFePO4 -->
          <g>
            <rect class="energy-node" x="510" y="60" width="190" height="114" rx="8"/>
            <text class="node-title" x="524" y="81">Акумулятор LiFePO₄</text>
            <rect class="tech-battery-shell" x="526" y="94" width="28" height="43" rx="4"/>
            <rect class="tech-battery-cap" x="534" y="89" width="12" height="5" rx="1.5"/>
            <rect class="tech-battery-track" x="531" y="99" width="18" height="33" rx="2"/>
            <rect class="tech-battery-fill" data-ref="batteryFillTech" x="531" y="132" width="18" height="0" rx="2"/>
            <text class="tech-battery-level" data-ref="batterySoc" x="568" y="119">—</text>
            <text class="node-caption" x="568" y="137">4S2P · CH1</text>
            <text class="node-value" data-ref="batteryValue" x="526" y="161">—</text>
            </g>

          <!-- Блок ідеальних діодів -->
          <g>
            <rect class="energy-node" x="770" y="28" width="200" height="278" rx="8"/>
            <text class="node-caption" x="870" y="48" text-anchor="middle">БЛОК ІДЕАЛЬНИХ ДІОДІВ</text>
            <g class="tech-diode-branch battery-diode">
              <rect class="fet-chip diode-chip" x="786" y="62" width="168" height="96" rx="6"/>
              <text class="node-title small-title diode-title" x="870" y="82" text-anchor="middle">Ідеальний діод (АКБ)</text>
              <g class="node-icon diode-icon" transform="translate(838,100)">
                <line x1="0" y1="12" x2="22" y2="12"/>
                <polygon points="22,2 22,22 42,12" fill="none"/>
                <line x1="42" y1="2" x2="42" y2="22"/>
                <line x1="42" y1="12" x2="64" y2="12"/>
              </g>
              <text class="node-caption" x="870" y="146" text-anchor="middle">Гілка акумулятора</text>
            </g>

            <g class="tech-diode-branch charger-diode">
              <rect class="fet-chip diode-chip" x="786" y="194" width="168" height="96" rx="6"/>
              <text class="node-title small-title diode-title" x="870" y="214" text-anchor="middle">Ідеальний діод (Зарядка)</text>
              <g class="node-icon diode-icon" transform="translate(838,232)">
                <line x1="0" y1="12" x2="22" y2="12"/>
                <polygon points="22,2 22,22 42,12" fill="none"/>
                <line x1="42" y1="2" x2="42" y2="22"/>
                <line x1="42" y1="12" x2="64" y2="12"/>
              </g>
              <text class="node-caption" x="870" y="278" text-anchor="middle">Гілка зарядного</text>
            </g>
          </g>

          <!-- Перетворювач Buck-Boost -->
          <g>
            <rect class="energy-node" x="1035" y="122" width="190" height="106" rx="8"/>
            <text class="node-title" x="1055" y="148">Перетворювач</text>
            <text class="node-caption" x="1055" y="166">Buck-Boost · CH2</text>
            <text class="node-value" data-ref="busValue" x="1055" y="204">—</text>
          </g>

          <!-- Роутер + ONU -->
          <g>
            <rect class="energy-node" x="1280" y="132" width="180" height="106" rx="8"/>
            <text class="node-title" x="1298" y="158">Роутер + ONU</text>
            <g class="node-icon" transform="translate(1338,174)">
              <rect x="0" y="14" width="64" height="16" rx="3" fill="none"/>
              <line x1="14" y1="14" x2="10" y2="0"/>
              <line x1="50" y1="14" x2="54" y2="0"/>
              <circle cx="14" cy="22" r="1.5"/>
              <circle cx="24" cy="22" r="1.5"/>
              <circle cx="34" cy="22" r="1.5"/>
            </g>
            <text class="node-caption" x="1298" y="222">Навантаження 12 В</text>
          </g>

          <text class="branch-status" data-ref="chargerBusStatus" x="585" y="294" text-anchor="middle">Шлях зарядного до шини</text>
          <text class="branch-status" data-ref="busSupplyStatus" x="1130" y="252" text-anchor="middle">Загальна шина</text>
        </svg>
      </div><p class="energy-note">Схема показує обидві діодні гілки та перетворювач. INA3221 вимірює напругу на CH1, CH2 і CH3; фактичні струм та напрямок потоку не вимірюються. <span data-ref="diodeEstimate">Активна гілка: невідомо.</span></p></article>

    <article class="card side"><h3 class="section-title">Керування заряджанням</h3><div class="control-line"><div><div class="label">Команда на GPIO10</div><div id="mosfetValue" class="control-value">—</div></div><span id="controlMode" class="pill">Автоматично</span></div><div class="sub" style="margin-top:5px">LOW = ВИМК. · HIGH = УВІМК.</div><div class="sub" id="gridStatus">Зарядний пристрій: невідомо</div><div class="sub" id="chargeState" style="margin-top:5px">Заряджання: очікування</div><div class="sub" id="forcePending">Примусове заряджання: не очікується</div><div class="sub" id="chargeReason">Остання дія: —</div><div class="buttons"><button id="mosfetOff" class="btn" onclick="setMosfet(0)">Вимкнути</button><button id="mosfetOn" class="btn primary" onclick="setMosfet(1)">Увімкнути</button><button id="mosfetAuto" class="btn" onclick="setMosfet('auto')">Автоматично</button></div><p id="mosfetMessage" class="note">Ручний режим діє до перезавантаження або вибору «Автоматично». Захист може примусово встановити GPIO10 у LOW.</p></article>

    <article class="card history"><h3 class="section-title">Історія напруги</h3><div id="historyEmpty" class="note">Очікування показань напруги. Історія зберігається лише в цій вкладці браузера.</div><div class="chart-wrap"><canvas id="chart" class="chart" aria-label="Графік історії напруги"></canvas></div><div class="legend"><span><i class="swatch" style="background:#53d7e8"></i>Акумулятор</span><span><i class="swatch" style="background:#80a9ff"></i>Шина живлення</span><span><i class="swatch" style="background:#f1bb65"></i>Зарядний пристрій</span></div></article>

    <article class="card system"><h3 class="section-title">Відомості про систему</h3><div class="info"><span>Контролер</span><span>ESP32-C3</span><span>Прошивка</span><span id="firmware">—</span><span>Час роботи</span><span id="uptime">—</span><span>Вільна пам’ять</span><span id="heap">—</span><span>Вебсервер</span><span id="webState">—</span><span>OTA</span><span id="otaState">—</span><span>Назва Wi-Fi</span><span id="ssid" class="ssid">—</span><span>Рівень сигналу</span><span id="rssi">—</span></div></article>

    <article class="card restore"><h3 class="section-title">Відновлення після тривалої відсутності мережі</h3><div id="forceRechargeState" class="pill">Не очікується</div><strong>Примусове заряджання після відсутності мережі понад 20 хвилин</strong><div class="unavailable" id="outageDuration">Тривалість відсутності мережі: 00:00</div><div class="unavailable">Заряджання триватиме до 14,2 В, після чого збережений прапорець буде скинуто.</div></article>
    <article class="card firmwareCard"><h3 class="section-title">Оновлення прошивки</h3><p class="note">Завантажте зібраний файл .bin на сторінці OTA.</p><div class="firmware-actions"><a class="btn primary" href="/update">Відкрити сторінку оновлення</a></div><p class="note">Не вимикайте живлення контролера під час оновлення.</p></article>

  </section>
  <footer class="footer">Локальний монітор ДБЖ · <span id="updatedAt">Оновлено —</span> · Напругу вимірює INA3221.</footer>
</main>
<script>
const historyData = [];
const HISTORY_LIMIT = 120;
let refreshBusy = false;
let commandBusy = false;
let lastValues = {};
let lastStatusData = null;
const $ = id => document.getElementById(id);

function setDot(id, online) {
  $(id).className = 'dot ' + (online ? 'online' : 'offline');
}

function fmtUptime(ms) {
  if (!Number.isFinite(ms)) return '—';
  let seconds = Math.floor(ms / 1000);
  const days = Math.floor(seconds / 86400);
  seconds %= 86400;
  const hours = Math.floor(seconds / 3600);
  seconds %= 3600;
  const minutes = Math.floor(seconds / 60);
  seconds %= 60;
  return (days ? days + ' д ' : '') + String(hours).padStart(2, '0') + ':' +
    String(minutes).padStart(2, '0') + ':' + String(seconds).padStart(2, '0');
}

function estimateBatterySoc(voltage) {
  if (!Number.isFinite(voltage)) return null;
  const points = [
    [10.0, 0], [12.0, 10], [12.8, 20], [12.9, 30], [13.0, 45],
    [13.1, 60], [13.2, 70], [13.3, 80], [13.4, 90], [13.6, 100]
  ];
  if (voltage <= points[0][0]) return 0;
  for (let i = 1; i < points.length; i++) {
    const [upperVoltage, upperSoc] = points[i];
    const [lowerVoltage, lowerSoc] = points[i - 1];
    if (voltage <= upperVoltage) {
      return Math.round(lowerSoc + (voltage - lowerVoltage) *
        (upperSoc - lowerSoc) / (upperVoltage - lowerVoltage));
    }
  }
  return 100;
}

function renderBatterySoc(measurement) {
  const available = measurement?.available === true &&
    measurement.status === 'OK' && Number.isFinite(measurement.voltageV);
  const soc = available ? estimateBatterySoc(measurement.voltageV) : null;
  const label = soc === null ? '—' : '≈ ' + soc + '%';
  $('batterySoc').textContent = label;
  document.querySelectorAll('[data-ref="batterySoc"]').forEach(el => { el.textContent = label; });
  const width = (soc === null ? 0 : soc) + '%';
  $('batterySocBar').style.width = width;
  document.querySelectorAll('[data-ref="batterySocBar"]').forEach(el => { el.style.width = width; });
  $('flowBatteryLevel').style.height = width;
  const fillHeight = soc === null ? 0 : Math.max(0, Math.min(33, soc * 0.33));
  document.querySelectorAll('[data-ref="batteryFillTech"]').forEach(el => {
    el.setAttribute('height', fillHeight.toFixed(1));
    el.setAttribute('y', (132 - fillHeight).toFixed(1));
    el.classList.toggle('is-low', soc !== null && soc <= 25 && soc > 10);
    el.classList.toggle('is-crit', soc !== null && soc <= 10);
  });
  for (const bar of [$('batterySocBar').parentElement, ...Array.from(document.querySelectorAll('[data-ref="batterySocBar"]'), el => el.parentElement)]) {
    if (soc === null) bar.removeAttribute('aria-valuenow');
    else bar.setAttribute('aria-valuenow', String(soc));
  }
}

function renderReading(key, measurement) {
  if (!measurement) measurement = {};
  const value = $(key + 'Value');
  const status = $(key + 'Status');
  const volts = Number.isFinite(measurement.voltageV)
    ? measurement.voltageV : null;
  const display = volts === null ? '—' : (measurement.calibrated ? '' : '~') + volts.toFixed(2);
  if (lastValues[key] !== display) {
    value.innerHTML = display + '<span class="unit">V</span>';
    value.classList.add('changed');
    setTimeout(() => value.classList.remove('changed'), 350);
    lastValues[key] = display;
  }
  const state = measurement.status || 'UNAVAILABLE';
  const stateNames = {OK:'НОРМА',UNAVAILABLE:'НЕМАЄ ДАНИХ',SENSOR_ERROR:'ПОМИЛКА ДАТЧИКА'};
  status.querySelector('span').textContent = stateNames[state] || 'НЕМАЄ ДАНИХ';
  status.className = 'status ' + (state === 'SENSOR_ERROR' || state === 'UNAVAILABLE' ? 'error' :
    (measurement.available ? 'ok' : ''));
  $(key + 'Time').textContent = Number.isFinite(measurement.ageMs)
    ? 'Виміряно ' + Math.max(0, measurement.ageMs / 1000).toFixed(1) + ' с тому'
    : 'Немає вимірювань';
  $(key + 'Raw').textContent = '';
}

function updateEnergyDiagram(data, disconnected = false) {
  const charging = data?.charging;
  const gpio = charging?.gpio10;
  const power = charging?.chargerPower || 'UNKNOWN';
  const measurements = data?.measurements || {};
  const batteryVoltage = measurements.battery?.voltageV;
  const chargerVoltage = measurements.charger?.voltageV;
  const batteryValid = measurements.battery?.available === true && Number.isFinite(batteryVoltage);
  const chargerValid = measurements.charger?.available === true && Number.isFinite(chargerVoltage);
  const busPowered = measurements.bus?.available === true &&
    Number.isFinite(measurements.bus.voltageV) && measurements.bus.voltageV > 1;
  let diodeEstimate = 'UNKNOWN';
  if (!disconnected && batteryValid && busPowered) {
    if (charging?.gridPresent === false) {
      diodeEstimate = 'BATTERY';
    } else if (charging?.gridPresent === true && chargerValid) {
      const sourceDifference = chargerVoltage - batteryVoltage;
      if (sourceDifference > 0.1) diodeEstimate = 'CHARGER';
      else if (sourceDifference < -0.1) diodeEstimate = 'BATTERY';
      else diodeEstimate = 'AMBIGUOUS';
    }
  }
  const technicalSvg = document.querySelector('.technical-svg');
  if (technicalSvg) {
    technicalSvg.classList.toggle('battery-diode-active', diodeEstimate === 'BATTERY');
    technicalSvg.classList.toggle('charger-diode-active', diodeEstimate === 'CHARGER');
  }
  const diodeEstimateLabels = {
    BATTERY: 'Активна гілка: акумулятор.',
    CHARGER: 'Активна гілка: зарядний пристрій.',
    AMBIGUOUS: 'Напруги близькі; активну гілку не визначено.',
    UNKNOWN: 'Активну гілку не визначено.'
  };
  document.querySelectorAll('[data-ref="diodeEstimate"]').forEach(el => {
    el.textContent = diodeEstimateLabels[diodeEstimate];
  });
  const hasControl = !!gpio && typeof gpio.commandHigh === 'boolean';
  const controlError = disconnected || !hasControl;
  const mosfetOn = hasControl && gpio.commandHigh;
  const chargeEnabled = !controlError && power === 'AVAILABLE_ESTIMATE' && mosfetOn;
  const chargerBusEstimated = !controlError && power === 'AVAILABLE_ESTIMATE' &&
    data?.powerFlow?.chargerToBus === 'ESTIMATED' && data?.powerFlow?.busToLoad === 'ESTIMATED';
  const batteryEstimated = !controlError && power === 'NO_POWER' &&
    data?.powerFlow?.batteryToBus === 'ESTIMATED' && data?.powerFlow?.busToLoad === 'ESTIMATED';

  document.querySelectorAll('.energy-svg').forEach(svg => {
    svg.classList.toggle('charge-active', chargeEnabled);
    svg.classList.toggle('battery-active', batteryEstimated);
    svg.classList.toggle('charger-bus-active', chargerBusEstimated);
    svg.classList.toggle('charger-no-power', power === 'NO_POWER');
    svg.classList.toggle('control-error', controlError);
  });

  const mosfetText = controlError ? 'Помилка' :
    (mosfetOn ? 'Увімкнено' : 'Вимкнено');
  const flowStrip = $('flowMosfetStrip');
  $('flowMosfetState').textContent = controlError ? 'Помилка' : (mosfetOn ? 'Увімкнено' : 'Вимкнено');
  flowStrip.classList.toggle('is-on', !controlError && mosfetOn);
  flowStrip.classList.toggle('is-error', controlError);
  const chargerState = charging?.gridPresent === true ? 'Є мережа' :
    charging?.gridPresent === false ? 'Немає мережі' : 'Невідомо';
  $('flowChargerStatus').textContent = disconnected ? 'Немає зв’язку' : chargerState;
  $('flowBatteryStatus').textContent = !disconnected && measurements.battery?.available ? 'Норма' : 'Немає даних';
  $('flowBusStatus').textContent = !disconnected && measurements.bus?.available ? 'Норма' : 'Немає даних';
  document.querySelectorAll('[data-ref="mosfetState"]').forEach(el => { el.textContent = mosfetText; });
  let branchText = 'Стан невідомий';
  if (power === 'NO_POWER') branchText = 'Живлення відсутнє';
  else if (power === 'AVAILABLE_ESTIMATE') branchText = mosfetOn
    ? 'Шлях увімкнено' : 'Джерело є · шлях вимкнено';
  if (controlError) branchText = 'Помилка керування';
  document.querySelectorAll('[data-ref="branchStatus"]').forEach(el => { el.textContent = branchText; });

  const chargerBusText = chargerBusEstimated ? 'Зарядний пристрій → шина' :
    (power === 'NO_POWER' ? 'Зарядний пристрій · живлення відсутнє' :
      'Шлях до шини: невідомо');
  document.querySelectorAll('[data-ref="chargerBusStatus"]').forEach(el => {
    el.textContent = controlError ? 'Помилка зарядного шляху' : chargerBusText;
  });
  const busSupplyText = chargerBusEstimated ? 'Шина живиться від зарядного' :
    (batteryEstimated ? 'Шина живиться від акумулятора' : 'Джерело невідоме');
  document.querySelectorAll('[data-ref="busSupplyStatus"]').forEach(el => {
    el.textContent = controlError ? 'Помилка джерела шини' : busSupplyText;
  });
  let summary = 'Напрямок живлення не підтверджено';
  if (controlError) summary = 'Помилка керування';
  else if (chargeEnabled && chargerBusEstimated) summary = 'Заряджання та живлення шини';
  else if (chargeEnabled) summary = 'Шлях заряджання увімкнено · ілюстрація';
  else if (chargerBusEstimated) summary = 'Живлення від зарядного';
  else if (batteryEstimated) summary = 'Живлення від акумулятора';
  else if (power === 'NO_POWER') summary = 'Немає живлення зарядного пристрою';
  document.querySelectorAll('[data-ref="flowSummary"]').forEach(el => { el.textContent = summary; });

  const refs = {
    chargerValue: data?.measurements?.charger,
    batteryValue: data?.measurements?.battery,
    busValue: data?.measurements?.bus
  };
  for (const [ref, measurement] of Object.entries(refs)) {
    const voltage = measurement?.voltageV;
    const text = Number.isFinite(voltage) ? (measurement.calibrated ? '' : '~') + voltage.toFixed(2) + ' V' : '—';
    document.querySelectorAll('[data-ref="' + ref + '"]').forEach(el => { el.textContent = text; });
  }
}

function addHistory(data) {
  const point = {time: Date.now()};
  for (const key of ['battery', 'bus', 'charger']) {
    const value = data.measurements[key]?.voltageV;
    point[key] = Number.isFinite(value) ? value : null;
  }
  if (['battery', 'bus', 'charger'].some(key => Number.isFinite(point[key]))) {
    historyData.push(point);
    if (historyData.length > HISTORY_LIMIT) historyData.shift();
  }
  drawChart();
}

function drawChart() {
  const canvas = $('chart');
  const box = canvas.getBoundingClientRect();
  if (!box.width || !box.height) return;
  const ctx = canvas.getContext('2d');
  const scale = window.devicePixelRatio || 1;
  canvas.width = box.width * scale;
  canvas.height = box.height * scale;
  ctx.setTransform(scale, 0, 0, scale, 0, 0);
  const w = box.width, h = box.height, p = {left: 42, right: 8, top: 12, bottom: 27};
  ctx.clearRect(0, 0, w, h);
  const isObsidian = document.body.dataset.design === 'obsidian';
  const isTechnical = document.body.dataset.design === 'technical';
  const isTelemetry = isObsidian || isTechnical;
  const series = isTelemetry
    ? [['battery', '#38BDF8'], ['bus', '#60A5FA'], ['charger', '#F59E0B']]
    : [['battery', '#53d7e8'], ['bus', '#80a9ff'], ['charger', '#f1bb65']];
  const values = historyData.flatMap(point => series.map(item => point[item[0]])
    .filter(Number.isFinite));
  $('historyEmpty').classList.toggle('hidden', values.length > 0);
  if (!values.length) return;
  let min = Math.min(...values), max = Math.max(...values);
  if (max - min < 0.2) { min -= 0.1; max += 0.1; }
  else { const pad = (max - min) * 0.12; min -= pad; max += pad; }
  const plotW = w - p.left - p.right, plotH = h - p.top - p.bottom;
  ctx.strokeStyle = isTelemetry ? '#233041' : '#26364d';
  ctx.fillStyle = isTelemetry ? '#8295AB' : '#8fa1b8';
  ctx.font = isTelemetry ? '10px "JetBrains Mono", ui-monospace, monospace' : '10px system-ui';
  for (let i = 0; i < 4; i++) {
    const y = p.top + plotH * i / 3, v = max - (max - min) * i / 3;
    ctx.beginPath(); ctx.moveTo(p.left, y); ctx.lineTo(w - p.right, y); ctx.stroke();
    ctx.fillText(v.toFixed(1) + ' V', 2, y + 3);
  }
  for (let i = 0; i < 3; i++) {
    const index = Math.round((historyData.length - 1) * i / 2);
    const point = historyData[index];
    if (point) ctx.fillText(new Date(point.time).toLocaleTimeString('uk-UA'),
      Math.max(p.left, p.left + plotW * i / 2 - 24), h - 5);
  }
  for (const [key, color] of series) {
    ctx.strokeStyle = color; ctx.lineWidth = isTelemetry ? 1.8 : 2; ctx.beginPath();
    let started = false;
    historyData.forEach((point, index) => {
      const value = point[key];
      if (!Number.isFinite(value)) { started = false; return; }
      const x = p.left + (historyData.length < 2 ? plotW : plotW * index / (historyData.length - 1));
      const y = p.top + (max - value) * plotH / (max - min);
      if (!started) { ctx.moveTo(x, y); started = true; } else ctx.lineTo(x, y);
    });
    ctx.stroke();
  }
}

function ukrainianChargeReason(reason) {
  const labels = {
    'Startup safety state: GPIO10 LOW': 'Під час запуску GPIO10 встановлено в LOW.',
    'OTA update safety interlock': 'GPIO10 вимкнено на час оновлення прошивки.',
    'INA3221 reading missing, stale or implausible': 'Немає надійних показань INA3221.',
    'Charger voltage below 12.0 V; charging disabled': 'Напруга зарядного пристрою нижча за 12,0 В.',
    'Waiting for stable charger voltage at or above 12.0 V': 'Очікування стабільної напруги зарядного пристрою від 12,0 В.',
    'Manual override requested GPIO10 LOW': 'Ручна команда вимкнула GPIO10.',
    'Automatic charging control restored': 'Повернуто автоматичне керування заряджанням.',
    'Battery reached 14.2 V for 5 seconds': 'Напруга акумулятора трималася на рівні 14,2 В протягом 5 секунд.',
    'Manual override enabled GPIO10 HIGH': 'Ручною командою увімкнено GPIO10.',
    'Battery at 14.2 V; confirming stop threshold': 'Підтверджується поріг вимкнення 14,2 В.',
    'Force recharge complete at 14.2 V': 'Примусове заряджання завершено при 14,2 В.',
    'Long outage recovery charge': 'Триває відновлювальне заряджання після тривалої перерви.',
    'Resuming normal charge request': 'Продовжується звичайне заряджання.',
    'Normal charging is waiting for 13.2 V': 'Очікування зниження напруги акумулятора до 13,2 В.',
    'Battery at or below 13.2 V for 30 seconds': 'Напруга акумулятора була не вище 13,2 В протягом 30 секунд.',
    'OTA update is in progress': 'Триває оновлення прошивки.',
    'INA3221 readings are unavailable or implausible': 'Показання INA3221 недоступні або недостовірні.',
    'Charger voltage must be stably at or above 12.0 V': 'Для ввімкнення потрібна стабільна напруга зарядного пристрою від 12,0 В.',
    'Battery is already at or above 14.2 V': 'Акумулятор уже досяг напруги 14,2 В.'
  };
  if (labels[reason]) return labels[reason];
  const rejected = 'Manual ON rejected: ';
  if (reason && reason.startsWith(rejected)) {
    return 'Ручне ввімкнення відхилено. ' +
      (labels[reason.slice(rejected.length)] || 'Перевірте умови безпеки.');
  }
  return 'Причину не визначено.';
}

async function refresh() {
  if (refreshBusy) return;
  refreshBusy = true;
  try {
    const response = await fetch('/api/status', {cache: 'no-store'});
    if (!response.ok) throw Error('status_unavailable');
    const data = await response.json();
    if (!data?.system || !data?.measurements || !data?.wifi) throw Error('status_invalid');
    lastStatusData = data;
    document.body.dataset.design = 'technical';
    document.body.classList.remove('theme-loading');
    updateEnergyDiagram(data);
    setDot('espDot', true); $('espState').textContent = 'Контролер на зв’язку';
    setDot('wifiDot', !!data.wifi.connected);
    const inaStatus = data.sensors?.ina3221?.status || 'DISCONNECTED';
    const inaNames = {CONNECTED:'підключено',DISCONNECTED:'не підключено',I2C_ERROR:'помилка зв’язку'};
    $('inaState').textContent = 'INA3221: ' + (inaNames[inaStatus] || 'немає даних');
    setDot('inaDot', inaStatus === 'CONNECTED');
    $('wifiState').textContent = data.wifi.connected ? 'Wi-Fi підключено' : 'Wi-Fi не підключено';
    const signal = Number.isFinite(data.wifi.rssi)
      ? Math.max(0, Math.min(100, (data.wifi.rssi + 100) * 2)) : 0;
    $('wifiQuality').style.width = signal + '%';
    $('ipAddress').textContent = 'IP ' + (data.wifi.ip || '—');
    $('ssid').textContent = data.wifi.ssid || '—';
    $('rssi').textContent = Number.isFinite(data.wifi.rssi) ? data.wifi.rssi + ' dbm' : '—';
    $('firmware').textContent = data.system.firmwareVersion || '—';
    $('uptime').textContent = fmtUptime(data.system.uptimeMs);
    $('heap').textContent = Number.isFinite(data.system.freeHeapBytes)
      ? Math.round(data.system.freeHeapBytes / 1024) + ' КБ' : '—';
    $('webState').textContent = data.system.webServer === 'RUNNING' ? 'Працює' : 'Зупинено';
    $('otaState').textContent = data.system.otaInProgress ? 'Триває' : 'Готово';

    const systemStates = {INITIALIZING:'Запуск',MONITORING_ONLY:'Моніторинг',
      WARNING:'Увага',ERROR:'Помилка',WIFI_DISCONNECTED:'Wi-Fi не підключено',
      OTA_UPDATE:'Оновлення прошивки'};
    $('mainState').textContent = systemStates[data.system.state] || 'Стан невідомий';
    const hints = {
      'Charge mode and energy direction are not measured.': 'Режим заряджання та напрямок потоку енергії не вимірюються.',
      'INA3221 I2C communication error.': 'Помилка зв’язку з INA3221.',
      'INA3221 is disconnected or readings are stale.': 'INA3221 не підключено або показання застаріли.',
      'Wi-Fi is disconnected.': 'З’єднання Wi-Fi втрачено.',
      'Firmware update is in progress.': 'Триває оновлення прошивки.',
      'Waiting for INA3221 readings.': 'Очікування показань INA3221.'
    };
    $('mainHint').textContent = hints[data.system.stateHint] || 'Стан контролера оновлюється автоматично.';
    const now = new Date().toLocaleTimeString('uk-UA');
    $('lastUpdate').textContent = 'Оновлено ' + now;
    $('updatedAt').textContent = 'Оновлено ' + now;
    renderReading('battery', data.measurements.battery);
    renderBatterySoc(data.measurements.battery);
    renderReading('bus', data.measurements.bus);
    renderReading('charger', data.measurements.charger);

    const charging = data.charging || {};
    const powerNames = {UNKNOWN:'невідомо',NO_POWER:'живлення відсутнє',AVAILABLE_ESTIMATE:'живлення є'};
    $('chargerPowerPresence').textContent = 'Індикація на схемі: ' +
      (powerNames[charging.chargerPower] || 'невідомо');
    if (charging.gpio10) {
      $('mosfetValue').textContent = charging.gpio10.commandHigh
        ? 'Увімкнено · HIGH' : 'Вимкнено · LOW';
    }
    const modes = {AUTOMATIC:'Автоматично',MANUAL_OVERRIDE:'Ручне керування'};
    $('controlMode').textContent = modes[charging.controllerMode] || 'Автоматично';
    $('gridStatus').textContent = 'Мережа за CH3: ' + (charging.gridPresent === true
      ? 'є (від 12,0 В)' : charging.gridPresent === false
        ? 'немає (нижче 12,0 В)' : 'стан невідомий');
    const chargeNames = {WAITING:'очікування',NORMAL_CHARGING:'звичайне заряджання',
      FORCE_RECHARGE:'примусове заряджання',COMPLETE:'заряджання завершено',
      ERROR:'помилка',MANUAL_OVERRIDE:'ручне керування'};
    $('chargeState').textContent = 'Заряджання: ' +
      (chargeNames[charging.chargeState] || 'очікування');
    $('forcePending').textContent = 'Примусове заряджання: ' +
      (charging.forceRechargePending ? 'очікує' : 'не очікує');
    $('forceRechargeState').textContent = charging.forceRechargePending
      ? 'Очікує' : 'Не очікує';
    $('chargeReason').textContent = 'Остання причина: ' +
      ukrainianChargeReason(charging.lastReason || '');
    const outageMs = Number.isFinite(charging.outageDurationMs)
      ? charging.outageDurationMs : 0;
    const outageMinutes = Math.floor(outageMs / 60000);
    const outageSeconds = Math.floor((outageMs % 60000) / 1000);
    $('outageDuration').textContent = 'Тривалість відсутності мережі: ' +
      String(outageMinutes).padStart(2, '0') + ':' +
      String(outageSeconds).padStart(2, '0');
    addHistory(data);
  } catch (error) {
    document.body.classList.remove('theme-loading');
    updateEnergyDiagram(lastStatusData, true);
    setDot('espDot', false); $('espState').textContent = 'Контролер недоступний';
    $('mainState').textContent = 'ЗВ’ЯЗОК ВТРАЧЕНО';
    $('mainHint').textContent = 'Повторне підключення…';
    renderBatterySoc(null);
    for (const key of ['battery', 'bus', 'charger']) {
      const status = $(key + 'Status');
      status.querySelector('span').textContent = 'НЕМАЄ ЗВ’ЯЗКУ';
      status.className = 'status error';
    }
  } finally { refreshBusy = false; }
}

async function setMosfet(value) {
  if (commandBusy) return;
  if (value === 1 && !confirm('Увімкнути зарядний MOSFET через GPIO10? Перевірте підключення зарядного пристрою та захист акумулятора.')) return;
  commandBusy = true;
  const off = $('mosfetOff'), on = $('mosfetOn'), auto = $('mosfetAuto');
  off.disabled = on.disabled = auto.disabled = true;
  $('mosfetMessage').textContent = 'Надсилання команди…';
  try {
    const body = new URLSearchParams({value: String(value)});
    const response = await fetch('/gpio', {method: 'POST', headers: {'Content-Type': 'application/x-www-form-urlencoded'}, body});
    if (!response.ok) throw Error(await response.text());
    if (value !== 'auto' && lastStatusData?.charging?.gpio10) {
      lastStatusData.charging.gpio10.commandHigh = value === 1;
      lastStatusData.charging.gpio10.state = value === 1 ? 'ON' : 'OFF';
      lastStatusData.charging.gpio10.logic = value === 1 ? 'HIGH' : 'LOW';
      updateEnergyDiagram(lastStatusData);
    }
    $('mosfetMessage').textContent = value === 'auto'
      ? 'Автоматичне керування відновлено.'
      : 'Команду прийнято. Оновлюємо стан GPIO10…';
    await refresh();
  } catch (error) {
    $('mosfetMessage').textContent = 'Команду не виконано. ' +
      ukrainianChargeReason((error.message || '').replace(/^Error: /, ''));
  }
  finally { commandBusy = false; off.disabled = on.disabled = auto.disabled = false; }
}

window.addEventListener('resize', drawChart);
refresh();
setInterval(refresh, 2000);
</script>
</body>
</html>
)rawliteral";

const char SETTINGS_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="uk"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="theme-color" content="#0b1220"><title>Налаштування ДБЖ</title>
<style>
:root{color-scheme:dark;--bg:#0c1116;--panel:#121a22;--panel2:#17212b;--line:#263442;--text:#e6eef7;--muted:#8295a9;--cyan:#38bdf8;--green:#34d399;--amber:#f59e0b;--red:#f87171}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--text);font:14px/1.5 "Inter",system-ui,-apple-system,"Segoe UI",sans-serif;min-height:100vh}
.shell{max-width:1060px;margin:auto;padding:22px 20px 38px}
.top{display:flex;justify-content:space-between;align-items:center;gap:18px;padding-bottom:14px;border-bottom:1px solid var(--line);margin-bottom:18px}
.brand{display:flex;align-items:center;gap:12px;min-width:0}
.mark{width:38px;height:38px;flex:0 0 38px;border:1px solid #263c50;border-radius:8px;background:#121a22;color:var(--cyan);display:grid;place-items:center}
.brand h1{font-size:16px;line-height:1.2;letter-spacing:.045em;text-transform:uppercase;margin:0;font-weight:700}
.brand p{font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.035em;color:var(--muted);margin:5px 0 0}
a{color:var(--cyan);text-decoration:none}
.card{background:var(--panel);border:1px solid var(--line);border-radius:8px;padding:17px 18px;margin:13px 0}
.card h2{font:600 12px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.07em;text-transform:uppercase;color:#91a3b5;margin:0 0 7px}
.note{font:10px/1.55 "JetBrains Mono",ui-monospace,monospace;color:var(--muted);margin:5px 0 14px}
.grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:13px}
.field{display:block;color:#91a3b5;font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.025em;text-transform:uppercase}
.field input,.field select{display:block;width:100%;margin-top:6px;padding:9px 10px;border:1px solid #2a3a4b;border-radius:6px;background:#0c1116;color:var(--text);font:12px "JetBrains Mono",ui-monospace,monospace;outline:none}
.field input:focus,.field select:focus{border-color:var(--cyan);box-shadow:0 0 0 2px #38bdf822}
input[type=color]{height:38px;padding:3px}
.buttons{display:flex;gap:8px;margin-top:14px;flex-wrap:wrap}
.btn{display:inline-flex;align-items:center;justify-content:center;border:1px solid #2a3a4e;border-radius:6px;padding:9px 12px;background:#16202c;color:#cbd8e6;font:600 10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.04em;text-transform:uppercase;cursor:pointer}
.btn.primary{background:#0f2a3d;border-color:var(--cyan);color:var(--cyan)}
.btn:hover{border-color:#4b6881}.btn:disabled{opacity:.5;cursor:wait}
.message{min-height:18px;color:var(--cyan);font:10px "JetBrains Mono",ui-monospace,monospace;margin:9px 0 0}
.status{display:inline-flex;align-items:center;border:1px solid var(--line);background:#121a22;border-radius:6px;padding:6px 9px;color:#aebdcd;font:10px "JetBrains Mono",ui-monospace,monospace}
.links{display:flex;gap:14px;flex-wrap:wrap;margin-top:18px;font:10px "JetBrains Mono",ui-monospace,monospace}
@media(max-width:700px){.shell{padding:17px 13px 30px}.top{align-items:flex-start;flex-direction:column}.grid{grid-template-columns:repeat(2,minmax(0,1fr))}.card{padding:15px}}
@media(max-width:420px){.grid{grid-template-columns:1fr}}
</style></head><body><main class="shell">
<header class="top"><div class="brand"><div class="mark" aria-hidden="true"><svg width="22" height="22" viewBox="0 0 24 24" fill="none"><path d="M13.2 2.8 5.8 13h5.1l-.5 8.2L18.2 11h-5.1l.1-8.2Z" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"/></svg></div><div><h1>Центр керування ДБЖ</h1><p>НАЛАШТУВАННЯ · ESP32-C3</p></div></div><span id="connection" class="status">ПІДКЛЮЧЕННЯ…</span></header>
<section class="card"><h2>Оформлення панелі</h2><p class="note">Використовується єдина тема — «Технічна схема».</p></section>
<section class="card"><h2>Індикація напруги зарядного пристрою</h2><p class="note">Цей поріг змінює лише напис «ЖИВЛЕННЯ ВІДСУТНЄ» та ілюстрацію на схемі. Він не керує GPIO10 або заряджанням.</p><form onsubmit="saveChargerThreshold(event)"><div class="grid"><label class="field">Поріг відсутності живлення · В<input id="chargerThreshold" type="number" min="0.000001" max="1000000" step="any" placeholder="12"></label></div><div class="buttons"><button id="thresholdSave" class="btn primary" type="submit">Зберегти поріг</button><button class="btn" type="button" onclick="clearChargerThreshold()">Очистити</button></div></form><p id="thresholdMessage" class="message"></p></section>
<section class="card"><h2>Світлодіод стану RGB</h2><p class="note">Виберіть три різні виходи RGB на GPIO4–GPIO7. GPIO0 і GPIO1 використовуються INA3221 для I²C, GPIO10 — для MOSFET. Виберіть тип підключення світлодіода та використовуйте струмообмежувальні резистори.</p><form id="rgbForm" onsubmit="saveRgb(event)"><div class="grid"><label class="field">Вихід червоного<select id="redPin"><option>4</option><option>5</option><option>6</option><option>7</option></select></label><label class="field">Вихід зеленого<select id="greenPin"><option>4</option><option>5</option><option>6</option><option>7</option></select></label><label class="field">Вихід синього<select id="bluePin"><option>4</option><option>5</option><option>6</option><option>7</option></select></label><label class="field">Тип підключення світлодіода<select id="commonAnode"><option value="1">Спільний анод</option><option value="0">Спільний катод</option></select></label><label class="field">ЗАПУСК<input id="rgbInitializing" type="color" value="#4a8cff"></label><label class="field">МОНІТОРИНГ<input id="rgbMonitoring" type="color" value="#38d9c2"></label><label class="field">УВАГА<input id="rgbWarning" type="color" value="#f1bb65"></label><label class="field">ПОМИЛКА<input id="rgbError" type="color" value="#ff5e6c"></label><label class="field">WI-FI НЕ ПІДКЛЮЧЕНО<input id="rgbWifiDisconnected" type="color" value="#a783ff"></label><label class="field">ОНОВЛЕННЯ OTA<input id="rgbOtaUpdate" type="color" value="#68b5ff"></label></div><div class="buttons"><button id="rgbSave" class="btn primary" type="submit">Зберегти налаштування RGB</button></div></form><p id="rgbMessage" class="message"></p></section>
<nav class="links"><a href="/">← Панель</a><a href="/update">Оновлення прошивки</a></nav>
</main><script>
const $=id=>document.getElementById(id);let busy=false;
async function loadSettings(){
  try{
    const r=await fetch('/api/status',{cache:'no-store'});
    if(!r.ok)throw Error();
    const d=await r.json();
    $('connection').textContent='Контролер на зв’язку · '+(d.wifi.ip||'IP невідомий');
    $('chargerThreshold').value=Number.isFinite(d.charging.chargerPresentThresholdV)?d.charging.chargerPresentThresholdV:'12';
    if(d.rgbLed){
      $('redPin').value=String(d.rgbLed.pins.red);
      $('greenPin').value=String(d.rgbLed.pins.green);
      $('bluePin').value=String(d.rgbLed.pins.blue);
      $('commonAnode').value=d.rgbLed.commonAnode?'1':'0';
      for(const [key,id] of [['initializing','rgbInitializing'],['monitoring','rgbMonitoring'],['warning','rgbWarning'],['error','rgbError'],['wifiDisconnected','rgbWifiDisconnected'],['otaUpdate','rgbOtaUpdate']])$(id).value=d.rgbLed.colors[key];
    }
  }catch(e){$('connection').textContent='Контролер недоступний. Перевірте з’єднання.'}
}
async function saveChargerThreshold(event){
  event.preventDefault();
  $('thresholdSave').disabled=true;
  $('thresholdMessage').textContent='Збереження…';
  try{
    const body=new URLSearchParams({threshold:$('chargerThreshold').value});
    const r=await fetch('/charger-threshold',{method:'POST',body});
    if(!r.ok)throw Error();
    if(!$('chargerThreshold').value)$('chargerThreshold').value='12';
    $('thresholdMessage').textContent='Поріг збережено. Він впливає лише на ілюстрацію схеми.';
  }catch(e){$('thresholdMessage').textContent='Не вдалося зберегти поріг.'}
  finally{$('thresholdSave').disabled=false}
}
function clearChargerThreshold(){
  $('chargerThreshold').value='';
  document.querySelector('form[onsubmit="saveChargerThreshold(event)"]').requestSubmit();
}
async function saveRgb(event){
  event.preventDefault();
  if(busy)return;
  const pins=[$('redPin').value,$('greenPin').value,$('bluePin').value];
  if(new Set(pins).size!==3){$('rgbMessage').textContent='Оберіть три різні GPIO.';return}
  busy=true;$('rgbSave').disabled=true;$('rgbMessage').textContent='Збереження…';
  const body=new URLSearchParams({redPin:pins[0],greenPin:pins[1],bluePin:pins[2],commonAnode:$('commonAnode').value,initializing:$('rgbInitializing').value,monitoring:$('rgbMonitoring').value,warning:$('rgbWarning').value,error:$('rgbError').value,wifiDisconnected:$('rgbWifiDisconnected').value,otaUpdate:$('rgbOtaUpdate').value});
  try{
    const r=await fetch('/rgb',{method:'POST',body});
    if(!r.ok)throw Error();
    $('rgbMessage').textContent='Налаштування RGB збережено й застосовано.';
  }catch(e){$('rgbMessage').textContent='Не вдалося зберегти налаштування RGB.'}
  finally{busy=false;$('rgbSave').disabled=false}
}
loadSettings();
</script></body></html>
)rawliteral";

const char UPDATE_HTML[] PROGMEM = R"rawliteral(
<!doctype html><html lang="uk"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><meta name="theme-color" content="#0b1220"><title>Оновлення прошивки ДБЖ</title><style>
*{box-sizing:border-box}body{margin:0;min-height:100vh;display:grid;place-items:center;background:#0b1220;color:#e7edf6;font:15px/1.5 system-ui,-apple-system,"Segoe UI",sans-serif;padding:20px}.card{max-width:520px;width:100%;background:#142137;border:1px solid #2a3a50;border-radius:18px;padding:26px;box-shadow:0 18px 45px #03091455}h1{font-size:22px;margin:0 0 8px}p{color:#9aacc2;font-size:13px}.warning{padding:12px;background:#362d1c;border:1px solid #63502b;border-radius:10px;color:#f3d796}.file{display:block;width:100%;margin:20px 0;padding:12px;border:1px solid #344964;border-radius:10px;background:#0e1929;color:#dbe6f3}.btn{background:#145365;border:1px solid #237487;border-radius:10px;padding:11px 16px;color:#e4fbff;font-weight:700}.btn:disabled{opacity:.5}.bar{height:9px;background:#0b1422;border-radius:9px;overflow:hidden;margin-top:18px}.fill{height:100%;width:0;background:#53d7e8;transition:width .15s}.status{min-height:24px;margin-top:10px;color:#bdcadd;font-size:13px}a{color:#53d7e8}
:root{color-scheme:dark;--bg:#0c1116;--panel:#121a22;--line:#263442;--text:#e6eef7;--muted:#8295a9;--cyan:#38bdf8;--amber:#f59e0b}
body{display:block;padding:0;background:var(--bg);color:var(--text);font:14px/1.5 "Inter",system-ui,-apple-system,"Segoe UI",sans-serif}
.shell{max-width:900px;margin:auto;padding:22px 20px 38px}
.top{display:flex;justify-content:space-between;align-items:center;gap:18px;padding-bottom:14px;border-bottom:1px solid var(--line);margin-bottom:18px}
.brand{display:flex;align-items:center;gap:12px;min-width:0}
.mark{width:38px;height:38px;flex:0 0 38px;border:1px solid #263c50;border-radius:8px;background:#121a22;color:var(--cyan);display:grid;place-items:center}
.brand h1{font:700 16px/1.2 "Inter",system-ui,sans-serif;letter-spacing:.045em;text-transform:uppercase;margin:0}
.brand p{font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.035em;color:var(--muted);margin:5px 0 0}
.back{display:inline-flex;align-items:center;border:1px solid var(--line);border-radius:6px;padding:7px 10px;color:#b8c7d6;font:10px "JetBrains Mono",ui-monospace,monospace;text-decoration:none;white-space:nowrap}
.card{max-width:none;width:100%;background:var(--panel);border:1px solid var(--line);border-radius:8px;padding:20px;box-shadow:none}
.eyebrow{color:#91a3b5;font:10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.08em;text-transform:uppercase}
.card h2{font:600 14px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.04em;text-transform:uppercase;margin:5px 0 8px}
p{color:var(--muted);font:11px/1.55 "JetBrains Mono",ui-monospace,monospace}
.warning{padding:11px 12px;background:#282316;border:1px solid #59451e;border-radius:6px;color:#f3d796}
.file{display:block;width:100%;margin:16px 0;padding:10px;border:1px solid #2a3a4b;border-radius:6px;background:#0c1116;color:var(--text);font:11px "JetBrains Mono",ui-monospace,monospace}
.file::file-selector-button{margin-right:12px;padding:7px 10px;border:1px solid #2a3a4e;border-radius:5px;background:#16202c;color:#cbd8e6;font:10px "JetBrains Mono",ui-monospace,monospace;cursor:pointer}
.btn{border:1px solid var(--cyan);border-radius:6px;padding:9px 13px;background:#0f2a3d;color:var(--cyan);font:600 10px "JetBrains Mono",ui-monospace,monospace;letter-spacing:.04em;text-transform:uppercase;cursor:pointer}
.btn:disabled{opacity:.5;cursor:wait}
.bar{height:8px;background:#0c1116;border:1px solid #263442;border-radius:3px;overflow:hidden;margin-top:16px}
.fill{height:100%;width:0;background:var(--cyan);transition:width .15s}
.status{min-height:22px;margin-top:9px;color:#aebdcd;font:10px "JetBrains Mono",ui-monospace,monospace}
@media(max-width:620px){.shell{padding:16px 12px 28px}.top{align-items:flex-start;flex-direction:column}.card{padding:16px}}
</style></head><body><main class="shell"><header class="top"><div class="brand"><div class="mark" aria-hidden="true"><svg width="22" height="22" viewBox="0 0 24 24" fill="none"><path d="M13.2 2.8 5.8 13h5.1l-.5 8.2L18.2 11h-5.1l.1-8.2Z" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"/></svg></div><div><h1>Центр керування ДБЖ</h1><p>ОНОВЛЕННЯ ПРОШИВКИ · ESP32-C3</p></div></div><a class="back" href="/">← Панель</a></header><section class="card"><div class="eyebrow">ОНОВЛЕННЯ · OTA</div><h2>Завантаження прошивки</h2><p>Виберіть зібраний файл прошивки .bin для ESP32-C3.</p><p class="warning">Не вимикайте живлення під час оновлення. Перед записом GPIO10 встановлюється в LOW.</p><form id="uploadForm"><input class="file" type="file" id="firmwareFile" accept=".bin" required><button class="btn" id="uploadButton" type="submit">Завантажити прошивку</button></form><div class="bar"><div class="fill" id="progressFill"></div></div><div class="status" id="uploadStatus"></div></section></main><script>
const form=document.getElementById('uploadForm'),file=document.getElementById('firmwareFile'),button=document.getElementById('uploadButton'),fill=document.getElementById('progressFill'),status=document.getElementById('uploadStatus');form.addEventListener('submit',e=>{e.preventDefault();if(!file.files.length)return;const f=file.files[0];if(!f.name.toLowerCase().endsWith('.bin')){status.textContent='Оберіть файл прошивки .bin.';return}const data=new FormData();data.append('firmware',f,f.name);const xhr=new XMLHttpRequest();button.disabled=true;status.textContent='Підготовка до завантаження…';xhr.open('POST','/update');xhr.upload.onprogress=e=>{if(e.lengthComputable){const pct=Math.round(e.loaded*100/e.total);fill.style.width=pct+'%';status.textContent='Завантаження: '+pct+'%'}};xhr.onload=()=>{if(xhr.status>=200&&xhr.status<300){fill.style.width='100%';status.textContent='Прошивку встановлено. Контролер перезавантажується…';setTimeout(()=>location.href='/',5000)}else{status.textContent='Помилка оновлення (HTTP '+xhr.status+').';button.disabled=false}};xhr.onerror=()=>{status.textContent='Зв’язок втрачено під час завантаження. Перевірте контролер перед повторною спробою.';button.disabled=false};xhr.send(data)});
</script></body></html>
)rawliteral";
