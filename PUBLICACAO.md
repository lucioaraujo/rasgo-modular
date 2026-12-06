# Rasgo Modular — prontidão para publicação

## Release v0.1.17 — 6 dez. 2026 (publicada)

Execução `47687644743`: Linux, Windows, macOS, arranque em Arch, Debian,
Fedora e Ubuntu, e a release com os nove anexos. Baixados e conferidos: `.deb`,
`.tar.gz` e AppImage com `v0.1.17 · 537489f`, o app do `.tar.gz` sem
dependência faltando; zips de Windows e macOS com 0.1.17. A janela do app não
foi aberta aqui (o autor ouvia a prova). Windows e macOS não foram abertos por
ninguém. Site virado para a 0.1.17 (página de tocar, guias do MIXER,
módulos, manual). VCV 2.1.3 no mesmo dia. O autor instalou a v0.1.17 no
computador dele (Linux) na mesma noite: "está funcionando muito bem".

## Release v0.1.17 — preparação (6 dez. 2026)

Autor: "se tudo estiver bem pode publicar". Conferido antes: suíte 140/140,
LV2 (100 plugins), auditoria de 83 seeds (5,2 % sem mudar o som, sem
clipping), web na prova local ouvida pelo autor (seeds e MIXER/PALCO). O site
fica na 0.1.16 até os pacotes serem baixados e abertos. VCV: a STRING mudou,
2.1.3 depois.

## Release v0.1.16 — 1 dez. 2026 (publicada)

Execução `46611899883`: o macOS foi cancelado por falta de máquina no GitHub e
repetido na mesma tag; depois tudo passou. Nove anexos abertos (o AppImage e o
`.exe` também), todos com a versão e o texto novos; o app do `.tar.gz` rodou e
a tela foi olhada. Windows e macOS não foram abertos por ninguém. VCV 2.1.2
publicado no mesmo dia.

## Release v0.1.16 — preparação (1 dez. 2026)

Autor: "ok, pode preparar e lançar". Motivo: o guia do site já descreve STRING,
SPRING e RESONATOR novos. Provas ouvidas e aceitas por ele na página. O site
fica na 0.1.15 até os pacotes serem baixados e abertos.

## Release v0.1.15 — 29 nov. 2026 (publicada)

Execução `46222076350`: Linux, Windows e macOS, e a abertura no Fedora,
Ubuntu 24.04, Debian 12 e Arch. Nove anexos **baixados e abertos**: o app do
`.tar.gz` de Linux rodou e a tela foi olhada (saídas com nomes); os outros
têm a marca do código desta versão. Audio Unit presente no pacote do macOS.
Windows e macOS não foram abertos por ninguém. VCV 2.1.1 publicado antes.

## Release v0.1.15 — preparação (29 nov. 2026)

Autor: "ok pode fazer o push e lançar". Motivo principal: na v0.1.14 a placa
das saídas cobria jacks e nomes (app e plugins). O autor testou o duplo
clique e a caixa do valor no app e viu o VCV no Rack. O site fica na 0.1.14
até os pacotes serem baixados e conferidos por dentro.

## Release v0.1.14 — 28 nov. 2026 (publicada)

A [release v0.1.14](https://github.com/lucioaraujo/rasgo-modular/releases/tag/v0.1.14)
foi criada pela execução `46181556238`: Linux, Windows e macOS passaram,
com a abertura no Fedora, e nove anexos (seis do app, três do plugin
VST3/LV2). Depois: `estado.py --depois 0.1.14`, `seo.py` (VERSAO 0.1.14),
`verificar.py` sem problemas, testes do site OK, links conferidos (HTTP 200),
página de tocar republicada e envio do `main`.

## Release v0.1.14 — preparação (28 nov. 2026)

Pedido do autor (28/11): "atualize tudo isso" (imagens do site, v0.1.14,
plugin VCV, cabeçalho). Feito: versão 0.1.14 no CMake, CHANGELOG fechado,
README nas quatro línguas; imagens dos 105 painéis e do rack refeitas;
dados técnicos de cada módulo no site. O estado do site (`estado.py`,
`seo.py` VERSAO) **fica em 0.1.13** até os anexos existirem. A escuta do
autor não foi feita neste ciclo: a mudança de DSP é pequena (VCA4 com CHAIN
e MXCV); o resto é visual. Portão: tag `v0.1.14` → matriz da CI; depois
`estado.py --depois 0.1.14`, `seo.py`, `verificar.py`, envio do `main`.
O plugin VCV 2.1.0 está preparado no repositório próprio, com a tag à
espera de o autor abri-lo no Rack.

## Release v0.1.13 — 24 nov. 2026 (publicada)

Autor: "ok" (enviar as tags). Execução `45488627408` sobre a tag `v0.1.13`:
pacotes Linux, Windows e macOS, abertura em Debian 12, Ubuntu 24.04, Fedora
e Arch, e a release — tudo com sucesso. **Nove anexos:** os seis do app e os
três do plugin (`rasgo-modular-plugin-0.1.13-{windows-x64.zip,
macos-universal.zip, linux-x86_64.tar.gz}`), cada um conferido na CI pelo
hospedeiro de teste. Antes, o plugin do VCV saiu como release v2.0.0 do
`rasgo-modular-vcv` (quatro `.vcvplugin`). Depois: `estado.py --depois
0.1.13`, `seo.py` (VERSAO 0.1.13), `verificar.py` sem problemas, testes do
site OK, envio do `main`.

## Release v0.1.13 — preparação (24 nov. 2026)

Pedido do autor (24/11): "sim, prepare a v0.1.13 com o plugin".

Feito localmente (nada enviado):

- versão 0.1.13 no `CMakeLists.txt`; CHANGELOG (seção "v0.1.13 — a publicar",
  com resumo em inglês); README (abertura, versão, captura nova, plugin nos
  downloads nos 4 idiomas); INSTALL ("Plugin VST3 e LV2": download e onde
  copiar em cada sistema, pt/en);
- **CI** (`package.yml`): configura com `-DRASGO_MODULAR_BUILD_PLUGIN=ON`,
  compila o VST3 (e o LV2 no Linux), roda o hospedeiro de teste
  (`RasgoModularPluginCheck`: soa ao ser inserido, estado reaberto idêntico)
  e anexa `rasgo-modular-plugin-<v>-{windows-x64.zip, macos-universal.zip,
  linux-x86_64.tar.gz}` (macOS: ad-hoc). O `.tar.gz` do teste de abertura
  passou a ser o do app (`rasgo-modular-[0-9]*`);
- **site:** página de Instalação com "Três formas de usar", "Plugin para DAW"
  e "Plugin do VCV Rack" (passo a passo, 4 línguas, `paginas_extra.py`);
  `estado.py` com os botões do plugin (entram com `--depois 0.1.13`); frase
  na página inicial (DAW e VCV); imagens dos 105 painéis e a captura da capa
  e do OG no visual novo (`screenshots/rack-completo-2026-11-24.png`, seed
  4303935450909092226, exportada sem áudio com `RASGO_EXPORTAR_TELA`);
- `rasgo_modular_cli seed-patch` (a seed como `.rmp`) e
  `RASGO_EXPORTAR_LANG` no `exportar_patch.sh`, para refazer a captura.

Validação local: plugin VST3 compilado e conferido pelo hospedeiro de teste
(−32,6 dBFS, estado idêntico); testes do site OK; `verificar.py` com 1 aviso
esperado (versão pública 0.1.12 ≠ 0.1.13).

Portões: decisão do autor de enviar a tag `v0.1.13`; a matriz gera os seis
pacotes do app e os três do plugin; depois `estado.py --depois 0.1.13`,
`seo.py` (VERSAO), `verificar.py` e envio do `main`. O plugin do VCV
(`rasgo-modular-vcv` v2.0.0) sai antes, para os links da página valerem.

## Release v0.1.12 — 24 nov. 2026 (publicada)

A [release v0.1.12](https://github.com/lucioaraujo/rasgo-modular/releases/tag/v0.1.12)
foi criada pela execução `45290581772`, sobre a tag `v0.1.12` refeita em
`d0334b2` (a primeira tag parou no macOS: o teste do TAPE lia além do fim do
vetor — corrigido em `3dce50c`; nenhuma release existia). Todos os jobs
passaram: Linux, Windows e macOS, e a abertura no Fedora, Ubuntu 24.04,
Debian 12 e Arch. Seis anexos. Depois: `estado.py --depois 0.1.12`, `seo.py`
(VERSAO 0.1.12), `verificar.py` sem problemas, testes do site OK, e o envio
do `main` (deploy de Pages).

## Release v0.1.12 — preparação (23 nov. 2026)

Pedido do autor (23/11): "ok, prepare a v0.1.12".

Feito localmente (nada enviado):

- versão 0.1.12 no `CMakeLists.txt`; CHANGELOG fechado (seção "v0.1.12 — a
  publicar"); README (abertura, versão, 105 módulos, links nos 4 idiomas) e
  INSTALL na v0.1.12;
- `modulos.json` despejado do binário, páginas regeneradas, imagens dos 105
  painéis num só padrão (`1c91009`);
- o estado do site (`estado.py --depois`, `seo.py` VERSAO) **fica em 0.1.11**
  até a release existir, como na v0.1.11 (`ce73a43`): o site nunca aponta
  para downloads que ainda não existem.

Validação: build completo e **137/137 testes** CTest; testes Python do site
OK; `verificar.py` acusa 1 aviso esperado (versão pública 0.1.11 ≠ CMake
0.1.12), que zera no passo 4.

Os pacotes levam só o aplicativo. O plugin (VST3/LV2) e a linha de comando
se constroem a partir do código; levar o plugin nos pacotes é decisão à
parte (CI por plataforma, testes em DAWs fora do Linux).

Riscos que só a CI mostra: o banco de escalas entra no binário como 81
literais de até 12 KB (abaixo do limite do MSVC, mas o Windows só se confirma
na matriz); `/bigobj` já está ligado.

**Tag enviada (23/11, autor: "pode fazer o push"):** execução `45248420037`.
Linux e Windows passaram (o banco de escalas compila no MSVC). **macOS
falhou em 1 de 137 testes:** `rasgo_modular_tape_tests`, "o chiado fica por
baixo": RMS do chiado com HISS 1 = 0,0216 no macOS contra 0,0051 no Linux
(limite 0,02). Diferença de 4× entre plataformas: diagnosticar no `Tape.hpp`
(o gerador `unit()` e os filtros do chiado) antes de mexer no limite. A
release **não** foi criada e o `main` **não** foi enviado. Depois da
correção: refazer a tag `v0.1.12` no commit corrigido (como na v0.1.8).

Portões, nesta ordem:

1. **Escuta do autor** (`dossies/ESCUTA_lote_novembro.md`).
2. **Decisão do autor de publicar.**
3. Enviar a tag `v0.1.12`; a matriz gera os seis pacotes e a release.
4. Com os seis anexos publicados: `estado.py --depois 0.1.12`, `seo.py`
   (VERSAO), `verificar.py` com zero avisos; então enviar `main` (deploy de
   Pages); data da release no CHANGELOG e no README.
5. Conferir os links e as páginas públicas.

## Release v0.1.8 — 11 nov. 2026 (publicada)

A [release v0.1.8](https://github.com/lucioaraujo/rasgo-modular/releases/tag/v0.1.8)
foi criada pela execução `43108367304`, sobre a tag `v0.1.8` em `e7bf877`
(a tag refeita com a correção `/bigobj`, autorizada pelo autor: "pode
refazer a tag e publicar").

- Todos os jobs com sucesso: pacotes Linux, Windows e macOS; abertura Linux
  em Debian 12, Ubuntu 24.04, Fedora e Arch; publicação.
- Seis anexos públicos, todos com HTTP 200: `.deb` (7,7 MB), AppImage
  (7,4 MB), `.tar.gz` (6,9 MB), `.exe` (4,7 MB), `.zip` (6,1 MB), `.dmg`
  (13,6 MB).
- `main` enviada depois da release (`39fd01a..e7bf877`). Deploy de Pages
  `43111123053` com sucesso. As quatro páginas principais públicas mostram
  0.1.8; as quatro de módulos, 88 verbetes.
- `seo.py` passou a declarar a versão pública 0.1.8. `verificar.py`: "site
  conferido: sem problemas"; 10/10 testes Python do site.
- Escuta do autor no build 0.1.8 em Linux: "aprovado". Pacote publicado instalado
  pelo autor no Linux (Mint 22), 11–12/11: "ok, funcionou no linux". Windows e macOS ficam
  com a matriz da CI; não foram abertos em máquinas reais nesta versão.

## Release v0.1.8 — preparação (11 nov. 2026)

Pedido do autor (11/11): "preciso desse instrumento publicado ainda hoje",
"em sua plena forma", "com documentação atualizada, tutoriais, páginas web,
tudo certinho".

Feito e verificado localmente:

- versão 0.1.8 no `CMakeLists.txt`; build Linux completo e **116/116 testes
  CTest** com os executáveis recém-compilados;
- correção do rack antes da seed (`21a426b`): abrir um patch encolhia o rack
  e as seeds seguintes compunham só com ele;
- guias do site para os **88 módulos nos quatro idiomas**. São 28 verbetes
  novos e 15 atualizados com as funções novas. `website/checar_guia.py`:
  0 problemas e 0 suspeitas em pt/en/fr/es;
- 28 imagens novas de painel, exportadas sem áudio (`RASGO_EXPORTAR_PATCH`,
  HOME isolado);
- páginas regeneradas: `modulos.json` do binário, `gerar_modulos.py` (88
  módulos em 8 famílias), `estado.py --depois 0.1.8` e `seo.py`;
  10/10 testes Python do site;
- README (4 idiomas), INSTALL e CHANGELOG na v0.1.8.

`website/verificar.py` acusa 49 avisos, todos do mesmo tipo: a v0.1.8 ainda
não é pública. Eles devem zerar depois da release; rodar de novo para
conferir.

Primeira tentativa da tag (11/11):
- A execução `43098402083`, disparada pelo push da tag, ficou 41 min na fila
  sem criar nenhum job, com o Actions operacional. O GitHub recusou cancelar
  e reexecutar. Disparo manual sobre a tag: execução `43104135401`.
- Resultado: Linux (.deb) e macOS (.dmg) passaram. O Windows falhou com
  MSVC C1128 ("compile with /bigobj") em `test_learn_catalog` e
  `tool_learn_coverage`; o catálogo cresceu com os textos dos 28 módulos.
- Release e teste de abertura Linux foram pulados, como o portão manda:
  **nada foi publicado**.
- Correção: `/bigobj` em todos os alvos MSVC (`CMakeLists.txt`); Linux não
  muda. A tag `v0.1.8` foi refeita sobre o commit corrigido, já que nenhuma
  release existia.

Portões que faltam, nesta ordem:

1. **Escuta do autor no build da v0.1.8** (`./run`): seeds de volta ao rack
   inteiro; manuseio do rack (knob sem arrastar o módulo, roda do mouse,
   DESFAZ).
2. **Decisão do autor de publicar** (push é decisão, não reflexo).
3. Enviar a tag `v0.1.8` primeiro: a matriz da CI gera os seis pacotes e a
   release. Só com os seis anexos publicados, enviar `main`, que dispara o
   deploy de Pages. Nessa ordem, o site nunca aponta para downloads que ainda
   não existem.
4. Conferir os seis links HTTP, as páginas públicas e `verificar.py` com zero
   avisos de versão.

## Release v0.1.7 — 18 out. 2026

A [release v0.1.7](https://github.com/lucioaraujo/rasgo-modular/releases/tag/v0.1.7)
foi criada pelo run `39140548809` da tag sobre `c70dcda`. Todos os jobs
terminaram com sucesso: pacotes Linux, Windows e macOS, abertura Linux em
Debian 12, Ubuntu 24.04, Fedora e Arch, e publicação. O GitHub confirmou
seis anexos públicos, com nomes e tamanhos não nulos. O deploy de Pages
`39144377773` passou após o envio de `main` (`9ffc731`); as quatro páginas
principais públicas exibem 0.1.7, e os quatro guias públicos contêm os
verbetes LISTEN e PHRASE. Os seis downloads responderam HTTP 200.

Nesta rodada, o build completo Linux terminou e os 84 testes CTest passaram
com os executáveis recém-compilados. Dez testes Python da documentação e a
verificação estrutural do site passaram. O aplicativo em modo isolado carregou
`examples/escuta_frase.rmp`, exportou LISTEN/PHRASE e passou a auditoria da
troca de patch; `examples/painel_tutoriais.rmp` passou a auditoria de RACK,
inclusive o controle TODOS 3 → SAÍDA 2 → TODOS 3. Depois disso, o autor fez
uma rodada na janela normal e gravou uma tomada: não observou estalos,
travamentos ou sobreposições. A análise objetiva confirmou que a voz PHRASE
entra no canal 2. A tomada está baixa (−50 LUFS, pico −33,2 dBTP; MASTER
registrado em −25 dB, enquanto o exemplo contém −6 dB). O autor esclareceu
que ajustou o MASTER, provavelmente antes do REC: isso não é evidência de
defeito de mixagem. Detalhes e limites em `TAREFAS.md`, “Rodada interativa e
gravação de 18/10”.

Um único `.deb` local foi produzido em `build/` para conferir metadados e
conteúdo. Ele contém executável, entrada de menu e ícones, mas **não é o
pacote a oferecer ao público**: foi compilado no Mint 22 e depende de
`libasound2t64` e glibc 2.38. O pacote distribuível precisa ser construído
pela matriz da CI em Ubuntu 22.04. Não foi gerado ZIP extra nesta rodada.

Portões da release:

1. Rodada humana concluída em 18/10: o autor informou que fez os gestos
   solicitados na janela normal, sem novo defeito relatado; não houve estalos,
   travamento ou sobreposição na tomada. Essa observação não cobre todas as
   plataformas ou seeds.
2. Escuta curta de LISTEN/PHRASE concluída: o autor confirmou diferença
   perceptível em VAR, DIR e SPACE. A medição também confirma a voz no canal
   2. Entrada externa real segue opcional, não requisito desta release.
3. Build final local e 84 testes passaram. A matriz da tag passou e os seis
   formatos (`.deb`, AppImage, `.tar.gz`, `.exe`, `.zip`, `.dmg`) constam da
   release pública. Não há `-dev` no executável final.
4. Quatro idiomas, metadados e guia de módulos passaram em dez testes Python
   e na verificação estrutural. Os seis links HTTP de download retornaram
   200; o deploy de Pages e as oito páginas públicas foram conferidos.

Registro das tentativas de preparação anteriores à tag:

Primeira matriz manual de preparação (run `39074923719`, commit `07dcb33`):
Linux e macOS produziram artefatos, mas Windows falhou ao compilar
`test_reactive_modules.cpp` com MSVC C1128 (limite padrão de seções COFF).
Por depender dos três jobs, `arranque-linux` não rodou. O código do teste
passa no Linux; a correção acrescentou `/bigobj` somente ao teste e ao app
no MSVC. O workflow separa agora build e CTest para não converter falha de
compilação em um confuso "Not Run". É necessária nova matriz para validar
o ajuste e os seis formatos; nenhum arquivo desta tentativa é release.

Segunda matriz manual (run [`39076331679`](https://github.com/lucioaraujo/rasgo-modular/actions/runs/39076331679),
commit `2184460`): **verde**. Compilação e testes em Ubuntu 22.04,
Windows e macOS; seis formatos com nomes conferidos nos logs:
`rasgo-modular-0.1.7-linux-x86_64.deb`, `.AppImage`, `.tar.gz`,
`rasgo-modular-0.1.7-windows-x64.exe`, `.zip` e
`rasgo-modular-0.1.7-macos-universal.dmg`. O teste de abertura dos
pacotes Linux passou em Debian 12, Ubuntu 24.04, Fedora e Arch. O job
`release` foi corretamente ignorado por ser uma execução manual sem tag.
Os três grupos de artefatos pertencem ao Actions, **não** a uma release
baixável publicamente. Não foram baixados ao HD do autor.

Na preparação, o site público ainda exibia v0.1.6, corretamente. A tag final
repetiu a matriz sobre o commit definitivo. A release e Pages foram validados
separadamente; não se confundiu o sucesso do empacotamento com o do site.

---

## Histórico da primeira publicação

Auditoria de setembro contra `RASGO_DOCUMENTATION/ESTRATEGIA_DE_PUBLICACAO.md`:
as cinco camadas e o gate editorial comum. O estado abaixo é histórico, não
uma checklist vigente da v0.1.7.

**Data histórica:** 24 set. 2026 · **Camadas 1 e 2 fechadas.** A CI de três
sistemas está verde e gera os três instaladores; a sessão de escuta foi
executada e documentada. O que falta é operacional: cortar a tag, tornar
o repositório público e liberar site e portal juntos.

---

## Camadas

| Camada | Critério | Estado |
|---|---|---|
| 0. Pesquisa local | estado documentado; nada apresentado como release | ✅ `RASGO_MODULAR.md`, `TAREFAS.md`, `dossies/`, `PESQUISA_MODULOS.md` |
| 1. Candidato publicável | build/execução multiplataforma, licença, créditos, documentação e limitações revisados | ✅ **fechada em 21 set. 2026** — CI verde nos três sistemas, com instaladores gerados |
| 2. Release do instrumento | pacote por plataforma, testes relevantes, **evidência de validação** | ✅ **destravada em 24 set. 2026** — pacotes ✅ (.deb/.dmg/.exe) · 78 testes ✅ nos 3 sistemas · **sessão de escuta documentada** ✅ (4 estudos com achados) |
| 3. Página editorial | texto, autoria, imagens, links e estado correspondem à release | 🟡 site **existe** em `website/` (4 idiomas, captura de execução real, **guia dos 58 módulos** e contato no padrão da família), em preparação — não publica antes do instrumento |
| 4. Publicação | portal, repositório e página liberados juntos | ❌ |

A regra é explícita: **não se pula da camada 0 para a 4.**

---

## Gate editorial — item a item

| Item do gate | Estado |
|---|---|
| nome, descrição curta e estado do projeto | ✅ `README.md` |
| autoria, créditos, fontes e licença | ✅ `CREDITS_AND_SOURCES.md`, `LICENSE`, `apps/juce/LICENSE_STATUS.md` |
| instruções de build/instalação e plataforma suportada | ✅ `INSTALL.md` |
| matriz de plataformas (testada / parcial / planejada) | ✅ `INSTALL.md` — e ela diz que Windows e macOS **nunca foram abertos** |
| testes automatizados e validações humanas **realmente executados** | ✅ 78 testes **executados nos três sistemas** · **validação humana executada** (24 set. 2026): 4 estudos de escuta, 7 achados, 3 corrigidos antes de publicar |
| screenshots com origem autorizada | ✅ uma, de execução real (18 set. 2026) — original em `screenshots/`, derivados no site |
| links corretos para repositório, documentação e release | 🟡 repositório existe (`lucioaraujo/rasgo-modular`, privado); os links de download **já estão escritos e conferidos** (`website/estado.py --depois`, nomes amarrados ao `CPACK_PACKAGE_FILE_NAME` por `website/verificar.py`) e passam a funcionar quando a tag criar a release |
| ausência de áudio privado, recordings, testes | ✅ verificado: nenhum áudio rastreado pelo git; os 19 MB de renders de referência passaram a ser ignorados explicitamente |
| contato oficial | ✅ **`rasgo.instruments@gmail.com`** — confirmado pelo autor em 21 set. 2026; já era o `CPACK_PACKAGE_CONTACT` dos instaladores |
| correspondência entre versão publicada e página editorial | ❌ depende da página |
| **procedimento de correção/retirada conhecido** | ✅ ver abaixo |

---

## O que falta, separado por quem resolve

### Depende de mim (código/documento)

- ~~extrair o projeto pra repositório próprio~~ **feito em 21 set. 2026**:
  [`lucioaraujo/rasgo-modular`](https://github.com/lucioaraujo/rasgo-modular),
  **privado por ora** — a estratégia manda liberar repositório, site e
  portal juntos, e a v0.1.0 ainda não foi cortada. O histórico foi
  preservado (`git subtree split`: 71 commits, só os que tocaram o
  instrumento), que é a postura arquivística do resto do RASGO — o rastro
  de como ele chegou aqui é parte do acervo. **A CI de três sistemas saiu
  da inércia e passou a rodar de verdade.** Falta tornar público no
  momento da publicação;
- ~~**a tag não produziria nada baixável**~~ **corrigido em 28 set. 2026**:
  a CI só fazia `upload-artifact`, que exige login no GitHub, vem zipado por
  cima do instalador e expira em 90 dias — não é download público, e o site
  não podia apontar para ele. O workflow ganhou um job `release` que, na
  tag, cria a release e anexa os três instaladores; e o
  `CPACK_PACKAGE_FILE_NAME` passou a ser explícito e com arquitetura, porque
  esses nomes são o link da página. Era um buraco entre "CI verde" e
  "alguém consegue instalar";
- ~~**área de download no site**~~ **feita**: `website/estado.py` tem as
  duas versões da página (antes e depois da release) nos quatro idiomas, e
  trocar no dia de publicar é `python3 estado.py --depois 0.1.0`. A versão
  pós-release traz link direto por plataforma e diz ali mesmo que Windows e
  macOS nunca foram abertos pelo autor e que o `.dmg` tem assinatura
  ad-hoc — a limitação onde a decisão de baixar é tomada;
- ~~`CHANGELOG.md` / notas da `v0.1.0`~~ **feito** — [`CHANGELOG.md`](CHANGELOG.md),
  escrito e marcado como *preparada, ainda não cortada*, com as limitações
  declaradas (Windows/macOS só na CI, CI inerte até a extração). Falta só
  criar a tag quando a Parte A fechar;
- ~~site do instrumento~~ **feito** (`website/`, 4 idiomas, faixa
  `.rasgo-strip`, DejaVu auto-hospedada, captura de execução real).
  Ampliado em 27 set. 2026 com **o guia dos 58 módulos** (`modulos.html` +
  três traduções) e com **o contato no padrão da família** — `<dialog>` e
  `contact.js` como no Antitotem e no portal, em lugar do `mailto:` que
  expunha o endereço. O guia é **gerado** do catálogo do instrumento
  (`--despejar-modulos` + `gerar_modulos.py`), então página e programa não
  divergem. Falta só abri-lo num navegador de cada motor antes de publicar;
- entrada do Modular no portal da família — o portal é território do
  Codex, então é combinação, não tarefa minha. O **texto pronto** do card
  nos quatro idiomas, no formato exato dos cards que já existem lá, está em
  [`website/PORTAL.md`](website/PORTAL.md), com a moldura correta e a
  indicação de que só entra no ar junto com o resto.

### Depende de você

1. ~~**Sessão de escuta documentada.**~~ **FEITA em 23–24 set. 2026.** Os
   quatro estudos executados e registrados em
   [`dossies/VALIDACAO_v0.1.0.md`](dossies/VALIDACAO_v0.1.0.md), com
   **sete achados** que nem os 78 testes nem revisão de código tinham
   encontrado — o mesmo que aconteceu no Antitotem, onde a escuta achou um
   bug de sinal real.

   Três foram corrigidos antes de publicar, por decisão do autor: a faixa
   de volume entre seeds (52,7 → 43,6 LU de dispersão), o `.score.txt`
   ilegível (formato 2, com nomes, regulagem e o seed) e o cabo-objeto que
   não se descobria (LEARN + tutorial nos 4 idiomas). Os outros quatro
   estão registrados em `TAREFAS.md` e nenhum bloqueia.

   Um caso não foi executado: o `signal-in` do Estudo 4, que depende de
   hardware de entrada e é opcional no protocolo.
2. ~~**Decisão sobre Windows e macOS.**~~ **DECIDIDO em 21 set. 2026:**
   publicar nessa condição, com verificação só pela CI — mesmo precedente
   do Antitotem. Registrado no `INSTALL.md`; a página editorial dirá o
   mesmo, porque o gate exige que a limitação seja dita e não suposta.
3. ~~**Alvo de publicação.**~~ **DECIDIDO em 21 set. 2026: streaming /
   plataformas.** Daí saíram **−14 LUFS integrado** e teto de **−1 dBTP**
   (`LoudnessMeter::kTargetLufs` / `kTargetDbtp`), a medição de
   **true-peak** que faltava, a leitura de distância até o alvo no cartão
   SOBRE, e a **gravação em PCM 24 bits** — que era o item que dependia
   justamente desta decisão.
4. ~~**Contato oficial**~~ **DECIDIDO em 21 set. 2026:**
   `rasgo.instruments@gmail.com`, o mesmo que os instaladores já
   declaravam. Resta, se aplicável, decidir sobre campanha de apoio.
5. **Mais screenshots**, se quiser mostrar o instrumento em outros
   estados (rack vazio, inspector de cabo aberto, vista SAÍDA). A
   primeira já existe — você a capturou em 18 set. 2026.

---

## Limitações declaradas da v0.1.0

O gate exige que as limitações sejam ditas, não supostas.

### ~~O LEARN segue em português~~ — RESOLVIDO em 27 set. 2026

Esta era a limitação mais séria da v0.1.0, e deixou de existir. O
instrumento está **inteiro** em português, inglês, francês e espanhol:
interface, tutorial, cartões, os 58 verbetes de módulo e os **803 verbetes
de widget** — a explicação de cada knob e cada jack individual, a camada
mais profunda do LEARN.

São 73.000 caracteres de origem, ~220.000 escritos nos três idiomas. O
medidor `rasgo_modular_learn_coverage` reporta 100% nas oito famílias.

**A tradução foi feita à mão, não por máquina**, e é o que a tornou lenta:
o conteúdo descreve comportamento real — a assimetria de vactrol do LPG, o
alcance de captura do PLL, o cruzamento das saídas do RESONATOR ao varrer
TILT. Tradução automática produziria texto que **parece** explicação sem
ser, e num instrumento didático isso é pior que não ter texto.

Nomes de módulo, siglas e rótulos de knob ficam como estão em todas as
línguas (OSC, VCA, 1 V/oct, TORQ, SCR): são o vocabulário do modular em
qualquer idioma, e traduzi-los esconderia o que o painel mostra. Um francês
lendo "TORQ" no texto acha o knob; lendo "COUPLE", não.

**O que impede o trabalho de apodrecer.** O medidor entra no `ctest` como
guarda (`--exigir`): acrescentar um widget passa a exigir seus três idiomas
no mesmo incremento. Sem esse cabo, o próximo módulo novo entraria com o
painel em português e nada avisaria — nem o compilador (o `lookupLearn`
cai no português por projeto), nem a interface (a caixa aparece, só na
língua errada).

### Custo de CPU

~70% de um núcleo num patch comum; ~38% é desenho da interface. Ver
`INSTALL.md`, e a tarefa da v0.1.1 em `TAREFAS.md`.

### Windows e macOS nunca foram abertos

A CI prova que constrói, testa e empacota; não prova que abre e soa numa
máquina real. Decisão do autor: publicar assim, com a limitação dita.

---

## Procedimento de correção e retirada

Exigido pelo gate ("procedimento de correção/retirada conhecido"). Vale a
partir da primeira release pública.

### Princípio

**Nada some sem deixar rastro.** Uma versão retirada continua existindo
no histórico e no arquivo; o que muda é que ela deixa de ser oferecida. É
a mesma postura arquivística do resto do RASGO: corrigir é acrescentar
uma correção, não apagar o erro.

### Correção (o caso comum)

1. Registrar o defeito em `TAREFAS.md` com data, sintoma e como foi
   observado — antes de corrigir, pra o relato não ser reescrito pela
   solução.
2. Corrigir, com teste que falhe sem a correção sempre que o defeito for
   testável.
3. Cortar uma versão nova (patch), com nota do que mudou e de quem é
   afetado.
4. Atualizar a página editorial **junto** com a release — o gate exige
   correspondência entre as duas, e uma página que anuncia uma versão que
   não é a oferecida é pior que página desatualizada.

### Retirada (quando a versão não deve continuar em uso)

Usar quando houver risco a equipamento ou audição, problema de licença ou
crédito, ou defeito que corrompa trabalho do usuário.

1. **Despublicar o artefato**, não o histórico: tirar o instalador da
   release e marcá-la como retirada, com o motivo em uma frase.
2. **Dizer o motivo na página** do instrumento, com data. Sem eufemismo:
   quem baixou precisa saber se foi afetado e como verificar.
3. **Dizer o que fazer** — atualizar, ou como reverter. Se houver risco
   de dano a arquivos do usuário, dizer onde eles ficam
   (`~/.local/share/rasgo-modular/`, `~/Music/RasgoModular/`) e o que
   conferir.
4. **Registrar em `TAREFAS.md` e no `HISTORICO_GLOBAL.md`** da família — a
   retirada é fato histórico do projeto, não incidente a esquecer.
5. Publicar a versão corrigida assim que houver, referenciando a retirada.

### Contatos e responsabilidade

Autor e responsável pela decisão de retirada: **Lúcio de Araújo**.

**Canal oficial de contato: `rasgo.instruments@gmail.com`** (confirmado em
21 set. 2026). É por ele que chegam relatos de defeito, questões de
licença ou crédito, e é o endereço que os instaladores já declaram como
mantenedor — `CPACK_PACKAGE_CONTACT` no `.deb`, no `.dmg` e no `.exe`.
Coincidirem não é detalhe: quem recebe um pacote quebrado procura o
contato que está DENTRO dele, não o da página.

### Retenção

Instaladores retirados saem da distribuição mas permanecem no arquivo
local do autor, com o motivo registrado, pra que uma investigação futura
possa reconstruir o que foi publicado e quando.
