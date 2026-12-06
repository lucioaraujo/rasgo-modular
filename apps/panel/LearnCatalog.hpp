#pragma once

#include <string>
#include <unordered_map>
#include "panel/UiLanguage.hpp"   // Lang, para o LEARN de módulo traduzido

// ============================================================================
// LearnCatalog — hover-learn (protótipo)
// ============================================================================
//
// Ver o estudo: `RASGO_MODULAR/dossies/ESTUDO_seed_composicao_generativa.md`
// §6. Precedente citado pelo autor: Antitotem e Navalha 2 (hover sobre
// controles/jacks → explicação). Silencioso por padrão — só com o modo
// Learn ligado (`[l]`). O texto vai numa CAIXA FIXA estilo terminal no
// rodapé da coluna esquerda do painel (não flutua sobre os módulos —
// modelo do `learnEditor` do ANTITOTEM), com os 3 níveis empilhados.
//
// 3 níveis por widget (mapeando short/basic/listening/experiment da
// conversa de origem):
//   `quick`      — nome + função imediata (1 linha)
//   `understand` — como funciona por baixo (1-2 linhas)
//   `explore`    — um experimento concreto pra fazer/ouvir
//
// Conteúdo é PRECISO POR MÓDULO — a mesma justificativa do
// `MODULE_DEVELOPMENT_STANDARD`: cada texto descreve o comportamento
// REAL daquele parâmetro/porta naquele módulo, não uma explicação
// genérica de "o que é um filtro" copiada de lugar nenhum.
//
// **Catálogo completo (2026-09-05)**: os 37 tipos de módulo do
// `moduleCatalog()` (`ModuleCatalog.hpp`) têm entrada — todo knob e todo
// jack de todo módulo instanciável no painel. `quick` está preenchido em
// tudo; `understand`/`explore` são mais densos nos mecanismos que valem
// explicar (ex.: por que `CLOCK.feel` precisa de RNG isolado, o alcance
// de captura do `PLL`, a assimetria de vactrol do `LPG`) e ficam vazios
// em parâmetros autoexplicativos (ex.: `MIXER.gain2`) — o padrão do
// `MODULE_DEVELOPMENT_STANDARD` de não escrever prosa por escrever.
// `rasgo_modular_core` continua sem saber o que é "aprendizado" — isto
// vive em `apps/panel/`.
//
// ---- IDIOMA: este catálogo é MONOLÍNGUE (português) --------------------
//
// Achado da revisão de idiomas em 26 set. 2026. O app tem interface,
// tutorial e cartões em QUATRO idiomas (en/pt/fr/es), mas o LEARN não tem
// suporte a idioma nenhum: quem roda em inglês recebe interface inglesa,
// tutorial inglês e explicações em PORTUGUÊS.
//
// Tamanho medido: 803 verbetes de widget + 58 de módulo, 86.328
// caracteres. Traduzir para os outros três é escrever ~259.000
// caracteres de prosa técnica.
//
// Não é trabalho de tradução automática. O comentário abaixo é explícito
// sobre o que este conteúdo é — "descreve o comportamento REAL daquele
// parâmetro naquele módulo", com coisas como a assimetria de vactrol do
// LPG e o alcance de captura do PLL. Passar isso por máquina produziria
// texto que parece explicação e não é.
//
// Decisão registrada em `PUBLICACAO.md` como limitação declarada. Se for
// traduzido por etapas, a ordem que rende mais por caractere é: os 58
// verbetes de MÓDULO primeiro (13.125 car., ~39.000 nos três idiomas) —
// eles respondem "para que serve este módulo", que é a pergunta de quem
// abre o rack pela primeira vez.
//
// A relação `Cable` (RingMod/Fold/Difference) TEM verbete desde 25 set.
// 2026 (`learnCable()`), depois que a sessão de escuta mostrou que a ideia
// central do instrumento estava escondida. O texto abaixo diz que ela
// "fica de fora" e ficou desatualizado nessa parte:
//
// A relação `Cable` (RingMod/Fold/Difference, `PESQUISA_MODULOS.md`
// item 3 da tabela de módulos) fica de fora — é propriedade do CABO, não
// um tipo do catálogo com knobs/jacks próprios; não há widget de painel
// pra ela hospedar hover-learn.

#include "panel/LearnEntry.hpp"
#include "panel/ReactiveLearn.hpp"
namespace rasgo::panel {

// O CABO, e não um módulo.
//
// Existe por um achado da sessão de escuta de 23 set. 2026: pedido a
// experimentar RING, FOLD, DIFF, AMT e COND, o autor respondeu "não achei
// esses módulos". E não achou porque não SÃO módulos — são propriedades
// do cabo, no inspector que abre ao clicar sobre ele. Nada no instrumento
// dizia isso: nem o tutorial, nem o LEARN, nem as instruções que eu mesmo
// escrevi no protocolo de validação.
//
// É o defeito mais caro da lista, porque o que estava escondido não era
// um recurso lateral: é a ideia que separa este instrumento de um modular
// comum — o cabo como objeto com estado, e não um fio que só liga.
//
// 2 out. 2026: o verbete existia só em PORTUGUÊS — aparecia assim mesmo com
// a interface em inglês, francês ou espanhol, e escapou da tradução do
// LEARN inteiro em 27 set. E dizia que a RELAÇÃO combina o cabo "com o
// sinal que já chegava no destino", com "SOMA" como normal: não é o que o
// motor faz. A relação combina o que atravessa com um SEGUNDO sinal, o
// companion (`Relation` em `SignalGraph.hpp`), e o normal é NONE. Corrigido
// junto com a caixa nova do cabo (GAIN, COND sempre, DESPLUGAR).
inline const LearnEntry& learnCable(const Lang lang = Lang::pt) {
    static const LearnEntry en{
        "a cable is an OBJECT, not a wire. Its look tells its state: "
        "thickness is gain, blinking is conduction, a badge is a relation. "
        "Click it to open its box (bottom right) and change them.",

        "every cable has GAIN (0 to 2, neutral in the middle) and "
        "conductance, COND — the chance of letting through at each moment, "
        "where the living intermittence comes from. Its RELATION combines "
        "what crosses it with a second signal, the companion: NONE just "
        "lets it through, RING multiplies, FOLD folds the signal driven by "
        "the companion, DIFF subtracts it; AMT says how much. A cable can "
        "also be BROKEN without being removed — the sound decays into a "
        "scar instead of cutting dead, and [space] breaks and restores them "
        "all at once.",

        "set a cable to RING with an oscillator as companion: the same "
        "wiring, another instrument — a badge with × appears on the cable, "
        "with a dotted line to the oscillator. Then drop COND to half: you "
        "hear the connection flicker and see the cable blink with it."};
    static const LearnEntry pt{
        "o cabo é um OBJETO, não um fio. O desenho mostra o estado dele: "
        "espessura é ganho, piscar é condução, selo é relação. Clique "
        "sobre ele para abrir a caixa (canto inferior direito) e mudar.",

        "todo cabo tem GANHO (0 a 2, neutro no meio) e condutância, COND — "
        "a chance de deixar passar em cada instante, de onde vem a "
        "intermitência viva. A RELAÇÃO combina o que atravessa o cabo com "
        "um segundo sinal, o companion: NONE só deixa passar; RING "
        "multiplica; FOLD dobra o sinal comandado pelo companion; DIFF o "
        "subtrai; AMT diz quanto. Um cabo também pode ser ROMPIDO sem ser "
        "removido — o som decai numa cicatriz em vez de cortar seco, e "
        "[espaço] rompe e reata todos de uma vez.",

        "ponha um cabo em RING com um oscilador como companion: a mesma "
        "fiação, outro instrumento — aparece no cabo um selo com ×, com um "
        "fio pontilhado até o oscilador. Depois baixe COND pela metade: "
        "você ouve a ligação falhar e vê o cabo piscar junto."};
    static const LearnEntry fr{
        "un câble est un OBJET, pas un fil. Son tracé montre son état : "
        "épaisseur = gain, clignotement = conduction, sceau = relation. "
        "Cliquez dessus pour ouvrir sa fenêtre (en bas à droite) et les "
        "changer.",

        "tout câble a un GAIN (0 à 2, neutre au milieu) et une conductance, "
        "COND — la chance de laisser passer à chaque instant, d’où vient "
        "l’intermittence vivante. Sa RELATION combine ce qui le traverse "
        "avec un second signal, le compagnon : NONE laisse simplement "
        "passer, RING multiplie, FOLD replie le signal piloté par le "
        "compagnon, DIFF le soustrait ; AMT dit combien. Un câble peut aussi "
        "être ROMPU sans être retiré — le son décroît en cicatrice au lieu "
        "de couper net, et [espace] les rompt et les rétablit tous d’un "
        "coup.",

        "mettez un câble en RING avec un oscillateur comme compagnon : le "
        "même câblage, un autre instrument — un sceau avec × apparaît sur le "
        "câble, avec un fil pointillé jusqu’à l’oscillateur. Puis baissez "
        "COND de moitié : vous entendez la liaison flancher et voyez le "
        "câble clignoter avec elle."};
    static const LearnEntry es{
        "un cable es un OBJETO, no un hilo. Su trazo muestra su estado: "
        "grosor = ganancia, parpadeo = conducción, sello = relación. Haga "
        "clic sobre él para abrir su caja (abajo a la derecha) y cambiarlos.",

        "todo cable tiene GANANCIA (0 a 2, neutra en el centro) y "
        "conductancia, COND — la probabilidad de dejar pasar en cada "
        "instante, de donde viene la intermitencia viva. Su RELACIÓN "
        "combina lo que lo atraviesa con una segunda señal, el compañero: "
        "NONE solo deja pasar, RING multiplica, FOLD pliega la señal guiada "
        "por el compañero, DIFF lo resta; AMT dice cuánto. Un cable también "
        "puede ser ROTO sin ser retirado — el sonido decae en una cicatriz "
        "en vez de cortarse seco, y [espacio] los rompe y restablece todos "
        "a la vez.",

        "ponga un cable en RING con un oscilador como compañero: el mismo "
        "cableado, otro instrumento — aparece en el cable un sello con ×, "
        "con un hilo punteado hasta el oscilador. Luego baje COND a la "
        "mitad: oye la conexión fallar y ve el cable parpadear con ella."};
    switch (lang) {
    case Lang::en: return en;
    case Lang::fr: return fr;
    case Lang::es: return es;
    default:       return pt;
    }
}

namespace detail {
using LearnTable =
    std::unordered_map<std::string, std::unordered_map<std::string, LearnEntry>>;

inline const LearnTable& learnTable() {
    static const LearnTable table = {
        {"RESONATOR", {
            {"freq", {
                "Fundamental do banco de modos (20–5000 Hz, +CV 1 V/oct). "
                "Os parciais são múltiplos disso (esticados por STRC).",
                "", ""}},
            {"structure", {
                "As razões dos parciais: 0 harmônico exato (1, 2, 3…), "
                "até 1 esticado/inarmônico (k·√(1+B·k²) — rigidez de "
                "barra/sino/corda grossa).",
                "Mesma fórmula de esticamento do ADDITIVE.stretch.", ""}},
            {"partials", {"Quantos modos no banco (1–24). 1 = quase um "
                         "FILTER BP muito ressonante.", "", ""}},
            {"decay", {
                "Tempo de anel (Q dos ressoadores): curto = pluck, longo "
                "= arco/drone. Nunca auto-oscila (pólos < 1).", "", ""}},
            {"damp", {
                "Amortecimento dos AGUDOS no anel — os parciais altos "
                "decaem antes dos graves (corda de verdade: ataque "
                "brilhante, cauda escura).", "", ""}},
            {"tilt", {
                "Inclinação espectral das amplitudes: <0 grave forte (a "
                "saída LOW domina), >0 agudo forte (HIGH domina), 0 "
                "plano. **Varrer TILT cruza LOW↔HIGH** — a relação entre "
                "as saídas é o processo (Three Sisters).", "",
                "RESONATOR.low → MIXER e .high → SWIRL; varra TILT e ouça "
                "a energia migrar entre os destinos."}},
            {"position", {
                "Onde a excitação 'bate' — um pente sobre a entrada que "
                "zera alguns parciais (o ponto de pluck de uma corda; "
                "0,5 = sem harmônicos pares).", "", ""}},
            {"mix", {"Seco (a excitação crua) ↔ ressoado. 0 = bypass "
                    "exato.", "", ""}},
            {"in:in", {
                "A EXCITAÇÃO — bata com o que quiser (DRUM, NOISE, uma "
                "voz); o ataque do som vira um maço. Livre → um ruído interno de −36 dB arqueia o banco "
                "(modo autônomo — canto de taça).", "", ""}},
            {"in:strike", {
                "Exciter embutido: cada borda de subida injeta uma "
                "rajada de ruído de ~3 ms (um maço). TRIGSEQ → STRK = o "
                "banco toca um ritmo.", "", ""}},
            {"in:freq_mod", {"CV 1 V/oct somada a FREQ.", "", ""}},
            {"out:low", {"Soma do 1/3 grave dos parciais (com MIX).", "",
                        ""}},
            {"out:mid", {"O 1/3 do meio.", "", ""}},
            {"out:high", {"O 1/3 agudo — cruza com LOW quando você varre "
                         "TILT.", "", ""}},
        }},
        {"FORMANT", {
            {"vowel", {
                "Posição na sequência de vogais A → E → I → O → U. "
                "Cada vogal é um conjunto de 5 formantes (picos "
                "espectrais); o knob interpola entre as vizinhas.",
                "Teoria fonte-filtro (Fant): a voz é uma fonte × o filtro "
                "do trato vocal; a vogal é onde os 5 formantes estão. "
                "Dados fonéticos de voz de baixo.",
                "Cabeie SEQUENCE → VOW: uma melodia de vogais sobre um "
                "drone."}},
            {"shift", {
                "Escala TODAS as frequências de formante (2^(shift·1,5), "
                "≈ 0,35× a 2,8×) — o comprimento do trato vocal: pra baixo "
                "= voz grande/grave, pra cima = voz pequena/aguda.",
                "É o formant shift — muda o timbre da voz sem mudar a "
                "altura da fonte.", ""}},
            {"res", {
                "Estreita as 5 bandas (largura ÷ (1 + res·8)). 0 = "
                "coloração sutil; 1 = bandas que cantam/apitam.",
                "Q = frequência ÷ largura de banda. Com res alto e ruído "
                "na entrada, cada vogal vira 5 tons senoidais.",
                "ENVELOPE → RES: a voz 'aperta' no ataque e relaxa."}},
            {"vocoder", {
                "Mistura para o modo VOCODER: os GANHOS das 5 bandas "
                "passam a seguir a energia do MODULADOR (jack MOD) em cada "
                "frequência de formante, em vez da tabela de vogal. 0 = "
                "FORMANT clássico; 1 = vocoder de 5 bandas.",
                "Vocoder de Homer Dudley (1938): (modulador → banco de "
                "seguidores de envelope por banda) × (portadora → banco "
                "de filtros). Aqui as 5 bandas de formante são as bandas "
                "do vocoder — grosso mas vocálico. Sem MOD cabeado, não "
                "faz efeito.",
                "Fala no MOD, um OSC/PAD rico no IN, VOCODER=1: o pad "
                "'fala'. VOWEL escolhe QUAIS 5 frequências vocodar."}},
            {"mix", {"Seco ↔ ressoado. 0 = passa-direto.", "", ""}},
            {"drift", {
                "Cada formante ganha um wobble lento e independente "
                "(±drift·3 %) — a voz respira. Determinístico (senos, "
                "sem RNG). 0 = estático.", "", ""}},
            {"in:in", {"A PORTADORA — o que vai ser moldado (um OSC "
                      "serra, um pad, NOISE). No modo vocoder é a voz "
                      "'sintética' que fala.", "", ""}},
            {"in:vowel", {"CV somada em VOWEL (LFO, SEQUENCE, envelope…).",
                         "", ""}},
            {"in:shift", {"CV somada em SHIFT.", "", ""}},
            {"in:mod", {"O MODULADOR do vocoder — o som cuja envoltória "
                       "espectral vai controlar as 5 bandas (uma voz, "
                       "um DRUM, uma gravação). Só faz efeito com VOCODER "
                       "> 0.", "", ""}},
            {"out:out", {
                "Seco + as 5 bandas, misturados por MIX, com limitador "
                "suave.", "", ""}},
        }},
        {"VOCODER", {
            {"bands", {
                "Quantas bandas de frequência (4–20). Poucas = 'robô' "
                "grosso; muitas (16–20) = fala inteligível.",
                "Vocoder de Homer Dudley (1938): a energia do MODULADOR "
                "por banda controla o ganho da mesma banda na PORTADORA. "
                "O `FORMANT` faz o mesmo com 5 bandas de vogal; este é o "
                "vocoder dedicado, banda larga.",
                "Voz no MOD, um pad/serra no CAR, BANDS=16: o pad fala. "
                "BANDS=6 = o vocoder dos anos 70."}},
            {"shift", {
                "Desloca as frequências da SÍNTESE em relação à análise "
                "(2^(shift·1,2)) — formant shift: pra cima = voz pequena, "
                "pra baixo = voz grande, sem mudar a fala.", "",
                "LFO → nada (não é entrada); mexa à mão pra uma voz que "
                "'cresce' na frase."}},
            {"attack", {
                "Ataque dos seguidores de envelope (1–60 ms). Curto = as "
                "consoantes cortam secas; longo = tudo amolece.", "", ""}},
            {"release", {
                "Release (20–600 ms). Curto = staccato/inteligível; longo "
                "= as sílabas borram uma na outra (pad falado).", "", ""}},
            {"sibilance", {
                "Quanto do AGUDO do modulador (> ~3,5 kHz) passa DIRETO — "
                "as fricativas (s, f, ch, x) que a análise de banda não "
                "pega. 0 = ceceio; alto = fala nítida.", "", ""}},
            {"freeze", {
                "Congela as envoltórias das bandas — a portadora fica "
                "'falando a última sílaba' para sempre. Tira o MOD depois "
                "de congelar e o pad segura.", "", ""}},
            {"mix", {"Portadora seca ↔ vocodada. 0 = bypass.", "", ""}},
            {"in:carrier", {
                "A PORTADORA — o que vai 'falar' (serra rica, pad, "
                "acorde, ruído). Livre → uma serra interna afinável por "
                "PIT.", "", ""}},
            {"in:mod", {
                "O MODULADOR — a voz/fala (ou DRUM, ou qualquer som "
                "rítmico) cuja envoltória espectral molda a portadora.",
                "", ""}},
            {"in:pitch", {"CV 1 V/oct pra a serra interna (só quando CAR "
                         "está livre).", "", ""}},
            {"out:out", {"A portadora moldada pelas bandas do modulador + "
                        "sibilância, com softclip.", "", ""}},
        }},
        {"FILTER", {
            {"cutoff", {
                "Frequência de corte — acima dela, o som é atenuado.",
                "Um filtro subtrativo tira energia acima (ou perto) do "
                "corte; abaixo dele o sinal passa quase sem mudança.",
                "Gire devagar e ouça o timbre escurecer. Depois conecte "
                "ENVELOPE.env em FC — o corte abre sozinho a cada nota."}},
            {"resonance", {
                "Realça as frequências perto do corte.",
                "Ressonância alta empurra o filtro pra perto da "
                "auto-oscilação — ele passa a soar quase como um oscilador.",
                "Suba RESO perto do máximo com CUT numa nota grave: o "
                "filtro começa a cantar sozinho, mesmo sem entrada."}},
            {"spread", {
                "Espalha as 3 saídas (low/center/high) em frequências "
                "diferentes.",
                "São 3 filtros \"irmãos\" na mesma base, afastados por "
                "SPRD — dá corpo de multimodo sem precisar de 3 módulos.",
                "Compare a saída ALL com SPRD=0 (um filtro só) e SPRD=1 "
                "(três bem separados)."}},
            {"drive", {
                "Ganho de entrada — empurra o sinal pra saturação suave.",
                "Satura ANTES do filtro: o grave que entra saturado muda "
                "o que sobra pra filtrar.",
                "Suba DRIVE com CUT baixo: o grave engorda antes de ser "
                "cortado."}},
            {"in:in", {"Entrada de áudio a filtrar.", "", ""}},
            {"in:cutoff_mod", {
                "CV (1 V/oct) que SOMA ao knob CUT.",
                "O cabo modula o corte por cima do valor do knob — girar "
                "CUT continua funcionando com o cabo plugado (motor "
                "aditivo).",
                ""}},
            {"in:res_mod", {"CV que soma a RESO.", "", ""}},
            {"in:spread_mod", {"CV que soma a SPRD.", "", ""}},
            {"out:low", {"Saída grave isolada (passa-baixa).", "", ""}},
            {"out:center", {"Saída ressonante central (passa-faixa).", "", ""}},
            {"out:high", {"Saída aguda isolada (passa-alta).", "", ""}},
            {"out:all", {
                "A soma das 3 saídas — a mais usada pra sair do filtro.",
                "", ""}},
        }},
        {"ENVELOPE", {
            {"loop", {"LOOP ligado: o envelope recomeça sozinho ao terminar — um ciclo A·D·R que toca sem gate (um gate reinicia a fase). O SUS não segura: vira o nível entre o DEC e o REL.", "", ""}},
            {"out:eoc", {"Um pulso no fim de cada envelope (ou de cada ciclo, com LOOP): para encadear envelopes, contar ciclos, disparar o próximo som.", "", ""}},
            {"attack", {
                "Tempo de subida — quanto leva pra chegar ao pico depois "
                "do gate.",
                "", ""}},
            {"decay", {
                "Tempo de queda depois do pico (ou até o SUS, se houver).",
                "", ""}},
            {"sustain", {
                "Nível em que o envelope segura enquanto o gate fica ligado.",
                "SUS=0 tira o platô — vira um AD (envelope de pluck, sobe "
                "e cai sozinho).",
                ""}},
            {"release", {
                "Tempo de queda depois que o gate desliga.", "", ""}},
            {"curve", {
                "Forma da curva — de côncava a convexa.",
                "Curvas convexas soam mais \"batidas\" (ataque percebido "
                "rápido); côncavas, mais suaves.",
                ""}},
            {"mode", {
                "TRIG: alterna ADSR ↔ AD (trigger).",
                "ADSR segura enquanto o gate fica alto; AD/trigger sempre "
                "completa o contorno inteiro, ignorando quanto tempo o "
                "gate fica ligado.",
                ""}},
            {"in:in", {
                "Entrada de áudio — o ENVELOPE embute um VCA: multiplica "
                "o áudio pelo contorno.", "", ""}},
            {"in:gate", {"Gate/trigger que dispara o envelope.", "", ""}},
            {"in:time_mod", {"CV que soma aos tempos (ATK/DEC/REL).", "", ""}},
            {"out:out", {"Áudio × o contorno (o VCA embutido).", "", ""}},
            {"out:env", {
                "O contorno em si, como CV — patcheável pra modular outro "
                "parâmetro (ex.: FILTER.cutoff).", "", ""}},
        }},
        {"WAVETABLE", {
            {"deform", {"O quanto a tabela é deformada (0 = a de sempre).", "", ""}},
            {"deform_mode", {"DOBRA (a forma dobrada sobre si) ou RASGO (a cada ciclo, a leitura salta para outro ponto da tabela, sem estalo).", "", ""}},
            {"freq", {
                "Frequência base. 1 V/oct pela entrada 1V/O.", "", ""}},
            {"fine", {"Afinação fina em cents (±100).", "", ""}},
            {"pos", {
                "Posição no eixo de FORMA: 0 = serra, ⅓ = quadrada, ⅔ = "
                "formante (vogal), 1 = seno. Soma com a CV de POS e o DRIFT.",
                "As 16 tabelas são geradas por uma receita espectral fixa "
                "no prepare() — sem arquivo de dados; band-limited em 10 "
                "mip-maps pra não aliasar em afinação alta.",
                "Cabeie ENVELOPE.env → POS: a forma abre junto com a nota."}},
            {"warp", {
                "Distorção de fase (Casio CZ / WAVE CUT do WAVE-6): "
                "comprime a primeira metade do ciclo numa janela que "
                "encolhe — de identidade (0) a quase-pulso brilhante (1).",
                "Não muda a tabela, só como a fase percorre ela — cria "
                "harmônicas altas de graça.", ""}},
            {"fm_amount", {"Profundidade da FM linear da entrada FM.", "", ""}},
            {"drift", {
                "Varredura lenta autônoma de POS — a wavetable respira. "
                "0 = determinístico.", "", ""}},
            {"in:pitch", {"CV 1 V/oct.", "", ""}},
            {"in:pos", {"CV somada em POS (LFO, envelope, DRIFT…).", "", ""}},
            {"in:fm", {"Áudio pra FM linear (× FM_AMOUNT).", "", ""}},
            {"in:capture", {
                "Áudio a capturar como tabela — de um AUDIO-IN, um OSC, "
                "qualquer saída de áudio do grafo.",
                "Sem cabo aqui, GRAB não faz nada e POS=1 é o seno "
                "procedural.", ""}},
            {"in:grab", {
                "Trigger: na borda de subida, pega 1024 amostras de "
                "CAPTURE (DC removido + normalizado) — vira o quadro no "
                "topo de POS (crossfade de ~0,9 a 1,0). Sem detecção de "
                "pitch: afine a fonte de ouvido.",
                "Cabeie CLOCK → GRAB: a tabela se renova a cada compasso.",
                ""}},
            {"out:out", {"A forma de onda varrida.", "", ""}},
        }},
        {"ADDITIVE", {
            {"tension", {"FIBRA: a tensão no feixe de parciais. Cada parcial carrega na proporção do quanto soa; quando passa do seu limiar, RASGA — estala e cala — e a carga vai às vizinhas (avalanches). O fundamental nunca rasga. 0 = o ADDITIVE de sempre.", "", ""}},
            {"in:tension", {"CV somada à TENS — um envelope ou um LFO lento aqui é pressão que se acumula.", "", ""}},
            {"in:reset", {"Tece um feixe novo: todas as fibras inteiras, outros limiares.", "", ""}},
            {"out:tear", {"Um pulso a cada fibra que rasga (numa avalanche, um pulso).", "", ""}},
            {"out:intact", {"A fração do feixe ainda inteira (1 = nenhuma cicatriz; perto de 0 = só o fundamental).", "", ""}},
            {"freq", {
                "Frequência base. 1 V/oct pela entrada 1V/O.", "", ""}},
            {"fine", {"Afinação fina em cents (±100).", "", ""}},
            {"tilt", {
                "Brilho — a inclinação do espectro. 0 = escuro (harmônicas "
                "caem rápido, ~k^-2,6); 1 = quase plano (todas as 64 "
                "parciais fortes).",
                "É o oposto de um filtro: em vez de cortar agudo, você "
                "escolhe quanta energia cada parcial recebe na construção.",
                "Cabeie ENVELOPE.env → TILT: o timbre abre o brilho junto "
                "com a nota."}},
            {"odd", {
                "Balanço ímpar/par das parciais. 0 = série cheia; +1 = só "
                "ímpares (quadrada, clarinete, oco brilhante); −1 = só "
                "pares (uma oitava acima, som anasalado).", "", ""}},
            {"stretch", {
                "Inarmonicidade — estica ou comprime as parciais. 0 = "
                "harmônico (razão k); +1 = esticado (sino, metal, piano "
                "agudo); −1 = comprimido (parciais juntas, batimento "
                "denso).",
                "razão_k = k + stretch·0,004·k·(k−1) — o efeito é "
                "quadrático: quase nada nas primeiras parciais, forte nas "
                "de cima.",
                "Module STRCH com um LFO lento: o som metaliza e volta."}},
            {"comb", {
                "Pente espectral: cava vales no espectro. 0 = plano; 1 = "
                "12 dentes, vales fundos — formante grosseiro ou efeito de "
                "filtro em pente, sem filtrar nada.",
                "g_k = (1−comb) + comb·(0,5 + 0,5·cos(2π·dentes·k/64)), "
                "dentes = 1 + 11·comb.", ""}},
            {"fm_amount", {"Profundidade da FM linear da entrada FM.", "", ""}},
            {"drift", {
                "Cintilância — cada parcial ganha um micro-desafino e uma "
                "respiração de amplitude de senóides lentas. 0 = "
                "determinístico.",
                "Sem RNG: é a soma de senóides incomensuráveis, então o "
                "percurso não repete mas o render é reprodutível.", ""}},
            {"in:pitch", {"CV 1 V/oct.", "", ""}},
            {"in:tilt", {"CV somada em TILT.", "", ""}},
            {"in:stretch", {"CV somada em STRCH.", "", ""}},
            {"in:fm", {"Áudio pra FM linear (× FM_AMOUNT).", "", ""}},
            {"out:out", {
                "A soma das 64 parciais, com seguidor de ganho + tanh "
                "pra não estourar.", "", ""}},
        }},
        {"OPERATOR", {
            {"freq", {
                "Frequência do operador A. 1 V/oct pela entrada 1V/O.",
                "", ""}},
            {"fine", {"Afinação fina em cents (±100).", "", ""}},
            {"algo", {
                "Qual operador modula qual — 8 algoritmos, de 0 (A→B→C→D, "
                "o mais 'FM') a 7 (A,B,C,D em paralelo, aditivo/órgão).",
                "A ordem é sempre A→B→C→D e só A tem feedback, então não "
                "há laço entre operadores — o cálculo é uma passada.",
                "Comece no 0 com INDEX médio e gire ALGO devagar: o "
                "espectro se reorganiza a cada passo."}},
            {"ratio_b", {
                "Razão de frequência do operador B em relação a A, "
                "QUANTIZADA: 0,5 / 1 / 1,5 / 2 / 2,5 / 3 / 4 / 5 / 7 / 9.",
                "Inteira = harmônico (timbre musical); quebrada (2,5) = "
                "inarmônico (sino, metal). É o QUANTIZER da altura, mas "
                "pro timbre.", ""}},
            {"ratio_c", {"Razão do operador C (mesma tabela).", "", ""}},
            {"ratio_d", {"Razão do operador D (mesma tabela).", "", ""}},
            {"index", {
                "Profundidade de modulação global. 0 = os 4 operadores "
                "são senóides puras; 1 ≈ 6 ciclos de desvio de fase "
                "(bem brilhante).",
                "Na FM, o índice controla quantas bandas laterais "
                "aparecem e com que força (as funções de Bessel de "
                "Chowning).",
                "Cabeie ENVELOPE.env → IDX: o ataque brilhante que "
                "escurece na cauda — o 'som DX'."}},
            {"feedback", {
                "O operador A modula a própria fase (média das 2 últimas "
                "amostras, à la DX7).",
                "Sozinho já leva a senóide de A a um dente-de-serra — "
                "uma fonte de harmônicos sem precisar de outro operador.",
                ""}},
            {"drift", {
                "Micro-desafino lento e independente por operador. "
                "Determinístico (soma de senos, sem RNG). 0 = sem "
                "desafino.", "", ""}},
            {"in:pitch", {"CV 1 V/oct.", "", ""}},
            {"in:index", {"CV somada em INDEX.", "", ""}},
            {"out:out", {
                "A soma das portadoras do algoritmo, ÷ nº de portadoras "
                "+ softclip.", "", ""}},
        }},
        {"SPECTRA", {
            {"voices", {
                "Quantas senóides o banco de re-síntese usa (2–24). Poucas "
                "= caricatura do espectro; muitas = re-síntese fiel. Cada "
                "voz herda um dos parciais mais fortes que a análise achou.",
                "Resíntese espectral (Panharmonium / phase vocoder): o "
                "módulo OUVE `in`, acha os picos do espectro de curto "
                "prazo e re-oscila. O `ADDITIVE` constrói do zero; aqui o "
                "material é o som que entra.",
                "VOICE baixo + STRETCH = uma sombra inarmônica do som. "
                "OSC/ADDITIVE → IN, VOICE alto = quase um clone."}},
            {"blur", {
                "Quão RÁPIDO cada voz persegue o parcial que herdou: 0 = "
                "trava no som (transientes passam), 1 = arrasta ~0,6 s "
                "(borra, coro fantasma, o som 'derrete').",
                "É a constante de tempo do deslize freq/amp das vozes — "
                "sem zíper em qualquer posição.", ""}},
            {"shift", {
                "Transpõe a RE-SÍNTESE (±2 oitavas, +CV 1 V/oct em PIT) "
                "sem tocar na análise — pitch-shift de espectro, formante "
                "junto.", "", "LFO → PIT: o espectro sobe e desce inteiro."}},
            {"stretch", {
                "Afasta/junta os parciais da re-síntese em torno do meio "
                "→ inarmônico (sino, metal) sem mexer na altura percebida.",
                "", ""}},
            {"tone", {
                "Inclinação espectral da saída: <0 abafa os agudos das "
                "vozes, >0 realça. 0 = fiel à análise.", "", ""}},
            {"jitter", {
                "Wobble lento e SEMEADO na frequência de cada voz "
                "(±3 %·jitter) — a re-síntese 'respira', nunca idêntica. "
                "Determinístico. 0 = estático.", "", ""}},
            {"freeze", {
                "Congela os alvos das vozes: a análise para, o banco "
                "continua oscilando no último espectro. Pad infinito a "
                "partir de qualquer som.",
                "É o *spectral freeze* clássico. Tire a entrada depois de "
                "congelar e a nota fica.", "FRZ ← gate do CLOCK: janelas "
                "de espectro fixo alternando com o som vivo."}},
            {"mix", {"Seco (o que entra em IN) ↔ ressintetizado. 0 = "
                    "bypass. Sem IN, só o molhado importa.", "", ""}},
            {"in:in", {
                "O som a ANALISAR — qualquer voz, um DRUM, uma gravação. "
                "Livre → um ruído interno de −30 dB com dois parciais que "
                "derivam devagar (semeados) alimenta a análise: SPECTRA "
                "sozinho é um drone tonal que evolui.", "", ""}},
            {"in:pitch", {"CV 1 V/oct somada a SHIFT.", "", ""}},
            {"in:freeze", {"Gate: enquanto alto, congela (= o toggle "
                          "FRZ).", "", ""}},
            {"out:out", {"Canal esquerdo do banco re-sintetizado + MIX.",
                        "", ""}},
            {"out:r", {"Canal direito — vozes ímpares/pares "
                      "panoramizadas.", "", ""}},
        }},
        {"PULSAR", {
            {"freq", {
                "Taxa de repetição dos pulsarets = a ALTURA (20–2000 Hz, "
                "+CV 1 V/oct). Cada disparo lança um grão; o silêncio "
                "entre eles é o que define a nota.",
                "Síntese pulsar (Curtis Roads): um trem de pulsarets — "
                "grão curto + silêncio, período total p. freq = 1/p.",
                "SEQUENCE.pitch → PIT: uma melodia. Abaixe até ~30 Hz e "
                "cada pulsaret vira um evento separado (ritmo)."}},
            {"formant", {
                "Frequência interna do pulsaret = o TIMBRE, INDEPENDENTE "
                "da altura (0,1–8×, +CV). Baixo = oco/formântico; alto = "
                "brilhante/nasal. NÃO desafina.",
                "É a segunda frequência da síntese pulsar: formant = 1/d "
                "(d = duração do pulsaret). O pente harmônico fica em "
                "múltiplos de freq; formant só move o ENVELOPE espectral.",
                "LFO → FQM: um 'wah' sem filtro. Em formante≈1 o pulsaret "
                "preenche o período todo (duty 100 %)."}},
            {"shape", {
                "Forma do pulsaret: 0 = 1 ciclo de seno; até 1 = 2–3 "
                "ciclos + um harmônico agudo (pulso mais estreito e "
                "rico).", "", ""}},
            {"window", {
                "Envelope do grão: 0 ≈ retangular (transientes duros, "
                "brilhante), 0,4 = Hann (limpo), 1 = expodec (ataque "
                "rápido + cauda — percussivo).",
                "A janela do grão granular. Retangular vaza banda larga "
                "nas bordas; Hann/expodec suavizam.", ""}},
            {"jitter", {
                "Desvio Rasgo SEMEADO no período e na amplitude de cada "
                "pulsaret — de trem rígido a nuvem irregular. "
                "Determinístico (reproduz com o seed).", "", ""}},
            {"mask", {
                "Probabilidade de PULAR um pulsaret (Roads): 0 = trem "
                "cheio, 1 = quase tudo silêncio. Rareia a textura sem "
                "mudar a altura.",
                "O masking da síntese pulsar — cria padrões rítmicos "
                "burlescos por subtração.", ""}},
            {"spread", {
                "Pulsarets alternados jogados para L/R (± spread) — "
                "largura estéreo por granulação. 0 = mono.", "", ""}},
            {"level", {"Saída, com softclip (tanh) antes.", "", ""}},
            {"in:pitch", {"CV 1 V/oct somada a FREQ.", "", ""}},
            {"in:formant_mod", {
                "CV (em oitavas) somada a FORMANT — move o timbre sem "
                "tocar na altura.", "", ""}},
            {"out:out", {"Canal esquerdo (mono se SPREAD=0).", "", ""}},
            {"out:r", {"Canal direito.", "", ""}},
        }},
        {"OSC", {
            {"freq", {
                "Frequência base do oscilador.",
                "1 V/oct: f = freq · 2^(fine/1200) · 2^(pitch) · 2^(drift).",
                "Conecte SEQUENCE.pitch em 1V/O e ouça a melodia "
                "quantizada tocar o OSC."}},
            {"fine", {
                "Afinação fina em cents (±100).", "",
                "Desafine dois OSC em ±5 cents e some as saídas — "
                "batimento de coro."}},
            {"pw", {
                "Largura de pulso — só afeta a saída PLS.",
                "Em 0,5 o pulso é onda quadrada; nos extremos vira um "
                "trem de picos finos.",
                "Module PWM com um LFO lento e ouça o pulso \"respirar\"."}},
            {"fm_amount", {
                "Quantidade de FM linear through-zero pela entrada FM.",
                "dp pode ficar negativo — a fase anda pra trás, FM de "
                "verdade (não a FM de fase, que \"quebra\" em áudio-rate).",
                "Suba FM com outro OSC na entrada FM: em taxa de áudio "
                "vira timbre metálico."}},
            {"drift", {
                "Passeio lento e correlacionado na afinação (±meio "
                "semitom no máximo).",
                "", "drift=0 é determinístico; suba aos poucos pra um "
                "vibrato natural bem lento."}},
            {"pd", {"Phase distortion, só na saída SIN: a fase é dobrada antes do seno e ele ganha brilho, até uma forma parecida com uma serra — sem filtro. Um envelope aqui varre o timbre.", "", ""}},
            {"unison", {"Unísono, só na saída SAW: sete serras desafinadas em torno da nota (como o supersaw). O volume não sobe. 0 = uma serra só.", "", ""}},
            {"sub_div", {"A subdivisão do SUB: a nota dividida por 2 a 16 — a série sub-harmônica embaixo da nota. 2 = uma oitava abaixo, 4 = duas, 3 = uma oitava e uma quinta abaixo.", "", ""}},
            {"in:sub_cv", {"CV no divisor do SUB: +1/15 V sobe um divisor (1 V = a faixa inteira). Um TURING ou SEQUENCE aqui faz o grave caminhar pela série sub-harmônica. A troca entra na volta do oscilador, sem estalo.", "", ""}},
            {"sub_2", {
                "Sub-oscilador uma oitava (desligado) ou duas (ligado) "
                "abaixo.", "", ""}},
            {"sync_enable", {
                "Liga a resposta ao jack SYNC (hard sync).",
                "Borda de subida em SYNC reinicia a fase do oscilador "
                "principal (e do SUB, que acompanha).",
                "Toque um OSC2 lento em SYNC com SYNC_ENABLE ligado: a "
                "afinação do OSC principal \"trava\" na do OSC2."}},
            {"prox", {
                "Mistura com uma versão abafada de si mesmo — "
                "\"profundidade\" sem precisar de outro módulo.",
                "prox=0 é exatamente a saída crua; subindo, mistura um "
                "passa-baixa de 1 polo bem suave por cima.",
                "Suba PROX devagar numa saída SAW rica em harmônicos: o "
                "som escurece sem precisar de um FILTER."}},
            {"in:pitch", {"CV 1 V/oct — soma ao FREQ.", "", ""}},
            {"in:fm", {"Entrada de FM through-zero.", "", ""}},
            {"in:pwm", {"CV que soma ao PW.", "", ""}},
            {"in:sync", {"Trigger de hard sync (precisa de SYNC_ENABLE).",
                        "", ""}},
            {"out:sine", {"Saída senoidal.", "", ""}},
            {"out:tri", {"Saída triangular.", "", ""}},
            {"out:saw", {"Saída dente-de-serra (antialias PolyBLEP).", "", ""}},
            {"out:pulse", {"Saída de pulso (largura = PW).", "", ""}},
            {"out:sub", {"Sub-oscilador (uma ou duas oitavas abaixo).", "", ""}},
        }},
        {"VCA", {
            {"saturation", {"A cor do par diferencial (OTA): satura a ENTRADA antes do ganho, então o caráter não depende do volume. 0 = o VCA limpo de sempre; 1 = bem saturado (com antialiasing).", "", ""}},
            {"level1", {
                "Ganho manual do canal 1.",
                "ganho = LVL1 + CV1_AMOUNT · cv1 — o knob continua vivo "
                "com CV conectada (soma por PORTA, não por "
                "connectToParameter).",
                ""}},
            {"level2", {"Ganho manual do canal 2 (igual ao canal 1).", "", ""}},
            {"cv1_amount", {
                "Atenuversor da entrada CV1 (−1..1) — soma ao LVL1.", "", ""}},
            {"cv2_amount", {
                "Atenuversor da entrada CV2 (−1..1) — soma ao LVL2.", "", ""}},
            {"response1", {
                "0 = linear (bom pra somar CV), 1 = exponencial "
                "(\"dB-linear\", bom pra volume de áudio).",
                "ganho_final = ganho^(1+3·resp).", ""}},
            {"response2", {"Igual ao RSP1, pro canal 2.", "", ""}},
            {"drift", {
                "Oscilação lenta e correlacionada nos dois ganhos "
                "(±~3% no máximo) — \"o VCA respira\".", "", ""}},
            {"in:in1", {"Entrada de áudio ou CV do canal 1.", "", ""}},
            {"in:cv1", {"CV de controle do ganho do canal 1.", "", ""}},
            {"in:in2", {"Entrada de áudio ou CV do canal 2.", "", ""}},
            {"in:cv2", {"CV de controle do ganho do canal 2.", "", ""}},
            {"out:out1", {"Saída do canal 1.", "", ""}},
            {"out:out2", {"Saída do canal 2.", "", ""}},
            {"out:sum", {"out1 + out2, com teto suave — mini-mixer de 2 "
                        "canais de brinde.", "", ""}},
        }},
        {"ARP", {
            {"chord", {"O acorde a arpejar — os 10 formatos do CHORD: uníssono, oitavas, quinta, maior, menor, sus4, maj7, min7, dim, add9. A CV CHD soma.", "", ""}},
            {"inversion", {"Inversão (0–3): as notas mais graves sobem uma oitava — o mesmo acorde com outra nota embaixo.", "", ""}},
            {"octaves", {"Quantas oitavas o arpejo percorre (1–4).", "", ""}},
            {"mode", {"O caminho pelas notas: 0 sobe, 1 desce, 2 ida e volta, 3 ida e volta repetindo as pontas, 4 aleatório, 5 embaralhado (cada ciclo uma permutação), 6 divergir (do centro para fora), 7 convergir (de fora para o centro).", "Aleatório e embaralhado são SEMEADOS: o mesmo patch toca a mesma sequência. Divergir/convergir é desvio Rasgo.", ""}},
            {"skip", {"Desvio Rasgo: chance de pausa em cada passo (0–1) — o arpejo respira. Semeado: determinístico.", "", "SKIP ~0,3 com o modo embaralhado: uma linha que parece improvisada."}},
            {"rate", {"Velocidade do relógio interno (0,01–40 Hz), usado quando CLK está livre — o ARP soa ao carregar.", "", ""}},
            {"gate_len", {"Duração de cada nota, como fração do passo (5–95 %).", "", ""}},
            {"in:clock", {"Clock externo: uma nota por pulso. Livre → o relógio interno (RATE).", "", "CLOCK.euclid → CLK: o arpejo no ritmo euclidiano."}},
            {"in:reset", {"Volta ao começo do ciclo no próximo passo.", "", ""}},
            {"in:root", {"A tônica em 1 V/oct. Aceita direto a saída ROOT do HARMONY: o arpejo anda com a progressão (desvio Rasgo).", "", "HARMONY.root → ROOT, HARMONY.advance ← um CLOCK lento: progressão arpejada."}},
            {"in:chord_cv", {"CV que soma ao CHORD: cada 1/9 troca de formato.", "", ""}},
            {"out:pitch", {"A nota atual em 1 V/oct. Plugue no PITCH de um OSC, WAVETABLE, STRING…", "", ""}},
            {"out:gate", {"O gate de cada nota (nada nos passos pulados pelo SKIP). Plugue num ENVELOPE ou no TRIG de uma voz.", "", ""}},
            {"out:eos", {"Pulso no começo de cada ciclo do arpejo.", "", "EOS → ADVANCE do HARMONY: o acorde muda a cada volta do arpejo."}},
        }},
        {"CELL", {
            {"rule", {"A regra do autômato (0–255, Wolfram): como cada célula nasce da vizinhança. 30 e 110 são caóticas; 90 desenha triângulos; 184 anda como tráfego.", "", ""}},
            {"cells", {"Quantas células tem a linha (8–24). A linha é circular: a última é vizinha da primeira.", "", ""}},
            {"head", {"Onde a cabeça lê a linha: a célula sob ela dá o gate; as três seguintes escolhem a nota.", "", ""}},
            {"rate", {"Velocidade do relógio interno (0,05–30 Hz), usado quando CLK está livre — uma geração por pulso. O CELL soa ao carregar.", "", ""}},
            {"mutate", {"Desvio Rasgo: chance, a cada geração, de inverter uma célula (semeada). A regra nunca congela de todo.", "", ""}},
            {"range", {"Oitavas extras (0–2): cada uma entra quando a célula seguinte está viva. 0 = só os 8 graus da pentatônica.", "", ""}},
            {"gate_len", {"Duração de cada gate, como fração do passo (5–95 %).", "", ""}},
            {"in:clock", {"Clock externo: uma geração por pulso. Livre → o relógio interno (RATE).", "", ""}},
            {"in:reset", {"Sorteia uma linha nova (semeada) e recomeça.", "", ""}},
            {"in:rule_cv", {"CV somada à regra: 0–1 percorre as 256 regras.", "", ""}},
            {"out:pitch", {"A nota em 1 V/oct: as três células depois da cabeça, como número binário, escolhem um grau da pentatônica maior.", "", ""}},
            {"out:gate", {"Gate quando a célula sob a cabeça está viva.", "", ""}},
            {"out:density", {"A fração de células vivas (0–1): uma CV que segue a vida da linha.", "", ""}},
            {"out:eos", {"Pulso quando a linha morre ou para e renasce sozinha.", "", ""}},
        }},
        {"MARKOV", {
            {"temp", {"Desvio Rasgo: a temperatura do sorteio. 0 = sempre a transição mais provável (repete o que aprendeu); 1 = as probabilidades aprendidas; 2 = quase uniforme (inventa).", "", ""}},
            {"memory", {"Quanto lembra: 1 = nunca esquece; perto de 0 = as transições antigas desbotam e a cadeia segue o que está tocando agora.", "", ""}},
            {"octave", {"Transpõe a saída em oitavas (−2..+2).", "", ""}},
            {"rate", {"Velocidade do relógio interno (0,05–30 Hz), quando CLK está livre. O MARKOV soa ao carregar, numa caminhada pentatônica.", "", ""}},
            {"gate_len", {"Duração de cada nota, como fração do passo (5–95 %).", "", ""}},
            {"learn", {"Ligado: aprende o que chega em LRN.P/LRN.G. Desligado: congela o que aprendeu e só improvisa.", "", ""}},
            {"in:clock", {"Clock externo: uma nota por pulso. Livre → o relógio interno (RATE).", "", ""}},
            {"in:learn_pitch", {"A altura a aprender, em 1 V/oct (só a classe de altura conta: 12 notas).", "", ""}},
            {"in:learn_gate", {"Cada gate aqui lê LRN.P e conta uma transição da nota anterior para esta.", "", ""}},
            {"in:reset", {"Esquece tudo e volta à caminhada pentatônica.", "", ""}},
            {"out:pitch", {"A nota improvisada em 1 V/oct, na oitava da última nota aprendida.", "", ""}},
            {"out:gate", {"O gate de cada nota improvisada.", "", ""}},
            {"out:surprise", {"Desvio Rasgo: quão improvável foi a nota tocada (0 = a esperada, 1 = a mais rara). Uma CV para mover o resto do patch.", "", ""}},
        }},
        {"COHERENCE", {
            {"window", {"Quantas notas a COERÊNCIA lembra para medir a ordem (4–32).", "", ""}},
            {"threshold", {"A partir de que ordem a linha conta como previsível demais (0–1). Acima disto, a pressão sobe.", "", ""}},
            {"patience", {"Quantas notas previsíveis seguidas até romper (1–16). A pressão sobe 1/PAC por nota; uma nota imprevisível a corta pela metade.", "", ""}},
            {"scar", {"A cicatriz: por quantas notas, depois de romper, a pressão não sobe (0–16).", "", ""}},
            {"in:pitch", {"A linha a escutar, em 1 V/oct (só a classe de altura conta: 12 notas).", "", ""}},
            {"in:gate", {"Cada gate aqui é uma nota. Sem cabo, conta uma nota quando a classe de altura muda.", "", ""}},
            {"in:reset", {"Esquece a janela e zera a pressão.", "", ""}},
            {"out:order", {"A ordem da linha (0–1): 1 = sempre a mesma nota; 0 = as 12 por igual. É 1 menos a entropia de Shannon da janela.", "", ""}},
            {"out:pressure", {"A pressão acumulada (0–1): sobe com ordem seguida e vira o pulso de COLAPSO ao romper.", "", ""}},
            {"out:collapse", {"Um pulso quando a ordem rompe — para resetar um sequenciador, chutar um pêndulo, abrir um filtro.", "", ""}},
            {"out:surprise", {"Quão rara era a nota que acabou de soar, na janela antes dela (0 = a mais comum, 1 = nunca ouvida).", "", ""}},
        }},
        {"LADDER", {
            {"cutoff", {"A frequência de corte (20 Hz–20 kHz). O pico da ressonância fica exatamente aqui, em qualquer DIODO.", "", ""}},
            {"resonance", {"A realimentação da escada: o pico no corte cresce e, perto de 1, a escada auto-oscila numa senoide afinada no CUT. RESO 1 é o limiar calculado para cada DIODO.", "", ""}},
            {"drive", {"Empurra a entrada contra a saturação do laço (até ≈ +18 dB): o som comprime e encorpa; o nível de saída é compensado.", "", ""}},
            {"comp", {"Compensação do grave: quando a ressonância sobe, a escada perde o grave. Em 1 o ganho no grave volta a 1 com qualquer RESO; em 0, o grave afunda como na escada original.", "", ""}},
            {"diode", {"O acoplamento entre os degraus: 0 = transistor (degraus isolados, redondo); 1 = diodo (cada degrau carrega o vizinho, ácido); no meio, escadas que não existem em circuito.", "", ""}},
            {"in:in", {"O áudio a filtrar.", "", ""}},
            {"in:cutoff_mod", {"CV no corte, 1 V/oct: um envelope aqui faz o baixo subtrativo; uma nota aqui afina a auto-oscilação.", "", ""}},
            {"in:res_mod", {"CV somada à RESO.", "", ""}},
            {"out:lp4", {"Passa-baixas de 24 dB/oct (os quatro degraus).", "", ""}},
            {"out:lp2", {"Passa-baixas de 12 dB/oct (a tomada do 2º degrau, com a mesma realimentação): mais brilho, mesma ressonância.", "", ""}},
        }},
        {"ACCENT", {
            {"metric", {"Peso da causa MÉTRICA: o 1º tempo de cada ciclo de CICLO notas é forte; os outros pesam pela hierarquia (num ciclo de 8: o 5º ½, o 3º e o 7º ¼).", "", ""}},
            {"leap", {"Peso do SALTO: quanto maior o intervalo desde a nota anterior, mais acento (uma oitava ou mais = inteiro).", "", ""}},
            {"apex", {"Peso do ÁPICE: a nota mais aguda das últimas 8 é acentuada — o ponto alto da frase.", "", ""}},
            {"external", {"Peso do acento de FORA (entrada ACC): o CLOCK, o TRIGSEQ, o PHRASE e o BOUNCE servem.", "", ""}},
            {"agogic", {"Peso do acento AGÓGICO: quando a nota anterior durou bem mais que a média, esta é acentuada (o módulo só sabe a duração quando a nota acaba).", "", ""}},
            {"synco", {"Peso da SÍNCOPE: um acento de fora que cai num tempo fraco do ciclo pesa mais.", "", ""}},
            {"cycle", {"O tamanho do ciclo métrico, em notas (2–16).", "", ""}},
            {"rotate", {"Rotação: o tempo forte migra uma posição a cada tantos ciclos (0 = parado; 1 = a cada ciclo). A métrica fica, a fase anda.", "", ""}},
            {"inherit", {"Herança: parte do acento passa à nota seguinte e desbota pela metade a cada nota — uma cauda, não outro acento.", "", ""}},
            {"suppress", {"Supressão: depois de um acento forte, o seguinte custa mais — evita que tudo fique acentuado.", "", ""}},
            {"depth", {"Profundidade das saídas VCA, FC e DEC.", "", ""}},
            {"in:gate", {"Cada borda de subida é uma nota.", "", ""}},
            {"in:pitch", {"A altura da nota (1 V/oct), para o SALTO e o ÁPICE.", "", ""}},
            {"in:accent", {"Acento de fora (0–1, contínuo ou gate).", "", ""}},
            {"in:reset", {"Volta ao 1º tempo e apaga a cauda e a memória.", "", ""}},
            {"out:emphasis", {"A ênfase da nota (0–1), segura até a próxima.", "", ""}},
            {"out:vca", {"Ganho para um VCA: 1 no acento, até 0,6 sem acento (com PROF 1).", "", ""}},
            {"out:cutoff", {"Brilho em V/oct (até +2 oitavas): ligue no FC de um LADDER ou FILTER.", "", ""}},
            {"out:decay", {"Articulação em V/oct negativo: ligue no TIME de um ENVELOPE — o acento encurta a nota, como na 303.", "", ""}},
            {"out:sweep", {"O empilhamento da 303: cada nota sobe a carga pela sua ênfase e ela vaza devagar — acentos seguidos sobem, um sozinho não. Ligue no FC.", "", ""}},
            {"out:gate", {"O gate, só nas notas acentuadas (ênfase ≥ 0,5): para disparar um segundo som nos acentos.", "", ""}},
            {"out:level", {"A ênfase em degraus: 0, fraco, médio, forte (0, ⅓, ⅔, 1).", "", ""}},
        }},
        {"BLEFE", {
            {"truthfulness", {"A taxa de verdade: a chance de cada sinal ser verdade (confirmado depois da janela) e não blefe.", "", ""}},
            {"window", {"A janela de expectativa: quanto tempo depois do sinal a verdade se confirma (0,05–4 s).", "", ""}},
            {"memory", {"Quão depressa a confiança anda a cada resolução (média móvel): alto = esquece rápido.", "", ""}},
            {"threshold", {"Onde a confiança precisa cair, depois de ter sido construída, para ser traição.", "", ""}},
            {"seed", {"Semente do jogo: a mesma seed, as mesmas verdades e mentiras.", "", ""}},
            {"in:in", {"Cada gatilho é um sinal (o CLOCK, um ARP, uma nota).", "", ""}},
            {"in:reset", {"O perdão: a confiança volta ao neutro e a recusa acaba.", "", ""}},
            {"out:signal", {"O sinal — sempre o mesmo pulso, seja verdade ou blefe: ninguém distingue pelo som.", "", ""}},
            {"out:truth", {"A verdade escondida, no instante do sinal — para quem quiser trapacear.", "", ""}},
            {"out:confirm", {"A confirmação: um pulso quando a janela fecha e o sinal era verdade.", "", ""}},
            {"out:trust", {"A confiança (0–1): sobe com verdades, cai com blefes.", "", ""}},
            {"out:response", {"A resposta: um pulso na resolução com altura = confiança. Depois da traição, muda — a voz se recusa.", "", ""}},
            {"out:betrayal", {"Um pulso no instante da traição (só depois de a confiança ter passado de 0,65).", "", ""}},
        }},
        {"APOCRIFO", {
            {"mode", {"0 CORROÍDA: o passado volta ao contrário e roído, o presente se abaixa. 1 CORTE: o passado volta limpo, emendas no zero (corte de montagem). 2 PARÊNTESE: o agora gagueja enquanto o patch segue.", "", ""}},
            {"min_age", {"De quão longe, no mínimo, vem a citação (5–55 s; até 60 s de memória).", "", ""}},
            {"length", {"Quanto dura a citação (0,1–3 s). No PARÊNTESE, o trecho que gagueja é ¼ disto.", "", ""}},
            {"chance", {"Citações sozinhas: 0 = só por gatilho; 1 = uma a cada ~10 s, em média.", "", ""}},
            {"depth", {"Quanto o presente se abaixa sob a citação (CORROÍDA, PARÊNTESE).", "", ""}},
            {"seed", {"Semente: de onde vêm as citações e quando caem (com PROB).", "", ""}},
            {"in:in", {"O áudio que o APÓCRIFO escuta e lembra (a memória guarda a entrada, nunca a própria saída).", "", ""}},
            {"in:trigger", {"Cita agora (se já houver passado suficiente).", "", ""}},
            {"out:out", {"O áudio, com as citações.", "", ""}},
            {"out:active", {"Alto enquanto uma citação toca.", "", ""}},
            {"out:age", {"De quão longe veio a última citação (idade/60 s).", "", ""}},
        }},
        {"TAP", {
            {"beats", {"O compasso: de quantos em quantos tempos volta o UM (1–16).", "", ""}},
            {"spread", {"Quão irregular a contagem pode ser (o maior desvio relativo à mediana). Acima disto, o TAP não inventa um andamento.", "", ""}},
            {"in:tap", {"Cada gatilho é uma batida. Três ou mais seguidas definem o andamento; a primeira é o “um”.", "", ""}},
            {"in:reset", {"Esquece o andamento e a contagem.", "", ""}},
            {"out:clock", {"Um pulso a cada tempo, no andamento batido — ligue no EXT do CLOCK.", "", ""}},
            {"out:one", {"Um pulso no tempo forte (o “um”), a cada COMP tempos.", "", ""}},
            {"out:bpm", {"O andamento como CV (bpm/300).", "", ""}},
            {"out:locked", {"Alto quando há andamento.", "", ""}},
        }},
        {"FRONTEIRA", {
            {"threshold", {"A força mínima para uma fronteira (0,05–0,9): baixo = células curtas e muitas.", "", ""}},
            {"memory", {"Em quantas notas a referência (os máximos recentes) desbota.", "", ""}},
            {"min_notes", {"O tamanho mínimo de uma célula, em notas.", "", ""}},
            {"silence", {"Silêncio que fecha a frase na hora (0,3–4 s): um pulso em FIM.", "", ""}},
            {"in:pitch", {"A altura de quem toca (1 V/oct): SCOPE.PIT serve.", "", ""}},
            {"in:gate", {"Cada nota (SCOPE.ONS serve); o fim do gate mede a pausa.", "", ""}},
            {"out:boundary", {"Um pulso quando começa uma célula nova — uma nota depois (para saber se uma nota é fronteira é preciso ouvir a seguinte).", "", ""}},
            {"out:strength", {"A força de fronteira da última nota (0–1).", "", ""}},
            {"out:notes", {"O tamanho da última célula fechada (notas/16).", "", ""}},
            {"out:end", {"Um pulso quando o silêncio fecha a frase.", "", ""}},
        }},
        {"VERSUS", {
            {"pol_a", {"Quanto de A entra no MIX, com o zero no centro: à direita soma, à esquerda entra invertido.", "", ""}},
            {"pol_b", {"Quanto de B entra no MIX, com o zero no centro (padrão: invertido — o MIX é a diferença A − B).", "", ""}},
            {"offset", {"Um deslocamento somado ao MIX.", "", ""}},
            {"threshold", {"O limiar do COMP: o gate fica alto enquanto o MIX está acima dele.", "", ""}},
            {"hysteresis", {"A histerese: o COMP sobe acima de LIM + HIST/2 e desce abaixo de LIM − HIST/2 — não tremula com ruído.", "", ""}},
            {"in:a", {"O sinal A (áudio ou CV).", "", ""}},
            {"in:b", {"O sinal B (áudio ou CV).", "", ""}},
            {"in:threshold_cv", {"CV somada ao LIM: o limiar pode andar.", "", ""}},
            {"out:mix", {"A·A + B·B + OFS: somar, opor ou anular.", "", ""}},
            {"out:inv", {"O MIX invertido.", "", ""}},
            {"out:comp", {"A decisão: alto enquanto o MIX está acima do limiar.", "", ""}},
            {"out:cross", {"Um pulso a cada mudança do COMP (subida e descida).", "", ""}},
        }},
        {"EPICYCLE", {
            {"rate", {"A velocidade do primeiro círculo (0,01 Hz a 2 kHz): lento é gesto e ritmo; no áudio, a figura vira timbre.", "", ""}},
            {"circles", {"Quantos círculos (1–8), cada um girando na borda do anterior.", "", ""}},
            {"mode", {"As velocidades e os raios: QUADRADA (ímpares, 1/k) · SERRA (1, 2, 3…, 1/k) · FIB-RAIO (raios 1/Fₙ) · FIB-VELOC (velocidades Fₙ). Escolhas diferentes, nomeadas.", "", ""}},
            {"detune", {"Desafina as velocidades por números irracionais: com DESV > 0 a figura nunca fecha.", "", ""}},
            {"phase", {"A fase de partida de todos os círculos.", "", ""}},
            {"in:pitch", {"1 V/oct na velocidade: para tocar a figura como uma nota.", "", ""}},
            {"in:reset", {"Volta todos os círculos ao começo.", "", ""}},
            {"out:x", {"A coordenada X da figura (−1..1).", "", ""}},
            {"out:y", {"A coordenada Y da figura (−1..1).", "", ""}},
            {"out:radius", {"A distância do centro (0..1): pulsa quando os círculos se somam e se anulam.", "", ""}},
            {"out:angle", {"O ângulo da figura (0..1).", "", ""}},
            {"out:gate", {"Um pulso cada vez que Y cruza o zero subindo: o ritmo do desenho.", "", ""}},
        }},
        {"POLYGON", {
            {"n1", {"Os vértices do polígono 1 (0 = desligado, até 16): N pulsos igualmente espaçados por ciclo.", "", ""}},
            {"phi1", {"Gira o polígono 1 (até um lado): os mesmos vértices, deslocados.", "", ""}},
            {"out:g1", {"Os vértices do polígono 1.", "", ""}},
            {"n2", {"Os vértices do polígono 2 (0 = desligado, até 16): N pulsos igualmente espaçados por ciclo.", "", ""}},
            {"phi2", {"Gira o polígono 2 (até um lado): os mesmos vértices, deslocados.", "", ""}},
            {"out:g2", {"Os vértices do polígono 2.", "", ""}},
            {"n3", {"Os vértices do polígono 3 (0 = desligado, até 16): N pulsos igualmente espaçados por ciclo.", "", ""}},
            {"phi3", {"Gira o polígono 3 (até um lado): os mesmos vértices, deslocados.", "", ""}},
            {"out:g3", {"Os vértices do polígono 3.", "", ""}},
            {"n4", {"Os vértices do polígono 4 (0 = desligado, até 16): N pulsos igualmente espaçados por ciclo.", "", ""}},
            {"phi4", {"Gira o polígono 4 (até um lado): os mesmos vértices, deslocados.", "", ""}},
            {"out:g4", {"Os vértices do polígono 4.", "", ""}},
            {"cycle", {"A duração do ciclo comum, em segundos (sem cabo em CLK).", "", ""}},
            {"steps", {"Com cabo em CLK: o ciclo dura PASSO pulsos do relógio.", "", ""}},
            {"in:clock", {"O relógio: o ciclo passa a durar PASSO pulsos.", "", ""}},
            {"in:reset", {"Volta ao começo do ciclo.", "", ""}},
            {"out:coinc", {"Um pulso quando dois ou mais vértices caem juntos.", "", ""}},
            {"out:eos", {"Um pulso no fim de cada ciclo, quando todos realinham.", "", ""}},
            {"out:phase", {"A posição no ciclo (0..1).", "", ""}},
        }},
        {"VIA", {
            {"res", {"Porta RES: o sinal passa (o resistor).", "", ""}},
            {"diode", {"Porta DIODO: o sinal retificado (|x|·2 − 1) — a frequência dobra.", "", ""}},
            {"capacitor", {"Porta CAP: o estado do capacitor — o caminho lembra e solta devagar (MEM).", "", ""}},
            {"pulse", {"Porta PULSO: só a borda — o sinal virado limiar.", "", ""}},
            {"transistor", {"Porta TRANS: um tanh assimétrico com o capacitor (o transistor).", "", ""}},
            {"reflux", {"Porta REFLUXO: o sinal menos a memória do capacitor — uma corrente que volta alterada.", "", ""}},
            {"speaker", {"Porta FALAN: um corpo que ressoa em CORPO e satura — o cone que bate no limite.", "", ""}},
            {"memory", {"O tempo de carga do capacitor (1 ms – 2 s).", "", ""}},
            {"body", {"A frequência do corpo do FALAN (40–400 Hz).", "", ""}},
            {"level", {"O nível de saída.", "", ""}},
            {"in:in", {"O que passa pela VIA (qualquer cabo: áudio ou CV).", "", ""}},
            {"in:memory_cv", {"CV no tempo do capacitor (+1 = 16× mais lento).", "", ""}},
            {"out:out", {"A média das portas abertas (o retorno composto).", "", ""}},
            {"out:cap", {"O estado do capacitor, como CV.", "", ""}},
        }},
        {"RELATE", {
            {"verb", {"O ato entre as duas vozes: SOMBRA · HOQUETO · CONTÁGIO · ATRITO · ANEL.", "", ""}},
            {"intensity", {"O quanto a relação age.", "", ""}},
            {"time", {"O tempo da relação: o atraso da SOMBRA, a lentidão do CONTÁGIO, o reparo do ATRITO.", "", ""}},
            {"in:a", {"A voz A.", "", ""}},
            {"in:b", {"A voz B.", "", ""}},
            {"out:out_a", {"A voz A, transformada pela relação.", "", ""}},
            {"out:out_b", {"A voz B, transformada pela relação.", "", ""}},
            {"out:mix", {"As duas juntas, mais o atrito ou o anel.", "", ""}},
            {"out:meeting", {"O encontro: quanto as duas soam ao mesmo tempo (0–1).", "", ""}},
        }},
        {"CUTUP", {
            {"chance", {"Gestos sozinhos: a chance, a cada pulso do relógio, de um gesto sorteado.", "", ""}},
            {"micro_n", {"Quantas vezes o MICRO repete o começo do tempo (2–8).", "", ""}},
            {"mix", {"O quanto o gesto substitui o presente.", "", ""}},
            {"seed", {"Semente: a ordem do BURST e os gestos sozinhos.", "", ""}},
            {"in:in", {"O som que o CUT-UP recorta (os últimos 4 s).", "", ""}},
            {"in:clock", {"O relógio: dá o tamanho do tempo (sem cabo, 120 BPM).", "", ""}},
            {"in:stutter", {"STUT: o último tempo, 4 vezes (14–160 ms).", "", ""}},
            {"in:burst", {"BURST: fatias dos últimos 8 tempos, embaralhadas como um saco (18–72 ms).", "", ""}},
            {"in:micro", {"MICRO: o começo do último tempo, repetido MICRO vezes.", "", ""}},
            {"in:gap", {"GAP: um tempo de silêncio, com bordas de 3 ms.", "", ""}},
            {"out:out", {"O som, com os recortes.", "", ""}},
            {"out:active", {"Alto enquanto um gesto toca.", "", ""}},
        }},
        {"BUDGET", {
            {"in:g1", {"Os gates da voz 1.", "", ""}},
            {"out:o1", {"Os gates da voz 1 que couberam no orçamento.", "", ""}},
            {"in:g2", {"Os gates da voz 2.", "", ""}},
            {"out:o2", {"Os gates da voz 2 que couberam no orçamento.", "", ""}},
            {"in:g3", {"Os gates da voz 3.", "", ""}},
            {"out:o3", {"Os gates da voz 3 que couberam no orçamento.", "", ""}},
            {"in:g4", {"Os gates da voz 4.", "", ""}},
            {"out:o4", {"Os gates da voz 4 que couberam no orçamento.", "", ""}},
            {"ceiling", {"Quantos eventos por ciclo, para todas as vozes juntas (1–32).", "", ""}},
            {"mode", {"Desligado = COMPETE (quem chega primeiro leva); ligado = COOPERA (cada voz tem a sua parte; quem falou muito cede).", "", ""}},
            {"cycle", {"A duração do ciclo sem cabo em CLK, em segundos.", "", ""}},
            {"in:clock", {"Cada pulso abre um ciclo novo (o orçamento se renova).", "", ""}},
            {"out:balance", {"O que resta do orçamento (0–1).", "", ""}},
            {"out:spent", {"Um pulso quando o orçamento acaba.", "", ""}},
        }},
        {"INTERPRET", {
            {"expression", {"O quanto o intérprete age (0 = a nota crua).", "", ""}},
            {"glide", {"A base do glide (mais longo nos saltos e com SUAVIDADE).", "", ""}},
            {"vibrato", {"O vibrato das notas longas: começa depois de 0,25 s e cresce.", "", ""}},
            {"energy", {"Eixo ENERGIA do caráter: mais marcato, vibrato maior, overshoot maior.", "", ""}},
            {"softness", {"Eixo SUAVIDADE: glides longos, mais legato, ataques mais macios.", "", ""}},
            {"brightness", {"Eixo BRILH: soma ao BRT.", "", ""}},
            {"drift", {"O quanto os três eixos derivam sozinhos, devagar (um clima que dura várias frases).", "", ""}},
            {"in:pitch", {"As notas que chegam (1 V/oct), de qualquer sequenciador.", "", ""}},
            {"in:gate", {"Os gates das notas.", "", ""}},
            {"in:character", {"CV somada à ENERGIA.", "", ""}},
            {"out:pitch", {"A altura tocada: glide, overshoot nos saltos, vibrato progressivo.", "", ""}},
            {"out:amp", {"A articulação (legato, staccato, marcato, tenuto, pelo contexto) e o fôlego.", "", ""}},
            {"out:bright", {"O brilho: registro, ápice e o eixo BRILH.", "", ""}},
            {"out:phrase", {"O estado da frase: calma 0 · subida ⅓ · clímax ⅔ · repouso 1.", "", ""}},
            {"out:gate", {"O gate articulado (o staccato encurta).", "", ""}},
        }},
        {"SUPPLY", {
            {"energy", {"A tensão de alimentação (0–1): baixa, o patch cede e desencontra; alta, devolve presença.", "", ""}},
            {"sag", {"O quanto a CARGA faz o trilho ceder (a bateria sob esforço).", "", ""}},
            {"time", {"A demora do trilho para ceder e voltar (0,05–5 s).", "", ""}},
            {"wander", {"O quanto as derivas D1–D4 desencontram as vozes quando o trilho está baixo.", "", ""}},
            {"in:load", {"A carga: o som que puxa a alimentação (o L+R do MIXER serve).", "", ""}},
            {"in:energy_cv", {"CV somada à ENERGIA.", "", ""}},
            {"out:rail", {"A tensão que sobra (0–1): ligue no nível de um VCA, no corte de um filtro, no BPM (com ganho no cabo).", "", ""}},
            {"out:d1", {"Deriva 1 (V/oct, até ±60 cents) — só com o trilho baixo; ligue na afinação de uma voz.", "", ""}},
            {"out:d2", {"Deriva 2 (outra voz).", "", ""}},
            {"out:d3", {"Deriva 3.", "", ""}},
            {"out:d4", {"Deriva 4.", "", ""}},
            {"out:fail", {"Um pulso no apagão (o trilho abaixo de 0,25) e outro na volta (acima de 0,35).", "", ""}},
        }},
        {"PRESSURE", {
            {"particles", {"Quantas partículas há na caixa (1–24): poucas dão um ritmo esparso e irregular; muitas, um chiado de choques.", "", ""}},
            {"temp", {"A temperatura: a velocidade média das partículas. Mais quente, mais choques e mais pressão.", "", ""}},
            {"volume", {"O volume da caixa: a parede direita é um pistão. Comprimir aumenta a pressão e esquenta o gás.", "", ""}},
            {"attract", {"Positivo, as partículas se atraem (gás real) e, fortes, condensam numa gota; negativo, se repelem.", "", ""}},
            {"gate_len", {"A duração do gate de cada choque na parede.", "", ""}},
            {"in:heat", {"Um gatilho que dá energia a todas as partículas de uma vez: um estalo de calor.", "", ""}},
            {"in:volume_cv", {"CV no volume: move o pistão.", "", ""}},
            {"in:temp_cv", {"CV na temperatura.", "", ""}},
            {"out:hit", {"Um gate a cada choque de partícula no pistão.", "", ""}},
            {"out:pressure", {"A pressão nas paredes (0–1): sobe com o calor e com a compressão.", "", ""}},
            {"out:temperature", {"A temperatura medida do gás (0–1).", "", ""}},
            {"out:x", {"A posição X de uma partícula (−1..1): um CV que anda em linha reta e bate.", "", ""}},
            {"out:y", {"A posição Y da mesma partícula.", "", ""}},
        }},
        {"ELASTIC", {
            {"masses", {"Quantas massas a corrente tem (4–16): mais massas, mais modos e um timbre mais denso.", "", ""}},
            {"tune", {"A afinação da mola (30–1500 Hz): o modo mais grave fica abaixo dela; os outros, cada vez mais apertados no agudo.", "", ""}},
            {"damping", {"A perda: pouca, a corrente soa longa como um gongo; muita, um toque curto e seco.", "", ""}},
            {"stretch", {"Endurece a mola quanto mais ela estica: com sinal forte, os modos sobem e o som entorta.", "", ""}},
            {"pickup", {"Onde se escuta a corrente: perto da ponta, mais agudo; no meio, mais grave. L e R escutam pontos espelhados.", "", ""}},
            {"mix", {"A mistura entre o som que entra e a corrente.", "", ""}},
            {"in:in", {"O som que faz a corrente vibrar (entra como força perto de uma ponta).", "", ""}},
            {"in:pluck", {"Um gatilho que puxa e solta a corrente: o módulo soa sozinho, como um elástico dedilhado.", "", ""}},
            {"in:tune_cv", {"CV em V/oct na afinação: a tensão do elástico se move.", "", ""}},
            {"out:l", {"A corrente escutada no ponto PICK.", "", ""}},
            {"out:r", {"A corrente escutada no ponto espelhado (o estéreo da matéria).", "", ""}},
        }},
        {"REFRACT", {
            {"n1", {"O índice da 1ª camada, onde a luz nasce (1,0 o ar, 1,33 a água, 1,5 o vidro, 2,4 o diamante).", "", ""}},
            {"n2", {"O índice da 2ª camada.", "", ""}},
            {"n3", {"O índice da 3ª camada.", "", ""}},
            {"n4", {"O índice da 4ª camada; depois dela, o raio sai para o ar.", "", ""}},
            {"rate", {"A velocidade da varredura do ângulo de partida (sem cabo em ANG).", "", ""}},
            {"range", {"Até onde o ângulo varre (0–89°): passando do ângulo crítico, aparece a reflexão total.", "", ""}},
            {"shimmer", {"A miragem: os índices tremem, como o ar quente sobre o asfalto; perto do ângulo crítico, o TIR vira um ritmo irregular.", "", ""}},
            {"in:angle_cv", {"O ângulo de partida por CV (−1..1 = ±RANGE); substitui a varredura.", "", ""}},
            {"in:index_cv", {"CV somado a todos os índices de uma vez (o vidro esquenta).", "", ""}},
            {"out:a1", {"O ângulo do raio na 1ª camada (−1..1 = ±90°).", "", ""}},
            {"out:a2", {"O ângulo na 2ª camada.", "", ""}},
            {"out:a3", {"O ângulo na 3ª camada.", "", ""}},
            {"out:a4", {"O ângulo na 4ª camada.", "", ""}},
            {"out:tir", {"Um pulso quando o raio passa a refletir por inteiro (reflexão total) em vez de atravessar.", "", ""}},
            {"out:exit", {"O desvio lateral do raio ao atravessar as camadas (−1..1).", "", ""}},
        }},
        {"INTERFERENCE", {
            {"speed", {"Quantas franjas claras por segundo (0,05–2000): devagar é ritmo; na faixa de áudio, INT vira timbre.", "", ""}},
            {"ratio", {"A diferença de caminho da terceira fonte, em múltiplos da primeira: perto de 1, as franjas se agrupam em moiré.", "", ""}},
            {"third", {"A amplitude da terceira fonte: 0, duas fontes e franjas regulares; 1, o moiré mais forte.", "", ""}},
            {"threshold", {"O limiar da franja clara (a escura usa o espelho, 1 − THR): alto, só os picos mais claros dão pulso.", "", ""}},
            {"coherence", {"A coerência: 1, luz de laser (franjas nítidas); 0, luz de lâmpada (a fase passeia e o padrão vira névoa).", "", ""}},
            {"in:speed_cv", {"CV em V/oct na velocidade.", "", ""}},
            {"in:ratio_cv", {"CV somado ao RATIO.", "", ""}},
            {"in:reset", {"Volta o ponto de observação ao centro da tela (franja clara).", "", ""}},
            {"out:int", {"A intensidade da luz no ponto (0–1); com SPEED alto, um som.", "", ""}},
            {"out:fringe", {"Um pulso a cada franja clara.", "", ""}},
            {"out:dark", {"Um pulso a cada franja escura.", "", ""}},
            {"out:moire", {"A envoltória lenta das franjas (o moiré), 0–1.", "", ""}},
        }},
        {"LENS", {
            {"focus", {"A frequência em foco (60–8000 Hz): a faixa dela fica nítida.", "", ""}},
            {"blur", {"O quanto o que está fora de foco se borra no tempo (o ataque se espalha).", "", ""}},
            {"depth", {"A profundidade de campo, em oitavas (o diafragma): perto de 1,5 oitava, só o foco fica nítido; menor, até ele borra; maior, o desfoque diminui.", "", ""}},
            {"mix", {"Quanto do desfoque entra (0 = a entrada intacta).", "", ""}},
            {"in:in", {"O som que passa pela lente.", "", ""}},
            {"in:focus_cv", {"CV em V/oct no foco: a lente procura.", "", ""}},
            {"in:blur_cv", {"CV somado ao BLUR.", "", ""}},
            {"out:l", {"A saída esquerda: o que está fora de foco se alarga no estéreo.", "", ""}},
            {"out:r", {"A saída direita.", "", ""}},
        }},
        {"TAPE", {
            {"drive", {"A saturação magnética: arredonda os picos em vez de cortá-los; mais DRIVE, mais cor e mais harmônicos.", "", ""}},
            {"speed", {"A velocidade da fita: 0 = 7,5, 1 = 15, 2 = 30 polegadas por segundo. Mais lenta, mais escura e com mais wow.", "", ""}},
            {"wow", {"A oscilação lenta do motor (0,3–1,2 Hz): a altura balança.", "", ""}},
            {"flutter", {"O tremor rápido do cabrestante (6–11 Hz): uma aspereza na altura.", "", ""}},
            {"hiss", {"O chiado do óxido, por baixo de tudo.", "", ""}},
            {"wear", {"A fita gasta: dropouts (o nível cai de repente, mais abafado) e rajadas de flutter quando ela amassa. 0 = fita nova.", "", ""}},
            {"in:in", {"O som que vai para a fita.", "", ""}},
            {"in:wear_cv", {"CV somado ao WEAR.", "", ""}},
            {"in:drive_cv", {"CV somado ao DRIVE.", "", ""}},
            {"out:out", {"O som que volta da fita.", "", ""}},
            {"out:dropout", {"Um pulso a cada dropout (para outros módulos reagirem à falha).", "", ""}},
        }},
        {"PREDATOR", {
            {"period", {"A duração de um ciclo das populações (4–300 s).", "", ""}},
            {"size", {"O tamanho da órbita: pequeno, as populações oscilam pouco em volta do equilíbrio; grande, surtos e quedas.", "", ""}},
            {"hunt", {"A caça: com o predador em alta, capturas de vez em quando (cada uma tira presas e alimenta predadores).", "", ""}},
            {"wild", {"O ruído do ambiente: empurra as populações, e a órbita passeia entre ciclos largos e estreitos.", "", ""}},
            {"delay", {"O atraso máximo do cânone (0,2–5 s), quando o predador está longe.", "", ""}},
            {"in:catch", {"Um gatilho é uma captura: o patch caça.", "", ""}},
            {"in:rate_cv", {"CV em V/oct no andamento do ciclo.", "", ""}},
            {"out:prey", {"A população de presas (0–1).", "", ""}},
            {"out:pred", {"A população de predadores (0–1), um quarto de ciclo atrás da presa.", "", ""}},
            {"out:catch", {"Um pulso a cada captura.", "", ""}},
            {"out:flee", {"Um pulso no pico da presa: a fuga.", "", ""}},
            {"out:canon", {"A linha da presa repetida com um atraso que encolhe quando o predador cresce: o cânone que fecha em stretto.", "", ""}},
        }},
        {"SWARM", {
            {"rate", {"O andamento médio do cardume (0,2–16 Hz).", "", ""}},
            {"spread", {"O quanto o andamento natural de cada peixe se afasta do médio.", "", ""}},
            {"cohesion", {"Do solto (0: cada um no seu tempo, heterofonia) ao coeso (1: todos no mesmo pulso, homorritmia).", "", ""}},
            {"gate_len", {"A duração do gate, em fração do pulso.", "", ""}},
            {"in:scare", {"O susto: espalha as fases ao acaso, e o cardume se reagrupa no tempo que COHES permite.", "", ""}},
            {"in:lead", {"Um relógio externo é o líder: com COHES alto e andamento perto do RATE, o cardume inteiro é puxado por ele.", "", ""}},
            {"in:cohesion_cv", {"CV somado ao COHES.", "", ""}},
            {"out:g1", {"O pulso do peixe 1.", "", ""}},
            {"out:g2", {"O pulso do peixe 2.", "", ""}},
            {"out:g3", {"O pulso do peixe 3.", "", ""}},
            {"out:g4", {"O pulso do peixe 4.", "", ""}},
            {"out:all", {"O pulso do cardume inteiro (a fase média), quando há cardume.", "", ""}},
            {"out:sync", {"O quanto estão juntos (0–1): o parâmetro de ordem de Kuramoto.", "", ""}},
        }},
        {"ECLIPSE", {
            {"speed", {"Quantos dias por segundo (sem cabo em CLK).", "", ""}},
            {"limit", {"O limite de eclipse: o quanto a Lua pode estar longe do nó (fração do mês dracônico; 0,051 é o da Terra).", "", ""}},
            {"synodic", {"O mês das fases (29,53 dias na Terra): de lua nova a lua nova.", "", ""}},
            {"draconic", {"O mês dos nós (27,21 dias na Terra): a volta da Lua ao cruzamento com o plano da Terra.", "", ""}},
            {"gate_len", {"A duração do gate (o eclipse total dura o dobro).", "", ""}},
            {"in:clock", {"Cada pulso é um dia.", "", ""}},
            {"in:reset", {"Volta ao dia 0.", "", ""}},
            {"out:sun", {"Um gate a cada eclipse do Sol (lua nova perto do nó).", "", ""}},
            {"out:moon", {"Um gate a cada eclipse da Lua (lua cheia perto do nó).", "", ""}},
            {"out:new", {"Um pulso a cada lua nova.", "", ""}},
            {"out:node", {"Um pulso a cada passagem da Lua por um nó.", "", ""}},
            {"out:align", {"O quanto a lua nova desta lunação está perto do nó (0–1): sobe ao chegar a temporada de eclipses.", "", ""}},
            {"out:phase", {"A fase da Lua (0 = nova, 0,5 = cheia): um LFO de um mês.", "", ""}},
        }},
        {"SEASON", {
            {"day", {"A duração de um dia, em segundos (5–600).", "", ""}},
            {"year", {"Quantos dias tem o ano (4–64).", "", ""}},
            {"latitude", {"A latitude do lugar: no equador, 12 h de dia o ano inteiro; longe dele, dias longos no verão e curtos no inverno; acima de 66,6°, o sol da meia-noite.", "", ""}},
            {"hemisphere", {"O hemisfério: no sul, as estações se invertem (o Natal cai no verão).", "", ""}},
            {"in:reset", {"Volta ao amanhecer do equinócio de março.", "", ""}},
            {"in:speed_cv", {"CV em V/oct na velocidade do tempo.", "", ""}},
            {"out:sun", {"A altura do Sol (0 na noite, 1 no zênite).", "", ""}},
            {"out:light", {"Um gate enquanto é dia.", "", ""}},
            {"out:dawn", {"Um pulso no nascer do Sol.", "", ""}},
            {"out:dusk", {"Um pulso no pôr do Sol.", "", ""}},
            {"out:year", {"A fase do ano (0 = equinócio de março).", "", ""}},
            {"out:scale", {"O modo da estação, no formato do QUANTIZER (ligue em SCL): primavera Lídio, verão Maior, outono Dórico, inverno Eólio.", "", ""}},
            {"out:tempo", {"Um andamento (0–1): mais rápido ao meio-dia do verão, mais lento na noite do inverno.", "", ""}},
        }},
        {"GENDYN", {
            {"points", {"Quantos pontos tem o polígono da onda (3–16): poucos, um zumbido mais claro; muitos, um som mais granulado.", "", ""}},
            {"freq", {"A altura central (20–2000 Hz).", "", ""}},
            {"band", {"O quanto a altura pode fugir: 0, uma nota afinada que respira; 1, o período passeia livre, até o ruído.", "", ""}},
            {"amp_step", {"O passo do passeio das amplitudes: 0, a forma parada; alto, a onda se agita.", "", ""}},
            {"dur_step", {"O passo do passeio das durações entre os pontos.", "", ""}},
            {"dist", {"A distribuição dos passos: 0 uniforme, 1 gaussiana, 2 Cauchy (saltos raros e grandes, a preferida de Xenakis), 3 logística.", "", ""}},
            {"level", {"O volume da saída.", "", ""}},
            {"in:pitch", {"A altura em V/oct, somada a FREQ.", "", ""}},
            {"in:freeze", {"Com o gate alto, o passeio para e a onda se repete: o retrato congelado de um instante.", "", ""}},
            {"in:amp_cv", {"CV somado ao passo das amplitudes.", "", ""}},
            {"out:out", {"O som.", "", ""}},
        }},
        {"RUNGLER", {
            {"freq_a", {"A frequência do oscilador A (0,1–4000 Hz): ele é o relógio do registrador.", "", ""}},
            {"freq_b", {"A frequência do oscilador B: o quadrado dele é o bit que entra.", "", ""}},
            {"mod_a", {"O quanto o rungler modula a frequência de A.", "", ""}},
            {"mod_b", {"O quanto o rungler modula a frequência de B (no sentido contrário).", "", ""}},
            {"loop", {"A chave de Hordijk: no máximo, o padrão de 8 passos se repete para sempre; no meio, de vez em quando um bit novo entra; em 0, sempre o bit de B.", "", ""}},
            {"level", {"O volume das saídas de áudio.", "", ""}},
            {"in:pitch_a", {"V/oct no oscilador A.", "", ""}},
            {"in:pitch_b", {"V/oct no oscilador B.", "", ""}},
            {"in:loop_cv", {"CV somado ao LOOP.", "", ""}},
            {"out:tri_a", {"O triângulo de A (áudio).", "", ""}},
            {"out:tri_b", {"O triângulo de B (áudio).", "", ""}},
            {"out:pwm", {"O comparador A > B: o som rouco do Benjolin.", "", ""}},
            {"out:rung", {"Os 8 degraus do rungler (0–1): um sequenciador que pensa sozinho.", "", ""}},
        }},
        {"POLY-IN", {
            {"voices", {"Quantas vozes recebem notas, de 1 a 4. Com 1, é um teclado monofônico que rouba a nota anterior.", "", ""}},
            {"mode", {"Como as notas se repartem: ROTA (0) passa a cada nota para a próxima voz livre; MESMA (1) devolve a nota repetida à voz em que ela tocou; ALTURA (2) põe as vozes em ordem: a voz 1 é sempre a nota mais grave. Sem voz livre, a nota rouba a mais antiga.", "", ""}},
            {"bend", {"Alcance do pitch bend em semitons (0–24), em todas as vozes.", "", ""}},
            {"listen", {"Liga a entrada MIDI. Começa desligado: o app só abre o MIDI com ele ligado e alguma saída cabeada. O POLY-IN não pede microfone.", "", ""}},
            {"out:p1", {"Altura da voz 1 em 1 V/oct (nota 60 = 0 V), com o bend. Ligue no 1V/O de um OSC.", "", ""}},
            {"out:g1", {"Gate da voz 1: aberto enquanto a tecla (ou o pedal) segura a nota; fecha 2 ms antes de uma nota nova na mesma voz, para o envelope disparar de novo.", "", ""}},
            {"out:v1", {"Velocidade da nota da voz 1 (0–1).", "", ""}},
            {"out:p2", {"Altura da voz 2 em 1 V/oct (nota 60 = 0 V), com o bend. Ligue no 1V/O de um OSC.", "", ""}},
            {"out:g2", {"Gate da voz 2: aberto enquanto a tecla (ou o pedal) segura a nota; fecha 2 ms antes de uma nota nova na mesma voz, para o envelope disparar de novo.", "", ""}},
            {"out:v2", {"Velocidade da nota da voz 2 (0–1).", "", ""}},
            {"out:p3", {"Altura da voz 3 em 1 V/oct (nota 60 = 0 V), com o bend. Ligue no 1V/O de um OSC.", "", ""}},
            {"out:g3", {"Gate da voz 3: aberto enquanto a tecla (ou o pedal) segura a nota; fecha 2 ms antes de uma nota nova na mesma voz, para o envelope disparar de novo.", "", ""}},
            {"out:v3", {"Velocidade da nota da voz 3 (0–1).", "", ""}},
            {"out:p4", {"Altura da voz 4 em 1 V/oct (nota 60 = 0 V), com o bend. Ligue no 1V/O de um OSC.", "", ""}},
            {"out:g4", {"Gate da voz 4: aberto enquanto a tecla (ou o pedal) segura a nota; fecha 2 ms antes de uma nota nova na mesma voz, para o envelope disparar de novo.", "", ""}},
            {"out:v4", {"Velocidade da nota da voz 4 (0–1).", "", ""}},
        }},
        {"SUM", {
            {"amt1", {"Quanto da entrada 1 entra na soma: de −2 (invertida e dobrada) a +2; 0 a deixa de fora.", "", ""}},
            {"in:in1", {"Entrada 1: qualquer sinal, CV ou áudio.", "", ""}},
            {"amt2", {"Quanto da entrada 2 entra na soma: de −2 (invertida e dobrada) a +2; 0 a deixa de fora.", "", ""}},
            {"in:in2", {"Entrada 2: qualquer sinal, CV ou áudio.", "", ""}},
            {"amt3", {"Quanto da entrada 3 entra na soma: de −2 (invertida e dobrada) a +2; 0 a deixa de fora.", "", ""}},
            {"in:in3", {"Entrada 3: qualquer sinal, CV ou áudio.", "", ""}},
            {"amt4", {"Quanto da entrada 4 entra na soma: de −2 (invertida e dobrada) a +2; 0 a deixa de fora.", "", ""}},
            {"in:in4", {"Entrada 4: qualquer sinal, CV ou áudio.", "", ""}},
            {"offset", {"Um valor fixo somado ao resultado (−1 a +1).", "", ""}},
            {"soft", {"Ligado, a soma passa por uma saturação suave que nunca passa de ±1 — para somar áudio sem estourar. Desligado, o teto é ±8.", "", ""}},
            {"out:sum", {"A soma: cada entrada × o seu atenuversor, mais o OFFSET.", "", ""}},
            {"out:inv", {"A soma invertida (−SUM).", "", ""}},
            {"out:avg", {"A média das entradas ligadas (× os atenuversores), mais o OFFSET.", "", ""}},
        }},
        {"FORM", {
            {"grammar", {"A forma da peça: 0 ARCO (sobe ao clímax e cai), 1 ONDAS, 2 CRESCIMENTO (subidas seguidas), 3 CALMARIA (calma entre duas agitações), 4 KISHŌ (a virada é um corte seco).", "", ""}},
            {"length", {"A duração aproximada da peça, de 1 a 20 minutos. A duração real sai da caminhada pelas seções.", "", ""}},
            {"depth", {"O contraste em dB entre o vale e o clímax (3 a 24 dB; 11 é o valor medido no Studio). O ganho nunca passa de 0 dB.", "", ""}},
            {"gesture", {"A chance dos gestos: a respiração (um silêncio curto logo antes do clímax) e, no KISHŌ, o subito na virada.", "", ""}},
            {"follow1", {"Quanto a camada 1 segue o arco: 0 fica constante, 1 segue tudo. A camada 1 é a essencial (desce menos nos vales); a 4 é o enfeite (desce mais).", "", ""}},
            {"in:in1", {"Camada 1: o som que entra e sai em O1 com a dinâmica da forma.", "", ""}},
            {"out:out1", {"A camada 1 com o crescendo, o diminuendo, a respiração e o morendo.", "", ""}},
            {"follow2", {"Quanto a camada 2 segue o arco: 0 fica constante, 1 segue tudo. A camada 1 é a essencial (desce menos nos vales); a 4 é o enfeite (desce mais).", "", ""}},
            {"in:in2", {"Camada 2: o som que entra e sai em O2 com a dinâmica da forma.", "", ""}},
            {"out:out2", {"A camada 2 com o crescendo, o diminuendo, a respiração e o morendo.", "", ""}},
            {"follow3", {"Quanto a camada 3 segue o arco: 0 fica constante, 1 segue tudo. A camada 1 é a essencial (desce menos nos vales); a 4 é o enfeite (desce mais).", "", ""}},
            {"in:in3", {"Camada 3: o som que entra e sai em O3 com a dinâmica da forma.", "", ""}},
            {"out:out3", {"A camada 3 com o crescendo, o diminuendo, a respiração e o morendo.", "", ""}},
            {"follow4", {"Quanto a camada 4 segue o arco: 0 fica constante, 1 segue tudo. A camada 1 é a essencial (desce menos nos vales); a 4 é o enfeite (desce mais).", "", ""}},
            {"in:in4", {"Camada 4: o som que entra e sai em O4 com a dinâmica da forma.", "", ""}},
            {"out:out4", {"A camada 4 com o crescendo, o diminuendo, a respiração e o morendo.", "", ""}},
            {"mode", {"De onde vem a tensão: 0 IMPOR (o arco), 1 SEGUIR (a energia que entra em ENV), 2 CONTRAPOR (o arco invertido).", "", ""}},
            {"loop", {"Ligado, depois da coda a peça recomeça (uma peça nova) em 2 segundos. Desligado, termina em silêncio.", "", ""}},
            {"seed", {"A semente da caminhada: a mesma SEED dá a mesma forma.", "", ""}},
            {"in:clock", {"Opcional: com um relógio, as trocas de seção caem no pulso.", "", ""}},
            {"in:next", {"Um pulso aqui passa para a próxima seção.", "", ""}},
            {"in:reset", {"Um pulso aqui começa a peça de novo.", "", ""}},
            {"in:env", {"A energia a seguir no modo SEGUIR (0–1), por exemplo do LISTEN ou do ENV do DYNAMICS.", "", ""}},
            {"out:mix", {"As quatro camadas somadas.", "", ""}},
            {"out:tension", {"A tensão da forma, 0–1: ligue num cutoff, num FILL ou no TENS do TEMPO para tudo seguir a forma.", "", ""}},
            {"out:section", {"Um pulso a cada troca de seção.", "", ""}},
            {"out:role", {"O papel da seção em degraus: introdução 0, subida ¼, clímax ½, queda ¾, coda 1.", "", ""}},
            {"out:climax", {"Um pulso ao chegar ao clímax.", "", ""}},
            {"out:breath", {"Alto durante a respiração antes do clímax.", "", ""}},
            {"out:end", {"Alto quando a coda termina — ligue no CODA do TEMPO para o ritardando final.", "", ""}},
        }},
        {"TEMPO", {
            {"accel", {"Quanto o andamento acelera com a tensão (0 a 30 %): o accelerando rumo ao clímax.", "", ""}},
            {"final", {"O andamento de chegada do ritardando final, como fração do andamento (0,6 = 60 %).", "", ""}},
            {"shape", {"A curva do ritardando (o modelo do corredor que para): 1 desacelera por igual, 4 segura e freia no fim.", "", ""}},
            {"ritard", {"Quanto dura o ritardando final, em segundos.", "", ""}},
            {"phrase", {"O tamanho da frase em tempos: o arco e o rubato se fecham a cada frase.", "", ""}},
            {"arch_depth", {"O arco de frase: mais rápido no meio, mais lento nas pontas (Todd); a frase dura o mesmo.", "", ""}},
            {"rubato", {"O rubato: o tempo emprestado é devolvido dentro da frase (só no modo ELÁSTICO).", "", ""}},
            {"spring", {"A mola que liga as mudanças de andamento: baixa é preguiçosa, alta segue rápido. Nunca há degrau.", "", ""}},
            {"fermata_len", {"Quantos tempos a fermata segura o relógio.", "", ""}},
            {"mode", {"0 ESTRITO (só a forma e o ritardando), 1 ARCO (mais o arco de frase), 2 ELÁSTICO (mais o rubato).", "", ""}},
            {"seed", {"A semente dos saltos de andamento e das fases do rubato.", "", ""}},
            {"in:tension", {"A tensão (0–1), por exemplo o TENS do FORM: acelera rumo ao clímax.", "", ""}},
            {"in:section", {"Um pulso de troca de seção (o SECT do FORM): o andamento salta um pouco e espera.", "", ""}},
            {"in:coda", {"Gate da coda (o END do FORM): começa o ritardando final.", "", ""}},
            {"in:fermata", {"Um pulso aqui faz uma fermata: o relógio segura e volta.", "", ""}},
            {"in:clock", {"O relógio que conta os tempos da frase (por exemplo o CLK do CLOCK).", "", ""}},
            {"out:rate", {"O andamento como razão em volts por oitava: ligue no RATE do CLOCK (0 V = o andamento do knob, 1 V = o dobro).", "", ""}},
            {"out:arch", {"O arco de frase (0–1), para a dinâmica seguir o andamento — ligue num VCA ou no ENV do FORM.", "", ""}},
            {"out:beat", {"O pulso já com o andamento deformado, para módulos que não passam pelo CLOCK.", "", ""}},
            {"out:end", {"Alto quando o ritardando final chega.", "", ""}},
        }},
        {"VOLTA", {
            {"rate", {"O andamento do relógio interno (sem CLK).", "", ""}},
            {"length", {"Quantos passos tem o laço (2 a 16).", "", ""}},
            {"mutate", {"Quantos passos trocam pelo valor alternativo, sempre na mesma ordem. Voltar o knob devolve o laço exato.", "", ""}},
            {"erode", {"Quantos passos calam (o pulso some, a CV segura), também em ordem fixa.", "", ""}},
            {"protect", {"A memória: os passos protegidos não mudam nem calam.", "", ""}},
            {"range", {"A amplitude da CV.", "", ""}},
            {"steps", {"Em quantos degraus a CV é quantizada (1 = contínua).", "", ""}},
            {"offset", {"Um deslocamento somado à CV.", "", ""}},
            {"seed", {"A semente do laço-base e da ordem das transformações.", "", ""}},
            {"in:clock", {"Relógio externo: cada pulso avança um passo.", "", ""}},
            {"in:reset", {"Volta ao primeiro passo.", "", ""}},
            {"in:new", {"Um pulso aqui troca o laço-base por um novo — o único jeito de a base mudar.", "", ""}},
            {"in:mut_cv", {"CV somada ao MUT.", "", ""}},
            {"in:ero_cv", {"CV somada ao ERODE.", "", ""}},
            {"out:cv", {"O valor do passo, como no TURING.", "", ""}},
            {"out:cv2", {"O passo misturado com os dois seguintes.", "", ""}},
            {"out:pulse", {"Um gate nos passos altos que não foram calados.", "", ""}},
            {"out:pos", {"A posição no laço (0–1).", "", ""}},
        }},
        {"MAGNET", {
            {"temp", {"A temperatura (0,1–6): baixa, os ímãs se alinham em domínios grandes; alta, o ruído vence; perto de 2,27 (a crítica), domínios de todos os tamanhos — a borda do caos.", "", ""}},
            {"coupling", {"O acoplamento: positivo, cada ímã quer imitar os vizinhos (ferromagneto); negativo, quer se opor (um tabuleiro de xadrez).", "", ""}},
            {"field", {"Um ímã externo que empurra a grade inteira para cima ou para baixo.", "", ""}},
            {"sweep", {"Quantas tentativas de virar um ímã por pulso (fração da grade).", "", ""}},
            {"rate", {"O relógio interno (sem cabo em CLK).", "", ""}},
            {"gate_len", {"A duração do gate, em fração do pulso.", "", ""}},
            {"in:clock", {"Cada pulso: a grade se agita e a cabeça anda uma casa.", "", ""}},
            {"in:quench", {"Esquenta tudo de uma vez: a grade vira ruído e volta a se organizar.", "", ""}},
            {"in:temp_cv", {"CV na temperatura.", "", ""}},
            {"in:field_cv", {"CV no campo externo.", "", ""}},
            {"out:gate", {"Gate quando o ímã sob a cabeça aponta para cima.", "", ""}},
            {"out:mag", {"A magnetização (−1..1): para onde a grade inteira aponta.", "", ""}},
            {"out:energy", {"A energia por ímã (0 = mínima … 1 = máxima).", "", ""}},
            {"out:flips", {"Quanto da grade virou neste pulso (0–1).", "", ""}},
        }},
        {"ORBIT", {
            {"planets", {"Quantos planetas (2 ou 3).", "", ""}},
            {"ratio", {"O afastamento entre as órbitas: pela 3ª lei de Kepler, a órbita RATIO vezes maior demora RATIO^1,5 vezes mais.", "", ""}},
            {"ecc", {"O achatamento das elipses (0 = círculos). Com ECC, a órbita encolhe e o período cai (Kepler).", "", ""}},
            {"mass", {"Quanto os planetas se puxam entre si: alto, as órbitas se desfazem em caos.", "", ""}},
            {"speed", {"A velocidade do céu (SPEED 1: o planeta 1 dá uma volta em ~2 s na órbita circular).", "", ""}},
            {"light", {"O tempo-luz: a conjunção chega atrasada pela distância entre os planetas (0 = na hora; 1 = até ~1 s).", "", ""}},
            {"in:nudge", {"Um empurrão no planeta 1: a órbita muda de forma.", "", ""}},
            {"in:speed_cv", {"CV na velocidade (+1 = o dobro).", "", ""}},
            {"out:x1", {"A posição X do planeta 1 (−1..1).", "", ""}},
            {"out:y1", {"A posição Y do planeta 1.", "", ""}},
            {"out:x2", {"A posição X do planeta 2.", "", ""}},
            {"out:y2", {"A posição Y do planeta 2.", "", ""}},
            {"out:dist", {"A distância entre os planetas 1 e 2 (0–1).", "", ""}},
            {"out:conj", {"Um pulso na conjunção: os planetas 1 e 2 alinhados com o sol (com o tempo-luz).", "", ""}},
            {"out:peri", {"Um pulso quando o planeta 1 passa no ponto mais perto do sol.", "", ""}},
        }},
        {"KEY", {
            {"memory", {"Quanto tempo o TOM lembra (2–60 s): curto segue modulações depressa; longo fica firme no tom.", "", ""}},
            {"stability", {"Quantas notas seguidas um tom novo precisa vencer para valer (1–16): evita tremular entre tons vizinhos.", "", ""}},
            {"in:pitch", {"A linha de quem toca, em 1 V/oct (só a classe de altura conta). SIGNAL-IN → SCOPE.PIT serve.", "", ""}},
            {"in:gate", {"Cada gate aqui é uma nota (SCOPE.ONS serve). Sem cabo, conta uma nota quando a classe muda.", "", ""}},
            {"in:reset", {"Esquece o que ouviu e volta a não ter tom.", "", ""}},
            {"out:root", {"A tônica, no formato do QUANTIZER: ligue em ROOT. É também a tônica em 1 V/oct.", "", ""}},
            {"out:scale", {"Maior ou menor, no formato do QUANTIZER: ligue em SCL (Maior ou menor natural).", "", ""}},
            {"out:certainty", {"O quanto o tom está claro (0–1): a margem para o segundo tom mais provável. Ambiguidade real (relativa, cromatismo) dá certeza baixa.", "", ""}},
            {"out:changed", {"Um pulso quando o tom muda.", "", ""}},
        }},
        {"BOUNCE", {
            {"balls", {"Quantas bolas quicam (1–3), cada uma lançada de uma altura.", "", ""}},
            {"gravity", {"A gravidade, em alturas por s² (1–40): mais gravidade, quiques mais rápidos. 9,8 → a primeira queda dura ~0,45 s.", "", ""}},
            {"elastic", {"Quanto a bola devolve a cada quique (0,3–0,95). Cada intervalo encolhe por este fator: o acelerando natural da bola.", "", ""}},
            {"spread", {"Quanto as alturas de lançamento se afastam: 0 = todas juntas; 1 = bem diferentes (as bolas não quicam juntas).", "", ""}},
            {"wind", {"Desvio Rasgo: a cada quique, a restituição varia por um acaso semeado — o ritmo nunca é o da física ideal.", "", ""}},
            {"auto", {"Ligado: quando as bolas param, são lançadas de novo — o BOUNCE toca sozinho para sempre.", "", ""}},
            {"in:drop", {"Relança as bolas na hora.", "", ""}},
            {"in:grav_cv", {"CV na gravidade: cada +0,5 dobra a gravidade.", "", ""}},
            {"out:gate", {"Um pulso a cada quique de qualquer bola.", "", ""}},
            {"out:accent", {"A força do último quique (0–1), mantida até o próximo: o acento que cai com a bola.", "", ""}},
            {"out:h1", {"A altura da bola 1 (0–1), como CV contínua.", "", ""}},
            {"out:h2", {"A altura da bola 2 (0–1).", "", ""}},
            {"out:h3", {"A altura da bola 3 (0–1).", "", ""}},
        }},
        {"SPRING", {
            {"decay", {"Quanto a mola sustenta (realimentação do laço): mais alto, cauda mais longa.", "", ""}},
            {"tension", {"A tensão da mola: o intervalo entre as repetições, de 25 a 75 ms, e a cor — curta e clara ou longa e escura.", "", ""}},
            {"damp", {"O tom: passa-baixa no laço, de 6 kHz (brilhante) a ~1,2 kHz (escuro).", "", ""}},
            {"drip", {"Quanto \"boing\": a dispersão dos all-pass — os graves chegam depois dos agudos, o chirp típico da mola.", "", ""}},
            {"mix", {"Seco (0) ↔ molhado (1) na saída OUT.", "", ""}},
            {"in:in", {"O som a reverberar (mono ou estéreo, somado nas molas).", "", ""}},
            {"in:kick", {"Desvio Rasgo: cada gatilho sacode o tanque — um estalo de ruído entra direto nas molas, o \"crash\" de quem chuta o amplificador.", "", ""}},
            {"in:tension_cv", {"CV na tensão (±0,5 por volt): a mola desafina e geme, sem clique.", "", ""}},
            {"out:out", {"A mistura de seco e molhado (MIX). Em estéreo, uma mola em cada canal.", "", ""}},
            {"out:wet", {"Só a mola, sem o seco.", "", ""}},
        }},
        {"MOUSSE", {
            {"stiff", {"A rigidez da espuma: mole (afunda muito) ↔ dura (afunda pouco).", "", ""}},
            {"visc", {"A viscosidade: o tempo da parte lenta (0,05–8 s) — quanto o fluido demora a escorrer.", "", ""}},
            {"slow", {"Quanto da deformação é lenta (fluido) e quanto é instantânea (mola): 0 = borracha, 1 = espuma de memória.", "", ""}},
            {"recover", {"Quantas vezes mais devagar ela volta do que afunda (1–8).", "", ""}},
            {"force", {"A força de cada golpe (HIT ou os toques autônomos).", "", ""}},
            {"fatigue", {"Desvio Rasgo: cada golpe amolece um pouco a espuma, que endurece de novo em ~6 s — golpes seguidos afundam cada vez mais.", "", ""}},
            {"rate", {"Sem HIT ligado, a espuma é tocada sozinha nesta velocidade (0,05–4 Hz), com força variando por acaso semeado.", "", ""}},
            {"in:hit", {"Cada gatilho é um empurrão que decai em ~80 ms.", "", ""}},
            {"in:press", {"Pressão contínua (0–1): um dedo apoiado na espuma.", "", ""}},
            {"out:depth", {"O quanto a espuma está afundada (0–1): um envelope mole.", "", ""}},
            {"out:speed", {"A velocidade da deformação (0–1): alta no golpe, baixa na volta lenta.", "", ""}},
            {"out:rest", {"Gate ligado enquanto a espuma está em repouso.", "", ""}},
        }},
        {"PENDULUM", {
            {"energy", {"A energia do lançamento: de um balanço suave (regular) até de cabeça para baixo (caos, o braço de baixo dá voltas).", "", ""}},
            {"ratio", {"O comprimento do braço de baixo em relação ao de cima (0,3–2).", "", ""}},
            {"mass", {"A massa de baixo em relação à de cima (0,2–3).", "", ""}},
            {"speed", {"A escala de tempo: 1 = um pêndulo de 1 m na Terra (~2 s por balanço).", "", ""}},
            {"damp", {"O atrito: gasta a energia aos poucos.", "", ""}},
            {"auto", {"Desvio Rasgo: quando a energia cai a um quinto, um empurrão semeado devolve o movimento — o pêndulo nunca para.", "", ""}},
            {"in:kick", {"Cada gatilho empurra o braço de baixo: mais energia, mais caos.", "", ""}},
            {"in:speed_cv", {"CV na velocidade: cada +1 dobra.", "", ""}},
            {"out:x1", {"Posição horizontal da ponta de cima (−1..1).", "", ""}},
            {"out:y1", {"Posição vertical da ponta de cima (−1..1).", "", ""}},
            {"out:x2", {"Posição horizontal da ponta de baixo (−1..1) — a mais caótica.", "", ""}},
            {"out:y2", {"Posição vertical da ponta de baixo (−1..1).", "", ""}},
            {"out:cross", {"Pulso quando a ponta de baixo passa pelo meio: o ritmo do balanço.", "", ""}},
            {"out:flip", {"Pulso quando o braço de baixo dá a volta por cima: o sinal do caos.", "", ""}},
        }},
        {"PRISM", {
            {"disp", {"A dispersão: quanto a cor mais lenta atrasa (0–400 ms).", "", ""}},
            {"curve", {"Qual cor anda mais devagar: +1 os agudos (como o vidro), −1 os graves (dispersão anômala, desvio Rasgo), 0 todas iguais.", "", ""}},
            {"spread", {"O leque no estéreo: graves à esquerda, agudos à direita — o arco-íris no espaço.", "", ""}},
            {"feedback", {"Desvio Rasgo: cada cor volta ao prisma — ecos que se separam em cores a cada volta.", "", ""}},
            {"mix", {"Seco (0) ↔ molhado (1) na saída OUT.", "", ""}},
            {"in:in", {"O som a decompor (mono ou estéreo, somado).", "", ""}},
            {"in:disp_cv", {"CV na dispersão (±200 ms por volt).", "", ""}},
            {"out:out", {"A mistura de seco e molhado (MIX), com o leque em estéreo.", "", ""}},
            {"out:wet", {"Só as cores, sem o seco.", "", ""}},
        }},
        {"DYNAMICS", {
            {"thresh", {"Limiar: acima dele (compressor) o som é abaixado; abaixo dele (gate) o som é fechado. −48 a 0 dB; a CV THR soma ±24 dB.", "O detector compara o nível que ouve com o limiar, em dB — a curva estática do compressor (Giannoulis, Massberg e Reiss, 2012).", ""}},
            {"ratio", {"Quanto abaixa: 4 = cada 4 dB acima do limiar viram 1. No máximo (20) vira limitador: nada passa do limiar. No GATE, quanto fecha abaixo dele.", "", ""}},
            {"attack", {"Quão rápido ele começa a abaixar quando o som passa do limiar (0,1–200 ms). Rápido corta o golpe; lento deixa o ataque passar e comprime o corpo.", "", "Ataque ~20 ms num DRUM: o golpe atravessa e a cauda é segurada — mais 'soco'."}},
            {"release", {"Quão rápido ele solta depois (5 ms–2 s). Curto demais faz o som 'bombear'; longo segura a redução entre as notas.", "", ""}},
            {"knee", {"Joelho: 0 = a compressão começa de uma vez no limiar; até 12 dB = começa aos poucos antes dele, mais transparente.", "", ""}},
            {"makeup", {"Ganho de compensação depois da compressão (0–24 dB): devolve o nível que ela tirou.", "", ""}},
            {"side_mix", {"O que o detector OUVE: 0 = a própria entrada; 1 = o SIDE (qualquer cabo). No meio, uma mistura. Sem SIDE ligado, ouve sempre a entrada.", "É assim que um som abaixa o outro (ducking): o bumbo no SIDE, o pad no IN.", "DRUM → SIDE, um acorde do CHORD → IN, SIDE = 1: o acorde respira no ritmo do bumbo."}},
            {"detect", {"RMS ligado: o detector ouve a energia média (~10 ms) — reage ao corpo do som, mais musical. Desligado: o pico — reage a cada golpe.", "", ""}},
            {"mode", {"GATE ligado: vira noise gate (expansor para baixo) — fecha o que fica abaixo do limiar. Desligado: compressor.", "", ""}},
            {"breath", {"Desvio Rasgo: o release passa a seguir o intervalo entre os golpes que ele ouve — a compressão respira no andamento da música. 0 = release fixo.", "Ele mede o tempo entre um golpe e o próximo e leva o release para ~60 % desse intervalo, na proporção do BRTH.", ""}},
            {"drift", {"Desvio Rasgo: a cada golpe, ataque e release variam um pouco (até uma oitava de tempo) por um acaso SEMEADO — o bombeamento nunca é mecânico. 0 = fixo. Determinístico.", "", ""}},
            {"in:in", {"O som a comprimir (mono ou estéreo — os canais são detectados juntos). Sem cabo, o módulo fica calado, como o VCA.", "", ""}},
            {"in:side", {"Sidechain: qualquer sinal que o detector deve ouvir (com SIDE perto de 1). Sem IN e com SIDE, as saídas ENV e GR seguem se movendo — o módulo vira gerador de modulação.", "", ""}},
            {"in:thr", {"CV somada ao limiar: −1..+1 = −24..+24 dB.", "", ""}},
            {"out:out", {"A entrada, comprimida (ou fechada pelo gate), com o GAIN.", "", ""}},
            {"out:env", {"O nível que o detector ouve, como sinal de controle 0–1 (−60..0 dB), com a mesma balística de ATK/REL. Um seguidor de envelope.", "", "ENV → CUT de um FILTER: o filtro abre com a força do que o detector ouve."}},
            {"out:gr", {"Quanto ele está abaixando agora, como sinal 0–1 (0..24 dB de redução). Desvio Rasgo: a compressão vira modulação.", "", "GR → um VCA invertido noutro som: um sobe quando o outro é comprimido."}},
        }},
        {"VCA4", {
            {"saturation", {"SAT: a saturação do par diferencial de um OTA na entrada de cada canal, a mesma do VCA — arredonda e engorda o som com o ganho alto. Em 0, o VCA4 é limpo.", "", ""}},
            {"level1", {
                "Ganho manual do canal 1 (o knob que a CV1 soma — "
                "modulação por PORTA, o knob fica vivo).",
                "Banco de 4 VCAs + um mixer — Mutable Veils / Intellijel "
                "Quad VCA. O `VCA` (#20) é duplo; este é o banco pra "
                "patch grande.", ""}},
            {"level2", {"Ganho manual do canal 2.", "", ""}},
            {"level3", {"Ganho manual do canal 3.", "", ""}},
            {"level4", {"Ganho manual do canal 4.", "", ""}},
            {"cv1_amt", {"Atenuversor da CV1 (−1..1) — soma ao LVL1. "
                        "Negativo INVERTE a ação da CV.", "", ""}},
            {"cv2_amt", {"Atenuversor da CV2.", "", ""}},
            {"cv3_amt", {"Atenuversor da CV3.", "", ""}},
            {"cv4_amt", {"Atenuversor da CV4.", "", ""}},
            {"curve", {
                "COMPARTILHADO: 0 = linear (bom pra somar CV), 1 = "
                "exponencial (dB-linear, bom pra volume percebido de "
                "áudio). `ganho^(1+3·curve)`.", "", ""}},
            {"mix_gain", {
                "Ganho da saída MIX (0–2×) — a soma dos 4 canais com teto "
                "suave. Um mixer de 4 canais de brinde.", "", ""}},
            {"drift", {
                "Oscilação lenta e SEMEADA nos 4 ganhos (±~3 %) — o banco "
                "respira. Determinístico. 0 = estático.", "", ""}},
            {"in:in1", {"Áudio (ou CV) do canal 1.", "", ""}},
            {"in:in2", {"Áudio do canal 2.", "", ""}},
            {"in:in3", {"Áudio do canal 3.", "", ""}},
            {"in:in4", {"Áudio do canal 4.", "", ""}},
            {"in:cv1", {"CV do ganho do canal 1.", "", ""}},
            {"in:cv2", {"CV do ganho do canal 2.", "", ""}},
            {"in:cv3", {"CV do ganho do canal 3.", "", ""}},
            {"in:cv4", {"CV do ganho do canal 4.", "", ""}},
            {"out:out1", {"Saída do canal 1.", "", ""}},
            {"out:out2", {"Saída do canal 2.", "", ""}},
            {"out:out3", {"Saída do canal 3.", "", ""}},
            {"out:out4", {"Saída do canal 4.", "", ""}},
            {"out:mix", {"Soma dos 4 canais × MIXG, com teto suave.",
                        "", ""}},
            {"in:chain", {"CHAIN: áudio somado à mistura antes do MIXG.",
                          "Encadeia dois VCA4: o MIX de um no CHAIN do outro dá 8 canais numa saída só.", ""}},
            {"in:mixcv", {"MXCV: CV do ganho da mistura — com cabo, o MIXG é multiplicado pela CV (0..1).",
                          "Um ENVELOPE ou LFO aqui faz o fade geral dos 4 canais de uma vez.", ""}},
        }},
        {"CLOCK", {
            {"in:rate", {"RATE: o andamento multiplicado — 1 V dobra, −1 V corta pela metade, 0 V é o do knob. Ligue o RATE do TEMPO aqui.", "", ""}},
            {"phasing", {"O quanto a saída FASE corre na frente do CLK (0 a 3 %): a defasagem de Steve Reich. Em 0, as duas andam coladas.", "", ""}},
            {"out:phased", {"Um segundo relógio um pouco mais rápido que o CLK: começam juntos, se afastam e voltam a coincidir.", "", ""}},
            {"out:metric", {"A força métrica do passo (CV): 1 no tempo forte, ½ no meio do ciclo, ¼ nos quartos…", "", ""}},
            {"bpm", {
                "Andamento em batidas por minuto.", "", ""}},
            {"mult", {
                "Multiplicador de passos por tempo (0,25–8) — quantos "
                "passos de CLOCK cabem numa batida.", "", ""}},
            {"length", {
                "Nº de passos da grade euclidiana (pra EUC/ACC).", "", ""}},
            {"fill", {
                "Quantos dos LENGTH passos disparam em EUC.",
                "Distribuídos o mais uniformemente possível (Bresenham, "
                "equivalente cíclico ao Bjorklund).",
                "FILL baixo (ex. 3 de 16) soa esparso; perto de LENGTH "
                "soa quase contínuo."}},
            {"rotate", {
                "Gira o padrão euclidiano — mesma densidade, fase "
                "diferente.", "", ""}},
            {"swing", {
                "Atrasa os passos ÍMPARES dentro da própria fatia de "
                "tempo.", "", ""}},
            {"drift", {
                "Passeio lento no andamento efetivo (±~12%).",
                "drift=0 → determinístico.", ""}},
            {"gate_len", {
                "Fração de cada passo em que CLOCK fica em nível alto.",
                "", ""}},
            {"accent_a", {
                "1º divisor do acento — ACC dispara quando o passo é "
                "múltiplo de ACC-A (e/ou de ACC-B, ver AND).", "", ""}},
            {"accent_b", {"2º divisor do acento.", "", ""}},
            {"accent_mode", {
                "AND: acento exige múltiplo de A E de B. Desligado: "
                "múltiplo de A OU de B.",
                "", "Compare AND ligado/desligado com ACC-A=3, ACC-B=4 — "
                "polirritmia \"de graça\"."}},
            {"feel", {
                "Agrupamento do passo: reto/tercina/quintina/septina/"
                "nonina/undecina/glitch.",
                "Multiplica MULT por 1/3/5/7/9/11 (quantizado e nomeado, "
                "não precisa acertar o número de ouvido); glitch sorteia "
                "um fator de tempo por passo (~0,7–1,4×) em vez de "
                "multiplicar por um número fixo — o clock deixa de ser "
                "regular.",
                "Compare FEEL=reto e FEEL=tercina no mesmo MULT: a "
                "tercina soa 3x mais rápida, agrupada de 3 em 3."}},
            {"in:ext_clock", {
                "Clock externo — se conectado, CLOCK segue as bordas de "
                "subida em vez do BPM interno.", "", ""}},
            {"in:reset", {"Zera a posição do passo euclidiano.", "", ""}},
            {"in:bpm_mod", {"CV que soma ao BPM.", "", ""}},
            {"out:clock", {"Pulso de passo estável em bpm·mult.", "", ""}},
            {"out:euclid", {"Gate euclidiano (FILL de LENGTH passos).", "", ""}},
            {"out:accent", {"Acento — AND/OR de ACC-A e ACC-B.", "", ""}},
        }},
        {"NOISE", {
            {"rate", {
                "Ritmo do relógio interno do S&H/smooth (ignorado se "
                "TRIG estiver conectado).", "", ""}},
            {"slew", {
                "Tempo de glide da saída SMTH — 0 é instantâneo (degrau, "
                "vira quase um S&H), 1 é ~2 s de deslize.", "", ""}},
            {"spread", {
                "Puxa o sorteio de uniforme pra sino (média de 4 "
                "uniformes) — afeta SH e SMTH.",
                "spread=0 é uniforme (cai igual em qualquer valor); "
                "spread=1 concentra perto de 0.", ""}},
            {"poisson", {
                "Troca o relógio interno periódico por um processo de "
                "Poisson LIVRE — SH/SMTH atualizam em tempos aleatórios, "
                "não presos a um clock. RATE vira a taxa média.",
                "Intervalo = mistura entre o período regular e um sorteio "
                "exponencial (t = −ln(U)/λ); poisson=1 é Poisson puro. "
                "Ignorado se TRIG estiver conectado.",
                "É o \"contador Geiger\" — par da saída GEIG do BOXCAR "
                "(#51). Semeado: dois renders idênticos."}},
            {"in:trigger", {
                "Trigger externo pro S&H/SMTH — presente, substitui o "
                "relógio interno (RATE).", "", ""}},
            {"in:in", {
                "Fonte pro S&H amostrar — sem cabo, o S&H usa o sorteio "
                "interno em vez da entrada.", "", ""}},
            {"out:white", {
                "Ruído branco — energia igual em toda frequência.", "", ""}},
            {"out:pink", {
                "Ruído rosa — cai ~3 dB/oitava (filtro Kellet de 7 "
                "polos). Mais natural pra vento/mar que o branco.", "", ""}},
            {"out:brown", {
                "Ruído marrom — cai ~6 dB/oitava (passeio aleatório "
                "filtrado). Grave, surdo.", "", ""}},
            {"out:sh", {
                "Sample & hold — segura um valor novo a cada pulso "
                "(RATE ou TRIG), degraus.", "", ""}},
            {"out:smooth", {
                "Tensão que desliza até um alvo novo a cada pulso, em "
                "vez de saltar — Buchla 266 \"smooth random\".", "",
                "Compare SH e SMTH com o mesmo RATE: SH pula, SMTH "
                "desliza."}},
            {"out:blue", {
                "Ruído azul — sobe ~3 dB/oitava (branco diferenciado). "
                "Mais agudo/áspero que o branco.", "", ""}},
            {"out:violet", {
                "Ruído violeta — sobe ~6 dB/oitava (diferenciado 2×). "
                "Ainda mais agudo que o azul — quase só chiado.", "", ""}},
            {"out:bit", {
                "1 bit bipolar (+1/−1) direto do gerador, trocando a "
                "cada amostra — textura digital dura, diferente do "
                "degrau do S&H (que só troca no pulso).", "", ""}},
        }},
        {"DRIFT", {
            {"residue", {"A volta ao marco nunca é idêntica: desloca o campo e vira um bit, nesta medida.", "", ""}},
            {"elastic", {"Como o campo volta ao repouso: MOLA (o de sempre) · BORRACHA (livre no centro, forte nas bordas) · PLÁSTICO (sem volta: o repouso anda).", "", ""}},
            {"in:capture", {"Guarda AGORA o marco: a paisagem a que a deriva volta (com ANCHR).", "", ""}},
            {"rate", {
                "Ritmo do passeio do campo compartilhado — escala de "
                "MINUTOS, não de áudio.", "", ""}},
            {"depth", {
                "Alcance do passeio — quanto o campo pode se afastar do "
                "repouso.", "", ""}},
            {"momentum", {
                "Quanto a velocidade do passeio tende a continuar em vez "
                "de reagir na hora.",
                "vel = vel·(0,2+0,78·momentum) + impulso·(1,1−0,75·"
                "momentum) — momentum alto = trajetória mais suave, "
                "menos nervosa.", ""}},
            {"stride", {
                "0 = as 4 saídas (A-D) andam quase juntas; 1 = cada uma "
                "pro seu lado.",
                "Cada saída lê o mesmo campo com PESOS diferentes — "
                "STRIDE controla o quanto esses pesos divergem.", ""}},
            {"bias", {
                "Empurra o repouso do campo pra um lado (não fica "
                "centrado em 0).", "", ""}},
            {"anchor", {
                "Memória de topologia — a cada 8 tiques grava o estado "
                "como marco; com probabilidade ∝ anchor², volta pro "
                "marco em vez de dar um passo novo.",
                "anchor=0 é passeio livre (nunca volta); anchor alto faz "
                "a deriva orbitar paisagens já visitadas em vez de "
                "vagar pra sempre.", ""}},
            {"in:advance", {
                "Trigger — força um passo (cadência por compasso/frase "
                "em vez do RATE interno).", "", ""}},
            {"in:rate_mod", {"CV que soma ao RATE.", "", ""}},
            {"out:a", {"Saída correlacionada A — lê o campo com um peso "
                       "próprio.", "", ""}},
            {"out:b", {"Saída correlacionada B — peso diferente de A.", "", ""}},
            {"out:c", {"Saída correlacionada C.", "", ""}},
            {"out:d", {"Saída correlacionada D.", "", ""}},
            {"out:field", {"O passeio cru compartilhado, sem os pesos "
                           "por saída.", "", ""}},
            {"out:event", {"Pulso a cada tique do passeio.", "", ""}},
        }},
        {"MIXER", {
            {"gain1", {"Ganho do canal 1, em dB.", "", ""}},
            {"gain2", {"Ganho do canal 2, em dB.", "", ""}},
            {"gain3", {"Ganho do canal 3, em dB.", "", ""}},
            {"gain4", {"Ganho do canal 4, em dB.", "", ""}},
            {"pan1", {"Posição estéreo do canal 1 (lei de potência "
                      "constante). Fora do MANUAL do PALCO, é a casa do "
                      "canal; o ponto na borda do knob mostra onde ele "
                      "está agora.", "", ""}},
            {"pan2", {"Posição estéreo do canal 2. Fora do MANUAL, é a "
                      "casa; o ponto na borda mostra o lugar de agora.", "", ""}},
            {"pan3", {"Posição estéreo do canal 3. Fora do MANUAL, é a "
                      "casa; o ponto na borda mostra o lugar de agora.", "", ""}},
            {"pan4", {"Posição estéreo do canal 4. Fora do MANUAL, é a "
                      "casa; o ponto na borda mostra o lugar de agora.", "", ""}},
            {"mute1", {"Silencia o canal 1 sem mexer no GAIN.", "", ""}},
            {"mute2", {"Silencia o canal 2.", "", ""}},
            {"mute3", {"Silencia o canal 3.", "", ""}},
            {"mute4", {"Silencia o canal 4.", "", ""}},
            {"out_gain", {"Ganho do barramento de saída — depois da "
                          "soma dos 4 canais.", "", ""}},
            {"in:ch1", {"Entrada de áudio do canal 1.", "", ""}},
            {"in:ch2", {"Entrada de áudio do canal 2.", "", ""}},
            {"in:ch3", {"Entrada de áudio do canal 3.", "", ""}},
            {"in:ch4", {"Entrada de áudio do canal 4.", "", ""}},
            {"out:out", {"Soma estéreo dos 4 canais — normalmente vai "
                        "pro MASTER.", "", ""}},
            {"stage", {"PALCO: MANUAL (o PAN é o lugar), RODA, CÂNONE, "
                       "GESTO ou PÊNDULO. Fora do MANUAL o PAN vira a casa "
                       "e um móbile equilibra o palco pelo peso do som: "
                       "o mais forte fica perto do centro, o leve se move.",
                       "", ""}},
            {"stage_rate", {"Velocidade do trajeto do PALCO (período de "
                            "60 s a 6 s).", "", ""}},
            {"stage_width", {"Abertura do trajeto em torno das casas; o "
                             "palco nunca passa de 0,55.", "", ""}},
            {"in:pan1", {"CV de pan do canal 1 (−1..+1), somada ao lugar.", "", ""}},
            {"in:pan2", {"CV de pan do canal 2.", "", ""}},
            {"in:pan3", {"CV de pan do canal 3.", "", ""}},
            {"in:pan4", {"CV de pan do canal 4.", "", ""}},
            {"in:phrase", {"Gatilho de frase: no GESTO, cada pulso leva um "
                           "canal a um lugar novo que reequilibra o palco.",
                           "", ""}},
        }},
        {"MASTER", {
            {"gain", {
                "Ganho final — depois dele só a proteção de saída "
                "(bloqueio de DC + limitador) e as caixas.",
                "O medidor VU mostra o pico recente relativo ao teto de "
                "−1 dBFS; o quadrado à direita acende quando o "
                "limitador teve mesmo que segurar algo.", ""}},
            {"width", {
                "Largura estéreo (mid/side) — 0 é mono, 1 é normal, 2 é "
                "o dobro de lado.",
                // Achado da escuta de 23 set. 2026: o autor girou o WIDTH
                // e não ouviu diferença. Medido: em fonte MONO a variação
                // é 0,00 dB em todo o curso, e em estéreo é 232 dB. O
                // código está certo — mid/side não tem o que escalar
                // quando os canais são iguais. O que faltava era DIZER
                // isso, em vez de deixar o músico concluir que o knob
                // está quebrado.
                "Não faz nada quando a fonte é MONO, e isso não é "
                "defeito: largura mexe no LADO (a diferença entre os "
                "canais), e num sinal em que L = R o lado é zero. A "
                "maioria dos módulos é mono — para ouvir o WIDTH, "
                "alimente o MASTER com duas fontes diferentes, uma por "
                "canal, ou com um módulo de saída estéreo como o HALL.",
                ""}},
            {"mono", {"Força L=R=(L+R)/2 — checagem de compatibilidade "
                      "mono.", "", ""}},
            {"dc_block", {
                "Bloqueio de DC (passa-alta ~5 Hz) — tira offset que "
                "não é som, só aqueceria o limitador à toa.", "", ""}},
            {"body_guard", {
                "BODY — governador de corpo. Só age em som ALTO, "
                "SUSTENTADO e CONCENTRADO na faixa de 2,5 a 8 kHz, que é "
                "onde o ouvido cansa e dói.",
                "Ataque lento (~250 ms) e limiar alto, de propósito: "
                "transiente, ritmo e rajada de ruído passam intocados — "
                "só o que fica PARADO, alto e concentrado ali dispara "
                "(filtro auto-oscilando, quadrada segurada, folding "
                "travado). Quando dispara, aplica poucos dB de "
                "high-shelf, acompanhando. Na esmagadora maioria do "
                "material ele NÃO age, e é por isso que girar o knob "
                "costuma não mudar nada. A marca laranja na ponta "
                "ESQUERDA do VU acende quando ele está agindo de fato — "
                "sem ela, um controle que trabalha em silêncio é "
                "indistinguível de um controle quebrado.",
                "ponha um FILTER em auto-oscilação na faixa de 3–5 kHz e "
                "deixe soando: é aí que o BODY mostra a que veio. Compare "
                "com ele em 0 (bypass exato) e em 1."}},
            {"limit", {
                "Limitador com look-ahead — segura o pico ANTES dele "
                "chegar, sem distorcer o transiente.",
                "O detector olha o MAIOR entre o pico de amostra e uma "
                "estimativa de pico ENTRE amostras — um pico que a "
                "amostra sozinha não veria também é pego.", ""}},
            {"in:in", {"Entrada estéreo — normalmente vem do MIXER.", "", ""}},
            {"out:out", {"Saída final, estéreo.", "", ""}},
            {"out:level", {
                "Pico de saída com decaimento (~300 ms), 0..1 — CV pra "
                "um módulo SEGUIR o próprio volume do master.", "", ""}},
        }},
        {"WASP", {
            {"cutoff", {"Frequência de corte.", "", ""}},
            {"resonance", {
                "Ressonância — perto de 1 o filtro auto-oscila, mais "
                "\"palhetado\" que o FILTER comum.", "", ""}},
            {"mode", {"LP ↔ BP ↔ HP.", "", ""}},
            {"drive", {
                "Ganho de entrada — empurra o sinal pro ceifador ANTES "
                "do filtro.", "", ""}},
            {"grit", {
                "Joelho do ceifador no laço — quanto mais GRIT, mais "
                "cedo e mais duro ceifa.",
                "Estudado do EDP Wasp (1978): um inversor CMOS 4069 "
                "usado como ganho dentro de um Sallen-Key não-linear.",
                ""}},
            {"bias", {
                "Teto assimétrico — soma harmônicos pares (mais "
                "\"buzz\") e bloqueia DC.", "", ""}},
            {"drift", {
                "Passeio lento e correlacionado no corte/ressonância.", "", ""}},
            {"in:in", {"Entrada de áudio.", "", ""}},
            {"in:cutoff_mod", {"CV que soma ao CUT.", "", ""}},
            {"in:res_mod", {"CV que soma a RESO.", "", ""}},
            {"out:out", {"Saída filtrada/ceifada.", "", ""}},
        }},
        {"BOXCAR", {
            {"delay", {
                "Onde a janela de amostragem abre, como fração do período "
                "medido pelo TRIG. Gira uma \"cabeça de leitura\" por "
                "dentro da forma de onda capturada.",
                "Inspirado no boxcar averager (integrador de porta) — "
                "equipamento de teste nuclear. O DELAY é o \"aperture "
                "delay\" do instrumento.", ""}},
            {"aperture", {
                "Largura da janela, fração do período. →0 = amostra "
                "pontual (vira um S&H de fase fixa); larga = a média "
                "borra um arco da onda.", "", ""}},
            {"average", {
                "Profundidade N da média: quantas capturas se empilham "
                "num mesmo ponto de fase. N alto = o ruído descorrelato "
                "some (~1/√N), o sinal coerente fica.",
                "Média corrente com piso 1/min(N, capturas) — as "
                "primeiras capturas contam mais, depois estabiliza.", ""}},
            {"scan", {
                "Velocidade e direção com que o DELAY varre o período "
                "sozinho. 0 = estático (um ponto só). ≠0 = a janela "
                "passeia e reconstrói a onda TODA (scanning boxcar).",
                "Os modos RECONSTRUCT e OSC precisam de SCAN≠0 pra o "
                "buffer de fase encher.", ""}},
            {"mode", {
                "0 FOLLOWER — a saída segura a média da última janela "
                "(um S&H de janela). 1 RECONSTRUCT — toca a onda "
                "reconstruída em sincronia com o TRIG. 2 OSC — relê o "
                "buffer reconstruído a RATE, livre do TRIG.",
                "No modo 2 a \"wavetable\" é o que o módulo ouviu, "
                "mediado — a onda vem da própria história (desvio "
                "Warps/Rings: a relação é o processo).", ""}},
            {"rate", {
                "Relógio interno (se TRIG estiver livre) e frequência de "
                "releitura no modo OSC.", "", ""}},
            {"thresh", {
                "Limiar do auto-trigger: sem cabo no TRIG, um cruzamento "
                "ascendente de IN por este nível é a referência de "
                "repetição (edge trigger de osciloscópio). O jack THR "
                "soma CV.", "", ""}},
            {"geiger", {
                "Densidade de um trem de gates de POISSON livre na saída "
                "GEIG — não preso a nenhum clock. 0 = saída muda.",
                "t = −ln(U)/λ, λ ≈ 0,5 + geiger²·40 ev/s. Semeado "
                "(xorshift) — dois renders idênticos. É o \"contador "
                "Geiger\"; o NOISE tem o mesmo modo (POIS).", ""}},
            {"blend", {
                "IN ↔ resultado. 0 = passa o seco (bypass); 1 = só o "
                "processado.", "", ""}},
            {"in:in", {
                "Sinal a analisar (áudio ou CV). Desconectado, o módulo "
                "usa um piso de ruído interno de −34 dB pra ter o que "
                "reconstruir (soa ao carregar).", "", ""}},
            {"in:trig", {
                "Referência de repetição — o evento a que as capturas se "
                "travam. Sem cabo: cruzamentos do limiar (THRSH) ou o "
                "relógio interno (RATE).", "", ""}},
            {"in:sweep", {
                "CV somada ao DELAY — varre a posição da janela pela "
                "onda (uma frase de posições vinda de um SEQUENCE).", "",
                ""}},
            {"in:thr", {"CV somada ao limiar THRSH do auto-trigger.", "",
                       ""}},
            {"out:out", {
                "O sinal seguido / reconstruído, misturado com o seco "
                "por BLEND. Clamp de segurança a ±8.", "", ""}},
            {"out:geiger", {
                "Trem de gates de Poisson livre (ver GEI). Gate de "
                "~5 ms.", "", ""}},
        }},
        {"ABACUS", {
            {"op", {
                "Operação entre A e B: 0 soma, 1 subtrai, 2 multiplica, 3 "
                "resto (mod RANGE), 4-7 bit a bit (AND/OR/XOR/NAND).",
                "0-3 é aritmética contínua; 4-7 trata A/B como inteiros de "
                "5 bits (janela ±RANGE → 0..31) e opera nos bits — ideia "
                "Lunetta (Numeric Repetitor).",
                "Compare OP=soma com OP=XOR na mesma entrada — a versão "
                "bit a bit quebra o sinal em degraus imprevisíveis."}},
            {"modulus", {
                "Módulo do contador binário — ele reinicia a cada MOD "
                "tiques de CLOCK.", "", ""}},
            {"steps", {"Nº de degraus da quantização em QNT.", "", ""}},
            {"range", {
                "Janela de tensão (±RNG) usada por MATH/QNT/RECT e pela "
                "rampa interna do contador (quando A não está conectado).",
                "", ""}},
            {"rect_mode", {
                "Modo do retificador: meia-onda positiva, meia-onda "
                "negativa, onda completa, ou sinal (±RANGE/0).", "", ""}},
            {"count_step", {
                "Quanto o contador soma (ou subtrai, se negativo) a cada "
                "CLOCK.", "", ""}},
            {"pattern", {
                "Escolhe qual bit do contador vira P1 (e o par P1/P2).",
                "PAT desloca a janela de 2 bits lidos do contador — bits "
                "baixos trocam rápido (divisor fino), bits altos trocam "
                "devagar (divisor grosso).", ""}},
            {"slew", {"Suaviza MATH e QNT — 0 é degrau instantâneo.", "", ""}},
            {"rate", {"Relógio interno do contador, usado só se CLK estiver "
                      "livre.", "", ""}},
            {"in:a", {
                "Entrada A — sem cabo, a fonte é a própria rampa do "
                "contador (o ABACUS toca melodia e ritmo sozinho).", "", ""}},
            {"in:b", {"Entrada B — usada em soma/subtração/multiplicação e "
                      "nas operações bit a bit.", "", ""}},
            {"in:clock", {"Avança o contador na borda de subida — se livre, "
                          "usa RATE.", "", ""}},
            {"in:reset", {"Zera o contador e a fase interna.", "", ""}},
            {"out:math", {"A ⊕ B por OP.", "", ""}},
            {"out:quant", {"A quantizado em STEPS degraus dentro de RANGE.",
                          "", ""}},
            {"out:rect", {"A retificado conforme RECT.", "", ""}},
            {"out:p1", {"Bit do contador escolhido por PAT — pulso limpo, "
                       "divisor.", "", ""}},
            {"out:p2", {"P1 XOR o bit seguinte — sincopado.", "", ""}},
            {"out:carry", {
                "Pulso curto sempre que o contador cruza um múltiplo de "
                "MOD — a \"virada\" do ritmo.", "", ""}},
        }},
        {"SIGNAL-IN", {
            {"gain", {"Ganho aplicado à entrada de áudio ao vivo.", "", ""}},
            {"bend", {
                "Alcance do pitch-bend do MIDI, em semitons (0–24). "
                "Afeta a saída 1V/O.", "", ""}},
            {"cc_num", {
                "Qual Control Change do MIDI a saída CC segue (1 = mod "
                "wheel).", "", ""}},
            {"listen", {
                "Liga a entrada de fora: o áudio do sistema (microfone, "
                "instrumento) e o MIDI. Começa desligado — só com ele "
                "ligado e alguma saída cabeada o app abre o microfone e "
                "o MIDI.", "", ""}},
            {"out:out", {
                "Áudio da entrada do sistema, canal esquerdo — sem nada "
                "capturando, silêncio (nunca trava, nunca lê lixo).",
                "Lado receptor de um anel SPSC alimentado por uma thread "
                "de captura externa (`AlsaSource`); o núcleo "
                "`rasgo_modular_core` não sabe o que é ALSA.",
                "Rode outro instrumento e ligue L num FILTER — o Rasgo "
                "passa a processar áudio de fora."}},
            {"out:r", {"Áudio da entrada, canal direito.", "", ""}},
            {"out:pitch", {
                "Altura da nota MIDI tocada, como CV 1 V/oct (nota 60 = "
                "0 V), com o pitch-bend somado (× BEND).",
                "Voz MONOFÔNICA com pilha de notas (last-note priority): "
                "solte a nota de cima e a de baixo volta a soar. É a "
                "contraparte de entrada do NOTE-OUT.", ""}},
            {"out:gate", {
                "Alto enquanto alguma tecla está pressionada (rampa de "
                "1 ms anti-clique).", "", ""}},
            {"out:vel", {"Velocity da última nota (0–1), segurada.",
                        "", ""}},
            {"out:cc", {"O valor do CC nº CC# (0–1), segurado.", "", ""}},
            {"clk_div", {
                "A divisão do MIDI clock na saída CLK: semínima, colcheia "
                "(o padrão, que casa com o MULT 2 do CLOCK), semicolcheia "
                "ou os 24 pulsos por semínima.", "", ""}},
            {"out:clk", {
                "Pulsos no andamento do MIDI clock que chega (de uma DAW, "
                "de outro programa ou de uma máquina), na divisão DIV. "
                "Ligue no EXT do CLOCK: o patch segue o andamento de fora.",
                "Os pulsos saem limpos, sem o tremor dos blocos de áudio: "
                "um filtro de tempo (DLL, como o do JACK) acerta cada um, "
                "com um atraso pequeno e constante.", ""}},
            {"out:run", {
                "Alto enquanto a DAW toca (START ou CONTINUE até o STOP). "
                "Uma fonte que manda só clock, sem transporte, também "
                "conta como tocando.", "", ""}},
            {"out:rst", {
                "Um pulso no primeiro tempo depois do START. Ligue no RST "
                "do CLOCK: o “um” do patch cai no “um” da DAW.", "", ""}},
        }},
        {"CHAOS", {
            {"model", {"O atrator: POÇO (o de sempre) · RÖSSLER (o DRIVE anda pela duplicação de período até o caos) · AIZAWA.", "", ""}},
            {"out:y", {"A segunda dimensão do atrator (no POÇO, a velocidade).", "", ""}},
            {"out:z", {"A terceira dimensão do atrator (no POÇO, 0).", "", ""}},
            {"rate", {
                "Velocidade da dinâmica — de CV bem lenta (0,02 Hz) a "
                "textura de áudio (400 Hz).", "", ""}},
            {"drive", {
                "Força da não-linearidade — quanto mais alto, mais forte o "
                "sistema é puxado entre os dois poços estáveis.", "", ""}},
            {"damping", {
                "Amortecimento — alto assenta num poço só; baixo deixa o "
                "sistema oscilar/\"caçar\" entre os dois.", "", ""}},
            {"freeze", {"Congela a dinâmica no valor atual.", "", ""}},
            {"in:reseed", {
                "Trigger — reposiciona x/y num ponto novo aleatório, sem "
                "esperar o sistema escapar sozinho.", "", ""}},
            {"in:rate_mod", {"CV que soma ao RATE.", "", ""}},
            {"out:out", {
                "A posição do sistema, sempre em [−1,1] — o sinal caótico "
                "de poço duplo.",
                "Sem o \"chute\" periódico (ligado ao RATE), o sistema "
                "nunca cruza de um poço pro outro sozinho — é uma EDO "
                "determinística sem forçamento.",
                "Suba DRIVE perto do máximo com DAMP baixo: o sistema "
                "\"caça\" entre os dois poços de forma imprevisível."}},
        }},
        {"CHORD", {
            {"freq", {"Frequência base — a fundamental do acorde.", "", ""}},
            {"chord", {
                "Escolhe o formato do acorde entre 10 tabelas (uníssono, "
                "oitavas, quinta, maior, menor, sus4, maj7, min7, dim, "
                "add9).", "", ""}},
            {"voices", {
                "Quantas vozes soam (2-4) — menos vozes é um acorde mais "
                "simples mesmo com CHORD alto.", "", ""}},
            {"inversion", {
                "Sobe as vozes mais graves uma oitava — inversão do "
                "acorde.", "", ""}},
            {"voicing", {
                "Liga a condução de vozes: na troca de acorde, cada voz "
                "desliza pro tom mais PRÓXIMO do que já tocava, em vez de "
                "pular direto.",
                "Sem VLEAD toda troca é paralela (todas as vozes saltam "
                "juntas); com VLEAD o movimento fica mínimo — atribuição "
                "gulosa por distância, com glide.",
                "Compare CHORD variando com VLEAD ligado/desligado: "
                "desligado soa \"em bloco\", ligado soa como um coral "
                "conduzindo vozes."}},
            {"detune", {"Desafina levemente as vozes entre si — coro.", "", ""}},
            {"wave", {
                "Morfa a forma de cada voz: serra → pulso → triângulo.", "", ""}},
            {"drift", {"Passeio lento e independente por voz.", "", ""}},
            {"in:pitch", {"CV 1 V/oct — soma à base FREQ.", "", ""}},
            {"in:chord_cv", {
                "CV que soma ao knob CHORD — module com HARMONY.root pra "
                "progressões que trocam sozinhas.", "", ""}},
            {"in:fm", {"FM linear simples sobre todas as vozes.", "", ""}},
            {"out:out", {
                "Soma normalizada (1/√vozes) das vozes ativas.", "", ""}},
        }},
        {"CONTROL", {
            {"scale1", {"Atenuversor do canal 1 — ganho de −2 a 2 (negativo "
                       "inverte).", "", ""}},
            {"scale2", {"Atenuversor do canal 2.", "", ""}},
            {"offset1", {
                "Constante somada depois do SCALE — com SCALE=0 vira fonte "
                "de tensão manual.", "", ""}},
            {"offset2", {"Igual ao OFFSET1, canal 2.", "", ""}},
            {"rectify1", {
                "Retificação contínua: 0 passa, 0,5 meia-onda (= max(x,0) "
                "exato), 1 onda completa.", "", ""}},
            {"rectify2", {"Igual ao RECT1, canal 2.", "", ""}},
            {"slew1", {"Tempo de deslize do canal 1 (0-2 s).", "", ""}},
            {"slew2", {"Tempo de deslize do canal 2.", "", ""}},
            {"curve1", {
                "Forma do slew: 0 linear (inclinação constante — "
                "portamento), 1 exponencial (RC — seguidor de envelope).",
                "RECT + SLEW = seguidor de envelope clássico (retifica, "
                "depois passa-baixa).", ""}},
            {"curve2", {"Igual ao CRV1, canal 2.", "", ""}},
            {"sum_mode", {"SUM = soma (com teto) ou média dos dois canais.",
                         "", ""}},
            {"drift", {
                "Passeio lento opt-in nos dois offsets — \"humaniza\" uma "
                "tensão parada.", "", ""}},
            {"in:in1", {"Entrada do canal 1.", "", ""}},
            {"in:in2", {"Entrada do canal 2.", "", ""}},
            {"out:out1", {"Saída processada do canal 1.", "", ""}},
            {"out:out2", {"Saída processada do canal 2.", "", ""}},
            {"out:sum", {"out1+out2, soma ou média conforme SUM.", "", ""}},
        }},
        {"DECISION", {
            {"rate", {"Relógio interno, usado só se TRIG estiver livre.",
                     "", ""}},
            {"bias", {
                "Probabilidade do GATE disparar a cada passo (0 nunca, 1 "
                "sempre).", "", ""}},
            {"spread", {
                "Alcance de X/Y — 0 trava perto de 0, 1 usa a faixa toda "
                "±1.", "", ""}},
            {"shape", {
                "Forma da distribuição de X/Y: 0 uniforme, 1 em sino (soma "
                "de 4 uniformes — central limit, sem log/cos).", "", ""}},
            {"steps", {"Quantiza X/Y em STEPS degraus — 1 é contínuo.", "", ""}},
            {"slew", {"Suaviza a transição entre valores sorteados.", "", ""}},
            {"dejavu", {
                "Probabilidade de RELER a memória em vez de sortear de "
                "novo — o \"déjà-vu\".",
                "Com DEJA alto, o mesmo trecho de LOOP passos tende a se "
                "repetir; com DEJA=0 é sempre sorteio novo.",
                "Suba DEJA aos poucos com LOOP curto: o patch começa a "
                "repetir frases, como um loop que trava sozinho."}},
            {"loop_length", {
                "Tamanho da memória circular relida pelo déjà-vu.", "", ""}},
            {"in:trigger", {
                "Avança um passo na borda de subida — presente, substitui "
                "RATE.", "", ""}},
            {"in:bias_mod", {"CV que soma a BIAS.", "", ""}},
            {"in:spread_mod", {"CV que soma a SPRD.", "", ""}},
            {"out:x", {"CV sorteada (ou relida do déjà-vu), canal X.", "", ""}},
            {"out:y", {"CV sorteada (ou relida), canal Y — independente de "
                      "X.", "", ""}},
            {"out:gate", {
                "Gate de Bernoulli — dispara com probabilidade BIAS a cada "
                "passo.", "", ""}},
        }},
        {"STAGES", {
            {"segments", {
                "Quantos degraus/rampas na volta (2–8). Mais segmentos = "
                "mais resolução na forma.", "", ""}},
            {"rate", {
                "Velocidade da volta no modo LOOP (0,02–20 Hz, +CV). Cada "
                "segmento leva (1/rate)/segments, ajustado por TILT.", "",
                ""}},
            {"contour", {
                "A FORMA dos níveis-alvo: 0 escada subindo (0→1), 0,5 "
                "arco (0→1→0), 1 escada descendo — blend contínuo. É o "
                "'desenho' da função.",
                "Gerador, não editor de breakpoints (identidade RASGO): "
                "você esculpe a forma com macros.", ""}},
            {"curve", {
                "Curva de transição de cada segmento: <0 exponencial "
                "(rápido→lento), 0 linear, >0 logarítmica (devagar→"
                "rápido). Não faz nada com HOLD=1 (não há transição).",
                "", ""}},
            {"hold", {
                "0 = cada segmento DESLIZA suave até o próximo nível "
                "(rampa — envelope/LFO); 1 = SALTA e segura (degrau — "
                "S&H/sequência); entre, rampa parte e segura o resto.",
                "É o knob que faz o STAGES virar envelope OU sequenciador "
                "sem trocar de módulo.", ""}},
            {"tilt", {
                "Distorção das durações: <0 os segmentos do começo mais "
                "longos (attack lento), >0 os do fim (release lento).",
                "", ""}},
            {"jitter", {
                "Passeio lento SEMEADO nos níveis e durações — a forma "
                "'respira' sem deixar de ser reprodutível (jitter=0 → "
                "sem termo, byte-idêntico).", "", ""}},
            {"loop", {
                "Corre livre (LFO complexo de N segmentos) ↔ um disparo "
                "(envelope — precisa do GATE; congela no último nível até "
                "o próximo gate).", "", ""}},
            {"in:gate", {
                "Modo one-shot (LOOP off): a borda de subida inicia uma "
                "passagem. Ignorado no modo loop.", "", ""}},
            {"in:reset", {"Volta ao segmento 0.", "", ""}},
            {"in:rate_mod", {"CV somada a RATE.", "", ""}},
            {"out:out", {"A função — o contorno dos N segmentos.", "", ""}},
            {"out:eoc", {"Pulso no fim da volta (end-of-cycle) — encadeia "
                        "com o RESET de outra instância.", "", ""}},
            {"out:step", {"Pulso em cada fronteira de segmento — STEP → "
                         "ENVELOPE.gate encadeia um AD por segmento.", "",
                         ""}},
        }},
        {"FUNCTION", {
            {"rate", {
                "Velocidade da rampa — de LFO (0,01 Hz) a oscilador de "
                "áudio (12 kHz).",
                "Mesma matemática em qualquer taxa: envelope, LFO e "
                "oscilador são a mesma função, só muda a velocidade.",
                "Suba RATE aos poucos num patch cabeado como envelope — em "
                "algum ponto a rampa vira tom audível."}},
            {"slope", {
                "Forma da rampa: 0 dente-de-serra descendente, 0,5 "
                "triângulo, 1 dente-de-serra ascendente.", "", ""}},
            {"drift", {
                "Passeio lento e correlacionado na taxa efetiva — o tempo "
                "\"respira\" sem nenhuma entrada.",
                "drift=0 é determinístico.", ""}},
            {"sync_enable", {"Liga a resposta ao jack SYNC (reinicia a "
                            "fase).", "", ""}},
            {"in:rate_mod", {"CV 1 V/oct que multiplica RATE.", "", ""}},
            {"in:slope_mod", {"CV que soma a SLOPE.", "", ""}},
            {"in:sync", {"Trigger de hard sync (precisa de SYNC ligado).",
                        "", ""}},
            {"out:uni", {
                "Saída unipolar (0..1) — boa pra envelope/LFO de "
                "amplitude.", "", ""}},
            {"out:bi", {
                "Saída bipolar (−1..1) — boa pra CV de pitch/FM.", "", ""}},
        }},
        {"HARMONY", {
            {"nr_cycle", {"Só no movimento NEO-RIEMANN: o caminho pelas tríades — 0 passeio livre (nunca desfaz o passo), 1 hexatônico (P L…: fecha em 6), 2 octatônico (P R…: fecha em 8), 3 LR (as quintas que caminham).", "", ""}},
            {"out:op", {"Qual transformação aconteceu no último avanço do NEO-RIEMANN: P = ⅓, L = ⅔, R = 1. Para o patch reagir a cada tipo de movimento.", "", ""}},
            {"movement", {
                "Técnica de movimento harmônico: Coltrane / substituição "
                "tritônica+ii-V / mediante cromática / intercâmbio modal / "
                "jazz modal / backdoor ii-V / NEO-RIEMANN (P, L, R: cada "
                "passo move uma só nota da tríade).",
                "Cada técnica tem seu próprio padrão de intervalo de raiz "
                "— Coltrane sempre +4 st (ciclo de 3), backdoor sempre +2 "
                "st, jazz modal quase sempre parado.",
                "Compare MOVE=Coltrane (anda rápido, cíclico) com "
                "MOVE=jazz modal (fica parado, dá um passo raro)."}},
            {"rate", {"Relógio interno, usado só se ADV estiver livre.",
                     "", ""}},
            {"root_start", {
                "Nota fundamental no reset/início (0=C ... 11=B).", "", ""}},
            {"scale_lo", {"Menor índice de escala sorteável nas trocas.",
                         "", ""}},
            {"scale_hi", {"Maior índice de escala sorteável nas trocas.",
                         "", ""}},
            {"hold", {
                "Probabilidade de PULAR uma troca agendada, mantendo o "
                "centro tonal atual.", "", ""}},
            {"in:advance", {
                "Trigger — avança pro próximo centro tonal na borda de "
                "subida; presente, substitui RATE.", "", ""}},
            {"in:reset", {"Volta pro ROOT/escala inicial.", "", ""}},
            {"out:root", {
                "Nova tônica, como CV (semitom/12) — ligue na entrada "
                "ROOT do QUANTIZER.",
                "Só no ROOT, a tônica troca quais notas valem e cada nota "
                "vai à vizinha mais próxima: a mudança é sutil. Para a "
                "melodia SALTAR para o centro novo, ligue esta saída também "
                "na entrada TRSP do QUANTIZER.", ""}},
            {"out:scale", {
                "Novo índice de escala, como CV (índice/11) — ligue na "
                "entrada SCL do QUANTIZER.", "", ""}},
            {"out:change", {
                "Pulso curto (~20 ms) toda vez que ROOT ou SCALE mudam de "
                "verdade.", "", ""}},
        }},
        {"LOGIC", {
            {"rate", {
                "Relógio interno, usado só quando CLK está livre — LOGIC "
                "sozinho vira gerador de ritmo.", "", ""}},
            {"divide", {
                "Contador módulo-N sobre as bordas de CLK — DIV pulsa 1 "
                "vez a cada N.", "", ""}},
            {"multiply", {
                "Mede o período entre bordas de CLK e agenda sub-tiques "
                "dentro dele — multiplica a densidade sem precisar de "
                "clock mais rápido de fora.",
                "Extrapola o período anterior um pouco à frente (estilo "
                "Pamela's) — o primeiro ciclo depois de ligar ainda não "
                "tem período medido.", ""}},
            {"gate_len", {"Duty do pulso DIV.", "", ""}},
            {"delay", {"Atraso do pulso DIV (0-200 ms), num anel de "
                      "amostras.", "", ""}},
            {"in:clock", {"Clock externo — se conectado, substitui o "
                         "relógio interno.", "", ""}},
            {"in:a", {"Entrada A da lógica AND/OR/XOR e do flip-flop.",
                     "", ""}},
            {"in:b", {"Entrada B da lógica AND/OR/XOR.", "", ""}},
            {"in:reset", {"Zera o contador de divisão e o flip-flop.",
                         "", ""}},
            {"out:div", {"Pulso do divisor/multiplicador, com DELAY e GATE "
                        "aplicados.", "", ""}},
            {"out:and", {"A AND B, nível a nível.", "", ""}},
            {"out:or", {"A OR B.", "", ""}},
            {"out:xor", {"A XOR B.", "", ""}},
            {"out:flip", {
                "Flip-flop tipo T — alterna estado a cada borda de subida "
                "de A.", "", ""}},
        }},
        {"LPG", {
            {"mode", {
                "Crossfade filtro↔VCA — 0 só filtro, 1 só VCA, 0,5 os dois "
                "totalmente ativos (o LPG clássico, fecha de vez quando o "
                "envelope cai a 0).", "", ""}},
            {"response", {
                "Tempo da cauda pós-golpe (~30 ms a 2,5 s) — a \"memória\" "
                "do LDR simulado.",
                "Sobe rápido (~2 ms) sempre; desce devagar e freia perto "
                "de 0 — resposta assimétrica de vactrol, não um envelope "
                "simétrico comum.", ""}},
            {"offset", {
                "Abertura de repouso — quanto o LPG fica aberto mesmo sem "
                "golpe.", "", ""}},
            {"resonance", {"Ressonância do filtro de 2 polos.", "", ""}},
            {"bounce", {
                "Overshoot pós-golpe — uma senoide amortecida soma ao "
                "envelope logo depois do STRIKE, simulando o \"repique\" "
                "do vactrol.", "", ""}},
            {"drift", {"Passeio lento e correlacionado na cauda de "
                      "resposta.", "", ""}},
            {"in:in", {"Entrada de áudio a golpear.", "", ""}},
            {"in:strike", {
                "Trigger — abre o envelope na borda de subida, o \"golpe\".",
                "", ""}},
            {"in:cv", {"CV que soma ao STRIKE — abre o LPG por fora, sem "
                      "trigger.", "", ""}},
            {"out:out", {
                "Áudio × envelope de vactrol — o timbre plucky da costa "
                "oeste.", "", ""}},
        }},
        {"MATRIX", {
            {"history", {"Rotas com história: o caminho usado alarga (até 1,2×), o abandonado estreita (até 0,3×); a matriz esquece em ~1 minuto de desuso.", "", ""}},
            {"g11", {"Ganho de IN1 → OUT1 (diagonal — padrão 1, "
                    "passa-direto).",
                    "Cada célula é um atenuversor (−1..1); negativo "
                    "inverte a fase. Duas células não-zero na mesma "
                    "COLUNA (mesmo destino) somam — ou, com RING alto, "
                    "multiplicam (ring-mod de 4 quadrantes).", ""}},
            {"g12", {"Ganho de IN1 → OUT2.", "", ""}},
            {"g13", {"Ganho de IN1 → OUT3.", "", ""}},
            {"g14", {"Ganho de IN1 → OUT4.", "", ""}},
            {"g21", {"Ganho de IN2 → OUT1.", "", ""}},
            {"g22", {"Ganho de IN2 → OUT2 (diagonal — padrão 1).", "", ""}},
            {"g23", {"Ganho de IN2 → OUT3.", "", ""}},
            {"g24", {"Ganho de IN2 → OUT4.", "", ""}},
            {"g31", {"Ganho de IN3 → OUT1.", "", ""}},
            {"g32", {"Ganho de IN3 → OUT2.", "", ""}},
            {"g33", {"Ganho de IN3 → OUT3 (diagonal — padrão 1).", "", ""}},
            {"g34", {"Ganho de IN3 → OUT4.", "", ""}},
            {"g41", {"Ganho de IN4 → OUT1.", "", ""}},
            {"g42", {"Ganho de IN4 → OUT2.", "", ""}},
            {"g43", {"Ganho de IN4 → OUT3.", "", ""}},
            {"g44", {"Ganho de IN4 → OUT4 (diagonal — padrão 1).", "", ""}},
            {"level", {"Ganho geral de saída, antes do SAT.", "", ""}},
            {"norm", {
                "Normalização por coluna — mantém o nível de saída "
                "constante mesmo com vários ganhos altos somados no mesmo "
                "destino.", "", ""}},
            {"ring", {
                "Cruza cada coluna entre soma linear (0) e ring-mod de 4 "
                "quadrantes (1) — duas entradas não-zero no mesmo destino "
                "passam a multiplicar em vez de somar.", "", ""}},
            {"sat", {"Satura suavemente a matriz — segura ela mesmo em "
                    "laço de feedback.", "", ""}},
            {"drift", {
                "Os 16 ganhos respiram lentamente (soma de senos, sem "
                "RNG) — a matriz nunca fica 100% estática.", "", ""}},
            {"in:in1", {"Entrada 1 da matriz.", "", ""}},
            {"in:in2", {"Entrada 2 da matriz.", "", ""}},
            {"in:in3", {"Entrada 3 da matriz.", "", ""}},
            {"in:in4", {"Entrada 4 da matriz.", "", ""}},
            {"out:out1", {"Soma ponderada da coluna 1 (todas as entradas × "
                         "seus ganhos g_1).", "", ""}},
            {"out:out2", {"Soma ponderada da coluna 2.", "", ""}},
            {"out:out3", {"Soma ponderada da coluna 3.", "", ""}},
            {"out:out4", {"Soma ponderada da coluna 4.", "", ""}},
        }},
        {"PLANAR", {
            {"x", {
                "Posição horizontal do ponto no quadrado (0 = lado A/C, "
                "1 = lado B/D). Soma com a CV de X.",
                "Com um gesto tocando, o knob vira nudge bipolar: 0,5 = "
                "sem desvio, <0,5 empurra pra esquerda.", ""}},
            {"y", {
                "Posição vertical (0 = lado A/B de cima, 1 = lado C/D de "
                "baixo). Soma com a CV de Y.", "", ""}},
            {"curve", {
                "Linear (0) ↔ potência constante (1). Linear: os pesos "
                "somam 1 — o morph honesto pra CV. Potência constante: "
                "escala os pesos por 1/√Σw² pra a saída de ÁUDIO não "
                "afundar ~6 dB no centro do quadrado.", "", ""}},
            {"smooth", {
                "Glide de 1 polo no ponto — τ de ~1 ms a ~0,5 s. "
                "De resposta imediata a slew que arrasta a trajetória.",
                "", ""}},
            {"rate", {
                "Velocidade do loop do gesto E da deriva. 0,5 = 1×; "
                "2^((rate−0,5)·4), então 1/16× a 16×.", "", ""}},
            {"drift", {
                "Passeio 2D autônomo do ponto quando não há gesto — "
                "Lissajous de três senos lentos incomensuráveis. "
                "Determinístico, sem RNG. 0 = ponto parado.", "", ""}},
            {"in:a", {"Fonte do canto superior-esquerdo.", "", ""}},
            {"in:b", {"Fonte do canto superior-direito.", "", ""}},
            {"in:c", {"Fonte do canto inferior-esquerdo.", "", ""}},
            {"in:d", {"Fonte do canto inferior-direito.", "", ""}},
            {"in:x", {"CV somada em X (LFO, envelope, outro x_out…).", "", ""}},
            {"in:y", {"CV somada em Y.", "", ""}},
            {"in:gesture", {
                "Gate: enquanto alto, GRAVA a trajetória do ponto "
                "(decimada 32×, até ~4 s).",
                "Na descida, se gravou o bastante, o gesto passa a tocar "
                "em loop. Toque curto (<~2 ms) = limpa, volta ao ao vivo.",
                ""}},
            {"out:out", {
                "A mistura bilinear das 4 fontes, com softclip de "
                "segurança.", "", ""}},
            {"out:x_out", {
                "A posição X efetiva (já suavizada) como CV — cabeie no "
                "cutoff de um FILTER, no pos de um WAVETABLE… o gesto "
                "dirige o patch.", "", ""}},
            {"out:y_out", {"A posição Y efetiva como CV.", "", ""}},
        }},
        {"DRUM", {
            {"tone", {
                "Altura do corpo (20–1000 Hz). Grave = bumbo, médio = "
                "tom/caixa, agudo = clave. 1 V/oct pela entrada PIT.",
                "O corpo é uma senóide com envelope de altura — no golpe "
                "a frequência salta e cai de volta a TONE (o 'pow' do "
                "808).", ""}},
            {"bend", {
                "Profundidade do envelope de altura. 0 = tonal (a "
                "frequência fica em TONE); 1 = varredura de bumbo (salta "
                "6× e desce).",
                "É o pitch-sweep clássico da voz de bumbo — o que dá o "
                "transiente com peso.", ""}},
            {"decay", {
                "Tempo de decaimento geral (~20 ms a ~2 s). Curto = "
                "click/laser; longo = sub que sustenta.", "", ""}},
            {"snap", {
                "Dose da rajada de ruído de ataque — o 'estalo' da caixa, "
                "o chiado do chimbal, o click do bumbo.",
                "Ruído branco por um passa-alta cujo corte sobe com MAP "
                "(808 surdo → acústico brilhante), com envelope próprio "
                "bem curto.", ""}},
            {"map", {
                "Caráter 808 → 909 → acústico. Sobe: o corpo ganha clique "
                "(tanh), o ruído fica mais agudo, entra um pouco de "
                "drive.", "", ""}},
            {"drive", {"Saturação de saída (tanh + makeup) — o crunch do "
                      "909.", "", ""}},
            {"roll", {
                "Auto-disparo interno. 0 = só o gate externo; acima disso "
                "a voz se retriga a ~2–40 Hz — rufo, buzz, e o modo que "
                "toca sozinho.", "", ""}},
            {"drift", {
                "Humanização: cada golpe varia levemente altura/decay/"
                "nível. De um xorshift semeado avançado NO disparo — "
                "mesmos gates → mesmo áudio. 0 = golpes idênticos.",
                "", ""}},
            {"in:gate", {"Trigger — um pulso, um golpe.", "", ""}},
            {"in:accent", {
                "CV de acento: escala o nível (e o brilho) do golpe. "
                "Cabeie TRIGSEQ.accent aqui.", "", ""}},
            {"in:tone", {"CV 1 V/oct somada sobre o knob TONE (toms "
                        "afinados de um SEQUENCE).", "", ""}},
            {"out:out", {"A voz — corpo + estalo, saturada por DRIVE.",
                        "", ""}},
        }},
        {"MATTER", {
            {"freq", {"Frequência fundamental do banco de modos.", "", ""}},
            {"structure", {
                "Corda (0, modos harmônicos) → sino/metal (1, modos "
                "esticados/inarmônicos).", "", ""}},
            {"brightness", {
                "Quantos modos agudos soam — rolloff da amplitude por "
                "modo.", "", ""}},
            {"damping", {
                "Quanto tempo os modos continuam soando depois de "
                "excitados.", "", ""}},
            {"position", {
                "Onde o objeto é excitado — decide QUAIS modos recebem "
                "energia (tocar no nó de um harmônico não o excita).", "",
                "Varra POS devagar com um golpe constante: alguns modos "
                "somem, outros aparecem — é a física real de tocar num "
                "ponto diferente."}},
            {"exciter", {
                "Quanto ruído entra na rajada do golpe interno.", "", ""}},
            {"mix", {"Seco (excitação crua) ↔ molhado (ressonância dos "
                    "modos).", "", ""}},
            {"in:in", {"Entrada de áudio pra excitar os modos (clique, "
                      "ruído, voz).", "", ""}},
            {"in:strike", {"Trigger — dispara um golpe interno (rajada de "
                          "ruído curta).", "", ""}},
            {"in:freq_mod", {"CV 1 V/oct que multiplica FREQ.", "", ""}},
            {"in:struct_mod", {"CV que soma a STRC.", "", ""}},
            {"out:out", {
                "Mistura entre a excitação crua e a ressonância dos 24 "
                "modos.", "", ""}},
        }},
        {"MEMORY", {
            {"grain", {"Duração de cada grão.", "", ""}},
            {"density", {"Quantos grãos novos nascem por segundo.", "", ""}},
            {"position", {
                "Onde no buffer (0=mais recente, até 3 s atrás; 1=mais "
                "antigo) os grãos começam a ler.", "", ""}},
            {"spray", {
                "Espalha a posição de início de cada grão — de leitura "
                "exata a nuvem borrada no tempo.", "", ""}},
            {"pitch", {
                "Transposição da leitura dos grãos, em semitons (±24).",
                "", ""}},
            {"feedback", {
                "Realimenta a saída de volta pro buffer antes de gravar — "
                "o material se acumula/degenera.", "", ""}},
            {"blend", {"Seco (entrada crua) ↔ molhado (nuvem de grãos).",
                     "", ""}},
            {"freeze", {
                "Para a gravação — o buffer vira uma textura fixa, só os "
                "grãos continuam relendo.", "",
                "Ligue FREEZE no meio de uma frase: o material capturado "
                "vira um loop granular estático, sem precisar segurar "
                "gate nenhum."}},
            {"in:in", {
                "Entrada de áudio, gravada continuamente no buffer "
                "(exceto com FREEZE).", "", ""}},
            {"in:position_mod", {"CV que soma a POS.", "", ""}},
            {"in:pitch_mod", {"CV 1 V/oct que soma a PITCH (em oitavas).",
                             "", ""}},
            {"in:freeze_gate", {
                "Gate — nível alto congela o buffer, igual ao toggle "
                "HOLD.", "", ""}},
            {"out:out", {"Mistura entre entrada crua e a nuvem de grãos.",
                       "", ""}},
        }},
        {"MULT", {
            {"dual", {
                "Modo 1→4 (desligado) ou dois múltiplos de 1→2 "
                "independentes (ligado, A-180-2): out1/2 seguem IN, "
                "out3/4 seguem IN2.", "", ""}},
            {"scale1", {"Atenuversor da saída 1 (negativo inverte).", "", ""}},
            {"scale2", {"Atenuversor da saída 2.", "", ""}},
            {"scale3", {"Atenuversor da saída 3 (em DUAL, segue IN2).", "", ""}},
            {"scale4", {"Atenuversor da saída 4 (em DUAL, segue IN2).", "", ""}},
            {"offset1", {
                "Constante somada na saída 1 — sem IN conectado, vira "
                "fonte de tensão manual.", "", ""}},
            {"offset2", {"Constante somada na saída 2.", "", ""}},
            {"offset3", {"Constante somada na saída 3.", "", ""}},
            {"offset4", {"Constante somada na saída 4.", "", ""}},
            {"slew", {"Suaviza as 4 saídas (compartilhado).", "", ""}},
            {"in:in", {
                "Entrada — alimenta as 4 saídas (ou só out1/2 em modo "
                "DUAL).", "", ""}},
            {"in:in2", {
                "2ª entrada — só usada em modo DUAL, alimenta out3/4.",
                "", ""}},
            {"out:out1", {"Saída 1: SCALE1·entrada + OFFSET1.", "", ""}},
            {"out:out2", {"Saída 2: SCALE2·entrada + OFFSET2.", "", ""}},
            {"out:out3", {"Saída 3: SCALE3·entrada + OFFSET3.", "", ""}},
            {"out:out4", {"Saída 4: SCALE4·entrada + OFFSET4.", "", ""}},
        }},
        {"GLIDE", {
            {"time", {
                "Tempo do escorregão na SUBIDA — para uma mudança de 1,0 "
                "(uma oitava). 0 = salto seco.",
                "É a base; a descida sai daqui multiplicada por FALL.", ""}},
            {"fall", {
                "Assimetria: tempo de descida = TIME·6^FALL. −1 = descida "
                "6× mais rápida que a subida; +1 = 6× mais lenta; 0 = "
                "simétrico.", "", ""}},
            {"curve", {
                "Formato do escorregão: 0 = linear (velocidade constante, "
                "chega no tempo exato — MS-20/Minimoog); 1 = exponencial "
                "(RC, arrasta na chegada).",
                "Mesma inclinação no começo; a exponencial desacelera e "
                "só encosta no alvo depois de ~3 TIME.", ""}},
            {"mode", {
                "0 = sempre desliza (portamento clássico); 1 = só enquanto "
                "SLIDE está alto (o slide do TB-303, cada passo decide); "
                "2 = legato (desliza só se GATE segue alto na troca; um "
                "gate novo salta).", "", ""}},
            {"in:pitch", {
                "CV de nota a conduzir (1 V/oct ou qualquer). Sem cabo, a "
                "saída congela no último valor.", "", ""}},
            {"in:slide", {
                "Gate que habilita o escorregão no MODE 1 — venha de uma "
                "linha do TRIGSEQ/TURING pra ter slide generativo.", "", ""}},
            {"in:gate", {
                "Gate da nota, pro MODE 2 (legato): borda de subida = "
                "ataque destacado (salta); sustentado = desliza.", "", ""}},
            {"out:out", {"A CV de nota, agora conduzida.", "", ""}},
            {"out:moving", {"Alto enquanto está escorregando.", "", ""}},
            {"out:done", {
                "Pulso de ~2 ms quando chega ao alvo — pra um acento, "
                "ratchet ou mudança de timbre reagir a \"chegou\".", "", ""}},
        }},
        {"NOTE-OUT", {
            {"in:gate", {
                "Gate/trigger da voz a capturar — a borda de descida "
                "fecha a nota completa.", "", ""}},
            {"in:pitch", {
                "CV 1 V/oct da voz — capturado no instante em que o gate "
                "liga.", "", ""}},
            {"in:velocity", {
                "Velocidade (0-1) — capturada no instante em que o gate "
                "liga; sem cabo, 1,0.", "", ""}},
            {"in:accent", {
                "Acento — capturado no instante em que o gate liga.", "", ""}},
            {"out:gate_thru", {
                "Cópia exata de GATE — precisa encadear aqui pro NOTE-OUT "
                "ficar no caminho de verdade do patch.",
                "O motor só processa módulos que chegam ao sink ativo "
                "(órfãos não custam DSP) — sem esse encadeamento, o "
                "NOTE-OUT nunca roda.",
                "Cabeie ALGO.gate → NOTE-OUT.gate → NOTE-OUT.gate_thru → "
                "ENVELOPE.gate: a nota continua soando igual, e agora "
                "fica registrada na MUSICAL SCORE."}},
            {"out:pitch_thru", {
                "Cópia exata de PITCH — mesmo motivo do GTHR.", "", ""}},
        }},
        {"PARAMETRIC", {
            {"type1", {
                "Tipo do estágio 1: desligado / corte grave / prateleira "
                "grave / realce (peak) / prateleira aguda / corte agudo.",
                "", ""}},
            {"type2", {"Tipo do estágio 2 (mesmas opções do TYPE1).", "", ""}},
            {"type3", {"Tipo do estágio 3.", "", ""}},
            {"type4", {"Tipo do estágio 4.", "", ""}},
            {"freq1", {"Frequência central do estágio 1.", "", ""}},
            {"freq2", {"Frequência central do estágio 2.", "", ""}},
            {"freq3", {"Frequência central do estágio 3.", "", ""}},
            {"freq4", {"Frequência central do estágio 4.", "", ""}},
            {"gain1", {
                "Ganho do estágio 1 — só afeta prateleiras e realce, "
                "cortes não têm ganho.", "", ""}},
            {"gain2", {"Ganho do estágio 2.", "", ""}},
            {"gain3", {"Ganho do estágio 3.", "", ""}},
            {"gain4", {"Ganho do estágio 4.", "", ""}},
            {"q1", {
                "Q do estágio 1 — controla a largura no realce, "
                "reinterpretado como \"slope S\" nas prateleiras (fórmula "
                "RBJ).", "", ""}},
            {"q2", {"Q do estágio 2.", "", ""}},
            {"q3", {"Q do estágio 3.", "", ""}},
            {"q4", {"Q do estágio 4.", "", ""}},
            {"slope1", {
                "Inclinação do corte do estágio 1: 12/24/48 dB/oitava "
                "(1/2/4 biquads em cascata; só afeta os tipos de corte).",
                "", ""}},
            {"slope2", {"Inclinação do corte do estágio 2.", "", ""}},
            {"slope3", {"Inclinação do corte do estágio 3.", "", ""}},
            {"slope4", {"Inclinação do corte do estágio 4.", "", ""}},
            {"output", {"Ganho de saída, depois dos 4 estágios.", "", ""}},
            {"drive", {
                "Satura suavemente a saída, antes do soft-clip de "
                "segurança.", "", ""}},
            {"mix", {"Seco ↔ processado.", "", ""}},
            {"in:in", {"Entrada de áudio.", "", ""}},
            {"in:sweep", {
                "CV 1 V/oct que desloca os 4 estágios JUNTOS, como grupo.",
                "A relação entre as bandas como processo (não um estágio "
                "isolado) — module SWEEP com um LFO lento e o EQ inteiro "
                "\"varre\" o espectro mantendo a forma.", ""}},
            {"in:amount", {"CV que escala os 4 ganhos ao mesmo tempo.",
                          "", ""}},
            {"out:out", {
                "Saída dos 4 estágios em série, com DRIVE/MIX/OUTPUT "
                "aplicados.", "", ""}},
        }},
        {"PLL", {
            {"near_hz", {"O batimento abaixo do qual as frequências contam como encontradas (Hz).", "", ""}},
            {"out:meet", {"Um pulso quando as frequências se encontram (o batimento fica lento) — mesmo sem LOCK.", "", ""}},
            {"out:part", {"Um pulso quando elas se afastam de novo.", "", ""}},
            {"out:beat", {"O batimento como CV: 1 = juntas, 0 = 10 Hz ou mais.", "", ""}},
            {"freq", {
                "Frequência livre — usada quando REF não está conectado, "
                "e como ponto de partida quando está.", "", ""}},
            {"fine", {"Afinação fina em cents.", "", ""}},
            {"shape", {
                "Morph contínuo: seno → triângulo → serra → quadrada.",
                "", ""}},
            {"ratio", {
                "Multiplica a fase da referência antes de comparar — o "
                "PLL trava em sub/super-harmônicos de REF, não só na "
                "mesma nota.",
                "RATIO baixo trava num sub-múltiplo bem lento da "
                "referência — quase um divisor de clock via malha de "
                "fase.",
                "Ligue REF num OSC.saw grave e varra RATIO: o PLL salta "
                "entre travar na oitava, na quinta, em divisores bem "
                "fundos."}},
            {"lock_gain", {
                "Quão forte o PLL persegue a referência — baixo, só se prende a "
                "notas próximas; alto, alcança as distantes (mas mais instável "
                "se a razão não bate exatamente).", "", ""}},
            {"fm_amount", {"Quantidade de FM linear pela entrada FM.", "", ""}},
            {"feedback_amount", {
                "Quanto da rede de feedback (FTYP) entra na fase lida.",
                "A rede modula a FASE, não a frequência, e só na LEITURA "
                "da forma — nunca escreve de volta no acumulador de fase "
                "(por isso não desafina o PLL, só cria textura).", ""}},
            {"feedback_type", {
                "Tipo de feedback: direto / retificado / capacitivo "
                "(memória lenta) / pulso / \"transistor\" (tanh "
                "assimétrico) / refluxo.", "", ""}},
            {"in:pitch", {"CV 1 V/oct — multiplica FREQ.", "", ""}},
            {"in:fm", {"Entrada de FM linear.", "", ""}},
            {"in:ref", {
                "Referência externa (serra bipolar, ex.: OSC.saw) — "
                "presente, o PLL persegue a fase dela em vez de tocar "
                "livre.", "", ""}},
            {"out:out", {
                "A forma de onda (SHAPE), na frequência corrigida pela "
                "perseguição de fase.", "", ""}},
            {"out:ring", {
                "out × ref — o mesmo heterodino clássico entre dois "
                "osciladores.", "", ""}},
            {"out:lock", {
                "0..1 — quão perto o detector de fase está de zero (1 = "
                "travado).",
                "",
                "Ligue LOCK num VCA: o volume sobe sozinho quando o PLL "
                "trava na referência, e cai quando está \"caçando\"."}},
        }},
        {"QUANTIZER", {
            {"scale_b", {"A escala B, para onde a escala A (SCALE) caminha quando MRPH sobe.", "", ""}},
            {"morph", {"A máquina de escalas: os graus de A deslizam até os de B, passando por alturas entre as duas; os graus só de B entram a partir do meio. 0 = A, 1 = B.", "", ""}},
            {"in:morph_cv", {"CV somada ao MRPH (0–1).", "", ""}},
            {"scale", {
                "Escala musical (12 tabelas curadas — cromática, maior, "
                "modos, pentatônicas, tons inteiros, oitava — e a 13ª, o "
                "CRIVO, desenhado pelos knobs M1/R1/M2/R2). A 14ª é o "
                "BANCO: as 2576 escalas do Trioio, cada uma com a fonte "
                "citada — clique no visor para escolher. Com cabo "
                "na entrada SCL, quem manda é o cabo (até a 12ª).", "", ""}},
            {"tuning", {"A afinação: 12-EDO (o temperamento de sempre) · Justa (razões puras de 5-limite) · Pitagórica (quintas puras) · Mesotônica ¼ de coma — as três medidas a partir da tônica, então acompanham o HARMONY e o TOM — · 19-EDO · 31-EDO (outra grade de notas).", "", ""}},
            {"sieve_m1", {"CRIVO: o 1º módulo (2–13). Entram as notas n ≡ R1 (mod M1), contadas da tônica. Com um módulo que não divide 12, a escala não se repete na oitava.", "", ""}},
            {"sieve_r1", {"CRIVO: o 1º resíduo — onde a 1ª peneira começa.", "", ""}},
            {"sieve_m2", {"CRIVO: o 2º módulo (2–13).", "", ""}},
            {"sieve_r2", {"CRIVO: o 2º resíduo.", "", ""}},
            {"sieve_and", {"CRIVO: desligado = união (as notas de uma OU da outra peneira); ligado = interseção (só as das duas — escalas raras). Interseção vazia volta à união.", "", ""}},
            {"root", {"Tônica da escala (0=C ... 11=B). Com cabo na "
                      "entrada ROOT, quem manda é o cabo.", "", ""}},
            {"range", {
                "Quantas oitavas a CV de entrada cobre antes de "
                "quantizar.", "", ""}},
            {"glide", {
                "Tempo de portamento entre uma nota quantizada e a "
                "próxima.", "", ""}},
            {"hysteresis", {
                "Zona-morta antes de trocar de grau — evita tremular "
                "entre dois graus vizinhos com CV instável.", "", ""}},
            {"in:cv", {"CV contínua a quantizar.", "", ""}},
            {"in:transpose", {
                "CV 1 V/oct que soma antes de quantizar — transpõe a "
                "escala inteira.", "", ""}},
            {"in:trigger", {
                "Sample & hold — presente, a nota só atualiza no pulso "
                "(assim TURING/DECISION viram melodia).", "", ""}},
            {"in:root_cv", {
                "Tônica por cabo (semitom/12), no lugar do knob ROOT — "
                "ligue aqui a saída ROOT do HARMONY.", "", ""}},
            {"in:scale_cv", {
                "Escala por cabo (índice/11), no lugar do knob SCALE — "
                "ligue aqui a saída SCALE do HARMONY.", "", ""}},
            {"out:pitch", {
                "CV quantizada, em 1 V/oct — pronta pra alimentar "
                "OSC.pitch.", "", ""}},
            {"out:gate", {
                "Pulso curto (~5 ms) toda vez que a nota realmente muda.",
                "", ""}},
            {"out:semitone", {
                "A mesma nota, normalizada pra ±1 em vez de oitavas — "
                "útil como CV de controle.", "", ""}},
        }},
        {"SH", {
            {"rate", {"Relógio interno, usado só se TRIG1/2 estiver livre.",
                     "", ""}},
            {"slew1", {
                "Tempo de deslize do canal 1 até o valor amostrado — 0 é "
                "degrau instantâneo.", "", ""}},
            {"slew2", {"Igual ao SLW1, canal 2.", "", ""}},
            {"slope", {
                "Assimetria do deslize: >0 desliza pra baixo devagar e "
                "sobe rápido (portamento de pluck), <0 o oposto, 0 "
                "simétrico.", "", ""}},
            {"track1", {
                "TRK1 ligado: enquanto o trigger fica alto, segue IN1 ao "
                "vivo (track & hold) em vez de amostrar só na borda.",
                "", ""}},
            {"track2", {"Igual ao TRK1, canal 2.", "", ""}},
            {"spread", {
                "Puxa o sorteio interno de uniforme pra sino — só afeta "
                "os canais sem IN conectado.", "", ""}},
            {"correlation", {
                "Correlação entre os dois acasos internos: −1 espelhados, "
                "0 independentes, 1 gêmeos.",
                "Só afeta os canais usando o sorteio interno (sem IN "
                "conectado) — com IN1/IN2 cabeados, CORR não tem efeito.",
                "Suba CORR pra 1 com os dois canais no interno: os dois "
                "passam a sortear exatamente o mesmo valor a cada pulso."}},
            {"in:in1", {"Fonte do canal 1 — sem cabo, usa o sorteio "
                       "interno.", "", ""}},
            {"in:trig1", {"Trigger do canal 1 — presente, substitui RATE.",
                         "", ""}},
            {"in:in2", {
                "Fonte do canal 2 — sem cabo, usa o sorteio interno "
                "(correlacionável com o canal 1 via CORR).", "", ""}},
            {"in:trig2", {"Trigger do canal 2.", "", ""}},
            {"out:out1", {
                "Valor amostrado do canal 1, com SLW1/SLOPE aplicados.",
                "", ""}},
            {"out:out2", {"Valor amostrado do canal 2.", "", ""}},
        }},
        {"SCOPE", {
            {"trigger", {"Nível de disparo do comparador.", "", ""}},
            {"edge", {
                "Dispara na borda de descida (ligado) ou subida "
                "(desligado).", "", ""}},
            {"reject", {
                "Zona de histerese ao redor do nível de disparo — evita "
                "disparo múltiplo por ruído perto do limiar.", "", ""}},
            {"response", {
                "Velocidade dos seguidores de LVL/BRT/PIT — ataque sempre "
                "bem mais rápido que o release.", "", ""}},
            {"hold", {"Congela LVL/BRT/PIT no valor atual.", "", ""}},
            {"sens", {
                "Sensibilidade do detector de ONSET (ataque): alto = "
                "dispara em qualquer subida de amplitude; baixo = só nos "
                "ataques fortes. Envelope rápido vs lento.", "", ""}},
            {"in:in", {"Sinal a analisar/exibir.", "", ""}},
            {"in:ext", {"Fonte externa de disparo — sem cabo, TRIG usa o "
                       "próprio IN.", "", ""}},
            {"out:thru", {
                "IN copiado sem alteração — é o que o Display do painel "
                "desenha.", "", ""}},
            {"out:trig", {"Pulso quando IN cruza TRIGGER na direção de "
                         "EDGE.", "", ""}},
            {"out:level", {
                "Pico do sinal, como CV — a medição do scope volta pro "
                "patch.", "", ""}},
            {"out:bright", {
                "Centroide espectral (agudo↔grave), como CV — quanto mais "
                "alto, mais brilhante o sinal.",
                "Calculado por um diferenciador simples (energia da "
                "derivada / energia do sinal, Parseval) — sem FFT, "
                "RT-seguro.", ""}},
            {"out:pitch", {
                "Altura detectada em 1 V/oct — autocorrelação (YIN) num "
                "sinal decimado, robusta a harmônicos (serra, acorde). "
                "Faixa ~53–1000 Hz; ruído → 0.",
                "O ZCR anterior reportava a oitava errada em som rico; o "
                "YIN acha o período pela diferença acumulada normalizada.",
                "SCOPE.pitch → OSC.pitch: um segundo oscilador afina pela "
                "altura da entrada."}},
            {"out:onset", {
                "Pulso a cada ATAQUE/transiente do sinal (envelope rápido "
                "> lento × SENS). Um gate de ~2 ms; não dispara em tom "
                "estável.",
                "É o detector de transiente clássico (Maths ch2/3 pra "
                "áudio). Ruído estável não dispara.",
                "SCOPE.onset ← uma linha de bateria → dispara ENVELOPE/LPG "
                "no compasso do áudio; ou re-dispara o SAMPLER."}},
            {"pit_oct", {
                "Transpõe o PIT em oitavas inteiras (−2..+2) — o oscilador "
                "que segue a entrada toca abaixo ou acima dela.", "", ""}},
            {"pit_keep", {
                "Ligado: no silêncio e no ruído o PIT segura a última altura "
                "confiável. Desligado (padrão): o PIT volta a 0 (110 Hz).",
                "Sem o KEEP, um oscilador ligado no PIT cai para um Lá grave "
                "a cada pausa da entrada.", ""}},
            {"out:conf", {
                "Gate ligado enquanto o PIT é confiável (período estável e "
                "nível acima do silêncio).", "",
                "SCOPE.conf → VCA ou LPG da voz que segue o PIT: ela só soa "
                "quando há nota na entrada."}},
        }},
        {"CRUSH", {
            {"rate", {
                "Taxa do sample-and-hold interno (100 Hz–24 kHz, +CV). "
                "Baixo = escada grossa + aliasing forte (a 'voz de robô' "
                "dos 8-bit) — NÃO há filtro anti-alias, o aliasing É o som.",
                "", "LFO → RATE varre a taxa: o 'engoli-fita ao "
                "contrário'."}},
            {"bits", {
                "Quantiza a amplitude a 2^bits níveis "
                "(round(x·L)/L). bits=1 ≈ onda quadrada; bits=16 ≈ "
                "transparente.", "",
                "ENVELOPE → BITS: a resolução cai na cauda da nota."}},
            {"drive", {
                "Ganho ANTES da quantização — empurra o sinal pro "
                "transbordo (ver WRAP).", "", ""}},
            {"wrap", {
                "Como o sinal que passa de ±1 se comporta: 0 CLIPA "
                "(limita), 1 ENROLA (mod(x+1,2)−1 — o estouro de inteiro, "
                "dente de serra brutal), entre os dois um blend.",
                "Com DRIVE alto + WRAP=1 o sinal enrola várias vezes → "
                "harmônicos até Nyquist, aliasa (aceito — é o efeito).",
                ""}},
            {"glitch", {
                "Probabilidade, por amostra-de-hold, de uma FALHA: "
                "amostra travada (fica no valor anterior), dropout "
                "(silêncio) ou repique (o anterior amplificado). Simula "
                "uma conexão digital ruim / CD arranhado.",
                "Semeado (xorshift) — o mesmo patch soa igual duas vezes. "
                "Dano REPRODUTÍVEL, ao contrário de um bug.", ""}},
            {"jitter", {
                "Instabilidade da taxa do S&H — o clock treme → "
                "instabilidade de afinação (o 'wow' digital). Semeado.",
                "", ""}},
            {"tone", {
                "Filtro de 1 polo na saída (o filtro de reconstrução, ou "
                "a falta dele): <0 passa-baixa (dócil), >0 passa-alta "
                "(só o lixo agudo), 0 neutro.", "", ""}},
            {"mix", {"Seco ↔ destruído. 0 = passa-direto (bypass exato).",
                     "", ""}},
            {"in:in", {
                "Áudio a destruir. Desconectado + MIX>0 → o S&H amostra o "
                "próprio ruído branco → uma fonte de ruído lo-fi/glitch.",
                "", ""}},
            {"in:rate_mod", {"CV somada a RATE.", "", ""}},
            {"in:mix_mod", {"CV somada a MIX (o dano entra por dose, via "
                           "um ENVELOPE).", "", ""}},
            {"out:out", {"O sinal destruído, misturado com o seco por "
                        "MIX. Clamp de segurança a ±4.", "", ""}},
        }},
        {"SHIFTER", {
            {"shift", {
                "Move o espectro INTEIRO por tantos HERTZ (−2000..2000, "
                "+CV em SFT: 1 unidade = 1000 Hz). 0 = passa-direto. "
                "Como o deslocamento é em Hz e não em razão, os parciais "
                "deixam de ser harmônicos → metálico, sineiro.",
                "Deslocador de frequência (SSB — single sideband): "
                "diferente do ring-mod do SHAPE, que dá as DUAS bandas "
                "(soma e diferença) simétricas. Aqui `up` = espectro + "
                "shift, `down` = espectro − shift, cada um em sua saída.",
                "Δf pequeno (5–20 Hz) = um 'fase' que nunca fecha (as duas "
                "cópias batem devagar). Δf grande = clangor inarmônico."}},
            {"feedback", {
                "Parte da saída `up` volta pra entrada e é deslocada de "
                "novo a cada volta (o laço tem ~5 ms): alonga a cauda, e com "
                "SHIFT grande o rastro de cada ataque sobe. `feedback` "
                "negativo puxa de `down`. `tanh` no laço — nunca explode.", "",
                "SHIFT ~100 Hz + FEEDBACK ~0,9 = cada ataque deixa um rastro "
                "que sobe."}},
            {"tone", {
                "Inclina o molhado (1 polo): <0 abafa o agudo do sinal "
                "deslocado, >0 realça. 0 = neutro.", "", ""}},
            {"drift", {
                "Wobble lento e SEMEADO no Δf (±drift·50 %) — o "
                "deslocamento 'respira', nunca fixo. Determinístico. "
                "0 = estático.", "", ""}},
            {"mix", {"Seco (IN) ↔ deslocado, nas DUAS saídas. 0 = bypass.",
                    "", ""}},
            {"in:in", {"O som a deslocar — uma voz, um acorde, um pad.",
                      "", ""}},
            {"in:shift_mod", {"CV somada em SHIFT, em Hz (1 unidade = "
                             "1000 Hz). LFO → um vibrato de espectro.",
                             "", ""}},
            {"out:up", {"Espectro + SHIFT (a banda lateral superior).",
                       "", ""}},
            {"out:down", {"Espectro − SHIFT (a banda inferior). Cabeie as "
                         "duas em destinos diferentes — a relação entre "
                         "elas é o processo.", "", ""}},
        }},
        {"SHAPE", {
            {"tear", {"A dobra que rasga: o ponto de reflexão muda a cada ciclo da onda (na passagem por zero, então não estala). 0 = a dobra de sempre.", "", ""}},
            {"ring", {"Mistura IN com IN×MOD (ring-mod de 4 quadrantes).",
                     "", ""}},
            {"fold", {
                "Quantidade de dobra — waveshaper que reflete o sinal em "
                "vez de cortar (wavefolder).", "", ""}},
            {"symmetry", {
                "Desloca o centro da dobra — soma harmônicos pares "
                "(\"buzz\") em vez de só ímpares.", "", ""}},
            {"wrap", {
                "Mistura a dobra triangular (reflete) com wrap-around "
                "seco (corta e reentra do outro lado).", "", ""}},
            {"sat", {"Saturação (tanh) depois da dobra.", "", ""}},
            {"level", {"Ganho de saída (VCA embutido).", "", ""}},
            {"drift", {"Passeio lento e correlacionado na quantidade de "
                      "dobra.", "", ""}},
            {"in:in", {"Entrada de áudio a moldar.", "", ""}},
            {"in:mod", {"Sinal pro ring-mod (multiplicado por IN, "
                       "misturado via RING).", "", ""}},
            {"in:fold_mod", {"CV que soma a FOLD.", "", ""}},
            {"out:out", {
                "Áudio processado pela cadeia ring→fold→wrap→sat→level.",
                "", ""}},
        }},
        {"SPACE", {
            {"time", {"Tempo base do atraso.", "", ""}},
            {"taps", {
                "Quantas tomadas somam na saída molhada — mais tomadas é "
                "mais denso.", "", ""}},
            {"spread", {
                "Espalha os tempos das tomadas entre si — 0 todas juntas "
                "(eco simples), 1 bem distribuídas (textura rítmica).",
                "", ""}},
            {"feedback", {
                "Quanto da saída volta pra entrada do atraso — mais "
                "repetições, cauda mais longa.", "", ""}},
            {"diffusion", {
                "Mistura a saída molhada crua com a mesma saída passada "
                "por uma cadeia de all-pass — de eco discreto a cauda de "
                "reverb espalhada.", "", ""}},
            {"tone", {
                "Brilho da realimentação — baixo escurece a cauda a cada "
                "repetição (mais natural), alto mantém o brilho.", "", ""}},
            {"mod", {
                "Profundidade de um LFO lento no tempo de leitura — "
                "chorus/ensemble nos ecos.", "", ""}},
            {"mix", {"Seco ↔ molhado.", "", ""}},
            {"in:in", {"Entrada de áudio.", "", ""}},
            {"in:time_mod", {"CV que soma a TIME.", "", ""}},
            {"in:feedback_mod", {"CV que soma a FBK.", "", ""}},
            {"out:out", {"Seco + molhado, misturados por MIX.", "", ""}},
            {"out:wet", {
                "Só a parte molhada (tomadas + difusão), sem o seco — "
                "útil pra rotear o espaço separado do sinal direto.",
                "", ""}},
        }},
        {"HALL", {
            {"size", {
                "Tamanho do espaço — escala os 8 comprimentos de linha "
                "de ~8 ms (sala) a ~88 ms (hall).",
                "É uma rede de atraso realimentada (FDN): 8 linhas + uma "
                "matriz de Householder (sem perda) as recombina a cada "
                "volta. O SPACE é comb+allpass; isto é a rede.",
                "Cabeie um LFO lento em SIZE: a sala 'respira' e desafina "
                "a cauda (efeito de fita)."}},
            {"decay", {
                "Tempo de cauda (RT60): 0,2 s a 15 s. Perto do máximo a "
                "cauda quase não decai.",
                "O ganho de cada linha sai de RT60: g = 10^(−3·tempo/"
                "RT60). Householder é ortogonal, então g < 1 sempre "
                "decai, nunca explode.", ""}},
            {"damp", {
                "Passa-baixa dentro do laço de cada linha — o agudo decai "
                "antes do grave, como numa sala real. 0 = brilhante, "
                "1 = escuro.", "", ""}},
            {"mod", {
                "Profundidade da modulação do ponto de leitura de cada "
                "linha (LFOs lentos, fases distintas) — chorus na cauda, "
                "quebra o 'apito' metálico. Determinístico, sem RNG.",
                "", ""}},
            {"pre", {
                "Pré-atraso: 0 a ~120 ms antes da rede. Separa o som "
                "direto da reverberação — o que define o tamanho "
                "percebido.", "", ""}},
            {"mix", {"Seco ↔ molhado. 0 = passa-direto.", "", ""}},
            {"in:in", {"Áudio a reverberar (somado mono).", "", ""}},
            {"in:size", {"CV somada em SIZE.", "", ""}},
            {"in:decay", {"CV somada em DECAY.", "", ""}},
            {"in:freeze", {
                "Gate: enquanto alto, a cauda vira infinita (g = 1, a "
                "rede preserva energia) e a entrada nova para de entrar — "
                "como o HOLD do LOOPER, mas pro espaço.", "", ""}},
            {"out:l", {"Canal esquerdo (combinação das linhas pares).",
                      "", ""}},
            {"out:r", {"Canal direito (linhas ímpares) — descorrelacionado "
                      "do L pra a imagem ficar larga.", "", ""}},
        }},
        {"SAMPLER", {
            {"start", {
                "Ponto de partida da reprodução, dentro da fatia "
                "selecionada (0 = começo, 1 = fim).", "", ""}},
            {"speed", {
                "Varispeed bipolar: sinal·2^(|speed|·2) → ±0,25× a ±4×. "
                "Negativo = tocar de trás pra frente.",
                "Sem REPIT, a velocidade e a altura andam juntas (como um "
                "toca-fitas). 2× mais rápido = uma oitava acima.",
                "Cabeie SEQUENCE → PIT e toque a mesma fatia em várias "
                "alturas."}},
            {"slices", {
                "Divide o buffer gravado em N fatias iguais (1–16). O CV "
                "de POS escolhe qual disparar.",
                "É o 'chop' do MPC — grava um compasso, corta em 8, "
                "dispara as fatias fora de ordem por um TRIGSEQ.", ""}},
            {"repitch", {
                "0 = a transposição (PIT) muda a velocidade (varispeed). "
                "1 = a velocidade fica solta e a altura vem de um "
                "pitch-shifter (a duração da fatia é preservada).",
                "O pitch-shifter é o do G09.pitchshift.pd do Pure Data, "
                "portado do Navalha 2 (crédito: Glerm Soares / Lúcio "
                "Araújo).", ""}},
            {"wear", {
                "Desgaste por disparo: jitter no ponto de início, redução "
                "de taxa de amostragem e bit-crush que crescem com o "
                "knob. Cada disparo soa um pouco diferente.",
                "Determinístico — um xorshift semeado NO disparo, então a "
                "mesma sequência de triggers dá o mesmo áudio.", ""}},
            {"loop", {
                "One-shot (desligado) ↔ loop da fatia (ligado). O ponto "
                "de loop não tem crossfade ainda — pode estalar em fatia "
                "muito curta.", "", ""}},
            {"in:trig", {"Dispara a fatia atual.", "", ""}},
            {"in:in", {"Áudio a gravar (enquanto REC estiver alto).",
                      "", ""}},
            {"in:rec", {
                "Gate: enquanto alto, grava IN no buffer (até ~8 s). Na "
                "descida, congela o comprimento gravado.",
                "Sem gravar e sem arquivo carregado pelo painel, o "
                "SAMPLER fica em silêncio.", ""}},
            {"in:pos", {"CV (0–1) que escolhe a fatia.", "", ""}},
            {"in:pitch", {"CV 1 V/oct — transposição (via velocidade ou "
                         "pitch-shifter, conforme REPIT).", "", ""}},
            {"out:out", {"A fatia tocada, com de-click adaptativo nas "
                        "bordas.", "", ""}},
        }},
        {"LOOPER", {
            {"time", {
                "Comprimento do atraso — de eco curto a laço de 2 s.",
                "É a distância entre a cabeça de escrita e a de leitura no "
                "buffer circular; muda suavizada pra não estalar.",
                "Com FBK alto, gire TIME devagar: o laço 'estica' e "
                "'encolhe' como fita puxada à mão."}},
            {"feedback", {
                "Quanto da saída volta pro laço — acima de 1 auto-oscila.",
                "O sinal realimentado passa pelo filtro de AGE e por um "
                "tanh que segura o nível antes de somar de volta.",
                "Ponha em ~1.05 sem entrada: o laço se sustenta e o AGE "
                "vira o timbre da cauda."}},
            {"age", {
                "Caráter de fita/BBD: perda de agudo no laço, wow & "
                "flutter, saturação e chiado.",
                "Um passa-baixa dentro da realimentação escurece a cada "
                "volta; dois LFOs lentos (~0,9 e ~6,5 Hz) modulam a "
                "leitura; ruído semeado soma no laço.",
                "Segure com HOLD e suba o AGE: cada repetição fica um "
                "pouco mais escura e trêmula, como cópia de cópia."}},
            {"mix", {"Seco ↔ molhado na saída OUT.", "", ""}},
            {"hold", {
                "Congela o laço: para de escrever e repete a janela atual "
                "pra sempre.",
                "Na borda de subida ancora a janela na posição de escrita "
                "atual; a leitura passa a circular só nesse trecho, sem "
                "realimentação nova.",
                "Toque uma frase, ligue HOLD no fim dela e improvise por "
                "cima — o trecho vira base."}},
            {"reverse", {
                "Lê o laço de trás pra frente, sem clique.",
                "Duas leituras em janela de Hann defasadas meia volta se "
                "cruzam (crossfade), então a virada no fim do buffer não "
                "estala.",
                "Combine REV + HOLD: um trecho fixo tocando ao contrário "
                "em loop."}},
            {"heads", {
                "1 cabeça = eco simples. 2–4 = eco de fita MULTI-CABEÇA "
                "(Space Echo): as cabeças extras leem frações do TIME "
                "(0,75 / 0,5 / 0,25×) e somam — eco denso e rítmico.",
                "Como as cabeças de reprodução do Roland RE-201 antes da "
                "cabeça de apagar; a realimentação regenera todas.",
                "FBK perto de 1 + TIME longo + várias cabeças = "
                "Frippertronics denso."}},
            {"in:in", {"Entrada de áudio.", "", ""}},
            {"in:time", {"CV que soma a TIME (em segundos).", "", ""}},
            {"in:freeze", {"Gate: enquanto alto, equivale a HOLD ligado.",
                          "", ""}},
            {"in:rev", {"Gate: enquanto alto, equivale a REV ligado.",
                       "", ""}},
            {"out:out", {"Seco + molhado, misturados por MIX.", "", ""}},
            {"out:wet", {"Só o laço, sem o seco.", "", ""}},
        }},
        {"TURNTABLE", {
            {"speed", {
                "Velocidade alvo do prato: sinal·2^|speed| → ±0,5× a ±2× "
                "(33⅓ ↔ 45 ↔ lento). Negativo = disco girando pra trás.",
                "É só o ALVO — o prato tem massa e leva tempo pra chegar "
                "lá (ver TORQ).",
                "Negativo + BRK: o disco desacelera de −2× até parar, "
                "'subindo' de afinação no caminho."}},
            {"torque", {
                "Força do motor: quão rápido o prato ATINGE a velocidade. "
                "Baixo = 'wow' longo de partida (~1 s); alto = quase "
                "instantâneo.",
                "Constante de tempo de um sistema de 1ª ordem: "
                "motorCoef = 0,00002 + torque²·0,0022.",
                "TORQ no mínimo: o motor mal puxa — o prato só anda se a "
                "mão (SCR) empurrar. Modo 'vinil sem motor'."}},
            {"friction", {
                "Atrito: quão rápido o prato para no BRK (coasting curto "
                "ou longo) e quanto ele 'volta' sozinho depois de um "
                "scratch.", "", ""}},
            {"grab", {
                "Firmeza da mão: quanto a CV SCR joga o prato. SCR "
                "pequeno = pitch-bend (empurrãozinho pra beatmatch); SCR "
                "grande e oscilando = scratch de verdade.",
                "grip = clamp01(|scratch|·5)·grab; a mão puxa a "
                "velocidade pra scratch·4 com acoplamento ·0,3.",
                "A mão age mesmo com o motor parado — LFO → SCR faz o "
                "disco scratchear no compasso sem nenhum trig."}},
            {"start", {
                "Onde a agulha cai (posição no disco) na borda de "
                "subida do TRIG.", "", ""}},
            {"wear", {
                "Desgaste do vinil: estalos/clicks que crescem + leve "
                "instabilidade de rotação + queda mínima de nível.",
                "Determinístico — xorshift semeado; wear=0 zera o termo. "
                "Dois renders com os mesmos parâmetros são "
                "byte-idênticos.", ""}},
            {"loop", {
                "One-shot (o disco 'acaba' e trava na última amostra) ↔ "
                "groove travado (a leitura dá a volta no buffer).", "", ""}},
            {"in:trig", {
                "Põe a agulha: readPos = START·comprimento, rampa de "
                "~5 ms (sem clique) e LIGA o motor. Depois do 1º trig o "
                "motor fica ligado.", "", ""}},
            {"in:in", {"Áudio a gravar (enquanto REC estiver alto).",
                      "", ""}},
            {"in:rec", {
                "Gate: enquanto alto, grava IN no buffer (até ~8 s). Na "
                "descida, congela o comprimento — não dá pra tocar e "
                "gravar ao mesmo tempo.",
                "Sem gravar e sem arquivo carregado pelo painel, o "
                "TURNTABLE fica em silêncio.", ""}},
            {"in:scratch", {
                "A mão, como CV bipolar. Um LFO e uma mão de DJ são "
                "intercambiáveis aqui.",
                "handTgt = scratch·4 (±4× a velocidade); a firmeza vem "
                "de GRAB.",
                "SEQUENCE → SCR: uma frase de scratch rítmica. "
                "ENVELOPE → BRK: um tape-stop na virada."}},
            {"in:brake", {
                "Gate: enquanto alto, o motor solta e o prato para "
                "(coasting governado por FRIC). Solto o gate, o motor "
                "puxa de volta.", "", ""}},
            {"out:out", {
                "O material gravado lido pelo prato, com acoplamento AC "
                "(sem degrau de DC quando o prato para).", "", ""}},
        }},
        {"SWIRL", {
            {"type", {
                "0 CHORUS (2 vozes, engorda) · 1 FLANGER (1 atraso curto "
                "+ realimentação, jato/pente) · 2 ENSEMBLE (3 vozes, Juno/"
                "Solina) · 3 PHASER (cascata de all-pass, notch móvel).",
                "Os três primeiros são atrasos CURTOS modulados; o phaser "
                "troca a linha de atraso por 6 all-pass de 1ª ordem — "
                "timbre mais oco, menos metálico.",
                "Compare FLANGER e PHASER no mesmo RATE/DEPTH: o pente "
                "varre metálico, o notch varre oco."}},
            {"rate", {
                "Velocidade do LFO (triangular) que varre a modulação. "
                "0,02 Hz = quase parado; 8 Hz = vibrato.", "", ""}},
            {"depth", {
                "Profundidade da varredura — quanto o atraso (ou o corte "
                "dos all-pass) se move. 0 = coloração estática.", "", ""}},
            {"feedback", {
                "Realimentação (−1..1). No FLANGER/PHASER cria a "
                "ressonância (positivo = pente/notch agudo, negativo = "
                "invertido). No CHORUS/ENSEMBLE um fio dá vibrato.",
                "Um tanh no laço segura o nível; perto de ±1 auto-oscila "
                "(o modo autônomo, a partir do piso de ruído do AGE).", ""}},
            {"spread", {
                "Largura estéreo: o LFO do canal R defasa de spread·¼ de "
                "ciclo do L; nas vozes múltiplas também espalha o "
                "desafino. 0 = mono.", "", ""}},
            {"tone", {
                "Filtro de 1 polo NO molhado: <0 passa-baixa (o "
                "'aveludado' do BBD), >0 passa-alta (afina, tira o "
                "grave), 0 neutro.", "", ""}},
            {"age", {
                "Caráter BBD (bucket-brigade): companding (comprime antes "
                "da linha, expande depois), um fio de ruído semeado e uma "
                "pontinha de aliasing. 0 = limpo.",
                "Determinístico — dois renders com o mesmo AGE são "
                "byte-idênticos.", ""}},
            {"mix", {"Seco ↔ molhado. 0 = passa-direto (bypass exato).",
                     "", ""}},
            {"in:in", {"Áudio a processar.", "", ""}},
            {"in:rate_mod", {"CV somada a RATE (varredura fora do "
                            "compasso).", "", ""}},
            {"in:mix_mod", {"CV somada a MIX (o efeito entra no ataque/"
                           "cauda, via um ENVELOPE).", "", ""}},
            {"out:l", {"Canal esquerdo (seco + molhado por MIX).", "", ""}},
            {"out:r", {"Canal direito — o LFO defasado por SPREAD faz a "
                      "imagem abrir.", "", ""}},
        }},
        {"SEQUENCE", {
            {"inertia", {"CURSOR: o quanto a velocidade do cursor se guarda de um pulso a outro.", "", ""}},
            {"attract", {"CURSOR: perto do ALVO, positivo freia (o cursor se demora), negativo acelera (passa por cima).", "", ""}},
            {"target", {"CURSOR: o passo que atrai ou repele.", "", ""}},
            {"fatigue", {"Fadiga por passo: o passo que toca se cansa e, cansado demais, cala nessa vez. 0 = o de sempre.", "", ""}},
            {"length", {"Quantos dos 8 passos entram no padrão.", "", ""}},
            {"mode", {
                "Direção de leitura: pra frente / pra trás / ping-pong / "
                "aleatório / browniano.", "", ""}},
            {"rate", {"Relógio interno, usado só se CLK estiver livre.",
                     "", ""}},
            {"gate_len", {
                "Duty do gate de cada passo (clock interno) ou janela do "
                "gate (clock externo).", "", ""}},
            {"glide", {"Portamento entre a altura de um passo e o "
                      "próximo.", "", ""}},
            {"range", {"Quantas oitavas os valores P1-8 cobrem.", "", ""}},
            {"p1", {"Altura do passo 1 (−1..1, escalado por RANGE).", "", ""}},
            {"p2", {"Altura do passo 2.", "", ""}},
            {"p3", {"Altura do passo 3.", "", ""}},
            {"p4", {"Altura do passo 4.", "", ""}},
            {"p5", {"Altura do passo 5.", "", ""}},
            {"p6", {"Altura do passo 6.", "", ""}},
            {"p7", {"Altura do passo 7.", "", ""}},
            {"p8", {"Altura do passo 8.", "", ""}},
            {"g1", {
                "Liga/desliga o gate do passo 1 — desligado, o passo toca "
                "a altura mas fica mudo.", "", ""}},
            {"g2", {"Liga/desliga o gate do passo 2.", "", ""}},
            {"g3", {"Liga/desliga o gate do passo 3.", "", ""}},
            {"g4", {"Liga/desliga o gate do passo 4.", "", ""}},
            {"g5", {"Liga/desliga o gate do passo 5.", "", ""}},
            {"g6", {"Liga/desliga o gate do passo 6.", "", ""}},
            {"g7", {"Liga/desliga o gate do passo 7.", "", ""}},
            {"g8", {"Liga/desliga o gate do passo 8.", "", ""}},
            {"in:clock", {
                "Avança um passo na borda de subida — presente, "
                "substitui RATE.", "", ""}},
            {"in:reset", {
                "Volta pro passo 0 e reinicia a direção (ping-pong/etc).",
                "", ""}},
            {"out:pitch", {"Altura do passo atual, com GLIDE aplicado.",
                          "", ""}},
            {"out:gate", {"Gate do passo atual (se o G_N dele estiver "
                         "ligado).", "", ""}},
            {"out:eos", {
                "Pulso curto toda vez que a sequência volta pro passo 0 "
                "(fim de ciclo).", "", ""}},
        }},
        {"STRING", {
            {"freq", {"Frequência da corda — o comprimento do laço de "
                     "atraso.", "", ""}},
            {"decay", {"Sustain — quanto tempo a corda continua soando.",
                     "", ""}},
            {"damping", {
                "Brilho — alto deixa a corda mais escura, apagando "
                "harmônicos mais rápido.", "", ""}},
            {"position", {
                "Onde a corda é pinçada — um filtro pente na excitação, "
                "cujo nó em POS não é excitado.", "",
                "Varra POS: em certos pontos alguns harmônicos somem — é "
                "a física real de pinçar uma corda em lugares diferentes."}},
            {"exciter", {"Quanto ruído entra no golpe (PLK).", "", ""}},
            {"drive", {"Um amplificador depois da corda: levanta o corpo, achata o golpe e alonga a nota. O volume sobe junto.",
                     "", ""}},
            {"mix", {"Seco ↔ ressonância da corda.", "", ""}},
            {"in:in", {
                "Entrada contínua — excita a corda como um arco, em vez "
                "de golpe único.",
                "O tanh no laço garante estabilidade — o arco leva a um "
                "ciclo-limite, não à divergência (mesmo princípio do "
                "FILTER auto-oscilante).", ""}},
            {"in:pluck", {
                "Trigger — pinça a corda (rajada de ruído filtrada pela "
                "posição).", "", ""}},
            {"in:freq_mod", {"CV 1 V/oct que multiplica FREQ.", "", ""}},
            {"in:damp_mod", {"CV que soma a DAMP.", "", ""}},
            {"out:out", {"Seco + ressonância da corda, misturados por "
                       "MIX.", "", ""}},
        }},
        {"SWITCH", {
            {"ghost", {"O scanner fantasma: mistura no OA o que estava no endereço de antes.", "", ""}},
            {"ghost_lag", {"Quantos passos atrás o fantasma lê (1–3).", "", ""}},
            {"out:ghost_out", {"A entrada do endereço de ATRAS passos antes: o rastro do scanner.", "", ""}},
            {"steps", {"Quantas posições a chave usa (2-4).", "", ""}},
            {"mode", {
                "Ordem de avanço: pra frente / ping-pong / aleatório (sem "
                "repetir a mesma duas vezes) / só por ADR (ignora CLK).",
                "", ""}},
            {"dir", {
                "DEMUX ligado: 1 entrada (A) distribuída pra N saídas "
                "conforme o passo. Desligado (MUX): N entradas pra 1 "
                "saída.", "", ""}},
            {"glide", {"Crossfade no ponto de troca — só no modo MUX.",
                     "", ""}},
            {"slew", {
                "Suaviza sempre o degrau da troca (~1 ms a mais), "
                "anti-clique em qualquer modo.", "", ""}},
            {"in:a", {"Entrada A (MUX) ou a única entrada distribuída "
                     "(DEMUX).", "", ""}},
            {"in:b", {"Entrada B (só MUX).", "", ""}},
            {"in:c", {"Entrada C (só MUX).", "", ""}},
            {"in:d", {"Entrada D (só MUX).", "", ""}},
            {"in:clock", {
                "Avança um passo na borda de subida (ignorado se ADR "
                "estiver conectada).", "", ""}},
            {"in:reset", {"Volta pro passo 0.", "", ""}},
            {"in:addr", {
                "CV que escolhe o passo diretamente (0..1 mapeado pros "
                "STEPS) — presente, manda, ignora CLK/MODE.", "", ""}},
            {"out:out", {
                "Saída MUX (A/B/C/D selecionada) — ou, em DEMUX, a fatia "
                "do passo 0.", "", ""}},
            {"out:step", {"Posição atual normalizada (0..1).", "", ""}},
            {"out:out_b", {
                "Em DEMUX, a fatia do passo 1 (senão, sempre 0).", "", ""}},
            {"out:out_c", {"Em DEMUX, a fatia do passo 2.", "", ""}},
            {"out:out_d", {"Em DEMUX, a fatia do passo 3.", "", ""}},
        }},
        {"TRIGSEQ", {
            {"length", {"Quantos dos 16 passos entram no ciclo.", "", ""}},
            {"rate", {"Relógio interno, usado só se CLK estiver livre.",
                     "", ""}},
            {"map", {
                "Morfa entre 4 caracteres rítmicos: reto (rock/house) / "
                "quebrado (breakbeat) / suingado (hip-hop) / esparso "
                "(minimal/dub).", "",
                "Varra MAP devagar com CLK correndo: o groove muda de "
                "personalidade em tempo real, sem trocar de padrão \"na "
                "marra\"."}},
            {"density1", {
                "Limiar de disparo da linha 1 (bumbo) — mais alto, mais "
                "passos disparam.", "", ""}},
            {"density2", {"Limiar da linha 2 (caixa).", "", ""}},
            {"density3", {"Limiar da linha 3 (chimbal).", "", ""}},
            {"density4", {"Limiar da linha 4 (perc).", "", ""}},
            {"swing", {"Atrasa os passos ímpares.", "", ""}},
            {"chaos", {
                "Probabilidade de notas-fantasma aparecerem ou disparos "
                "previstos falharem — humaniza, não é flip cru.", "", ""}},
            {"ratchet", {
                "Probabilidade de um disparo virar uma rajada de "
                "repetições rápidas.", "", ""}},
            {"fill_amt", {
                "Quanto FILL empurra as densidades pra cima, "
                "temporariamente.", "", ""}},
            {"drift", {
                "Passeio lento e limitado no MAP e nas densidades — o "
                "groove evolui sozinho aos poucos.", "", ""}},
            {"in:clock", {
                "Avança um passo na borda de subida — presente, "
                "substitui RATE.", "", ""}},
            {"in:reset", {"Volta pro passo 0.", "", ""}},
            {"in:fill", {
                "Gate — nível alto empurra as densidades pra cima "
                "(FILL_AMT), pra uma virada.", "", ""}},
            {"in:map_cv", {"CV que soma a MAP.", "", ""}},
            {"out:t1", {"Gate da linha 1 (bumbo).", "", ""}},
            {"out:t2", {"Gate da linha 2 (caixa).", "", ""}},
            {"out:t3", {"Gate da linha 3 (chimbal).", "", ""}},
            {"out:t4", {"Gate da linha 4 (perc).", "", ""}},
            {"out:accent", {
                "Dispara quando 2 ou mais linhas coincidem no mesmo "
                "passo.", "", ""}},
            {"out:any", {"OR das 4 linhas — dispara se qualquer uma "
                       "tocar.", "", ""}},
        }},
        {"TURING", {
            {"rate", {"Relógio interno, usado só se CLK estiver livre.",
                     "", ""}},
            {"length", {
                "Nº de estágios do registrador de deslocamento — o "
                "tamanho do laço que pode ficar travado.", "", ""}},
            {"lock", {
                "Probabilidade do laço se PRESERVAR em vez de mudar a "
                "cada passo — 0 acaso puro, 1 laço travado (repete pra "
                "sempre).", "", ""}},
            {"mutate", {
                "Quando o laço muda, o quanto: perto de 0 é mutação "
                "pequena (ruído sobre o valor antigo), 1 é sorteio "
                "totalmente novo.", "", ""}},
            {"range", {"Alcance da saída CV, em torno do OFST.", "", ""}},
            {"steps", {"Quantiza CV em STEPS degraus — 1 é contínuo.",
                     "", ""}},
            {"offset", {"Centro da saída CV.", "", ""}},
            {"in:clock", {
                "Avança um passo do registrador na borda de subida — "
                "presente, substitui RATE.", "", ""}},
            {"in:lock_mod", {"CV que soma a LOCK.", "", ""}},
            {"out:cv", {
                "A frente do registrador, bipolar, escalada por "
                "RANGE/OFST e quantizada por STEPS.", "", ""}},
            {"out:cv2", {
                "Soma ponderada de 4 estágios do registrador — uma "
                "segunda CV correlacionada com CV, mas diferente "
                "(\"expansor Volts\" do Turing Machine original).", "", ""}},
            {"out:pulse", {
                "O estágio da frente como bit (0 ou 1) — um gate derivado "
                "do mesmo acaso/memória (\"expansor Pulses\").", "", ""}},
        }},
    };
    return table;
}
}  // namespace detail

// nullptr se não há conteúdo pra esse `moduleType`/`bind` — chamador
// trata como "sem nota ainda" (silencioso, não é erro).
namespace detail {

// ---- verbetes de WIDGET traduzidos, por família -----------------------
//
// Preenchidos por LOTES, uma família de módulos por vez, começada em
// 27 set. 2026. Traduzir 803 verbetes de uma vez seria uma mudança
// impossível de revisar e fácil de abandonar pela metade; por família,
// cada lote é verificável e o medidor de cobertura
// (`tool_learn_coverage`) mostra o que falta.
//
// REGRA DO LOTE: quando um verbete é traduzido, TODOS os seus campos
// preenchidos no português são traduzidos juntos. A queda é por VERBETE,
// não por campo — traduzir só o `quick` e deixar o `understand` cair no
// português daria uma caixa com duas línguas dentro, que é pior que uma
// caixa numa língua só.
inline LearnTable& learnTableEnMutable() { static LearnTable t; return t; }
inline LearnTable& learnTableFrMutable() { static LearnTable t; return t; }
inline LearnTable& learnTableEsMutable() { static LearnTable t; return t; }

// Registro dos lotes. Cada família chama isto uma vez, na primeira
// consulta — `std::call_once` seria exagero aqui porque as tabelas são
// preenchidas por funções `inline` chamadas de um inicializador estático
// local, que o C++ já garante rodar uma vez só.
void registrarLotesTraduzidos();

inline const LearnTable& learnTableEn() {
    static const bool feito = (registrarLotesTraduzidos(), true);
    (void)feito;
    return learnTableEnMutable();
}
inline const LearnTable& learnTableFr() {
    static const bool feito = (registrarLotesTraduzidos(), true);
    (void)feito;
    return learnTableFrMutable();
}
inline const LearnTable& learnTableEs() {
    static const bool feito = (registrarLotesTraduzidos(), true);
    (void)feito;
    return learnTableEsMutable();
}

}  // namespace detail

// Verbete de WIDGET no idioma pedido, caindo no português quando faltar.
//
// A tradução dos 803 verbetes de widget é feita por LOTES (uma família de
// módulos por vez), então a queda não é temporária por acidente: é o
// estado normal enquanto o trabalho avança, e tem de mostrar o texto
// CERTO em português em vez de uma caixa vazia.
inline const LearnEntry* lookupLearn(const std::string& moduleType,
                                     const std::string& bind,
                                     const Lang lang = Lang::pt) {
    if (const auto* entry = detail::lookupReactiveLearn(moduleType, bind, lang))
        return entry;
    if (lang != Lang::pt) {
        const auto& t = (lang == Lang::en) ? detail::learnTableEn()
                      : (lang == Lang::fr) ? detail::learnTableFr()
                                           : detail::learnTableEs();
        const auto m = t.find(moduleType);
        if (m != t.end()) {
            const auto b = m->second.find(bind);
            if (b != m->second.end() && !b->second.quick.empty())
                return &b->second;
        }
    }
    const auto& table = detail::learnTable();
    const auto mi = table.find(moduleType);
    if (mi == table.end()) return nullptr;
    const auto pi = mi->second.find(bind);
    if (pi == mi->second.end()) return nullptr;
    return &pi->second;
}

namespace detail {

// Definição de cada MÓDULO — o LEARN mostra isto quando o mouse está
// sobre o corpo/título de um módulo do rack (não sobre um knob).
// `quick` = o que é; `understand` = o lugar dele / como difere dos
// vizinhos; `explore` = uma cadeia pra experimentar.
inline const std::unordered_map<std::string, LearnEntry>& moduleLearnTable() {
    static const std::unordered_map<std::string, LearnEntry> table = {
        {"OSC", {
            "Oscilador subtrativo — a voz de partida. Dente/quadrada/"
            "triângulo/seno com PW e drift orgânico; toca em 1 V/oct.",
            "É a fonte 'clássica'; o WAVETABLE varre tabelas, o ADDITIVE "
            "soma parciais, o OPERATOR faz FM.",
            "OSC → FILTER → VCA com um ENVELOPE no gate: a cadeia mínima "
            "de um sintetizador."}},
        {"WAVETABLE", {
            "Oscilador de tabela — um POS varre um banco de formas de "
            "onda, de suave a espectral, com anti-aliasing.", "",
            "LFO lento → POS: o timbre 'respira' entre as ondas."}},
        {"ADDITIVE", {
            "Oscilador aditivo — soma até 64 parciais; TILT/ODD-EVEN/"
            "STRETCH esculpem o espectro direto.",
            "Constrói o timbre somando senos, o oposto do FILTER (que "
            "tira de um som rico).", ""}},
        {"OPERATOR", {
            "FM de 4 operadores, 8 algoritmos, feedback estilo DX7 — "
            "metais, sinos, baixos que o subtrativo não faz.", "",
            "RATIO inteiro = harmônico; quebrado = inarmônico (sino)."}},
        {"SPECTRA", {
            "Resíntese espectral — OUVE um som, acha os parciais mais "
            "fortes e re-oscila como um banco de senóides que o segue. A "
            "ponte análise → síntese (Panharmonium / phase vocoder).",
            "O ADDITIVE constrói o espectro do zero; o MEMORY grão no "
            "tempo; aqui o material é o espectro de curto prazo da "
            "entrada. FREEZE = pad infinito de qualquer som. Sem IN, um "
            "ruído semeado alimenta a análise → drone que evolui sozinho.",
            "DRUM → IN, VOICE baixo, STRETCH = uma sombra sineira do "
            "ritmo; FRZ ← gate = espectro congelado alternando com o "
            "vivo."}},
        {"PULSAR", {
            "Síntese pulsar (Curtis Roads) — trem de pulsarets (grão + "
            "silêncio) com DUAS frequências independentes: FREQ = a "
            "altura, FORMANT = o timbre. Entre a granular e a de formante.",
            "O OPERATOR/ADDITIVE fixam o espectro na altura; aqui FORMANT "
            "desliza o envelope espectral SEM desafinar. MASK/JITTER "
            "rareiam e desalinham o trem (padrões burlescos, semeados).",
            "LFO → FQM: 'wah' sem filtro. MASK ~0,7 + JITTER ~0,4 = uma "
            "nuvem rítmica irregular sobre a mesma nota."}},
        {"PLL", {
            "Phase-locked loop — trava a fase num sinal de entrada e "
            "gera divisões/multiplicações dele; solto, auto-oscila.",
            "É oscilador E extrator de clock — segue o que ouve dentro "
            "de uma janela de captura.", ""}},
        {"CHORD", {
            "Voz de acorde — 3–4 osciladores afinados por um intervalo/"
            "inversão; uma nota entra, um acorde sai.", "", ""}},
        {"NOISE", {
            "Ruído e acaso contínuo — branco/rosa/brown/azul/violeta/bit "
            "+ S&H + tensão que passeia, 8 saídas ao mesmo tempo.",
            "O DECISION decide eventos; o NOISE dá o piso e as CVs "
            "aleatórias. POIS troca o clock interno por Poisson livre.",
            ""}},
        {"MATTER", {
            "Voz de modelagem física — matéria excitada (sopro/atrito/"
            "impacto) ressoando; rigidez/tensão/desgaste como knobs.",
            "", ""}},
        {"STRING", {
            "Corda Karplus-Strong estendida — pluck/bow/hammer numa "
            "linha de atraso com amortecimento e material.", "", ""}},
        {"DRUM", {
            "Voz de percussão — corpo com pitch-sweep + estalo de ataque; "
            "um mapa 808 ↔ 909 ↔ acústico e ROLL.", "", ""}},
        {"SIGNAL-IN", {
            "Entrada do mundo — áudio ao vivo (ALSA) + MIDI num adaptador "
            "só; voz monofônica last-note com saídas pitch/gate/vel/cc, e o "
            "MIDI clock (CLK/RUN/RST) para seguir uma DAW.",
            "É a contraparte de ENTRADA do NOTE-OUT. Sem nada ligado, "
            "silêncio determinístico.", ""}},
        {"FILTER", {
            "Filtro multimodo ressonante — LP/BP/HP, com a ressonância "
            "chegando à auto-oscilação (vira senoide).",
            "Tira energia de um som rico (subtrativo); o WASP distorce "
            "no caminho, o LPG fecha com vactrol.",
            "ENVELOPE → cutoff_mod: o 'wah' clássico. RES perto do talo "
            "+ cutoff baixo = uma voz de seno afinável."}},
        {"FORMANT", {
            "Banco de 5 passa-faixas paralelos — as ressonâncias de "
            "vogais; VOWEL faz o morph A→E→I→O→U. VOCODER>0 + jack MOD = "
            "vocoder de 5 bandas (as bandas seguem a envoltória do "
            "modulador em vez da tabela de vogal).",
            "Fonte-filtro de Fant; no modo vocoder, o canal de Dudley "
            "(1938).",
            "Num ruído/pulso: fala sintética. Num acorde: coro. Voz no "
            "MOD + serra no IN + VOCODER=1: o sinte 'fala'. Pra fala "
            "inteligível de banda larga, o VOCODER dedicado."}},
        {"VOCODER", {
            "Vocoder de N bandas (4–20) — a energia do MODULADOR por "
            "banda controla o ganho da mesma banda na PORTADORA: a "
            "portadora 'fala' o modulador. Homer Dudley, 1938.",
            "O FORMANT tem um mode vocoder de 5 bandas (vocálico); este "
            "é o dedicado, banda larga (fala inteligível). SIBIL passa "
            "as fricativas; FREEZE = pad falado infinito; SHIFT = "
            "formant shift.",
            "Voz no MOD + serra/pad no CAR + BANDS=16 = o clássico. Sem "
            "CAR, a serra interna afina por PIT."}},
        {"RESONATOR", {
            "Banco de ≤ 24 modos AFINADOS a uma série, excitado por sinal "
            "EXTERNO (você bate com o que quiser). Rings/Elements no modo "
            "ressoador.",
            "O MATTER é voz fechada (exciter próprio); aqui você traz a "
            "excitação. As 3 saídas LOW/MID/HIGH se CRUZAM quando você "
            "varre TILT — a relação entre elas é o processo (Three Sisters).",
            "DRUM → IN (uma marimba tocada pelo bumbo); TRIGSEQ → STRK; "
            "RESONATOR.low e .high em destinos diferentes."}},
        {"WASP", {
            "Filtro-distorção — o caráter sujo/gritado do EDP Wasp; a "
            "não-linearidade fica NO caminho do filtro.", "", ""}},
        {"LPG", {
            "Low-pass gate — filtro + VCA num controle só, com a "
            "assimetria de vactrol (ataque rápido, cauda lenta). O 'bongô' "
            "Buchla.", "",
            "Ping com um trigger curto: o LPG dá o corpo e o decaimento "
            "de uma vez."}},
        {"VCA", {
            "Amplificador controlado por tensão — o volume/nível como CV; "
            "resposta linear ou exponencial.", "", ""}},
        {"ARP", {
            "Arpejador — percorre as notas de um acorde no clock: os 10 formatos do CHORD, inversão, até 4 oitavas, 8 caminhos (sobe, desce, ida e volta, aleatório, embaralhado, divergir, convergir).",
            "Relógio interno quando o CLK está livre: soa ao carregar. Desvios Rasgo: divergir/convergir, SKIP semeado (pausas) e ROOT que aceita a tônica do HARMONY.",
            "ARP → PITCH de um OSC + GATE → ENVELOPE → VCA; HARMONY.root → ROOT: uma progressão arpejada que anda sozinha."}},
        {"CELL", {
            "Autômato celular como sequenciador — uma linha de células vivas/mortas nasce de novo a cada pulso por uma regra (0–255); a cabeça lê gates e notas.",
            "Regras elementares de Wolfram (1983), linha circular. Desvios Rasgo: MUT (mutação semeada), a linha que morre renasce sozinha (EOS), RULE por CV. Relógio interno: soa ao carregar.",
            "CELL → PITCH de um OSC + GATE → ENVELOPE; DENS → CUT de um FILTER: o filtro abre quando a linha se enche."}},
        {"MARKOV", {
            "Cadeia de Markov que aprende e improvisa — conta as transições entre as notas que ouve (12 classes de altura) e toca sorteando a próxima pelas transições da atual.",
            "Primeira ordem, a ideia da Illiac Suite (Hiller e Isaacson, 1957) e de Xenakis. Desvios Rasgo: TEMP (do repetir ao inventar), SURP (quão rara foi a nota) e MEM (esquecer). Sem nada ligado, caminha por uma pentatônica: soa ao carregar.",
            "PHRASE (ou SIGNAL-IN → SCOPE) → LRN.P/LRN.G; MARKOV → um segundo OSC: uma voz que improvisa com o vocabulário da primeira."}},
        {"COHERENCE", {
            "A ordem que se rompe — escuta uma linha de alturas, mede quanto ela está previsível (entropia de Shannon das últimas notas) e, quando fica ordenada demais por tempo demais, rompe: um pulso em COLAPSO.",
            "Inverte a ideia de que a ruptura vem do caos: a ordem extrema também rompe. Shannon (1948), a expectativa de Huron; conceito do Rasgo Synth Studio. A ruptura deixa cicatriz: a janela esquece a metade mais antiga e a pressão descansa.",
            "QUANTIZER.PTCH/GATE → COHERENCE; COL → RST do SEQUENCE (a linha que se repete demais se refaz); PRES → CUTOFF de um FILTER: a tensão se ouve crescer."}},
        {"LADDER", {
            "O filtro do grave — uma escada de quatro polos (Moog) com a ressonância como realimentação; DIODO acopla os degraus até a escada de diodos (ácida). Saturação dentro do laço, a 2×.",
            "Discretização sem atraso no laço (Zavalishin). Desvios RASGO: o pico fica afinado no CUT em qualquer DIODO, RESO 1 é o limiar de cada escada, e COMP devolve o grave exatamente.",
            "OSC (SAW) → LADDER → VCA; ENVELOPE → FC; RESO 0,7, COMP 1: o baixo subtrativo que encorpa sem sumir. Com RESO 1 e uma nota no FC, a escada canta sozinha."}},
        {"ACCENT", {
            "O campo de acento — várias causas (métrica, salto, ápice, acento de fora, agógico, síncope) somadas numa ênfase só, entregue em várias saídas ao mesmo tempo: volume, brilho, articulação e o empilhamento da 303.",
            "O acento como gesto, não como volume (Lerdahl & Jackendoff; Drake & Palmer). Herança e rotação do Antitotem; um campo para vários destinos, do Aquorbium; a supressão evita que tudo seja acento.",
            "SEQUENCE → QUANTIZER → OSC → LADDER → VCA; GATE e PTCH → ACCENT; VCA → CV do VCA, SWP → FC do LADDER, DEC → TIME do ENVELOPE: a linha ganha fraseado e o baixo ácido ganha o acento que sobe."}},
        {"BLEFE", {
            "O jogo do sinal — cada gatilho vira um sinal que soa sempre igual, verdade ou blefe; a verdade se confirma depois de uma janela, o blefe não. A confiança anda, e a traição (depois de construída) faz a resposta se recusar.",
            "Conceito do BluffSignal do Rasgo Synth Studio: blefe é informação incompleta + expectativa + risco — um número aleatório não tem intenção, o blefe tem intenção percebida. RST é o perdão.",
            "CLOCK → BLEFE (IN); SIG → GATE de um ENVELOPE (o sinal); CONF → um segundo som (a confirmação); RESP → GATE do ENVELOPE de outra voz: ela responde enquanto confia e se cala depois da traição."}},
        {"APOCRIFO", {
            "O patch cita o próprio passado — guarda até 60 s do que passa e, por gatilho ou chance, devolve um trecho de longe: corroído e ao contrário, num corte de montagem limpo, ou um parêntese que gagueja o agora.",
            "Conceitos do Rasgo Synth Studio (ApocryphalTear, MontageEditCut, ParenthesisGlitch): o rasgo do tempo — a peça se interrompe com uma memória de si.",
            "MIXER (L+R) → APOCRIFO → MASTER; PROB 0,3, MODO CORROÍDA: de vez em quando, a peça de 30 s atrás rasga o presente."}},
        {"TAP", {
            "O andamento batido por quem toca — três ou mais batidas definem o andamento (a mediana), e o relógio segue sozinho; a primeira batida é o “um”.",
            "Conceito do tap tempo do Maravi: o andamento definido pelo próprio músico; contagem irregular é recusada, em vez de inventar um andamento.",
            "SIGNAL-IN → SCOPE (ONS) → TAP; CLK → EXT do CLOCK; UM → RST do SEQUENCE: o patch entra no seu pulso e no seu “um”."}},
        {"FRONTEIRA", {
            "Onde a ideia de quem toca começa — mede salto, intervalo entre ataques e pausa nota a nota e marca o começo de cada célula melódica; o silêncio fecha a frase.",
            "LBDM de Cambouropoulos (2001), das regras de agrupamento de Lerdahl & Jackendoff; conceito do Maravi. Uma nota de atraso, dita.",
            "SIGNAL-IN → SCOPE: PIT → PTCH, ONS → GATE; FRONT → FRASE do MIXER (modo GESTO): cada ideia nova muda o palco."}},
        {"VERSUS", {
            "O limiar como acontecimento — mistura dois sinais com o zero no centro (somar, opor, anular) e transforma a relação entre eles num gate com histerese.",
            "Princípios do mixer polarizador (phono) e do mixer-comparador (R. Brewster), lidos no acervo do Antitotem: o comparador converte uma relação contínua em evento.",
            "Dois FUNCTION lentos em A e B; COMP → GATE de um ENVELOPE; CRUZ → DRUM: dois LFOs que se cruzam viram ritmo."}},
        {"EPICYCLE", {
            "Círculos dentro de círculos — uma série de Fourier desenhada: com poucos círculos e devagar, gesto e ritmo (X, Y, raio, ângulo); com muitos e no áudio, timbre.",
            "Do Batruc (epiciclos de Fourier). Fibonacci nos raios ou nas velocidades são escolhas diferentes, nomeadas — o crivo do Batruc.",
            "EPICYCLE (X) → FC de um FILTER, (Y) → PAN de um canal do MIXER, (GT) → um ENVELOPE: o desenho move timbre, lugar e ritmo."}},
        {"POLYGON", {
            "Polígonos inscritos num ciclo — até 4 camadas de N vértices, giradas por fase: o polímetro como figura, com coincidências e o realinhamento.",
            "A geometria rítmica do Batruc como módulo: três contra dois, cinco contra quatro — e o gate de quando caem juntos.",
            "POLYGON N1 3, N2 2: G1 → DRUM, G2 → outro DRUM, COINC → o acento; EOS → RST de um SEQUENCE."}},
        {"VIA", {
            "O cabo com matéria — sete portas (resistor, diodo, capacitor, pulso, transistor, refluxo, alto-falante) para qualquer cabo; as abertas fazem a média.",
            "As PORTAS do Antitotem (código do autor), levadas a qualquer cabo do patch — o próximo passo que o próprio autor deixou escrito.",
            "LFO → VIA (CAP + REFLUXO) → FC de um FILTER: a modulação ganha memória e volta alterada."}},
        {"RELATE", {
            "Os atos entre duas vozes — sombra, hoqueto, contágio, atrito e anel: as vozes saem transformadas pela relação entre elas.",
            "Conceitos do Asterismus e do Antitotem: tocar junto não é tocar em uníssono. ENC diz quanto as duas se encontram.",
            "Duas vozes → RELATE (HOQUETO) → MIXER: uma cede quando a outra soa."}},
        {"CUTUP", {
            "O recorte do Navalha no som ao vivo — STUT, BURST, MICRO e GAP sobre os últimos tempos do relógio, com bordas que não estalam.",
            "Os números do FragmentGesture do Navalha 2 (Glerm Soares / Lúcio Araújo): 4 repetições entre 14 e 160 ms, 8 fatias por saco embaralhado entre 18 e 72 ms.",
            "MIXER → CUT-UP → MASTER; CLOCK → CLK; PROB 0,2: de vez em quando o som gagueja ou se embaralha no tempo."}},
        {"BUDGET", {
            "O orçamento de eventos — quatro vozes dividem um teto de eventos por ciclo: competem (quem chega primeiro leva) ou cooperam (quem falou muito cede).",
            "A ecologia do Aquorbium vista pelo lado do tempo.",
            "Os gates de três vozes → BUDGET (TETO 6, COOPERA) → os ENVELOPE delas: a textura nunca passa de 6 notas por ciclo."}},
        {"INTERPRET", {
            "O intérprete — recebe as notas de qualquer sequenciador e devolve a nota TOCADA: glide, overshoot, vibrato progressivo, articulação pelo contexto, fôlego e brilho; com três eixos de caráter.",
            "Do MelodicInterpreter do Antitotem (código do autor) — lá o intérprete gera as notas; aqui ele interpreta as que chegam.",
            "SEQUENCE → QUANTIZER → INTERPRET (PTCH, GATE); PTCH → OSC; AMP → VCA; BRT → FC de um FILTER: a linha passa a ser tocada."}},
        {"SUPPLY", {
            "A alimentação variável, com cabos — a ENERGIA do patch: a carga (o som) faz o trilho ceder, e com o trilho baixo as vozes se desencontram.",
            "A ENERGIA do Antitotem: uma interpretação musical segura, não um modelo elétrico. Só age onde há cabo (decisão do autor: módulo com cabos, não barramento).",
            "MIXER (L+R) → SUPPLY (CARGA); TRILHO → CV de um VCA; D1 → 1V/O de um OSC, D2 → de outro: quando o patch soa forte, cede e desafina."}},
        {"PRESSURE", {
            "Gás numa caixa — partículas em linha reta que batem nas paredes: cada choque no pistão é um gate, e a pressão vira CV; comprimir aquece.",
            "Ideia do autor (\"pressão / gás\"); teoria cinética de Maxwell e Boltzmann. Conceito lido no Sapphire Nucleus (GPL), nenhum código copiado. ATTR faz o gás real condensar; HEAT dá um estalo de calor.",
            "PRESSURE N 6: HIT → DRUM (um ritmo de choques); PRES → FC de um FILTER; um LFO lento em VOL: o pistão comprime e o ritmo acelera."}},
        {"ELASTIC", {
            "Massas e molas — uma corrente elástica que o som faz vibrar: modos não harmônicos, cada vez mais apertados no agudo; STRCH endurece a mola e o som entorta.",
            "Ideia do autor (\"elásticos\"); uma corda discreta, ω_n = 2ω₀·sen(nπ/2(N+1)). Conceito lido no Sapphire Elastika (GPL), nenhum código copiado. PLUK dedilha a corrente: o módulo soa sozinho.",
            "NOISE curto → ELASTIC TUNE 120, DAMP 0,2: um gongo de borracha; CLOCK → PLUK: um baixo de elástico; STRCH alto com DRUM na entrada."}},
        {"REFRACT", {
            "Um raio de luz atravessando quatro camadas — a lei de Snell: o ângulo em cada camada sai como CV, e a reflexão total (o brilho do diamante, a fibra óptica) dá um pulso.",
            "Ideia óptica aprovada pelo autor; Ibn Sahl (984), Snell (1621), Descartes (1637). Território próprio do Rasgo: o Cardinal não tem óptica. SHIM é a miragem: o tremor liga e desliga a reflexão total.",
            "REFRACT N1 1,5, RANGE 75: TIR → DRUM (um pulso a cada passagem pelo ângulo crítico); A2 → FC de um FILTER; SHIM 0,6 para um ritmo de miragem."}},
        {"INTERFERENCE", {
            "Franjas de interferência — a experiência de Young: fontes coerentes se somam e se cancelam; cada franja clara e cada escura dá um pulso, e a terceira fonte cria o moiré.",
            "Ideia óptica aprovada pelo autor; Thomas Young (1801). Território próprio do Rasgo: o Cardinal não tem óptica. COHER é a coerência parcial: o laser vira lâmpada e as franjas se apagam em névoa.",
            "INTERFERENCE SPEED 4, THIRD 0,8: FRNG → DRUM (ritmo que se agrupa e some); MOIRE → nível de um VCA; SPEED 220 e INT no MIXER: um timbre de franjas."}},
        {"LENS", {
            "Foco e desfoque — uma lente de câmera para o som: a faixa em foco fica nítida, as outras se borram no tempo; DEPTH é a profundidade de campo.",
            "Ideia óptica aprovada pelo autor. Oito faixas e difusores de Schroeder; com BLUR 0 a lente é transparente, amostra a amostra. Território próprio do Rasgo. O desfoque abre o estéreo, como o bokeh.",
            "DRUM → LENS FOCUS 2000, DEPTH 1,5: só o estalo fica nítido, o corpo borra; um LFO lento em FOC: a lente procura o foco."}},
        {"TAPE", {
            "A fita magnética — saturação, a cabeça que escurece o agudo e engorda o grave, wow, flutter e chiado; WEAR gasta e amassa a fita.",
            "Tape music (Schaeffer, Henry, Bebe e Louis Barron, Daphne Oram). Saturação do Rasgo Synth Studio (`TapeSaturator`, mesmo autor); conceito também no ChowTape (GPL), nenhum código copiado. DROP avisa cada falha.",
            "MIXER → TAPE DRIVE 0,6, SPEED 0 → MASTER: o patch inteiro em fita lenta; WEAR 0,5 e DROP → SH: a falha vira acontecimento."}},
        {"PREDATOR", {
            "Predador e presa — as equações de Lotka e Volterra: duas populações em órbita fechada viram CV; capturas e fugas viram pulsos; o cânone da presa se aperta até o stretto.",
            "Do Aquorbium (`PopulationCycles`, mesmo autor, copiado e adaptado: em logaritmos, Euler simplético) e do diretor ecológico de lá. CTCH também entra: o patch caça. WILD é o ambiente que empurra.",
            "PREDATOR CYCLE 40: PREY → FC de um FILTER, PRED → nível de um VCA; CTCH → DRUM; CANON → PTCH de uma segunda voz (o cânone que fecha)."}},
        {"SWARM", {
            "O cardume — seis relógios que se ouvem (Kuramoto): COHES vai das vozes soltas (heterofonia) ao cardume coeso (homorritmia); SYNC diz o quanto estão juntos.",
            "Do coro de fases do Aquorbium (`ChorusPhase`, mesmo autor) e do cardume coeso/disperso de Blackwell e Bentley (2002). SCAR é o susto que espalha; LEAD é um líder externo.",
            "SWARM COHES 0,5: G1–G4 → quatro DRUM (o cardume se forma e se desfaz); SYNC → nível de um VCA; um gatilho raro em SCAR."}},
        {"ECLIPSE", {
            "Dois ciclos que só às vezes se alinham — o mês sinódico e o dracônico da Lua: eclipses só quando a lua nova ou cheia cai perto de um nó; a sequência volta depois de 223 meses (o Saros).",
            "O céu do Asterismus (os meses reais e o limite de 0,051 que ele validou: 45–46 eclipses por Saros, 98 % voltam). SYN e DRAC trocam os meses: outros céus, outros polirritmos.",
            "ECLIPSE SPEED 30: NEW → DRUM (o pulso do mês), SUN e MOON → dois acontecimentos raros (um acorde, um silêncio); ALIGN → nível de uma voz que anuncia a temporada."}},
        {"SEASON", {
            "Dia, noite e estação — a altura do Sol pela astronomia real (declinação, latitude): o dia, o nascer, o pôr, o modo e o andamento de cada estação; forma longa para o patch.",
            "Do Aquorbium (dia, noite e estação escolhem o modo e o andamento), com a fórmula da altura do Sol. HEMI inverte as estações para o sul.",
            "SEASON DAY 60, YEAR 16: SCL → SCL do QUANTIZER (o modo muda com a estação); TEMPO → BPM de um CLOCK (com cabo); DAWN → um gatilho que acorda uma voz."}},
        {"GENDYN", {
            "A síntese estocástica dinâmica de Xenakis — a onda é um polígono cujos pontos andam ao acaso, refletidos nas barreiras: um som que nunca se repete e nunca foge.",
            "Iannis Xenakis (Formalized Music; GENDY3, 1991). Copiado e adaptado do Rasgo Synth Studio (`GendynOscillator`, mesmo autor). FREQ e BAND prendem a altura; FRZ congela a onda.",
            "GENDYN FREQ 110, BAND 0,1, DIST 2 → FILTER → VCA: um baixo que respira; BAND 1 e AMP 1: a massa de ruído de Xenakis; um gate em FRZ congela o instante."}},
        {"RUNGLER", {
            "O coração do Benjolin — dois osciladores e um registrador de 8 bits que se alimentam: os três últimos bits viram 8 degraus que modulam os dois osciladores; entre o padrão que se repete e o caos.",
            "Rob Hordijk (Benjolin, Blippoo Box); o Rasgo Synth Studio tem um Rungler (mesmo autor), refeito aqui no desenho de Hordijk (três bits, comparador, chave de laço). Conceito público, nenhum código de clone.",
            "RUNGLER FRQA 8, FRQB 230: RUNG → QUANTIZER → OSC (uma melodia que pensa sozinha); PWM → FILTER → VCA (o Benjolin); LOOP no máximo prende o padrão."}},
        {"POLY-IN", {
            "O MIDI polifônico em até 4 vozes — cada voz com altura, gate e velocidade; com 4 OSC e 4 ENVELOPE, o teclado ou a DAW toca acordes.",
            "O SIGNAL-IN é uma voz só (e o áudio de fora); o POLY-IN reparte as notas: ROTA, MESMA ou ALTURA. Rouba a voz mais antiga, segura com o pedal.",
            "ON ligado; P1 → OSC 1V/O e G1 → ENVELOPE GATE; o mesmo com cópias do OSC e do ENVELOPE para as vozes 2, 3 e 4."}},
        {"SUM", {
            "Soma de sinais — quatro entradas com atenuversor, offset, a soma, a soma invertida e a média; para juntar CVs ou áudios numa entrada só.",
            "No Modular cada entrada aceita um cabo só; o SUM é o lugar de juntar: dois LFOs num cutoff, um envelope e uma DRIFT no mesmo knob. O MULT copia; o SUM junta.",
            "FUNCTION BI → IN1 e DRIFT → IN2; SUM → o cutoff de um FILTER: o filtro anda com os dois ao mesmo tempo."}},
        {"FORM", {
            "A dinâmica da forma — um mixer que conduz: quatro camadas passam pelo arco da peça (introdução, subida, clímax, queda, coda) e saem com crescendo, diminuendo, respiração e morendo.",
            "A forma só se ouve se todas as camadas a seguem: as camadas passam pelo FORM, e a tensão (TENS) vai ao filtro, à densidade e ao TEMPO. O ganho nunca passa de 0 dB.",
            "Quatro vozes → IN1–IN4 → MIX → MIXER; TENS → cutoff de um FILTER; SECT → SECT do TEMPO; END → CODA do TEMPO."}},
        {"TEMPO", {
            "O andamento que respira — dá ao CLOCK um andamento que se move: salto nas trocas de seção, accelerando rumo ao clímax, arco de frase, rubato que devolve o tempo, fermata e ritardando final.",
            "Sai em RATE, que vai ao RATE do CLOCK. Sozinho já respira (arco e rubato); com o FORM, segue a mesma forma. Uma mola liga tudo, sem degrau.",
            "TEMPO RATE → CLOCK RATE; CLOCK CLK → TEMPO CLK; FORM TENS → TEMPO TENS; FORM END → TEMPO CODA."}},
        {"VOLTA", {
            "O laço que volta — o irmão reversível do TURING: a sequência-base nunca é reescrita; MUT transforma e ERODE cala passos numa ordem fixa, e voltar o knob devolve o laço exato.",
            "O TURING reescreve o próprio laço e o que muda se perde; a VOLTA transforma por cima de uma base que fica. MEM protege passos; só NEW troca a base.",
            "CLOCK CLK → VOLTA CLK; CV → QUANTIZER → OSC; PULSE → ENVELOPE. Suba e desça o MUT: a melodia varia e volta."}},
        {"MAGNET", {
            "Uma grade de ímãs — o modelo de Ising: 8×8 ímãs que querem se alinhar e são agitados pela temperatura; perto da temperatura crítica, domínios de todos os tamanhos aparecem e somem.",
            "Ideia do autor (\"imãs\"); Ising (1925), Onsager (1944), Metropolis (1953). Conceito lido no CVfunk Magnets (MIT), nenhum código copiado. QUENCH esquenta tudo de uma vez.",
            "MAGNET TEMP 2,3: GT → ENVELOPE (ritmo na borda do caos); MAG → FC de um FILTER; FLIP → nível de um ruído."}},
        {"ORBIT", {
            "Planetas em gravidade — um sol e 2 ou 3 planetas pela lei de Newton: posições como CV, conjunções e periélios como pulsos; com MASS alta, as órbitas viram caos.",
            "A física do céu do Asterismus (leapfrog simplético: a energia não deriva); conceito do AlgoritmArte Planetz (GPL), nenhum código copiado. O tempo-luz atrasa a conjunção.",
            "ORBIT (X1, Y1) → PAN e FC; CONJ → um DRUM; PERI → o gate de uma nota: o céu toca devagar."}},
        {"KEY", {
            "O tom de quem toca — escuta uma linha de alturas e estima a tonalidade (tônica, maior ou menor) pelos perfis de Krumhansl e Kessler, com as notas longas pesando mais.",
            "Krumhansl e Kessler (1982); a ponderação por duração vem do Maravi. Causal, ao vivo: o tom só muda quando outro vence por ESTAB notas seguidas, e a CERTEZA diz quando o tom é ambíguo.",
            "SIGNAL-IN → SCOPE: PIT → PTCH, ONS → GATE; KEY: ROOT → ROOT e SCL → SCL do QUANTIZER — o patch passa a tocar no tom de quem canta."}},
        {"BOUNCE", {
            "Bolas que quicam — até 3 bolas caem sob gravidade e perdem energia a cada quique: gates que aceleram sozinhos, acento que cai e a altura de cada bola como CV.",
            "Queda livre e colisão parcialmente elástica (física de livro-texto). Desvios Rasgo: WIND (cada quique varia, semeado) e AUTO (as bolas paradas são relançadas — toca para sempre).",
            "BOUNCE.GT → DRUM; ACC → o nível do DRUM: o quique que acelera e esmorece. H1 → PITCH de um OSC: a altura da bola vira melodia."}},
        {"SPRING", {
            "Reverb de mola — o som do tanque de amplificador: o impulso vira um chirp (os graves depois dos agudos) que se repete a cada ida e volta na mola.",
            "Laço com atraso, cascata de all-pass esticados e passa-baixa (Välimäki, Parker e Abel, 2010); duas molas de comprimentos diferentes. Desvios Rasgo: KICK (sacudir o tanque) e TENS por CV (a mola geme).",
            "Uma guitarra no SIGNAL-IN → SPRING; um CLOCK lento → KICK: o tanque estala de tempos em tempos. Um LFO lento → TENS: a mola desafina."}},
        {"MOUSSE", {
            "Deformação de um material mole — uma espuma que afunda com o golpe (uma parte na hora, outra devagar) e volta sem pressa: um envelope \"mole\" que responde ao que bate nele.",
            "O sólido linear padrão da viscoelasticidade (mola + fluido). Desvios Rasgo: FATIGUE (golpes seguidos amolecem a espuma) e o toque autônomo semeado quando HIT está livre.",
            "DRUM.trig → HIT; DEPTH → CUT de um FILTER: cada batida afunda o brilho, que volta devagar. PRESS ← o ENV do DYNAMICS: a mistura apoiada na espuma."}},
        {"PENDULUM", {
            "Pêndulo duplo — um pêndulo pendurado em outro: com pouca energia balança quase regular; com muita, o braço de baixo dá voltas e o movimento vira caos.",
            "Equações de Lagrange integradas por Runge-Kutta de 4ª ordem (energia conservada sem atrito). Saídas: as posições das duas pontas, CROSS (o ritmo do balanço) e FLIP (o sinal do caos). Desvios Rasgo: AUTO (nunca para) e KICK.",
            "X2 → PITCH de um OSC via QUANTIZER, CROSS → ENVELOPE: uma melodia que balança e às vezes enlouquece. FLIP → KICK do SPRING."}},
        {"PRISM", {
            "O som através de um prisma — separa a entrada em 6 cores (bandas), atrasa cada uma pelo seu \"índice de refração\" e abre as cores em leque no estéreo: um arco-íris no tempo e no espaço.",
            "Bandas de 120 Hz a 11 kHz; dispersão normal (agudos mais lentos, como no vidro) ou anômala (graves). Desvios Rasgo: a dispersão anômala e o FEEDBACK por cor (ecos que se separam em cores).",
            "Uma voz percussiva → PRISM, CURVE +1, DISP 200 ms: cada golpe se desfaz do grave ao agudo. Um LFO lento → DISP: o arco-íris respira."}},
        {"DYNAMICS", {
            "Compressor e gate com sidechain — abaixa o que passa do limiar (ou fecha o que fica abaixo) e devolve o que ouve como sinal: ENV (o nível) e GR (quanto abaixa).",
            "Detector de pico ou RMS → curva em dB com joelho → ataque/release no ganho → GAIN (a formulação de Giannoulis, Massberg e Reiss, 2012). Desvios Rasgo: ENV/GR como modulação, BRTH (o release segue os golpes) e DRIFT (cada golpe varia, semeado).",
            "DRUM → SIDE e um pad → IN: o pad respira com o bumbo. Sem IN, só SIDE: ENV e GR viram um seguidor de envelope de qualquer sinal."}},
        {"VCA4", {
            "Banco de 4 VCAs + um mixer somado (MIX). O `VCA` (#20) é "
            "duplo; este é o banco pra patch grande — Mutable Veils / "
            "Intellijel Quad VCA.",
            "CURVE linear/exp é COMPARTILHADA. Cada canal: LVL + CV "
            "atenuvertida (soma por porta). MIXG dá o ganho da soma.",
            "As 3 saídas low/mid/high do RESONATOR/FILTER em 3 canais + "
            "um envelope em cada CV = um espectro que se move; a MIX "
            "junta tudo."}},
        {"CONTROL", {
            "Utilidades de CV contínua — atenuversor, offset, retificação "
            "como lerp, slew. O canivete do sinal de controle.", "", ""}},
        {"GLIDE", {
            "Portamento/slew — desliza entre valores em vez de saltar; "
            "tempo separado pra subida e descida, modo constante ou "
            "proporcional.", "", ""}},
        {"SHAPE", {
            "Waveshaper — dobra/satura/retifica a forma de onda pra criar "
            "harmônicos; de calor sutil a destruição.", "", ""}},
        {"SHIFTER", {
            "Deslocador de frequência — move o espectro INTEIRO por tantos "
            "Hz (não por razão). Os parciais deixam de ser harmônicos → "
            "metálico, sineiro. SSB: saídas `up` (+Δf) e `down` (−Δf).",
            "O ring-mod do SHAPE dá as DUAS bandas simétricas; o SHIFTER "
            "dá uma só por saída. FEEDBACK = a saída deslocada de novo a "
            "cada volta: uma cauda que sobe. Bode/Moog frequency shifter.",
            "SHIFT ~8 Hz = fase que nunca fecha; SHIFT grande + FEEDBACK "
            "= o rastro que sobe depois de cada ataque; `up`/`down` em "
            "destinos diferentes."}},
        {"CRUSH", {
            "Destruidor lo-fi / decimador — o lixo DIGITAL: redução de "
            "taxa (aliasing), de bits, transbordo que enrola, glitch "
            "(dropout/travada/repique) e jitter de clock.",
            "É onde mora o verbo DAMAGE. O SHAPE/WASP distorcem de forma "
            "ANALÓGICA (fold, tanh); aqui é quantização, overflow de "
            "inteiro, conexão ruim. Tudo semeado → dano reprodutível.",
            "ENVELOPE → BITS (resolução cai na cauda); LFO → RATE; sem "
            "IN + MIX=1 = uma fonte de ruído lo-fi."}},
        {"PARAMETRIC", {
            "EQ paramétrico — bandas de sino/shelf pra esculpir o "
            "espectro cirurgicamente, sem ressonância de filtro.", "", ""}},
        {"ENVELOPE", {
            "Gerador de envelope — AD/ADSR/AR e laços; a forma da "
            "amplitude (ou de qualquer CV) no tempo, disparada por gate.",
            "", "ENVELOPE → VCA + ENVELOPE → cutoff: o contorno do som."}},
        {"FUNCTION", {
            "Gerador de função tipo Maths — rampa/envelope/LFO deformável "
            "com saídas derivadas; soma, integra, dispara.",
            "É envelope E LFO E slew, tudo na curva. O DRIFT é passeio "
            "lento; o CHAOS é caótico de verdade.", ""}},
        {"STAGES", {
            "Gerador de N segmentos configuráveis (2–8) cuja FUNÇÃO "
            "EMERGE de como se encadeiam: rampas → envelope/LFO, degraus "
            "→ sequência de CV. Mutable Stages / Rossum Control Forge.",
            "O FUNCTION é UMA rampa; o STAGES é a forma COMPOSTA, "
            "esculpida por CONTOUR/TILT/HOLD (gerador, não editor). "
            "HOLD=0 desliza (env), HOLD=1 salta (seq); LOOP corre ↔ dispara.",
            "STAGES → FILTER.cutoff; CLOCK → GATE (loop off) = envelope; "
            "STAGES.step → ENVELOPE.gate encadeia."}},
        {"DRIFT", {
            "Campo de deriva orgânica — várias CVs correlacionadas que "
            "passeiam devagar (escala de minutos), com momentum e "
            "âncora a marcos gravados.",
            "Dá VIDA sem direção — nada fica estático. Determinístico "
            "(semeado).", ""}},
        {"CHAOS", {
            "Campo caótico de poço duplo — EDO determinística que assenta "
            "num poço, oscila entre dois, ou 'caça' imprevisível.",
            "Genuinamente caótico, não pseudo-aleatório (DECISION/TURING) "
            "nem passeio filtrado (DRIFT).", ""}},
        {"SH", {
            "Sample & hold duplo — segura um valor no pulso; 2 canais "
            "com CORRELATION (gêmeos ↔ espelho ↔ independentes) e slew.",
            "", "CLOCK → SH · out1 → pitch · out2 → cutoff: melodia e "
            "timbre que 'combinam'."}},
        {"CLOCK", {
            "Relógio mestre euclidiano — pulso com divisões, fill "
            "euclidiano, swing e drift; a batida de todo o patch.",
            "", "CLOCK → tudo que tem gate/trig. FILL espalha os pulsos "
            "pelo compasso (padrões de Toussaint)."}},
        {"LOGIC", {
            "Lógica de clock — divide/multiplica, AND/OR/XOR de gates, "
            "atraso; recombina o TEMPO.",
            "O par do ABACUS (que faz aritmética de CV). Aqui é só "
            "gate/trigger.", ""}},
        {"TURING", {
            "Registrador de deslocamento aleatório (Turing Machine) — um "
            "laço de bits que LOCK trava e MUT reembaralha; melodia/"
            "ritmo que se repete com variação.", "", ""}},
        {"SEQUENCE", {
            "Sequenciador de 8 passos — sliders de altura + direção "
            "(frente/trás/ping-pong/aleatório/browniano), gate por passo.",
            "", "Os sliders são a partitura — a Motion Engine mal os "
            "toca. Use MUDA/EVOLUI pra reembaralhar de propósito."}},
        {"TRIGSEQ", {
            "Sequenciador de TRIGGERS — 4 faixas de densidade euclidiana "
            "com chaos/ratchet/fill/swing; a percussão generativa.", "",
            ""}},
        {"QUANTIZER", {
            "Quantizador de escala — encaixa uma CV nos graus de uma "
            "escala/tom; slew e histerese pra não tremular na borda.", "",
            "SH/TURING/DRIFT → QUANTIZER → pitch: passeio aleatório vira "
            "melodia na escala."}},
        {"HARMONY", {
            "Harmonizador — de uma nota gera intervalos/acordes coerentes "
            "com uma tonalidade e uma condução de voz.", "", ""}},
        {"ABACUS", {
            "Aritmética de CV — soma/subtrai/multiplica/resto e AND/OR/"
            "XOR bit a bit entre dois sinais + um contador binário cujos "
            "bits viram ritmo (Numeric Repetitor).",
            "O par do LOGIC (que recombina tempo). Sozinho, o contador já "
            "toca uma sequência + um ritmo.", ""}},
        {"DECISION", {
            "Fonte de acaso ESTRUTURADO tipo Marbles — distribuição "
            "(bias/spread/shape), déjà-vu (repete o padrão), steps e "
            "slew; gera CV e gate com 'intenção'.", "", ""}},
        {"BOXCAR", {
            "Averager de porta (boxcar averager) — uma janela amostra um "
            "ponto do período, a média de N capturas revela o sinal no "
            "ruído; SCAN reconstrói a onda; GEIG = gates de Poisson.",
            "É o SCOPE ao contrário: mede pra CONSTRUIR uma onda. mode 0 "
            "= S&H de janela, 1 = reconstrói, 2 = relê o buffer próprio "
            "como oscilador.",
            "Ruído + um tom fraco sincronizado ao TRIG, mode 1, SCAN alto: "
            "o tom 'se desenha' ao longo de segundos."}},
        {"SWITCH", {
            "Chave/roteador — N entradas → 1 saída (ou 1 → N), por passo "
            "de clock, CV ou aleatório; sequencia FONTES em vez de notas.",
            "", ""}},
        {"MATRIX", {
            "Matriz de roteamento 4×4 — qualquer entrada pra qualquer "
            "saída com ganho por célula; um mixer de CV/áudio programável.",
            "", ""}},
        {"MULT", {
            "Múltiplo com buffer — copia um sinal pra vários destinos sem "
            "queda de nível; modo dual e slew opcional.", "", ""}},
        {"PLANAR", {
            "Morph vetorial XY — desliza entre 4 fontes num plano; o "
            "gesto (o caminho no plano) é gravável e reproduzível.", "",
            ""}},
        {"SPACE", {
            "Reverberação — rede de Schroeder/Dattorro multitap, de "
            "ambiente curto a cauda longa; pre-delay e amortecimento.",
            "O SPACE é o reverb 'clássico'; o HALL é FDN de 8 linhas "
            "(mais denso, estéreo); o MEMORY é granular.", ""}},
        {"SWIRL", {
            "Efeitos de MODULAÇÃO — chorus, flanger, ensemble e phaser "
            "num módulo (TYPE). Atrasos CURTOS modulados por LFO (+ o "
            "phaser, cascata de all-pass), com caráter BBD no AGE.",
            "O RASGO não tinha nenhum. Distinto do LOOPER (delay de "
            "linha, ecos audíveis) e do reverb — aqui você ouve o "
            "MOVIMENTO, não o eco.",
            "voz → SWIRL → MASTER engorda; LFO → RATE deixa a varredura "
            "respirar fora do compasso; FBK perto de ±1 + AGE = auto-oscila."}},
        {"HALL", {
            "Reverb FDN de 8 linhas + matriz de Householder — cauda densa "
            "e estéreo, com FREEZE (congela infinito) e pre-delay.", "",
            ""}},
        {"LOOPER", {
            "Delay de linha com HOLD (congela e repete), REVERSE (lê pra "
            "trás sem clique), AGE (caráter de fita/BBD) e HEADS (eco "
            "multi-cabeça tipo Space Echo).",
            "O 'TAPE' virou este HEADS. FBK perto de 1 + TIME longo + "
            "várias cabeças = Frippertronics.", ""}},
        {"MEMORY", {
            "Granular — buffer picado em grãos (grão/nuvem/spray), com "
            "posição, tamanho, densidade e FREEZE; texturas e time-stretch.",
            "", ""}},
        {"SAMPLER", {
            "Toca-fatias (MPC/Akai) — TRIG dispara um trecho gravado ao "
            "vivo (gate REC) ou de arquivo; varispeed, slices + POS, "
            "repitch, wear.",
            "O SAMPLER salta a posição de leitura (fatia); o TURNTABLE "
            "lê contínuo com inércia; o MEMORY é granular.", ""}},
        {"TURNTABLE", {
            "Toca-discos de prato com massa — o buffer do SAMPLER lido por "
            "uma velocidade angular com INÉRCIA: o motor puxa devagar "
            "(TORQ), a mão empurra (SCR), o freio faz coasting (BRK).",
            "SEM quantização de BPM — beatmatch é gesto, como no vinil.",
            "LFO → SCR: o disco scratcheia no compasso. ENVELOPE → BRK: "
            "um tape-stop na virada."}},
        {"MIXER", {
            "Mixer de 4 canais — nível (slider), pan e mute por canal + "
            "saída geral, e o PALCO: trajetos de pan equilibrados por um "
            "móbile que pesa o som de cada canal.",
            "Pans e níveis são teus: a Motion Engine só respira a VELOC e a ABERT do PALCO (fora do MANUAL), perto do valor da seed.", ""}},
        {"MASTER", {
            "Estágio de saída estéreo — largura, guarda de corpo e "
            "limitador true-peak; o teto do patch.",
            "Isento da Motion Engine. O botão ESPERA do cabeçalho é o "
            "mute deste módulo.", ""}},
        {"SCOPE", {
            "Osciloscópio + medidor que DEVOLVE como CV — pitch (YIN), "
            "envelope, centroide espectral, ONSET (pulso no ataque); o "
            "patch se ouve.",
            "É o SCOPE que mede pra reduzir (→ escalar); o BOXCAR mede "
            "pra reconstruir (→ onda).",
            "SCOPE.onset ← bateria → dispara ENVELOPE no compasso do "
            "áudio; SCOPE.pitch → OSC.pitch afina pelo que entra."}},
        {"NOTE-OUT", {
            "Saída MIDI — converte gate + 1 V/oct em note on/off, com "
            "canal, velocidade e um registro de partitura.",
            "A contraparte de SAÍDA do SIGNAL-IN.", ""}},
    };
    return table;
}

// Definição do módulo (hover sobre o corpo/título). nullptr se não há.
// ---- os 58 verbetes de MÓDULO em EN / FR / ES --------------------------
//
// Traduzidos em 27 set. 2026, a pedido do autor, depois que a revisão de
// idiomas mostrou que o LEARN era monolíngue enquanto interface e tutorial
// já estavam em quatro línguas.
//
// Só o nível de MÓDULO ("para que serve isto") — é a pergunta de quem abre
// o rack pela primeira vez, e rende mais por caractere: 13 mil caracteres
// em vez dos 86 mil do catálogo inteiro. Os verbetes de WIDGET seguem em
// português, e isso está declarado em `PUBLICACAO.md` como limitação.
//
// Traduzido À MÃO, não por máquina. O conteúdo descreve comportamento real
// de cada módulo — a assimetria de vactrol do LPG, o alcance de captura do
// PLL, o cruzamento das saídas do RESONATOR ao varrer TILT — e tradução
// automática produziria texto que PARECE explicação sem ser. Num
// instrumento didático isso é pior que não ter texto.
//
// Nomes de módulo, siglas e unidades ficam como estão (OSC, VCA, 1 V/oct,
// S&H): são o vocabulário do modular em qualquer língua, e traduzi-los
// esconderia o que o painel mostra.

inline const std::unordered_map<std::string, LearnEntry>& moduleLearnTableEn() {
    static const std::unordered_map<std::string, LearnEntry> table = {
        {"OSC", {
            "Subtractive oscillator — the starting voice. Saw/square/triangle/sine with PW and organic drift; tracks 1 V/oct.",
            "This is the 'classic' source; WAVETABLE sweeps tables, ADDITIVE sums partials, OPERATOR does FM.",
            "OSC → FILTER → VCA with an ENVELOPE on the gate: the minimum chain of a synthesiser."}},
        {"WAVETABLE", {
            "Wavetable oscillator — a POS knob sweeps a bank of waveforms, from smooth to spectral, anti-aliased.",
            "",
            "Slow LFO → POS: the timbre 'breathes' between the waves."}},
        {"ADDITIVE", {
            "Additive oscillator — sums up to 64 partials; TILT/ODD-EVEN/STRETCH sculpt the spectrum directly.",
            "Builds timbre by adding sines, the opposite of FILTER (which takes away from a rich sound).",
            ""}},
        {"OPERATOR", {
            "4-operator FM, 8 algorithms, DX7-style feedback — brass, bells and basses the subtractive path will not make.",
            "",
            "Whole-number RATIO = harmonic; fractional = inharmonic (bell)."}},
        {"PULSAR", {
            "Pulsar synthesis (Curtis Roads) — a train of pulsarets (grain + silence) with TWO independent frequencies: FREQ is the pitch, FORMANT the timbre. Between granular and formant synthesis.",
            "OPERATOR/ADDITIVE pin the spectrum to the pitch; here FORMANT slides the spectral envelope WITHOUT detuning. MASK/JITTER thin out and misalign the train (burlesque patterns, seeded).",
            "LFO → FQM: 'wah' with no filter. MASK ~0.7 + JITTER ~0.4 = an irregular rhythmic cloud over the same note."}},
        {"SPECTRA", {
            "Spectral resynthesis — it LISTENS to a sound, finds the strongest partials and re-oscillates as a bank of sines that follows it. The analysis → synthesis bridge (Panharmonium / phase vocoder).",
            "ADDITIVE builds the spectrum from nothing; MEMORY grains in time; here the material is the short-term spectrum of the input. FREEZE = an endless pad from any sound. With no IN, seeded noise feeds the analysis → a drone that evolves on its own.",
            "DRUM → IN, low VOICE, STRETCH = a bell-like shadow of the rhythm; FRZ ← gate = frozen spectrum alternating with the live one."}},
        {"PLL", {
            "Phase-locked loop — locks phase to an input and generates divisions/multiplications of it; left free, it self-oscillates.",
            "It is oscillator AND clock extractor — it follows what it hears, within a capture window.",
            ""}},
        {"CHORD", {
            "Chord voice — 3–4 oscillators tuned by an interval/inversion; one note in, a chord out.",
            "",
            ""}},
        {"NOISE", {
            "Noise and continuous chance — white/pink/brown/blue/violet/bit + S&H + a wandering voltage, 8 outputs at once.",
            "DECISION decides events; NOISE gives the floor and the random CVs. POIS swaps the internal clock for free Poisson.",
            ""}},
        {"MATTER", {
            "Physical-modelling voice — matter excited (blown/rubbed/struck) and ringing; stiffness/tension/wear as knobs.",
            "",
            ""}},
        {"STRING", {
            "Extended Karplus-Strong string — pluck/bow/hammer into a delay line with damping and material.",
            "",
            ""}},
        {"DRUM", {
            "Percussion voice — body with pitch sweep + attack click; an 808 ↔ 909 ↔ acoustic map, and ROLL.",
            "",
            ""}},
        {"SIGNAL-IN", {
            "The way in from the world — live audio (ALSA) + MIDI in a single adapter; monophonic last-note voice with pitch/gate/vel/cc outputs, and MIDI clock (CLK/RUN/RST) to follow a DAW.",
            "It is the INPUT counterpart of NOTE-OUT. With nothing connected, deterministic silence.",
            ""}},
        {"FILTER", {
            "Resonant multimode filter — LP/BP/HP, with resonance reaching self-oscillation (it becomes a sine).",
            "Takes energy away from a rich sound (subtractive); WASP distorts on the way, LPG closes with a vactrol.",
            "ENVELOPE → cutoff_mod: the classic 'wah'. RES near the top + low cutoff = a tunable sine voice."}},
        {"FORMANT", {
            "Bank of 5 parallel bandpasses — the resonances of vowels; VOWEL morphs A→E→I→O→U. VOCODER>0 + the MOD jack = a 5-band vocoder (the bands follow the modulator's envelope instead of the vowel table).",
            "Fant's source-filter model; in vocoder mode, Dudley's channel (1938).",
            "On noise or pulses: synthetic speech. On a chord: a choir. Voice into MOD + saw into IN + VOCODER=1: the synth 'speaks'. For intelligible wideband speech, use the dedicated VOCODER."}},
        {"VOCODER", {
            "N-band vocoder (4–20) — the MODULATOR's energy per band controls the gain of that same band in the CARRIER: the carrier 'speaks' the modulator. Homer Dudley, 1938.",
            "FORMANT has a 5-band (vowel) vocoder mode; this is the dedicated, wideband one (intelligible speech). SIBIL passes the fricatives; FREEZE = an endless spoken pad; SHIFT = formant shift.",
            "Voice into MOD + saw or pad into CAR + BANDS=16 = the classic. With no CAR, the internal saw is tuned by PIT."}},
        {"RESONATOR", {
            "Bank of up to 24 modes TUNED to a series, excited by an EXTERNAL signal (you strike it with whatever you like). Rings/Elements in resonator mode.",
            "MATTER is a closed voice (its own exciter); here you bring the excitation. The 3 outputs LOW/MID/HIGH CROSS OVER as you sweep TILT — the relation between them is the process (Three Sisters).",
            "DRUM → IN (a marimba played by the kick); TRIGSEQ → STRK; RESONATOR.low and .high into different destinations."}},
        {"WASP", {
            "Filter-distortion — the dirty, shouted character of the EDP Wasp; the non-linearity sits IN the filter path.",
            "",
            ""}},
        {"LPG", {
            "Low-pass gate — filter + VCA in one control, with vactrol asymmetry (fast attack, slow tail). The Buchla 'bongo'.",
            "",
            "Ping it with a short trigger: the LPG gives body and decay in one gesture."}},
        {"VCA", {
            "Voltage-controlled amplifier — volume/level as CV; linear or exponential response.",
            "",
            ""}},
        {"ARP", {
            "Arpeggiator — it walks through the notes of a chord on the clock: CHORD's 10 shapes, inversion, up to 4 octaves, 8 paths (up, down, up-down, random, shuffle, diverge, converge).",
            "Internal clock when CLK is free: it plays on load. Rasgo deviations: diverge/converge, seeded SKIP (rests) and a ROOT that takes HARMONY's root.",
            "ARP → an OSC's PITCH + GATE → ENVELOPE → VCA; HARMONY.root → ROOT: an arpeggiated progression that moves by itself."}},
        {"CELL", {
            "Cellular automaton as a sequencer — a row of live/dead cells is reborn at every pulse by a rule (0–255); the head reads gates and notes.",
            "Wolfram's elementary rules (1983), circular row. Rasgo deviations: MUT (seeded mutation), the row that dies is reborn by itself (EOS), RULE by CV. Internal clock: it plays on load.",
            "CELL → an OSC's PITCH + GATE → ENVELOPE; DENS → a FILTER's CUT: the filter opens as the row fills up."}},
        {"MARKOV", {
            "Markov chain that learns and improvises — it counts the transitions between the notes it hears (12 pitch classes) and plays by drawing the next from the current one's transitions.",
            "First order, the idea of the Illiac Suite (Hiller and Isaacson, 1957) and of Xenakis. Rasgo deviations: TEMP (from repeating to inventing), SURP (how rare the note was) and MEM (forgetting). With nothing patched, it walks a pentatonic: it plays on load.",
            "PHRASE (or SIGNAL-IN → SCOPE) → LRN.P/LRN.G; MARKOV → a second OSC: a voice that improvises with the first one's vocabulary."}},
        {"COHERENCE", {
            "Order that breaks — it listens to a line of pitches, measures how predictable it is (Shannon entropy of the last notes) and, when it stays too ordered for too long, it breaks: a pulse at COLLAPSE.",
            "It inverts the idea that rupture comes from chaos: extreme order breaks too. Shannon (1948), Huron's expectation; concept from the Rasgo Synth Studio. The break leaves a scar: the window forgets its older half and the pressure rests.",
            "QUANTIZER.PTCH/GATE → COHERENCE; COL → RST of SEQUENCE (a line that repeats too much remakes itself); PRES → CUTOFF of a FILTER: you hear the tension grow."}},
        {"LADDER", {
            "The bass filter — a four-pole ladder (Moog) with resonance as feedback; DIODE couples the rungs up to the diode ladder (acid). Saturation inside the loop, at 2×.",
            "Zero-delay-feedback discretisation (Zavalishin). RASGO deviations: the peak stays tuned to CUT at any DIODE, RESO 1 is each ladder's own threshold, and COMP gives the bass back exactly.",
            "OSC (SAW) → LADDER → VCA; ENVELOPE → FC; RESO 0.7, COMP 1: the subtractive bass that fattens without vanishing. With RESO 1 and a note on FC, the ladder sings on its own."}},
        {"ACCENT", {
            "The accent field — several causes (metre, leap, apex, external accent, agogic, syncopation) summed into one emphasis, delivered to several outputs at once: volume, brightness, articulation and the 303 stacking.",
            "Accent as a gesture, not a volume (Lerdahl & Jackendoff; Drake & Palmer). Inheritance and rotation from the Antitotem; one field for many destinations, from the Aquorbium; suppression keeps everything from being an accent.",
            "SEQUENCE → QUANTIZER → OSC → LADDER → VCA; GATE and PTCH → ACCENT; VCA → the VCA's CV, SWP → LADDER FC, DEC → ENVELOPE TIME: the line gains phrasing and the acid bass gains the rising accent."}},
        {"BLEFE", {
            "The game of the signal — each trigger becomes a signal that always sounds the same, truth or bluff; the truth is confirmed after a window, the bluff is not. Trust moves, and betrayal (once trust was built) makes the response refuse.",
            "Concept of the Rasgo Synth Studio's BluffSignal: a bluff is incomplete information + expectation + risk — a random number has no intention, a bluff has perceived intention. RST is forgiveness.",
            "CLOCK → BLEFE (IN); SIG → an ENVELOPE GATE (the signal); CONF → a second sound (the confirmation); RESP → the GATE of another voice's ENVELOPE: it answers while it trusts and falls silent after the betrayal."}},
        {"APOCRIFO", {
            "The patch quotes its own past — it keeps up to 60 s of what goes through and, by trigger or chance, gives back a distant passage: corroded and reversed, as a clean montage cut, or a parenthesis that stutters the now.",
            "Concepts of the Rasgo Synth Studio (ApocryphalTear, MontageEditCut, ParenthesisGlitch): the tear of time — the piece interrupts itself with a memory of itself.",
            "MIXER (L+R) → APOCRIFO → MASTER; PROB 0.3, MODE CORRODED: now and then, the piece from 30 s ago tears the present."}},
        {"TAP", {
            "The tempo tapped by the player — three or more taps set the tempo (the median) and the clock carries on by itself; the first tap is the “one”.",
            "Concept of the Maravi's tap tempo: tempo set by the musician; an irregular count is refused instead of inventing a tempo.",
            "SIGNAL-IN → SCOPE (ONS) → TAP; CLK → CLOCK EXT; ONE → SEQUENCE RST: the patch joins your pulse and your “one”."}},
        {"FRONTEIRA", {
            "Where the player's idea begins — it measures leap, inter-onset interval and rest note by note and marks the start of each melodic cell; silence closes the phrase.",
            "Cambouropoulos's LBDM (2001), from Lerdahl & Jackendoff's grouping rules; concept from the Maravi. One note of latency, stated.",
            "SIGNAL-IN → SCOPE: PIT → PTCH, ONS → GATE; FRONT → MIXER PHRASE input (GESTURE mode): each new idea changes the stage."}},
        {"VERSUS", {
            "The threshold as an event — it mixes two signals with zero in the centre (add, oppose, cancel) and turns their relation into a gate with hysteresis.",
            "Principles of the polarising mixer (phono) and the mixer-comparator (R. Brewster), read in the Antitotem's archive: the comparator turns a continuous relation into an event.",
            "Two slow FUNCTIONs into A and B; COMP → an ENVELOPE GATE; CRUZ → DRUM: two LFOs crossing become a rhythm."}},
        {"EPICYCLE", {
            "Circles within circles — a drawn Fourier series: few circles and slow, gesture and rhythm (X, Y, radius, angle); many and at audio rate, timbre.",
            "From the Batruc (Fourier epicycles). Fibonacci in the radii or in the speeds are different, named choices — the Batruc's rule.",
            "EPICYCLE (X) → a FILTER's FC, (Y) → a MIXER channel's PAN, (GT) → an ENVELOPE: the drawing moves timbre, place and rhythm."}},
        {"POLYGON", {
            "Polygons inscribed in a cycle — up to 4 layers of N vertices, rotated by phase: polymeter as a figure, with coincidences and realignment.",
            "The Batruc's rhythmic geometry as a module: three against two, five against four — and the gate of when they land together.",
            "POLYGON N1 3, N2 2: G1 → DRUM, G2 → another DRUM, COINC → the accent; EOS → a SEQUENCE's RST."}},
        {"VIA", {
            "The cable with matter — seven gates (resistor, diode, capacitor, pulse, transistor, reflux, speaker) for any cable; the open ones are averaged.",
            "The Antitotem's GATES (the author's code), taken to any cable of the patch — the next step the author himself wrote down.",
            "LFO → VIA (CAP + REFLUX) → a FILTER's FC: the modulation gains memory and returns altered."}},
        {"RELATE", {
            "The acts between two voices — shadow, hocket, contagion, friction and ring: the voices come out transformed by their relation.",
            "Concepts from the Asterismus and the Antitotem: playing together is not playing in unison. ENC says how much the two meet.",
            "Two voices → RELATE (HOCKET) → MIXER: one yields when the other sounds."}},
        {"CUTUP", {
            "The Navalha's cutting on the live sound — STUT, BURST, MICRO and GAP over the last clock beats, with click-free edges.",
            "The numbers of the Navalha 2's FragmentGesture (Glerm Soares / Lúcio Araújo): 4 repeats between 14 and 160 ms, 8 slices from a shuffled bag between 18 and 72 ms.",
            "MIXER → CUT-UP → MASTER; CLOCK → CLK; PROB 0.2: now and then the sound stutters or shuffles in time."}},
        {"BUDGET", {
            "The event budget — four voices share a ceiling of events per cycle: they compete (first come takes it) or cooperate (whoever spoke a lot yields).",
            "The Aquorbium's ecology seen from the side of time.",
            "Three voices' gates → BUDGET (CEILING 6, COOPERATE) → their ENVELOPEs: the texture never exceeds 6 notes per cycle."}},
        {"INTERPRET", {
            "The interpreter — it takes notes from any sequencer and returns the PLAYED note: glide, overshoot, progressive vibrato, articulation from context, breath and brightness; with three character axes.",
            "From the Antitotem's MelodicInterpreter (the author's code) — there the interpreter generates the notes; here it interprets the incoming ones.",
            "SEQUENCE → QUANTIZER → INTERPRET (PTCH, GATE); PTCH → OSC; AMP → VCA; BRT → a FILTER's FC: the line starts being played."}},
        {"SUPPLY", {
            "The variable supply, with cables — the patch's ENERGY: the load (the sound) makes the rail sag, and with a low rail the voices drift apart.",
            "The Antitotem's ENERGY: a safe musical interpretation, not an electrical model. It acts only where there is a cable (the author's decision: a module with cables, not a bus).",
            "MIXER (L+R) → SUPPLY (LOAD); RAIL → a VCA's CV; D1 → an OSC's 1V/O, D2 → another's: when the patch plays loud, it sags and goes out of tune."}},
        {"PRESSURE", {
            "A gas in a box — particles in straight lines bouncing off the walls: each hit on the piston is a gate, and the pressure becomes CV; compressing heats.",
            "The author's idea (\"pressure / gas\"); Maxwell and Boltzmann's kinetic theory. Concept read in Sapphire Nucleus (GPL), no code copied. ATTR makes the real gas condense; HEAT gives a burst of heat.",
            "PRESSURE N 6: HIT → DRUM (a rhythm of collisions); PRES → a FILTER's FC; a slow LFO into VOL: the piston compresses and the rhythm speeds up."}},
        {"ELASTIC", {
            "Masses and springs — an elastic chain that the sound makes vibrate: inharmonic modes, crowding closer at the top; STRCH stiffens the spring and the sound bends.",
            "The author's idea (\"elastics\"); a discrete string, ω_n = 2ω₀·sin(nπ/2(N+1)). Concept read in Sapphire Elastika (GPL), no code copied. PLUK plucks the chain: the module sounds on its own.",
            "Short NOISE → ELASTIC TUNE 120, DAMP 0.2: a rubber gong; CLOCK → PLUK: a rubber-band bass; high STRCH with a DRUM at the input."}},
        {"REFRACT", {
            "A light ray crossing four layers — Snell's law: the angle in each layer comes out as CV, and total reflection (the sparkle of a diamond, an optical fibre) gives a pulse.",
            "An optical idea approved by the author; Ibn Sahl (984), Snell (1621), Descartes (1637). Rasgo's own territory: the Cardinal has no optics. SHIM is the mirage: the shimmer switches total reflection on and off.",
            "REFRACT N1 1.5, RANGE 75: TIR → DRUM (a pulse at each pass through the critical angle); A2 → a FILTER's FC; SHIM 0.6 for a mirage rhythm."}},
        {"INTERFERENCE", {
            "Interference fringes — Young's experiment: coherent sources add and cancel; each bright and each dark fringe gives a pulse, and the third source creates the moiré.",
            "An optical idea approved by the author; Thomas Young (1801). Rasgo's own territory: the Cardinal has no optics. COHER is partial coherence: the laser becomes a lamp and the fringes fade into haze.",
            "INTERFERENCE SPEED 4, THIRD 0.8: FRNG → DRUM (a rhythm that groups and vanishes); MOIRE → a VCA level; SPEED 220 and INT into the MIXER: a fringe timbre."}},
        {"LENS", {
            "Focus and blur — a camera lens for sound: the band in focus stays sharp, the others blur in time; DEPTH is the depth of field.",
            "An optical idea approved by the author. Eight bands and Schroeder diffusers; with BLUR 0 the lens is transparent, sample for sample. Rasgo's own territory. The blur opens the stereo field, like bokeh.",
            "DRUM → LENS FOCUS 2000, DEPTH 1.5: only the snap stays sharp, the body blurs; a slow LFO into FOC: the lens hunts for focus."}},
        {"TAPE", {
            "Magnetic tape — saturation, the head that darkens the top and fattens the bottom, wow, flutter and hiss; WEAR wears and crinkles the tape.",
            "Tape music (Schaeffer, Henry, Bebe and Louis Barron, Daphne Oram). Saturation from the Rasgo Synth Studio (`TapeSaturator`, same author); concept also in ChowTape (GPL), no code copied. DROP reports each failure.",
            "MIXER → TAPE DRIVE 0.6, SPEED 0 → MASTER: the whole patch on slow tape; WEAR 0.5 and DROP → SH: the failure becomes an event."}},
        {"PREDATOR", {
            "Predator and prey — the Lotka–Volterra equations: two populations in a closed orbit become CV; captures and flights become pulses; the prey's canon tightens into stretto.",
            "From the Aquorbium (`PopulationCycles`, same author, copied and adapted: in logarithms, symplectic Euler) and its ecological director. CTCH also goes in: the patch hunts. WILD is the environment pushing.",
            "PREDATOR CYCLE 40: PREY → a FILTER's FC, PRED → a VCA level; CTCH → DRUM; CANON → the PTCH of a second voice (the closing canon)."}},
        {"SWARM", {
            "The school — six clocks that listen to each other (Kuramoto): COHES goes from loose voices (heterophony) to a tight school (homorhythm); SYNC says how together they are.",
            "From the Aquorbium's phase chorus (`ChorusPhase`, same author) and Blackwell and Bentley's tight/loose swarm (2002). SCAR is the scare that scatters; LEAD is an external leader.",
            "SWARM COHES 0.5: G1–G4 → four DRUM (the school forms and breaks up); SYNC → a VCA level; a rare trigger into SCAR."}},
        {"ECLIPSE", {
            "Two cycles that only sometimes line up — the Moon's synodic and draconic months: eclipses only when the new or full moon falls near a node; the sequence returns after 223 months (the Saros).",
            "The Asterismus sky (the real months and the 0.051 limit it validated: 45–46 eclipses per Saros, 98 % return). SYN and DRAC change the months: other skies, other polyrhythms.",
            "ECLIPSE SPEED 30: NEW → DRUM (the pulse of the month), SUN and MOON → two rare events (a chord, a silence); ALIGN → the level of a voice announcing the season."}},
        {"SEASON", {
            "Day, night and season — the Sun's height from real astronomy (declination, latitude): the daylight, sunrise, sunset, the mode and the tempo of each season; long form for the patch.",
            "From the Aquorbium (day, night and season choose the mode and the tempo), with the formula for the Sun's height. HEMI reverses the seasons for the south.",
            "SEASON DAY 60, YEAR 16: SCL → the QUANTIZER's SCL (the mode changes with the season); TEMPO → a CLOCK's BPM (by cable); DAWN → a trigger that wakes a voice."}},
        {"GENDYN", {
            "Xenakis's dynamic stochastic synthesis — the wave is a polygon whose points wander at random, reflected at the barriers: a sound that never repeats and never runs away.",
            "Iannis Xenakis (Formalized Music; GENDY3, 1991). Copied and adapted from the Rasgo Synth Studio (`GendynOscillator`, same author). FREQ and BAND hold the pitch; FRZ freezes the wave.",
            "GENDYN FREQ 110, BAND 0.1, DIST 2 → FILTER → VCA: a breathing bass; BAND 1 and AMP 1: Xenakis's mass of noise; a gate into FRZ freezes the instant."}},
        {"RUNGLER", {
            "The heart of the Benjolin — two oscillators and an 8-bit register feeding each other: the last three bits become 8 steps that modulate both oscillators; between a repeating pattern and chaos.",
            "Rob Hordijk (Benjolin, Blippoo Box); the Rasgo Synth Studio has a Rungler (same author), rebuilt here in Hordijk's design (three bits, comparator, loop switch). Public concept, no clone code.",
            "RUNGLER FRQA 8, FRQB 230: RUNG → QUANTIZER → OSC (a melody that thinks for itself); PWM → FILTER → VCA (the Benjolin); LOOP at maximum locks the pattern."}},
        {"POLY-IN", {
            "Polyphonic MIDI in up to 4 voices — each voice with pitch, gate and velocity; with 4 OSCs and 4 ENVELOPEs, the keyboard or the DAW plays chords.",
            "SIGNAL-IN is a single voice (and the outside audio); POLY-IN shares the notes out: ROTA, MESMA or ALTURA. It steals the oldest voice and holds with the pedal.",
            "ON on; P1 → OSC 1V/O and G1 → ENVELOPE GATE; the same with copies of the OSC and the ENVELOPE for voices 2, 3 and 4."}},
        {"SUM", {
            "Signal sum — four inputs with attenuverters, offset, the sum, the inverted sum and the average; to join CVs or audio into a single input.",
            "In the Modular each input takes a single cable; SUM is where things join: two LFOs into one cutoff, an envelope and a DRIFT on the same knob. MULT copies; SUM joins.",
            "FUNCTION BI → IN1 and DRIFT → IN2; SUM → a FILTER's cutoff: the filter moves with both at once."}},
        {"FORM", {
            "The dynamics of form — a mixer that conducts: four layers go through the piece's arc (intro, rise, climax, fall, coda) and come out with crescendo, diminuendo, breath and morendo.",
            "A form is only heard if every layer follows it: the layers go through FORM, and the tension (TENS) goes to the filter, the density and TEMPO. The gain never exceeds 0 dB.",
            "Four voices → IN1–IN4 → MIX → MIXER; TENS → a FILTER's cutoff; SECT → TEMPO's SECT; END → TEMPO's CODA."}},
        {"TEMPO", {
            "The breathing tempo — gives CLOCK a moving tempo: a jump at section changes, accelerando toward the climax, phrase arch, rubato that gives time back, fermata and final ritardando.",
            "It comes out at RATE, which goes to CLOCK's RATE. On its own it already breathes (arch and rubato); with FORM it follows the same shape. A spring links it all, with no steps.",
            "TEMPO RATE → CLOCK RATE; CLOCK CLK → TEMPO CLK; FORM TENS → TEMPO TENS; FORM END → TEMPO CODA."}},
        {"VOLTA", {
            "The loop that returns — TURING's reversible sibling: the base sequence is never rewritten; MUT transforms and ERODE silences steps in a fixed order, and turning the knob back returns the exact loop.",
            "TURING rewrites its own loop and what changes is lost; VOLTA transforms on top of a base that stays. MEM protects steps; only NEW replaces the base.",
            "CLOCK CLK → VOLTA CLK; CV → QUANTIZER → OSC; PULSE → ENVELOPE. Raise and lower MUT: the melody varies and comes back."}},
        {"MAGNET", {
            "A grid of magnets — the Ising model: 8×8 magnets that want to align and are stirred by temperature; near the critical temperature, domains of every size appear and vanish.",
            "The author's idea (\"magnets\"); Ising (1925), Onsager (1944), Metropolis (1953). Concept read in CVfunk Magnets (MIT), no code copied. QUENCH heats everything at once.",
            "MAGNET TEMP 2.3: GT → ENVELOPE (rhythm at the edge of chaos); MAG → a FILTER's FC; FLIP → a noise level."}},
        {"ORBIT", {
            "Planets in gravity — a sun and 2 or 3 planets by Newton's law: positions as CV, conjunctions and perihelia as pulses; with high MASS, the orbits turn chaotic.",
            "The physics of the Asterismus sky (symplectic leapfrog: energy does not drift); concept of AlgoritmArte Planetz (GPL), no code copied. Light-time delays the conjunction.",
            "ORBIT (X1, Y1) → PAN and FC; CONJ → a DRUM; PERI → a note's gate: the sky plays slowly."}},
        {"KEY", {
            "The key of whoever plays — it listens to a line of pitches and estimates the key (tonic, major or minor) with the Krumhansl–Kessler profiles, long notes weighing more.",
            "Krumhansl and Kessler (1982); the duration weighting comes from the Maravi. Causal, live: the key only changes when another one wins for STAB notes in a row, and CERT says when the key is ambiguous.",
            "SIGNAL-IN → SCOPE: PIT → PTCH, ONS → GATE; KEY: ROOT → ROOT and SCL → SCL of the QUANTIZER — the patch plays in the key of whoever sings."}},
        {"BOUNCE", {
            "Bouncing balls — up to 3 balls fall under gravity and lose energy at every bounce: gates that speed up by themselves, an accent that falls and each ball's height as CV.",
            "Free fall and partially elastic collision (textbook physics). Rasgo deviations: WIND (each bounce varies, seeded) and AUTO (stopped balls are dropped again — it plays forever).",
            "BOUNCE.GT → DRUM; ACC → the DRUM's level: the bounce that speeds up and fades. H1 → an OSC's PITCH: the ball's height becomes melody."}},
        {"SPRING", {
            "Spring reverb — the sound of an amp's tank: the impulse becomes a chirp (lows after highs) that repeats at each trip along the spring.",
            "Delay loop, a cascade of stretched allpasses and a low-pass (Välimäki, Parker and Abel, 2010); two springs of different lengths. Rasgo deviations: KICK (shake the tank) and TENS by CV (the spring groans).",
            "A guitar into SIGNAL-IN → SPRING; a slow CLOCK → KICK: the tank crashes now and then. A slow LFO → TENS: the spring detunes."}},
        {"MOUSSE", {
            "Deformation of a soft material — a foam that sinks with the hit (part at once, part slowly) and returns without hurry: a \"soft\" envelope that answers what strikes it.",
            "The standard linear solid of viscoelasticity (spring + fluid). Rasgo deviations: FATIGUE (repeated hits soften the foam) and the seeded autonomous tap when HIT is free.",
            "DRUM.trig → HIT; DEPTH → a FILTER's CUT: each beat sinks the brightness, which comes back slowly. PRESS ← DYNAMICS ENV: the mix resting on the foam."}},
        {"PENDULUM", {
            "Double pendulum — a pendulum hanging from another: with little energy it swings almost regularly; with a lot, the lower arm loops over and the motion turns chaotic.",
            "Lagrange's equations integrated by 4th-order Runge-Kutta (energy conserved without friction). Outputs: the positions of both tips, CROSS (the rhythm of the swing) and FLIP (the sign of chaos). Rasgo deviations: AUTO (never stops) and KICK.",
            "X2 → an OSC's PITCH via QUANTIZER, CROSS → ENVELOPE: a melody that swings and sometimes goes wild. FLIP → SPRING's KICK."}},
        {"PRISM", {
            "Sound through a prism — it splits the input into 6 colours (bands), delays each by its \"refractive index\" and fans the colours out in stereo: a rainbow in time and space.",
            "Bands from 120 Hz to 11 kHz; normal dispersion (highs slower, as in glass) or anomalous (lows). Rasgo deviations: the anomalous dispersion and per-colour FEEDBACK (echoes that split into colours).",
            "A percussive voice → PRISM, CURVE +1, DISP 200 ms: each hit comes apart from low to high. A slow LFO → DISP: the rainbow breathes."}},
        {"DYNAMICS", {
            "Compressor and gate with sidechain — it turns down what passes the threshold (or shuts what stays below) and gives back what it hears as signal: ENV (the level) and GR (how much it turns down).",
            "Peak or RMS detector → dB curve with knee → attack/release on the gain → GAIN (Giannoulis, Massberg and Reiss, 2012). Rasgo deviations: ENV/GR as modulation, BRTH (the release follows the hits) and DRIFT (each hit varies, seeded).",
            "DRUM → SIDE and a pad → IN: the pad breathes with the kick. No IN, only SIDE: ENV and GR become an envelope follower of any signal."}},
        {"VCA4", {
            "Bank of 4 VCAs plus a summed mixer (MIX). `VCA` (#20) is dual; this is the bank for a large patch — Mutable Veils / Intellijel Quad VCA.",
            "The linear/exp CURVE is SHARED. Each channel: LVL + attenuverted CV (summed at the port). MIXG sets the gain of the sum.",
            "The 3 low/mid/high outputs of RESONATOR/FILTER into 3 channels + an envelope on each CV = a spectrum that moves; MIX brings it together."}},
        {"SHAPE", {
            "Waveshaper — folds/saturates/rectifies the waveform to create harmonics; from subtle warmth to destruction.",
            "",
            ""}},
        {"SHIFTER", {
            "Frequency shifter — moves the WHOLE spectrum by so many Hz (not by a ratio). The partials stop being harmonic → metallic, bell-like. SSB: `up` (+Δf) and `down` (−Δf) outputs.",
            "SHAPE's ring-mod gives BOTH symmetric sidebands; SHIFTER gives one per output. FEEDBACK = the output shifted again on each pass: a tail that climbs. Bode/Moog frequency shifter.",
            "SHIFT ~8 Hz = a phase that never closes; large SHIFT + FEEDBACK = the trail that climbs after each attack; `up`/`down` into different destinations."}},
        {"CRUSH", {
            "Lo-fi destroyer / decimator — DIGITAL rubbish: rate reduction (aliasing), bit reduction, wrapping overflow, glitch (dropout/stuck/stutter) and clock jitter.",
            "This is where the verb DAMAGE lives. SHAPE/WASP distort in an ANALOGUE way (fold, tanh); here it is quantisation, integer overflow, a bad connection. All seeded → reproducible damage.",
            "ENVELOPE → BITS (resolution falls away in the tail); LFO → RATE; no IN + MIX=1 = a lo-fi noise source."}},
        {"PARAMETRIC", {
            "Parametric EQ — bell and shelf bands to sculpt the spectrum surgically, without filter resonance.",
            "",
            ""}},
        {"GLIDE", {
            "Portamento/slew — slides between values instead of jumping; separate time for rise and fall, constant or proportional mode.",
            "",
            ""}},
        {"CONTROL", {
            "Continuous CV utilities — attenuverter, offset, rectification as a lerp, slew. The pocket knife of the control signal.",
            "",
            ""}},
        {"ENVELOPE", {
            "Envelope generator — AD/ADSR/AR and loops; the shape of amplitude (or of any CV) over time, fired by a gate.",
            "",
            "ENVELOPE → VCA + ENVELOPE → cutoff: the contour of the sound."}},
        {"FUNCTION", {
            "Maths-style function generator — a deformable ramp/envelope/LFO with derived outputs; it sums, integrates, fires.",
            "It is envelope AND LFO AND slew, all in the curve. DRIFT is a slow walk; CHAOS is genuinely chaotic.",
            ""}},
        {"STAGES", {
            "Generator of N configurable segments (2–8) whose FUNCTION EMERGES from how they chain: ramps → envelope/LFO, steps → a CV sequence. Mutable Stages / Rossum Control Forge.",
            "FUNCTION is ONE ramp; STAGES is the COMPOUND shape, sculpted by CONTOUR/TILT/HOLD (a generator, not an editor). HOLD=0 slides (env), HOLD=1 jumps (seq); LOOP runs ↔ fires.",
            "STAGES → FILTER.cutoff; CLOCK → GATE (loop off) = an envelope; STAGES.step → ENVELOPE.gate chains them."}},
        {"DRIFT", {
            "Field of organic drift — several correlated CVs wandering slowly (on the scale of minutes), with momentum and an anchor to recorded landmarks.",
            "It gives LIFE without direction — nothing stays still. Deterministic (seeded).",
            ""}},
        {"CHAOS", {
            "Double-well chaotic field — a deterministic ODE that settles in one well, oscillates between two, or 'hunts' unpredictably.",
            "Genuinely chaotic, not pseudo-random (DECISION/TURING) nor a filtered walk (DRIFT).",
            ""}},
        {"SH", {
            "Dual sample & hold — holds a value on a pulse; 2 channels with CORRELATION (twins ↔ mirror ↔ independent) and slew.",
            "",
            "CLOCK → SH · out1 → pitch · out2 → cutoff: a melody and a timbre that 'go together'."}},
        {"CLOCK", {
            "Euclidean master clock — a pulse with divisions, euclidean fill, swing and drift; the beat of the whole patch.",
            "",
            "CLOCK → everything with a gate or trigger. FILL spreads the pulses across the bar (Toussaint's patterns)."}},
        {"LOGIC", {
            "Clock logic — divide/multiply, AND/OR/XOR of gates, delay; it recombines TIME.",
            "The partner of ABACUS (which does CV arithmetic). Here it is gates and triggers only.",
            ""}},
        {"TURING", {
            "Random shift register (Turing Machine) — a loop of bits that LOCK holds and MUT reshuffles; melody/rhythm that repeats with variation.",
            "",
            ""}},
        {"SEQUENCE", {
            "8-step sequencer — pitch sliders + direction (forward/back/ping-pong/random/brownian), with a gate per step.",
            "",
            "The sliders are the score — the Motion Engine barely touches them. Use CHANGE/EVOLVE to reshuffle on purpose."}},
        {"TRIGSEQ", {
            "TRIGGER sequencer — 4 lanes of euclidean density with chaos/ratchet/fill/swing; the generative percussion.",
            "",
            ""}},
        {"QUANTIZER", {
            "Scale quantiser — snaps a CV to the degrees of a scale and key; slew and hysteresis so it will not flutter at the edge.",
            "",
            "SH/TURING/DRIFT → QUANTIZER → pitch: a random walk becomes a melody in the scale."}},
        {"HARMONY", {
            "Harmoniser — from one note it generates intervals and chords coherent with a key and with a voice leading.",
            "",
            ""}},
        {"ABACUS", {
            "CV arithmetic — add/subtract/multiply/modulo and bitwise AND/OR/XOR between two signals, plus a binary counter whose bits become rhythm (Numeric Repetitor).",
            "The partner of LOGIC (which recombines time). On its own, the counter already plays a sequence and a rhythm.",
            ""}},
        {"DECISION", {
            "Source of STRUCTURED chance, Marbles-style — distribution (bias/spread/shape), déjà-vu (repeats the pattern), steps and slew; it makes CV and gates with 'intent'.",
            "",
            ""}},
        {"BOXCAR", {
            "Boxcar averager — a window samples one point of the period, and the average of N captures reveals the signal inside the noise; SCAN reconstructs the wave; GEIG = Poisson gates.",
            "It is the SCOPE in reverse: it measures in order to BUILD a wave. mode 0 = windowed S&H, 1 = reconstructs, 2 = reads its own buffer back as an oscillator.",
            "Noise plus a weak tone synchronised to TRIG, mode 1, high SCAN: the tone 'draws itself' over seconds."}},
        {"SWITCH", {
            "Switch/router — N inputs → 1 output (or 1 → N), by clock step, CV or at random; it sequences SOURCES instead of notes.",
            "",
            ""}},
        {"MATRIX", {
            "4×4 routing matrix — any input to any output with a gain per cell; a programmable CV/audio mixer.",
            "",
            ""}},
        {"MULT", {
            "Buffered multiple — copies a signal to several destinations with no level drop; dual mode and optional slew.",
            "",
            ""}},
        {"PLANAR", {
            "XY vector morph — slides between 4 sources on a plane; the gesture (the path across the plane) can be recorded and replayed.",
            "",
            ""}},
        {"SPACE", {
            "Reverberation — a multitap Schroeder/Dattorro network, from short ambience to a long tail; pre-delay and damping.",
            "SPACE is the 'classic' reverb; HALL is an 8-line FDN (denser, stereo); MEMORY is granular.",
            ""}},
        {"HALL", {
            "8-line FDN reverb with a Householder matrix — a dense stereo tail, with FREEZE (endless hold) and pre-delay.",
            "",
            ""}},
        {"LOOPER", {
            "Delay line with HOLD (freezes and repeats), REVERSE (plays backwards without a click), AGE (tape/BBD character) and HEADS (multi-head echo, Space Echo style).",
            "The old 'TAPE' became this HEADS. FBK near 1 + a long TIME + several heads = Frippertronics.",
            ""}},
        {"SWIRL", {
            "MODULATION effects — chorus, flanger, ensemble and phaser in one module (TYPE). SHORT delays modulated by an LFO (plus the phaser, a cascade of all-passes), with BBD character in AGE.",
            "RASGO had none of these. Distinct from LOOPER (a delay line, audible echoes) and from reverb — here you hear the MOVEMENT, not the echo.",
            "voice → SWIRL → MASTER thickens it; LFO → RATE lets the sweep breathe off the bar; FBK near ±1 + AGE = it self-oscillates."}},
        {"MEMORY", {
            "Granular — a buffer chopped into grains (grain/cloud/spray), with position, size, density and FREEZE; textures and time-stretch.",
            "",
            ""}},
        {"SAMPLER", {
            "Slice player (MPC/Akai) — TRIG fires a passage recorded live (REC gate) or from a file; varispeed, slices + POS, repitch, wear.",
            "SAMPLER jumps the read position (a slice); TURNTABLE reads continuously with inertia; MEMORY is granular.",
            ""}},
        {"TURNTABLE", {
            "Turntable with a platter that has mass — the SAMPLER's buffer read by an angular velocity with INERTIA: the motor pulls slowly (TORQ), the hand pushes (SCR), the brake lets it coast (BRK).",
            "NO BPM quantisation — beatmatching is a gesture, as on vinyl.",
            "LFO → SCR: the record scratches in time. ENVELOPE → BRK: a tape-stop on the turnaround."}},
        {"MIXER", {
            "4-channel mixer — level (slider), pan and mute per channel plus a master out, and the STAGE: pan paths balanced by a mobile that weighs each channel's sound.",
            "The pans and levels are yours: the Motion Engine only breathes the STAGE speed and width (outside MANUAL), close to the seed value.",
            ""}},
        {"MASTER", {
            "Stereo output stage — width, body guard and a true-peak limiter; the ceiling of the patch.",
            "Exempt from the Motion Engine. The header's STANDBY button is this module's mute.",
            ""}},
        {"SCOPE", {
            "Oscilloscope and meter that GIVES BACK as CV — pitch (YIN), envelope, spectral centroid, ONSET (a pulse on the attack); the patch hears itself.",
            "SCOPE measures in order to reduce (→ a scalar); BOXCAR measures in order to reconstruct (→ a wave).",
            "SCOPE.onset ← drums → fires an ENVELOPE in time with the audio; SCOPE.pitch → OSC.pitch tunes to whatever comes in."}},
        {"NOTE-OUT", {
            "MIDI out — converts gate + 1 V/oct into note on/off, with channel, velocity and a score log.",
            "The OUTPUT counterpart of SIGNAL-IN.",
            ""}},
    };
    return table;
}

inline const std::unordered_map<std::string, LearnEntry>& moduleLearnTableFr() {
    static const std::unordered_map<std::string, LearnEntry> table = {
        {"OSC", {
            "Oscillateur soustractif — la voix de départ. Dent de scie/carré/triangle/sinus avec PW et dérive organique ; suit le 1 V/oct.",
            "C’est la source « classique » ; WAVETABLE balaie des tables, ADDITIVE somme des partiels, OPERATOR fait de la FM.",
            "OSC → FILTER → VCA avec une ENVELOPPE sur le gate : la chaîne minimale d’un synthétiseur."}},
        {"WAVETABLE", {
            "Oscillateur à table d’ondes — un POS balaie une banque de formes d’onde, du doux au spectral, anti-aliasé.",
            "",
            "LFO lent → POS : le timbre « respire » entre les ondes."}},
        {"ADDITIVE", {
            "Oscillateur additif — somme jusqu’à 64 partiels ; TILT/ODD-EVEN/STRETCH sculptent le spectre directement.",
            "Construit le timbre en ajoutant des sinus, l’inverse du FILTER (qui retire d’un son riche).",
            ""}},
        {"OPERATOR", {
            "FM à 4 opérateurs, 8 algorithmes, feedback à la DX7 — cuivres, cloches et basses que le soustractif ne fait pas.",
            "",
            "RATIO entier = harmonique ; fractionnaire = inharmonique (cloche)."}},
        {"PULSAR", {
            "Synthèse pulsar (Curtis Roads) — un train de pulsarets (grain + silence) avec DEUX fréquences indépendantes : FREQ est la hauteur, FORMANT le timbre. Entre le granulaire et la synthèse par formants.",
            "OPERATOR/ADDITIVE fixent le spectre sur la hauteur ; ici FORMANT fait glisser l’enveloppe spectrale SANS désaccorder. MASK/JITTER raréfient et désalignent le train (motifs burlesques, semés).",
            "LFO → FQM : un « wah » sans filtre. MASK ~0,7 + JITTER ~0,4 = un nuage rythmique irrégulier sur la même note."}},
        {"SPECTRA", {
            "Resynthèse spectrale — elle ÉCOUTE un son, trouve les partiels les plus forts et ré-oscille en banc de sinus qui le suit. Le pont analyse → synthèse (Panharmonium / vocodeur de phase).",
            "ADDITIVE construit le spectre de rien ; MEMORY granule dans le temps ; ici la matière est le spectre à court terme de l’entrée. FREEZE = un pad infini à partir de n’importe quel son. Sans IN, un bruit semé alimente l’analyse → un drone qui évolue seul.",
            "DRUM → IN, VOICE bas, STRETCH = une ombre de cloches du rythme ; FRZ ← gate = spectre gelé alternant avec le vivant."}},
        {"PLL", {
            "Boucle à verrouillage de phase — se verrouille sur un signal d’entrée et en génère divisions et multiplications ; laissée libre, elle auto-oscille.",
            "C’est un oscillateur ET un extracteur d’horloge — elle suit ce qu’elle entend, dans une fenêtre de capture.",
            ""}},
        {"CHORD", {
            "Voix d’accord — 3 à 4 oscillateurs accordés par un intervalle/renversement ; une note entre, un accord sort.",
            "",
            ""}},
        {"NOISE", {
            "Bruit et hasard continu — blanc/rose/brown/bleu/violet/bit + S&H + une tension qui erre, 8 sorties à la fois.",
            "DECISION décide des événements ; NOISE donne le plancher et les CV aléatoires. POIS remplace l’horloge interne par un Poisson libre.",
            ""}},
        {"MATTER", {
            "Voix de modélisation physique — matière excitée (soufflée/frottée/frappée) qui résonne ; raideur/tension/usure comme potentiomètres.",
            "",
            ""}},
        {"STRING", {
            "Corde Karplus-Strong étendue — pincée/archet/marteau dans une ligne à retard avec amortissement et matière.",
            "",
            ""}},
        {"DRUM", {
            "Voix de percussion — corps avec balayage de hauteur + clic d’attaque ; une carte 808 ↔ 909 ↔ acoustique, et ROLL.",
            "",
            ""}},
        {"SIGNAL-IN", {
            "L’entrée du monde — audio en direct (ALSA) + MIDI dans un seul adaptateur ; voix monophonique last-note avec sorties pitch/gate/vel/cc, et l’horloge MIDI (CLK/RUN/RST) pour suivre une DAW.",
            "C’est la contrepartie d’ENTRÉE de NOTE-OUT. Sans rien de branché, silence déterministe.",
            ""}},
        {"FILTER", {
            "Filtre multimode résonant — LP/BP/HP, la résonance allant jusqu’à l’auto-oscillation (il devient un sinus).",
            "Retire de l’énergie à un son riche (soustractif) ; WASP distord en chemin, LPG referme avec un vactrol.",
            "ENVELOPPE → cutoff_mod : le « wah » classique. RES près du maximum + cutoff bas = une voix de sinus accordable."}},
        {"FORMANT", {
            "Banc de 5 passe-bande parallèles — les résonances des voyelles ; VOWEL fait le morphing A→E→I→O→U. VOCODER>0 + le jack MOD = un vocodeur à 5 bandes (les bandes suivent l’enveloppe du modulateur au lieu de la table de voyelles).",
            "Le modèle source-filtre de Fant ; en mode vocodeur, le canal de Dudley (1938).",
            "Sur du bruit ou des impulsions : parole synthétique. Sur un accord : un chœur. Voix dans MOD + scie dans IN + VOCODER=1 : le synthé « parle ». Pour une parole intelligible à large bande, le VOCODER dédié."}},
        {"VOCODER", {
            "Vocodeur à N bandes (4–20) — l’énergie du MODULATEUR par bande commande le gain de cette même bande dans la PORTEUSE : la porteuse « parle » le modulateur. Homer Dudley, 1938.",
            "FORMANT a un mode vocodeur à 5 bandes (vocalique) ; celui-ci est le dédié, à large bande (parole intelligible). SIBIL laisse passer les fricatives ; FREEZE = un pad parlé infini ; SHIFT = décalage de formants.",
            "Voix dans MOD + scie ou pad dans CAR + BANDS=16 = le classique. Sans CAR, la scie interne s’accorde par PIT."}},
        {"RESONATOR", {
            "Banc de 24 modes au plus ACCORDÉS sur une série, excité par un signal EXTERNE (vous frappez avec ce que vous voulez). Rings/Elements en mode résonateur.",
            "MATTER est une voix fermée (son propre exciteur) ; ici vous apportez l’excitation. Les 3 sorties LOW/MID/HIGH se CROISENT quand vous balayez TILT — la relation entre elles est le processus (Three Sisters).",
            "DRUM → IN (un marimba joué par la grosse caisse) ; TRIGSEQ → STRK ; RESONATOR.low et .high vers des destinations différentes."}},
        {"WASP", {
            "Filtre-distorsion — le caractère sale et criard de l’EDP Wasp ; la non-linéarité est DANS le chemin du filtre.",
            "",
            ""}},
        {"LPG", {
            "Low-pass gate — filtre + VCA en une seule commande, avec l’asymétrie du vactrol (attaque rapide, queue lente). Le « bongo » Buchla.",
            "",
            "Un ping avec un trigger court : le LPG donne le corps et la décroissance d’un seul geste."}},
        {"VCA", {
            "Amplificateur commandé en tension — le volume/niveau comme CV ; réponse linéaire ou exponentielle.",
            "",
            ""}},
        {"ARP", {
            "Arpégiateur — il parcourt les notes d’un accord sur l’horloge : les 10 formes du CHORD, renversement, jusqu’à 4 octaves, 8 chemins (monte, descend, aller-retour, aléatoire, mélangé, diverger, converger).",
            "Horloge interne quand CLK est libre : il sonne au chargement. Écarts Rasgo : diverger/converger, SKIP semé (pauses) et une ROOT qui accepte la tonique du HARMONY.",
            "ARP → PITCH d’un OSC + GATE → ENVELOPE → VCA ; HARMONY.root → ROOT : une progression arpégée qui avance seule."}},
        {"CELL", {
            "Automate cellulaire comme séquenceur — une ligne de cellules vivantes/mortes renaît à chaque impulsion selon une règle (0–255) ; la tête lit des gates et des notes.",
            "Règles élémentaires de Wolfram (1983), ligne circulaire. Écarts Rasgo : MUT (mutation semée), la ligne qui meurt renaît d’elle-même (EOS), RULE par CV. Horloge interne : il sonne au chargement.",
            "CELL → PITCH d’un OSC + GATE → ENVELOPE ; DENS → CUT d’un FILTER : le filtre s’ouvre quand la ligne se remplit."}},
        {"MARKOV", {
            "Chaîne de Markov qui apprend et improvise — elle compte les transitions entre les notes qu’elle entend (12 classes de hauteur) et joue en tirant la suivante parmi les transitions de l’actuelle.",
            "Premier ordre, l’idée de l’Illiac Suite (Hiller et Isaacson, 1957) et de Xenakis. Écarts Rasgo : TEMP (de répéter à inventer), SURP (à quel point la note était rare) et MEM (oublier). Sans rien de branché, elle marche sur une pentatonique : elle sonne au chargement.",
            "PHRASE (ou SIGNAL-IN → SCOPE) → LRN.P/LRN.G ; MARKOV → un second OSC : une voix qui improvise avec le vocabulaire de la première."}},
        {"COHERENCE", {
            "L’ordre qui se rompt — écoute une ligne de hauteurs, mesure à quel point elle est prévisible (entropie de Shannon des dernières notes) et, quand elle reste trop ordonnée trop longtemps, elle rompt : une impulsion en COLLAPSE.",
            "Renverse l’idée que la rupture vient du chaos : l’ordre extrême rompt aussi. Shannon (1948), l’attente selon Huron ; concept du Rasgo Synth Studio. La rupture laisse une cicatrice : la fenêtre oublie sa moitié la plus ancienne et la pression se repose.",
            "QUANTIZER.PTCH/GATE → COHERENCE ; COL → RST du SEQUENCE (une ligne qui se répète trop se refait) ; PRES → CUTOFF d’un FILTER : on entend la tension monter."}},
        {"LADDER", {
            "Le filtre du grave — une échelle à quatre pôles (Moog) avec la résonance comme rétroaction ; DIODE couple les échelons jusqu’à l’échelle à diodes (acide). Saturation dans la boucle, à 2×.",
            "Discrétisation sans retard dans la boucle (Zavalishin). Écarts RASGO : le pic reste accordé sur CUT quel que soit DIODE, RESO 1 est le seuil propre à chaque échelle, et COMP rend le grave exactement.",
            "OSC (SAW) → LADDER → VCA ; ENVELOPE → FC ; RESO 0,7, COMP 1 : la basse soustractive qui s’épaissit sans disparaître. Avec RESO 1 et une note sur FC, l’échelle chante seule."}},
        {"ACCENT", {
            "Le champ d’accent — plusieurs causes (mètre, saut, apex, accent externe, agogique, syncope) sommées en une seule emphase, livrée à plusieurs sorties à la fois : volume, brillance, articulation et l’empilement de la 303.",
            "L’accent comme geste, non comme volume (Lerdahl & Jackendoff ; Drake & Palmer). Héritage et rotation de l’Antitotem ; un champ pour plusieurs destinations, de l’Aquorbium ; la suppression évite que tout soit accent.",
            "SEQUENCE → QUANTIZER → OSC → LADDER → VCA ; GATE et PTCH → ACCENT ; VCA → CV du VCA, SWP → FC du LADDER, DEC → TIME de l’ENVELOPE : la ligne gagne un phrasé et la basse acide l’accent qui monte."}},
        {"BLEFE", {
            "Le jeu du signal — chaque déclenchement devient un signal qui sonne toujours pareil, vérité ou bluff ; la vérité se confirme après une fenêtre, le bluff non. La confiance bouge, et la trahison (une fois la confiance construite) fait que la réponse se refuse.",
            "Concept du BluffSignal du Rasgo Synth Studio : un bluff, c’est information incomplète + attente + risque — un nombre aléatoire n’a pas d’intention, le bluff a une intention perçue. RST est le pardon.",
            "CLOCK → BLEFE (IN) ; SIG → GATE d’une ENVELOPE (le signal) ; CONF → un second son (la confirmation) ; RESP → le GATE de l’ENVELOPE d’une autre voix : elle répond tant qu’elle a confiance et se tait après la trahison."}},
        {"APOCRIFO", {
            "Le patch cite son propre passé — il garde jusqu’à 60 s de ce qui passe et, par déclenchement ou hasard, rend un passage lointain : corrodé et à l’envers, en coupe de montage nette, ou une parenthèse qui bégaie le présent.",
            "Concepts du Rasgo Synth Studio (ApocryphalTear, MontageEditCut, ParenthesisGlitch) : la déchirure du temps — la pièce s’interrompt avec un souvenir d’elle-même.",
            "MIXER (L+R) → APOCRIFO → MASTER ; PROB 0,3, MODE CORRODÉ : de temps en temps, la pièce d’il y a 30 s déchire le présent."}},
        {"TAP", {
            "Le tempo frappé par qui joue — trois frappes ou plus fixent le tempo (la médiane) et l’horloge continue seule ; la première frappe est le « un ».",
            "Concept du tap tempo du Maravi : le tempo défini par le musicien ; un comptage irrégulier est refusé au lieu d’inventer un tempo.",
            "SIGNAL-IN → SCOPE (ONS) → TAP ; CLK → EXT du CLOCK ; UM → RST du SEQUENCE : le patch entre dans votre pulsation et votre « un »."}},
        {"FRONTEIRA", {
            "Là où commence l’idée de qui joue — mesure saut, intervalle entre attaques et silence note à note, et marque le début de chaque cellule mélodique ; le silence ferme la phrase.",
            "LBDM de Cambouropoulos (2001), d’après les règles de groupement de Lerdahl & Jackendoff ; concept du Maravi. Une note de latence, dite.",
            "SIGNAL-IN → SCOPE : PIT → PTCH, ONS → GATE ; FRONT → FRASE du MIXER (mode GESTE) : chaque idée nouvelle change la scène."}},
        {"VERSUS", {
            "Le seuil comme événement — mélange deux signaux avec le zéro au centre (additionner, opposer, annuler) et transforme leur relation en un gate avec hystérésis.",
            "Principes du mélangeur polarisant (phono) et du mélangeur-comparateur (R. Brewster), lus dans les archives de l’Antitotem : le comparateur transforme une relation continue en événement.",
            "Deux FUNCTION lents sur A et B ; COMP → GATE d’une ENVELOPE ; CRUZ → DRUM : deux LFO qui se croisent deviennent un rythme."}},
        {"EPICYCLE", {
            "Des cercles dans des cercles — une série de Fourier dessinée : peu de cercles et lent, geste et rythme (X, Y, rayon, angle) ; beaucoup et à vitesse audio, timbre.",
            "Du Batruc (épicycles de Fourier). Fibonacci dans les rayons ou dans les vitesses sont des choix différents, nommés — la règle du Batruc.",
            "EPICYCLE (X) → FC d’un FILTER, (Y) → PAN d’un canal du MIXER, (GT) → une ENVELOPE : le dessin bouge timbre, place et rythme."}},
        {"POLYGON", {
            "Des polygones inscrits dans un cycle — jusqu’à 4 couches de N sommets, tournées par phase : la polymétrie comme figure, avec coïncidences et réalignement.",
            "La géométrie rythmique du Batruc en module : trois contre deux, cinq contre quatre — et le gate de quand ils tombent ensemble.",
            "POLYGON N1 3, N2 2 : G1 → DRUM, G2 → un autre DRUM, COINC → l’accent ; EOS → RST d’un SEQUENCE."}},
        {"VIA", {
            "Le câble avec matière — sept portes (résistance, diode, condensateur, impulsion, transistor, reflux, haut-parleur) pour n’importe quel câble ; les ouvertes font la moyenne.",
            "Les PORTES de l’Antitotem (code de l’auteur), portées à n’importe quel câble du patch — l’étape suivante que l’auteur avait lui-même notée.",
            "LFO → VIA (CAP + REFLUX) → FC d’un FILTER : la modulation gagne une mémoire et revient altérée."}},
        {"RELATE", {
            "Les actes entre deux voix — ombre, hoquet, contagion, frottement et anneau : les voix ressortent transformées par leur relation.",
            "Concepts de l’Asterismus et de l’Antitotem : jouer ensemble n’est pas jouer à l’unisson. ENC dit combien les deux se rencontrent.",
            "Deux voix → RELATE (HOQUET) → MIXER : l’une cède quand l’autre sonne."}},
        {"CUTUP", {
            "La découpe du Navalha sur le son en direct — STUT, BURST, MICRO et GAP sur les derniers temps de l’horloge, avec des bords sans clic.",
            "Les chiffres du FragmentGesture du Navalha 2 (Glerm Soares / Lúcio Araújo) : 4 répétitions entre 14 et 160 ms, 8 tranches tirées d’un sac mélangé entre 18 et 72 ms.",
            "MIXER → CUT-UP → MASTER ; CLOCK → CLK ; PROB 0,2 : de temps en temps le son bégaie ou se mélange en mesure."}},
        {"BUDGET", {
            "Le budget d’événements — quatre voix se partagent un plafond d’événements par cycle : elles rivalisent (premier arrivé, premier servi) ou coopèrent (qui a beaucoup parlé cède).",
            "L’écologie de l’Aquorbium vue du côté du temps.",
            "Les gates de trois voix → BUDGET (PLAFOND 6, COOPÈRE) → leurs ENVELOPE : la texture ne dépasse jamais 6 notes par cycle."}},
        {"INTERPRET", {
            "L’interprète — il reçoit les notes de n’importe quel séquenceur et rend la note JOUÉE : glissando, dépassement, vibrato progressif, articulation selon le contexte, souffle et brillance ; avec trois axes de caractère.",
            "Du MelodicInterpreter de l’Antitotem (code de l’auteur) — là-bas l’interprète génère les notes ; ici il interprète celles qui arrivent.",
            "SEQUENCE → QUANTIZER → INTERPRET (PTCH, GATE) ; PTCH → OSC ; AMP → VCA ; BRT → FC d’un FILTER : la ligne se met à être jouée."}},
        {"SUPPLY", {
            "L’alimentation variable, avec câbles — l’ÉNERGIE du patch : la charge (le son) fait baisser le rail, et avec un rail bas les voix se désaccordent.",
            "L’ÉNERGIE de l’Antitotem : une interprétation musicale sûre, pas un modèle électrique. Elle n’agit que là où il y a un câble (décision de l’auteur : un module avec câbles, pas un bus).",
            "MIXER (L+R) → SUPPLY (CHARGE) ; RAIL → CV d’un VCA ; D1 → 1V/O d’un OSC, D2 → d’un autre : quand le patch joue fort, il faiblit et se désaccorde."}},
        {"PRESSURE", {
            "Un gaz dans une boîte — des particules en ligne droite qui rebondissent sur les parois : chaque choc sur le piston est un gate, et la pression devient CV ; comprimer chauffe.",
            "Idée de l’auteur (« pression / gaz ») ; théorie cinétique de Maxwell et Boltzmann. Concept lu dans Sapphire Nucleus (GPL), aucun code copié. ATTR fait condenser le gaz réel ; HEAT donne un éclat de chaleur.",
            "PRESSURE N 6 : HIT → DRUM (un rythme de chocs) ; PRES → FC d’un FILTER ; un LFO lent dans VOL : le piston comprime et le rythme accélère."}},
        {"ELASTIC", {
            "Masses et ressorts — une chaîne élastique que le son fait vibrer : des modes inharmoniques, de plus en plus serrés dans l’aigu ; STRCH durcit le ressort et le son se tord.",
            "Idée de l’auteur (« élastiques ») ; une corde discrète, ω_n = 2ω₀·sin(nπ/2(N+1)). Concept lu dans Sapphire Elastika (GPL), aucun code copié. PLUK pince la chaîne : le module sonne seul.",
            "NOISE bref → ELASTIC TUNE 120, DAMP 0,2 : un gong de caoutchouc ; CLOCK → PLUK : une basse d’élastique ; STRCH haut avec un DRUM en entrée."}},
        {"REFRACT", {
            "Un rayon lumineux traversant quatre couches — la loi de Snell : l’angle dans chaque couche sort en CV, et la réflexion totale (l’éclat du diamant, la fibre optique) donne une impulsion.",
            "Idée optique approuvée par l’auteur ; Ibn Sahl (984), Snell (1621), Descartes (1637). Territoire propre au Rasgo : le Cardinal n’a pas d’optique. SHIM est le mirage : le tremblement allume et éteint la réflexion totale.",
            "REFRACT N1 1,5, RANGE 75 : TIR → DRUM (une impulsion à chaque passage par l’angle critique) ; A2 → FC d’un FILTER ; SHIM 0,6 pour un rythme de mirage."}},
        {"INTERFERENCE", {
            "Franges d’interférence — l’expérience de Young : des sources cohérentes s’ajoutent et s’annulent ; chaque frange claire et chaque sombre donne une impulsion, et la troisième source crée le moiré.",
            "Idée optique approuvée par l’auteur ; Thomas Young (1801). Territoire propre au Rasgo : le Cardinal n’a pas d’optique. COHER est la cohérence partielle : le laser devient lampe et les franges s’effacent en brume.",
            "INTERFERENCE SPEED 4, THIRD 0,8 : FRNG → DRUM (un rythme qui se groupe et disparaît) ; MOIRE → niveau d’un VCA ; SPEED 220 et INT dans le MIXER : un timbre de franges."}},
        {"LENS", {
            "Mise au point et flou — un objectif photo pour le son : la bande mise au point reste nette, les autres se brouillent dans le temps ; DEPTH est la profondeur de champ.",
            "Idée optique approuvée par l’auteur. Huit bandes et des diffuseurs de Schroeder ; avec BLUR 0 l’objectif est transparent, échantillon par échantillon. Territoire propre au Rasgo. Le flou ouvre la stéréo, comme le bokeh.",
            "DRUM → LENS FOCUS 2000, DEPTH 1,5 : seul le claquement reste net, le corps se brouille ; un LFO lent dans FOC : l’objectif cherche la mise au point."}},
        {"TAPE", {
            "La bande magnétique — saturation, la tête qui assombrit l’aigu et épaissit le grave, pleurage, scintillement et souffle ; WEAR use et froisse la bande.",
            "La musique concrète sur bande (Schaeffer, Henry, Bebe et Louis Barron, Daphne Oram). Saturation du Rasgo Synth Studio (`TapeSaturator`, même auteur) ; concept aussi dans ChowTape (GPL), aucun code copié. DROP signale chaque panne.",
            "MIXER → TAPE DRIVE 0,6, SPEED 0 → MASTER : tout le patch sur bande lente ; WEAR 0,5 et DROP → SH : la panne devient un événement."}},
        {"PREDATOR", {
            "Prédateur et proie — les équations de Lotka et Volterra : deux populations en orbite fermée deviennent CV ; captures et fuites deviennent impulsions ; le canon de la proie se resserre jusqu’à la strette.",
            "De l’Aquorbium (`PopulationCycles`, même auteur, copié et adapté : en logarithmes, Euler symplectique) et de son directeur écologique. CTCH entre aussi : le patch chasse. WILD est l’environnement qui pousse.",
            "PREDATOR CYCLE 40 : PREY → FC d’un FILTER, PRED → niveau d’un VCA ; CTCH → DRUM ; CANON → PTCH d’une seconde voix (le canon qui se resserre)."}},
        {"SWARM", {
            "Le banc — six horloges qui s’écoutent (Kuramoto) : COHES va des voix dispersées (hétérophonie) au banc soudé (homorythmie) ; SYNC dit à quel point elles sont ensemble.",
            "Du chœur de phases de l’Aquorbium (`ChorusPhase`, même auteur) et du banc soudé/dispersé de Blackwell et Bentley (2002). SCAR est la frayeur qui disperse ; LEAD est un meneur externe.",
            "SWARM COHES 0,5 : G1–G4 → quatre DRUM (le banc se forme et se défait) ; SYNC → niveau d’un VCA ; un déclencheur rare dans SCAR."}},
        {"ECLIPSE", {
            "Deux cycles qui ne s’alignent que parfois — les mois synodique et draconitique de la Lune : des éclipses seulement quand la nouvelle ou la pleine lune tombe près d’un nœud ; la séquence revient après 223 mois (le Saros).",
            "Le ciel de l’Asterismus (les mois réels et la limite de 0,051 qu’il a validée : 45–46 éclipses par Saros, 98 % reviennent). SYN et DRAC changent les mois : d’autres ciels, d’autres polyrythmes.",
            "ECLIPSE SPEED 30 : NEW → DRUM (la pulsation du mois), SUN et MOON → deux événements rares (un accord, un silence) ; ALIGN → niveau d’une voix qui annonce la saison."}},
        {"SEASON", {
            "Jour, nuit et saison — la hauteur du Soleil par l’astronomie réelle (déclinaison, latitude) : le jour, le lever, le coucher, le mode et le tempo de chaque saison ; une forme longue pour le patch.",
            "De l’Aquorbium (jour, nuit et saison choisissent le mode et le tempo), avec la formule de la hauteur du Soleil. HEMI inverse les saisons pour le sud.",
            "SEASON DAY 60, YEAR 16 : SCL → SCL du QUANTIZER (le mode change avec la saison) ; TEMPO → BPM d’un CLOCK (par câble) ; DAWN → un déclencheur qui réveille une voix."}},
        {"GENDYN", {
            "La synthèse stochastique dynamique de Xenakis — l’onde est un polygone dont les points errent au hasard, réfléchis aux barrières : un son qui ne se répète jamais et ne s’échappe jamais.",
            "Iannis Xenakis (Formalized Music ; GENDY3, 1991). Copié et adapté du Rasgo Synth Studio (`GendynOscillator`, même auteur). FREQ et BAND tiennent la hauteur ; FRZ fige l’onde.",
            "GENDYN FREQ 110, BAND 0,1, DIST 2 → FILTER → VCA : une basse qui respire ; BAND 1 et AMP 1 : la masse de bruit de Xenakis ; un gate dans FRZ fige l’instant."}},
        {"RUNGLER", {
            "Le cœur du Benjolin — deux oscillateurs et un registre de 8 bits qui se nourrissent : les trois derniers bits deviennent 8 marches qui modulent les deux oscillateurs ; entre le motif qui se répète et le chaos.",
            "Rob Hordijk (Benjolin, Blippoo Box) ; le Rasgo Synth Studio a un Rungler (même auteur), refait ici selon le dessin de Hordijk (trois bits, comparateur, interrupteur de boucle). Concept public, aucun code de clone.",
            "RUNGLER FRQA 8, FRQB 230 : RUNG → QUANTIZER → OSC (une mélodie qui pense toute seule) ; PWM → FILTER → VCA (le Benjolin) ; LOOP au maximum fige le motif."}},
        {"POLY-IN", {
            "Le MIDI polyphonique sur jusqu’à 4 voix — chaque voix avec hauteur, gate et vélocité ; avec 4 OSC et 4 ENVELOPE, le clavier ou la DAW joue des accords.",
            "SIGNAL-IN est une seule voix (et l’audio extérieur) ; POLY-IN répartit les notes : ROTA, MESMA ou ALTURA. Il vole la voix la plus ancienne et tient avec la pédale.",
            "ON allumé ; P1 → OSC 1V/O et G1 → ENVELOPE GATE ; de même avec des copies de l’OSC et de l’ENVELOPE pour les voix 2, 3 et 4."}},
        {"SUM", {
            "Somme de signaux — quatre entrées avec atténuverteur, offset, la somme, la somme inversée et la moyenne ; pour réunir des CV ou de l’audio sur une seule entrée.",
            "Dans le Modular chaque entrée accepte un seul câble ; SUM est l’endroit où l’on réunit : deux LFO sur un cutoff, une enveloppe et une DRIFT sur le même bouton. MULT copie ; SUM réunit.",
            "FUNCTION BI → IN1 et DRIFT → IN2 ; SUM → le cutoff d’un FILTER : le filtre bouge avec les deux à la fois."}},
        {"FORM", {
            "La dynamique de la forme — un mixeur qui dirige : quatre couches passent par l’arc de la pièce (introduction, montée, climax, chute, coda) et ressortent avec crescendo, diminuendo, respiration et morendo.",
            "Une forme ne s’entend que si toutes les couches la suivent : les couches passent par FORM, et la tension (TENS) va au filtre, à la densité et à TEMPO. Le gain ne dépasse jamais 0 dB.",
            "Quatre voix → IN1–IN4 → MIX → MIXER ; TENS → cutoff d’un FILTER ; SECT → SECT de TEMPO ; END → CODA de TEMPO."}},
        {"TEMPO", {
            "Le tempo qui respire — donne à CLOCK un tempo qui bouge : saut aux changements de section, accelerando vers le climax, arche de phrase, rubato qui rend le temps, fermata et ritardando final.",
            "Il sort en RATE, qui va au RATE de CLOCK. Seul, il respire déjà (arche et rubato) ; avec FORM, il suit la même forme. Un ressort relie tout, sans saut.",
            "TEMPO RATE → CLOCK RATE ; CLOCK CLK → TEMPO CLK ; FORM TENS → TEMPO TENS ; FORM END → TEMPO CODA."}},
        {"VOLTA", {
            "La boucle qui revient — le frère réversible de TURING : la séquence de base n’est jamais réécrite ; MUT transforme et ERODE fait taire des pas dans un ordre fixe, et revenir sur le bouton rend la boucle exacte.",
            "TURING réécrit sa propre boucle et ce qui change se perd ; VOLTA transforme par-dessus une base qui reste. MEM protège des pas ; seul NEW change la base.",
            "CLOCK CLK → VOLTA CLK ; CV → QUANTIZER → OSC ; PULSE → ENVELOPE. Montez et descendez MUT : la mélodie varie et revient."}},
        {"MAGNET", {
            "Une grille d’aimants — le modèle d’Ising : 8×8 aimants qui veulent s’aligner et que la température agite ; près de la température critique, des domaines de toutes tailles apparaissent et disparaissent.",
            "Idée de l’auteur (« aimants ») ; Ising (1925), Onsager (1944), Metropolis (1953). Concept lu dans CVfunk Magnets (MIT), aucun code copié. QUENCH chauffe tout d’un coup.",
            "MAGNET TEMP 2,3 : GT → ENVELOPE (rythme au bord du chaos) ; MAG → FC d’un FILTER ; FLIP → niveau d’un bruit."}},
        {"ORBIT", {
            "Des planètes en gravité — un soleil et 2 ou 3 planètes selon la loi de Newton : positions en CV, conjonctions et périhélies en impulsions ; avec MASS haute, les orbites deviennent chaotiques.",
            "La physique du ciel de l’Asterismus (leapfrog symplectique : l’énergie ne dérive pas) ; concept d’AlgoritmArte Planetz (GPL), aucun code copié. Le temps-lumière retarde la conjonction.",
            "ORBIT (X1, Y1) → PAN et FC ; CONJ → un DRUM ; PERI → le gate d’une note : le ciel joue lentement."}},
        {"KEY", {
            "La tonalité de qui joue — écoute une ligne de hauteurs et estime la tonalité (tonique, majeur ou mineur) avec les profils de Krumhansl et Kessler, les notes longues pesant davantage.",
            "Krumhansl et Kessler (1982) ; la pondération par la durée vient du Maravi. Causal, en direct : la tonalité ne change que quand une autre gagne pendant STAB notes d’affilée, et CERT dit quand elle est ambiguë.",
            "SIGNAL-IN → SCOPE : PIT → PTCH, ONS → GATE ; KEY : ROOT → ROOT et SCL → SCL du QUANTIZER — le patch joue dans la tonalité de qui chante."}},
        {"BOUNCE", {
            "Balles qui rebondissent — jusqu’à 3 balles tombent sous la gravité et perdent de l’énergie à chaque rebond : des gates qui accélèrent d’eux-mêmes, un accent qui baisse et la hauteur de chaque balle en CV.",
            "Chute libre et collision partiellement élastique (physique de manuel). Écarts Rasgo : WIND (chaque rebond varie, semé) et AUTO (les balles arrêtées sont relâchées — il joue pour toujours).",
            "BOUNCE.GT → DRUM ; ACC → le niveau du DRUM : le rebond qui accélère et s’éteint. H1 → PITCH d’un OSC : la hauteur de la balle devient mélodie."}},
        {"SPRING", {
            "Réverbération à ressort — le son de la cuve d’un ampli : l’impulsion devient un chirp (les graves après les aigus) qui se répète à chaque aller-retour dans le ressort.",
            "Boucle à retard, cascade de passe-tout étirés et passe-bas (Välimäki, Parker et Abel, 2010) ; deux ressorts de longueurs différentes. Écarts Rasgo : KICK (secouer la cuve) et TENS par CV (le ressort gémit).",
            "Une guitare dans SIGNAL-IN → SPRING ; une CLOCK lente → KICK : la cuve claque de temps en temps. Un LFO lent → TENS : le ressort se désaccorde."}},
        {"MOUSSE", {
            "Déformation d’un matériau mou — une mousse qui s’enfonce sous le coup (une partie tout de suite, une partie lentement) et revient sans hâte : une enveloppe « molle » qui répond à ce qui la frappe.",
            "Le solide linéaire standard de la viscoélasticité (ressort + fluide). Écarts Rasgo : FATIGUE (des coups répétés ramollissent la mousse) et la touche autonome semée quand HIT est libre.",
            "DRUM.trig → HIT ; DEPTH → CUT d’un FILTER : chaque frappe enfonce la brillance, qui revient lentement. PRESS ← ENV du DYNAMICS : le mixage posé sur la mousse."}},
        {"PENDULUM", {
            "Pendule double — un pendule suspendu à un autre : avec peu d’énergie il oscille presque régulièrement ; avec beaucoup, le bras du bas fait des tours et le mouvement devient chaos.",
            "Équations de Lagrange intégrées par Runge-Kutta d’ordre 4 (énergie conservée sans frottement). Sorties : les positions des deux extrémités, CROSS (le rythme du balancement) et FLIP (le signe du chaos). Écarts Rasgo : AUTO (ne s’arrête jamais) et KICK.",
            "X2 → PITCH d’un OSC via QUANTIZER, CROSS → ENVELOPE : une mélodie qui se balance et parfois s’affole. FLIP → KICK du SPRING."}},
        {"PRISM", {
            "Le son à travers un prisme — il sépare l’entrée en 6 couleurs (bandes), retarde chacune selon son « indice de réfraction » et ouvre les couleurs en éventail stéréo : un arc-en-ciel dans le temps et l’espace.",
            "Bandes de 120 Hz à 11 kHz ; dispersion normale (aigus plus lents, comme dans le verre) ou anormale (graves). Écarts Rasgo : la dispersion anormale et le FEEDBACK par couleur (des échos qui se séparent en couleurs).",
            "Une voix percussive → PRISM, CURVE +1, DISP 200 ms : chaque coup se défait du grave à l’aigu. Un LFO lent → DISP : l’arc-en-ciel respire."}},
        {"DYNAMICS", {
            "Compresseur et gate avec sidechain — il baisse ce qui passe le seuil (ou ferme ce qui reste en dessous) et rend ce qu’il entend comme signal : ENV (le niveau) et GR (de combien il baisse).",
            "Détecteur de crête ou RMS → courbe en dB avec genou → attaque/relâchement sur le gain → GAIN (Giannoulis, Massberg et Reiss, 2012). Écarts Rasgo : ENV/GR comme modulation, BRTH (le relâchement suit les coups) et DRIFT (chaque coup varie, semé).",
            "DRUM → SIDE et une nappe → IN : la nappe respire avec la grosse caisse. Sans IN, seulement SIDE : ENV et GR deviennent un suiveur d’enveloppe de n’importe quel signal."}},
        {"VCA4", {
            "Banc de 4 VCA plus un mélangeur sommé (MIX). `VCA` (#20) est double ; celui-ci est le banc pour un grand patch — Mutable Veils / Intellijel Quad VCA.",
            "La CURVE linéaire/exp est PARTAGÉE. Chaque canal : LVL + CV atténuversée (sommée au port). MIXG donne le gain de la somme.",
            "Les 3 sorties low/mid/high du RESONATOR/FILTER dans 3 canaux + une enveloppe sur chaque CV = un spectre qui bouge ; MIX rassemble le tout."}},
        {"SHAPE", {
            "Waveshaper — replie/sature/redresse la forme d’onde pour créer des harmoniques ; de la chaleur subtile à la destruction.",
            "",
            ""}},
        {"SHIFTER", {
            "Décaleur de fréquence — déplace le spectre ENTIER de tant de Hz (pas d’un rapport). Les partiels cessent d’être harmoniques → métallique, de cloche. BLU : sorties `up` (+Δf) et `down` (−Δf).",
            "Le ring-mod de SHAPE donne LES DEUX bandes symétriques ; le SHIFTER n’en donne qu’une par sortie. FEEDBACK = la sortie décalée de nouveau à chaque tour : une traîne qui monte. Frequency shifter Bode/Moog.",
            "SHIFT ~8 Hz = une phase qui ne se referme jamais ; grand SHIFT + FEEDBACK = la trace qui monte après chaque attaque ; `up`/`down` vers des destinations différentes."}},
        {"CRUSH", {
            "Destructeur lo-fi / décimateur — la saleté NUMÉRIQUE : réduction de fréquence d’échantillonnage (aliasing), de bits, débordement qui s’enroule, glitch (dropout/bloqué/bégaiement) et gigue d’horloge.",
            "C’est ici qu’habite le verbe DAMAGE. SHAPE/WASP distordent de façon ANALOGIQUE (fold, tanh) ; ici c’est de la quantification, du débordement d’entier, une mauvaise connexion. Tout est semé → dommage reproductible.",
            "ENVELOPPE → BITS (la résolution tombe dans la queue) ; LFO → RATE ; sans IN + MIX=1 = une source de bruit lo-fi."}},
        {"PARAMETRIC", {
            "Égaliseur paramétrique — bandes en cloche et en plateau pour sculpter le spectre chirurgicalement, sans résonance de filtre.",
            "",
            ""}},
        {"GLIDE", {
            "Portamento/slew — glisse entre les valeurs au lieu de sauter ; temps séparé pour la montée et la descente, mode constant ou proportionnel.",
            "",
            ""}},
        {"CONTROL", {
            "Utilitaires de CV continue — atténuverseur, décalage, redressement en interpolation, slew. Le couteau de poche du signal de commande.",
            "",
            ""}},
        {"ENVELOPE", {
            "Générateur d’enveloppe — AD/ADSR/AR et boucles ; la forme de l’amplitude (ou de n’importe quelle CV) dans le temps, déclenchée par un gate.",
            "",
            "ENVELOPPE → VCA + ENVELOPPE → cutoff : le contour du son."}},
        {"FUNCTION", {
            "Générateur de fonction à la Maths — rampe/enveloppe/LFO déformable avec sorties dérivées ; il somme, intègre, déclenche.",
            "C’est une enveloppe ET un LFO ET un slew, tout dans la courbe. DRIFT est une marche lente ; CHAOS est vraiment chaotique.",
            ""}},
        {"STAGES", {
            "Générateur de N segments configurables (2–8) dont la FONCTION ÉMERGE de la façon dont ils s’enchaînent : rampes → enveloppe/LFO, marches → une séquence de CV. Mutable Stages / Rossum Control Forge.",
            "FUNCTION est UNE rampe ; STAGES est la forme COMPOSÉE, sculptée par CONTOUR/TILT/HOLD (un générateur, pas un éditeur). HOLD=0 glisse (env), HOLD=1 saute (séq) ; LOOP tourne ↔ déclenche.",
            "STAGES → FILTER.cutoff ; CLOCK → GATE (loop off) = une enveloppe ; STAGES.step → ENVELOPE.gate les enchaîne."}},
        {"DRIFT", {
            "Champ de dérive organique — plusieurs CV corrélées qui errent lentement (à l’échelle des minutes), avec inertie et ancrage à des repères enregistrés.",
            "Il donne de la VIE sans direction — rien ne reste immobile. Déterministe (semé).",
            ""}},
        {"CHAOS", {
            "Champ chaotique à double puits — une EDO déterministe qui se pose dans un puits, oscille entre deux, ou « chasse » de façon imprévisible.",
            "Vraiment chaotique, ni pseudo-aléatoire (DECISION/TURING) ni marche filtrée (DRIFT).",
            ""}},
        {"SH", {
            "Sample & hold double — retient une valeur sur une impulsion ; 2 canaux avec CORRELATION (jumeaux ↔ miroir ↔ indépendants) et slew.",
            "",
            "CLOCK → SH · out1 → pitch · out2 → cutoff : une mélodie et un timbre qui « vont ensemble »."}},
        {"CLOCK", {
            "Horloge maîtresse euclidienne — une impulsion avec divisions, remplissage euclidien, swing et dérive ; le battement de tout le patch.",
            "",
            "CLOCK → tout ce qui a un gate ou un trigger. FILL répartit les impulsions dans la mesure (les motifs de Toussaint)."}},
        {"LOGIC", {
            "Logique d’horloge — divise/multiplie, AND/OR/XOR de gates, retard ; elle recombine le TEMPS.",
            "Le pendant d’ABACUS (qui fait l’arithmétique de CV). Ici, uniquement gates et triggers.",
            ""}},
        {"TURING", {
            "Registre à décalage aléatoire (Turing Machine) — une boucle de bits que LOCK retient et que MUT rebat ; mélodie/rythme qui se répète avec variation.",
            "",
            ""}},
        {"SEQUENCE", {
            "Séquenceur à 8 pas — curseurs de hauteur + direction (avant/arrière/ping-pong/aléatoire/brownien), avec un gate par pas.",
            "",
            "Les curseurs sont la partition — la Motion Engine y touche à peine. Utilisez CHANGER/ÉVOLUE pour rebattre exprès."}},
        {"TRIGSEQ", {
            "Séquenceur de TRIGGERS — 4 pistes de densité euclidienne avec chaos/ratchet/fill/swing ; la percussion générative.",
            "",
            ""}},
        {"QUANTIZER", {
            "Quantificateur de gamme — cale une CV sur les degrés d’une gamme et d’une tonique ; slew et hystérésis pour qu’elle ne tremble pas à la frontière.",
            "",
            "SH/TURING/DRIFT → QUANTIZER → pitch : une marche aléatoire devient une mélodie dans la gamme."}},
        {"HARMONY", {
            "Harmoniseur — d’une seule note il engendre des intervalles et des accords cohérents avec une tonalité et une conduite des voix.",
            "",
            ""}},
        {"ABACUS", {
            "Arithmétique de CV — addition/soustraction/multiplication/modulo et AND/OR/XOR bit à bit entre deux signaux, plus un compteur binaire dont les bits deviennent du rythme (Numeric Repetitor).",
            "Le pendant de LOGIC (qui recombine le temps). Seul, le compteur joue déjà une séquence et un rythme.",
            ""}},
        {"DECISION", {
            "Source de hasard STRUCTURÉ, à la Marbles — distribution (bias/spread/shape), déjà-vu (répète le motif), steps et slew ; elle fait des CV et des gates avec une « intention ».",
            "",
            ""}},
        {"BOXCAR", {
            "Moyenneur à porte (boxcar averager) — une fenêtre échantillonne un point de la période, et la moyenne de N captures révèle le signal dans le bruit ; SCAN reconstruit l’onde ; GEIG = gates de Poisson.",
            "C’est le SCOPE à l’envers : il mesure pour CONSTRUIRE une onde. mode 0 = S&H fenêtré, 1 = reconstruit, 2 = relit son propre tampon comme oscillateur.",
            "Du bruit plus un ton faible synchronisé au TRIG, mode 1, SCAN élevé : le ton « se dessine » au fil des secondes."}},
        {"SWITCH", {
            "Commutateur/routeur — N entrées → 1 sortie (ou 1 → N), par pas d’horloge, CV ou au hasard ; il séquence des SOURCES au lieu de notes.",
            "",
            ""}},
        {"MATRIX", {
            "Matrice de routage 4×4 — n’importe quelle entrée vers n’importe quelle sortie avec un gain par cellule ; un mélangeur CV/audio programmable.",
            "",
            ""}},
        {"MULT", {
            "Multiple bufferisé — copie un signal vers plusieurs destinations sans perte de niveau ; mode double et slew optionnel.",
            "",
            ""}},
        {"PLANAR", {
            "Morphing vectoriel XY — glisse entre 4 sources sur un plan ; le geste (le chemin sur le plan) s’enregistre et se rejoue.",
            "",
            ""}},
        {"SPACE", {
            "Réverbération — un réseau Schroeder/Dattorro multitap, de l’ambiance courte à la longue queue ; pre-delay et amortissement.",
            "SPACE est la réverbe « classique » ; HALL est un FDN à 8 lignes (plus dense, stéréo) ; MEMORY est granulaire.",
            ""}},
        {"HALL", {
            "Réverbe FDN à 8 lignes avec matrice de Householder — une queue dense et stéréo, avec FREEZE (maintien infini) et pre-delay.",
            "",
            ""}},
        {"LOOPER", {
            "Ligne à retard avec HOLD (gèle et répète), REVERSE (lit à l’envers sans clic), AGE (caractère bande/BBD) et HEADS (écho multi-têtes, façon Space Echo).",
            "L’ancien « TAPE » est devenu ce HEADS. FBK près de 1 + un TIME long + plusieurs têtes = Frippertronics.",
            ""}},
        {"SWIRL", {
            "Effets de MODULATION — chorus, flanger, ensemble et phaser dans un seul module (TYPE). Des retards COURTS modulés par LFO (plus le phaser, une cascade de passe-tout), avec un caractère BBD dans AGE.",
            "RASGO n’en avait aucun. Distinct du LOOPER (ligne à retard, échos audibles) et de la réverbe — ici on entend le MOUVEMENT, pas l’écho.",
            "voix → SWIRL → MASTER épaissit ; LFO → RATE laisse le balayage respirer hors mesure ; FBK près de ±1 + AGE = il auto-oscille."}},
        {"MEMORY", {
            "Granulaire — un tampon découpé en grains (grain/nuage/spray), avec position, taille, densité et FREEZE ; textures et time-stretch.",
            "",
            ""}},
        {"SAMPLER", {
            "Lecteur de tranches (MPC/Akai) — TRIG déclenche un passage enregistré en direct (gate REC) ou depuis un fichier ; varispeed, tranches + POS, repitch, usure.",
            "Le SAMPLER saute la position de lecture (une tranche) ; le TURNTABLE lit en continu avec inertie ; MEMORY est granulaire.",
            ""}},
        {"TURNTABLE", {
            "Tourne-disque à plateau qui a une masse — le tampon du SAMPLER lu par une vitesse angulaire avec INERTIE : le moteur tire lentement (TORQ), la main pousse (SCR), le frein laisse filer (BRK).",
            "AUCUNE quantification de BPM — le beatmatch est un geste, comme sur vinyle.",
            "LFO → SCR : le disque scratche dans la mesure. ENVELOPPE → BRK : un tape-stop au retournement."}},
        {"MIXER", {
            "Mélangeur 4 canaux — niveau (curseur), panoramique et mute par canal, plus une sortie générale, et la SCÈNE : des trajets de panoramique équilibrés par un mobile qui pèse le son de chaque canal.",
            "Les panoramiques et les niveaux sont à vous : la Motion Engine ne fait respirer que la vitesse et l'ouverture de la SCÈNE (hors MANUAL), près de la valeur de la graine.",
            ""}},
        {"MASTER", {
            "Étage de sortie stéréo — largeur, garde de corps et limiteur true-peak ; le plafond du patch.",
            "Exempt de la Motion Engine. Le bouton VEILLE de l’en-tête est le mute de ce module.",
            ""}},
        {"SCOPE", {
            "Oscilloscope et mesureur qui REND en CV — hauteur (YIN), enveloppe, centroïde spectral, ONSET (une impulsion à l’attaque) ; le patch s’entend lui-même.",
            "Le SCOPE mesure pour réduire (→ un scalaire) ; le BOXCAR mesure pour reconstruire (→ une onde).",
            "SCOPE.onset ← batterie → déclenche une ENVELOPPE au rythme de l’audio ; SCOPE.pitch → OSC.pitch accorde sur ce qui entre."}},
        {"NOTE-OUT", {
            "Sortie MIDI — convertit gate + 1 V/oct en note on/off, avec canal, vélocité et un journal de partition.",
            "La contrepartie de SORTIE de SIGNAL-IN.",
            ""}},
    };
    return table;
}

inline const std::unordered_map<std::string, LearnEntry>& moduleLearnTableEs() {
    static const std::unordered_map<std::string, LearnEntry> table = {
        {"OSC", {
            "Oscilador sustractivo — la voz de partida. Diente/cuadrada/triángulo/seno con PW y deriva orgánica; sigue 1 V/oct.",
            "Es la fuente «clásica»; WAVETABLE barre tablas, ADDITIVE suma parciales, OPERATOR hace FM.",
            "OSC → FILTER → VCA con una ENVOLVENTE en el gate: la cadena mínima de un sintetizador."}},
        {"WAVETABLE", {
            "Oscilador de tabla de ondas — un POS barre un banco de formas de onda, de suave a espectral, con antialias.",
            "",
            "LFO lento → POS: el timbre «respira» entre las ondas."}},
        {"ADDITIVE", {
            "Oscilador aditivo — suma hasta 64 parciales; TILT/ODD-EVEN/STRETCH esculpen el espectro directamente.",
            "Construye el timbre sumando senos, lo contrario del FILTER (que quita de un sonido rico).",
            ""}},
        {"OPERATOR", {
            "FM de 4 operadores, 8 algoritmos, feedback estilo DX7 — metales, campanas y bajos que el sustractivo no hace.",
            "",
            "RATIO entero = armónico; fraccionario = inarmónico (campana)."}},
        {"PULSAR", {
            "Síntesis pulsar (Curtis Roads) — un tren de pulsarets (grano + silencio) con DOS frecuencias independientes: FREQ es la altura, FORMANT el timbre. Entre lo granular y la síntesis por formantes.",
            "OPERATOR/ADDITIVE fijan el espectro a la altura; aquí FORMANT desliza la envolvente espectral SIN desafinar. MASK/JITTER ralean y desalinean el tren (patrones burlescos, sembrados).",
            "LFO → FQM: un «wah» sin filtro. MASK ~0,7 + JITTER ~0,4 = una nube rítmica irregular sobre la misma nota."}},
        {"SPECTRA", {
            "Resíntesis espectral — ESCUCHA un sonido, halla los parciales más fuertes y vuelve a oscilar como un banco de senos que lo sigue. El puente análisis → síntesis (Panharmonium / vocoder de fase).",
            "ADDITIVE construye el espectro desde cero; MEMORY granula en el tiempo; aquí la materia es el espectro de corto plazo de la entrada. FREEZE = un pad infinito de cualquier sonido. Sin IN, un ruido sembrado alimenta el análisis → un drone que evoluciona solo.",
            "DRUM → IN, VOICE bajo, STRETCH = una sombra de campanas del ritmo; FRZ ← gate = espectro congelado alternando con el vivo."}},
        {"PLL", {
            "Lazo de enganche de fase — se engancha a la fase de una entrada y genera divisiones y multiplicaciones de ella; libre, auto-oscila.",
            "Es oscilador Y extractor de reloj — sigue lo que oye, dentro de una ventana de captura.",
            ""}},
        {"CHORD", {
            "Voz de acorde — 3 o 4 osciladores afinados por un intervalo/inversión; entra una nota, sale un acorde.",
            "",
            ""}},
        {"NOISE", {
            "Ruido y azar continuo — blanco/rosa/brown/azul/violeta/bit + S&H + una tensión que pasea, 8 salidas a la vez.",
            "DECISION decide eventos; NOISE da el suelo y las CV aleatorias. POIS cambia el reloj interno por un Poisson libre.",
            ""}},
        {"MATTER", {
            "Voz de modelado físico — materia excitada (soplada/frotada/golpeada) resonando; rigidez/tensión/desgaste como mandos.",
            "",
            ""}},
        {"STRING", {
            "Cuerda Karplus-Strong extendida — pulsada/con arco/con martillo en una línea de retardo con amortiguación y material.",
            "",
            ""}},
        {"DRUM", {
            "Voz de percusión — cuerpo con barrido de altura + chasquido de ataque; un mapa 808 ↔ 909 ↔ acústico, y ROLL.",
            "",
            ""}},
        {"SIGNAL-IN", {
            "La entrada del mundo — audio en vivo (ALSA) + MIDI en un solo adaptador; voz monofónica last-note con salidas pitch/gate/vel/cc, y el reloj MIDI (CLK/RUN/RST) para seguir una DAW.",
            "Es la contraparte de ENTRADA de NOTE-OUT. Sin nada conectado, silencio determinista.",
            ""}},
        {"FILTER", {
            "Filtro multimodo resonante — LP/BP/HP, con la resonancia llegando a la auto-oscilación (se vuelve un seno).",
            "Quita energía a un sonido rico (sustractivo); WASP distorsiona en el camino, LPG cierra con un vactrol.",
            "ENVOLVENTE → cutoff_mod: el «wah» clásico. RES cerca del tope + cutoff bajo = una voz de seno afinable."}},
        {"FORMANT", {
            "Banco de 5 pasabanda en paralelo — las resonancias de las vocales; VOWEL hace el morfismo A→E→I→O→U. VOCODER>0 + el jack MOD = un vocoder de 5 bandas (las bandas siguen la envolvente del modulador en vez de la tabla de vocales).",
            "El modelo fuente-filtro de Fant; en modo vocoder, el canal de Dudley (1938).",
            "Sobre ruido o pulsos: habla sintética. Sobre un acorde: un coro. Voz en MOD + diente en IN + VOCODER=1: el sinte «habla». Para habla inteligible de banda ancha, el VOCODER dedicado."}},
        {"VOCODER", {
            "Vocoder de N bandas (4–20) — la energía del MODULADOR por banda controla la ganancia de esa misma banda en la PORTADORA: la portadora «habla» el modulador. Homer Dudley, 1938.",
            "FORMANT tiene un modo vocoder de 5 bandas (vocálico); éste es el dedicado, de banda ancha (habla inteligible). SIBIL pasa las fricativas; FREEZE = un pad hablado infinito; SHIFT = desplazamiento de formantes.",
            "Voz en MOD + diente o pad en CAR + BANDS=16 = el clásico. Sin CAR, el diente interno se afina con PIT."}},
        {"RESONATOR", {
            "Banco de hasta 24 modos AFINADOS a una serie, excitado por una señal EXTERNA (usted golpea con lo que quiera). Rings/Elements en modo resonador.",
            "MATTER es una voz cerrada (con su propio excitador); aquí usted trae la excitación. Las 3 salidas LOW/MID/HIGH se CRUZAN al barrer TILT — la relación entre ellas es el proceso (Three Sisters).",
            "DRUM → IN (una marimba tocada por el bombo); TRIGSEQ → STRK; RESONATOR.low y .high a destinos distintos."}},
        {"WASP", {
            "Filtro-distorsión — el carácter sucio y chillón del EDP Wasp; la no linealidad está EN el camino del filtro.",
            "",
            ""}},
        {"LPG", {
            "Low-pass gate — filtro + VCA en un solo mando, con la asimetría del vactrol (ataque rápido, cola lenta). El «bongó» Buchla.",
            "",
            "Un ping con un trigger corto: el LPG da el cuerpo y la caída de una vez."}},
        {"VCA", {
            "Amplificador controlado por tensión — el volumen/nivel como CV; respuesta lineal o exponencial.",
            "",
            ""}},
        {"ARP", {
            "Arpegiador — recorre las notas de un acorde con el reloj: los 10 formatos del CHORD, inversión, hasta 4 octavas, 8 caminos (sube, baja, ida y vuelta, aleatorio, barajado, divergir, converger).",
            "Reloj interno cuando CLK está libre: suena al cargar. Desvíos Rasgo: divergir/converger, SKIP sembrado (pausas) y una ROOT que acepta la tónica del HARMONY.",
            "ARP → PITCH de un OSC + GATE → ENVELOPE → VCA; HARMONY.root → ROOT: una progresión arpegiada que avanza sola."}},
        {"CELL", {
            "Autómata celular como secuenciador — una fila de células vivas/muertas renace en cada pulso según una regla (0–255); la cabeza lee gates y notas.",
            "Reglas elementales de Wolfram (1983), fila circular. Desvíos Rasgo: MUT (mutación sembrada), la fila que muere renace sola (EOS), RULE por CV. Reloj interno: suena al cargar.",
            "CELL → PITCH de un OSC + GATE → ENVELOPE; DENS → CUT de un FILTER: el filtro se abre cuando la fila se llena."}},
        {"MARKOV", {
            "Cadena de Markov que aprende e improvisa — cuenta las transiciones entre las notas que oye (12 clases de altura) y toca sorteando la siguiente según las transiciones de la actual.",
            "Primer orden, la idea de la Illiac Suite (Hiller e Isaacson, 1957) y de Xenakis. Desvíos Rasgo: TEMP (de repetir a inventar), SURP (cuán rara fue la nota) y MEM (olvidar). Sin nada conectado, camina por una pentatónica: suena al cargar.",
            "PHRASE (o SIGNAL-IN → SCOPE) → LRN.P/LRN.G; MARKOV → un segundo OSC: una voz que improvisa con el vocabulario de la primera."}},
        {"COHERENCE", {
            "El orden que se rompe — escucha una línea de alturas, mide cuán previsible es (entropía de Shannon de las últimas notas) y, cuando queda demasiado ordenada por demasiado tiempo, se rompe: un pulso en COLLAPSE.",
            "Invierte la idea de que la ruptura viene del caos: el orden extremo también rompe. Shannon (1948), la expectativa de Huron; concepto del Rasgo Synth Studio. La ruptura deja cicatriz: la ventana olvida su mitad más antigua y la presión descansa.",
            "QUANTIZER.PTCH/GATE → COHERENCE; COL → RST del SEQUENCE (una línea que se repite demasiado se rehace); PRES → CUTOFF de un FILTER: se oye crecer la tensión."}},
        {"LADDER", {
            "El filtro del grave — una escalera de cuatro polos (Moog) con la resonancia como realimentación; DIODO acopla los peldaños hasta la escalera de diodos (ácida). Saturación dentro del lazo, a 2×.",
            "Discretización sin retardo en el lazo (Zavalishin). Desvíos RASGO: el pico queda afinado en CUT con cualquier DIODO, RESO 1 es el umbral propio de cada escalera, y COMP devuelve el grave exactamente.",
            "OSC (SAW) → LADDER → VCA; ENVELOPE → FC; RESO 0,7, COMP 1: el bajo sustractivo que engorda sin desaparecer. Con RESO 1 y una nota en FC, la escalera canta sola."}},
        {"ACCENT", {
            "El campo de acento — varias causas (métrica, salto, ápice, acento externo, agógico, síncopa) sumadas en una sola énfasis, entregada a varias salidas a la vez: volumen, brillo, articulación y el apilamiento de la 303.",
            "El acento como gesto, no como volumen (Lerdahl & Jackendoff; Drake & Palmer). Herencia y rotación del Antitotem; un campo para varios destinos, del Aquorbium; la supresión evita que todo sea acento.",
            "SEQUENCE → QUANTIZER → OSC → LADDER → VCA; GATE y PTCH → ACCENT; VCA → CV del VCA, SWP → FC del LADDER, DEC → TIME del ENVELOPE: la línea gana fraseo y el bajo ácido el acento que sube."}},
        {"BLEFE", {
            "El juego de la señal — cada disparo se vuelve una señal que suena siempre igual, verdad o farol; la verdad se confirma tras una ventana, el farol no. La confianza se mueve, y la traición (una vez construida la confianza) hace que la respuesta se niegue.",
            "Concepto del BluffSignal del Rasgo Synth Studio: un farol es información incompleta + expectativa + riesgo — un número aleatorio no tiene intención, el farol tiene intención percibida. RST es el perdón.",
            "CLOCK → BLEFE (IN); SIG → GATE de un ENVELOPE (la señal); CONF → un segundo sonido (la confirmación); RESP → el GATE del ENVELOPE de otra voz: responde mientras confía y calla después de la traición."}},
        {"APOCRIFO", {
            "El patch cita su propio pasado — guarda hasta 60 s de lo que pasa y, por disparo o azar, devuelve un pasaje lejano: corroído y al revés, como un corte de montaje limpio, o un paréntesis que tartamudea el ahora.",
            "Conceptos del Rasgo Synth Studio (ApocryphalTear, MontageEditCut, ParenthesisGlitch): el rasgón del tiempo — la pieza se interrumpe con un recuerdo de sí misma.",
            "MIXER (L+R) → APOCRIFO → MASTER; PROB 0,3, MODO CORROÍDO: de vez en cuando, la pieza de hace 30 s rasga el presente."}},
        {"TAP", {
            "El tempo golpeado por quien toca — tres golpes o más fijan el tempo (la mediana) y el reloj sigue solo; el primer golpe es el «uno».",
            "Concepto del tap tempo del Maravi: el tempo definido por el músico; una cuenta irregular se rechaza en vez de inventar un tempo.",
            "SIGNAL-IN → SCOPE (ONS) → TAP; CLK → EXT del CLOCK; UM → RST del SEQUENCE: el patch entra en su pulso y en su «uno»."}},
        {"FRONTEIRA", {
            "Dónde empieza la idea de quien toca — mide salto, intervalo entre ataques y pausa nota a nota y marca el comienzo de cada célula melódica; el silencio cierra la frase.",
            "LBDM de Cambouropoulos (2001), de las reglas de agrupamiento de Lerdahl & Jackendoff; concepto del Maravi. Una nota de latencia, dicha.",
            "SIGNAL-IN → SCOPE: PIT → PTCH, ONS → GATE; FRONT → FRASE del MIXER (modo GESTO): cada idea nueva cambia el escenario."}},
        {"VERSUS", {
            "El umbral como acontecimiento — mezcla dos señales con el cero en el centro (sumar, oponer, anular) y convierte la relación entre ellas en un gate con histéresis.",
            "Principios del mezclador polarizador (phono) y del mezclador-comparador (R. Brewster), leídos en el archivo del Antitotem: el comparador convierte una relación continua en evento.",
            "Dos FUNCTION lentos en A y B; COMP → GATE de un ENVELOPE; CRUZ → DRUM: dos LFO que se cruzan se vuelven ritmo."}},
        {"EPICYCLE", {
            "Círculos dentro de círculos — una serie de Fourier dibujada: pocos círculos y lento, gesto y ritmo (X, Y, radio, ángulo); muchos y a velocidad de audio, timbre.",
            "Del Batruc (epiciclos de Fourier). Fibonacci en los radios o en las velocidades son elecciones distintas, nombradas — el criterio del Batruc.",
            "EPICYCLE (X) → FC de un FILTER, (Y) → PAN de un canal del MIXER, (GT) → un ENVELOPE: el dibujo mueve timbre, lugar y ritmo."}},
        {"POLYGON", {
            "Polígonos inscritos en un ciclo — hasta 4 capas de N vértices, giradas por fase: el polímetro como figura, con coincidencias y realineación.",
            "La geometría rítmica del Batruc como módulo: tres contra dos, cinco contra cuatro — y el gate de cuando caen juntos.",
            "POLYGON N1 3, N2 2: G1 → DRUM, G2 → otro DRUM, COINC → el acento; EOS → RST de un SEQUENCE."}},
        {"VIA", {
            "El cable con materia — siete puertas (resistencia, diodo, condensador, pulso, transistor, reflujo, altavoz) para cualquier cable; las abiertas hacen la media.",
            "Las PUERTAS del Antitotem (código del autor), llevadas a cualquier cable del patch — el siguiente paso que el propio autor dejó escrito.",
            "LFO → VIA (CAP + REFLUJO) → FC de un FILTER: la modulación gana memoria y vuelve alterada."}},
        {"RELATE", {
            "Los actos entre dos voces — sombra, hoqueto, contagio, fricción y anillo: las voces salen transformadas por su relación.",
            "Conceptos del Asterismus y del Antitotem: tocar juntos no es tocar al unísono. ENC dice cuánto se encuentran las dos.",
            "Dos voces → RELATE (HOQUETO) → MIXER: una cede cuando la otra suena."}},
        {"CUTUP", {
            "El recorte del Navalha sobre el sonido en vivo — STUT, BURST, MICRO y GAP sobre los últimos tiempos del reloj, con bordes sin clic.",
            "Los números del FragmentGesture del Navalha 2 (Glerm Soares / Lúcio Araújo): 4 repeticiones entre 14 y 160 ms, 8 rodajas de una bolsa barajada entre 18 y 72 ms.",
            "MIXER → CUT-UP → MASTER; CLOCK → CLK; PROB 0,2: de vez en cuando el sonido tartamudea o se baraja a tiempo."}},
        {"BUDGET", {
            "El presupuesto de eventos — cuatro voces se reparten un techo de eventos por ciclo: compiten (quien llega primero se lo lleva) o cooperan (quien habló mucho cede).",
            "La ecología del Aquorbium vista desde el lado del tiempo.",
            "Los gates de tres voces → BUDGET (TECHO 6, COOPERA) → sus ENVELOPE: la textura nunca pasa de 6 notas por ciclo."}},
        {"INTERPRET", {
            "El intérprete — recibe las notas de cualquier secuenciador y devuelve la nota TOCADA: glide, overshoot, vibrato progresivo, articulación por el contexto, aliento y brillo; con tres ejes de carácter.",
            "Del MelodicInterpreter del Antitotem (código del autor) — allí el intérprete genera las notas; aquí interpreta las que llegan.",
            "SEQUENCE → QUANTIZER → INTERPRET (PTCH, GATE); PTCH → OSC; AMP → VCA; BRT → FC de un FILTER: la línea pasa a ser tocada."}},
        {"SUPPLY", {
            "La alimentación variable, con cables — la ENERGÍA del patch: la carga (el sonido) hace ceder el riel, y con el riel bajo las voces se desencuentran.",
            "La ENERGÍA del Antitotem: una interpretación musical segura, no un modelo eléctrico. Solo actúa donde hay cable (decisión del autor: módulo con cables, no bus).",
            "MIXER (L+R) → SUPPLY (CARGA); RIEL → CV de un VCA; D1 → 1V/O de un OSC, D2 → de otro: cuando el patch suena fuerte, cede y se desafina."}},
        {"PRESSURE", {
            "Un gas en una caja — partículas en línea recta que rebotan en las paredes: cada choque en el pistón es un gate, y la presión se vuelve CV; comprimir calienta.",
            "Idea del autor («presión / gas»); teoría cinética de Maxwell y Boltzmann. Concepto leído en Sapphire Nucleus (GPL), ningún código copiado. ATTR hace condensar el gas real; HEAT da un golpe de calor.",
            "PRESSURE N 6: HIT → DRUM (un ritmo de choques); PRES → FC de un FILTER; un LFO lento en VOL: el pistón comprime y el ritmo se acelera."}},
        {"ELASTIC", {
            "Masas y resortes — una cadena elástica que el sonido hace vibrar: modos inarmónicos, cada vez más apretados en el agudo; STRCH endurece el resorte y el sonido se tuerce.",
            "Idea del autor («elásticos»); una cuerda discreta, ω_n = 2ω₀·sen(nπ/2(N+1)). Concepto leído en Sapphire Elastika (GPL), ningún código copiado. PLUK pulsa la cadena: el módulo suena solo.",
            "NOISE corto → ELASTIC TUNE 120, DAMP 0,2: un gong de goma; CLOCK → PLUK: un bajo de elástico; STRCH alto con un DRUM en la entrada."}},
        {"REFRACT", {
            "Un rayo de luz que atraviesa cuatro capas — la ley de Snell: el ángulo en cada capa sale como CV, y la reflexión total (el brillo del diamante, la fibra óptica) da un pulso.",
            "Idea óptica aprobada por el autor; Ibn Sahl (984), Snell (1621), Descartes (1637). Territorio propio del Rasgo: el Cardinal no tiene óptica. SHIM es el espejismo: el temblor enciende y apaga la reflexión total.",
            "REFRACT N1 1,5, RANGE 75: TIR → DRUM (un pulso en cada paso por el ángulo crítico); A2 → FC de un FILTER; SHIM 0,6 para un ritmo de espejismo."}},
        {"INTERFERENCE", {
            "Franjas de interferencia — el experimento de Young: fuentes coherentes se suman y se cancelan; cada franja clara y cada oscura da un pulso, y la tercera fuente crea el moiré.",
            "Idea óptica aprobada por el autor; Thomas Young (1801). Territorio propio del Rasgo: el Cardinal no tiene óptica. COHER es la coherencia parcial: el láser se vuelve lámpara y las franjas se apagan en niebla.",
            "INTERFERENCE SPEED 4, THIRD 0,8: FRNG → DRUM (un ritmo que se agrupa y desaparece); MOIRE → nivel de un VCA; SPEED 220 e INT en el MIXER: un timbre de franjas."}},
        {"LENS", {
            "Foco y desenfoque — una lente de cámara para el sonido: la banda en foco queda nítida, las demás se desenfocan en el tiempo; DEPTH es la profundidad de campo.",
            "Idea óptica aprobada por el autor. Ocho bandas y difusores de Schroeder; con BLUR 0 la lente es transparente, muestra a muestra. Territorio propio del Rasgo. El desenfoque abre el estéreo, como el bokeh.",
            "DRUM → LENS FOCUS 2000, DEPTH 1,5: solo el chasquido queda nítido, el cuerpo se desenfoca; un LFO lento en FOC: la lente busca el foco."}},
        {"TAPE", {
            "La cinta magnética — saturación, el cabezal que oscurece el agudo y engorda el grave, wow, flutter y soplido; WEAR gasta y arruga la cinta.",
            "La música en cinta (Schaeffer, Henry, Bebe y Louis Barron, Daphne Oram). Saturación del Rasgo Synth Studio (`TapeSaturator`, mismo autor); concepto también en ChowTape (GPL), ningún código copiado. DROP avisa cada falla.",
            "MIXER → TAPE DRIVE 0,6, SPEED 0 → MASTER: todo el patch en cinta lenta; WEAR 0,5 y DROP → SH: la falla se vuelve acontecimiento."}},
        {"PREDATOR", {
            "Depredador y presa — las ecuaciones de Lotka y Volterra: dos poblaciones en órbita cerrada se vuelven CV; capturas y huidas se vuelven pulsos; el canon de la presa se aprieta hasta el stretto.",
            "Del Aquorbium (`PopulationCycles`, mismo autor, copiado y adaptado: en logaritmos, Euler simpléctico) y de su director ecológico. CTCH también entra: el patch caza. WILD es el ambiente que empuja.",
            "PREDATOR CYCLE 40: PREY → FC de un FILTER, PRED → nivel de un VCA; CTCH → DRUM; CANON → PTCH de una segunda voz (el canon que se cierra)."}},
        {"SWARM", {
            "El cardumen — seis relojes que se escuchan (Kuramoto): COHES va de las voces sueltas (heterofonía) al cardumen cohesionado (homorritmia); SYNC dice cuán juntos están.",
            "Del coro de fases del Aquorbium (`ChorusPhase`, mismo autor) y del cardumen cohesionado/disperso de Blackwell y Bentley (2002). SCAR es el susto que dispersa; LEAD es un líder externo.",
            "SWARM COHES 0,5: G1–G4 → cuatro DRUM (el cardumen se forma y se deshace); SYNC → nivel de un VCA; un disparo raro en SCAR."}},
        {"ECLIPSE", {
            "Dos ciclos que solo a veces se alinean — los meses sinódico y dracónico de la Luna: eclipses solo cuando la luna nueva o llena cae cerca de un nodo; la secuencia vuelve tras 223 meses (el Saros).",
            "El cielo del Asterismus (los meses reales y el límite de 0,051 que validó: 45–46 eclipses por Saros, 98 % vuelven). SYN y DRAC cambian los meses: otros cielos, otros polirritmos.",
            "ECLIPSE SPEED 30: NEW → DRUM (el pulso del mes), SUN y MOON → dos acontecimientos raros (un acorde, un silencio); ALIGN → nivel de una voz que anuncia la temporada."}},
        {"SEASON", {
            "Día, noche y estación — la altura del Sol por la astronomía real (declinación, latitud): el día, el amanecer, el ocaso, el modo y el tempo de cada estación; forma larga para el patch.",
            "Del Aquorbium (día, noche y estación eligen el modo y el tempo), con la fórmula de la altura del Sol. HEMI invierte las estaciones para el sur.",
            "SEASON DAY 60, YEAR 16: SCL → SCL del QUANTIZER (el modo cambia con la estación); TEMPO → BPM de un CLOCK (por cable); DAWN → un disparo que despierta una voz."}},
        {"GENDYN", {
            "La síntesis estocástica dinámica de Xenakis — la onda es un polígono cuyos puntos vagan al azar, reflejados en las barreras: un sonido que nunca se repite y nunca se escapa.",
            "Iannis Xenakis (Formalized Music; GENDY3, 1991). Copiado y adaptado del Rasgo Synth Studio (`GendynOscillator`, mismo autor). FREQ y BAND sujetan la altura; FRZ congela la onda.",
            "GENDYN FREQ 110, BAND 0,1, DIST 2 → FILTER → VCA: un bajo que respira; BAND 1 y AMP 1: la masa de ruido de Xenakis; un gate en FRZ congela el instante."}},
        {"RUNGLER", {
            "El corazón del Benjolin — dos osciladores y un registro de 8 bits que se alimentan: los tres últimos bits se vuelven 8 escalones que modulan los dos osciladores; entre el patrón que se repite y el caos.",
            "Rob Hordijk (Benjolin, Blippoo Box); el Rasgo Synth Studio tiene un Rungler (mismo autor), rehecho aquí con el diseño de Hordijk (tres bits, comparador, llave de bucle). Concepto público, ningún código de clon.",
            "RUNGLER FRQA 8, FRQB 230: RUNG → QUANTIZER → OSC (una melodía que piensa sola); PWM → FILTER → VCA (el Benjolin); LOOP al máximo fija el patrón."}},
        {"POLY-IN", {
            "El MIDI polifónico en hasta 4 voces — cada voz con altura, gate y velocidad; con 4 OSC y 4 ENVELOPE, el teclado o la DAW toca acordes.",
            "SIGNAL-IN es una sola voz (y el audio de fuera); POLY-IN reparte las notas: ROTA, MESMA o ALTURA. Roba la voz más antigua y sostiene con el pedal.",
            "ON encendido; P1 → OSC 1V/O y G1 → ENVELOPE GATE; lo mismo con copias del OSC y del ENVELOPE para las voces 2, 3 y 4."}},
        {"SUM", {
            "Suma de señales — cuatro entradas con atenuversor, offset, la suma, la suma invertida y la media; para juntar CV o audio en una sola entrada.",
            "En el Modular cada entrada acepta un solo cable; SUM es el lugar donde se junta: dos LFO en un cutoff, una envolvente y una DRIFT en el mismo control. MULT copia; SUM junta.",
            "FUNCTION BI → IN1 y DRIFT → IN2; SUM → el cutoff de un FILTER: el filtro se mueve con los dos a la vez."}},
        {"FORM", {
            "La dinámica de la forma — un mezclador que conduce: cuatro capas pasan por el arco de la pieza (introducción, subida, clímax, caída, coda) y salen con crescendo, diminuendo, respiración y morendo.",
            "Una forma solo se oye si todas las capas la siguen: las capas pasan por FORM, y la tensión (TENS) va al filtro, a la densidad y a TEMPO. La ganancia nunca pasa de 0 dB.",
            "Cuatro voces → IN1–IN4 → MIX → MIXER; TENS → cutoff de un FILTER; SECT → SECT de TEMPO; END → CODA de TEMPO."}},
        {"TEMPO", {
            "El tempo que respira — da al CLOCK un tempo que se mueve: salto en los cambios de sección, accelerando hacia el clímax, arco de frase, rubato que devuelve el tiempo, fermata y ritardando final.",
            "Sale por RATE, que va al RATE del CLOCK. Solo ya respira (arco y rubato); con FORM, sigue la misma forma. Un resorte lo une todo, sin escalones.",
            "TEMPO RATE → CLOCK RATE; CLOCK CLK → TEMPO CLK; FORM TENS → TEMPO TENS; FORM END → TEMPO CODA."}},
        {"VOLTA", {
            "El bucle que vuelve — el hermano reversible del TURING: la secuencia base nunca se reescribe; MUT transforma y ERODE calla pasos en un orden fijo, y volver el control devuelve el bucle exacto.",
            "El TURING reescribe su propio bucle y lo que cambia se pierde; VOLTA transforma encima de una base que queda. MEM protege pasos; solo NEW cambia la base.",
            "CLOCK CLK → VOLTA CLK; CV → QUANTIZER → OSC; PULSE → ENVELOPE. Suba y baje MUT: la melodía varía y vuelve."}},
        {"MAGNET", {
            "Una rejilla de imanes — el modelo de Ising: 8×8 imanes que quieren alinearse y la temperatura agita; cerca de la temperatura crítica aparecen y desaparecen dominios de todos los tamaños.",
            "Idea del autor («imanes»); Ising (1925), Onsager (1944), Metropolis (1953). Concepto leído en CVfunk Magnets (MIT), ningún código copiado. QUENCH calienta todo de una vez.",
            "MAGNET TEMP 2,3: GT → ENVELOPE (ritmo en el borde del caos); MAG → FC de un FILTER; FLIP → nivel de un ruido."}},
        {"ORBIT", {
            "Planetas en gravedad — un sol y 2 o 3 planetas por la ley de Newton: posiciones como CV, conjunciones y perihelios como pulsos; con MASS alta, las órbitas se vuelven caos.",
            "La física del cielo del Asterismus (leapfrog simpléctico: la energía no deriva); concepto de AlgoritmArte Planetz (GPL), ningún código copiado. El tiempo-luz retrasa la conjunción.",
            "ORBIT (X1, Y1) → PAN y FC; CONJ → un DRUM; PERI → el gate de una nota: el cielo toca despacio."}},
        {"KEY", {
            "La tonalidad de quien toca — escucha una línea de alturas y estima la tonalidad (tónica, mayor o menor) con los perfiles de Krumhansl y Kessler, con las notas largas pesando más.",
            "Krumhansl y Kessler (1982); la ponderación por duración viene del Maravi. Causal, en vivo: la tonalidad solo cambia cuando otra gana durante STAB notas seguidas, y CERT dice cuándo es ambigua.",
            "SIGNAL-IN → SCOPE: PIT → PTCH, ONS → GATE; KEY: ROOT → ROOT y SCL → SCL del QUANTIZER — el patch toca en la tonalidad de quien canta."}},
        {"BOUNCE", {
            "Pelotas que rebotan — hasta 3 pelotas caen por la gravedad y pierden energía en cada rebote: gates que se aceleran solos, un acento que cae y la altura de cada pelota como CV.",
            "Caída libre y choque parcialmente elástico (física de manual). Desvíos Rasgo: WIND (cada rebote varía, sembrado) y AUTO (las pelotas detenidas se lanzan de nuevo — toca para siempre).",
            "BOUNCE.GT → DRUM; ACC → el nivel del DRUM: el rebote que se acelera y se apaga. H1 → PITCH de un OSC: la altura de la pelota se vuelve melodía."}},
        {"SPRING", {
            "Reverb de muelle — el sonido del tanque de un amplificador: el impulso se vuelve un chirp (los graves después de los agudos) que se repite en cada ida y vuelta por el muelle.",
            "Lazo con retardo, cascada de pasa-todo estirados y pasa-bajos (Välimäki, Parker y Abel, 2010); dos muelles de longitudes distintas. Desvíos Rasgo: KICK (sacudir el tanque) y TENS por CV (el muelle gime).",
            "Una guitarra en SIGNAL-IN → SPRING; un CLOCK lento → KICK: el tanque estalla de vez en cuando. Un LFO lento → TENS: el muelle se desafina."}},
        {"MOUSSE", {
            "Deformación de un material blando — una espuma que se hunde con el golpe (una parte al instante, otra despacio) y vuelve sin prisa: una envolvente «blanda» que responde a lo que la golpea.",
            "El sólido lineal estándar de la viscoelasticidad (muelle + fluido). Desvíos Rasgo: FATIGUE (golpes seguidos ablandan la espuma) y el toque autónomo sembrado cuando HIT está libre.",
            "DRUM.trig → HIT; DEPTH → CUT de un FILTER: cada golpe hunde el brillo, que vuelve despacio. PRESS ← ENV del DYNAMICS: la mezcla apoyada en la espuma."}},
        {"PENDULUM", {
            "Péndulo doble — un péndulo colgado de otro: con poca energía oscila casi regular; con mucha, el brazo de abajo da vueltas y el movimiento se vuelve caos.",
            "Ecuaciones de Lagrange integradas por Runge-Kutta de 4º orden (energía conservada sin fricción). Salidas: las posiciones de las dos puntas, CROSS (el ritmo del vaivén) y FLIP (la señal del caos). Desvíos Rasgo: AUTO (nunca se detiene) y KICK.",
            "X2 → PITCH de un OSC vía QUANTIZER, CROSS → ENVELOPE: una melodía que se balancea y a veces enloquece. FLIP → KICK del SPRING."}},
        {"PRISM", {
            "El sonido a través de un prisma — separa la entrada en 6 colores (bandas), retrasa cada uno por su «índice de refracción» y abre los colores en abanico estéreo: un arco iris en el tiempo y el espacio.",
            "Bandas de 120 Hz a 11 kHz; dispersión normal (agudos más lentos, como en el vidrio) o anómala (graves). Desvíos Rasgo: la dispersión anómala y el FEEDBACK por color (ecos que se separan en colores).",
            "Una voz percusiva → PRISM, CURVE +1, DISP 200 ms: cada golpe se deshace de grave a agudo. Un LFO lento → DISP: el arco iris respira."}},
        {"DYNAMICS", {
            "Compresor y gate con sidechain — baja lo que pasa del umbral (o cierra lo que queda por debajo) y devuelve lo que oye como señal: ENV (el nivel) y GR (cuánto baja).",
            "Detector de pico o RMS → curva en dB con rodilla → ataque/release sobre la ganancia → GAIN (Giannoulis, Massberg y Reiss, 2012). Desvíos Rasgo: ENV/GR como modulación, BRTH (el release sigue los golpes) y DRIFT (cada golpe varía, sembrado).",
            "DRUM → SIDE y un pad → IN: el pad respira con el bombo. Sin IN, solo SIDE: ENV y GR se vuelven un seguidor de envolvente de cualquier señal."}},
        {"VCA4", {
            "Banco de 4 VCA más un mezclador sumado (MIX). `VCA` (#20) es doble; éste es el banco para un patch grande — Mutable Veils / Intellijel Quad VCA.",
            "La CURVE lineal/exp es COMPARTIDA. Cada canal: LVL + CV atenuvertida (sumada en el puerto). MIXG da la ganancia de la suma.",
            "Las 3 salidas low/mid/high del RESONATOR/FILTER en 3 canales + una envolvente en cada CV = un espectro que se mueve; MIX lo junta todo."}},
        {"SHAPE", {
            "Waveshaper — pliega/satura/rectifica la forma de onda para crear armónicos; de un calor sutil a la destrucción.",
            "",
            ""}},
        {"SHIFTER", {
            "Desplazador de frecuencia — mueve el espectro ENTERO tantos Hz (no por una razón). Los parciales dejan de ser armónicos → metálico, de campana. BLU: salidas `up` (+Δf) y `down` (−Δf).",
            "El ring-mod de SHAPE da LAS DOS bandas simétricas; el SHIFTER da una por salida. FEEDBACK = la salida desplazada otra vez en cada vuelta: una cola que sube. Frequency shifter Bode/Moog.",
            "SHIFT ~8 Hz = una fase que nunca cierra; SHIFT grande + FEEDBACK = el rastro que sube después de cada ataque; `up`/`down` a destinos distintos."}},
        {"CRUSH", {
            "Destructor lo-fi / diezmador — la basura DIGITAL: reducción de frecuencia de muestreo (aliasing), de bits, desborde que se envuelve, glitch (dropout/trabado/tartamudeo) y jitter de reloj.",
            "Aquí vive el verbo DAMAGE. SHAPE/WASP distorsionan de forma ANALÓGICA (fold, tanh); aquí es cuantización, desborde de entero, una conexión mala. Todo sembrado → daño reproducible.",
            "ENVOLVENTE → BITS (la resolución cae en la cola); LFO → RATE; sin IN + MIX=1 = una fuente de ruido lo-fi."}},
        {"PARAMETRIC", {
            "Ecualizador paramétrico — bandas de campana y de estante para esculpir el espectro con precisión, sin resonancia de filtro.",
            "",
            ""}},
        {"GLIDE", {
            "Portamento/slew — desliza entre valores en vez de saltar; tiempo separado para la subida y la bajada, modo constante o proporcional.",
            "",
            ""}},
        {"CONTROL", {
            "Utilidades de CV continua — atenuversor, desplazamiento, rectificación como interpolación, slew. La navaja del señal de control.",
            "",
            ""}},
        {"ENVELOPE", {
            "Generador de envolvente — AD/ADSR/AR y bucles; la forma de la amplitud (o de cualquier CV) en el tiempo, disparada por un gate.",
            "",
            "ENVOLVENTE → VCA + ENVOLVENTE → cutoff: el contorno del sonido."}},
        {"FUNCTION", {
            "Generador de función estilo Maths — rampa/envolvente/LFO deformable con salidas derivadas; suma, integra, dispara.",
            "Es envolvente Y LFO Y slew, todo en la curva. DRIFT es un paseo lento; CHAOS es de verdad caótico.",
            ""}},
        {"STAGES", {
            "Generador de N segmentos configurables (2–8) cuya FUNCIÓN EMERGE de cómo se encadenan: rampas → envolvente/LFO, escalones → una secuencia de CV. Mutable Stages / Rossum Control Forge.",
            "FUNCTION es UNA rampa; STAGES es la forma COMPUESTA, esculpida por CONTOUR/TILT/HOLD (un generador, no un editor). HOLD=0 desliza (env), HOLD=1 salta (sec); LOOP corre ↔ dispara.",
            "STAGES → FILTER.cutoff; CLOCK → GATE (loop off) = una envolvente; STAGES.step → ENVELOPE.gate los encadena."}},
        {"DRIFT", {
            "Campo de deriva orgánica — varias CV correlacionadas que pasean despacio (en escala de minutos), con inercia y anclaje a marcas grabadas.",
            "Da VIDA sin dirección — nada se queda quieto. Determinista (sembrado).",
            ""}},
        {"CHAOS", {
            "Campo caótico de doble pozo — una EDO determinista que se asienta en un pozo, oscila entre dos, o «caza» de forma imprevisible.",
            "Genuinamente caótico, ni pseudoaleatorio (DECISION/TURING) ni paseo filtrado (DRIFT).",
            ""}},
        {"SH", {
            "Sample & hold doble — retiene un valor en el pulso; 2 canales con CORRELATION (gemelos ↔ espejo ↔ independientes) y slew.",
            "",
            "CLOCK → SH · out1 → pitch · out2 → cutoff: una melodía y un timbre que «combinan»."}},
        {"CLOCK", {
            "Reloj maestro euclidiano — un pulso con divisiones, relleno euclidiano, swing y deriva; el latido de todo el patch.",
            "",
            "CLOCK → todo lo que tenga gate o trigger. FILL reparte los pulsos por el compás (los patrones de Toussaint)."}},
        {"LOGIC", {
            "Lógica de reloj — divide/multiplica, AND/OR/XOR de gates, retardo; recombina el TIEMPO.",
            "La pareja de ABACUS (que hace aritmética de CV). Aquí sólo gates y triggers.",
            ""}},
        {"TURING", {
            "Registro de desplazamiento aleatorio (Turing Machine) — un bucle de bits que LOCK retiene y MUT vuelve a mezclar; melodía/ritmo que se repite con variación.",
            "",
            ""}},
        {"SEQUENCE", {
            "Secuenciador de 8 pasos — deslizadores de altura + dirección (adelante/atrás/ping-pong/aleatorio/browniano), con un gate por paso.",
            "",
            "Los deslizadores son la partitura — la Motion Engine casi no los toca. Use CAMBIA/EVOLUCIONA para remezclar a propósito."}},
        {"TRIGSEQ", {
            "Secuenciador de TRIGGERS — 4 pistas de densidad euclidiana con chaos/ratchet/fill/swing; la percusión generativa.",
            "",
            ""}},
        {"QUANTIZER", {
            "Cuantizador de escala — encaja una CV en los grados de una escala y tónica; slew e histéresis para que no tiemble en el borde.",
            "",
            "SH/TURING/DRIFT → QUANTIZER → pitch: un paseo aleatorio se vuelve melodía en la escala."}},
        {"HARMONY", {
            "Armonizador — de una nota genera intervalos y acordes coherentes con una tonalidad y una conducción de voces.",
            "",
            ""}},
        {"ABACUS", {
            "Aritmética de CV — suma/resta/multiplicación/módulo y AND/OR/XOR bit a bit entre dos señales, más un contador binario cuyos bits se vuelven ritmo (Numeric Repetitor).",
            "La pareja de LOGIC (que recombina el tiempo). Por sí solo, el contador ya toca una secuencia y un ritmo.",
            ""}},
        {"DECISION", {
            "Fuente de azar ESTRUCTURADO, estilo Marbles — distribución (bias/spread/shape), déjà-vu (repite el patrón), steps y slew; hace CV y gates con «intención».",
            "",
            ""}},
        {"BOXCAR", {
            "Promediador de puerta (boxcar averager) — una ventana muestrea un punto del período, y el promedio de N capturas revela la señal dentro del ruido; SCAN reconstruye la onda; GEIG = gates de Poisson.",
            "Es el SCOPE al revés: mide para CONSTRUIR una onda. mode 0 = S&H de ventana, 1 = reconstruye, 2 = relee su propio búfer como oscilador.",
            "Ruido más un tono débil sincronizado al TRIG, mode 1, SCAN alto: el tono «se dibuja» a lo largo de segundos."}},
        {"SWITCH", {
            "Conmutador/enrutador — N entradas → 1 salida (o 1 → N), por paso de reloj, CV o al azar; secuencia FUENTES en vez de notas.",
            "",
            ""}},
        {"MATRIX", {
            "Matriz de enrutamiento 4×4 — cualquier entrada a cualquier salida con una ganancia por celda; un mezclador de CV/audio programable.",
            "",
            ""}},
        {"MULT", {
            "Múltiple con búfer — copia una señal a varios destinos sin caída de nivel; modo doble y slew opcional.",
            "",
            ""}},
        {"PLANAR", {
            "Morfismo vectorial XY — desliza entre 4 fuentes en un plano; el gesto (el camino en el plano) se graba y se reproduce.",
            "",
            ""}},
        {"SPACE", {
            "Reverberación — una red Schroeder/Dattorro multitap, de una ambiencia corta a una cola larga; pre-delay y amortiguación.",
            "SPACE es la reverb «clásica»; HALL es un FDN de 8 líneas (más densa, estéreo); MEMORY es granular.",
            ""}},
        {"HALL", {
            "Reverb FDN de 8 líneas con matriz de Householder — una cola densa y estéreo, con FREEZE (retención infinita) y pre-delay.",
            "",
            ""}},
        {"LOOPER", {
            "Línea de retardo con HOLD (congela y repite), REVERSE (lee al revés sin clic), AGE (carácter de cinta/BBD) y HEADS (eco multicabeza, estilo Space Echo).",
            "El viejo «TAPE» se volvió este HEADS. FBK cerca de 1 + un TIME largo + varias cabezas = Frippertronics.",
            ""}},
        {"SWIRL", {
            "Efectos de MODULACIÓN — chorus, flanger, ensemble y phaser en un solo módulo (TYPE). Retardos CORTOS modulados por LFO (más el phaser, una cascada de pasa-todo), con carácter BBD en AGE.",
            "RASGO no tenía ninguno. Distinto del LOOPER (línea de retardo, ecos audibles) y de la reverb — aquí se oye el MOVIMIENTO, no el eco.",
            "voz → SWIRL → MASTER engorda; LFO → RATE deja que el barrido respire fuera del compás; FBK cerca de ±1 + AGE = auto-oscila."}},
        {"MEMORY", {
            "Granular — un búfer picado en granos (grano/nube/spray), con posición, tamaño, densidad y FREEZE; texturas y time-stretch.",
            "",
            ""}},
        {"SAMPLER", {
            "Reproductor de rodajas (MPC/Akai) — TRIG dispara un pasaje grabado en vivo (gate REC) o de archivo; varispeed, rodajas + POS, repitch, desgaste.",
            "El SAMPLER salta la posición de lectura (una rodaja); el TURNTABLE lee continuo con inercia; MEMORY es granular.",
            ""}},
        {"TURNTABLE", {
            "Tocadiscos con un plato que tiene masa — el búfer del SAMPLER leído por una velocidad angular con INERCIA: el motor tira despacio (TORQ), la mano empuja (SCR), el freno lo deja rodar (BRK).",
            "SIN cuantización de BPM — el beatmatch es un gesto, como en el vinilo.",
            "LFO → SCR: el disco rasca en compás. ENVOLVENTE → BRK: un tape-stop en la vuelta."}},
        {"MIXER", {
            "Mezclador de 4 canales — nivel (deslizador), paneo y mute por canal, más una salida general, y el ESCENARIO: trayectos de paneo equilibrados por un móvil que pesa el sonido de cada canal.",
            "Los paneos y los niveles son suyos: la Motion Engine solo hace respirar la velocidad y la apertura del ESCENARIO (fuera de MANUAL), cerca del valor de la semilla.",
            ""}},
        {"MASTER", {
            "Etapa de salida estéreo — anchura, guarda de cuerpo y limitador true-peak; el techo del patch.",
            "Exento de la Motion Engine. El botón ESPERA del encabezado es el mute de este módulo.",
            ""}},
        {"SCOPE", {
            "Osciloscopio y medidor que DEVUELVE como CV — altura (YIN), envolvente, centroide espectral, ONSET (un pulso en el ataque); el patch se oye a sí mismo.",
            "El SCOPE mide para reducir (→ un escalar); el BOXCAR mide para reconstruir (→ una onda).",
            "SCOPE.onset ← batería → dispara una ENVOLVENTE al compás del audio; SCOPE.pitch → OSC.pitch afina por lo que entra."}},
        {"NOTE-OUT", {
            "Salida MIDI — convierte gate + 1 V/oct en note on/off, con canal, velocidad y un registro de partitura.",
            "La contraparte de SALIDA de SIGNAL-IN.",
            ""}},
    };
    return table;
}

}  // namespace detail

// Verbete de MÓDULO no idioma pedido, caindo no português quando faltar.
//
// A queda é deliberada e não é preguiça: o português é a língua em que o
// catálogo foi escrito e revisado, e um verbete faltando numa tradução
// deve mostrar o texto CERTO em outra língua, não uma caixa vazia. Só o
// nível de módulo está traduzido; os verbetes de widget continuam em
// português — declarado em `PUBLICACAO.md`.
inline const LearnEntry* lookupLearnModule(const std::string& moduleType,
                                           const Lang lang = Lang::pt) {
    if (const auto* entry = detail::lookupReactiveLearn(moduleType, "", lang))
        return entry;
    const std::string key =
        (moduleType == "AUDIO-IN") ? std::string("SIGNAL-IN") : moduleType;

    if (lang != Lang::pt) {
        const auto& t = (lang == Lang::en) ? detail::moduleLearnTableEn()
                      : (lang == Lang::fr) ? detail::moduleLearnTableFr()
                                           : detail::moduleLearnTableEs();
        const auto i = t.find(key);
        if (i != t.end() && !i->second.quick.empty()) return &i->second;
    }
    const auto& table = detail::moduleLearnTable();
    const auto it = table.find(key);
    return it == table.end() ? nullptr : &it->second;
}

}  // namespace rasgo::panel

// Os lotes de tradução dos verbetes de widget vivem em arquivo próprio —
// eles crescem muito, e misturá-los aqui tornaria este catálogo ilegível.
// A inclusão vai no FIM de propósito: o arquivo de lotes precisa de
// `LearnEntry`, de `LearnTable` e das tabelas mutáveis já declaradas.
#include "panel/LearnWidgetI18n.hpp"
