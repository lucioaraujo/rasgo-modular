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
    var q = norm(campo.value);
    // o nome inteiro sem hífen nem espaço ("cut-up", "signal in", "vca 4")
    var junto = q.replace(/[^a-z0-9]+/g, "");
    var palavras = q.replace(/[^a-z0-9]+/g, " ").trim();
    palavras = palavras ? palavras.split(" ") : [];
    cartoes.forEach(function (c) {
      var nome = norm(c.id.replace(/^mod-/, "")).replace(/[^a-z0-9]+/g, "");
      // pelo começo das palavras: "eco" acha "ecos", não "começo"
      var bruto = c.getAttribute("data-busca");
      var texto = " " + bruto.replace(/[^a-z0-9]+/g, " ");
      var compacto = " " + bruto.replace(/[^a-z0-9 ]+/g, "");
      c.hidden = palavras.length > 0 && !(nome.indexOf(junto) === 0
        || compacto.indexOf(" " + junto) >= 0
        || palavras.every(function (p) { return texto.indexOf(" " + p) >= 0; }));
    });
    secoes.forEach(function (s) {
      s.hidden = !s.querySelector("article.modulo:not([hidden])");
    });
    var n = visiveis().length;
    // (6/12/2026, autor: "a busca não está funcionando") com a página já
    // rolada, os cartões filtrados ficavam acima da tela e parecia que nada
    // acontecia: leva o primeiro resultado para logo abaixo da barra
    // depois do novo layout (a âncora de rolagem do navegador mexe nele)
    if (palavras.length && n) requestAnimationFrame(function () { mostrarPrimeiro(); setTimeout(mostrarPrimeiro, 120); });
    if (!palavras.length) status.textContent = "";
    else if (!n) status.textContent = caixa.getAttribute("data-nada");
    else status.textContent = caixa.getAttribute("data-n").replace("%d", n).replace("%d", total);
  }

  function mostrarPrimeiro() {
    if (!norm(campo.value)) return;   // a busca foi limpa nesse meio-tempo
    var menu = document.querySelector(".guia-menu");
    var sec = secoes.filter(function (x) { return !x.hidden; })[0];
    if (!menu || !sec) return;
    var fixo = getComputedStyle(menu).position === "sticky";
    var acima = fixo ? menu.getBoundingClientRect().bottom + 8 : 8;
    var topo = sec.getBoundingClientRect().top;
    if (!fixo) {
      // no celular a barra não acompanha: a caixa de busca sobe para o alto
      // da tela (continua à vista enquanto se digita) e os resultados vêm
      // logo abaixo dela; só rola se o resultado está fora da tela
      if (topo > 0 && topo < innerHeight - 80) return;
      var cx = campo.getBoundingClientRect().top - 8;
      window.scrollTo({ top: scrollY + cx, behavior: "instant" });
      return;
    }
    if (Math.abs(topo - acima) < 4) return;
    window.scrollTo({ top: scrollY + topo - acima, behavior: "instant" });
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
