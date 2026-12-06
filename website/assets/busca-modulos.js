// Busca de módulos da página Módulos (6/12/2026, autor: "falta no site um
// campo de busca de módulo"). Filtra os cartões enquanto se digita, pelo nome
// e pelo que o módulo faz (o `data-busca` que gerar_modulos.py escreve, já
// minúsculo e sem acento). Os resultados aparecem em ordem numa linha abaixo
// da caixa, com o nome digitado primeiro; Enter abre o primeiro.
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

  // a linha de resultados, em ordem, logo abaixo da caixa (6/12/2026,
  // autor: "deveria aparecer como primeira opção o que eu digitei")
  var sugestoes = document.createElement("div");
  sugestoes.className = "busca-sugestoes";
  sugestoes.hidden = true;
  caixa.parentNode.insertBefore(sugestoes, caixa.nextSibling);
  var ordem = [];

  function nomeDe(c) { return c.id.replace(/^mod-/, ""); }

  function filtrar() {
    var q = norm(campo.value);
    // o nome inteiro sem hífen nem espaço ("cut-up", "signal in", "vca 4")
    var junto = q.replace(/[^a-z0-9]+/g, "");
    var palavras = q.replace(/[^a-z0-9]+/g, " ").trim();
    palavras = palavras ? palavras.split(" ") : [];
    var exato = [], prefixo = [], citam = [];
    cartoes.forEach(function (c) {
      if (!palavras.length) { c.hidden = false; return; }
      var nomes = c.getAttribute("data-nomes").split(" ");
      // pelo começo das palavras: "eco" acha "ecos", não "começo"
      var bruto = c.getAttribute("data-busca");
      var texto = " " + bruto.replace(/[^a-z0-9]+/g, " ");
      var compacto = " " + bruto.replace(/[^a-z0-9 ]+/g, "");
      if (nomes.indexOf(junto) >= 0) exato.push(c);
      else if (nomes.some(function (n) { return n.indexOf(junto) === 0; })) prefixo.push(c);
      else if (compacto.indexOf(" " + junto) >= 0
               || palavras.every(function (p) { return texto.indexOf(" " + p) >= 0; })) {
        // onde a palavra aparece primeiro: "O FILTER é um filtro…" vem antes
        // de quem só a cita no fim do texto
        c._pos = Math.min.apply(null, palavras.map(function (p) {
          var k = texto.indexOf(" " + p); return k < 0 ? 1e9 : k;
        }));
        citam.push(c);
      }
      else { c.hidden = true; return; }
      c.hidden = false;
    });
    // o nome digitado primeiro; depois os nomes que começam assim (os mais
    // curtos antes); por fim os que só citam a palavra, quem a diz mais cedo
    // no texto antes
    prefixo.sort(function (a, b) { return nomeDe(a).length - nomeDe(b).length; });
    citam.sort(function (a, b) { return a._pos - b._pos; });
    ordem = palavras.length ? exato.concat(prefixo, citam) : [];
    secoes.forEach(function (s) {
      s.hidden = !s.querySelector("article.modulo:not([hidden])");
    });
    desenharSugestoes();
    var n = ordem.length;
    // com a página já rolada, os cartões filtrados ficavam acima da tela e
    // parecia que nada acontecia ("a busca não está funcionando"): leva o
    // primeiro resultado para a vista, depois do novo layout
    if (n) requestAnimationFrame(function () { mostrarPrimeiro(); setTimeout(mostrarPrimeiro, 120); });
    if (!palavras.length) status.textContent = "";
    else if (!n) status.textContent = caixa.getAttribute("data-nada");
    else status.textContent = caixa.getAttribute("data-n").replace("%d", n).replace("%d", total);
  }

  function destino(c) {
    return c.getAttribute("data-manual") || "#" + c.id;
  }

  function desenharSugestoes() {
    sugestoes.textContent = "";
    sugestoes.hidden = !ordem.length;
    ordem.slice(0, 14).forEach(function (c, i) {
      var a = document.createElement("a");
      a.href = destino(c);
      a.textContent = nomeDe(c);
      if (i === 0) a.className = "primeiro";
      sugestoes.appendChild(a);
    });
    if (ordem.length > 14) {
      var mais = document.createElement("span");
      mais.textContent = "+" + (ordem.length - 14);
      sugestoes.appendChild(mais);
    }
  }

  // leva um cartão para logo abaixo da barra (no computador, onde ela
  // acompanha a rolagem) ou, no celular, a caixa de busca para o alto
  function irAte(card, forcar) {
    var menu = document.querySelector(".guia-menu");
    if (!menu || !card) return;
    var fixo = getComputedStyle(menu).position === "sticky";
    var topo = card.getBoundingClientRect().top;
    if (!fixo) {
      if (!forcar && topo > 0 && topo < innerHeight - 80) return;
      var alvo = forcar ? topo - 8 : campo.getBoundingClientRect().top - 8;
      window.scrollTo({ top: scrollY + alvo, behavior: "instant" });
      return;
    }
    var acima = menu.getBoundingClientRect().bottom + 12;
    if (Math.abs(topo - acima) < 4) return;
    window.scrollTo({ top: scrollY + topo - acima, behavior: "instant" });
  }

  function mostrarPrimeiro() {
    if (!norm(campo.value) || !ordem.length) return;   // limpa nesse meio-tempo
    irAte(ordem[0], false);
  }

  function abrir() {
    if (!ordem.length || !norm(campo.value)) return false;
    var c = ordem[0];
    if (c.getAttribute("data-manual")) location.href = c.getAttribute("data-manual");
    else irAte(c, true);
    return true;
  }

  sugestoes.addEventListener("click", function (ev) {
    var a = ev.target.closest("a");
    if (!a || a.getAttribute("href").charAt(0) !== "#") return;
    var c = document.getElementById(a.getAttribute("href").slice(1));
    if (!c) return;
    ev.preventDefault();
    history.replaceState(null, "", a.getAttribute("href"));
    irAte(c, true);
    setTimeout(function () { irAte(c, true); }, 400);
  });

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
