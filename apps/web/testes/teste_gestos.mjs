// os gestos na página de verdade (Chrome sem janela): duplo clique, Shift, DESFAZ
import fs from 'fs';
const [porta, base] = process.argv.slice(2);
const abas = await (await fetch(`http://127.0.0.1:${porta}/json`)).json();
const ws = new WebSocket(abas.find((t) => t.type === 'page').webSocketDebuggerUrl);
let id = 0; const pend = new Map();
ws.onmessage = (m) => { const d = JSON.parse(m.data); if (pend.has(d.id)) { pend.get(d.id)(d); pend.delete(d.id); } };
await new Promise((r) => (ws.onopen = r));
const cmd = (method, params = {}) => new Promise((r) => { const i = ++id; pend.set(i, r); ws.send(JSON.stringify({ id: i, method, params })); });
const ev = async (e) => { const r = await cmd('Runtime.evaluate', { expression: e, returnByValue: true, awaitPromise: true });
  if (r.result?.exceptionDetails) console.log('EXC', r.result.exceptionDetails.exception?.description); return r.result?.result?.value; };
const dorme = (ms) => new Promise((r) => setTimeout(r, ms));
const mouse = (type, x, y, extra = {}) => cmd('Input.dispatchMouseEvent', { type, x, y, button: 'left', buttons: type === 'mouseReleased' ? 0 : 1, clickCount: 1, ...extra });
let ok = true; const confere = (c, t) => { console.log((c ? 'ok     ' : 'FALHOU ') + t); ok &&= c; };

await cmd('Page.enable');
await cmd('Emulation.setDeviceMetricsOverride', { width: 1600, height: 1000, deviceScaleFactor: 1, mobile: false });
await cmd('Page.addScriptToEvaluateOnNewDocument', { source: 'window.__captura = true;' });
await cmd('Page.navigate', { url: `${base}?lang=pt&v=${Math.random()}` });
await dorme(4000);
await ev(`document.getElementById('b-tocar').click(), 1`);
await dorme(3500);
// VARIA em zero, para ninguém mexer nos valores além do teste
const t = await ev(`(() => { const r = document.getElementById('t-varia').getBoundingClientRect(); return { x: r.left + 1, y: r.top + r.height / 2 }; })()`);
await mouse('mousePressed', t.x, t.y); await mouse('mouseReleased', t.x, t.y);
await dorme(600);
const alvo = await ev(`(() => { const R = window.__rack; if (!R) return null;
  for (const m of R.vistos) for (const w of m.w) if (w.k === 0 && w.v !== undefined && w.min === 0 && w.max === 1 && !(m.tipo === 'MATRIX')) {
    const c = R.caixa(m, w), r = R.cv.getBoundingClientRect(); const x = r.left + c.x + c.w / 2, y = r.top + c.y + c.h / 2 - R.rolagem.scrollTop;
    if (y > 160 && y < 800) return { tipo: m.tipo, l: w.l, v: w.v, def: w.def, x, y }; } return null; })()`);
if (!alvo) { console.log('sem acesso ao rack nesta página'); process.exit(2); }
console.log('alvo', alvo.tipo, alvo.l, 'padrão', alvo.def);
const valor = async () => { await dorme(250); return ev(`window.__rack.valores[${alvo.v}]`); };
const arrasta = async (dy, shift) => { const mods = shift ? { modifiers: 8 } : {};
  await mouse('mousePressed', alvo.x, alvo.y, mods);
  for (let k = 1; k <= 10; k++) await mouse('mouseMoved', alvo.x, alvo.y + dy * k / 10, mods);
  await mouse('mouseReleased', alvo.x, alvo.y + dy, mods); await dorme(700); };
const duplo = async () => { for (const c of [1, 2]) { await mouse('mousePressed', alvo.x, alvo.y, { clickCount: c }); await mouse('mouseReleased', alvo.x, alvo.y, { clickCount: c }); } await dorme(500); };
await duplo();
const v0 = await valor(); confere(Math.abs(v0 - alvo.def) < 1e-3, `duplo clique: ${v0?.toFixed(3)} = padrão`);
const sentido = alvo.def > 0.5 ? 1 : -1;
await arrasta(sentido * 44, false);
const v1 = await valor(); confere(Math.abs(Math.abs(v1 - v0) - 0.2) < 0.02, `arrasto de 44 px: ${(v1 - v0).toFixed(3)} (esperado 0,2)`);
await arrasta(sentido * 44, true);
const v2 = await valor(); confere(Math.abs(Math.abs(v2 - v1) - 0.05) < 0.01, `com Shift: ${(v2 - v1).toFixed(3)} (esperado 0,05)`);
// Shift ligado no meio do gesto: nada salta
await mouse('mousePressed', alvo.x, alvo.y);
for (let k = 1; k <= 10; k++) await mouse('mouseMoved', alvo.x, alvo.y + sentido * 2.2 * k);
const antes = await valor();
await mouse('mouseMoved', alvo.x, alvo.y + sentido * 22.5, { modifiers: 8 });
const depois = await valor(); confere(Math.abs(depois - antes) < 0.01, `Shift no meio: variou ${(depois - antes).toFixed(4)}`);
await mouse('mouseReleased', alvo.x, alvo.y + sentido * 22.5); await dorme(700);
// dois puxões rápidos não são duplo clique
const a = await valor();
for (const c of [1, 2]) { await mouse('mousePressed', alvo.x, alvo.y, { clickCount: c }); await mouse('mouseMoved', alvo.x, alvo.y - sentido * -6); await mouse('mouseReleased', alvo.x, alvo.y - sentido * -6, { clickCount: c }); }
await dorme(500);
const b = await valor(); confere(Math.abs(b - alvo.def) > 0.02, `dois puxões rápidos: ${a.toFixed(3)} → ${b.toFixed(3)}, não voltou ao padrão`);
await dorme(700);
await duplo();
const c1 = await valor(); confere(Math.abs(c1 - alvo.def) < 1e-3, `duplo clique de novo: ${c1.toFixed(3)}`);
await ev(`document.querySelector('[data-acao="desfazer"]').click(), 1`); await dorme(1200);
const d = await ev(`(() => { const m = window.__rack.mods.find((x) => x.tipo === '${alvo.tipo}'); const w = m.w.find((x) => x.l === '${alvo.l}'); return window.__rack.valores[w.v]; })()`);
confere(Math.abs(d - b) < 1e-2, `DESFAZ trouxe de volta: ${d?.toFixed(3)} (era ${b.toFixed(3)})`);
process.exit(ok ? 0 : 1);
