#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Gera as páginas de guia dos módulos, uma por idioma.

POR QUE É GERADO, e não escrito à mão: os verbetes de módulo já existem
no catálogo do instrumento (`apps/panel/LearnCatalog.hpp`), traduzidos nos
quatro idiomas e cobertos por teste. Escrever uma segunda cópia no site
criaria duas versões do mesmo texto, que divergem na primeira correção — e
a que o público lê seria a que ninguém testa.

    ../build/rasgo_modular_learn_coverage --despejar-modulos > modulos.json
    python3 gerar_modulos.py

A moldura (fonte, faixa RASGO, cabeçalho, troca de idioma, contato) segue o
padrão dos outros sites da família — Antitotem e o portal RASGO —, e o
wordmark é LIDO de `index.html` em vez de copiado para cá, pelo mesmo
motivo do parágrafo acima.
"""
import html
import json
import pathlib
import re
import sys
import unicodedata

AQUI = pathlib.Path(__file__).parent

from manual_textos import ROTULOS as ROTULOS_MANUAL, TEXTOS as MANUAL  # noqa: E402

# --- textos de moldura, por idioma ------------------------------------
# Os que já existiam nas páginas principais foram copiados de lá para
# manter uma voz só no site.
IDIOMAS = {
    "pt": {
        "arquivo": "modulos.html",
        "lang": "pt-BR",
        "faixa": "RASGO — família de instrumentos e pesquisa sonora",
        "pular": "Pular para o conteúdo",
        "idioma_label": "Idioma",
        "secoes_label": "Seções",
        "nav_conceito": "Conceito",
        "nav_modulos": "Módulos",
        "titulo": "Rasgo Modular — guia dos módulos",
        "descricao": "Os {total} módulos do Rasgo Modular explicados para quem está "
                     "começando: o que cada um faz com o som, o que muda em cada "
                     "controle e um exercício para fazer no app.",
        "pill": "{total} módulos · {familias} famílias",
        "h1": "Guia dos módulos",
        "lead": "Os {total} módulos do Rasgo Modular, família por família. Cada verbete "
                "conta o que o módulo faz com o som, como ele se relaciona com os "
                "vizinhos, o que muda em cada controle, e termina com alguns passos "
                "para você experimentar no app. Os exercícios partem de um patch em "
                "que o MIXER já está ligado ao MASTER, como em toda semente. Dentro "
                "do instrumento, a caixa LEARN mostra um resumo de cada módulo e de "
                "cada controle quando você passa o mouse sobre eles.",
        "indice": "Famílias",
        "busca_rotulo": "Buscar módulo", "busca_dica": "nome ou função: eco, filtro, relógio…", "busca_n": "%d de %d módulos", "busca_nada": "Nenhum módulo com essa palavra.",
        "n_modulos": "%d módulos",
        "rodape_1": "<strong>Rasgo Modular</strong> — Lúcio de Araújo, 2026. "
                    "Código sob GNU AGPL-3.0-or-later. Os módulos de DSP também sob GPL-3.0-or-later.",
        "rodape_2": "Os nomes de controles e portas citados aqui são conferidos contra "
                    "o código do instrumento.",
        "contato_h": "Contato",
        "contato_p": "Lúcio Araújo — autoria e desenvolvimento. Defeitos, "
                     "licença, crédito:",
        "dlg_fechar": "Fechar janela de contato",
        "dlg_titulo": "CONTATO",
        "dlg_copie": "Copie o endereço de e-mail:",
        "dlg_botao": "Copiar e-mail",
        "dlg_copiado": "E-mail copiado.",
        "dlg_fallback": "Selecione e copie o endereço acima.",
    },
    "en": {
        "arquivo": "modulos-en.html",
        "lang": "en",
        "faixa": "RASGO — family of instruments and sound research",
        "pular": "Skip to content",
        "idioma_label": "Language",
        "secoes_label": "Sections",
        "nav_conceito": "Concept",
        "nav_modulos": "Modules",
        "titulo": "Rasgo Modular — module guide",
        "descricao": "The {total} modules of Rasgo Modular explained for beginners: what each "
                     "one does to the sound, what every control changes, and an exercise "
                     "to try in the app.",
        "pill": "{total} modules · {familias} families",
        "h1": "Module guide",
        "lead": "The {total} modules of Rasgo Modular, family by family. Each entry "
                "tells you what the module does to the sound, how it relates to its "
                "neighbours, what each control changes, and ends with a few steps "
                "to try in the app. The exercises start from a patch where MIXER is "
                "already connected to MASTER, as in every seed. Inside the "
                "instrument, the LEARN box shows a summary of each module and each "
                "control when you hover over them.",
        "indice": "Families",
        "busca_rotulo": "Find a module", "busca_dica": "name or job: echo, filter, clock…", "busca_n": "%d of %d modules", "busca_nada": "No module with that word.",
        "n_modulos": "%d modules",
        "rodape_1": "<strong>Rasgo Modular</strong> — Lúcio de Araújo, 2026. "
                    "Code under GNU AGPL-3.0-or-later. The DSP modules also under GPL-3.0-or-later.",
        "rodape_2": "The control and port names quoted here are checked against the "
                    "instrument's code.",
        "contato_h": "Contact",
        "contato_p": "Lúcio Araújo — authorship and development. Bugs, "
                     "licence, credit:",
        "dlg_fechar": "Close contact window",
        "dlg_titulo": "CONTACT",
        "dlg_copie": "Copy the email address:",
        "dlg_botao": "Copy email",
        "dlg_copiado": "Email copied.",
        "dlg_fallback": "Select and copy the address above.",
    },
    "fr": {
        "arquivo": "modulos-fr.html",
        "lang": "fr",
        "faixa": "RASGO — famille d'instruments et de recherche sonore",
        "pular": "Aller au contenu",
        "idioma_label": "Langue",
        "secoes_label": "Sections",
        "nav_conceito": "Concept",
        "nav_modulos": "Modules",
        "titulo": "Rasgo Modular — guide des modules",
        "descricao": "Les {total} modules du Rasgo Modular expliqués pour qui débute : ce que "
                     "chacun fait au son, ce que change chaque réglage, et un exercice à "
                     "faire dans l’application.",
        "pill": "{total} modules · {familias} familles",
        "h1": "Guide des modules",
        "lead": "Les {total} modules du Rasgo Modular, famille par famille. Chaque "
                "notice raconte ce que le module fait au son, comment il se situe "
                "parmi ses voisins, ce que change chaque réglage, et se termine par "
                "quelques étapes à essayer dans l’application. Les exercices "
                "partent d’un patch où le MIXER est déjà relié au MASTER, comme "
                "dans toutes les graines. Dans l’instrument, la boîte LEARN affiche "
                "un résumé de chaque module et de chaque réglage quand vous les "
                "survolez avec la souris.",
        "indice": "Familles",
        "busca_rotulo": "Chercher un module", "busca_dica": "nom ou fonction : écho, filtre, horloge…", "busca_n": "%d modules sur %d", "busca_nada": "Aucun module avec ce mot.",
        "n_modulos": "%d modules",
        "rodape_1": "<strong>Rasgo Modular</strong> — Lúcio de Araújo, 2026. "
                    "Code sous GNU AGPL-3.0-or-later. Les modules DSP aussi sous GPL-3.0-or-later.",
        "rodape_2": "Les noms de réglages et de prises cités ici sont vérifiés d’après "
                    "le code de l’instrument.",
        "contato_h": "Contact",
        "contato_p": "Lúcio Araújo — écriture et développement. Défauts, "
                     "licence, crédit :",
        "dlg_fechar": "Fermer la fenêtre de contact",
        "dlg_titulo": "CONTACT",
        "dlg_copie": "Copiez l’adresse e-mail :",
        "dlg_botao": "Copier l’e-mail",
        "dlg_copiado": "E-mail copié.",
        "dlg_fallback": "Sélectionnez et copiez l’adresse ci-dessus.",
    },
    "es": {
        "arquivo": "modulos-es.html",
        "lang": "es",
        "faixa": "RASGO — familia de instrumentos e investigación sonora",
        "pular": "Saltar al contenido",
        "idioma_label": "Idioma",
        "secoes_label": "Secciones",
        "nav_conceito": "Concepto",
        "nav_modulos": "Módulos",
        "titulo": "Rasgo Modular — guía de los módulos",
        "descricao": "Los {total} módulos del Rasgo Modular explicados para quien empieza: "
                     "qué hace cada uno con el sonido, qué cambia cada control y un "
                     "ejercicio para hacer en la aplicación.",
        "pill": "{total} módulos · {familias} familias",
        "h1": "Guía de los módulos",
        "lead": "Los {total} módulos del Rasgo Modular, familia por familia. Cada "
                "entrada cuenta qué hace el módulo con el sonido, cómo se relaciona "
                "con sus vecinos, qué cambia cada control, y termina con unos pasos "
                "para probar en la aplicación. Los ejercicios parten de un patch en "
                "el que el MIXER ya está conectado al MASTER, como en todas las "
                "semillas. Dentro del instrumento, la caja LEARN muestra un resumen "
                "de cada módulo y de cada control al pasar el ratón sobre ellos.",
        "indice": "Familias",
        "busca_rotulo": "Buscar módulo", "busca_dica": "nombre o función: eco, filtro, reloj…", "busca_n": "%d de %d módulos", "busca_nada": "Ningún módulo con esa palabra.",
        "n_modulos": "%d módulos",
        "rodape_1": "<strong>Rasgo Modular</strong> — Lúcio de Araújo, 2026. "
                    "Código bajo GNU AGPL-3.0-or-later. Los módulos de DSP también bajo GPL-3.0-or-later.",
        "rodape_2": "Los nombres de controles y conexiones citados aquí se verifican "
                    "contra el código del instrumento.",
        "contato_h": "Contacto",
        "contato_p": "Lúcio Araújo — autoría y desarrollo. Defectos, "
                     "licencia, crédito:",
        "dlg_fechar": "Cerrar ventana de contacto",
        "dlg_titulo": "CONTACTO",
        "dlg_copie": "Copie la dirección de correo:",
        "dlg_botao": "Copiar correo",
        "dlg_copiado": "Correo copiado.",
        "dlg_fallback": "Seleccione y copie la dirección de arriba.",
    },
}

# Rótulos dos três níveis, com as MESMAS palavras que o tutorial do
# instrumento usa ("rápido, como funciona, e um experimento") — quem leu o
# tutorial reconhece a estrutura na página.
NIVEIS = {
    "pt": ("Rápido", "Como funciona", "Experimente"),
    "en": ("Quick", "How it works", "Try this"),
    "fr": ("Rapide", "Comment ça marche", "À essayer"),
    "es": ("Rápido", "Cómo funciona", "Pruebe esto"),
}

# Títulos das quatro partes de um verbete do guia didático (ver
# `ESTILO.md`). No arquivo de cada verbete os títulos são sempre em
# português — são chaves —, e a página recebe o título do idioma.
PARTES = ("O que é", "Como pensar nele", "Controles", "Experimente")
TITULOS_PARTES = {
    "pt": ("O que é", "Como pensar nele", "Controles", "Experimente"),
    "en": ("What it is", "How to think about it", "Controls", "Try this"),
    "fr": ("Ce que c’est", "Comment l’aborder", "Commandes", "À essayer"),
    "es": ("Qué es", "Cómo pensarlo", "Controles", "Pruebe esto"),
}


def ler_verbete(codigo, tipo):
    """Lê `guia/<idioma>/<TIPO>.md`, o verbete didático (ver ESTILO.md).

    Devolve {parte: [linhas]} ou None se o arquivo não existe — e aí a
    página cai no texto curto do LEARN, como antes. Assim o guia pode
    crescer módulo a módulo sem nunca publicar um buraco.
    """
    arq = AQUI / "guia" / codigo / (tipo + ".md")
    if not arq.exists():
        return None
    partes, atual = {}, None
    for linha in arq.read_text(encoding="utf-8").splitlines():
        if linha.startswith("## "):
            atual = linha[3:].strip()
            if atual not in PARTES:
                sys.exit("%s: parte desconhecida '%s'" % (arq, atual))
            partes[atual] = []
        elif atual is not None:
            partes[atual].append(linha)
    falta = [p for p in PARTES if p not in partes]
    if falta:
        sys.exit("%s: faltam as partes %s" % (arq, falta))
    return partes


def inline(texto):
    """Escapa e aplica a única marcação permitida no verbete: `código`."""
    return re.sub(r"`([^`]+)`", r"<code>\1</code>", e(texto))


def html_verbete(codigo, partes):
    """As quatro partes em HTML: parágrafos, lista de controles, passos."""
    titulos = TITULOS_PARTES[codigo]
    L = []
    for chave, titulo in zip(PARTES, titulos):
        linhas = partes[chave]
        L.append('    <h4>%s</h4>' % e(titulo))
        paragrafo, lista, numerada = [], [], []

        def fecha_paragrafo():
            if paragrafo:
                L.append("    <p>%s</p>" % inline(" ".join(paragrafo)))
                paragrafo.clear()

        def fecha_listas():
            if lista:
                L.append('    <ul class="controles">')
                for item in lista:
                    nome, _, resto = item.partition(":")
                    if resto:
                        # o francês põe espaço fino inseparável antes dos
                        # dois-pontos ("FREQ : ..."); os outros idiomas, não
                        sep = "\u202f:" if codigo == "fr" else ":"
                        L.append("      <li><b>%s</b>%s%s</li>"
                                 % (e(nome.strip()), sep, inline(resto)))
                    else:
                        L.append("      <li>%s</li>" % inline(item))
                L.append("    </ul>")
                lista.clear()
            if numerada:
                L.append('    <ol class="passos">')
                for item in numerada:
                    L.append("      <li>%s</li>" % inline(item))
                L.append("    </ol>")
                numerada.clear()

        for linha in linhas + [""]:
            s = linha.strip()
            m = re.match(r"^\d+\.\s+(.*)", s)
            if s.startswith("- "):
                fecha_paragrafo()
                lista.append(s[2:])
            elif m:
                fecha_paragrafo()
                numerada.append(m.group(1))
            elif not s:
                fecha_paragrafo()
                fecha_listas()
            else:
                if lista or numerada:
                    fecha_listas()
                paragrafo.append(s)
    return L


# Painel de cada módulo, desenhado pelo próprio app
# (`RASGO_EXPORTAR_PAINEIS`, com fontes de teste ligadas para os displays
# mostrarem o módulo funcionando) — ver README.md.
ALT_PAINEL = {"pt": "Painel do módulo %s", "en": "%s module panel",
              "fr": "Panneau du module %s", "es": "Panel del módulo %s"}


def figura_painel(codigo, tipo):
    arq = AQUI / "assets" / "modulos" / (tipo + ".webp")
    if not arq.exists():
        return []
    try:
        from PIL import Image
        with Image.open(arq) as imagem:
            w, h = imagem.size
        dim = ' width="%d" height="%d"' % (w // 2, h // 2)
    except Exception:
        dim = ""
    return ['    <figure class="painel"><img src="assets/modulos/%s.webp" alt="%s"%s loading="lazy" /></figure>'
            % (tipo, e(ALT_PAINEL[codigo] % tipo), dim)]


PAGINA_PRINCIPAL = {"pt": "index.html", "en": "en.html",
                    "fr": "fr.html", "es": "es.html"}

def wordmark():
    """Lê o SVG do wordmark de `index.html` — uma cópia só no site."""
    fonte = (AQUI / "index.html").read_text(encoding="utf-8")
    m = re.search(r'(<svg class="wordmark".*?</svg>)', fonte, re.S)
    if not m:
        sys.exit("não achei o <svg class=\"wordmark\"> em index.html")
    return m.group(1)


def e(texto):
    return html.escape(texto, quote=False)



# ---- dados técnicos (28/11/2026) -----------------------------------------
# Pedido do autor: "dados técnicos de cada módulo (voltagem, etc, como são
# feitos nos sites de módulos analógicos)". Tudo lido do motor
# (`--despejar-modulos`, chave "tec"): largura, portas e controles. As
# tensões são as do plugin do VCV Rack (a mesma regra de `voltsPorUnidade`
# no rasgo-modular-vcv); no app e no navegador os sinais correm na escala
# interna do Rasgo.
TEC = {
    "pt": dict(titulo="Dados técnicos", largura="Largura do painel", hp="%d HP (%s mm)",
               entradas="Entradas", saidas="Saídas", controles="Controles",
               porta="Porta", tipo="Tipo", tensao="Tensão (VCV Rack)", ctrl="Controle",
               faixa="Faixa", padrao="Padrão", audio="áudio", control="controle (CV)",
               event="evento", gate="gate", trig="trigger", voct="afinação",
               rack="No VCV Rack", poli="polifônico, até 16 vozes",
               mono="mono (memória longa)", so_app="só no aplicativo e no navegador",
               nota="No aplicativo e no navegador os sinais correm na escala interna do Rasgo. "
                    "As tensões são as do plugin do VCV Rack, nas convenções do Eurorack: "
                    "áudio em ±5 V e CV na escala 1 = 5 V (cada saída tem a sua faixa), gate e trigger de 0 a 10 V, afinação em 1 V/oct.",
               a=" a ", chave="liga / desliga", ligado="ligado", desligado="desligado"),
    "en": dict(titulo="Technical data", largura="Panel width", hp="%d HP (%s mm)",
               entradas="Inputs", saidas="Outputs", controles="Controls",
               porta="Port", tipo="Type", tensao="Voltage (VCV Rack)", ctrl="Control",
               faixa="Range", padrao="Default", audio="audio", control="control (CV)",
               event="event", gate="gate", trig="trigger", voct="pitch",
               rack="In VCV Rack", poli="polyphonic, up to 16 voices",
               mono="mono (long memory)", so_app="application and browser only",
               nota="In the application and the browser, signals run on Rasgo's internal scale. "
                    "The voltages are those of the VCV Rack plugin, following Eurorack conventions: "
                    "audio at ±5 V and CV scaled 1 = 5 V (each output has its own range), gate and trigger from 0 to 10 V, pitch at 1 V/oct.",
               a=" to ", chave="on / off", ligado="on", desligado="off"),
    "fr": dict(titulo="Données techniques", largura="Largeur du panneau", hp="%d HP (%s mm)",
               entradas="Entrées", saidas="Sorties", controles="Commandes",
               porta="Prise", tipo="Type", tensao="Tension (VCV Rack)", ctrl="Commande",
               faixa="Plage", padrao="Par défaut", audio="audio", control="contrôle (CV)",
               event="événement", gate="gate", trig="trigger", voct="hauteur",
               rack="Dans VCV Rack", poli="polyphonique, jusqu’à 16 voix",
               mono="mono (mémoire longue)", so_app="seulement dans l’application et le navigateur",
               nota="Dans l’application et le navigateur, les signaux circulent à l’échelle interne de Rasgo. "
                    "Les tensions sont celles du plugin VCV Rack, selon les conventions Eurorack : "
                    "audio à ±5 V et CV à l’échelle 1 = 5 V (chaque sortie a sa plage), gate et trigger de 0 à 10 V, hauteur en 1 V/oct.",
               a=" à ", chave="marche / arrêt", ligado="marche", desligado="arrêt"),
    "es": dict(titulo="Datos técnicos", largura="Ancho del panel", hp="%d HP (%s mm)",
               entradas="Entradas", saidas="Salidas", controles="Controles",
               porta="Conector", tipo="Tipo", tensao="Tensión (VCV Rack)", ctrl="Control",
               faixa="Rango", padrao="Por defecto", audio="audio", control="control (CV)",
               event="evento", gate="gate", trig="trigger", voct="afinación",
               rack="En VCV Rack", poli="polifónico, hasta 16 voces",
               mono="mono (memoria larga)", so_app="solo en la aplicación y el navegador",
               nota="En la aplicación y el navegador, las señales corren en la escala interna de Rasgo. "
                    "Las tensiones son las del plugin de VCV Rack, según las convenciones de Eurorack: "
                    "audio a ±5 V y CV en la escala 1 = 5 V (cada salida tiene su rango), gate y trigger de 0 a 10 V, afinación en 1 V/oct.",
               a=" a ", chave="encendido / apagado", ligado="encendido", desligado="apagado"),
}
FORA_DO_RACK = {"SIGNAL-IN", "POLY-IN", "NOTE-OUT", "MIXER", "MASTER"}


def numero(codigo, v):
    t = ("%.4f" % v).rstrip("0").rstrip(".") if abs(v) >= 0.001 or v == 0 else "%.6f" % v
    t = t.replace("-", "−")   # nunca "2e+04" (28/11: 13 fichas saíram assim)
    return t if codigo == "en" else t.replace(".", ",")


def tipo_porta(t, kind, unit):
    if unit == "v/oct":
        return t["voct"], "1 V/oct"
    if unit in ("gate", "trig"):
        return t["gate" if unit == "gate" else "trig"], "0–10 V"
    # áudio: ±5 V de nominal. Controle: o que se sabe do motor é a ESCALA
    # (1,0 = 5 V); metade das saídas de controle nunca fica negativa e algumas
    # passam de 5 V, então "±5 V" não era verdade (corrigido em 29/11/2026)
    return t.get(kind, kind), ("±5 V" if kind == "audio" else "1 = 5 V")


def faixa_param(codigo, t, mn, mx, padrao, unit):
    # 0–1 e −1–1 sem unidade são posições do knob: em porcentagem
    if not unit and mn == 0 and mx == 1:
        return "0" + t["a"] + "100 %", numero(codigo, round(padrao * 100, 1)) + " %"
    if not unit and mn == -1 and mx == 1:
        return "−100" + t["a"] + "+100 %", numero(codigo, round(padrao * 100, 1)) + " %"
    u = (" " + unit) if unit else ""
    return (numero(codigo, mn) + t["a"] + numero(codigo, mx) + u), numero(codigo, padrao) + u


def html_tecnico(codigo, tipo, familia, tec):
    if not tec:
        return []
    t = TEC[codigo]
    L = ['    <details class="tecnico">', "      <summary>%s</summary>" % e(t["titulo"])]
    mm = numero(codigo, round(tec["hp"] * 5.08, 1))
    rack = t["so_app"] if tipo in FORA_DO_RACK else (t["mono"] if familia == "SPACE" else t["poli"])
    L.append("      <p>%s: %s · %s: %s</p>" % (e(t["largura"]), e(t["hp"] % (tec["hp"], mm)), e(t["rack"]), e(rack)))
    for chave, titulo in (("ent", t["entradas"]), ("sai", t["saidas"])):
        if not tec[chave]:
            continue
        L.append("      <table><caption>%s</caption>" % e(titulo))
        L.append("        <tr><th>%s</th><th>%s</th><th>%s</th></tr>" % (e(t["porta"]), e(t["tipo"]), e(t["tensao"])))
        for rot, nome, kind, unit in tec[chave]:
            tp, v = tipo_porta(t, kind, unit)
            L.append("        <tr><td><b>%s</b></td><td>%s</td><td>%s</td></tr>" % (e(rot or nome), e(tp), e(v)))
        L.append("      </table>")
    if tec["par"]:
        L.append("      <table><caption>%s</caption>" % e(t["controles"]))
        L.append("        <tr><th>%s</th><th>%s</th><th>%s</th></tr>" % (e(t["ctrl"]), e(t["faixa"]), e(t["padrao"])))
        for rot, _id, mn, mx, padrao, unit, kind in tec["par"]:
            if kind == "toggle":
                f, pd = t["chave"], (t["ligado"] if padrao >= 0.5 else t["desligado"])
            else:
                f, pd = faixa_param(codigo, t, mn, mx, padrao, unit)
            L.append("        <tr><td><b>%s</b></td><td>%s</td><td>%s</td></tr>" % (e(rot), e(f), e(pd)))
        L.append("      </table>")
    L.append('      <p class="nota">%s</p>' % e(t["nota"]))
    L.append("    </details>")
    return L

# nomes antigos ou do painel que alguém pode digitar na busca (6/12/2026,
# autor: "escrevo um módulo que existe, mas ela me retorna que nenhum")
APELIDOS = {"SIGNAL-IN": "AUDIO-IN audioin", "VERSUS": "COMPARADOR",
            "CUTUP": "CUT-UP", "MIXER": "PALCO"}
# o nome genérico que se procura, nas quatro línguas (6/12/2026, autor:
# "deveria aparecer como primeira opção o que eu digitei"): conta como nome,
# então "filtro" traz o FILTER primeiro, e não quem só cita a palavra
GENERICOS = {
    "FILTER": "filtro filtre", "SPACE": "eco echo delay atraso retardo",
    "HALL": "reverb reverberacao reverberation reverberacion",
    "CLOCK": "relogio horloge reloj", "NOISE": "ruido bruit",
    "OSC": "oscilador oscillateur oscillator vco",
    "SEQUENCE": "sequenciador sequenceur secuenciador sequencer",
    "ENVELOPE": "envolvente enveloppe adsr", "MIXER": "misturador melangeur mezclador",
    "VCA": "amplificador amplificateur", "QUANTIZER": "quantizador quantificateur cuantizador",
    "DRUM": "bateria percussao percussion", "SAMPLER": "amostrador echantillonneur muestreador",
    "DYNAMICS": "compressor compresseur compresor", "FUNCTION": "lfo",
}


def chave_busca(*textos):
    """Texto de busca (6/12/2026, autor: "falta no site um campo de busca de
    módulo"): minúsculo e sem acento, para "relogio" achar "relógio"."""
    t = " ".join(x for x in textos if x)
    t = unicodedata.normalize("NFD", t.lower())
    t = "".join(c for c in t if unicodedata.category(c) != "Mn")
    return re.sub(r"\s+", " ", re.sub(r"[`*_\[\]()]", " ", t)).strip()


def pagina(codigo, dados, familias, marca):
    total = sum(len(f["modulos"]) for f in familias)
    t = dict(dados)
    for campo in ("descricao", "pill", "lead"):
        t[campo] = t[campo].format(total=total, familias=len(familias))
    niveis = NIVEIS[codigo]
    L = []
    L.append("<!doctype html>")
    L.append('<html lang="%s">' % t["lang"])
    L.append("<head>")
    L.append('<meta charset="utf-8" />')
    L.append('<meta name="viewport" content="width=device-width, initial-scale=1" />')
    L.append("<title>%s</title>" % e(t["titulo"]))
    L.append('<meta name="description" content="%s" />' % html.escape(t["descricao"]))
    L.append('<link rel="icon" href="assets/identity/favicon.svg" type="image/svg+xml" />')
    L.append('<link rel="icon" href="assets/identity/favicon-32.png" type="image/png" sizes="32x32" />')
    L.append('<link rel="apple-touch-icon" href="assets/identity/favicon-256.png" />')
    L.append('<link rel="stylesheet" href="styles.css" />')
    L.append('<script src="assets/contact.js" defer></script>')
    L.append('<script src="assets/busca-modulos.js" defer></script>')
    L.append("</head>")
    L.append("<body>")
    L.append('<div class="rasgo-strip"><a href="https://rasgoinstruments.arquiviagem.net/">%s</a></div>'
             % e(t["faixa"]))
    L.append('<a class="skip-link" href="#conteudo">%s</a>' % e(t["pular"]))
    L.append("")
    L.append('<div class="site-header">')
    L.append('  <a class="brand" href="#top" aria-label="Rasgo Modular">')
    L.append(marca)
    L.append("    <span>MODULAR</span>")
    L.append("  </a>")
    L.append('  <div class="header-nav">')
    # o menu de páginas comum (Conceito · Tutorial · Módulos · Instalação ·
    # Baixar), de paginas_extra.py (nivelamento dos sites, 19/11/2026)
    from paginas_extra import menu
    L.append("    " + menu(codigo, "modulos"))
    L.append('    <nav class="lang-switch" aria-label="%s">' % e(t["idioma_label"]))
    for c in ("pt", "en", "fr", "es"):
        atual = ' aria-current="true"' if c == codigo else ""
        L.append('      <a href="%s"%s>%s</a>'
                 % (IDIOMAS[c]["arquivo"], atual, c.upper()))
    L.append("    </nav>")
    L.append("  </div>")
    L.append("</div>")
    L.append("")
    L.append('<main id="conteudo">')
    L.append('<section class="hero" id="top">')
    L.append('  <span class="status-pill">%s</span>' % e(t["pill"]))
    L.append("  <h1>%s</h1>" % e(t["h1"]))
    L.append('  <p class="lead">%s</p>' % e(t["lead"]))
    L.append("</section>")
    L.append("")
    # índice das famílias: uma página longa precisa de atalhos
    # o menu do guia (6/12/2026, autor: "algo como um menu específico dentro
    # da guia de módulos, onde também poderia ficar a busca"): famílias e
    # busca juntas, numa barra que acompanha a rolagem no computador
    L.append('<div class="guia-menu">')
    L.append('<nav class="familias" aria-label="%s">' % e(t["indice"]))
    for fam in familias:
        L.append('  <a href="#fam-%s" data-fam="%s" aria-controls="lista-%s">%s <span>%d</span></a>'
                 % (fam["familia"], fam["familia"], fam["familia"], e(fam["familia"]), len(fam["modulos"])))
    L.append("</nav>")
    # a busca (6/12/2026): filtra enquanto se digita; Enter com um só
    # resultado abre a página dele. Sem script, a lista inteira continua lá.
    L.append('<div class="busca-modulos" role="search" hidden data-n="%s" data-nada="%s" data-total="%d">'
             % (html.escape(t["busca_n"]), html.escape(t["busca_nada"]), total))
    L.append('  <label for="busca-modulo">%s</label>' % e(t["busca_rotulo"]))
    L.append('  <input id="busca-modulo" type="search" autocomplete="off" spellcheck="false" placeholder="%s" />'
             % html.escape(t["busca_dica"]))
    L.append('  <p class="busca-status" aria-live="polite"></p>')
    L.append("</div>")
    # (6/12/2026, autor: "no botão das famílias de módulos poderiam abrir a
    # lista dos módulos da família") a lista curta de cada família: o nome
    # leva ao manual, se houver, ou ao cartão. Sem script, o botão pula para
    # a família como antes.
    for fam in familias:
        L.append('<div class="familia-lista" id="lista-%s" hidden>' % fam["familia"])
        for mod in fam["modulos"]:
            alvo = ("manual/%s%s.html" % (mod["tipo"], "" if codigo == "pt" else "-" + codigo)
                    if mod["tipo"] in MANUAL else "#mod-" + mod["tipo"])
            L.append('  <a href="%s">%s</a>' % (alvo, e(mod["tipo"])))
        L.append("</div>")
    L.append("</div>")
    L.append("")
    escuro = False
    for fam in familias:
        classe = "section section-dark" if escuro else "section"
        escuro = not escuro
        L.append('<section class="%s" id="fam-%s">' % (classe, fam["familia"]))
        L.append("  <h2>%s <small>%s</small></h2>"
                 % (e(fam["familia"]), e(t["n_modulos"] % len(fam["modulos"]))))
        for mod in fam["modulos"]:
            verbete = mod[codigo] or mod["pt"]
            didatico = ler_verbete(codigo, mod["tipo"])
            manual = ("manual/%s%s.html" % (mod["tipo"], "" if codigo == "pt" else "-" + codigo)
                      if mod["tipo"] in MANUAL else "")
            busca = chave_busca(mod["tipo"], APELIDOS.get(mod["tipo"], ""), fam["familia"],
                                " ".join(didatico["O que é"]) if didatico else "",
                                verbete[0] if verbete else "")
            # os nomes (o tipo e os apelidos), sem hífen: têm prioridade na busca
            nomes = " ".join(re.sub(r"[^a-z0-9]", "", n.lower())
                             for n in (mod["tipo"] + " " + APELIDOS.get(mod["tipo"], "") + " "
                                       + GENERICOS.get(mod["tipo"], "")).split())
            L.append('  <article class="modulo" id="mod-%s" data-nomes="%s" data-busca="%s"%s>'
                     % (mod["tipo"], html.escape(nomes), html.escape(busca),
                        ' data-manual="%s"' % manual if manual else ""))
            L.append("    <h3>%s</h3>" % e(mod["tipo"]))
            L.extend(figura_painel(codigo, mod["tipo"]))
            if mod["tipo"] in MANUAL:   # a página própria (gerar_manual.py)
                L.append('    <p class="pagina-modulo"><a href="manual/%s%s.html">%s</a></p>'
                         % (mod["tipo"], "" if codigo == "pt" else "-" + codigo, e(ROTULOS_MANUAL[codigo]["pagina"])))
            tecnico = html_tecnico(codigo, mod["tipo"], fam["familia"], mod.get("tec"))
            if didatico is not None:
                L.extend(html_verbete(codigo, didatico))
                L.extend(tecnico)
                L.append("  </article>")
                continue
            for i, texto in enumerate(verbete):
                if not texto.strip():
                    continue
                L.append('    <p><span class="nivel">%s</span> %s</p>'
                         % (e(niveis[i]), e(texto)))
            L.extend(tecnico)
            L.append("  </article>")
        L.append("</section>")
    L.append("")
    L.append('<section class="section" id="contato">')
    L.append("  <h2>%s</h2>" % e(t["contato_h"]))
    L.append("  <p>%s</p>" % e(t["contato_p"]))
    L.append('  <div class="contact-row">')
    L.append('    <button type="button" class="button button-primary" data-contact-trigger>rasgo.instruments@gmail.com</button>')
    L.append('    <a class="button" href="https://github.com/lucioaraujo/rasgo-modular">GitHub</a>')
    L.append("  </div>")
    L.append("</section>")
    L.append("</main>")
    L.append("")
    L.append("<footer>")
    L.append("  <p>%s</p>" % t["rodape_1"])
    L.append("  <p>%s</p>" % e(t["rodape_2"]))
    L.append("</footer>")
    L.append('<dialog class="contact-dialog" data-contact-dialog aria-labelledby="contact-title">')
    L.append('  <button class="dialog-close" type="button" data-contact-close aria-label="%s">&times;</button>'
             % e(t["dlg_fechar"]))
    L.append('  <h2 id="contact-title">%s</h2>' % e(t["dlg_titulo"]))
    L.append("  <p>%s</p>" % e(t["dlg_copie"]))
    L.append("  <code data-contact-address></code>")
    L.append('  <button class="button button-primary" type="button" data-contact-copy>%s</button>'
             % e(t["dlg_botao"]))
    L.append('  <p class="contact-feedback" data-contact-feedback data-copied="%s" data-fallback="%s" aria-live="polite"></p>'
             % (html.escape(t["dlg_copiado"]), html.escape(t["dlg_fallback"])))
    L.append("</dialog>")
    L.append("</body>")
    L.append("</html>")
    return "\n".join(L) + "\n"


def main():
    familias = json.loads((AQUI / "modulos.json").read_text(encoding="utf-8"))
    marca = wordmark()
    total = sum(len(f["modulos"]) for f in familias)
    for codigo, dados in IDIOMAS.items():
        destino = AQUI / dados["arquivo"]
        destino.write_text(pagina(codigo, dados, familias, marca), encoding="utf-8")
        print("%-18s %d módulos em %d famílias"
              % (dados["arquivo"], total, len(familias)))


if __name__ == "__main__":
    main()
