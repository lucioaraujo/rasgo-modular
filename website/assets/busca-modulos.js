// Busca de módulos da página Módulos (6/12/2026, autor: "falta no site um
// campo de busca de módulo"). Filtra os cartões enquanto se digita, pelo nome
// e pelo que o módulo faz (o `data-busca` que gerar_modulos.py escreve, já
// minúsculo e sem acento). Enter com um só resultado abre a página dele.
// `modulos.html?q=string` abre já filtrado. Sem script, a lista fica inteira.
(function () {
  var caixa = document.querySelector(".busca-modulos");
  if (!caixa) return;
  var campo = caixa.querySelector("input");
  var status = caixa.querySelector(".busca-status");
  var cartoes = Array.prototype.slice.call(document.querySelectorAll("article.modulo[data-busca]"));
  var secoes = Array.prototype.slice.call(document.querySelectorAll("section[id^='fam-']"));
  var total = cartoes.length;
  caixa.hidden = false;

  function norm(s) {
    s = String(s || "").toLowerCase();
    if (s.normalize) s = s.normalize("NFD").replace(/[̀-ͯ]/g, "");
    return s.replace(/\s+/g, " ").trim();
  }

  function visiveis() {
    return cartoes.filter(function (c) { return !c.hidden; });
  }

  function filtrar() {
    var q = norm(campo.value).replace(/[^a-z0-9 -]+/g, " ").trim();
    var palavras = q ? q.split(" ") : [];
    cartoes.forEach(function (c) {
      var nome = norm(c.id.replace(/^mod-/, ""));
      // pelo começo das palavras: "eco" acha "ecos", não "começo"
      var texto = " " + c.getAttribute("data-busca").replace(/[^a-z0-9]+/g, " ");
      c.hidden = palavras.length > 0 && !palavras.every(function (p) {
        return nome.indexOf(p) === 0 || texto.indexOf(" " + p) >= 0;
      });
    });
    secoes.forEach(function (s) {
      s.hidden = !s.querySelector("article.modulo:not([hidden])");
    });
    var n = visiveis().length;
    if (!palavras.length) status.textContent = "";
    else if (!n) status.textContent = caixa.getAttribute("data-nada");
    else status.textContent = caixa.getAttribute("data-n").replace("%d", n).replace("%d", total);
  }

  function abrir() {
    var v = visiveis();
    if (v.length !== 1 || !norm(campo.value)) return false;
    var alvo = v[0].getAttribute("data-manual");
    if (alvo) location.href = alvo;
    else v[0].scrollIntoView({ block: "start" });
    return true;
  }

  campo.addEventListener("input", filtrar);
  campo.addEventListener("keydown", function (ev) {
    if (ev.key === "Enter" && abrir()) ev.preventDefault();
    if (ev.key === "Escape") { campo.value = ""; filtrar(); }
  });

  var m = /[?&]q=([^&#]*)/.exec(location.search);
  if (m) {
    try { campo.value = decodeURIComponent(m[1].replace(/\+/g, " ")); } catch (e) { campo.value = m[1]; }
    filtrar();
  }
})();

// As famílias (6/12/2026, autor: "no botão das famílias de módulos poderiam
// abrir a lista dos módulos da família"): o botão abre e fecha a lista curta
// dos nomes; abrir uma fecha a outra; escolher um nome fecha a lista.
(function () {
  // a barra do guia gruda logo abaixo do cabeçalho, que também é fixo
  var menu = document.querySelector(".guia-menu");
  var cab = document.querySelector(".site-header");
  function encaixa() {
    if (menu && cab) menu.style.top = Math.round(cab.getBoundingClientRect().bottom) + "px";
  }
  if (menu && cab) { encaixa(); addEventListener("resize", encaixa); }
  var botoes = Array.prototype.slice.call(document.querySelectorAll(".familias a[data-fam]"));
  botoes.forEach(function (b) {
    var lista = document.getElementById("lista-" + b.getAttribute("data-fam"));
    if (!lista) return;
    b.setAttribute("aria-expanded", "false");
    b.addEventListener("click", function (ev) {
      ev.preventDefault();
      var abrir = lista.hidden;
      botoes.forEach(function (o) {
        var l = document.getElementById("lista-" + o.getAttribute("data-fam"));
        if (l) l.hidden = true;
        o.setAttribute("aria-expanded", "false");
      });
      lista.hidden = !abrir;
      b.setAttribute("aria-expanded", abrir ? "true" : "false");
    });
    lista.addEventListener("click", function (ev) {
      var link = ev.target.closest("a");
      if (!link) return;
      lista.hidden = true;
      b.setAttribute("aria-expanded", "false");
      var h = link.getAttribute("href");
      if (h.charAt(0) === "#") {   // o cartão nesta página: rola até ele
        var alvo = document.getElementById(h.slice(1));
        if (alvo) {
          ev.preventDefault();
          history.replaceState(null, "", h);
          // para logo abaixo da barra do guia, que está por cima da página
          var ir = function () {
            var acima = menu && getComputedStyle(menu).position === "sticky"
              ? menu.getBoundingClientRect().bottom + 16 : 16;
            window.scrollTo({ top: scrollY + alvo.getBoundingClientRect().top - acima, behavior: "instant" });
          };
          ir();
          setTimeout(ir, 400);   // de novo, se algo acima ainda mudou de altura
        }
      }
    });
  });
})();
