#!/usr/bin/env python3
"""A página de cada módulo (30/11/2026; formato aprovado pelo autor): painel,
guia, patch de exemplo que toca no navegador, dados técnicos.

    python3 gerar_modulos.py && python3 gerar_manual.py && python3 seo.py

Só gera os módulos de `manual_textos.py`. As ligações da tabela são LIDAS do
patch, para o texto e o som não divergirem."""
import html
import json
import re

import gerar_modulos as G
from manual_textos import ROTULOS, TEXTOS

AQUI = G.AQUI
LINGUAS = ("pt", "en", "fr", "es")


def arquivo(tipo, lang):
    return tipo + ("" if lang == "pt" else "-" + lang) + ".html"


def acima(s):
    return re.sub(r'(href|src)="(?!https?:|#|\.\./|/|mailto:|data:)([^"]+)"', r'\1="../\2"', s)


def ligacoes(tipo, lang, tec):
    nos, L = [], []
    for l in (AQUI / "patches" / (tipo + ".rmp")).read_text(encoding="utf-8").split("\n"):
        if l.startswith("node "):
            nos.append(l.split()[2])
        m = re.match(r"cable (\d+):(\d+) -> (\d+):(\d+) gain=(\S+)", l)
        if not m or nos[int(m[3])] == "OUT":
            continue
        s, d = tec[nos[int(m[1])]]["sai"][int(m[2])], tec[nos[int(m[3])]]["ent"][int(m[4])]
        L.append("        <tr><td><b>%s</b> %s</td><td>→</td><td><b>%s</b> %s</td><td>%s</td></tr>" % (
            nos[int(m[1])], G.e(s[0] or s[1]), nos[int(m[3])], G.e(d[0] or d[1]),
            "" if m[5] == "1" else G.e(ROTULOS[lang]["ganho"] % m[5])))
    return L


def pagina(tipo, lang, dados, tec):
    ordem = list(TEXTOS)
    i = ordem.index(tipo)
    fam, mod = next((f["familia"], m) for f in dados for m in f["modulos"] if m["tipo"] == tipo)
    r, (ouve, mexe) = ROTULOS[lang], TEXTOS[tipo][lang]
    casca = G.pagina(lang, G.IDIOMAS[lang], dados, G.wordmark())
    cabeca, resto = casca.split('<main id="conteudo">', 1)
    rodape = resto.split("</main>", 1)[1]
    cabeca = re.sub(r"<title>.*?</title>", "<title>%s — Rasgo Modular</title>" % tipo, cabeca, count=1)
    cabeca = re.sub(r'(<meta name="description" content=")[^"]*', lambda m: m[1] + html.escape(r["desc"] % tipo), cabeca, count=1)
    for c in LINGUAS:   # a troca de língua leva ao mesmo módulo
        cabeca = re.sub(r'(<nav class="lang-switch".*?)href="%s"' % re.escape(G.IDIOMAS[c]["arquivo"]),
                        lambda m: m[1] + 'href="manual/%s"' % arquivo(tipo, c), cabeca, count=1, flags=re.S)
    guia = G.html_verbete(lang, G.ler_verbete(lang, tipo))
    corte = [k for k, l in enumerate(guia) if "<h4>" in l][3]   # antes de "Experimente"
    viz = lambda t: arquivo(t, lang)
    L = ['<main id="conteudo" class="manual">', '  <nav class="vizinhos">']
    if i > 0:
        L.append('    <a href="manual/%s">← %s</a>' % (viz(ordem[i - 1]), ordem[i - 1]))
    L.append('    <a href="%s#mod-%s">%s</a>' % (G.IDIOMAS[lang]["arquivo"], tipo, r["todos"]))
    if i + 1 < len(ordem):
        L.append('    <a href="manual/%s">%s →</a>' % (viz(ordem[i + 1]), ordem[i + 1]))
    L += ["  </nav>", '  <h1 id="top">%s <small>%s</small></h1>' % (tipo, fam), '  <article class="modulo">']
    L += G.figura_painel(lang, tipo)
    L += ['  <div class="texto">'] + guia[:corte]
    L += ['    <section class="exemplo">', "      <h4>%s</h4>" % r["exemplo"], "      <p>%s</p>" % G.e(ouve),
          '      <p class="cta-tocar"><a href="play/?lang=%s&amp;patch=%s">%s</a> <a class="segundo" href="patches/%s.rmp" download>%s</a></p>'
          % (lang, tipo, r["ouvir"], tipo, r["baixar"]),
          '      <table class="ligacoes">'] + ligacoes(tipo, lang, tec) + \
         ["      </table>", "      <p>%s</p>" % G.e(mexe), '      <p class="nota">%s</p>' % G.e(r["abrir"]), "    </section>"]
    L += guia[corte:]
    L += [l.replace('<details class="tecnico">', '<details class="tecnico" open>') for l in G.html_tecnico(lang, tipo, fam, mod["tec"])]
    L += ["  </div>", "  </article>", "</main>"]
    return acima(cabeca + "\n".join(L) + rodape)


def main():
    dados = json.loads((AQUI / "modulos.json").read_text(encoding="utf-8"))
    tec = {m["tipo"]: m["tec"] for f in dados for m in f["modulos"]}
    (AQUI / "manual").mkdir(exist_ok=True)
    for t in TEXTOS:
        for lang in LINGUAS:
            (AQUI / "manual" / arquivo(t, lang)).write_text(pagina(t, lang, dados, tec), encoding="utf-8")
    print("manual: %d módulos em %d línguas" % (len(TEXTOS), len(LINGUAS)))


if __name__ == "__main__":
    main()
