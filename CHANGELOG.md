# Rasgo Modular — mudanças / changelog

Formato: uma seção por versão, do mais novo para o mais antigo. Datas em
ISO. Segue a mesma postura do resto do projeto: registra o que **foi
feito**, com as limitações ditas em voz alta, e não o que deveria estar
pronto.

---

## v0.1.17 — 2026-12-06

> **English summary.** Seeds now give every module they place what it needs to
> sound, or leave it out: in an audit of 83 seeds, the share of placed modules
> that did not change the sound went from 32 % to 5.2 %, and seeds with no such
> module from 4 to 46. Seeds open at −23 LUFS (was −26). The MIXER gains a
> STAGE (five ways of moving the channels in the stereo field) with a display
> and a live dot on each PAN knob. STRING reads its pitch and DAMP inputs at
> the moment of each pluck. The same seed number now opens a different patch;
> saved `.rmp` files are unchanged.

- **Seeds: todo módulo do patch soa** (autor: "verifique se todos os módulos
  estão funcionando", "melhore isso, em todas as saídas", "explore o potencial
  dos módulos"). A poda antiga só olhava o grafo; agora `seedPatch` olha a
  vida, saída a saída, com um mapa medido de cada módulo
  (`apps/panel/SeedLife.hpp`, `SeedLifeMap.hpp`, gerado por
  `.local-build/manual-ferramentas/vida_modulos.py` + `gerar_vida.py`):
  - um módulo mudo é **reanimado** com o que já vive na seed: o FILTER filtra a
    voz, o SCOPE e o LISTEN a ouvem, o KEY e o FRONTEIRA ouvem a melodia, o
    TAP e o HARMONY seguem o CLOCK;
  - porta que só age com um knob aberto **abre** quando o cabo chega: FM AMOUNT
    0,05–0,25 (OSC, ADDITIVE, WAVETABLE, PLL), RING 0,2–0,7 (SHAPE), SIDE MIX
    0,4–0,9 (DYNAMICS), SYNC (OSC, FUNCTION), LEVEL 0,3–0,7 no canal do VCA;
  - o ACC do DRUM não recebe mais gatilho esparso (zerava os golpes); o
    EXTERNAL do ACCENT abre quando a entrada ACCENT é usada;
  - o que ainda assim não vive, ou entra numa porta que não muda nada do que
    se ouve, sai do patch (cabos e modulações).
- **Medida** (83 seeds, 30 s, tirar os cabos de cada módulo): módulos sem
  mudar o som 32 % → 15 % (594 de 1847 → 241 de 1615); seeds sem nenhum 4 →
  24; nas seeds grandes (22+ módulos) 40 % → 21 %. Nenhum clipping (pico 0,54
  na saída, 0,89 no MIXER). O que sobra é sobretudo modulação fraca ou lenta.
  SAMPLER, SWIRL e VCA4 deixaram de aparecer: antes só apareciam mortos.
- **Testes:** `test_seed_life` (mapa confere com os módulos; régua de 12
  seeds, teto 15 %, medida 13,6 %); `test_seed_quality` passa. Suíte: 140.
- **Seeds, segunda rodada (5/12, autor: "avance"):** a vida olhava se o sinal
  ENTRA num módulo; agora olha também, de trás pra frente a partir do
  barramento, se o que SAI dele chega ao som. Uma corrente que termina numa
  porta sem efeito (o RESET do ADDITIVE, um FM com FM AMOUNT em 0, o PAN de
  um canal vazio do MIXER) sai inteira — na seed 4310417757982941984,
  SCOPE→FORMANT→TAPE→INTERFERENCE→ADDITIVE.reset. O ACC do DRUM só fica
  quando vem do ACCENT: uma CV bipolar (DRIFT, TURING) zerava os golpes
  metade do tempo (seed 5927432802200630593, DRUM mudo). Medida cabo a cabo
  em 40 seeds (`manual-ferramentas/ligacoes_inertes.py`,
  `ligacoes_inertes_5dez.jsonl`): 187 de 903 ligações não mudavam o som.
  Régua da vida 13,6 % → 11,1 % (teto baixou para 13 %); auditoria de 83
  seeds (30 s): 15,0 % → 13,7 % (218 de 1590), sem clipping (pico 0,54). Ficam, para a escuta do autor, as modulações
  fracas: reset no mesmo instante do clock (LOGIC, SEQUENCE, MARKOV), CV que
  o QUANTIZER absorve (SCALE, TRANSPOSE, RANGE), o KICK do SPRING.
- **Seeds, terceira rodada (6/12, autor "corrija os furos técnicos"; "faça
  o 2b"):**
  - a voz pelo SUB fica em ≥ 30 Hz (era 10 Hz na seed 3341217161504443168:
    40 Hz ÷ 4) — SUBD 2 e, se preciso, a oitava de cima do OSC; o par de OSC
    pelo SUB vira o intervalo para cima;
  - passa-alta/banda do FILTER na voz com o corte a poucos harmônicos da
    nota (≤ 6× a fundamental na alta, 12× na banda; a seed 3341 tinha 5 kHz
    sobre um sub de 10 Hz e a voz sumia);
  - mapa de vida: a CAPTURA do WAVETABLE sem GRAB não age; os cantos do
    PLANAR só entram no OUT (X'/Y' são a posição); as entradas do SWITCH não
    movem o STEP (lidos no DSP);
  - portas fracas (2b): 24 entradas que, cortadas uma a uma em 53 seeds ×
    30 s num módulo vivo, não mudaram o som em 2/3 ou mais das vezes (KICK
    do SPRING, SCALE do QUANTIZER, resets de SEASON/TRIGSEQ/POLYGON/ARP/
    BLEFE/PHRASE/TAP/STAGES, GATE e SLIDE do GLIDE, QUENCH do MAGNET, CATCH
    do PREDATOR, NUDGE do ORBIT…) e 8 saídas de evento raro (COLLAPSE do
    COHERENCE, CHANGED do KEY, CONJ do ORBIT, FLIP do PENDULUM, FAIL do
    SUPPLY, ALIGN do ECLIPSE, MID/HIGH HIT do LISTEN) deixam de ser ligadas
    (`ligacoes_inertes_6dez.jsonl`).
  Auditoria de 83 seeds (30 s): 13,7 % → **9,5 %** de módulos sem mudar o
  som (141 de 1490; 30 seeds sem nenhum); sem clipping; 94 tipos (o FUNCTION
  saiu da amostra); 18,0 módulos por seed (era 19,2). Régua da vida 11,1 % →
  9,9 %. O nível (MASTER) ficou como está: o alvo de −26 LUFS é decisão do
  autor (`SeedBalance.hpp`).
  Depois, das seeds do autor: o STAGES com LOOP desligado e sem cabo no
  GATE passa a correr livre (o padrão do módulo; ficava parado para
  sempre, seed 12181866691238665008); o GESTO do PLANAR sem CV em X/Y e
  sem DRIFT não age; as demandas D2–D4 do SUPPLY (perto de zero) deixam de
  ser ligadas.
- **Seeds, quarta rodada (6/12, autor "avance nas suas sugestões"; "siga o
  caminho 1"):**
  - profundidade do passeio: um cabo novo só entra num módulo a no máximo
    2 elos do que já soava (`kSeedMaxWalkDepth` = 3); cadeias longas
    diluíam a modulação;
  - nível inicial: o alvo do SeedBalance sobe de −26 para **−23 LUFS**
    (EBU R128); o teto de pico de −6 dBFS continua valendo;
  - FORM: as cópias de voz (STRING/MATTER) seguem o arco pela metade
    (SEG 0,5) e não somem nos 30 s iniciais;
  - portas fracas: LOAD do SUPPLY, RESET do ABACUS, TAP do TAP; saídas
    raras: SURPRISE do COHERENCE, EOC/STEP do STAGES, CARRY do ABACUS,
    CLOCK/LOCKED do TAP, SPEED do MOUSSE, DUSK do SEASON, BETRAYAL do BLEFE.
  Auditoria de 83 seeds (30 s, antes das duas últimas saídas raras):
  9,5 % → **6,8 %** de módulos sem mudar o som (98 de 1435; 6,0 % com a
  régua deslocada pelos 3 dB de nível); 41 seeds sem nenhum (eram 30);
  17,3 módulos por seed (máx. 30, era 34); sem clipping; RMS mediano
  −28,2 → −25,2 dBFS (`auditoria_seeds_6dez_caminho1.jsonl`); régua da vida 8,3 % → 6,7 %.
- **A corda (6/12, autor "faça o 1 com um pouco do 2"; "faça a sua
  sugestão"):**
  - STRING: FRQ (1V/O) e DMP são lidos também no instante de cada pinçada
    — a nota nasce com a altura e o abafamento daquele momento (antes,
    uma pinçada no meio do bloco usava os valores de até um bloco atrás);
    o uso contínuo (ENVELOPE no DMP) segue igual;
  - seeds: o canal do MIXER que recebe uma corda (direto ou pelo FORM),
    fora a voz principal, ganha +8 dB até 0 dB — a corda pinçada tem fator
    de crista de ~26 dB e sumia ao lado das outras vozes; o DAMPING das
    cordas de apoio fica em 0,2–0,55 (era até 0,65–0,7);
  - seeds: em ~60 % das que têm TURING no relógio, o CV2 do TURING entra
    no DMP da corda com ganho 0,12 — cada nota com um abafamento; o DMP
    sai da lista de entradas fracas.
  Nas 26 seeds da auditoria com corda: cordas sem mudar o som 13 → 7,
  módulos sem mudar o som 42 → 37 (de 519), sem clipping
  (`auditoria_seeds_6dez_corda_dmp.jsonl`); régua da vida 6,7 % → 5,8 %.
- **Seeds ouvidas pelo autor (6/12, noite):** quatro furos técnicos
  - o passeio não liga no RESET do LOGIC (um gatilho mais rápido que a
    divisão zerava a contagem; na seed 5556938585949004919 a cadeia
    LOGIC→MARKOV→BLEFE→MATTER ficava parada e o MATTER mudo);
  - SWITCH: em DIR 1→N, ou sem ADDR e sem CLOCK (ou no modo 3), só o A
    passa — B/C/D deixam de contar como vivos;
  - MULT: com o IN2 ligado, O3/O4 seguem o IN2 e o IN só chega a O1/O2;
  - CV lento numa entrada de gatilho (SEASON; ORBIT e DRIFT contínuos) não
    conta como ligação (YEAR no CLOCK do CELL, DIST no RESEED do CHAOS,
    LIGHT no RESET do MARKOV).
  8 seeds do autor: 5556938585949004919 de 5 módulos mortos para 0; o que
  sobra é modulação fraca (−60 a −76 dB) e eventos raros. Régua da vida
  5,3 %. Web atualizada na prova local.
  Por fim (medida cabo a cabo filtrada, 30 seeds,
  `ligacoes_inertes_6dez_filtro.jsonl`): o COMP do VERSUS entra nas saídas
  raras, e um CV lento no TRANSPOSE/ROOT do QUANTIZER (que arredondam a
  semitons) deixa de contar. **Auditoria final de 83 seeds:** 5,2 % de
  módulos sem mudar o som (74 de 1433; eram 32 % antes de 5/12), 46 seeds
  sem nenhum, sem clipping (pico máximo −5,7 dBFS), RMS mediano −25,2 dBFS
  (`auditoria_seeds_6dez_final.jsonl`). Suíte 140/140, LV2 ok.
- **MIXER: onde cada canal está agora** (5/12, autor: "preciso de uma
  referência da direção em que canal está tocando em tempo real"; "faça o
  visor e o ponto nos knobs"). App e web juntos:
  - o visor do PALCO usa a escala inteira do PAN (−1..+1; era ±0,55, e o
    PENDULUM levava o canal além da borda), com as bordas E/D (L/R, G/D, I/D
    nas outras línguas, `stageLeft`/`stageRight` em `UiLanguage.hpp`) e o
    número de cada canal sobre o ponto (era sem texto, 10/11);
  - na borda de cada knob PAN, um ponto na cor do canal mostra o lugar de
    agora (palco ou entradas P1–P4); o ponteiro continua a ser a CASA, que a
    mão ajusta. O ponto some com o canal em silêncio ou parado na casa.
  Conferido na prévia da página (Chrome isolado, seed 340530, PÊNDULO, pt e
  en). O plugin VCV não leva o MIXER (o Rack tem o seu).
  Textos (6/12, autor "avance nas correções"): o guia público do MIXER
  (`website/guia/{pt,en,fr,es}/MIXER.md`) ganhou o palco (os cinco modos,
  a casa, o móbile, o visor e o ponto), MODO/VELOC/ABERT, as entradas
  P1–P4 e FRASE e um passo no "Experimente"; o guia técnico
  (`guia/16_mixer.md`) descreve o visor atual (no alto, E/D, número) e o
  ponto no PAN; a LEARN do PAN dos 4 canais diz casa + ponto nas 4 línguas
  (`LearnCatalog.hpp`; `OUT.json` e `LearnWidgetI18n.hpp` com o mesmo
  texto, à mão, sem rodar o `gerar.py`). `checar_guia.py` sem queixa do
  MIXER; testes da LEARN passam.
- **`SignalGraph`:** `disconnectParameterLinks`, `disconnectParameterLinksFrom`,
  `parameterLinkCount`, `parameterLink` (leitura e remoção de modulações).
- **A mesma seed abre outro patch.** Os `.rmp` salvos não mudam.

---

## v0.1.16 — 2026-12-01

> **English summary.** Sound changes in three modules, so saved patches that
> use them will sound different: STRING (POS now selects the plucking point;
> DRIVE is an amplifier after the string, and the note dies away), SPRING (TENS
> also changes the colour; unchanged at the middle) and RESONATOR (the attack of
> a sound at IN becomes a mallet). Corrected LEARN texts in four languages. The
> browser page now works on phones and tablets.

- **STRING, DRIVE:** vira um amplificador depois da corda, e alonga a nota.
  Antes, qualquer DRIVE deixava a nota sem fim. Em 0, o som é o mesmo.
- **SPRING:** TENS muda também a cor da mola (esticada clareia, frouxa
  escurece); no meio, o som é o mesmo.
- **RESONATOR:** o ataque de um som em IN vira maço e acende MID e HIGH.
- **STRING: POS age de verdade.** O golpe passa pelo pente da posição, dando a
  volta no laço; antes o knob quase não mudava o som. Patches e seeds com
  STRING mudam um pouco (até +2 dB de pico).
- **Página de tocar no celular e no tablet** (`apps/web/movel.js`): vista
  geral, um módulo por vez, cabos por toque, lista em gaveta, motor que para
  em ESPERA. No computador, o layout é o mesmo.
- **ESPERA no navegador**: as caudas do MASTER terminam em zero
  (`OutputStage::flushTails`). Sem FTZ, em silêncio, o custo do patch ia de
  19% a 54% de um núcleo. O som é o mesmo.

## v0.1.15 — 2026-11-29

> **English summary.** Fixes a v0.1.14 defect in the application and the DAW
> plugins: the output plate covered the output jacks and their names. New:
> attenuverter marks on bipolar knobs, double-click returns a control to its
> default (with UNDO), Shift while dragging is a fine adjustment, and a small
> box under the control shows its value while you turn it.

- **Corrigido (app e plugins de DAW):** a placa das saídas, na v0.1.14,
  cobria os jacks e os nomes das saídas; volta para trás deles.
- **Atenuverters** (28/11, aprovado): nos 93 knobs de faixa simétrica em
  torno de zero, "−" e "+" nas pontas e o arco do zero ao ponteiro.
- **Duplo clique** num knob ou slider volta ao valor padrão, com DESFAZ, e
  **Shift no arrasto** é ajuste fino, quatro vezes mais lento (29/11,
  aprovado). App e página; o VCV já fazia. Texto no tutorial, nas quatro
  línguas. Teste na página: `apps/web/testes/teste_gestos.mjs`. No app, o
  duplo clique foi testado e aprovado pelo autor (29/11).
- **Caixa do valor** (29/11, pedido do autor): enquanto se gira um knob ou
  slider, uma caixa embaixo dele mostra o valor com a unidade. App e página,
  com o mesmo texto (`ui/ValueTip.hpp`); no VCV é a dica do Rack.
- O visor do MASTER, no app, mostra os dB inteiros.
- VIA e SUPPLY mais espaçados (para o VCV). Cabeçalho da página numa linha.

## v0.1.14 — 2026-11-28

> **English summary.** The panels were reviewed one by one: each module now
> has a form tied to its concept (a pair of large knobs, a larger central
> knob or vertical sliders), outputs sit on a lighter plate with a
> green/red light beside each one, the main control has a light body, and
> several displays draw the signal in a new way (phosphor, circle, spectral
> relief, phase portrait, needle meter). The orange accent is now silver.
> VCA4 gets CHAIN and MXCV inputs. In the browser, recording no longer
> freezes the animations. The website shows technical data for every module.

**Resumo.** Painéis revistos um a um, com forma própria por conceito; placa e
luz nas saídas; controle principal claro; visores novos; acento prata; VCA4
com CHAIN e MXCV; dados técnicos no site. Detalhe abaixo.


- **Frente de acabamento ("human polish"), 26/11** — tudo de regras únicas em
  `src/ui/`, no app (e plugin de DAW) e na página; o plugin VCV recebe na
  próxima regeração:
  - **área de saídas**: as saídas numa placa mais clara (`ui::outputPlates`);
  - **luzes** nas saídas: LED verde (positivo) / vermelho (negativo), brilho
    pela amplitude, pico guardado entre quadros (`ui/OutputLights.hpp`);
  - **controle principal** de 87 módulos com corpo claro, ponteiro escuro e
    escala de 11 marcas (`ui/PrimaryControl.hpp`; módulos simétricos sem);
  - **margem de baixo**: a última fileira de jacks em 110 mm em 90 dos 105
    módulos (`ui::centerPanel`); **visores** de largura cheia todos a 2,5 mm
    das laterais e 6 mm do topo;
  - **MATRIX** com as células na cor da família;
  - **painéis revistos** (colunas pelo centro, knobs e jacks nas mesmas
    colunas, saída no centro): NOISE (10 HP), MATTER e STRING (11 HP),
    OPERATOR (13), PLL (14), SPECTRA e FORMANT (10), SIGNAL-IN, VCA4;
  - **VCA4**: entradas novas **CHAIN** (áudio somado à mistura, encadeia dois
    VCA4) e **MXCV** (CV do ganho da mistura), na coluna do MIX;
  - **visores com desenho próprio** (27/11, OK do autor): fósforo no SCOPE,
    polar nos ciclos (POLYGON, ORBIT, EPICYCLE, SEASON), relevo de espectros
    (SPECTRA, VOCODER), retrato de fase (CHAOS, DRIFT), VU de ponteiro no
    MASTER; os moduladores guardam ~4 s de histórico para o desenho;
  - **pares de 12 mm** ligados ao conceito: CRUSH (RATE+BITS), TAPE
    (SPEED+WEAR), DYNAMICS (THRES+RATIO), SHAPE (FOLD+WRAP);
  - herói em FILTER (CUT), CLOCK, SHIFTER, ARP, CELL, BUDGET e FORM; par em SPACE,
    TEMPO, VOLTA, HARMONY e ACCENT (82 de 105 com forma própria);
  - **personalização completa**: os 16 módulos que faltavam ganharam
    forma própria (herói em BOUNCE, SWIRL, PRISM, TURNTABLE, FORMANT; par
    em PENDULUM, DRIFT, PREDATOR, MOUSSE, APOCRIFO, LOOPER, SAMPLER, LPG,
    VOCODER, SUPPLY; sliders no REFRACT); as 11 pendências do teste de
    layout corrigidas (nomes de 5 letras: CYCLE, DERIV, PASSO, RUBAT,
    BRILH, FALAN, PROB);
  - **site — dados técnicos de cada módulo** (pedido do autor): em cada
    módulo do guia, nas quatro línguas, uma ficha que abre no clique, com a
    largura do painel, cada entrada e saída com o tipo e a tensão no VCV
    Rack (±5 V, 0–10 V, 1 V/oct), cada controle com faixa e valor padrão, e
    a polifonia no Rack. Tudo lido do motor (`--despejar-modulos`);
  - **site — imagens novas** dos 105 painéis e do rack, no visual de 28/11;
  - **site**: a página de tocar no navegador atualizada com tudo acima, e
    uma seção "Tocar no navegador" nas quatro línguas (o que funciona lá:
    105 módulos, REC, salvar, MIDI, microfone); a pílula do topo diz
    "toque no navegador ou baixe";
  - o teste de layout audita o **catálogo inteiro** (a lista à mão tinha
    parado de crescer); 11 módulos com achados ficam como pendentes até o
    próximo lote;
  - ORBIT com herói; EPICYCLE e SEASON em par (SEASON com as legendas das
    saídas separadas);
  - FRONTEIRA com herói; STAGES com sliders; ABACUS em par; paleta com o
    nome sob o mouse na cor da família;
  - MEMORY, PRESSURE e SWARM em par; CUT-UP com herói;
  - PLANAR e MARKOV em par; COHERENCE com herói; destaque do módulo
    (paleta, arrasto) em anel prata com halo;
  - SPRING com três sliders (as molas do tanque); LENS com herói FOCUS;
    HALL em par SIZE+DECAY;
  - TURING com herói LOCK; ECLIPSE e INTERFERENCE em par;
  - **o acento laranja saiu de vez**: paleta, LEARN, banco de escalas,
    cabos e realces usam o prata; FUNCTION com herói, MAGNET em par, SH
    com os dois canais espelhados;
  - **cabeçalho todo em prata** (27/11, autor), no app e na página: botões
    ligados, realce de clique, botão de tocar, foco do teclado e campo da
    seed (antes só VARIA, RACK e ABRE); o REC segue vermelho ao gravar;
  - página: a montagem dos arquivos do REC (WAV, versão de entrega a
    -14 LUFS) passou para um Worker; antes as animações travavam alguns
    segundos depois de parar a gravação (~3,6 s por 30 s de tomada);
  - GLIDE com **sliders** de subida e descida; WASP e ELASTIC em par;
    RESONATOR com herói;
  - **NOISE**: RATE e SLEW (o par do sorteio) em 12 mm; placa das saídas
    com margem em volta da luz;
  - **arquétipo FONTE**: knob herói de 14 mm no centro (RUNGLER com dois);
    FORM em 18 HP; lotes 2–5 da revisão de painéis;
  - página: a leitura "módulos · cabos" desceu para a faixa de créditos (o
    cabeçalho quebrava em duas linhas ao começar o som).
- **Painéis centrados, com margem lateral e knobs médios** (26/11, autor):
  o conteúdo de cada módulo fica centrado (antes 46 dos 105 tinham uma
  lateral maior que a outra); knobs a 3 mm da borda; na vista normal, uma
  fileira de knobs passa a 10 mm quando cabe inteira. A marca RASGO tem a
  mesma regra, em mm, no app e no navegador. Regras em `src/ui/`.
- **Cabos a 50% de opacidade** (25/11, decisão do autor; a mesma do VCV
  Rack): os painéis ficam legíveis por baixo do cabeamento; o cabo sob o
  mouse e o do inspetor continuam opacos. App e navegador, de uma regra só
  (`src/ui/CableGeometry.hpp`).
- **COMPACTO**, botão novo no cabeçalho, ao lado do RACK (25/11): a vista
  compacta dos painéis — módulos mais estreitos, fileiras mais próximas,
  knobs maiores onde há espaço; nada encolhe e o som não muda. As regras são
  as do plugin VCV, agora em `src/ui/CompactPanel.hpp`, lidas pelo app (e o
  plugin de DAW) e pelo navegador. A escolha fica guardada.
- **Rack completo no navegador** (`apps/web/`, F1–F4b, 24–25/11): o rack da
  seed tocável com a mão, cabos e inspetor, visores, cabeçalho do app,
  paleta, banco de escalas, LEARN, os 4 idiomas, TUTORIAL e SOBRE. Plano e
  estado em `dossies/ESTUDO_outras_plataformas.md` §6.

- **VARIA no protótipo do navegador** (25/11, `apps/web/`): a mão caótica
  toca também no motor em WebAssembly, no mesmo caminho do app; botão VARIA
  e intensidade na página de teste. Conferido no Node (três seeds, 30 s,
  sem clip); sem teste do autor num navegador ainda.

- **Audio Unit no macOS** (24/11, dossiê `ESTUDO_outras_plataformas.md`, item
  1): o plugin passa a sair também como AU (instrumento, `aumu RsMd Rsgo`),
  para Logic, GarageBand e MainStage. A CI valida com o `auval` da Apple e
  põe o `.component` no zip do plugin para macOS. Sem teste em Mac real.

- **Os módulos como plugins LV2** (24/11, dossiê de outras plataformas,
  itens 3 e 4): o bundle `rasgo-modular.lv2`, com **100 plugins**, um por
  módulo ("Rasgo FILTER", "Rasgo TAPE"…), sem JUCE e sem janela: os
  parâmetros aparecem como controles do hospedeiro. Mesmo DSP do app, em
  blocos de 16 amostras; todas as portas são de áudio, nos valores do Rasgo.
  Base para o MOD, o Raspberry Pi e o Zynthian. Teste
  `rasgo_modular_lv2_tests` (carrega o .so como um hospedeiro, roda os 100,
  o OSC soa sozinho); o lilv valida os 100. Vai no pacote do plugin para
  Linux. Sem teste do autor ainda.

- **Ícone e favicon em prata** (24/11, autor): o monograma do app (Linux,
  Windows, macOS) e os favicons do site passam do laranja ao prata do visual
  novo.

## v0.1.13 — 2026-11-24

> **English summary.** The **VST3/LV2 plugin** now ships as its own download
> for Windows, macOS and Linux, next to the application packages, which stay
> the same. A **new look** for the panels, all drawn by the project: family
> colour stripe in a gradient, knobs with a silver reflection, silver
> pointers and latched buttons, sliders and displays in the family colour,
> the RASGO wordmark at the base of every module. COMPARADOR is renamed
> **VERSUS**. The modules also exist as a **VCV Rack 2 plugin**
> (`rasgo-modular-vcv`).

**Resumo.** O **plugin VST3/LV2** passa a ter download próprio para Windows,
macOS e Linux, ao lado dos pacotes do aplicativo, que continuam iguais.
**Visual novo** dos painéis, todo desenhado pelo projeto. COMPARADOR vira
**VERSUS**. Os módulos também existem como **plugin do VCV Rack 2**.

- **Plugin nos downloads** (24/11, autor: "prepare a v0.1.13 com o plugin"):
  a CI compila o VST3 nos três sistemas (e o LV2 no Linux), carrega-o num
  hospedeiro de teste (`tools/plugin_check.cpp`: soa ao ser inserido, o
  estado volta igual) e anexa à release
  `rasgo-modular-plugin-<versão>-{windows-x64.zip, macos-universal.zip,
  linux-x86_64.tar.gz}`. macOS: Universal 2, assinatura ad-hoc. Instalação
  no INSTALL ("Plugin VST3 e LV2") e no site. Testado pelo autor no Linux
  (Ardour 8.4); Windows e macOS só na CI.
- **Visual novo** (24/11, decidido com o autor, peça por peça): faixa da
  família em degradê; knobs com volume, reflexo e ponteiro prata; pega prata
  nos sliders, com o preenchimento na cor da família; botões ligados em
  prata; visores na cor da família; wordmark RASGO na base de cada módulo,
  em prata; os jacks continuam sem arruela. No cabeçalho, logo, VARIA, RACK
  e ABRE em prata; na coluna lateral, os títulos das famílias na cor de cada
  uma; títulos do LEARN, do tutorial e do sobre em prata. Rótulos de botão
  que não cabem à direita vão para baixo, e rótulos perto da borda
  deslizam para dentro (nada encosta nem é cortado). BLEFE, BUDGET e VERSUS:
  a fileira de jacks de baixo subiu 2 mm, para o wordmark.

- **Plugin do VCV Rack** (24/11): 100 módulos do Rasgo Modular como plugin do
  VCV Rack 2, em repositório próprio
  (`github.com/lucioaraujo/rasgo-modular-vcv`, GPL-3.0-or-later), com o mesmo
  DSP, dicas do LEARN em inglês, manual, créditos e polifonia, com o
  `.vcvplugin` para baixar no próprio repositório; pedido aberto na VCV
  Library (o Cardinal recusou). Página de Instalação e INSTALL
  ("Com outros programas") e README citam o plugin.
- **COMPARADOR passa a se chamar VERSUS** (24/11, autor: "mude o comparador
  para versus"): o módulo, o painel, o LEARN nas 4 línguas, os guias e a
  imagem do site. Patches salvos com COMPARADOR continuam abrindo (o nome
  antigo é apelido no catálogo) e, ao salvar, passam a gravar VERSUS. As
  seeds não mudam.

## v0.1.12 — 2026-11-24

**Resumo.** De 88 a **105 módulos**, com 17 novos (os doze de 20/11,
POLY-IN, SUM, FORM, TEMPO e VOLTA). A peça ganha forma (FORM e TEMPO, e o
tamanho da seed: camerístico, médio, orquestral, com cópias de vozes); o
QUANTIZER ganha a máquina de escalas e o banco de 2576 escalas do Trioio; o
Modular segue o MIDI clock de uma DAW, reparte um teclado em vozes e grava
as notas em `.mid`. Os módulos novos entram no rack da seed e ganham papéis
nela, então **as seeds mudam**. Patches salvos continuam abrindo iguais.

- **Parâmetros sem trava** (20/11, etapa 1 do plugin): o valor de cada
  parâmetro e a base da modulação passam a ser atômicos (`RtFloat`); girar
  knobs e o VARIA não disputam mais o grafo com o áudio. As edições de
  estrutura (cabos, módulos) continuam sob o lock.
- **Plugin VST3 e LV2, experimental** (20–21/11): o mesmo instrumento dentro
  de uma DAW, no Linux, testado no Ardour 8.4 (VST3 e LV2): estado salvo no
  projeto, transporte da DAW como MIDI clock no SIGNAL-IN, automação de
  VARIA (ligado, intensidade) e Master. **Não vai nos pacotes desta
  versão**: constrói-se a partir do código (`-DRASGO_MODULAR_BUILD_PLUGIN=ON`,
  ver `DESENVOLVIMENTO.md`). No Infinite 2.0.0, abrir a janela do plugin
  derruba o host (defeito registrado do lado dele).
- **Linha de comando** `rasgo_modular_cli` (21/11, a partir do código):
  `render` (uma seed em WAV, sem placa de som), `render-patch`, `validate`,
  `info` (módulos, portas e parâmetros) e `demo-patch` (o patch das imagens
  de painel do site).
- **Site:** imagens de painel dos 105 módulos num só padrão (escala, cinza
  dos rótulos, painéis atuais), guias novos e atualizados nas 4 línguas,
  tutorial com o SIGNAL-IN/POLY-IN, o tamanho da seed e o SUM.

- **SIGNAL-IN segue o MIDI clock** (20/11, pedido do autor: "para que
  funcione com outros softwares"). Saídas novas CLK (na divisão DIV), RUN e
  RST: CLK no EXT do CLOCK e RST no RST do CLOCK, e o patch segue o
  andamento e o "um" de uma DAW ou máquina. Os pulsos saem pelo carimbo de
  tempo de cada mensagem e um filtro DLL (o do JACK), sem o tremor dos
  blocos de áudio. O MIDI de fora passa por um anel próprio e não se perde
  mais quando a interface está com o grafo. O painel do SIGNAL-IN passa de
  6 para 8 HP. Patches e seeds antigos iguais.
- **REC grava as notas em .mid** (23/11, pendência do dossiê 38): com um
  NOTE-OUT no caminho, a tomada sai também como `rec-….mid` (uma trilha por
  NOTE-OUT, 0 V = dó central, microtons por pitch bend, andamento do
  CLOCK), para abrir numa DAW ou num editor de partitura.
- **Banco de escalas do Trioio no QUANTIZER** (23/11, opção A da proposta):
  SCALE ganha a posição BANCO, com as 2576 escalas do Trioio (gêneros
  gregos, temperamentos, maqam, rāgas, gamelão, EDO, MOS…), cada uma com a
  fonte citada. Clicar no visor abre o navegador (famílias, busca, graus em
  cents, régua); o visor mostra o nome da escala. Patches e seeds iguais.
- **Seeds orquestrais com cópias de vozes** (23/11, proposta §3.1): os
  canais vazios do MIXER recebem uma STRING ou um MATTER livre do rack,
  pinçado pelo CLOCK e seguindo a altura do QUANTIZER — a primeira cópia
  uma oitava abaixo (o baixo), as outras uma acima. Orquestrais com 4 vozes:
  13 → 56 de 69 (em 400 seeds). As seeds camerísticas e médias não mudam.
- **ELASTIC sem DRUM** (23/11): quando a seed não tem DRUM, a corda de
  massas pode entrar como voz pinçada pelo euclidiano do CLOCK, num canal
  livre. Presença ligada ao som: 3 → 6,75 % das seeds.
- **Papéis dos módulos novos na seed** (21/11, "ok para suas
  recomendações"): 14 papéis (voz estocástica, coração, corpo elástico,
  lente, fita, gás, raio, franjas, ecologia, cardume, eclipse, estação,
  volta, duas mãos) e o **tamanho** da seed — camerístico, médio,
  orquestral; nas orquestrais, as vozes passam pelo FORM e o CLOCK pelo
  TEMPO. As fontes e os processadores novos aparecem ligados ao som em 29 %
  das seeds (eram 14 %). **As seeds mudam.**
- **FORM** (#105, MODULATE) e **TEMPO** (#106, TIME), da proposta "forma e
  andamento" (21/11, "pode implementar"): a dinâmica da forma (um mixer que
  conduz pelo arco da peça, em cinco gramáticas, com respiração, subito e
  morendo; ganho ≤ 0 dB) e o andamento que respira (salto nas seções,
  accelerando, arco de frase, rubato, fermata e o ritardando do corredor que
  para). Fora da seed e do VARIA. **CLOCK** ganha a entrada **RATE** (1 V =
  ×2), para o TEMPO.
- **VOLTA** (#107, TIME; 21/11, "turing reversível, módulo irmão"): o laço
  que volta — MUT e ERODE em ordem fixa por passo, MEM protege, NEW troca a
  base; voltar o knob devolve o laço exato.
- **QUANTIZER: a máquina de escalas** (21/11): escala B e MRPH (knob e CV),
  os graus deslizando de A a B por microtons. MRPH 0 = como antes.
- **SUM** (#104, ROUTE; 21/11, auditoria 2): soma de sinais — quatro
  entradas com atenuversor, offset, SUM, INV e AVG, saturação suave
  opcional. O fan-in explícito que o núcleo pressupunha; o MULT fica como
  está.
- **VCA4 com SAT** (21/11): a saturação OTA do VCA em cada canal (núcleo
  comum em `OtaSat.hpp`). Em 0, o VCA4 soa como antes; o VCA não mudou.
- **Licença dupla dos módulos** (20/11, decisão do autor): `src/dsp/` e
  `src/core/` são oferecidos também sob **GPL-3.0-or-later**, para o VCV Rack
  e o Cardinal; o instrumento continua AGPL-3.0-or-later. `LICENSING.md` (pt,
  en) explica o que vale para cada parte, por que é seguro e o que muda;
  `LICENSE.GPL-3.0` traz o texto. README (4 línguas), créditos e rodapé do
  site (4 línguas) dizem o mesmo.
- **Maestruc** (20/11): o Modular passa a seguir o **andamento comum** (o BPM
  do CLOCK, como o knob) e a dizê-lo no estado; manda a **carga** do áudio e
  os blocos perdidos (`load`), e **acontecimentos** da saída (`ataque`, e
  `silencio` depois de 2 s quieto); o **orçamento** (`budget`) só desenha a
  tela com menos quadros (30, 15, 8) — o som e o VARIA não mudam.
- **POLY-IN** (#103, SOURCE; 20/11, pedido do autor: "as polifonias";
  "ok"): o MIDI de um teclado ou de uma DAW repartido em até 4 vozes
  (altura, gate, velocidade), em ROTA, MESMA ou ALTURA, com roubo da mais
  antiga, pedal e bend. Com as cópias de OSC e ENVELOPE, o patch toca
  acordes. Só MIDI: não pede o microfone. No rack da seed, mas a seed não o
  cabeia; como todo módulo novo, **as seeds mudam**.
- **Página de Instalação e INSTALL.md: "Com outros programas"** (4 línguas
  no site, pt/en no INSTALL): áudio por PipeWire/JACK, BlackHole ou
  VB-Cable; notas; o andamento da DAW pelo MIDI clock; portas MIDI entre
  programas.
- **Doze módulos novos** (aprovados pelo autor em 9/11, "aprovo todos";
  criados em 20/11, "crie todos os módulos novos pendentes"). Cada um tem DSP,
  teste próprio, LEARN nos 4 idiomas, dossiê, guia e página no site:
  - **PRESSURE** (#91, MODULATE): gás numa caixa. Os choques no pistão viram
    gates, a pressão vira CV, e comprimir aquece o gás.
  - **ELASTIC** (#92, TRANSFORM): massas e molas que o som faz vibrar.
  - **REFRACT** (#93, MODULATE): um raio que atravessa quatro camadas (Snell),
    com pulso na reflexão total.
  - **INTERFERENCE** (#94, TIME): as franjas de Young, o moiré e a coerência
    parcial.
  - **LENS** (#95, SPACE): foco e desfoque do espectro, com profundidade de
    campo. Com BLUR 0, é transparente.
  - **TAPE** (#96, TRANSFORM): a fita magnética (saturação, cabeça, wow,
    flutter, chiado). WEAR gasta a fita.
  - **PREDATOR** (#97, MODULATE): Lotka–Volterra, do Aquorbium, com
    capturas, fugas e um cânone que fecha em stretto.
  - **SWARM** (#98, TIME): o cardume de Kuramoto, da heterofonia à
    homorritmia.
  - **ECLIPSE** (#99, TIME): os meses sinódico e dracônico do Asterismus. Dá
    46 eclipses por Saros, e 98 % voltam.
  - **SEASON** (#100, TIME): dia, noite e estação pela altura real do Sol,
    com o modo e o andamento de cada estação.
  - **GENDYN** (#101, SOURCE): a síntese estocástica de Xenakis, do Studio.
  - **RUNGLER** (#102, SOURCE): o coração do Benjolin de Rob Hordijk.
- **Seed: papéis dos módulos novos da v0.1.8** (decisão do autor, 11/11):
  INTERPRET, RELATE, POLYGON, MAGNET, EPICYCLE, VIA e CUT-UP. Entram no
  máximo dois por seed. A poda do processador sem entrada fica de fora, para
  escuta separada.
- **Visor do KEY** (decisão do autor, 11/11: "faça na próxima versão"):
  - o nome do tom aparece grande, com a nota que soa agora ao lado ("Dm · A");
  - a barra da nota atual ganha contorno, separada da tônica.

## v0.1.11 — 2026-11-17

- **Fechar o app logo depois do REC não corta mais a versão de entrega**:
  o `.streaming.wav` termina antes de o app sair. Antes, o pool de fios só
  esperava 5 s e depois o matava à força.

## v0.1.10 — 2026-11-17

- **Versão de entrega a −14 LUFS** (saida-ref 1.1, a saída técnica comum
  da família): ao lado de cada gravação, `.streaming.wav` (−14 LUFS, true
  peak ≤ −1 dBTP, PCM 24, sem dither como a tomada (ver `WavWriter.hpp`)) e um `.txt` com as medidas, feitos
  offline num fio próprio. O som ao vivo e a gravação crua não mudam. Guarda
  de dinâmica: o limitador nunca tira mais de 6 dB; uma gravação dinâmica
  demais fica abaixo de −14 e o `.txt` diz por quê.
  Feita da tomada pós-safety, que o REC já tem na memória.

## v0.1.9 — 2026-11-16

- **Receptor do Maestruc** (o regente da família RASGO, protocolo
  `maestruc.link/1`, OSC só na máquina local): com `./run --maestruc`
  (`RASGO_MAESTRUC=1`), o Maestruc troca a seed com o app aberto (o mesmo
  caminho de digitar no campo SEED, com desfazer), põe em repouso e tira
  dele (o botão de repouso: cala o MASTER, o patch segue) e lê o estado.
  Desligado por padrão: sem a opção, nada muda. Andamento comum responde
  "capacidade ausente" (cada CLOCK do patch tem o seu). Cópia de
  `MAESTRUC/receptor/MaestrucLink.h`; módulo `juce_osc` no app.
- **Ponte de som para o Maestruc** (Windows, macOS e Linux, sem driver de
  áudio virtual): com `--maestruc`, a mistura do MASTER vai ao Maestruc por um
  arquivo de memória compartilhada que só o usuário lê; enquanto o Maestruc
  lê, o Modular cala a própria saída (o som não sai em dobro) e, se o
  Maestruc fecha ou para, volta a tocar sozinho em cerca de meio segundo.
  Gravações do app iguais. Pontes deixadas por um instrumento fechado à força
  são apagadas na abertura seguinte. Cópia de `MAESTRUC/receptor/PonteDeSom.h`.
- **Mixer pelo Maestruc:** os módulos MIXER do patch (CH1–CH4 com ganho e
  MUTE, e o OUT) e o MASTER (ganho e mudo), pelo mesmo caminho dos knobs do
  painel; o que se muda à mão no patch volta ao Maestruc.
- **Senha da sessão:** os comandos do Maestruc só valem com a senha que ele
  grava num arquivo só do usuário.

---

## v0.1.8 — 2026-11-11

**Resumo.** De 60 a 88 módulos. Novos: LADDER, ACCENT, BLEFE, APOCRIFO,
TAP, FRONTEIRA, COMPARADOR, EPICYCLE, POLYGON, VIA, RELATE, CUTUP, BUDGET,
INTERPRET, SUPPLY, MAGNET e ORBIT, além dos que entraram depois da v0.1.7
(DYNAMICS, ARP, CELL, MARKOV, BOUNCE, SPRING, MOUSSE, PENDULUM, PRISM,
COHERENCE, KEY). Quinze módulos ganharam funções, desligadas por padrão,
para que os patches antigos soem iguais: OSC, QUANTIZER, HARMONY, VCA,
ENVELOPE, ADDITIVE, CLOCK, SHAPE, CHAOS, WAVETABLE, MATRIX, DRIFT, PLL,
SWITCH e SEQUENCE. A seed ganhou regras novas, e as seeds da v0.1.7 geram
outros patches. Mudou também o manuseio do rack. Os guias do site cobrem os
88 módulos nos quatro idiomas, conferidos contra os rótulos do painel
(`website/checar_guia.py`). Testes: 116 no CTest, todos passando no Linux.
A rodada interativa do autor foi em Linux; Windows e macOS ficam com a
matriz da CI da tag.

Os itens abaixo, do mais novo para o mais antigo, são o registro da versão.


- **Correção: a seed volta a compor com o rack inteiro** (11 nov., relato
  do autor: "os seeds mudaram, não estão mais tão interessantes", "mais
  didático e menos musical", módulos sem cabo na tela).
  - Causa: abrir um patch (.rmp) troca o rack pelos módulos daquele patch.
    Depois de abrir o patch de prova `teste_ladder_acento` (13 módulos), cada
    SEED passou a compor só com eles. Desde as 18:00, as seeds saíram com
    7–10 módulos (antes, 6–47), sempre LADDER/ACCENT/VCA, e a mesma seed dava
    outro patch. O código das seeds não mudou; o rack é que tinha encolhido.
  - Agora: SEED, seed digitada e REPOR refazem o rack de fábrica, na ordem de
    fábrica, quando ele não está completo. O patch anterior continua no
    DESFAZ.
  - A lista "à vista por exceção" da vista SAÍDA (módulo recém-adicionado ou
    recém-desplugado, com borda tracejada) é limpa a cada seed. Antes, um
    módulo solto do patch anterior seguia na tela sem cabo.
  - Seeds iguais ao commit anterior; nenhuma regra de composição mudou.
  - Em espera, sem entrar neste build: os papéis dos módulos novos na seed
    (INTÉRPRETE, RELAÇÃO, POLÍMETRO, ÍMÃS, EPICICLO, CORPO, RECORTE) e a
    poda do processador sem entrada. Medição: o FILTER sem entrada no ch3 já
    existe nas seeds aprovadas (93 de 400 em fef0803), por isso fica para a
    escuta do autor. O patch está em
    `.local-build/em_espera/2026-11-11_seed_papeis_novos.patch` (local).

- **Lote do tempo e da decisão** (11 nov., "pode avançar").
  - **Módulo novo: COMPARADOR (#80)**, mixer polarizador e comparador com
    histerese (MIX, INV, COMP, CRUZ). Família DECISÃO; entra na seed (**as
    seeds mudam**).
  - **CLOCK:** a saída FASE (o *phasing* de Reich, até 3 %, knob PHAS) e a
    saída MET (a força métrica do passo).
  - **SHAPE:** TEAR, a dobra cujo ponto de reflexão muda a cada ciclo, na
    passagem por zero.
  - Tudo novo vem desligado ou em saídas novas.

- **Módulos novos: MAGNET (#89) e ORBIT (#90)** (11 nov., decisão do autor:
  "magnet e orbit entram"; rascunhos de 9/11 lidos por inteiro). MAGNET é a
  grade de ímãs de Ising, com a transição de fase audível; ORBIT são planetas
  em gravidade (leapfrog, a energia não deriva), com conjunção e periélio.
  Família MODULATE; entram na seed.
- **Módulo novo: SUPPLY (#88)** (11 nov., decisão do autor: "módulo com
  cabos"). A alimentação variável: a carga faz o trilho ceder; as derivas
  desencontram as vozes com o trilho baixo; FALHA marca o apagão. Família
  MODULATE; entra na seed.
- **Lote final da fila** (11 nov., "avance em todos eles").
  - **Sete módulos novos**, que entram no rack da seed (**as seeds
    mudam**):
    - EPICYCLE (#81), círculos de Fourier;
    - POLYGON (#82), polímetro como figura;
    - VIA (#83), as portas do Antitotem para qualquer cabo, mais o
      alto-falante;
    - RELATE (#84), os atos entre duas vozes;
    - CUT-UP (#85), o recorte do Navalha ao vivo;
    - BUDGET (#86), o orçamento de eventos;
    - INTERPRET (#87), o intérprete com CHARACTER.
  - **Sete melhorias** (tudo novo vem desligado):
    - CHAOS: RÖSSLER e AIZAWA, com Y e Z;
    - WAVETABLE: DOBRA e RASGO da tabela;
    - MATRIX: HIST, rotas com história;
    - DRIFT: CAPT, RESID e ELAST;
    - PLL: o quase-encontro (ENC, SEP, BAT);
    - SWITCH: o scanner fantasma;
    - SEQUENCE: CURSOR e FADIGA.

- **Lote da seed e do manuseio** (11 nov., aprovado pelo autor).
  - **REGRAS da seed.**
    - Garantia de limite: cinco papéis de ruptura (citação, ruptura da
      ordem, modulação, confiança, rasgo da matéria). Se nenhum sai, a seed
      força um.
    - Gene Heisenberg (25 % das seeds): ritmo e afinação com precisões
      inversas, com 19/31-EDO ou Justa.
    - **As seeds mudam.**
  - **LADDER e ACCENT na voz grave** (~40 % e ~40 % disso).
  - **seeds.log:** registra o limite, o Heisenberg, o LADDER e o ACCENT.
  - **Manuseio do rack.**
    - O módulo só se move pela faixa do nome.
    - Um clique que erra o knob por até 4 mm pega o knob.
    - A roda do mouse ajusta knobs e sliders (2 % por clique, Shift 0,5 %,
      seletores um passo).
    - O [x] só remove ao soltar o botão.
    - O DESFAZ de um módulo arrastado ou removido devolve-o ao lugar de
      antes do arrasto. Antes, a fotografia era tirada já na posição nova.

- **Lote da escuta do gesto** (11 nov., "pode avançar"; estudo da família §4.9).
  - **Módulo novo: TAP (#78).** O andamento batido: a mediana a partir de 3
    batidas, a contagem irregular é recusada, a 1ª batida é o "um", e o
    relógio segue sozinho. Família TIME.
  - **Módulo novo: FRONTEIRA (#79).** A fronteira de célula melódica por
    LBDM (Cambouropoulos), ao vivo, com uma nota de atraso; o silêncio fecha
    a frase (FIM). Família DECISION.
  - Os dois entram no rack da seed (**as seeds mudam**).

- **Lote do rasgo** (11 nov., "pode avançar nos módulos restantes"; estudo da
  família §4.8.3).
  - **Módulo novo: BLEFE (#76).** O jogo do sinal: verdade ou blefe soam
    igual. Tem confiança por média móvel, traição só depois de confiança
    construída, recusa e perdão (RST). Família DECISÃO.
  - **Módulo novo: APÓCRIFO (#77).** Cita o próprio passado (até 60 s) em
    três modos: corroída, corte de montagem no cruzamento de zero e
    parêntese. Família SPACE.
  - **ADDITIVE: FIBRA.** Os parciais rasgam sob tensão (Fiber Bundle Model,
    Weibull, avalanches), com cicatriz até o RST. TENS = 0 é o de antes.
  - Os dois módulos novos entram no rack da seed (**as seeds mudam**); a
    tensão do ADDITIVE fica fora do sorteio e do VARIA.

- **Lote da harmonia** (11 nov., recomendações seguidas com "avance").
  - **QUANTIZER: CRIVO**, peneiras de Xenakis com união ou interseção de
    duas classes de resíduo, à vista nos knobs. A escala pode não se repetir
    na oitava.
  - **QUANTIZER: AFIN.** Justa, Pitagórica e Mesotônica medidas a partir da
    tônica (seguem o HARMONY e o TOM), mais 19-EDO e 31-EDO. O painel passa
    a 14 HP.
  - **HARMONY: movimento NEO-RIEMANN** (P, L, R), com CICLO (livre,
    hexatônico, octatônico, LR) e saída OP.
  - Tudo novo vem desligado; as seeds soam iguais.

- **Lote do oscilador** (11 nov., recomendações aprovadas pelo autor). OSC
  ganha PD (phase distortion no SIN; pior alias −51 dB a 2,1 kHz), UNI
  (sete serras na SAW, mistura pelas medidas de Szabo; o nível muda menos
  de 1,5 dB) e SUBD (o SUB divide a nota por 2–16, travado na fase, com
  entrada de CV). A chave SUB2 sai do painel (SUB2 ligado = SUBD 4). Os três
  em 0 são bit a bit o OSC anterior; as seeds soam iguais.

- **Lote do grave** (11 nov., pedido do autor: lotes com um build só).
  - **Módulo novo: ACCENT (ACENTO).** O campo de acento: seis causas
    (métrica com hierarquia, salto, ápice, externa, agógico, síncope)
    combinadas por "ou" probabilístico numa ênfase de 0 a 1, com herança,
    supressão e rotação. Sete saídas: ÊNF, VCA, FC, DEC, SWP (o
    empilhamento da 303), GT e NÍV. Família DECISÃO; entra na seed (**as
    seeds mudam**). Dossiê 75, `test_accent`.
  - **VCA: SAT**, a cor do par diferencial de um OTA (satura a entrada
    antes do ganho), com antialiasing por antiderivada. Medido no pior
    caso: alias a −31 dB (−22 sem ADAA). Em 0, o VCA é o de antes.
  - **ENVELOPE: LOOP e EOC.** LOOP faz o envelope ciclar sozinho (A·D·R,
    sem gate; um gate reinicia a fase). EOC é um pulso no fim de cada
    envelope ou ciclo. Desligado por padrão; a saída é nova; os patches não
    mudam.

- **Módulo novo: LADDER (ESCADA)** (11 nov., fila aprovada). O filtro do
  grave: escada de quatro polos com a ressonância como realimentação,
  discretizada sem atraso no laço (ZDF/TPT, Zavalishin), com saturação tanh
  no nó de entrada e o laço a 2×. DIODO acopla os degraus de forma contínua
  (0 = transistor, 1 = diodo). Desvios RASGO: o pico fica afinado no CUT
  em qualquer DIODO (erro < 2 cents na auto-oscilação); RESO 1 é o limiar
  calculado para cada acoplamento; COMP devolve o grave exatamente (ganho
  em DC 1). Saídas LP4 e LP2. Medido: alias ≤ −56 dB com DRIVE 1 num seno
  de 4,7 kHz. Limitação: com DRIVE alto, a auto-oscilação fica mais baixa
  (o nível de saída é compensado pelo ganho do DRIVE). Família TRANSFORM;
  entra na seed (**as seeds mudam**). Dossiê 74, `test_ladder`.

- **Módulo novo: KEY (TOM)** (11 nov., fila aprovada). O tom de quem toca:
  estima tônica e modo (maior/menor) de uma linha de alturas pelos perfis
  de Krumhansl e Kessler, com as notas longas pesando mais (como no
  Maravi); histerese (ESTAB) para não tremular; CERTEZA diz quando é
  ambíguo. ROOT e SCL saem no formato do QUANTIZER: SIGNAL-IN → SCOPE →
  KEY → QUANTIZER e o patch toca no tom de quem canta. Família DECISÃO;
  entra na seed (**as seeds mudam**). Dossiê 73, `test_key`.

- **Registro das seeds abertas** (11 nov., pedido do autor). Cada seed
  aberta vira uma linha em `~/.config/rasgo-modular/seeds.log` (Linux): data
  e hora, número, vozes do conjunto, módulos e cabos ligados, modo do PALCO
  e as cópias em uso — para voltar a uma seed que soou bem
  (`./run <número>`). Guarda a metade mais nova acima de ~1 MB.

- **Módulo novo: COHERENCE (COERÊNCIA)** (11 nov., decisão do autor). A
  ordem que se rompe: escuta uma linha de alturas, mede quanto ela está
  previsível (1 − entropia de Shannon das últimas notas) e, quando fica
  ordenada demais por PACIÊNCIA notas seguidas, rompe — um pulso em
  COLAPSO, a janela esquece a metade mais antiga e vem a cicatriz. Saídas
  ORDEM, PRESSÃO, COLAPSO, SURPRESA; visor com o histograma das 12 notas,
  a ordem e a pressão. Família DECISÃO; entra no rack da seed (**as seeds
  mudam**). Dossiê 72, `test_coherence`.

- **Correções técnicas** (10 nov., aprovadas pelo autor). (1) **Denormais**:
  o grafo processa com FTZ/DAZ ligados (e restaura ao sair) — caudas no
  silêncio não viram números lentos; a régua de qualidade caiu de 53,3 s
  para 43,6 s; candidata aos estalos com o VARIA. (2) **STRING afinada**: o
  atraso do filtro de perda agora é descontado do laço e o all-pass usa o
  coeficiente exato; antes a corda soava até 82 cents baixa (880 Hz, DAMP
  0,8), agora fica a poucos cents. Muda o som de patches com STRING e DAMP
  alto. Dossiê 11. (3) **Loudness**: fatias de 10 ms (eram 100 ms) — o
  máximo do momentâneo errava 0,44 LU nos casos #13–14 da EBU Tech 3341
  (achado do Aquorbium); o integrado não muda. E o integrado deixou de
  refazer milhares de `log10` a cada bloco de áudio no thread de áudio:
  agora só a cada bloco novo de 100 ms. (4) **SPRING e PRISM**: leitura da
  linha de atraso por Lagrange cúbico (era linear, que abafava ~1,25 dB a
  8 kHz e fazia o brilho oscilar com o atraso). Caudas um pouco mais
  brilhantes.
  (5) **FORMANT**: ganho ×√k e largura que acompanha o SHIFT — saía de −28 a
  0 dB da entrada conforme RES/SHIFT, agora de −10 a +3 dB.
  (6) **MASTER**: a bateria de saída passou a medir o **pico verdadeiro**
  (medidor independente, 4×) no pior caso — −1,13 dBTP no máximo, teto −1 —
  e o **contrato de latência** do look-ahead: round(3 ms × taxa) amostras
  (144 a 48 kHz), declarado em `Master::latencySamples()`. Sem mudança de som.
  (7) **MATTER**: com FM de áudio na altura, a saída ia a NaN/Inf; os modos
  passaram à forma de rotação (re-afinar não muda a energia). Achado da
  auditoria dos módulos (`dossies/AUDITORIA_modulos_e_cardinal.md`).
- **Sem estalo nas trocas** (11 nov., aprovado pelo autor). LOOPER: HOLD e
  REV com crossfade de 5 ms; o laço congelado sem estalo na emenda de cada
  volta; ao soltar o HOLD, a fita ganha emenda suave. SWIRL: troca de TYPE
  passa pelo seco e a linha de atraso continua viva no phaser. MEMORY:
  costura do buffer ao congelar e ao descongelar. MIXER: MUTE com rampa de
  ~30 ms. Saltos de 0,35–0,63 caíram para 0,01–0,03 (`test_declick`).
- **Instâncias: o mesmo módulo mais de uma vez** (11 nov., decisão do
  autor). Arraste da paleta um segundo OSC, ENVELOPE, FILTER… — até 4
  cópias; os do rack inteiro (MIXER, MASTER, CLOCK, SIGNAL-IN, NOTE-OUT,
  LISTEN) seguem únicos, com aviso na paleta (4 línguas). Com mais de uma
  cópia, o título mostra o número ("OSC 2"). Patches com cópias salvam e
  abrem; a partitura e o VARIA já eram por módulo. `apps/panel/Instances.hpp`,
  `test_instances`.
- **A seed abre cópias** (11 nov., pedido do autor: "gostaria que já
  abrissem seeds com os módulos repetidos"; "a contravoz também é
  importante"). Três papéis: **par de OSC** na voz (desafinado, para
  espessura, ou em oitava/quinta; somado num VCA de cópia), **envelope do
  filtro** (um 2º ENVELOPE abre o FILTER a cada nota, 1–2 oitavas) e a
  **contravoz** com módulos próprios (um OSC só dela pelo LPG, e as cópias
  de STRING/MATTER/LPG quando a voz ocupa a primeira). Em 1000 seeds, 36 %
  usam alguma cópia; o rack mostra só as cópias em uso. A mesma seed dá o
  mesmo patch em rack novo e usado (par fixo de cópias). **Todas as seeds
  mudam.**
- **OPERATOR com sobreamostragem 4×** (11 nov., decisão do autor): com INDEX
  alto a FM dobrava bandas laterais acima de Nyquist (aliasing de −1 a +10 dB
  medido); agora 10–25 dB mais limpo na faixa de uso. A FM forte soa "metal
  limpo" em vez de "metal sujo". Dossiê 44.
- **Volume da seed medido em 8 s** (decisão do autor; era 4 s): patches que
  crescem depois do começo deixam de ficar altos. Cada clique em SEED leva
  ~770 ms (era ~390).

- **MIXER: o PALCO e o móbile** (10 nov., pedido e aprovado pelo autor;
  **todas as seeds mudam**). Pan que não é centro nem sorteio: modos
  MANUAL / RODA / CÂNONE / GESTO / PÊNDULO; fora do MANUAL o PAN é a casa
  e um **móbile** (a lei da alavanca de Calder) equilibra o palco pelo
  peso do som de cada canal — o forte fica perto do centro, o leve se
  move, a correção balança e assenta. Entradas P1–P4 (CV de pan) e FRASE;
  visor do palco; painel de 14 para 18 HP. A seed escolhe o trajeto e
  abre os canais nas casas. Textos nas 4 línguas. Dossiê 16 §9.

- **Seed: os quatro canais do MIXER** (10 nov., pedido do autor; **todas
  as seeds mudam**). Gene novo `ensemble` (1–4 vozes, ligado à
  complexidade). ch1 voz; ch2 **contravoz** com altura própria — ARP (raiz
  na nota da voz) ou MARKOV (aprende a voz), cantada por STRING, MATTER ou
  PULSAR/WAVETABLE/ADDITIVE/OPERATOR → LPG, uma oitava acima ou abaixo, 4–8
  dB abaixo da voz, relógio próprio pela LOGIC (≤ 4 notas/s, ≤ 2,5 com 3–4
  vozes); ch3 textura (a camada processada de antes); ch4 eco (cauda de
  SPRING/PRISM/SPACE/LOOPER/HALL sobre a voz) ou pulso (DRUM). Em 1000
  seeds: 24/30/27/20 % com 1/2/3/4 canais (antes 48/34/18/0). Pans seguem
  no centro (`kSeedOpensStage = false`). `test_seed_quality` agora também
  roda com 4 vozes forçadas e reprova fonte crua no MIXER.

- **MIXER: grave no centro e pan sem clique** (10 nov., aprovado pelo
  autor). Cada canal se divide num grave (um polo em ~150 Hz, soma exata);
  só o resto segue o PAN — o grave não pende nem enfraquece em mono. Com o
  PAN no centro, o som é o de antes. O PAN anda por uma rampa de ~30 ms.
  Princípio do Asterismus (`PerformanceSkyPan.hpp`). Régua de qualidade
  das seeds nova (`test_seed_quality`).

- **VARIA: chão e teto de volume e a mão na partitura** (10 nov., aprovado
  pelo autor). Numa tomada do autor (seed 12022678860901989809, VARIA em
  2) o patch andou de −14 a −41 LUFS; reproduzido fora do app, só com o
  VARIA. Agora: (a) o nível lento da saída (LUFS momentâneo com porta
  absoluta e relativa, média em potência, ~3 s) é comparado ao alvo da seed
  (−26); além de 5 LU a mão é puxada para os centros (a seed), cheia em
  10 LU, e os toggles voltam ao estado da seed sob puxão forte; pausas de
  patches esparsos não contam, quedas de mais de 4 s contam. Mesma seed:
  −17 a −32 LUFS. Limite: quedas de ~20 s ainda passam (o puxão chega no
  fim delas). (b) A partitura anota a mão do VARIA (linhas `varia`, 1×/s,
  só o que andou mais de 2 % do curso) e o próprio VARIA (`instrumento
  varia ligado/desligado/intensidade`).

- **Trocas de seed durante a gravação** (10 nov., decisões do autor): o
  nome do arquivo fica com a primeira seed e ganha `-montage`
  (`rec-…-seed111-montage.wav`); a partitura registra cada seed nova com o
  tempo e os cabos do patch recomposto. Patch editado à mão continua
  `-manual`.

- **PENDULUM com visor mais alto** (10 nov., pedido do autor: "para que a
  animação fique menos encolhida"): 30 mm em vez de 16; os knobs desceram
  para o espaço livre acima dos jacks. O visor ganhou altura própria por
  módulo (`Widget::height`, `Panel::tall`); todos os outros continuam com
  16 mm.

- **Relógio da gravação** (10 nov., aprovado pelo autor): gravando, o botão
  mostra o tempo da tomada (`● REC 01:23`); no último meio minuto, também o
  limite (`/ 04:00`), porque a tomada para sozinha aos 4 min (limite mantido
  pelo autor). Parar antes, clicando de novo em REC, continua valendo. O
  contador lê um atômico escrito pelo thread de áudio, não o buffer.

- **A seed no nome da gravação** (10 nov., pedido do autor): o REC grava
  `rec-AAAAMMDD-HHMMSS-seedN.wav` (e o `.score.txt` com o mesmo nome) — a
  seed em que a tomada começou; `-manual` quando o patch foi editado à mão.
  No app e no painel X11.

- **A seed volta a ser a identidade do patch** (9 nov., achado do autor:
  "percebi que o som estava alto"). O patch salvo estava em −14 LUFS, 12 LU
  acima do alvo de −26: o `out_gain` do MIXER, onde o equilíbrio de volume
  põe o que não cabe no MASTER, nunca voltava a 0 e subia de clique em
  clique até +12 dB. A causa era maior: a seed só redefinia o que ela mesma
  sorteava, e as modulações da DRIFT se somavam às das seeds anteriores (o
  patch salvo tinha dezenas empilhadas no cutoff e na ressonância). Em 40
  cliques seguidos, 39 seeds saíam diferentes da mesma seed num rack novo;
  agora 0. Correção: toda seed parte do rack de fábrica (parâmetros nos
  valores padrão, modulações limpas — `SignalGraph::clearModulations()`),
  preservando só o MUTE do MASTER e o ganho/monitor do SIGNAL-IN. Num rack
  novo nada muda. Mecanismo contra a repetição: `tests/test_seed_identity.cpp`.
  Picos medidos sempre abaixo do teto (máx. 0,82 contra 0,89): era volume,
  não saturação.
- **Todos os módulos entram no sorteio da seed** (9 nov., decisão do autor:
  "preciso que todos os módulos façam parte das escolhas da seed"): ARP,
  CELL, MARKOV, BOUNCE, MOUSSE, PENDULUM, SPRING, PRISM, PHRASE e LISTEN
  saíram da biblioteca para o rack da seed; SPRING e PRISM também entraram
  na cadeia de processadores da voz (sem isso apareciam em 2,7 % das
  seeds; agora ~20 %). A biblioteca e o rack são o mesmo catálogo, e o teste
  de identidade falha se um módulo novo ficar de fora. **As seeds anteriores
  a 9/11 geram outros patches.** Limite conhecido, não resolvido: o
  equilíbrio de volume mede 4 s, e um patch que cresce depois disso pode
  abrir alguns LU acima do alvo (2 em 30 seeds acima de −23 LUFS).

- **Quatro módulos novos** (9 nov., aprovados pelo autor a partir do estudo do
  Cardinal), na BIBLIOTECA, fora da seed, todos soando ao carregar e com
  mostrador próprio: **CELL** (#65, TIME — autômato celular como sequenciador;
  MUT e a linha que renasce), **MARKOV** (#66, DECISION — aprende de qual
  nota se vai para qual e improvisa; TEMP e SURP), **BOUNCE** (#67, MODULATE —
  bolas que quicam: gates que aceleram, acento, a altura de cada bola; WIND e
  AUTO) e **SPRING** (#68, SPACE — reverb de mola; KICK sacode o tanque, TENS
  por CV). Testes próprios; LEARN nos quatro idiomas; dossiês e guias. Ainda
  não ouvidos pelo autor.
- **MOUSSE, PENDULUM, PRISM** (9 nov., ideias do autor sobre física e
  óptica): **MOUSSE** (#69, MODULATE — uma espuma que afunda e volta devagar,
  um envelope mole; FATIGUE), **PENDULUM** (#70, MODULATE — pêndulo duplo:
  posições como CV, CROSS e FLIP; nunca para) e **PRISM** (#71, SPACE — o som
  em 6 cores atrasadas e abertas em leque; dispersão anômala e realimentação
  por cor). Na BIBLIOTECA, fora da seed; mostradores, testes, LEARN, dossiês
  e guias.

- **SCOPE** (8 nov.): a saída **CONF** (gate de altura confiável), o
  **KEEP** (o PIT segura a última altura no silêncio, em vez de cair a
  110 Hz) e o **OCT** (−2..+2 oitavas no PIT). Padrões iguais ao
  comportamento anterior; fora da seed, da mutação e do VARIA — seeds e
  patches antigos não mudam.

- **DYNAMICS** (#63, TRANSFORM, 8 nov.): compressor e gate com sidechain,
  na formulação pública de Giannoulis, Massberg e Reiss (2012). Detector de
  pico ou RMS, curva em dB com joelho, ataque/release, ganho de
  compensação (GAIN). Desvios Rasgo: as saídas ENV (o nível que o detector
  ouve) e GR (quanto ele abaixa) como sinais de controle; BRTH, o release
  que segue o intervalo entre os golpes; DRIFT, ataque e release que
  variam a cada golpe por acaso semeado. **Entra na seed** (9 nov., decisão
  do autor) como um dos processadores da cadeia, em ~1 de cada 4 seeds, às
  vezes com o DRUM no SIDE — **por isso as seeds anteriores geram outros
  patches**. Painel de 10 HP com mostrador (ENV, limiar, redução). Teste
  próprio; LEARN nos quatro idiomas; dossiê e guia. Ainda não ouvido pelo
  autor.
- **ARP** (#64, TIME, 8 nov.): arpejador. Os 10 formatos do CHORD, inversão,
  até 4 oitavas e 8 caminhos (sobe, desce, ida e volta, ida e volta com as
  pontas, aleatório, embaralhado, divergir, convergir). Relógio interno
  quando o CLK está livre: soa ao carregar. Desvios Rasgo:
  divergir/convergir, SKIP (pausas semeadas) e ROOT que aceita a tônica do
  HARMONY. Fora do catálogo da seed. Teste próprio; LEARN nos quatro
  idiomas; dossiê e guia. Ainda não ouvido pelo autor.

---

## v0.1.7 — 2026-10-18

- Preparação multiplataforma em 18 out.: 84 testes locais passaram. A
  primeira matriz CI revelou C1128 no teste integrado LISTEN/PHRASE sob
  MSVC; `/bigobj` foi aplicado ao teste e ao app, e build/teste passaram
  a ser etapas separadas para não mascarar a falha. A segunda matriz
  (`39076331679`) passou em Linux, Windows e macOS, gerou seis formatos
  e abriu os pacotes Linux em Debian 12, Ubuntu 24.04, Fedora e Arch.
  Esta versão acrescenta LISTEN/PHRASE e os ajustes de interface descritos
  abaixo. A matriz de preparação é evidência de build; os anexos públicos
  só existem depois que a tag completar o workflow de release.

- Rodada real do autor com `escuta_frase.rmp`: gravação de 118,6 s sem
  estalos, travamento ou texto sobreposto percebidos. A partitura e a
  medição confirmam que a voz PHRASE chega ao canal 2 do MIXER. O MASTER
  foi baixado pelo autor antes ou perto do REC; o nível baixo dessa tomada
  não é tratado como defeito. O autor confirmou diferença perceptível em
  VAR/DIR/SPACE e informou que realizou os gestos de interface solicitados,
  sem relatar novo defeito.

- O botão RACK agora informa a contagem visível/total e esclarece que
  TODOS mostra os módulos do patch aberto, não instancia o catálogo.
  Teste isolado cobre a ida e volta TODOS → SAÍDA → TODOS com módulo órfão.
  A regressão dos exemplos LISTEN/PHRASE registra que ambos têm todos os
  módulos no caminho do áudio (10/10 e 11/11): não são testes de filtro RACK.
- Corrigido fechamento do JUCE ao abrir um patch menor enquanto a interface
  ainda guardava o inspetor e o desenho dos cabos do patch anterior. A troca
  agora invalida os gestos/IDs antigos e reconstrói os instantâneos do novo
  grafo antes de repintar. Reproduzido pelo registro de falha do autor e
  conferido com uma troca de patch isolada, sem abrir áudio.
- JUCE: ajuda dos 22 comandos/campos do cabeçalho em PT/EN/FR/ES,
  integrada ao LEARN. F6 foca o cabeçalho; setas/Tab percorrem os controles,
  Enter/espaço acionam e F1 fixa a leitura. A intensidade VARIA aceita
  setas para cima/baixo enquanto selecionada, sem mudar os atalhos do rack.
- Leitura do LEARN por F2 ou Aa: 12/14/16 pixels lógicos, coluna e altura ajustadas,
  texto branco opcional e restauração dos padrões. Preferência reading-ui
  separada do patch, com leitura limitada e recuperação de arquivo inválido.
  O ajuste não altera as fontes de toda a interface nem o DSP.
- Cabeçalho JUCE: removido o glifo de dado ausente em algumas fontes; o
  botão SEED mantém nome e ação. BANCO agora usa o valor unsigned completo
  de seeds de 64 bits no nome do arquivo, como o painel X11. A ajuda explica
  o nome por horário quando o patch não tem seed.

- LISTEN: novo módulo de escuta causal em três bandas, com níveis e
  ataques independentes, passagem de áudio por canal e medidores no JUCE.
- PHRASE: novo módulo de motivo por estímulos externos, com âmbito,
  direção, variação, pausas, acentos, cadência e retorno solicitado.
- Os dois módulos estão na paleta, em OUT e DECISION. O rack e a ordem de
  instanciação das seeds publicadas foram preservados; o músico acrescenta
  os módulos por gesto. SCOPE e QUANTIZER conservam seus contratos.
- Ajuda dos controles e portas em quatro idiomas, guias próprios e patch
  `examples/escuta_frase.rmp`. A calibração de LISTEN e a identidade SEED
  de PHRASE ficam fora da movimentação automática da VARIA.
- Módulos acrescentados pela paleta entram na posição de sua família e
  ordem alfabética, com MIXER/MASTER no fim de OUT e instâncias repetidas
  juntas. A regra é a mesma no JUCE e no painel X11; não reordena os
  módulos já posicionados nem altera o carregamento de patches ou as seeds.
- No JUCE: rótulos mais claros e LEARN com explicação rolável, sem
  compressão do texto. O valor do controle e sua unidade atualizam durante
  o gesto, inclusive com o ponteiro fora do controle. BASE é a intenção
  do controle; DSP é o último valor do parâmetro no grafo, não um medidor
  de todos os CVs internos do módulo. F1/clicar na ajuda fixa a leitura;
  setas/PgUp/PgDn/Home/End rolam; Esc retorna ao rack. Avisos temporários
  expiram sem depender de um novo movimento do mouse.
- ENVELOPE: quatro sliders verticais ATK/DEC/SUS/REL; os tempos são
  apresentados em escala logarítmica e SUS em nível linear. TRIG tem
  legenda abaixo para caber no painel. FILTER: CUT maior que RESO.
  Não muda DSP nem valores salvos; regressão compara VARIA com a
  apresentação anterior, incluindo alteração manual, em três seeds.
- Guias didáticos de LISTEN/PHRASE e imagens do próprio instrumento nas
  fontes do website em PT/EN/FR/ES. Páginas, downloads e SEO preparados
  para 0.1.7; a publicação do site depende dos seis anexos da release.
  Exportação de painéis por patch funciona sem áudio/MIDI e com dados
  de configuração isolados, sem substituir a sessão do músico.

## v0.1.6 — 2026-10-07

> **English summary.** Windows upgrades now replace the previous version.
> Up to v0.1.5 the install folder and the uninstall registry key carried
> the version number (`rasgo-modular 0.1.5`), so each installer looked for
> its own name, never found the old one, and versions piled up side by
> side. Both are now a fixed `Rasgo Modular`; CI fails if the version comes
> back into either. Install guide: what to do if several versions are
> installed, and who to write to if macOS still won't open the app.

- **Windows: a versão nova substitui a anterior.** O CPack usa por padrão
  `<nome> <versão>` tanto na pasta de instalação quanto na chave de
  registro que o `CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL` consulta.
  Cada instalador procurava o próprio nome e nunca achava o anterior. Num
  Windows 10 real (7 out. 2026) apareceram `rasgo-modular 0.1.4` e
  `rasgo-modular 0.1.5` lado a lado em `C:\Program Files`. Agora
  `CPACK_PACKAGE_INSTALL_DIRECTORY` e `CPACK_PACKAGE_INSTALL_REGISTRY_KEY`
  valem `Rasgo Modular`. O passo "Conferir os atalhos do instalador" da CI
  também falha se a versão voltar à pasta ou à chave. Quem já tem versões
  antigas instaladas precisa desinstalá-las uma vez, por Configurações →
  Aplicativos; o INSTALL explica.
- **INSTALL:** se o macOS ainda assim não abrir o app, escrever para
  rasgo.instruments@gmail.com com a versão do macOS, o modelo do Mac e a
  mensagem. As notas de atualização dizem "instale a versão mais nova por
  cima", sem número de versão que envelheça.

## v0.1.5 — 2026-10-07

> **English summary.** **Windows fix:** the Start menu and desktop
> shortcuts (and "Run" on the installer's last page) now open the program.
> Up to v0.1.4 they pointed to a `bin\` folder that does not exist, so
> nothing happened; CI now checks every shortcut target. Two changes from
> VCV Rack forum feedback: cables show their state on the canvas (see
> below), and a startup preference. The **OPENS** button in the header cycles four choices: **SEED** (a
> new generated patch, playing: the default, as before), **NO CABLES** (all
> modules, no cables, like "New" in a modular environment; a seed is still
> drawn and kept as the return point for `r`), **MY PATCH** (choosing it
> stores the current patch as your opening patch) and **LAST** (the session
> as it was when closed). Safety: if the previous session did not close
> normally, the next start opens with no cables, whatever the preference.
> A missing file falls back to a new seed. The app now also closes cleanly
> on SIGTERM/SIGINT/SIGHUP (logout, shutdown, Ctrl+C), saving the session.

- **Windows: os atalhos passam a abrir o programa.** O instalador põe o
  `.exe` na raiz da pasta, mas o atalho do Menu Iniciar, o da área de
  trabalho e o "Executar" da última tela apontavam para `bin\`, que é o
  padrão do CPack quando `CPACK_NSIS_EXECUTABLES_DIRECTORY` não é definido.
  Essa pasta não existe, então os atalhos não faziam nada. O autor viu
  isso num Windows 10 real em 7 out. 2026: o programa só abria pela pasta,
  e o mesmo acontecia na Antitotem e no Navalha 2. Corrigido com essa
  variável. A CI agora tem o passo "Conferir os atalhos do instalador",
  que lê o `project.nsi` e falha se algum atalho apontar para um arquivo
  que o instalador não instala. Pré-releases de teste: `v0.1.5-rc1`, e
  `v0.1.5-rc2` já com essa correção.
- **O cabo mostra o próprio estado**, sem precisar abrir a caixa. É o
  segundo pedido do fórum: lá, o cabo com estado soou como "módulos
  escondidos no cabo". Agora:
  - a **espessura** é o ganho (o neutro mantém a espessura de sempre);
  - o cabo **apaga** nos instantes em que não conduz, com o mesmo sorteio
    do áudio, então condutância baixa vira um cabo que pisca;
  - uma **relação** aparece como um **selo** no meio do cabo, com `×`
    (RING), zigue-zague (FOLD) ou `−` (DIFF). O arco do selo é o AMT, e
    um fio pontilhado vai até o companion.

  O tutorial, o LEARN e `guia/RELACAO_DE_CABO.md §4` explicam como ler o
  cabo. Isso vale só para o app JUCE: o painel X11 legado não tem.
  Conferido por captura de tela no Linux (selos RING e FOLD com o fio do
  companion; três quadros seguidos com COND 0,35 mostram cabos diferentes
  apagados).

  **English:** cables now show their state on the canvas. Thickness is
  gain; a cable blinks off when its conduction draw says "don't pass";
  a relation shows as a badge mid-cable (× ring, zigzag fold, − diff),
  with an AMT arc and a dotted line to the companion.
- **Preferência ABRE**, no cabeçalho, ao lado do idioma. Ela alterna entre
  SEED, SEM CABOS, MEU PATCH e ÚLTIMA. A escolha fica no arquivo `startup`
  da pasta de dados. Escolher MEU PATCH guarda o patch de agora em
  `init.rmp`. O seed continua sendo o padrão: o instrumento propõe, e quem
  escolhe por onde começar é o músico.
- **Abertura segura.** Enquanto o app está aberto existe o marcador
  `sessao-aberta`, que é apagado ao fechar normalmente. Se ele ainda
  estiver lá na abertura seguinte, a sessão anterior caiu: o app abre sem
  cabos e avisa. `RASGO_SEED` e `RASGO_RESUME` continuam valendo antes da
  preferência, para testes e render.
- **Saída limpa por sinal.** Antes, um SIGTERM matava o processo sem salvar
  a sessão, e o marcador ficava, de modo que a abertura seguinte parecia
  uma queda. Agora o sinal pede a saída normal.
- A regra fica em `apps/panel/StartupPolicy.hpp` e é testada em
  `tests/test_startup_policy.cpp`.
- Validado no Linux (6 out. 2026): cada modo foi aberto e fechado num
  `HOME` isolado e com saída de áudio muda (SEED, SEM CABOS → 1 cabo, MASTER
  → saída; MEU PATCH e ÚLTIMA → mesmo seed e 24 cabos; marcador órfão →
  abertura segura; init ausente → seed novo; SIGTERM → sessão salva e
  marcador apagado). `ctest` 81/81. Ainda não testado no Windows nem no
  macOS.

---

## v0.1.4 — 2026-10-06

> **English summary.** Installation fixes. **Windows:** the app now opens on
> any Windows. Up to v0.1.3 it silently required the Visual C++
> Redistributable (`MSVCP140.dll`, `VCRUNTIME140.dll`), which the installer
> did not ship, so on a Windows without it nothing happened. The runtime is
> now built into the `.exe`, and CI fails if that dependency comes back.
> Verified by the author on a real Windows 10 (8 GB). The installer ends
> with "Run Rasgo Modular", and a portable `.zip` is available. **macOS:**
> the whole `.app` is now ad-hoc signed and sealed; before, only the Apple
> Silicon slice had a linker signature, which tends to give "damaged and
> can't be opened" on Apple Silicon Macs. **Linux:** AppImage and
> `.tar.gz` (with a no-root `install.sh`) besides the `.deb`, launch-tested
> in CI on Debian 12, Ubuntu 24.04, Fedora and Arch. **Docs:** a
> step-by-step install guide for the Windows and macOS first-launch
> warnings, linked from the site and README. JUCE is now pinned to 9.0.3.
> Pre-release for testing before this: `v0.1.4-rc1`.

- **Windows: o app passa a abrir em qualquer Windows.** Até a v0.1.3 o
  `Rasgo Modular.exe` dependia do "Visual C++ Redistributable"
  (`MSVCP140.dll`, `VCRUNTIME140.dll`, `VCRUNTIME140_1.dll`), que o
  instalador não levava: num Windows sem esse pacote o app não abria. Achado
  em 6 out. 2026, quando o autor não conseguiu abrir a v0.1.3 num Windows.
  Confirmado listando as DLLs importadas pelo `.exe` publicado. A CI nunca
  percebeu porque a máquina do GitHub já tem o pacote. Correção: o runtime
  do Visual C++ vai **embutido** no executável (`/MT`), e a CI agora falha
  se o `.exe` voltar a depender dele.
- **macOS: o app passa a ser selado por inteiro.** Até a v0.1.3 só a fatia
  Apple Silicon tinha a assinatura automática do compilador; a fatia Intel
  não tinha nenhuma, e o pacote `.app` não era selado. Baixado num Mac com
  chip Apple, isso tende a gerar "está danificado e não pode ser aberto". A
  CI agora assina o pacote inteiro (ad-hoc) e confere as duas fatias. O
  aviso de "desenvolvedor não identificado" continua, porque só some com o
  Developer ID e a notarização da Apple, mas agora pode ser liberado pelo
  usuário. As dependências do app são só bibliotecas do sistema: no macOS
  não há equivalente ao problema do Windows.
- **Instalador mais simples:** a última tela oferece "Executar o Rasgo
  Modular", já marcado.
- **Versão portátil para Windows** (`.zip`): basta descompactar e abrir, sem
  instalar.
- **JUCE fixado na versão 9.0.3** na CI. Antes cada build usava o `master`
  do dia, o que não era reproduzível.
- **Linux além do `.deb`: AppImage e `.tar.gz`** (x86-64, glibc 2.35+),
  para Fedora, Arch, openSUSE e quem não instala `.deb`. Os dois saem do
  mesmo `cmake --install` que o `.deb` usa (`packaging/linux/empacotar.sh`).
  O AppImage é um arquivo só, com as bibliotecas que não são de sistema
  embutidas (linuxdeploy fixado por versão e hash). O `.tar.gz` traz o
  binário, um `install.sh` que instala em `~/.local` sem root (e remove
  com `--remove`) e um LEIA-ME em quatro línguas.
- **Teste de abertura em quatro distribuições** na CI: Debian 12, Ubuntu
  24.04, Fedora e Arch, em contêiner, numa tela virtual sem placa de som
  (`packaging/linux/testar-arranque.sh`). O `.deb` é instalado pelo `apt`
  nos dois Debian; os três pacotes precisam chegar ao primeiro quadro e
  continuar abertos. A release só é criada depois desse teste.
  Primeira execução (manual, 4 out.): os 10 testes passaram.

---

## v0.1.3 — 2026-10-04

> **English summary.** Startup fixes for Windows, after a user report (the
> app closed 2–3 s after launch, before showing its window): the app no
> longer opens the microphone and every MIDI input on every launch — the
> SIGNAL-IN module gets an **ON** switch, off by default, and the input only
> opens with it on and an output patched; Windows now draws in software, as
> Linux does (`RASGO_RENDER=gpu` brings Direct2D back); and startup and
> crash logs are written to `%APPDATA%\rasgo-modular` (`arranque.log`,
> `crash.log`). QUANTIZER gains **ROOT and SCL inputs**, so HARMONY can
> finally change its tonic and scale. The first launch follows the system
> language; several labels and texts showed the wrong language; panel
> labels no longer get cut; the tutorial scrolls smoothly. Same seeds still
> give the same patches (checked on 300 seeds). Windows and macOS are still
> built and tested by continuous integration only. Details below, in
> Portuguese.
>
> Pré-releases de teste antes desta: `v0.1.3-rc1` e `v0.1.3-rc2` (3 out.).

- **Tutorial sem lentidão** (relato do autor com o rc2, 3 out. 2026:
  rolagem lenta e FECHAR demorando). O conteúdo era diagramado e desenhado
  do zero a cada quadro, e o rack por baixo seguia repintando a 30 fps; os
  eventos do mouse esperavam na fila. Agora o conteúdo vira uma imagem
  (refeita só ao mudar idioma, largura ou escala da tela) e o rack não é
  repintado enquanto o tutorial ou o SOBRE o cobrem. Medido com o app
  mudo: ~50% de um núcleo com o tutorial aberto antes, ~21% depois.
- **SIGNAL-IN com botão ON, desligado ao abrir** (ideia do autor, 3 out.
  2026). Desligado, nada de fora entra e o app não abre microfone nem MIDI;
  ligado, abre os dois (se alguma saída do módulo estiver cabeada). Motivo:
  116 de 300 seeds cabeiam o SIGNAL-IN — inclusive o de demonstração — e,
  com microfone presente, o som da sala entrava no patch e a entrada de
  áudio abria na largada (no rc1 isso ainda acontecia). O ON fica fora do
  sorteio do seed, do VARIA e do MUDA/EVOLUI: as 300 seeds conferidas dão
  o mesmo patch. **Patches salvos que usavam o SIGNAL-IN abrem com ele
  desligado**: é preciso ligar o ON. Teste novo em `test_signal_in.cpp`.
- **Correções de arranque, pelo relato de um usuário do Audiofanzine**
  (Windows 10 22H2, RTX 30xx, 2560×1440: o app fechava em 2–3 s sem
  mostrar a janela; a CI do Windows não reproduz, por não ter placa de
  som, MIDI nem GPU):
  - o app abria o **microfone e todas as entradas MIDI em toda abertura**,
    antes da janela, porque o rack nasce com um SIGNAL-IN; agora só abre
    quando uma saída do SIGNAL-IN está cabeada (reavaliado a cada ~0,5 s);
  - no Windows, a tela passa a ser desenhada **por software**, o mesmo
    caminho do Linux (o padrão do JUCE no Windows é Direct2D, pela GPU);
    `RASGO_RENDER=gpu` volta ao Direct2D;
  - `arranque.log` (uma linha por etapa da abertura) e `crash.log` (pilha,
    se o app cair) na pasta de dados do app, para diagnóstico à distância.
- **QUANTIZER ganha entradas ROOT e SCL** — o HARMONY passa a mudar de
  fato a tônica e a escala da melodia. Até a v0.1.2, o LEARN, o dossiê e o
  site mandavam ligar a saída ROOT/SCALE do HARMONY "em QUANTIZER.root",
  entrada que não existia (a única ligação possível era a parâmetro, que
  só as sementes criam, e nenhuma semente a criava). As entradas leem a
  escala das saídas do HARMONY (tônica/12, índice/11) e, ligadas,
  substituem os knobs ROOT e SCALE. Ficam no fim da lista de portas (os
  patches salvos não mudam) e **fora do sorteio das sementes**: conferido
  em 300 seeds, inclusive o de demonstração, que todas geram exatamente o
  mesmo patch de antes. Teste novo em `test_quantizer.cpp`; LEARN nos
  quatro idiomas (verbetes das entradas e das saídas do HARMONY).
- **Rótulos dos painéis sem corte.** Rótulos de knob, slider e jack e o
  título do módulo que não cabiam na caixa eram cortados ("RANG",
  "QUANTIZE", "ROO"); agora são comprimidos na horizontal até 70% para
  caber. Fica na camada fixa do módulo, sem custo por quadro. Conferido nos
  58 painéis exportados.
- **Auditoria de idiomas** (pedido do autor, 3 out. 2026): o LEARN segue
  o idioma escolhido em todas as chamadas (as quatro passam o idioma; a
  troca chega à paleta, ao rack, ao rodapé, ao cabeçalho e ao tutorial),
  os 803 verbetes de controle e os 58 de módulo têm os campos completos
  nos quatro idiomas, e um auditor de palavras não achou texto num idioma
  dentro de outro. Corrigido o que apareceu:
  - **primeira abertura no idioma do sistema** (pt, fr ou es; qualquer
    outro, inglês). Antes abria em português para todo mundo; quem já
    escolheu um idioma continua com a escolha;
  - a tela SOBRE dizia "blocos perdidos" e "alvo" em português em
    qualquer idioma;
  - o LEARN de TURING e SEQUENCE mandava usar "MUTATE", botão que não
    existe em nenhum idioma (TURING: o knob MUT; SEQUENCE: MUDA/EVOLUI,
    CHANGE/EVOLVE, CHANGER/ÉVOLUE, CAMBIA/EVOLUCIONA); o do MASTER em
    português chamava o botão ESPERA de STANDBY;
  - o cartão TECLADO dizia "m mutate / muter / muta" com o botão chamado
    CHANGE / CHANGER / CAMBIA;
  - o contador do cabeçalho cortava a última letra ("13 câble").
  Verificado: ctest 80/80; o app aberto com o sistema em francês e sem
  preferência salva abre em francês (cabeçalho, LEARN, contador).

---

## v0.1.2 — 2026-10-03

> **English summary.** Fixes a patch going silent for good after UNCABLE,
> and audible clicks caused by dropped audio blocks (106 per minute before,
> 0 after, measured on the same seed). Clicking a cable now hits that cable
> (a swapped-argument bug since 15 Sep.), the cable under the mouse lights
> up, and a click on a cable never moves a module. The cable box sits in
> the lower-right corner with both ends named, GAIN, an always-visible COND,
> a live conduction light and UNPLUG. The tutorial is laid out for reading,
> scrolls properly and links to the new module guide on the website, which
> now explains all 58 modules for beginners in four languages. The
> recording's score file gets a header. Windows and macOS are still built
> and tested by continuous integration only. Details below, in Portuguese.

- **Tutorial com link para o guia dos módulos.** O cartão LEARN dizia que
  um guia escrito estava "a caminho"; agora convida para o guia do site e
  traz logo abaixo o endereço da página de módulos no idioma do app,
  clicável (abre no navegador). O guia foi reescrito para quem está
  começando: os 58 módulos em português, inglês, francês e espanhol, cada
  um com o que faz, como pensar nele, o que muda em cada controle e um
  exercício. Os nomes de controles e portas citados são conferidos contra
  o código por `website/checar_guia.py`.
- **Corrigido: depois de DESCABEIA o patch ficava mudo para sempre.** A
  saída de som é um nó que não aparece no rack, ligado ao MASTER por um
  cabo invisível; o DESCABEIA (e o clique direito na saída do MASTER)
  tirava também esse cabo, e não havia como refazê-lo — só SEED ou
  DESFAZ traziam o som de volta, e o "construir do zero" do tutorial não
  funcionava. Agora essa ligação final nunca é tirada, e um MASTER
  re-adicionado pela paleta vai direto à saída.
- **Corrigido: estalos por blocos de áudio perdidos.** O áudio desistia
  do bloco na primeira tentativa se a interface estivesse com o patch
  travado, e a interface trava o patch a cada quadro por frações de
  milissegundo (o VARIA mexe nos parâmetros sob a trava). Num patch comum
  isso perdia ~2 blocos por segundo; cada perda é uma queda de ~6 ms no
  som, e muitas por minuto soavam como estalos (relato do autor no seed
  4303935450909092226: 2247 blocos perdidos numa sessão, gravação limpa —
  o bloco perdido não entra na gravação). Agora o áudio espera até 1,5 ms
  antes de desistir. Medido no mesmo seed, 60 s: **106 perdidos antes, 0
  depois** da abertura (os 14 da abertura são a medição de volume do seed,
  antes de o som começar). `RASGO_DIAG=1` imprime a contagem no terminal.
- **Partitura com cabeçalho:** data e hora, arquivo de áudio com duração,
  versão do instrumento, autoria, licença e contato.
- **Clique no cabo acerta o cabo.** Desde 15 set. o front-end JUCE passava
  o ponto do mouse em último lugar à função que mede a distância até a
  curva, que o espera em primeiro: o teste era outro, e o clique só
  acertava por acaso — o "fico tentando várias vezes" do autor. Nova
  função `nearestCable`, testada no ctest, que também escolhe o cabo mais
  próximo quando dois passam perto.
- **Destaque do cabo sob o mouse** (mais grosso e mais claro) e cursor de
  mão; o cabo inspecionado fica destacado enquanto a caixa está aberta.
- **Módulo não foge mais no clique** (regra do autor): clique sobre um cabo
  é sempre do cabo; o módulo só se move se o clique começar fora de cabo e
  o arrasto passar de 6 px.
- **Caixa do cabo fixa no canto inferior direito** da área visível, com
  **título completo** — módulo e porta das duas pontas (`CLOCK · euclid`
  / `→ QUANTIZER · trigger`), sugestão do autor — e mais controles do que
  o motor já sabia fazer: **GAIN** (0 a 2, neutro no meio; existia e não
  tinha controle), **COND sempre visível** (só aparecia depois de escolher
  uma relação, embora funcione sem ela), **luz de condução** ao vivo,
  marca de **realimentação**, o **companion pelo nome** (clicar volta a
  escolher) e **DESPLUGAR** (era "REMOVER", que lia como tirar o módulo).
- **Desplugar na vista RACK · SAÍDA não some com o módulo.** Quem chegava ao
  som e deixou de chegar com o corte fica à vista por exceção, com borda
  tracejada, como o módulo recém-adicionado — vale para o DESPLUGAR, o
  clique direito no jack e pegar a ponta do cabo. Antes, o módulo sumia
  da tela no instante do corte (continuava no patch, mas para quem toca
  era igual a ter sido apagado). `RASGO_INSPECIONAR=n` abre a caixa do n-ésimo
  cabo ao iniciar, para capturas de tela.
- **Tutorial diagramado para leitura:** coluna de no máximo 640 px (em vez
  de linhas de ~120 letras), listas do cabeçalho e do teclado um item por
  linha, textos longos em parágrafos, régua e espaço entre os cartões, e a
  roda do mouse rolando ~70 px por clique (eram ~8 px — "a rolagem não
  responde"). Dois fatos corrigidos no texto, nos 4 idiomas: a gravação é
  de 24 bits (dizia 16) e o volume do MASTER é ajustado por seed (dizia que
  começava sempre em −24 dB).
- **A caixa LEARN segue o idioma:** ao trocar de idioma ela guardava o
  verbete no idioma anterior até o próximo hover; agora volta à dica.
- **Tutorial: barra de rolagem de verdade** — trilha visível, polegar
  arrastável, clique na trilha pula uma página. Antes era só um traço
  desenhado e, como qualquer clique fechava o tutorial, tentar arrastá-la
  fechava a janela; agora só fecham o FECHAR, um clique fora do cartão e
  `Esc`. Saem os asteriscos de "negrito" que apareciam literais no texto.
  `RASGO_TUTORIAL=1` abre o tutorial ao iniciar, para capturas.
- **Cabeçalho em grupos**, separados por régua: [seed · SEED · REPOR] |
  [VARIA · MUDA · EVOLUI · CRUZA] | [BANCO · SALVA · ABRIR] | [DESFAZ ·
  DESCABEIA · ESPERA] | [ZOOM · RACK]. O RACK saiu do canto direito.
- **Ícone: o monograma** (a letra `r` do wordmark, o favicon do site) em
  todos os tamanhos e sistemas. No Linux o menu e a barra mostravam o
  wordmark master preto, quase invisível no painel escuro; o `.desktop`
  ganhou `StartupWMClass` para a barra associar a janela ao atalho.

---

## v0.1.1 — 2026-10-02

> **English summary.** Fixes a crash on Windows (and a freeze on Linux and
> macOS) when picking up the end of a cable from an input that was already
> patched — the most common way to re-patch. The window now always opens
> maximised on the primary monitor. Each module shows its family as a thin
> colour stripe at the top, with the matching colour as a legend in the
> module palette. The header shows the full 20-digit seed, the VARY slider
> is wider, STANDBY sits next to UNCABLE, and REC turns red while
> recording. Windows and macOS are still built and tested by continuous
> integration only. Details below, in Portuguese.

- **Faixa de cor por família** no topo de cada módulo, e o mesmo tom num
  quadrado ao lado do nome da família na paleta, que serve de legenda.
  Sugestão de um usuário do r/modular (não se via de relance a família de
  um módulo dentro do rack); faixa escolhida pelo autor entre faixa e
  fundo tingido, por capturas do mesmo patch. Tons de saturação baixa,
  para não competir com a cor dos cabos (quentes = áudio, frios =
  controle); o par mais próximo, TRANSFORM e SPACE, fica a ΔE 17,8. Está
  na camada fixa do módulo: custo zero por quadro.
- Sai a régua entre DESCABEIA e ESPERA.
- **REC fica vermelho enquanto grava**, em vez do laranja de "ligado" dos
  outros botões.
- **Cabeçalho** (pedidos do autor, 2 out. 2026): a caixa do seed mede a
  própria largura pela fonte e mostra os 20 dígitos inteiros (cortava o
  primeiro em seeds longos); o slider VARIA passou de 54 para 84 px, para
  ajuste fino; ESPERA fica logo à direita do DESCABEIA;
  o rótulo ZOOM deixa de ficar sozinho na primeira fileira quando os
  comandos descem para a segunda.
- **Corrigido: o app fechava (Windows) ou congelava (Linux/macOS) ao
  pegar a ponta de um cabo numa entrada já cabeada** — o gesto de
  repatchear clicando na entrada. O código travava o mutex do grafo e,
  ainda com ele travado, chamava uma função que o travava de novo;
  `std::mutex` não é reentrante. No Linux isso congela a thread (comprovado
  com teste mínimo); no Windows a STL da MSVC lança exceção, compatível com
  o relato de um usuário do Windows 10 no r/modular (1 out. 2026). Defeito
  presente desde o commit `ab316bf`, portanto na v0.1.0. Uma varredura do
  arquivo por outras chamadas a funções que travam o mesmo mutex dentro de
  um lock aberto não achou outro caso.
- **A janela abre sempre maximizada no monitor principal** (pedido do
  autor, 1 out. 2026). Antes abria com ~88% do monitor, e num sistema com
  dois monitores o Cinnamon a punha no monitor onde estava o mouse. Agora
  ela é colocada no monitor principal (o primário do XRandR) depois de
  aparecer e só então maximizada — maximizada, não tela cheia: barra de
  título e painel do sistema continuam à vista, e restaurar volta ao
  tamanho anterior. Conferido no Linux Mint/Cinnamon com dois monitores
  (`xprop` e `xwininfo`, três aberturas). **Limitação:** por ~0,3 s a
  janela pode aparecer no monitor do mouse antes de ir para o principal;
  Windows e macOS não foram abertos pelo autor.
- Desempenho do desenho: duas tentativas medidas **sem ganho** (repintura
  por região; chrome `RGB` opaco), não integradas. Registro e números em
  `TAREFAS.md` → "Tarefa aberta — v0.1.1".

---

## v0.1.0 — 2026-09-29

> Publicada em 29 set. 2026: tag `v0.1.0`, release com os três
> instaladores (`.deb`, `.exe`, `.dmg`) gerados pela CI, repositório
> aberto e site no ar. A sessão de escuta documentada foi feita em 23–24
> set. (`dossies/VALIDACAO_v0.1.0.md`). O `.deb` foi instalado pelo autor
> no Linux Mint a partir da release; Windows e macOS continuam sem teste
> em máquina real.

Primeira versão publicável do instrumento. O que ela é: um ambiente
modular generativo que **nunca abre em branco** — ele apresenta um patch
já montado e soando, como **ponto de partida**, e quem toca é o músico.
Não precisa de MIDI nem de entrada de áudio; MIDI, áudio e acoplamento de
instrumento são nós adaptadores opcionais.

### O instrumento

- **58 módulos DSP**, cada um com dossiê escrito e testes. Oito famílias:
  SOURCE, TRANSFORM, MODULATE, TIME, DECISION, ROUTE, SPACE, OUT.
- **O cabo como objeto**, que é a ideia que separa este instrumento de um
  modular comum: cada ligação tem ganho, condutância probabilística,
  relação (RingMod / Fold / Difference) e **ruptura com cicatriz** — o
  corte decai, não estala.
- **Modelo de conexão em 3 camadas** — matriz, constelação (acoplamento
  por distância) e semântico (qualidades) — todas serializadas no patch.
- **Composição generativa**: seed reproduzível, VARIA (variação ao vivo) e
  as operações genéticas MUDA / EVOLUI / CRUZA.

### Front-end

- **App JUCE multiplataforma** (`apps/juce/`) — o artefato da release.
  Rack em milímetros, cabeamento jack-a-jack, inspector de cabo, LEARN em
  três níveis, tutorial rolável, quatro idiomas (pt / en / fr / es).
- **Desfazer** com anel de 24 fotografias serializadas, cobrindo **cada
  cabo** ligado ou cortado.
- **Painel X11** (`apps/panel/`) segue como ferramenta de teste e
  referência de comportamento — não é o artefato publicado. As
  divergências deliberadas entre os dois estão tabeladas em
  `apps/juce/PARIDADE.md`.

### Saída de áudio

- **Guarda de segurança no sink** (`apps/panel/SinkOut.hpp`): sanitiza
  não-finitos e aplica teto de ±0.891251. Um módulo cabeado direto no OUT,
  por fora do MASTER, recorta de forma feia e **audível** — isso é
  proposital, é o aviso de que falta um MASTER — mas nunca estoura sem
  limite nem produz estalo de NaN.
- **Medição BS.1770-4 / EBU R128** (`src/dsp/Loudness.hpp`): momentânea,
  curta e integrada com os dois gates, com a ponderação K derivada dos
  protótipos analógicos por taxa de amostragem. A leitura fica no cartão
  SOBRE.
- **Dois taps de gravação nomeados**: `post-safety` (o que se ouviu) e
  `pre-safety` (antes da proteção). `RASGO_REC_TAP=both` grava os dois,
  com o tap no nome do arquivo — dois arquivos da mesma tomada soando
  diferente sem explicação seria uma armadilha.
- **Gravação em PCM 24 bits**, sem dither. A tomada não é o arquivo
  final, e o MASTER abre em −24 dB de propósito: em 16 bits isso jogaria
  fora resolução que não volta. Em 24 bits o degrau de quantização fica
  muito abaixo do ruído do material, então dither só somaria ruído.
- **Medição de true-peak** (pico entre amostras), sobreamostrando 4×.
  O pico de amostra mente: um sinal que marca 0 dBFS pode passar de
  +3 dBTP depois do conversor ou de um codificador com perdas — e é o
  true-peak que estoura na recodificação.
- **Alvo de publicação declarado: streaming** — −14 LUFS integrado, teto
  de −1 dBTP. O cartão SOBRE mostra a distância até o alvo em LU, o
  true-peak medido e a **taxa de amostragem real** do dispositivo (o app
  adota a do sistema, não impõe uma). Nada disso normaliza o sinal: o
  medidor não o toca em lugar nenhum.
- **Rampas por amostra** em GAIN e WIDTH do MASTER, que antes clicavam.
- Cada tomada sai com um `.score.txt` que registra o patch e as ligações.

### Disciplina de tempo real

O thread de áudio **nunca espera pela interface**: pega o grafo com
`try_to_lock` e, se a UI estiver editando, reemite o último bloco com
rampa de volta à unidade. A UI, do lado dela, desenha de fotografias
sem-trava. Foi o que acabou com os cliques.

### Verificação

- **77 testes automatizados**, sem dependência de janela ou dispositivo de
  áudio — rodam em servidor ou container.
- **Auditoria de teclado executável** (`tests/test_shortcuts.cpp`): as 17
  combinações, cada uma nas quatro formas em que o sistema pode entregar a
  tecla, mais a garantia de que o tutorial não diverge do código.
- **CI de três sistemas verde** (21 set. 2026): compila, roda os 77
  testes e empacota em Linux (`.deb`), Windows (`.exe`, NSIS) e macOS
  (`.dmg`). No macOS a verificação com `file`/`lipo`/`otool` confirmou
  Universal 2 real — as duas fatias (x86_64 e arm64) e `minos 10.15`, o
  alvo do projeto e não o da máquina que compilou (um runner macOS 26).

  Vale o registro de que esse verde custou cinco correções, porque o
  workflow **nunca tinha rodado** antes da extração para repositório
  próprio: `std::filesystem` contra um deployment target de 10.13 no
  macOS; `M_PI` indefinido no MSVC em 83 lugares; testes gravando em
  `/tmp` fixo, que não existe no Windows; um OOM por paralelismo sem
  limite; e uma captura de lambda que GCC, Clang e MSVC tratam de três
  jeitos. Dois desses defeitos impediam a compilação por completo.

### Limitações declaradas

Estão aqui porque o gate editorial do RASGO exige que sejam ditas, não
supostas:

- **Windows e macOS nunca foram abertos.** A CI prova que **constrói e
  empacota**; não prova que abre, soa e se comporta numa máquina real. Não
  há Windows nem Mac no ambiente de desenvolvimento. **O autor decidiu
  publicar nessa condição** (21 set. 2026), com a limitação declarada —
  mesmo precedente do Antitotem. A matriz completa está em `INSTALL.md`.
- O instrumento vive agora em **repositório próprio**
  (`lucioaraujo/rasgo-modular`, privado até a publicação), extraído do
  monorepo com o histórico preservado. Foi o que tirou a **CI de três
  sistemas da inércia**: enquanto o projeto era um subdiretório, o GitHub
  Actions não lia o workflow.
- **Custo de CPU alto: ~70% de um núcleo** num patch comum. Medido com
  `perf`: ~38% é desenho da interface e ~11% é DSP — o desenho custa mais
  que o som, porque a view inteira é repintada 30 vezes por segundo
  embora só os osciloscópios e LEDs mudem. Numa máquina modesta o áudio
  pode falhar; aumentar o buffer de saída ajuda. Correção prevista para a
  v0.1.1, deixada de fora desta versão por decisão explícita — mexer no
  caminho de desenho antes de publicar trocaria um problema medido por um
  risco desconhecido.
- **Linux ARM** não foi construído nem testado.
- O catálogo de módulos **não é fechado** por desenho: a fase didática
  corre em paralelo com módulos novos.

### Licença

AGPL-3.0-or-later. O JUCE é usado sob AGPLv3, sem licença comercial — ver
`apps/juce/LICENSE_STATUS.md`.

---

## English

### v0.1.0 — prepared, not yet tagged

Held back by the documented listening session (`dossies/VALIDACAO_v0.1.0.md`,
Part A), which is the hard gate for publication layer 2 and cannot be
closed by code.

First publishable version of the instrument: a generative modular
environment that **sounds on load**, with no MIDI and no audio input.

- **58 DSP modules** across eight families, each with a written dossier
  and tests.
- **The cable as an object** — gain, probabilistic conductance, relation
  (RingMod / Fold / Difference) and rupture that leaves a scar: a cut
  decays instead of clicking.
- **Three-layer connection model** (matrix, constellation, semantic), all
  serialised into the patch.
- **Generative composition**: reproducible seed, live variation, and the
  MUTATE / EVOLVE / CROSS genetic operations.
- **Cross-platform JUCE app** as the release artefact, in four languages,
  with a 24-step undo ring that covers every cable made or cut. The X11
  panel remains a development tool; deliberate divergences are tabulated
  in `apps/juce/PARIDADE.md`.
- **Output safety stage** (non-finite sanitising plus a ±0.891251
  ceiling) and **two named recording taps** — `post-safety` (what you
  heard) and `pre-safety` (before the protection).
- **BS.1770-4 / EBU R128 metering with true-peak**, and a declared
  **streaming target** (−14 LUFS integrated, −1 dBTP ceiling). Recording
  is **24-bit PCM**; the sample rate is whatever the device offers, and
  the ABOUT card shows it alongside the distance to the target. None of
  this normalises the signal — the meter never touches it.
- The audio thread never waits on the UI: it takes the graph with
  `try_to_lock` and re-emits the last block with a ramp back to unity if
  the UI holds it.
- **77 automated tests**, no window server or audio device required.

**Declared limitations.** Windows and macOS have **never been opened** —
CI proves the build and the package, not the behaviour on real hardware;
the author decided to publish under that condition, stated openly. The project now lives in its own
repository (private until publication), which is what made the
three-platform CI actually run.
Linux ARM is untested. The module catalogue is open by design.

AGPL-3.0-or-later; JUCE under AGPLv3, no commercial licence.
