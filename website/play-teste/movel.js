// CELULAR E TABLET (prova, 29/11/2026). Só é importado em tela de toque e
// pequena; troca métodos DESTA instância do rack. No computador, nada corre.
const MM = 128.5, HP = 5.08;
export default function movel(rack) {
  const html = document.documentElement, $ = (s) => document.querySelector(s), cv = rack.cv, rol = rack.rolagem;
  html.classList.add('movel');
  const css = document.createElement('style');
  css.textContent = `
  .movel, .movel body { overscroll-behavior: none; }
  .movel header { flex-wrap: nowrap; padding: 6px 8px; gap: 8px; font-size: 14px; }
  .movel header > .marca, .movel header > .regua, .movel header > .quebra, .movel header > .grupo { display: none; }
  .movel header > .grupo.g1, .movel header > .grupo.g2 { display: flex; gap: 8px; }
  .movel header:not(.aberto) #seed, .movel header:not(.aberto) [data-acao=repor], .movel header:not(.aberto) .g2 button { display: none; }
  .movel header.aberto { flex-wrap: wrap; max-height: 80vh; overflow: auto; } .movel header.aberto > .grupo { display: flex; flex-wrap: wrap; gap: 8px; margin: 0; }
  .movel header button { height: 40px; padding: 0 12px; } .movel #seed { height: 38px; }
  .movel header .trilho { width: 84px; height: 30px; touch-action: none; } .movel header .trilho .meio { left: 42px; }
  .movel #m-lista, .movel #m-menu { font-size: 20px; width: 44px; padding: 0; flex: none; } .movel #m-menu { margin-left: auto; }
  .movel #paleta { position: fixed; z-index: 20; left: 0; top: 0; bottom: 0; width: min(78vw, 300px); transform: translateX(-102%); transition: transform .18s; }
  .movel.gaveta #paleta { transform: none; box-shadow: 0 0 0 100vmax rgba(0,0,0,.55); }
  .movel #paleta li { height: 34px; line-height: 34px; font-size: 16px; } .movel #learn { height: 200px; }
  .movel #credito { display: none; } .movel #rack { touch-action: none; }
  #m-barra { display: none; } .movel.um #m-barra, .movel.geral #m-barra, .movel #m-barra.jack { display: flex; }
  #m-barra { flex: none; align-items: center; gap: 8px; padding: 6px 8px; background: #0e1015; border-top: 1px solid #485060; font-size: 15px; }
  #m-barra button { height: 44px; min-width: 44px; background: none; border: 1px solid #485060; color: #bec8d8; font: inherit; } #m-barra span { flex: 1; text-align: center; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }`;
  document.head.append(css);
  const gr = document.querySelectorAll('header > .grupo'); gr[0].classList.add('g1'); gr[1].classList.add('g2');
  const bt = (id, t, rot) => { const b = document.createElement('button'); b.id = id; b.textContent = t; b.setAttribute('aria-label', rot); return b; };
  const lista = bt('m-lista', '☰', 'Lista de módulos'), menu = bt('m-menu', '⋯', 'Menu');
  $('header').prepend(lista); $('header').append(menu);
  lista.onclick = () => html.classList.toggle('gaveta'); menu.onclick = () => $('header').classList.toggle('aberto');
  addEventListener('pointerdown', (e) => { if (html.classList.contains('gaveta') && !e.target.closest('#paleta, #m-lista')) { e.preventDefault(); e.stopPropagation(); html.classList.remove('gaveta'); } }, true);
  const barra = document.createElement('div'); barra.id = 'm-barra'; document.body.append(barra);

  let modo = 'geral', atual = -1, pend = null, z = 1;   // z: ampliação do módulo aberto (as letras crescem junto)
  const ponto0 = rack.ponto.bind(rack); rack.ponto = (e) => { const p = ponto0(e); return z === 1 ? p : { x: p.x / z, y: p.y / z }; };
  const telefone = () => innerWidth < 600;
  const visiveis = () => (rack.soSaida ? rack.mods.filter((m) => m.chega || rack.pendentes.has(m.id)) : rack.mods);
  const layout0 = rack.layout.bind(rack);
  const jacks = () => { rack.jacks = new Map();
    for (const m of rack.vistos) for (const w of m.w) if (w.k === 3 && w.p !== undefined)
      rack.jacks.set(`${m.id}:${w.p}:${w.out}`, { x: m.bx + rack.mmpx(w.x), y: m.by + rack.mmpx(w.y), pk: w.pk, no: m.id, p: w.p, out: w.out, l: w.l }); };
  rack.layout = () => {
    html.classList.toggle('um', telefone() && modo === 'um'); html.classList.toggle('geral', telefone() && modo === 'geral');
    z = 1;
    if (!telefone()) { layout0(); return pinta(); }
    const L = visiveis(); rack.dpr = Math.min(devicePixelRatio || 1, 2);
    const vw = rol.clientWidth, vh = rol.clientHeight;
    const poe = (m, x, y) => { const w = rack.mmpx(m.hp * HP), k = `${w}x${rack.modH}@${rack.escala}/${rack.dpr}`; if (m.chaveCromo !== k) { m.cromo = null; m.chaveCromo = k; } m.bx = x; m.by = y; m.bw = w; m.bh = rack.modH; return w; };
    if (modo === 'um' && L.length) {
      let i = L.findIndex((m) => m.id === atual); if (i < 0) { i = 0; atual = L[0].id; }
      const m = L[i]; const cheia = Math.min((vw - 12) / (m.hp * HP), (vh - 8) / MM); z = Math.max(1, cheia / 2.3); rack.escala = cheia / z; rack.dpr *= z; rack.modH = rack.mmpx(MM); rack.vistos = [m];
      const w = poe(m, 0, 0); m.bx = Math.round((vw / z - w) / 2); m.by = Math.round((vh / z - rack.modH) / 2); rack.alturaConteudo = vh; rol.scrollTop = 0;
    } else {
      rack.escala = 1.25; rack.modH = rack.mmpx(MM); rack.vistos = L; let x = 6, y = 4;
      for (const m of L) { const w = rack.mmpx(m.hp * HP); if (x + w > vw - 4 && x > 6) { x = 6; y += rack.modH + 8; } poe(m, x, y); x += w + 6; }
      rack.alturaConteudo = y + rack.modH + 8;
    }
    rol.querySelector('.espaco').style.height = rack.alturaConteudo + 'px';
    cv.width = Math.round(vw * rack.dpr / z); cv.height = Math.round(vh * rack.dpr / z); cv.style.width = vw + 'px'; cv.style.height = vh + 'px';
    rack.layoutN = (rack.layoutN || 0) + 1; rack.porId = new Map(rack.mods.map((m) => [m.id, m])); jacks(); pinta(); rack.redesenhar();
  };
  const vai = (d) => { const L = visiveis(), i = L.findIndex((m) => m.id === atual); atual = L[(i + d + L.length) % L.length].id; modo = 'um'; rack.layout(); };
  const nomeJack = (j) => { const m = rack.porId.get(j.no); return m.tipo + ' ' + (m.w.find((w) => w.k === 3 && w.p === j.p && !!w.out === !!j.out)?.l ?? ''); };
  const temCabo = (j) => { const c = rack.cabos; for (let i = 0; c && i + 13 < c.length; i += 14) if (j.out ? c[i] === j.no && c[i + 1] === j.p : c[i + 2] === j.no && c[i + 3] === j.p) return true; return false; };
  function pinta() {
    barra.replaceChildren(); barra.classList.toggle('jack', !!pend);
    const b = (t, f, rot) => { const x = bt('', t, rot || t); x.onclick = f; barra.append(x); }, s = (t) => { const x = document.createElement('span'); x.textContent = t; barra.append(x); };
    const L = visiveis(), i = L.findIndex((m) => m.id === atual);
    if (pend) {
      if (telefone() && modo === 'um') b('‹', () => vai(-1), 'Anterior');
      s(`${nomeJack(pend)} → ${pend.out ? 'entrada?' : 'saída?'}`);
      if (temCabo(pend)) b('tirar', () => { const j = pend; pend = null; rack.enviar({ tipo: 'foto' }); rack.enviar(j.out ? { tipo: 'cortarSaida', o: j.no, po: j.p } : { tipo: 'cortarEntrada', d: j.no, pd: j.p }); pinta(); }, 'Tirar o cabo');
      b('×', () => { pend = null; pinta(); }, 'Cancelar'); if (telefone() && modo === 'um') b('›', () => vai(1), 'Próximo');
    } else if (modo === 'um') { b('‹', () => vai(-1), 'Anterior'); s(`${L[i]?.tipo ?? ''}  ${i + 1}/${L.length}`); b('▦', () => { modo = 'geral'; rack.layout(); const m = rack.porId.get(atual); if (m) rol.scrollTop = m.by - 40; }, 'Vista geral'); b('›', () => vai(1), 'Próximo'); }
    else s('toque num módulo para abrir');
  }
  // o dedo: alvo maior
  rack.jackEm = (p) => { let mj = null, md = 24 / z; for (const j of rack.jacks.values()) { const d = Math.hypot(p.x - j.x, p.y - j.y); if (d < md) { md = d; mj = j; } } return mj; };
  const baixa0 = rack.baixa.bind(rack), move0 = rack.move.bind(rack), sobe0 = rack.sobe.bind(rack);
  let g = null;
  rack.baixa = (e) => {
    if (e.pointerType === 'mouse') return baixa0(e);
    if (!e.isPrimary) return;
    const p = rack.ponto(e), m = rack.moduloEm(p); g = { x: e.clientX, y: e.clientY, topo: rol.scrollTop, moveu: false, p, m };
    cv.setPointerCapture(e.pointerId);
    if (telefone() && modo === 'geral') return;
    const w = m && (rack.controleEm(m, p) || rack.controlePerto(m, p, 2)), j = m && rack.jackEm(p), cel = m && rack.celulaEm?.(m, p);
    if (w || cel) { g.controle = true; return baixa0(e); }
    g.jack = j;
  };
  rack.move = (e) => {
    if (e.pointerType === 'mouse') return move0(e);
    if (!g) return; if (g.controle) return move0(e);
    if (Math.hypot(e.clientX - g.x, e.clientY - g.y) > 8) g.moveu = true;
    if (g.moveu && !(telefone() && modo === 'um')) rol.scrollTop = g.topo - (e.clientY - g.y);
  };
  rack.sobe = (e) => {
    if (e.pointerType === 'mouse') return sobe0(e);
    const x = g; g = null; if (!x) return; if (x.controle) return sobe0(e);
    const dx = e.clientX - x.x, dy = e.clientY - x.y;
    if (telefone() && modo === 'um' && Math.abs(dx) > 50 && Math.abs(dx) > 1.5 * Math.abs(dy)) return vai(dx < 0 ? 1 : -1);
    if (x.moveu) return;
    if (telefone() && modo === 'geral') { if (x.m) { atual = x.m.id; modo = 'um'; rack.layout(); } return; }
    if (x.jack) {
      const j = x.jack;
      if (pend && !!pend.out !== !!j.out) { const [o, d] = pend.out ? [pend, j] : [j, pend]; rack.enviar({ tipo: 'ligar', o: o.no, po: o.p, d: d.no, pd: d.p }); pend = null; }
      else pend = pend && pend.no === j.no && pend.p === j.p && !!pend.out === !!j.out ? null : { ...j };
      return pinta();
    }
    if (x.m?.tipo === 'QUANTIZER' || x.m?.tipo === 'SCOPE') { baixa0(e); rack.gesto = null; }
  };
  const cancela0 = rack.cancela.bind(rack); rack.cancela = () => { g = null; cancela0(); };
  const carregar0 = rack.carregar.bind(rack); rack.carregar = (...a) => { carregar0(...a); if (!visiveis().some((m) => m.id === atual)) { modo = 'geral'; } rack.layout(); };
  window.__movel = { estado: () => ({ modo, atual: rack.porId?.get(atual)?.tipo, pend: pend && nomeJack(pend), z, n: visiveis().length, escala: rack.escala }), rack };
  rack.layout();
}
