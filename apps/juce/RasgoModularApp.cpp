// Rasgo Modular — front-end de PRODUÇÃO (JUCE), multiplataforma.
//
// Por que existe: `apps/panel/` é o painel de TESTE — X11 + ALSA, só Linux.
// Publicar exige um caminho de build/execução verificável por plataforma
// (`RASGO_DOCUMENTATION/ESTRATEGIA_DE_PUBLICACAO.md`), e o front-end de
// produção JUCE/web-WASM já estava decidido em `RASGO_MODULAR.md §36.7`
// desde 2026-09-01. Este é o JUCE.
//
// O que ele compartilha com o painel X11 (e por quê):
//  - o motor inteiro (`src/core`, `src/dsp`) — framework-free por projeto;
//  - `src/ui/PanelGeometry.hpp` — a MESMA pegada de widget em mm, pra o
//    clique de um front-end não acertar onde o outro não desenha;
//  - `apps/panel/ModuleCatalog.hpp` e `PatchSeed.hpp` — headers sem
//    dependência de plataforma (o nome `panel/` é histórico; são lógica de
//    aplicação compartilhada, não do painel X11).
//
// O que é dele: o desenho e a entrada. O painel X11 é immediate-mode (um
// `redraw()` que repinta tudo); o `paint()` do JUCE também é — então isto
// é uma transliteração daquele desenho, não um segundo desenho.

#include <juce_audio_utils/juce_audio_utils.h>
#include "MaestrucLink.h"   // regente da família (maestruc.link/1)

#include "panel/assets/rasgo_logo_gray.h"
#include "RasgoWordmark.h"          // o wordmark RASGO na base dos módulos

#include "core/SignalGraph.hpp"
#include "dsp/Loudness.hpp"       // medição BS.1770/EBU R128
#include "dsp/Master.hpp"          // gainReductionDb() — clip-latch do VU
#include "dsp/NoteOut.hpp"        // notas concluídas -> SYSTEM SCORE
#include "dsp/SignalIn.hpp"       // entrada de áudio/MIDI (módulo adaptador)
#include "escalas/BancoEscalas.hpp" // o banco de escalas do Trioio (QUANTIZER)
#include "io/WavWriter.hpp"       // REC: o mesmo .wav do painel X11
#include "juce/StreamingVersion.h" // REC: a versão de entrega (16/11/2026)
#include "panel/ScoreRecorder.hpp"  // SYSTEM SCORE da tomada
#include "panel/ScoreMidi.hpp"      // as notas do NOTE-OUT em .mid
#include "panel/SinkOut.hpp"      // sink + guarda de segurança
#include "panel/LearnCatalog.hpp"
#include "panel/LearnPresentation.hpp"
#include "panel/HeaderHelp.hpp"
#include "panel/ReadingPreferences.hpp"
#include "panel/Instances.hpp"
#include "panel/ModuleCatalog.hpp"
#include "panel/MotionEngine.hpp"    // VARIA
#include "panel/PatchGenetics.hpp"   // MUTA / EVOLUI / CRUZA
#include "panel/PatchSeed.hpp"
#include "panel/SeedBalance.hpp"  // equilibra o volume entre seeds
#include "panel/StartupPolicy.hpp" // como o app abre (botão ABRE)
#include "panel/UiLanguage.hpp"
#include "panel/WindowPolicy.hpp"   // mesma política de abertura do painel X11
#include "ui/CableGeometry.hpp"
#include "ui/CompactPanel.hpp"
#include "ui/OutputLights.hpp"
#include "ui/PanelGeometry.hpp"
#include "ui/PrimaryControl.hpp"
#include "ui/Attenuverter.hpp"
#include "ui/ValueTip.hpp"
#include "ui/ScopeTrace.hpp"
#include "ui/Shortcuts.hpp"        // tabela ÚNICA de atalhos (testada)

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <mutex>
#include <random>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace {

using namespace rasgo::modular;
namespace ui = rasgo::ui;

// Nó terminal do grafo (o que o áudio lê). Mesmo `Out` do painel X11 e das
// peças de `examples/` — trivial de propósito.
// O sink `OUT` mora em `panel/SinkOut.hpp` — os dois front-ends usam o
// MESMO nó, e é ele que carrega a guarda de segurança da saída.
using Out = rasgo::panel::SinkOut;

// Tokens de cor por função. A paleta histórica vem do painel X11; no
// front-end de produção o texto foi clareado após o retorno de legibilidade.
// ---- texto: SEMPRE por aqui -------------------------------------------
// `juce::String(const char*)` NÃO é UTF-8 — o construtor documenta que
// aceita só ASCII de 7 bits e converte byte a byte por `CharPointer_ASCII`.
// Passar UTF-8 por ele dá mojibake de dupla codificação (verificado nesta
// versão do JUCE: "SAÍDA · relação" vira "SAÃDA Â· relaÃ§Ã£o"). Como
// quase todo texto deste projeto é português com acento — rótulos, LEARN,
// tutorial, créditos —, qualquer construção descuidada aparece na tela.
//
// `u8()` é o único caminho permitido para levar texto do projeto à tela.
// Aceita `const char*` e `std::string`; nunca use `juce::String(...)`
// direto sobre texto que possa ter acento.
inline juce::String u8(const char* s) { return juce::String::fromUTF8(s); }
inline juce::String u8(const std::string& s) {
    return juce::String::fromUTF8(s.c_str(), static_cast<int>(s.size()));
}

inline juce::File applicationDataDir() {
    // JUCE neste SDK lê XDG_CONFIG_HOME de user-dirs.dirs, não do ambiente.
    // Exportação precisa isolar também diagnósticos e leitura de preferências.
    if (std::getenv("RASGO_EXPORTAR_PATCH")) {
        static const juce::File isolated = [] {
            const char* path = std::getenv("RASGO_EXPORTAR_CONFIG");
            if (path && *path && juce::File::isAbsolutePath(u8(path))) return juce::File(u8(path));
            return juce::File::getSpecialLocation(juce::File::tempDirectory)
                .getNonexistentChildFile("rasgo-panel-export", "", false);
        }();
        isolated.createDirectory();
        return isolated;
    }
    auto directory = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                         .getChildFile("rasgo-modular");
    directory.createDirectory();
    return directory;
}

struct Tokens {
    juce::Colour bg{0xff131a1a}, surface{0xff262b36}, recessed{0xff0e1015},
        line{0xff485060}, textPrimary{rasgo::panel::kLearnTextPrimary},
        textSecondary{rasgo::panel::kLearnTextSecondary},
        accent{0xffd8dde6} /* prata: o laranja saiu de vez (autor, 27/11/2026) */, warning{0xffff6b5b},
        // REC aceso: vermelho de gravação, não o laranja de "ligado" dos
        // outros botões — pedido do autor, 2 out. 2026. O `warning` (coral)
        // ao lado do laranja não chegava a ler como vermelho.
        recording{0xffe0362c};
};
const Tokens T;

// ---- o instrumento: grafo, sink e o patch de partida -------------------
// Espelha a montagem do painel X11 (`panel_main.cpp`, seção "rack cheio"):
// instancia o catálogo inteiro, cria o `Out`, liga a voz mínima e deixa o
// `setActiveOutput` podar o que não chega à saída (os módulos órfãos do
// catálogo não custam DSP por bloco).
struct Rack {
    SignalGraph graph;
    std::mutex gmx;                       // ver a disciplina de lock abaixo
    std::size_t sink = 0;
    std::vector<std::size_t> shown;       // ordem de exibição no rack
    std::map<std::string, std::size_t> byType;
    std::vector<std::string> factoryTypes;   // ordem do rack de fábrica (build)

    // Telemetria dos `Display`. `scopes` é escrito pelo THREAD DE ÁUDIO
    // sob `gmx`; `scopeSnap` é a cópia que a UI desenha, tirada sem
    // bloquear (`try_lock`) — se o áudio estiver com o lock, a UI redesenha
    // o quadro anterior e segue. Mesma disciplina do painel X11: a imagem
    // pode atrasar um quadro, o áudio nunca espera a imagem.
    std::map<std::size_t, rasgo::ui::ScopeTrace> scopes;
    std::map<std::size_t, rasgo::ui::ScopeTrace> scopeSnap;
    // as luzes das saídas como a UI as mostra (lidas de `scopeSnap` a cada
    // quadro e caindo devagar, `ui::lightFollow`); só a UI mexe aqui
    std::map<std::size_t, std::array<float, rasgo::ui::ScopeTrace::kLights>> lightShown;

    // Instantâneo dos cabos PARA DESENHO. A UI desenha a partir daqui e
    // NÃO trava o grafo no `paint` — travar 30×/s fazia o thread de áudio
    // perder a corrida pelo `try_lock` o tempo todo, e cada bloco perdido
    // é um bloco reemitido com fade: o resultado eram cliques audíveis.
    // O painel X11 nunca travou o grafo pra desenhar cabo; aqui foi
    // regressão minha.
    struct CableView {
        std::size_t source = 0, sourcePort = 0, target = 0, targetPort = 0;
        bool ruptured = false;
        bool hasRelation = false;
        Relation relation{};
        float amount = 0.0f, conductance = 0.0f;
        std::size_t companionNode = 0, companionPort = 0;
        float gain = 1.0f;
        bool conducting = true;   // o sorteio de condução, neste quadro
        bool feedback = false;    // fecha um laço (atrasado um bloco)
    };
    std::vector<CableView> cableSnap;

    void snapshotCables() {            // chamado sob o try_lock do timer
        cableSnap.clear();
        cableSnap.reserve(graph.cableCount());
        for (std::size_t i = 0; i < graph.cableCount(); ++i) {
            const Cable& c = graph.cable(i);
            CableView v;
            v.source = c.source().node;   v.sourcePort = c.source().port;
            v.target = c.target().node;   v.targetPort = c.target().port;
            v.ruptured = c.state() == CableState::Ruptured;
            v.hasRelation = c.hasRelation();
            v.relation = c.relation();
            v.amount = c.relationAmount();
            v.conductance = c.conductance();
            v.companionNode = c.companion().node;
            v.companionPort = c.companion().port;
            v.gain = c.gain();
            v.conducting = c.conductingNow();
            v.feedback = c.isFeedback();
            cableSnap.push_back(v);
        }
    }

    // Cache de `Panel` por nó. `Signal::panel()` CONSTRÓI a descrição do
    // painel a cada chamada; `relayout()` a pedia para todos os módulos, e
    // `relayout()` roda a cada evento de arrasto de módulo — `mouseDrag`
    // no JUCE dispara por evento do mouse (centenas por segundo, não uma
    // vez por quadro como o laço do X11). Eram dezenas de milhares de
    // construções por segundo: a interface parava de responder.
    std::map<std::size_t, Panel> panelCache;
    bool compact = false;   // a vista COMPACTA (botão do cabeçalho, src/ui/CompactPanel.hpp)
    const Panel& panelOf(const std::size_t id) {
        const auto it = panelCache.find(id);
        if (it != panelCache.end()) return it->second;
        Panel p = graph.node(id).panel();
        rasgo::ui::centerPanel(p, graph.node(id).type());
        if (compact) rasgo::ui::compactPanel(p, graph.node(id).type());
        else rasgo::ui::knobSizes(p, graph.node(id).type());
        return panelCache.emplace(id, std::move(p)).first->second;
    }
    void invalidatePanels() { panelCache.clear(); }

    void allocScopes() {                  // pré-aloca FORA do thread de áudio
        for (const auto id : shown) scopes[id];
    }

    // VARIA — variação ao vivo dos parâmetros. O motor é o mesmo header
    // framework-free do painel X11 (`panel/MotionEngine.hpp`): aqui só
    // mora a fiação.
    rasgo::panel::MotionEngine motion;
    bool motionOn = true;
    std::uint64_t curSeed = 0;            // 0 = patch editado à mão
    std::atomic<float> outRms{0.0f};      // energia p/ o duck do VARIA

    // Últimos parâmetros de `prepare`. Toda mudança de TOPOLOGIA
    // (connect/disconnect) precisa ser seguida de `prepare` — é ele que
    // recalcula a ordem de processamento e os buffers. Sem isso o cabo
    // entra no grafo mas não passa a valer: foi exatamente o bug de "não
    // consigo cabear nem descabear" no front-end JUCE.
    float sampleRate = 48000.0f;
    std::size_t blockFrames = 256;

    // REC — acumula em memória (reserva de ~4 min estéreo) e escreve o
    // .wav ao parar, como o painel X11. O `insert` no thread de áudio é
    // memcpy dentro de capacidade já reservada; auto-para quando a
    // reserva enche, pra nunca realocar em tempo real. Mover pra uma
    // thread escritora continua pendente nos DOIS front-ends.
    // Loudness da SAÍDA (BS.1770-4). Alimentado pelo thread de áudio com
    // o mesmo par que vai pro dispositivo, então mede o que se ouve — não
    // uma estimativa de algum ponto interno. É medidor: não toca no sinal
    // em lugar nenhum, e nada aqui normaliza nada automaticamente
    // (`SAIDA_AUDIO_COMUM.md §3`: loudness informa a decisão).
    LoudnessMeter loudness;
    std::atomic<float> lufsM{LoudnessMeter::kSilence};
    std::atomic<float> lufsS{LoudnessMeter::kSilence};
    std::atomic<float> lufsI{LoudnessMeter::kSilence};
    std::atomic<float> lufsTP{-120.0f};   // true-peak, dBTP

    // BLOCOS FAMINTOS: quantas vezes o thread de áudio não conseguiu o
    // grafo e teve de reemitir o bloco anterior.
    //
    // Existe porque isso acontecia em SILÊNCIO. O autor relatou estalos
    // em 23 set. 2026; o render sem janela não os reproduziu (zero
    // descontinuidades em 60 s, com e sem VARIA), então não são do DSP.
    // Sobrou a suspeita de disputa pelo lock — a interface consome 47% de
    // um núcleo repintando tudo a 30 Hz e toma o `gmx` para desenhar.
    // Reemitir bloco é descontinuidade, e descontinuidade é estalo.
    //
    // Sem contador isso é hipótese; com contador é fato ou não é. O
    // número aparece no cartão SOBRE, ao lado das leituras de loudness,
    // para poder ser comparado com o que o ouvido escuta.
    std::atomic<unsigned> starvedBlocks{0};

    // ---- taps de gravação (`SAIDA_AUDIO_COMUM.md §3/§4`) --------------
    // `post-safety` é o que se ouviu — depois do limitador, do teto, de
    // tudo. `pre-safety` é o mesmo sinal ANTES da proteção de saída.
    // Gravar só o primeiro faz o limitador esconder justamente a dinâmica
    // que se queria examinar; gravar só o segundo mente sobre o que saiu
    // pelos alto-falantes. Por isso os dois são nomeados e escolhíveis, e
    // por isso o padrão é `post` — o que se ouviu é o que se grava, salvo
    // pedido explícito.
    enum class RecTap { post, pre, both };
    RecTap recTap = RecTap::post;

    std::atomic<bool> recording{false};
    // quadros gravados na tomada atual — escrito pelo thread de áudio, lido
    // pelo cabeçalho para o contador do REC (ler `recBuf.size()` da
    // interface seria corrida com o `push_back` do áudio)
    std::atomic<std::uint64_t> recFrames{0};
    static constexpr double kRecMaxSeconds = 240.0;   // 4 min (decisão do autor)
    std::vector<float> recBuf;       // post-safety
    std::vector<float> recPreBuf;    // pre-safety
    void reserveRec() {
        const auto n = static_cast<std::size_t>(sampleRate) * 2
                     * static_cast<std::size_t>(kRecMaxSeconds);
        if (recTap != RecTap::pre)  recBuf.reserve(n);
        if (recTap != RecTap::post) recPreBuf.reserve(n);
    }

    // nó MASTER de onde sai o tap `pre-safety`, achado uma vez só —
    // varrer o grafo comparando strings a cada bloco seria trabalho de
    // thread de áudio pra uma resposta que não muda
    std::size_t masterTapNode = static_cast<std::size_t>(-1);
    void findMasterTap() {
        masterTapNode = static_cast<std::size_t>(-1);
        for (const auto id : shown)
            if (graph.node(id).type() == "MASTER") { masterTapNode = id; return; }
    }

    // SYSTEM SCORE da tomada (§5 do estudo): a topologia no instante em
    // que a gravação começa, mais o que acontece enquanto ela corre. O
    // tempo é SEMPRE amostras já gravadas / taxa — nunca relógio de
    // parede: assim o score é relativo à TOMADA, não ao patch, e um
    // `.wav` e o seu `.score.txt` continuam alinhados mesmo se a interface
    // engasgar. Mesma regra do painel X11.
    rasgo::panel::ScoreRecorder score;
    double recElapsed() const {
        return static_cast<double>(recBuf.size()) / 2.0
             / static_cast<double>(sampleRate);
    }

    // Lê as notas que os módulos NoteOut fecharam neste bloco. Chamado do
    // thread de áudio sob `gmx`, como no painel X11 — `takeCompletedNote`
    // é feito pra ser chamado de FORA do `process()`.
    void collectNotes() {
        if (!recording.load(std::memory_order_relaxed)) return;
        const double now = recElapsed();
        for (const auto id : shown) {
            auto* no = dynamic_cast<rasgo::modular::NoteOut*>(&graph.node(id));
            if (no == nullptr) continue;
            rasgo::modular::NoteOut::CompletedNote cn;
            while (no->takeCompletedNote(cn))
                score.note(now - cn.durationSeconds, id, cn.pitch,
                           cn.velocity, cn.durationSeconds, cn.accent);
        }
    }
    void reprepare() { graph.prepare(sampleRate, 2, blockFrames); }

    void populateMotion() { motion.inhabit(graph, curSeed, shown); }

    // ---- desfazer -----------------------------------------------------
    // Um anel de fotografias do patch. Como o motor já serializa o grafo
    // inteiro em texto (`serialize`/`deserialize`), não é preciso escrever
    // a inversa de cada ação — o que seria a parte cara e a parte que
    // envelhece mal, porque toda ação nova teria que lembrar de escrever a
    // sua. Aqui, qualquer ação destrutiva chama `pushUndo()` antes e
    // pronto.
    //
    // Por que isto importa mais que um botão de limpar: MUTA, EVOLUI,
    // CRUZA e SEED reescrevem o patch inteiro de uma vez. Sem volta, são
    // porta de mão única — e o efeito prático é que o músico deixa de
    // apertá-los, que é o oposto do que este instrumento quer.
    static constexpr std::size_t kUndoDepth = 24;
    std::vector<std::string> undoStack;

    std::string snapshot() const {
        std::string t = graph.serialize();
        t += "seed " + std::to_string(curSeed) + "\n";
        t += "panel shown";
        for (const auto id : shown) t += ' ' + std::to_string(id);
        t += '\n';
        return t;
    }
    // chamar SEM o lock (ele é tomado aqui)
    void pushUndo() {
        std::lock_guard<std::mutex> lk(gmx);
        undoStack.push_back(snapshot());
        if (undoStack.size() > kUndoDepth)
            undoStack.erase(undoStack.begin());
    }
    bool canUndo() const { return !undoStack.empty(); }

    // DESCABEAR — começar o patch do zero, à mão.
    //
    // Tira os CABOS, não os módulos: neste instrumento o rack é o conjunto
    // de módulos disponíveis e o PATCH é o cabeamento. Depois disto o
    // músico continua com um de cada módulo na case, todos mudos, e
    // constrói a peça ligação por ligação — que é o estado que o tutorial
    // sempre descreveu como ponto de partida manual.
    //
    // O Rasgo Modular abre TOCANDO, e isso é identidade: não existe folha
    // em branco por omissão. Mas "não por omissão" é diferente de "não
    // existe" — sem isto, descabear à mão eram dezenas de cliques. Aqui a
    // folha em branco é um ato DELIBERADO, não o estado inicial.
    //
    // Nada é removido do grafo, e `setActiveOutput` poda o que não chega à
    // saída: sem cabos, o rack não custa DSP.
    void clearCables() {
        std::lock_guard<std::mutex> lk(gmx);
        for (std::size_t i = graph.cableCount(); i-- > 0;) {
            const auto& c = graph.cable(i);
            // A ligação FINAL (MASTER → saída de som) fica. A saída é um nó
            // que não aparece no rack: tirada essa ligação, não havia como
            // refazê-la, e o patch ficava mudo até um SEED ou DESFAZ — o
            // "construir do zero" do tutorial não funcionava (achado em 3
            // out. 2026, ao escrever o guia do site). É o cabo da caixa de
            // som do instrumento: descabear não o tira.
            if (c.target().node == sink) continue;
            graph.disconnect(c.target().node, c.target().port);
        }
        cableSnap.clear();
        // O seed NÃO é jogado fora. Descabear é uma EDIÇÃO como qualquer
        // outra, e o seed que gerou o patch continua sendo um ponto de
        // retorno válido — aliás o mais útil justamente aqui. Zerá-lo
        // fazia o botão REPOR sumir no instante em que ele mais serviria,
        // e era incoerente com o resto: ligar e cortar cabos à mão nunca
        // zerou o seed. (Achado do autor, 20 set. 2026: pressionou `n` e
        // depois `r`, e o `r` corretamente não fez nada.)
        allRuptured = false;
        reprepare();
        graph.setActiveOutput(sink);
    }

    // [espaço] — rompe/reata TODOS os cabos de uma vez (gesto grande). É
    // ISTO que muda a cor dos cabos (todos viram tracejado de `warning`);
    // o STANDBY nunca fez isso, nem aqui nem no painel X11 — ele silencia
    // a saída com rampa e deixa o patch correndo por baixo.
    bool allRuptured = false;
    void toggleRupture() {
        std::lock_guard<std::mutex> lk(gmx);
        allRuptured = !allRuptured;
        for (std::size_t i = 0; i < graph.cableCount(); ++i) {
            if (allRuptured) graph.cable(i).rupture();
            else             graph.cable(i).reconnect();
        }
    }

    // FREEZE automático de MIXER/MASTER em toda operação genética —
    // mitigação documentada em `PatchGenetics.hpp`: sem ela, uma mutação
    // no ganho de saída troca a variação musical por um susto.
    void freezeMixMaster(std::unordered_set<std::size_t>& frozen) {
        for (std::size_t i = 0; i < graph.nodeCount(); ++i) {
            const std::string t = graph.node(i).type();
            if (t == "MIXER" || t == "MASTER") frozen.insert(i);
        }
    }
    // histórico LENTO dos visores polar e de fase (`visores.js`, variações
    // aprovadas em 27/11/2026): um ponto a cada 1536 amostras (~4 s nos
    // 128 lugares) — os moduladores se movem em segundos, a onda guarda ms
    std::size_t slowFrames_ = 0;
    static bool slowDisplay(const std::string& t) {
        return t == "POLYGON" || t == "ORBIT" || t == "EPICYCLE" || t == "SEASON"
            || t == "CHAOS" || t == "DRIFT";
    }
    void feedScopes(const std::size_t block) {   // chamado sob `gmx`, no áudio
        const std::size_t stride = std::max<std::size_t>(1, block / 44);
        slowFrames_ += block;
        const bool slowTick = slowFrames_ >= 1536;
        if (slowTick) slowFrames_ = 0;
        for (const auto id : shown) {
            if (graph.node(id).outputCount() == 0) continue;
            const AudioBlock* ob = graph.lastOutput(id, 0);
            if (!ob) continue;
            const auto it = scopes.find(id);
            if (it == scopes.end()) continue;
            // as luzes: o pico com sinal de cada saída (`ui/OutputLights.hpp`)
            for (std::size_t p = 0; p < std::min(graph.node(id).outputCount(), ui::ScopeTrace::kLights); ++p)
                if (const AudioBlock* lb = graph.lastOutput(id, p))
                    it->second.outPeak[p] = ui::blockSignedPeak(*lb, it->second.outPeak[p]);
            for (std::size_t i = 0; i < ob->frames(); i += stride)
                it->second.push(ob->at(0, i));
            if (slowDisplay(graph.node(id).type())) {
                if (slowTick) {
                    const AudioBlock* o1 = graph.node(id).outputCount() > 1 ? graph.lastOutput(id, 1) : nullptr;
                    it->second.pushLanes(ob->at(0, ob->frames() - 1),
                                         o1 && o1->frames() ? o1->at(0, o1->frames() - 1) : 0.0f, 0.0f, 0.0f);
                }
            } else if (graph.node(id).outputCount() >= 4
                && graph.node(id).type() == "TRIGSEQ") {
                const AudioBlock* o1 = graph.lastOutput(id, 1);
                const AudioBlock* o2 = graph.lastOutput(id, 2);
                const AudioBlock* o3 = graph.lastOutput(id, 3);
                if (o1 && o2 && o3)
                    for (std::size_t i = 0; i < ob->frames(); i += stride)
                        it->second.pushLanes(ob->at(0, i), o1->at(0, i),
                                             o2->at(0, i), o3->at(0, i));
            } else if (graph.node(id).type() == "LISTEN") {
                const auto* low = graph.lastOutput(id, 1);
                const auto* mid = graph.lastOutput(id, 2);
                const auto* high = graph.lastOutput(id, 3);
                const auto* lh = graph.lastOutput(id, 4);
                const auto* mh = graph.lastOutput(id, 5);
                const auto* hh = graph.lastOutput(id, 6);
                if (low && mid && high && lh && mh && hh)
                    for (std::size_t i = 0; i < ob->frames(); i += stride) {
                        const int mask = (lh->at(0, i) >= 0.5f ? 1 : 0)
                                       | (mh->at(0, i) >= 0.5f ? 2 : 0)
                                       | (hh->at(0, i) >= 0.5f ? 4 : 0);
                        it->second.pushLanes(low->at(0, i), mid->at(0, i),
                                             high->at(0, i), static_cast<float>(mask));
                    }
            } else if (graph.node(id).type() == "DYNAMICS") {
                // Uma entrada por bloco, como o ARP: ENV (o último valor)
                // e GR (o máximo do bloco — um golpe curto não some).
                const auto* env = graph.lastOutput(id, 1);
                const auto* gr = graph.lastOutput(id, 2);
                if (env && gr && env->frames() > 0) {
                    float r = 0.0f;
                    for (std::size_t i = 0; i < gr->frames(); ++i)
                        r = std::max(r, gr->at(0, i));
                    it->second.pushLanes(env->at(0, env->frames() - 1), r, 0.0f, 0.0f);
                }
            } else if (graph.node(id).type() == "CELL") {
                // a linha de células (como float exato, 24 bits) e o tamanho
                if (const auto* cell = dynamic_cast<const rasgo::modular::Cell*>(&graph.node(id)))
                    it->second.pushLanes(cell->rowAsFloat(),
                                         graph.node(id).parameterValue("cells"), 0.0f, 0.0f);
            } else if (graph.node(id).type() == "MOUSSE") {
                const auto* depth = graph.lastOutput(id, 0);
                if (depth && depth->frames() > 0)
                    it->second.pushLanes(depth->at(0, depth->frames() - 1), 0.0f, 0.0f, 0.0f);
            } else if (graph.node(id).type() == "COHERENCE") {
                // ordem, pressão e o colapso (máximo do bloco), um por bloco
                const auto* ord = graph.lastOutput(id, 0);
                const auto* pres = graph.lastOutput(id, 1);
                const auto* col = graph.lastOutput(id, 2);
                if (ord && pres && col && ord->frames() > 0) {
                    float c = 0.0f;
                    for (std::size_t i = 0; i < col->frames(); ++i) c = std::max(c, col->at(0, i));
                    const std::size_t last = ord->frames() - 1;
                    it->second.pushLanes(ord->at(0, last), pres->at(0, last), c, 0.0f);
                }
            } else if (graph.node(id).type() == "MIXER") {
                // PALCO: o lugar de cada canal, um registro por bloco (o
                // rastro mostra o trajeto dos últimos segundos)
                if (const auto* mx = dynamic_cast<const rasgo::modular::Mixer*>(&graph.node(id)))
                    it->second.pushLanes(mx->stagePosition(0), mx->stagePosition(1),
                                         mx->stagePosition(2), mx->stagePosition(3));
            } else if (graph.node(id).type() == "PENDULUM") {
                const auto* x1 = graph.lastOutput(id, 0);
                const auto* y1 = graph.lastOutput(id, 1);
                const auto* x2 = graph.lastOutput(id, 2);
                const auto* y2 = graph.lastOutput(id, 3);
                if (x1 && y1 && x2 && y2 && x1->frames() > 0) {
                    const std::size_t last = x1->frames() - 1;
                    it->second.pushLanes(x1->at(0, last), y1->at(0, last), x2->at(0, last), y2->at(0, last));
                }
            } else if (graph.node(id).type() == "BOUNCE") {
                const auto* gate = graph.lastOutput(id, 0);
                const auto* h1 = graph.lastOutput(id, 2);
                const auto* h2 = graph.lastOutput(id, 3);
                const auto* h3 = graph.lastOutput(id, 4);
                if (gate && h1 && h2 && h3 && gate->frames() > 0) {
                    const std::size_t last = gate->frames() - 1;
                    it->second.pushLanes(h1->at(0, last), h2->at(0, last), h3->at(0, last),
                                         graph.node(id).parameterValue("balls"));
                }
            } else if (graph.node(id).type() == "ARP" || graph.node(id).type() == "MARKOV") {
                // Uma entrada por bloco (não por stride): os 128 lugares
                // cobrem ~1,4 s a 512 amostras — o bastante para ver as
                // notas do arpejo, que no anel da onda (~20 ms) seria uma
                // linha reta. Gate = o máximo do bloco (nenhum passo some).
                const auto* gate = graph.lastOutput(id, 1);
                if (gate && ob->frames() > 0) {
                    float g = 0.0f;
                    for (std::size_t i = 0; i < gate->frames(); ++i)
                        g = std::max(g, gate->at(0, i));
                    it->second.pushLanes(ob->at(0, ob->frames() - 1), g, 0.0f, 0.0f);
                }
            } else if (graph.node(id).type() == "PHRASE") {
                const auto* gate = graph.lastOutput(id, 1);
                const auto* accent = graph.lastOutput(id, 2);
                const auto* phase = graph.lastOutput(id, 4);
                if (gate && accent && phase)
                    for (std::size_t i = 0; i < ob->frames(); i += stride)
                        it->second.pushLanes(ob->at(0, i), gate->at(0, i),
                                             accent->at(0, i), phase->at(0, i));
            }
        }
    }

    void build() {
        for (const auto& fam : rasgo::panel::seedModuleCatalog())
            for (const char* t : fam.types) {
                auto n = rasgo::panel::makeModule(t);
                if (!n) continue;
                byType[t] = graph.add(std::move(n));
            }
        for (const auto& fam : rasgo::panel::moduleCatalog()) {
            std::vector<const char*> ordered(fam.types.begin(), fam.types.end());
            rasgo::panel::sortFamilyForDisplay(ordered);
            for (const char* t : ordered) {
                const auto it = byType.find(t);
                if (it != byType.end()) shown.push_back(it->second);
            }
        }
        sink = graph.add(std::make_unique<Out>());
        factoryTypes.clear();
        for (std::size_t i = 0; i < sink; ++i) factoryTypes.push_back(graph.node(i).type());

        // voz mínima ligada — o instrumento SOA ao abrir (identidade do
        // Rasgo Modular: não existe folha em branco silenciosa)
        auto at = [&](const char* t) { return byType.at(t); };
        graph.node(at("CLOCK")).setParameter("bpm", 96.0f);
        graph.node(at("CLOCK")).setParameter("mult", 2.0f);
        graph.node(at("CLOCK")).setParameter("fill", 7.0f);
        graph.node(at("CLOCK")).setParameter("drift", 0.25f);
        graph.node(at("OSC")).setParameter("freq", 110.0f);
        graph.node(at("OSC")).setParameter("drift", 0.12f);
        graph.node(at("FILTER")).setParameter("cutoff", 420.0f);
        graph.node(at("FILTER")).setParameter("resonance", 0.35f);
        graph.node(at("ENVELOPE")).setParameter("mode", 1.0f);
        graph.node(at("ENVELOPE")).setParameter("attack", 0.006f);
        graph.node(at("ENVELOPE")).setParameter("decay", 0.30f);
        graph.connect(at("CLOCK"), 1, at("ENVELOPE"), 1);
        graph.connect(at("OSC"), 2, at("FILTER"), 0);
        graph.connect(at("FILTER"), 3, at("ENVELOPE"), 0);
        graph.connect(at("ENVELOPE"), 0, at("MIXER"), 0);
        graph.connect(at("MIXER"), 0, at("MASTER"), 0);
        graph.connect(at("MASTER"), 0, sink, 0);
        graph.connect(at("ENVELOPE"), 1, at("FILTER"), 1, /*feedback=*/true);
        graph.setActiveOutput(sink);
    }

    // Mesma sequência do painel X11 (`applySeed`): semeia, reprepara e
    // reancora a saída ativa. `seedPatch` refaz o patch inteiro sobre o
    // grafo já montado — é seguro chamar de novo.
    // Os parâmetros NÃO sombreiam mais os membros `sampleRate`/
    // `blockFrames`: preparar com um valor e deixar o membro com outro
    // faria o próximo `reprepare()` (todo connect/disconnect passa por
    // ele) reconfigurar o grafo com uma taxa diferente da do dispositivo.
    // Instâncias da seed (11/11/2026): depois de semear, o rack mostra as
    // CÓPIAS (2ª instância de um tipo) que a seed cabeou e esconde as que
    // ficaram sem cabo — o rack é "um de cada + as cópias em uso". Chamado
    // com `gmx` tomado.
    void syncSeedCopies() {
        const std::size_t n = graph.nodeCount();
        std::vector<char> wired(n, 0);
        for (std::size_t i = 0; i < graph.cableCount(); ++i) {
            const auto& c = graph.cable(i);
            if (c.source().node < n) wired[c.source().node] = 1;
            if (c.target().node < n) wired[c.target().node] = 1;
        }
        for (std::size_t id = 0; id < n; ++id) {
            if (id == sink) continue;
            const std::string t = graph.node(id).type();
            bool earlier = false;
            for (std::size_t j = 0; j < id && !earlier; ++j)
                earlier = graph.node(j).type() == t;
            if (!earlier) continue;                     // a 1ª instância fica
            const bool isShown = std::find(shown.begin(), shown.end(), id) != shown.end();
            if (wired[id] && !isShown) {
                const auto at = rasgo::panel::moduleInsertionIndex(
                    shown, t, [this](std::size_t i) { return graph.node(i).type(); });
                shown.insert(shown.begin() + static_cast<std::ptrdiff_t>(at), id);
                scopes[id];
            } else if (!wired[id] && isShown) {
                shown.erase(std::remove(shown.begin(), shown.end(), id), shown.end());
                scopes.erase(id);
            }
        }
    }

    // REGISTRO DAS SEEDS ABERTAS (11/11/2026, pedido do autor: "faça o
    // registro das seeds abertas"). Uma linha por seed em
    // `<dados do app>/seeds.log`: data e hora, número, vozes do conjunto,
    // cópias em uso, módulos e cabos ligados, modo do PALCO — para voltar a
    // uma seed que soou bem. Só acrescenta; acima de ~1 MB guarda a metade
    // mais nova. Chamado no fim de `applySeed` (thread da interface).
    void logSeedOpened(const std::uint64_t s) {
        const std::size_t n = graph.nodeCount();
        std::vector<char> wired(n, 0);
        for (std::size_t i = 0; i < graph.cableCount(); ++i) {
            const auto& c = graph.cable(i);
            if (c.source().node < n) wired[c.source().node] = 1;
            if (c.target().node < n) wired[c.target().node] = 1;
        }
        int modules = 0;
        std::string copies, stage = "MANUAL";
        for (std::size_t id = 0; id < n; ++id) {
            if (id == sink || !wired[id]) continue;
            ++modules;
            const std::string t = graph.node(id).type();
            bool earlier = false;
            for (std::size_t j = 0; j < id && !earlier; ++j)
                earlier = graph.node(j).type() == t;
            if (earlier) copies += (copies.empty() ? "" : ", ") + t + " 2";
            if (t == "MIXER") {
                static const char* kModes[5] = {"MANUAL", "RODA", "CANONE", "GESTO", "PENDULO"};
                const int md = std::clamp(static_cast<int>(std::lround(
                    graph.node(id).parameterValue("stage"))), 0, 4);
                stage = kModes[md];
            }
        }
        // as REGRAS da seed (11/11/2026): o papel de limite, o Heisenberg,
        // e a escada/acento na voz grave — lidos do patch que soa
        std::string limits, extras;
        for (std::size_t i = 0; i < n; ++i) {
            if (i == sink || !wired[i]) continue;
            const std::string t = graph.node(i).type();
            auto add = [&](std::string& dst, const char* what) {
                if (dst.find(what) == std::string::npos) dst += (dst.empty() ? "" : ",") + std::string(what);
            };
            if (t == "APOCRIFO") add(limits, "CITACAO");
            if (t == "COHERENCE") add(limits, "ORDEM");
            if (t == "BLEFE") add(limits, "CONFIANCA");
            if (t == "HARMONY") add(limits, "MODULACAO");
            if (t == "ADDITIVE" && graph.node(i).parameterValue("tension") > 0.0f) add(limits, "RASGO");
            if (t == "LADDER") add(extras, "LADDER");
            if (t == "ACCENT") add(extras, "ACCENT");
        }
        const float hb = rasgo::panel::seedHeisenberg(s);
        const auto id = rasgo::panel::seedIdentity(s);
        const juce::String line = juce::Time::getCurrentTime().formatted("%Y-%m-%d %H:%M:%S")
            + "  seed " + juce::String(static_cast<juce::uint64>(s))
            + "  vozes " + juce::String(id.ensemble)
            + "  modulos " + juce::String(modules)
            + "  cabos " + juce::String(static_cast<int>(graph.cableCount()))
            + "  palco " + juce::String(stage)
            + "  copias " + u8(copies.empty() ? std::string("-") : copies)
            + "  limite " + u8(limits.empty() ? std::string("-") : limits)
            + "  heisenberg " + (hb < 0.0f ? juce::String("-") : juce::String(hb, 2))
            + (extras.empty() ? juce::String() : "  " + u8(extras)) + "\n";
        const juce::File f = applicationDataDir().getChildFile("seeds.log");
        if (f.getSize() > 1024 * 1024) {
            const juce::String all = f.loadFileAsString();
            f.replaceWithText(all.substring(all.length() / 2));
        }
        f.appendText(line, false, false, "\n");
    }

    void applySeed(std::uint64_t s, double sr, std::size_t block) {
        std::lock_guard<std::mutex> lk(gmx);
        sampleRate = static_cast<float>(sr);
        blockFrames = block;
        const rasgo::panel::SeedModuleFactory fabrica =
            [](const std::string& t) { return rasgo::panel::makeModule(t); };
        // RACK DE FÁBRICA ANTES DA SEED (11/11/2026). Abrir um patch (.rmp)
        // troca o rack inteiro pelos módulos daquele patch; o SEED seguinte
        // compunha só com eles. Achado do autor depois de abrir um patch de
        // prova de 13 módulos: as seeds ficaram pequenas, sempre LADDER/
        // ACCENT/VCA, "mais didático e menos musical", com módulos sobrando
        // sem cabo. A mesma seed tem de dar o mesmo patch (test_seed_
        // identity): se o rack não começa pelo rack de fábrica, na ordem de
        // fábrica, ele é refeito. O patch anterior continua no DESFAZ.
        {
            bool factory = !factoryTypes.empty() && graph.nodeCount() > factoryTypes.size();
            for (std::size_t i = 0; factory && i < factoryTypes.size(); ++i)
                factory = graph.node(i).type() == factoryTypes[i];
            factory = factory && graph.node(factoryTypes.size()).type() == "OUT";
            if (!factory) {
                graph = rasgo::modular::SignalGraph{};
                byType.clear();
                shown.clear();
                scopes.clear();
                scopeSnap.clear();
                cableSnap.clear();
                invalidatePanels();
                build();
                allocScopes();
            }
        }
        try {
            rasgo::panel::seedPatch(graph, s, 0, fabrica);
        } catch (const std::exception& e) {
            std::fprintf(stderr, "[seed %llu] %s — voltando ao seed 1\n",
                         static_cast<unsigned long long>(s), e.what());
            rasgo::panel::seedPatch(graph, 1, 0, fabrica);
        }
        syncSeedCopies();
        invalidatePanels();
        reprepare();
        graph.setActiveOutput(sink);

        // EQUILÍBRIO DE VOLUME entre seeds. Achado da sessão de escuta do
        // autor (23 set. 2026): seeds abrindo tão fracos que era preciso
        // subir as caixas para perceber que havia som. Medido em 40
        // seeds: 52,7 LU de dispersão. Um instrumento cuja identidade é
        // SOAR AO ABRIR não pode abrir inaudível.
        //
        // Roda UMA VEZ, aqui, quando o patch nasce — não é normalização
        // ao vivo (ver a explicação longa em `SeedBalance.hpp`), e é
        // determinística: o mesmo seed dá o mesmo ganho.
        rasgo::panel::balanceSeedLevel(graph, s, sampleRate, blockFrames);
        logSeedOpened(s);

        // Seed trocada DURANTE a tomada: o nome do arquivo fica com a
        // primeira (decisão do autor, 10/11/2026); a partitura registra a
        // nova seed e os cabos do patch recomposto, no tempo da tomada.
        if (recording.load(std::memory_order_relaxed)) {
            const double t = recElapsed();
            score.seedChange(t, s);
            for (std::size_t i = 0; i < graph.cableCount(); ++i) {
                const auto& c = graph.cable(i);
                score.connection(t, c.source().node, c.source().port,
                                 c.target().node, c.target().port);
            }
        }
    }
};

// ---- coluna da esquerda: paleta por família + caixa LEARN --------------
// Mesmas proporções do painel X11 (`kPaletteW`/`kLearnH`): a lista de
// módulos agrupada por família em cima, e a caixa LEARN sempre presente
// no rodapé — passar o mouse num módulo escreve ali o que ele é. A caixa
// é silenciosa por decisão de projeto (não pula, não pisca).
// ---- cor de família -------------------------------------------------
// Sugestão de um usuário do r/modular (1 out. 2026): dentro do rack não
// dava para saber de relance a que família um módulo pertence. Uma FAIXA
// fina na cor da família no topo de cada módulo, e o mesmo tom num
// quadrado ao lado do nome da família na paleta, que vira a legenda.
// Escolha do autor em 2 out. 2026 entre faixa e fundo tingido, pelas
// capturas do mesmo patch (o tingido está no branch
// `experimento-cor-familia`).
// Tons APAGADOS (saturação baixa) e espaçados no círculo cromático: a cor
// forte da tela é dos cabos (quentes = áudio, frios = controle), e a
// família não pode competir com ela nem ser confundida com tipo de sinal.
inline std::string familyOfType(const std::string& type) {
    for (const auto& grp : rasgo::panel::moduleCatalog())
        for (const char* t : grp.types)
            if (type == t) return grp.family;
    return {};
}
inline juce::Colour familyColour(const std::string& family) {
    static const std::map<std::string, float> hue = {
        {"SOURCE", 90.0f},   {"TRANSFORM", 285.0f}, {"MODULATE", 325.0f},
        {"TIME", 150.0f},    {"DECISION", 52.0f},   {"ROUTE", 195.0f},
        {"SPACE", 245.0f},   {"OUT", 0.0f}};
    const auto it = hue.find(family);
    if (it == hue.end()) return T.line;
    // OUT quase neutro: é a família que fecha o patch, e o MASTER já
    // carrega a cor mais forte do rack (o VU)
    const float sat = family == "OUT" ? 0.12f : 0.34f;
    return juce::Colour::fromHSL(it->second / 360.0f, sat, 0.56f, 1.0f);
}

// Prata: substitui o laranja onde ele só marcava destaque (autor,
// 24/11/2026) — ponteiros, wordmark, VARIA, RACK, ABRE, títulos do LEARN,
// do tutorial e do sobre.
inline const juce::Colour kPrata{0xffd8dde6};

class PaletteColumn : public juce::Component, private juce::Timer {
public:
    // A coluna cresceu de 158 pra 186 px e a caixa LEARN de 172 pra 232:
    // o LEARN é TEXTO DE LEITURA, não rótulo, e a 10 px numa coluna
    // estreita ficava ilegível (relato do autor). Com corpo em 12 px, a
    // largura antiga daria ~4 palavras por linha — aumentar a fonte sem
    // aumentar a coluna só trocaria letra pequena por texto picotado.
    static constexpr float kListPt  = 11.0f;   // lista de módulos

    PaletteColumn() { setOpaque(true); }

    void setLanguage(rasgo::panel::Lang l) { lang_ = l; repaint(); }
    std::function<void()> onReadingSettings;
    int preferredWidth() const { return reading_.width(); }
    void setReadingPreferences(rasgo::panel::ReadingPreferences reading) {
        reading_ = reading;
        kLearnPt = reading.fontHeight();
        learnCacheEntry_ = nullptr;
        resized(); repaint();
    }
    juce::Rectangle<int> readingButton() const {
        return {std::max(0, getWidth() - 72), getHeight() - kLearnH + 3, 68, 18};
    }

    // Layout da lista em coordenadas de CONTEÚDO (sem rolagem). Separado
    // da pintura de propósito: quando eu media a altura dentro do laço de
    // desenho, o `break` da borda visível interrompia a contagem — a
    // altura do conteúdo nunca passava da viewport e a roda não tinha
    // para onde rolar. Medida não pode depender do recorte que ela mesma
    // determina (é o mesmo erro que travou a rolagem do rack).
    void layoutRows() {
        rows_.clear();
        heads_.clear();
        int y = 10;
        for (const auto& fam : rasgo::panel::moduleCatalog()) {
            heads_.push_back({fam.family, y});
            y += 18;
            // MESMA ordem do painel X11: alfabética dentro da família, com
            // MIXER/MASTER no fim (`sortFamilyForDisplay`). A lista estava
            // saindo na ordem crua do catálogo — que é a ordem de
            // instanciação dos nós, não de leitura.
            std::vector<const char*> ordered(fam.types.begin(), fam.types.end());
            rasgo::panel::sortFamilyForDisplay(ordered);
            for (const char* t : ordered) {
                rows_.push_back({t, {0, y, kWidth, 14}});
                y += 15;
            }
            y += 4;
        }
        contentH_ = y;
    }

    void resized() override {
        kWidth = getWidth();
        kLearnH = reading_.height(getHeight());
        rows_.clear(); heads_.clear();
        clampScroll();
    }

    void paint(juce::Graphics& g) override {
        g.fillAll(T.bg);
        const int learnTop = getHeight() - kLearnH;
        if (rows_.empty()) { heads_.clear(); layoutRows(); }

        g.setFont(juce::FontOptions(kListPt));
        for (const auto& h : heads_) {
            const int y = h.second - scroll_;
            if (y < -14 || y > learnTop) continue;
            g.setColour(familyColour(h.first));   // legenda da faixa
            g.fillRect(10, y + 3, 8, 8);
            g.setColour(familyColour(h.first));   // título na cor da família
            g.drawText(u8(h.first), 22, y, kWidth - 32, 14,
                       juce::Justification::centredLeft, false);
        }
        for (const auto& r : rows_) {
            const int y = r.bounds.getY() - scroll_;
            if (y < -14 || y > learnTop) continue;
            // hover na cor da família do módulo (autor, 28/11/2026)
            g.setColour(hover_ == r.type ? familyColour(familyOfType(r.type)) : T.textSecondary);
            g.drawText(u8(r.type), 18, y, kWidth - 26, 14,
                       juce::Justification::centredLeft, false);
        }

        // barra de rolagem: só existe quando há o que rolar, e é
        // arrastável — a roda sozinha não se anuncia, e o autor não tinha
        // como adivinhar que a lista continuava
        if (const int over = maxScroll(); over > 0) {
            const int trackH = learnTop;
            const int thumbH = std::max(24, trackH * trackH / (trackH + over));
            const int thumbY = (trackH - thumbH) * scroll_ / over;
            g.setColour(T.recessed);
            g.fillRect(kWidth - 7, 0, 7, trackH);
            g.setColour(T.line);
            g.fillRect(kWidth - 6, thumbY, 5, thumbH);
        }

        // caixa LEARN
        g.setColour(T.recessed);
        g.fillRect(0, learnTop, kWidth, kLearnH);
        g.setColour(T.line);
        g.drawHorizontalLine(learnTop, 0.0f, static_cast<float>(kWidth));
        if (hasKeyboardFocus(false)) {
            g.setColour(T.accent);
            g.drawRect(1, learnTop + 1, kWidth - 2, kLearnH - 2, 1);
        }
        g.setColour(kPrata);   // títulos do LEARN em prata (autor, 24/11/2026)
        g.setFont(juce::FontOptions(10.0f));
        g.drawText("LEARN", 8, learnTop + 6, kWidth - 16, 12,
                   juce::Justification::centredLeft, false);
        g.drawText("Aa (F2)", readingButton(), juce::Justification::centred, false);

        // O conteúdo é o MESMO do painel X11: título, depois `quick`
        // (destaque), `understand` (secundário) e `explore` (acento, com
        // seta). Antes eu mostrava só o `quick` e deixava a caixa vazia
        // sem hover, alegando que ela era "silenciosa por decisão de
        // projeto" — estava errado: o painel X11 tem uma dica explícita
        // ali, e mostra os três segmentos.
        const int tx = 8;
        int ty = learnTop + 22;
        const int wrapW = kWidth - 20;
        g.setFont(juce::FontOptions(kLearnPt));
        learnTrack_ = {}; learnThumb_ = {};

        if (noticeActive()) {
            g.setColour(T.accent);
            g.drawFittedText(notice_, tx, ty, wrapW, kLearnH - 40,
                             juce::Justification::topLeft, 8);
            return;
        }

        if (learn_.entry == nullptr) {
            g.setColour(T.textSecondary);
            g.drawFittedText(str(rasgo::panel::strings::learnIdle) + "\n\nF1: LEARN",
                             tx, ty, wrapW, kLearnH - 32,
                             juce::Justification::topLeft, 12, 1.0f);
            return;
        }

        // Cabeçalho/valores permanecem à vista; só a explicação rola.
        // TextLayout desenha o que mediu, sem comprimir letras ou descartar
        // as últimas frases para caber numa altura fixa.
        const auto heading = [&](const std::string& text, juce::Colour colour,
                                 bool bold) {
            juce::AttributedString as;
            as.append(u8(text), juce::FontOptions(kLearnPt,
                bold ? juce::Font::bold : juce::Font::plain), colour);
            juce::TextLayout tl;
            tl.createLayout(as, static_cast<float>(wrapW));
            tl.draw(g, {static_cast<float>(tx), static_cast<float>(ty),
                        static_cast<float>(wrapW), tl.getHeight()});
            ty += static_cast<int>(std::ceil(tl.getHeight())) + 5;
        };
        const auto primary = reading_.whiteText ? juce::Colours::white : T.textPrimary;
        const auto secondary = reading_.whiteText ? juce::Colours::white : T.textSecondary;
        heading(learn_.title, reading_.whiteText ? juce::Colours::white : kPrata, true);
        if (!learn_.value.empty()) heading(learn_.value, primary, false);

        if (learnCacheEntry_ != learn_.entry || learnCacheW_ != wrapW) {
            const std::string texts[] = {learn_.entry->quick, learn_.entry->understand,
                                         learn_.entry->explore};
            const juce::Colour colours[] = {primary, secondary,
                reading_.whiteText ? juce::Colours::white : kPrata};
            learnContentH_ = 0;
            for (int i = 0; i < 3; ++i) {
                learnHeights_[i] = 0;
                if (texts[i].empty()) continue;
                juce::AttributedString as;
                as.append((i == 2 ? u8("\xe2\x86\x92 ") : juce::String{}) + u8(texts[i]),
                          juce::FontOptions(kLearnPt), colours[i]);
                learnLayouts_[i].createLayout(as, static_cast<float>(wrapW));
                learnHeights_[i] = static_cast<int>(std::ceil(learnLayouts_[i].getHeight()));
                learnContentH_ += learnHeights_[i] + 7;
            }
            learnCacheEntry_ = learn_.entry; learnCacheW_ = wrapW;
        }
        const int viewH = std::max(0, getHeight() - 18 - ty);
        learn_.setGeometry(learnContentH_, viewH);
        {
            juce::Graphics::ScopedSaveState clip(g);
            g.reduceClipRegion(tx, ty, wrapW, viewH);
            int y = ty - learn_.scroll;
            for (int i = 0; i < 3; ++i) {
                if (learnHeights_[i] == 0) continue;
                learnLayouts_[i].draw(g, {static_cast<float>(tx), static_cast<float>(y),
                    static_cast<float>(wrapW), static_cast<float>(learnHeights_[i])});
                y += learnHeights_[i] + 7;
            }
        }
        if (learn_.maxScroll() > 0 && viewH > 0) {
            learnTrack_ = {kWidth - 8, ty, 7, viewH};
            const int h = std::min(viewH, std::max(18, viewH * viewH / learnContentH_));
            const int y = ty + (viewH - h) * learn_.scroll / learn_.maxScroll();
            learnThumb_ = {kWidth - 7, y, 5, h};
            g.setColour(T.line); g.fillRect(learnTrack_);
            g.setColour(T.textSecondary); g.fillRect(learnThumb_);
        }
        static const rasgo::panel::L4 hint{"scroll / F1: read", "role / F1: ler",
                                          "défiler / F1: lire", "desplaza / F1: leer"};
        g.setColour(T.textSecondary);
        g.setFont(juce::FontOptions(10.0f));
        g.drawText(hasKeyboardFocus(false) ? u8("\xe2\x86\x91\xe2\x86\x93 PgUp/PgDn - Esc")
                     : learn_.maxScroll() > 0 ? str(hint) : juce::String("F1: LEARN"),
                   tx, getHeight() - 15, wrapW, 13,
                   juce::Justification::centredLeft, false);
    }

    // dwell de 1 s antes de trocar o conteúdo (senão pisca a cada
    // movimento do mouse), e fora de qualquer objeto MANTÉM o último —
    // exatamente a regra do painel X11.
    // Aviso momentâneo, por cima do LEARN. Some sozinho — é retorno de
    // uma ação, não conteúdo; ficar fixo competiria com o LEARN, que é
    // quem mora aqui.
    void setNotice(const juce::String& text) {
        notice_ = text;
        noticeUntil_ = juce::Time::getMillisecondCounter() + 6000;
        startTimer(6000); // expirar mesmo sem mover o mouse ou mudar um valor
        repaint();
    }
    bool noticeActive() const {
        return notice_.isNotEmpty()
            && juce::Time::getMillisecondCounter() < noticeUntil_;
    }
    void clearNotice() {
        stopTimer();
        if (notice_.isEmpty()) return;
        notice_.clear(); repaint();
    }

    void setLearn(const rasgo::panel::LearnEntry* e, const juce::String& title,
                  const std::string& key = {},
                  const std::optional<std::string>& value = std::nullopt) {
        if (learn_.update(e, key, title.toStdString(), value)) repaint();
    }

    void focusLearn() {
        clearNotice();
        setWantsKeyboardFocus(true);
        grabKeyboardFocus();
        repaint();
    }
    const rasgo::panel::LearnPresentation& readingState() const { return learn_; }
    void focusGained(FocusChangeType) override { repaint(); }
    void focusLost(FocusChangeType) override { repaint(); }
    bool keyPressed(const juce::KeyPress& key) override {
        const int code = key.getKeyCode();
        if (code == juce::KeyPress::escapeKey || code == juce::KeyPress::F1Key) {
            if (auto* parent = getParentComponent()) parent->grabKeyboardFocus();
            return true;
        }
        if (code == juce::KeyPress::upKey) learn_.scrollBy(-36);
        else if (code == juce::KeyPress::downKey) learn_.scrollBy(36);
        else if (code == juce::KeyPress::pageUpKey) learn_.scrollBy(-std::max(1, learn_.viewHeight));
        else if (code == juce::KeyPress::pageDownKey) learn_.scrollBy(std::max(1, learn_.viewHeight));
        else if (code == juce::KeyPress::homeKey) learn_.scrollBy(-learn_.maxScroll());
        else if (code == juce::KeyPress::endKey) learn_.scrollBy(learn_.maxScroll());
        else return false;
        repaint(); return true;
    }

    void mouseMove(const juce::MouseEvent& e) override {
        std::string hit;
        if (e.getPosition().y < getHeight() - kLearnH)
          for (const auto& r : rows_)
            if (r.bounds.translated(0, -scroll_).contains(e.getPosition())) {
                hit = r.type;
                break;
            }
        if (hit != hover_) { hover_ = hit; repaint(); }
    }
    void mouseExit(const juce::MouseEvent&) override {
        if (!hover_.empty()) { hover_.clear(); repaint(); }
    }
    // arrastar uma linha da paleta pra a case adiciona o módulo — quem
    // sabe onde é "a case" é o MainComponent (a paleta é irmã do rack)
    std::function<void(const std::string&, juce::Point<int>)> onSpawnDrag;
    std::function<void(const std::string&, juce::Point<int>)> onSpawnDrop;

    void mouseDown(const juce::MouseEvent& e) override {
        spawn_.clear();
        if (readingButton().contains(e.getPosition())) {
            if (onReadingSettings) onReadingSettings();
            return;
        }
        if (e.getPosition().y >= getHeight() - kLearnH) {
            focusLearn();
            learnBarDrag_ = !learnTrack_.isEmpty()
                && learnTrack_.expanded(4, 0).contains(e.getPosition());
            if (learnBarDrag_) {
                if (!learnThumb_.contains(e.getPosition())) {
                    const int travel = std::max(1, learnTrack_.getHeight() - learnThumb_.getHeight());
                    const int y = e.y - learnTrack_.getY() - learnThumb_.getHeight() / 2;
                    learn_.scrollBy(y * learn_.maxScroll() / travel - learn_.scroll);
                    repaint();
                }
                learnDragFrom_ = {e.y, learn_.scroll};
            }
            return; // o texto nunca acerta uma linha invisível da paleta
        }
        barDrag_ = maxScroll() > 0 && e.getPosition().x >= kWidth - 8
                   && e.getPosition().y < getHeight() - kLearnH;
        if (barDrag_) { dragFrom_ = {e.getPosition().y, scroll_}; return; }
        for (const auto& r : rows_)
            if (r.bounds.translated(0, -scroll_).contains(e.getPosition())) {
                spawn_ = r.type;
                break;
            }
    }
    void mouseUp(const juce::MouseEvent& e) override {
        barDrag_ = false; learnBarDrag_ = false;
        if (!spawn_.empty() && onSpawnDrop) onSpawnDrop(spawn_, e.getScreenPosition());
        spawn_.clear();
    }
    void mouseDrag(const juce::MouseEvent& e) override {
        if (learnBarDrag_) {
            const int travel = std::max(1, learnTrack_.getHeight() - learnThumb_.getHeight());
            learn_.scrollBy(learnDragFrom_.second
                + (e.y - learnDragFrom_.first) * learn_.maxScroll() / travel - learn_.scroll);
            repaint(); return;
        }
        if (!barDrag_) {
            if (!spawn_.empty() && onSpawnDrag)
                onSpawnDrag(spawn_, e.getScreenPosition());
            return;
        }
        const int trackH = getHeight() - kLearnH;
        const int over = maxScroll();
        if (trackH <= 0 || over <= 0) return;
        scroll_ = juce::jlimit(0, over, dragFrom_.second
            + (e.getPosition().y - dragFrom_.first) * (trackH + over) / trackH);
        repaint();
    }
    void mouseWheelMove(const juce::MouseEvent& e,
                        const juce::MouseWheelDetails& w) override {
        if (e.getPosition().y >= getHeight() - kLearnH) {
            learn_.scrollBy(-juce::roundToInt(w.deltaY * 90.0f));
            repaint(); return;
        }
        scroll_ = juce::jlimit(0, maxScroll(),
                               scroll_ - juce::roundToInt(w.deltaY * 60.0f));
        repaint();
    }

    const std::string& hoveredType() const { return hover_; }

private:
    void timerCallback() override { clearNotice(); }
    struct Row { std::string type; juce::Rectangle<int> bounds; };

    juce::String str(const rasgo::panel::L4& s) const {
        return u8(rasgo::panel::tr(s, lang_));
    }

    int maxScroll() const {
        return std::max(0, contentH_ - (getHeight() - kLearnH) + 10);
    }
    void clampScroll() { scroll_ = juce::jlimit(0, maxScroll(), scroll_); }

    std::vector<Row> rows_;
    std::vector<std::pair<std::string, int>> heads_;   // família, y
    std::string hover_;
    rasgo::panel::LearnPresentation learn_;
    const rasgo::panel::LearnEntry* learnCacheEntry_ = nullptr;
    juce::TextLayout learnLayouts_[3];
    int learnHeights_[3]{}, learnCacheW_ = 0, learnContentH_ = 0;
    juce::Rectangle<int> learnTrack_, learnThumb_;
    bool learnBarDrag_ = false;
    std::pair<int, int> learnDragFrom_{0, 0};
    juce::String notice_;
    std::uint32_t noticeUntil_ = 0;
    int scroll_ = 0, contentH_ = 0;
    bool barDrag_ = false;
    std::string spawn_;
    std::pair<int, int> dragFrom_{0, 0};               // mouseY, scroll
    rasgo::panel::Lang lang_ = rasgo::panel::Lang::pt;
    rasgo::panel::ReadingPreferences reading_;
    int kWidth = 186, kLearnH = 232;
    float kLearnPt = 12.0f;
};

// ---- cabeçalho de linha única ------------------------------------------
// Mesmo idioma do painel X11: retângulo + rótulo, empilhado numa lista de
// hits, despachado no clique. Só entram botões cujo recurso EXISTE aqui —
// botão morto (REC, SALVAR, MUTA/EVOLUI/CRUZA, TUTORIAL) é pior que botão
// ausente; eles voltam junto com o recurso.
class HeaderBar : public juce::Component {
public:
    using Act = rasgo::panel::HeaderAction;
    std::function<void(Act, bool)> onHelp;
    std::optional<Act> helpAt(juce::Point<int> point) const {
        if (seedBox_.getBounds().contains(point)) return Act::seedValue;
        if (!varySlider_.isEmpty() && varySlider_.expanded(3, 6).contains(point))
            return Act::varyAmount;
        for (const auto& hit : hits_) if (hit.bounds.contains(point)) return hit.act;
        return std::nullopt;
    }
    std::optional<std::string> helpValue(Act action) const {
        if (action == Act::seedValue) return seedBox_.getText().toStdString();
        if (action == Act::varyAmount)
            return rasgo::panel::formatLearnValue(varyAmount_, "");
        return std::nullopt;
    }
    void focusCommands() {
        const auto choices = keyboardChoices();
        if (choices.empty()) return;
        keyboardAction_ = choices.front().act;
        grabKeyboardFocus();
        if (onHelp) onHelp(*keyboardAction_, false);
        repaint();
    }
    int auditGuidance() {
        int errors = 0;
        const auto choices = keyboardChoices();
        for (const auto& choice : choices) {
            const auto hit = helpAt(choice.bounds.getCentre());
            if (!hit || *hit != choice.act || !rasgo::panel::headerHelp(choice.act)
                || !getLocalBounds().contains(choice.bounds)) {
                ++errors;
                std::fprintf(stderr, "[guidance] header target mismatch: action=%d width=%d\n",
                    static_cast<int>(choice.act), getWidth());
            }
        }
        focusCommands();
        for (const auto& choice : choices) {
            if (!keyboardAction_ || *keyboardAction_ != choice.act) ++errors;
            keyPressed(juce::KeyPress(juce::KeyPress::rightKey));
        }
        if (!choices.empty() && keyboardAction_ != choices.front().act) ++errors;
        return errors;
    }
    void focusGained(FocusChangeType) override { repaint(); }
    void focusLost(FocusChangeType) override { repaint(); }
    bool keyPressed(const juce::KeyPress& key) override {
        const int code = key.getKeyCode();
        if (code == juce::KeyPress::escapeKey) {
            if (auto* parent = getParentComponent()) parent->grabKeyboardFocus();
            return true;
        }
        const auto choices = keyboardChoices();
        if (choices.empty()) return false;
        auto it = std::find_if(choices.begin(), choices.end(), [this](const Hit& h) {
            return keyboardAction_ && h.act == *keyboardAction_;
        });
        int index = it == choices.end() ? 0 : static_cast<int>(it - choices.begin());
        if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey
            || code == juce::KeyPress::tabKey) {
            const int direction = code == juce::KeyPress::leftKey
                || (code == juce::KeyPress::tabKey && key.getModifiers().isShiftDown()) ? -1 : 1;
            index = (index + direction + static_cast<int>(choices.size()))
                    % static_cast<int>(choices.size());
            keyboardAction_ = choices[static_cast<std::size_t>(index)].act;
            if (onHelp) onHelp(*keyboardAction_, false);
            repaint(); return true;
        }
        const auto action = choices[static_cast<std::size_t>(index)].act;
        if (code == juce::KeyPress::F1Key) {
            if (onHelp) onHelp(action, true);
            return true;
        }
        if (action == Act::varyAmount
            && (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey)) {
            varyAmount_ = juce::jlimit(0.0f, 2.0f, varyAmount_
                + (code == juce::KeyPress::upKey ? 0.05f : -0.05f));
            if (onVaryAmount) onVaryAmount(varyAmount_);
            if (onHelp) onHelp(action, false);
            repaint(); return true;
        }
        if (code == juce::KeyPress::returnKey || code == juce::KeyPress::spaceKey) {
            if (action == Act::seedValue) seedBox_.grabKeyboardFocus();
            else if (action != Act::varyAmount) trigger(action);
            return true;
        }
        return false;
    }
    static constexpr int kHeight = 46;        // uma fileira
    static constexpr int kRow2 = 28;         // acréscimo da segunda

    // Altura necessária pra NENHUM botão sumir. A barra de comandos
    // cortava o excedente em silêncio (`break` no laço) — e quem sumia
    // primeiro era o último da fila, que por acaso era o DESCABEIA. O
    // autor apertou `n`, nada acendeu, e concluiu que o atalho estava
    // quebrado: ele funcionava, o botão é que não estava lá.
    //
    // Botão que some sem avisar já tinha me mordido antes (o VU e a
    // leitura, que ganharam guarda). Em vez de recuperar folga — que a
    // próxima palavra longa ou o próximo botão consome de novo —, o
    // cabeçalho passa a QUEBRAR EM DUAS FILEIRAS quando não cabe.
    int preferredHeight(const int width) const {
        return commandsFit(width) ? kHeight : kHeight + kRow2;
    }

    std::function<void()> onCompact;
    void setCompact(bool c) { compact_ = c; repaint(); }
    std::function<void()> onSeed, onLang, onRackView, onStandby,
        onVary, onMutate, onEvolve, onCross, onBank, onSave,
        onTutorial, onAbout, onRec, onOpen, onUndo, onUncable, onRestore,
        onStartup;
    std::function<void(int)> onZoom;
    // ABRE: como o app abre na próxima vez (StartupPolicy.hpp)
    void setStartMode(rasgo::panel::StartMode m) { startMode_ = m; repaint(); }

    // INTENSIDADE da mão do VARIA (0..2; 1,0 é o comportamento histórico).
    // Pedido do autor na escuta de 23 set. 2026, e ele mesmo sugeriu que
    // fosse um slider em vez de um knob escondido — sugestão melhor, pela
    // razão que este projeto acabou de aprender caro: controle que não se
    // vê é controle que ninguém usa.
    std::function<void(float)> onVaryAmount;
    void setVaryAmount(const float v) { varyAmount_ = v; repaint(); }
    float varyAmount() const noexcept { return varyAmount_; }

    std::function<void(std::uint64_t)> onSeedTyped;

    HeaderBar() {
        setOpaque(true);
        setWantsKeyboardFocus(true);
        addAndMakeVisible(seedBox_);
        seedBox_.setJustification(juce::Justification::centredLeft);
        // 20 dígitos: é o comprimento de `uint64` máximo
        // (18446744073709551615)
        seedBox_.setInputRestrictions(20, "0123456789");
        seedBox_.setColour(juce::TextEditor::backgroundColourId, T.recessed);
        seedBox_.setColour(juce::TextEditor::outlineColourId, T.line);
        seedBox_.setColour(juce::TextEditor::focusedOutlineColourId, kPrata);
        seedBox_.setColour(juce::TextEditor::textColourId, T.textPrimary);
        seedBox_.setColour(juce::TextEditor::highlightColourId, kPrata);
        seedBox_.setColour(juce::TextEditor::highlightedTextColourId, T.bg);
        seedBox_.setColour(juce::CaretComponent::caretColourId, kPrata);
        seedBox_.setFont(juce::FontOptions(11.0f));
        // Enter aplica; perder o foco sem confirmar volta ao seed atual —
        // digitar um número e clicar fora não deve trocar o patch sem
        // querer.
        seedBox_.onReturnKey = [this] {
            // `getLargeIntValue()` devolve int64: não representa seed
            // acima de 2^63−1, que é metade da faixa. `strtoull` lê os 20
            // dígitos inteiros.
            const auto txt = seedBox_.getText().trim();
            if (txt.isEmpty()) return;
            errno = 0;
            const unsigned long long v =
                std::strtoull(txt.toRawUTF8(), nullptr, 10);
            if (errno == ERANGE || v == 0) { syncSeedText(); return; }
            if (onSeedTyped) onSeedTyped(static_cast<std::uint64_t>(v));
        };
        seedBox_.onFocusLost = [this] { syncSeedText(); };
        seedBox_.onEscapeKey = [this] {
            syncSeedText();
            if (auto* p = getParentComponent()) p->grabKeyboardFocus();
        };
        // A marca vem do MESMO mapa de cobertura que o painel X11 usa
        // (`assets/rasgo_logo_gray.h`, 118×15, gerado por `regen_logo.sh`
        // e commitado): 0 = fundo, 255 = marca cheia, com anti-aliasing.
        // Misturado de `bg` até `accent` — a mesma rampa do X11 — pra a
        // marca sair IDÊNTICA nos dois front-ends. Renderizar o SVG cru
        // aqui dava uma marca visivelmente diferente da do painel.
        logo_ = juce::Image(juce::Image::ARGB, rasgo_logo_w, rasgo_logo_h, true,
                            juce::SoftwareImageType());
        juce::Image::BitmapData px(logo_, juce::Image::BitmapData::writeOnly);
        for (int y = 0; y < rasgo_logo_h; ++y)
            for (int x = 0; x < rasgo_logo_w; ++x) {
                const float t = static_cast<float>(
                    rasgo_logo_gray[y * rasgo_logo_w + x]) / 255.0f;
                px.setPixelColour(x, y, T.bg.interpolatedWith(kPrata, t));   // prata (autor, 24/11/2026)
            }
    }

    void setState(std::uint64_t seed, rasgo::panel::Lang lang, bool rackOutputOnly,
                  bool standby) {
        seed_ = seed; lang_ = lang; rackOut_ = rackOutputOnly; standby_ = standby;
        syncSeedText();
        repaint();
    }
    // Quem está com o teclado: o MainComponent precisa saber pra não
    // roubar o foco de quem está digitando um seed.
    bool seedBoxFocused() const { return seedBox_.hasKeyboardFocus(true); }

    // leitura viva: contagem de módulos/cabos, VU do MASTER e VARIA
    void setReadout(std::size_t visMods, std::size_t totalMods,
                    std::size_t cables, float vu, bool vary, bool rec,
                    double recSeconds = 0.0) {
        visMods_ = visMods; totalMods_ = totalMods; cables_ = cables;
        vu_ = vu; vary_ = vary; recording_ = rec; recSeconds_ = recSeconds;
    }

    void paint(juce::Graphics& g) override {
        g.fillAll(T.bg);
        g.setColour(T.line);
        g.drawHorizontalLine(getHeight() - 1, 0.0f,
                             static_cast<float>(getWidth()));
        hits_.clear();

        // A pintura anterior pode ter terminado na segunda fileira.
        // SEED/REPOR pertencem sempre à primeira, antes de medir os comandos.
        btnY_ = 12;

        // marca + "MODULAR", como no X11: logo em tamanho natural (118×15)
        // centrado na faixa de botões
        int x = 14;
        g.drawImageAt(logo_, x, 10 + (22 - rasgo_logo_h) / 2);
        x += rasgo_logo_w + 7;
        g.setColour(T.textSecondary);
        g.setFont(juce::FontOptions(11.0f));
        g.drawText("MODULAR", x, 12, 70, 22, juce::Justification::centredLeft, false);
        x += 82;

        g.setColour(T.line);
        g.drawVerticalLine(x - 10, 10.0f, static_cast<float>(kHeight - 10));

        // A caixa do seed é um `juce::TextEditor` de verdade (filho deste
        // componente), não texto desenhado: assim vêm de graça cursor,
        // seleção, teclado e área de transferência — que no painel X11
        // custaram ~17 blocos de código escritos na mão. Ele é
        // reposicionado aqui porque o resto do cabeçalho é immediate-mode
        // e a posição depende da largura da marca.
        seedBox_.setBounds(x, 12, seedBoxW(), 22);
        x += seedBoxW() + 6;

        // O dado Unicode aparecia como quadrado em alguns sistemas sem esse
        // glifo. O nome do comando já indica o sorteio e funciona com a
        // fonte distribuída pelo instrumento.
        x += button(g, x, str(rasgo::panel::strings::hdrSeed),
                    flashing(Act::seed), Act::seed);
        // REPOR só existe quando há um seed pra onde voltar. Num patch
        // construído à mão (seed 0) ele seria um botão morto — e botão
        // morto é pior que botão ausente.
        if (seed_ != 0)
            x += button(g, x, str(rasgo::panel::strings::hdrRestore),
                        flashing(Act::restore), Act::restore);

        // Largura que a barra de comandos VAI precisar, medida antes de
        // qualquer coisa opcional ser desenhada. Sem isto o VU e a leitura
        // comiam o vão primeiro (eles são desenhados antes) e a barra era
        // cortada depois, em silêncio — que foi exatamente o que escondeu
        // o botão DESCABEIA e fez o `n` parecer quebrado. A guarda que eu
        // tinha posto media o espaço no ponto errado do desenho.
        {
            namespace S2 = rasgo::panel::strings;
            cmdsW_ = 0;
            for (const auto* l : {&S2::hdrChange, &S2::hdrEvolve,
                                  &S2::hdrCross, &S2::hdrBank, &S2::hdrSave,
                                  &S2::hdrOpen, &S2::hdrUndo, &S2::hdrUncable})
                cmdsW_ += labelW(str(*l)) + 6;
            cmdsW_ += 38 + kVaryW + 6;   // rótulo VARIA + slider
            cmdsW_ += 50 + labelW(u8("\xe2\x88\x92")) + labelW("+") + 6;
            cmdsW_ += labelW(str(S2::hdrStandby)) + 6;
            cmdsW_ += labelW(rackLabel()) + 6;      // RACK, junto do ZOOM
            cmdsW_ += labelW(str(S2::hdrCompact)) + 6;   // COMPACTO, junto do RACK
            cmdsW_ += 4 * kGroupSepW;               // réguas entre grupos
            // A fileira é decidida AQUI, antes de qualquer coisa que a
            // consulte. Decidir depois deixava as guardas do VU e da
            // leitura lendo o valor do quadro ANTERIOR — um atraso de um
            // quadro que pisca na troca de tamanho da janela.
            cmdY_ = commandsFit(getWidth()) ? 12 : kHeight - 6;
        }

        // ---- cluster da direita, montado da borda pra dentro -----------
        btnY_ = 12;
        int rx = getWidth() - 12;
        rx -= buttonR(g, rx, str(rasgo::panel::strings::hdrAbout),
                      overlay_ == 2, Act::about);
        rx -= buttonR(g, rx, str(rasgo::panel::strings::hdrTutorial),
                      overlay_ == 1, Act::tutorial);
        rx -= buttonR(g, rx, langLabel(), false, Act::lang);
        // ABRE — preferência de abertura, junto do idioma (as duas são
        // preferências de quem usa, não estado do patch)
        rx -= buttonR(g, rx, startLabel(), flashing(Act::startup), Act::startup, kPrata);
        // REC — ponto cheio quando gravando, como no painel X11
        // gravando: o botão é também o relógio da tomada (pedido do autor,
        // 10/11/2026) — `● REC 01:23`; no último meio minuto mostra o
        // limite (`/ 04:00`), porque a tomada para sozinha nos 4 min
        const auto mmss = [](double sec) {
            const int t = std::max(0, static_cast<int>(sec));
            char b[16];
            std::snprintf(b, sizeof b, "%02d:%02d", t / 60, t % 60);
            return juce::String(b);
        };
        juce::String recClock;
        if (recording_) {
            recClock = " " + mmss(recSeconds_);
            if (recSeconds_ >= Rack::kRecMaxSeconds - 30.0)
                recClock += " / " + mmss(Rack::kRecMaxSeconds);
        }
        rx -= buttonR(g, rx, u8("\xe2\x97\x8f ")
                      + str(rasgo::panel::strings::hdrRec) + recClock,
                      recording_ || flashing(Act::rec), Act::rec,
                      recording_ ? T.recording : kPrata);
        // (o RACK saiu daqui em 2 out. 2026: foi para junto do ZOOM, no
        // grupo de visualização — ver o fim de `paint`)

        // VU do MASTER — a mesma leitura que o painel X11 põe no
        // cabeçalho: dá pra ver que o instrumento está soando sem ter que
        // achar o módulo MASTER no meio do rack.
        // O VU e a leitura são EXTRAS: só entram se sobrar espaço. Os
        // botões de comando (VARIA/MUTA/…) vêm depois no desenho, e sem
        // esta guarda uma janela estreita os empurrava pra fora em
        // silêncio — botão que some não é botão discreto, é botão que o
        // músico procura e não acha.
        if (rx - x - (cmdY_ == 12 ? cmdsW_ : 0) > 54 + 24) {
            const int mw = 54, mh = 8;
            const int my = 19;
            rx -= mw;
            g.setColour(T.recessed);
            g.fillRect(rx, my, mw, mh);
            const float frac = juce::jlimit(0.0f, 1.0f, vu_ / 0.891f);
            if (frac > 0.001f) {
                g.setColour(frac < 0.85f ? kPrata : T.warning);
                g.fillRect(rx, my, static_cast<int>(frac * mw), mh);
            }
            rx -= 12;
        }

        // leitura N mód · M cabos (na vista filtrada, visíveis/total)
        {
            const juce::String mods = rackOut_
                ? juce::String(static_cast<int>(visMods_)) + "/"
                  + juce::String(static_cast<int>(totalMods_))
                : juce::String(static_cast<int>(visMods_));
            const juce::String rd = mods + " "
                + str(rasgo::panel::strings::rdModules)
                + u8("  \xc2\xb7  ")
                + juce::String(static_cast<int>(cables_)) + " "
                + str(rasgo::panel::strings::rdCables);
            g.setFont(juce::FontOptions(11.0f));
            // +3: a largura medida arredonda para baixo e o drawText corta
            // no limite — em francês sumia o "s" final ("13 câble")
            const int w = textW(g, rd) + 3;
            if (rx - x - (cmdY_ == 12 ? cmdsW_ : 0) > w + 24) {
                rx -= w;
                g.setColour(T.textSecondary);
                g.drawText(rd, rx, 12, w, 22,
                           juce::Justification::centredLeft, false);
                rx -= 12;
            }
        }

        // ---- barra de comandos ao centro (enche o vão; corta à direita)
        // Os recursos por trás destes botões JÁ EXISTIAM em headers
        // framework-free (`MotionEngine.hpp`, `PatchGenetics.hpp`,
        // `serialize()` do motor) — eram fiação, não porte. Por isso
        // entram todos de uma vez.
        namespace S = rasgo::panel::strings;
        // Segunda fileira (decidida acima): recomeça da margem esquerda,
        // com a largura toda disponível. Nada é cortado.
        if (cmdY_ != 12) { x = 14; rx = getWidth() - 12; }
        // VARIA não é botão: é o SLIDER desenhado logo abaixo, e ZERO
        // significa desligado.
        //
        // Sugestão do autor em 25 set. 2026, apontando o precedente do
        // ANTITOTEM: "há sliders que se desligam quando estão zerados,
        // isso elimina a necessidade de botão + slider". O precedente está
        // documentado lá como vocabulário DELE — "0 = off entirely", usado
        // em `excitationAmount`, `grooveAmount` e `metaSequencerAmount`.
        //
        // Ganha três coisas: um controle em vez de dois para um conceito
        // só; consistência com o irmão da família; e espaço no cabeçalho,
        // que já estourou quatro vezes nesta semana. O estado ligado/
        // desligado deixa de ser um dado separado que podia divergir do
        // valor — 0 é a ÚNICA fonte da verdade.
        const struct { const rasgo::panel::L4* label; bool on; Act act; } cmds[] = {
            {&S::hdrChange, false, Act::mutate},
            {&S::hdrEvolve, false, Act::evolve},
            {&S::hdrCross,  false, Act::cross},
            {&S::hdrBank,   false, Act::bank},
            {&S::hdrSave,   false, Act::save},
            {&S::hdrOpen,   false, Act::open},
            // DESFAZ e DESCABEIA existiam só no teclado — e o autor não os
            // encontrou, o que é o mesmo que não existirem. Recurso sem
            // porta de entrada visível é recurso que ninguém usa.
            {&S::hdrUndo,    false, Act::undo},
            {&S::hdrUncable, false, Act::uncable},
        };
        g.setFont(juce::FontOptions(11.0f));
        btnY_ = cmdY_;

        // VARIA: rótulo + slider, no lugar onde o botão ficava. Zero à
        // esquerda é desligado; a marca do meio é o 1,0, o comportamento
        // histórico. Sem isto não há como saber onde era o "normal".
        // GRUPOS separados por uma régua fina (pedido do autor, 2 out.
        // 2026): [seed · SEED · REPOR] | [VARIA · MUDA · EVOLUI · CRUZA] |
        // [BANCO · SALVA · ABRIR] | [DESFAZ · DESCABEIA · ESPERA] |
        // [ZOOM − + · RACK]. Na segunda fileira (janela estreita) o VARIA
        // abre a fileira e não leva régua antes.
        if (cmdY_ == 12) x += groupSeparator(g, x);
        if (x + 38 + kVaryW + 6 < rx - 8) {
            g.setColour(varyAmount_ > 0.0f ? T.textPrimary : T.textSecondary);
            g.drawText(str(rasgo::panel::strings::hdrVary), x, cmdY_, 36, 22,
                       juce::Justification::centredLeft, false);
            x += 38;
            varySlider_ = {x, cmdY_ + 4, kVaryW, 14};
            g.setColour(T.recessed);
            g.fillRoundedRectangle(varySlider_.toFloat(), 3.0f);
            const int fw = juce::roundToInt(
                (varyAmount_ * 0.5f) * static_cast<float>(kVaryW - 2));
            if (fw > 0) {
                g.setColour(flashing(Act::vary) ? T.textPrimary : kPrata);
                g.fillRoundedRectangle(
                    juce::Rectangle<int>(varySlider_.getX() + 1,
                                         varySlider_.getY() + 1,
                                         fw, varySlider_.getHeight() - 2)
                        .toFloat(), 2.0f);
            }
            g.setColour(T.textSecondary.withAlpha(0.7f));
            const int mx = varySlider_.getX() + 1 + (kVaryW - 2) / 2;
            g.drawVerticalLine(mx, static_cast<float>(varySlider_.getY() + 2),
                               static_cast<float>(varySlider_.getBottom() - 2));
            x += kVaryW + 6;
        }

        for (const auto& c : cmds) {
            const juce::String L = str(*c.label);
            if (c.act == Act::bank || c.act == Act::undo)   // início de grupo
                x += groupSeparator(g, x);
            // com duas fileiras o corte nunca acontece; a guarda fica só
            // como rede pra janela absurdamente estreita
            if (x + textW(g, L) + 14 > rx - 8) break;
            x += button(g, x, L, c.on || flashing(c.act), c.act);

        }
        // STANDBY logo à direita do DESCABEIA (pedido do autor, 2 out.
        // 2026): os dois gestos que calam o som ficam juntos, como dois
        // botões comuns. A régua que o separava dos outros comandos (herdada
        // do painel X11, contra clique acidental) saiu no mesmo dia, também
        // a pedido: ao lado do DESCABEIA ela só cortava a fileira.
        {
            const juce::String L = str(rasgo::panel::strings::hdrStandby);
            g.setFont(juce::FontOptions(11.0f));
            if (x + textW(g, L) + 14 < rx - 8)
                x += button(g, x, L, standby_, Act::standby);
        }
        // (o realce momentâneo de SEED, ZOOM, REC e afins é aplicado nos
        // próprios `button`/`buttonR` acima, via `flashing`)
        // ZOOM e RACK juntos: os dois dizem respeito a COMO se vê o rack
        // (pedido do autor, 2 out. 2026). O RACK vinha do canto direito.
        if (x + kGroupSepW + 24 + 40 + labelW(rackLabel())
                + labelW(str(rasgo::panel::strings::hdrCompact)) + 6 < rx - 8) {
            x += groupSeparator(g, x);
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(11.0f));
            // `cmdY_`, não 12: na segunda fileira (janela estreita) o
            // rótulo ficava sozinho lá em cima, separado dos seus botões.
            g.drawText("ZOOM", x, cmdY_, 38, 22,
                       juce::Justification::centredLeft, false);
            x += 40;
            x += button(g, x, u8("\xe2\x88\x92"), flashing(Act::zoomOut), Act::zoomOut);
            x += button(g, x, "+", flashing(Act::zoomIn), Act::zoomIn);
            // As duas palavras vinham FIXAS em português — o botão dizia
            // "RACK · SAÍDA" mesmo com a interface em inglês (achado do
            // autor, 18 set. 2026); hoje vêm de `UiLanguage.hpp`.
            x += drawButton(g, x, rackLabel(), rackOut_, Act::rackView, kPrata);
            // COMPACTO (25/11/2026): a vista compacta dos painéis, ao lado do RACK
            x += drawButton(g, x, str(rasgo::panel::strings::hdrCompact), compact_,
                            Act::compact, kPrata);
        }
        if (hasKeyboardFocus(false) && keyboardAction_)
            for (const auto& hit : keyboardChoices())
                if (hit.act == *keyboardAction_) {
                    g.setColour(kPrata);   // o foco do teclado no cabeçalho, em prata como na página
                    g.drawRect(hit.bounds.expanded(2), 1);
                }
    }

    // Régua fina entre grupos de botões. Devolve a largura que ocupa, a
    // mesma `kGroupSepW` que as duas contas de largura somam.
    int groupSeparator(juce::Graphics& g, int x) const {
        g.setColour(T.line);
        g.drawVerticalLine(x + kGroupSepW / 2 - 3,
                           static_cast<float>(btnY_ + 3),
                           static_cast<float>(btnY_ + 19));
        return kGroupSepW;
    }
    juce::String rackLabel() const {
        return u8("RACK \xc2\xb7 ")
            + str(rackOut_ ? rasgo::panel::strings::hdrRackOut
                           : rasgo::panel::strings::hdrRackAll);
    }


    void mouseDown(const juce::MouseEvent& e) override {
        // sair da caixa de seed: sem isto o campo fica com o foco e os
        // atalhos de teclado continuam mudos depois de digitar um número
        if (seedBox_.hasKeyboardFocus(true))
            if (auto* p = getParentComponent()) p->grabKeyboardFocus();

        // O slider vem ANTES dos botões no teste de acerto: ele é
        // desenhado entre eles e é o alvo mais estreito dos dois.
        // Alcance generoso na vertical (uma faixa de 22 px em torno),
        // porque 14 px de altura é pouco para mirar — foi a reclamação
        // "preciso clicar várias vezes até achar o ponto certo" do
        // inspector de cabo, e não vou repetir.
        if (!varySlider_.isEmpty()
            && varySlider_.expanded(3, 6).contains(e.getPosition())) {
            varyDragging_ = true;
            setVaryFromX(e.getPosition().x);
            return;
        }
        for (const auto& h : hits_)
            if (h.bounds.contains(e.getPosition())) { trigger(h.act); return; }
    }

    void mouseDrag(const juce::MouseEvent& e) override {
        if (varyDragging_) setVaryFromX(e.getPosition().x);
    }
    void mouseUp(const juce::MouseEvent&) override { varyDragging_ = false; }

    // Valor a partir da posição: clicar em qualquer ponto do slider salta
    // para lá, como em qualquer slider — não exige agarrar um punho.
    void setVaryFromX(const int px) {
        const float f = juce::jlimit(0.0f, 1.0f,
            static_cast<float>(px - varySlider_.getX() - 1)
                / static_cast<float>(kVaryW - 2));
        varyAmount_ = f * 2.0f;
        if (onVaryAmount) onVaryAmount(varyAmount_);
        repaint();
    }


    // Despacho ÚNICO de ação: o clique e o atalho de teclado entram os
    // dois por aqui. Antes o teclado chamava os callbacks direto e pulava
    // o flash — o atalho funcionava "no escuro", sem nada na tela dizer
    // que algo aconteceu, e era por isso que ficava difícil saber o que
    // estava ou não funcionando. Um despacho só também garante que uma
    // ação nova não fique ligada ao mouse e esquecida no teclado.
    void trigger(const Act a) {
        flash_[static_cast<int>(a)] = std::chrono::steady_clock::now();
        switch (a) {
        case Act::seed:      if (onSeed) onSeed(); break;
        case Act::lang:      if (onLang) onLang(); break;
        case Act::startup:   if (onStartup) onStartup(); break;
        case Act::rackView:  if (onRackView) onRackView(); break;
        case Act::compact:   if (onCompact) onCompact(); break;
        case Act::standby:   if (onStandby) onStandby(); break;
        case Act::zoomIn:    if (onZoom) onZoom(+1); break;
        case Act::zoomOut:   if (onZoom) onZoom(-1); break;
        case Act::vary:      if (onVary) onVary(); break;
        case Act::mutate:    if (onMutate) onMutate(); break;
        case Act::evolve:    if (onEvolve) onEvolve(); break;
        case Act::cross:     if (onCross) onCross(); break;
        case Act::bank:      if (onBank) onBank(); break;
        case Act::save:      if (onSave) onSave(); break;
        case Act::tutorial:  if (onTutorial) onTutorial(); break;
        case Act::about:     if (onAbout) onAbout(); break;
        case Act::rec:       if (onRec) onRec(); break;
        case Act::open:      if (onOpen) onOpen(); break;
        case Act::undo:      if (onUndo) onUndo(); break;
        case Act::uncable:   if (onUncable) onUncable(); break;
        case Act::restore:   if (onRestore) onRestore(); break;
        case Act::seedValue: case Act::varyAmount: break; // edição, não botões
        }
        if (hasKeyboardFocus(false) && onHelp) onHelp(a, false);
        repaint();
    }

private:
    struct Hit { juce::Rectangle<int> bounds; Act act; };
    std::optional<Act> keyboardAction_;
    std::vector<Hit> keyboardChoices() const {
        auto result = hits_;
        result.push_back({seedBox_.getBounds(), Act::seedValue});
        if (!varySlider_.isEmpty()) result.push_back({varySlider_.expanded(3, 6), Act::varyAmount});
        std::sort(result.begin(), result.end(), [](const Hit& a, const Hit& b) {
            if (a.bounds.getCentreY() / kRow2 != b.bounds.getCentreY() / kRow2)
                return a.bounds.getCentreY() / kRow2 < b.bounds.getCentreY() / kRow2;
            return a.bounds.getX() < b.bounds.getX();
        });
        return result;
    }

    static juce::String str(const rasgo::panel::L4& s, rasgo::panel::Lang l) {
        return u8(rasgo::panel::tr(s, l));
    }
    juce::String str(const rasgo::panel::L4& s) const { return str(s, lang_); }

    static int textW(juce::Graphics& g, const juce::String& s) {
        return juce::roundToInt(
            juce::GlyphArrangement::getStringWidth(g.getCurrentFont(), s));
    }

    // ~160 ms aceso depois do clique. Sem isto um MUTA não dá retorno
    // nenhum: o patch muda, mas o gesto não deixa marca na tela.
    bool flashing(Act a) const {
        const auto it = flash_.find(static_cast<int>(a));
        return it != flash_.end()
            && std::chrono::steady_clock::now() - it->second
               < std::chrono::milliseconds(160);
    }

    // Largura de um rótulo de botão, medível FORA do `paint` — é o que
    // permite decidir a altura antes de desenhar.
    static int labelW(const juce::String& t) {
        const juce::Font f(juce::FontOptions(11.0f));
        return juce::roundToInt(juce::GlyphArrangement::getStringWidth(f, t)) + 14;
    }

    bool commandsFit(const int width) const {
        namespace S = rasgo::panel::strings;
        int need = kBrandW + 6 + seedBoxW() + 6
                 + labelW(str(S::hdrSeed)) + 6;
        if (seed_ != 0) need += labelW(str(S::hdrRestore)) + 6;
        for (const auto* l : {&S::hdrChange, &S::hdrEvolve,
                              &S::hdrCross, &S::hdrBank, &S::hdrSave,
                              &S::hdrOpen, &S::hdrUndo, &S::hdrUncable})
            need += labelW(str(*l)) + 6;
        // o slider do VARIA. Esquecer esta linha é o erro que este
        // cabeçalho já cometeu TRÊS vezes de formas diferentes: a conta de
        // largura (`cmdsW_`) e a DECISÃO de quebrar em duas fileiras
        // (`commandsFit`) medindo coisas diferentes. Quando divergem, algum
        // botão desaparece em silêncio — foi assim que o DESCABEIA sumiu e
        // o `n` pareceu quebrado por dois dias.
        need += 38 + kVaryW + 6;   // rótulo VARIA + slider (não mais botão)
        need += 50 + labelW(u8("\xe2\x88\x92")) + labelW("+") + 6;   // ZOOM
        need += labelW(str(S::hdrStandby)) + 6;                        // ESPERA
        need += labelW(rackLabel()) + 6;                               // RACK
        need += 4 * kGroupSepW;                                 // réguas
        // cluster da direita (sem o VU e a leitura, que já têm guarda)
        need += labelW(str(S::hdrAbout)) + labelW(str(S::hdrTutorial))
              + labelW(langLabel()) + labelW(u8("\xe2\x97\x8f ") + str(S::hdrRec))
              + 4 * 6 + 24;
        return need <= width;
    }

    static constexpr int kBrandW = 240;   // marca + "MODULAR" + régua
    static constexpr int kGroupSepW = 14;  // régua entre grupos de botões
    // Largura da caixa do seed, MEDIDA: 20 dígitos (o máximo de um seed de
    // 64 bits, `setInputRestrictions(20, …)`) na fonte do campo, mais as
    // margens internas do `TextEditor`. Eram 108 px fixos, e um seed de 19
    // ou 20 algarismos aparecia com o primeiro cortado (achado do autor, 2
    // out. 2026). Uma função só, usada pelo desenho E pela conta de
    // `commandsFit` — antes os dois tinham cada um o seu número.
    int seedBoxW() const {
        return juce::roundToInt(juce::GlyphArrangement::getStringWidth(
                   seedBox_.getFont(), "00000000000000000000"))
               + seedBox_.getLeftIndent() * 2 + 8;
    }

    juce::String startLabel() const {
        namespace S = rasgo::panel::strings;
        const rasgo::panel::L4* m = &S::startSeed;
        switch (startMode_) {
        case rasgo::panel::StartMode::seed: m = &S::startSeed; break;
        case rasgo::panel::StartMode::uncabled: m = &S::startUncabled; break;
        case rasgo::panel::StartMode::initPatch: m = &S::startInit; break;
        case rasgo::panel::StartMode::lastSession: m = &S::startLast; break;
        }
        return str(S::hdrOpens) + u8(" \xc2\xb7 ") + str(*m);
    }

    juce::String langLabel() const {
        switch (lang_) {
        case rasgo::panel::Lang::en: return "EN";
        case rasgo::panel::Lang::pt: return "PT";
        case rasgo::panel::Lang::fr: return "FR";
        case rasgo::panel::Lang::es: return "ES";
        }
        return "PT";
    }

    int drawButton(juce::Graphics& g, int bx, const juce::String& label,
                   bool active, Act act, juce::Colour on = kPrata) {   // cabeçalho em prata (autor, 27/11/2026)
        g.setFont(juce::FontOptions(11.0f));
        const int w = juce::roundToInt(
            juce::GlyphArrangement::getStringWidth(g.getCurrentFont(), label)) + 14;
        const juce::Rectangle<int> r(bx, btnY_, w, 22);
        if (active) { g.setColour(on); g.fillRect(r); }
        g.setColour(active ? on : T.line);
        g.drawRect(r, 1);
        if (active) g.drawRect(r.expanded(2), 1);   // anel de "ligado"
        g.setColour(active ? T.bg : T.textSecondary);
        g.drawText(label, r, juce::Justification::centred, false);
        hits_.push_back({r, act});
        return w + 6;
    }
    int button(juce::Graphics& g, int bx, const juce::String& l, bool a, Act c) {
        return drawButton(g, bx, l, a, c);
    }
    int buttonR(juce::Graphics& g, int rightEdge, const juce::String& label,
                bool active, Act act, juce::Colour on = kPrata) {
        g.setFont(juce::FontOptions(11.0f));
        const int w = juce::roundToInt(
            juce::GlyphArrangement::getStringWidth(g.getCurrentFont(), label)) + 14;
        drawButton(g, rightEdge - w, label, active, act, on);
        return w + 6;
    }

    void syncSeedText() {
        // Enquanto a pessoa digita, o campo manda — não atropelamos o que
        // está sendo escrito. MAS se o seed mudou por OUTRO caminho (o
        // botão SEED, [g], carregar patch), essa mudança é autoritativa e
        // tem que aparecer: era o bug de "editei o número, cliquei em
        // SEED, o patch mudou e o número ficou o mesmo" — o campo seguia
        // com o foco e a sincronização era sempre pulada.
        const bool changedElsewhere = seed_ != shownSeed_;
        if (seedBox_.hasKeyboardFocus(true) && !changedElsewhere) return;
        shownSeed_ = seed_;
        // SEM SINAL. O seed é `uint64_t` e o sorteio usa os 64 bits, então
        // exibi-lo como inteiro com sinal punha um "−" em metade dos
        // sorteios — e, como o campo só aceita dígitos, o número na tela
        // não podia ser digitado de volta: o seed exibido não reproduzia
        // o patch, que é a única razão de ele estar na tela. O painel X11
        // sempre formatou como `unsigned long long`; o erro era só aqui.
        const juce::String t(static_cast<juce::uint64>(seed_));
        if (seedBox_.getText() != t) seedBox_.setText(t, juce::dontSendNotification);
    }

    juce::TextEditor seedBox_;
    // slider da intensidade do VARIA: retângulo em tela e valor 0..2
    // 54 → 84 px (pedido do autor, 2 out. 2026): a 54 o ajuste fino de
    // VARIA ficava curto demais para a mão — cada pixel valia ~3,8% do
    // alcance; a 84, ~2,4%.
    static constexpr int kVaryW = 84;
    juce::Rectangle<int> varySlider_;
    float varyAmount_ = 1.0f;
    bool varyDragging_ = false;
    int cmdY_ = 12;     // y da barra de comandos (12 = 1ª fileira)
    int cmdsW_ = 0;     // largura que a barra de comandos exige
    int btnY_ = 12;     // y do botão sendo desenhado agora
    std::uint64_t shownSeed_ = 0;
    juce::Image logo_;
    std::vector<Hit> hits_;
    std::map<int, std::chrono::steady_clock::time_point> flash_;
    std::uint64_t seed_ = 0;
    rasgo::panel::Lang lang_ = rasgo::panel::Lang::pt;
    rasgo::panel::StartMode startMode_ = rasgo::panel::StartMode::seed;
    bool rackOut_ = false, standby_ = false, vary_ = true, recording_ = false;
    double recSeconds_ = 0.0;   // tempo da tomada, para o contador do REC
    std::size_t visMods_ = 0, totalMods_ = 0, cables_ = 0;
    float vu_ = 0.0f;

public:
    void setOverlay(int o) { overlay_ = o; repaint(); }
private:
    int overlay_ = 0;   // 0 nenhum · 1 tutorial · 2 sobre
    bool compact_ = false;   // o COMPACTO aceso
};

// ---- o rack desenhado --------------------------------------------------
// Um único Component pinta tudo (immediate-mode), como o `redraw()` do
// painel X11 — em vez de milhares de juce::Slider, que seria a forma
// "JUCE idiomática" e a errada aqui: são ~60 módulos × N widgets, todos
// descritos por dados (`Panel`/`Widget`), e a interação já é por hit-test
// de pegada em mm.
class RackView : public juce::Component {
public:
    explicit RackView(Rack& r) : rack_(r) { setOpaque(true); }

    // px por mm — recalculado pra caber `kTargetRows` linhas na altura
    static constexpr float kSMin = 1.6f, kSMax = 2.6f;
    static constexpr int kTargetRows = 3;
    static constexpr float kGapMM = 3.0f;
    static constexpr int kPadPx = 14;
    static constexpr int kTopPadPx = 2;   // ver `relayout`

    int mmpx(float mm) const { return juce::roundToInt(mm * scale_); }


    void paint(juce::Graphics& g) override {
        g.fillAll(T.bg);
        // Só o que está à vista. O painel X11 já descartava módulo fora da
        // janela (`if (by + modH < kCaseTop || by > winH) continue;`); sem
        // isso aqui, o rack inteiro era repintado 30×/s mesmo com duas
        // fileiras visíveis.
        const juce::Rectangle<int> vis = g.getClipBounds();
        for (auto& m : mods_)
            if (m.bounds.intersects(vis)) paintModule(g, m);
        paintCables(g);
        paintInspector(g);
        paintValueTip(g);

        // Vista filtrada sem nada pra mostrar: uma dica no lugar do rack
        // vazio. Ficou essencial quando o [n] (descabear) entrou — em
        // RACK·SAÍDA, tirar todos os cabos esvazia a tela por completo, e
        // sem explicação isso parece o app ter quebrado.
        if (mods_.empty() && outputOnly_) {
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(13.0f));
            g.drawText(u8(rasgo::panel::tr(
                           rasgo::panel::strings::rackViewEmpty, lang_)),
                       0, viewportH_ / 3, getWidth(), 24,
                       juce::Justification::centred, false);
        }

        // fantasma do módulo vindo da paleta
        if (!spawnType_.empty()) {
            g.setColour(T.accent);
            g.setFont(juce::FontOptions(11.0f));
            g.drawText("+ " + u8(spawnType_), spawnAt_.x + 8, spawnAt_.y - 8,
                       160, 16, juce::Justification::centredLeft, false);
        }
    }

    // Cabos POR CIMA dos módulos, como no painel X11: curva com barriga
    // (`ui::cablePoints`, compartilhada com o painel pra os dois
    // desenharem a mesma curva), cor por hash determinístico do cabo —
    // paleta quente pra áudio, fria pra controle —, rompido = tracejado
    // na cor de aviso.
    // SEM lock: desenha do `cableSnap`, tirado uma vez por quadro pelo
    // timer com `try_lock`. Travar o grafo aqui roubava a corrida do
    // thread de áudio 30×/s — ver o comentário em `Rack::cableSnap`.
    void paintCables(juce::Graphics& g) {
        cableHits_.clear();
        // Destaque: o cabo sob o mouse e o do inspector aberto. Desenhados
        // DEPOIS dos outros (por cima), mais grossos e mais claros — e o do
        // inspector continua aceso enquanto a caixa está aberta, que agora
        // fica num canto fixo da tela, longe do cabo: o destaque é o que
        // liga uma coisa à outra.
        const int inspected = insp_.open ? snapIndexOfInspected() : -1;
        struct Hot { int x0, y0, x1, y1; juce::Colour col; bool cut; float w; };
        std::vector<Hot> hot;
        // ESTADO NO PRÓPRIO CABO (retorno do fórum do VCV Rack, 6 out.
        // 2026: "módulos escondidos no cabo" — o estado só aparecia no
        // inspector, depois de um clique). Agora o desenho diz:
        //  - GANHO   → espessura. 0..2, e o neutro (1,0) é a espessura de
        //              sempre (2 px); ganho 0 vira um fio de cabelo.
        //  - COND    → o cabo APAGA nos instantes em que o sorteio de
        //              condução diz "não passa" (o mesmo `conductingNow`
        //              do áudio, a ~20 Hz). Condutância baixa = cabo que
        //              pisca muito; 1,0 = aceso direto. Não é ícone: é o
        //              próprio comportamento, visto.
        //  - RELAÇÃO → um selo no meio do cabo com a operação (× ring,
        //              zigue-zague fold, − diferença), um arco com o AMT, e
        //              um fio pontilhado fino do companion até o selo: o
        //              segundo sinal que o cabo lê fica à vista.
        // Rompido continua tracejado na cor de aviso, como antes.
        struct Badge { float x, y, cx, cy; bool hasComp; juce::Colour col;
                       Relation rel; float amount; bool lit; };
        std::vector<Badge> badges;
        for (std::size_t i = 0; i < rack_.cableSnap.size(); ++i) {
            const auto& c = rack_.cableSnap[i];
            const JackScreen* s = findJack(c.source,
                                           static_cast<int>(c.sourcePort), true);
            const JackScreen* t = findJack(c.target,
                                           static_cast<int>(c.targetPort), false);
            if (!s || !t) continue;   // uma das pontas é o sink (não exibido)
            const bool cut = c.ruptured;
            const std::size_t h = c.source * 7 + c.sourcePort * 3
                + c.target * 5 + c.targetPort;
            juce::Colour col = cut ? T.warning
                : (s->kind == PortKind::Control ? kCableCtrl[h & 3]
                                                : kCableAudio[h & 3]);
            // STANDBY: nada está chegando à saída, e o cabeamento mostra
            // isso — esmaecido, mas inteiro (o patch continua rodando por
            // baixo; quem ROMPE tudo é o [espaço], e aí eles ficam
            // tracejados de `warning`).
            const int ii = static_cast<int>(i);
            const bool isHot = ii == hoverCable_ || ii == inspected;
            const float w = 1.0f + juce::jlimit(0.0f, 2.0f, c.gain);
            if (isHot)
                hot.push_back({s->x, s->y, t->x, t->y, col.brighter(0.45f), cut,
                               w + 2.0f});
            col = col.withMultipliedAlpha(ui::kCableOpacity);   // 50%, como o VCV (autor, 25/11)
            if (!cut && !c.conducting) col = col.withMultipliedAlpha(0.22f);
            if (silenced_) col = col.withMultipliedAlpha(0.32f);
            strokeCable(g, s->x, s->y, t->x, t->y, col, cut, w);
            cableHits_.push_back({i, s->x, s->y, t->x, t->y});
            if (c.hasRelation) {
                const auto pts = ui::cablePoints(
                    static_cast<float>(s->x), static_cast<float>(s->y),
                    static_cast<float>(t->x), static_cast<float>(t->y));
                const JackScreen* cj = findJack(c.companionNode,
                    static_cast<int>(c.companionPort), true);
                juce::Colour bc = cut ? T.warning
                    : (s->kind == PortKind::Control ? kCableCtrl[h & 3]
                                                    : kCableAudio[h & 3]);
                if (silenced_) bc = bc.withMultipliedAlpha(0.32f);
                badges.push_back({pts[7].x, pts[7].y,
                                  cj ? static_cast<float>(cj->x) : 0.0f,
                                  cj ? static_cast<float>(cj->y) : 0.0f,
                                  cj != nullptr, bc, c.relation, c.amount, isHot});
            }
        }
        for (const auto& c : hot)
            strokeCable(g, c.x0, c.y0, c.x1, c.y1, c.col, c.cut, c.w);
        for (const auto& b : badges) paintRelationBadge(g, b.x, b.y, b.cx, b.cy,
            b.hasComp, b.col, b.rel, b.amount, b.lit);
        if (cdrag_.active) {
            // Fonte sem sinal agora: o cabo sai acinzentado. Explica o
            // "liguei e não aconteceu nada" ANTES de ligar — e aponta o
            // culpado certo, que nesse caso é a origem e não o destino.
            juce::Colour col = cdrag_.kind == PortKind::Control
                ? kCableCtrl[0] : kCableAudio[0];
            if (dragSourceSilent_) col = col.withAlpha(0.30f);
            strokeCable(g, cdrag_.ax, cdrag_.ay, mouse_.x, mouse_.y, col, true);
        }
    }

    // ---- inspector de cabo ---------------------------------------------
    // Um cabo do Rasgo não é um fio: é um objeto com estado (ganho,
    // condutância, relação com um companion, ruptura com cicatriz). Esta
    // caixa é onde esse estado fica editável — ver `guia/RELACAO_DE_CABO.md`.
    // Diferente do painel X11, ela é ancorada em coordenadas de CONTEÚDO e
    // não de tela: rola junto com o rack, ficando sempre ao lado do cabo a
    // que pertence (no X11 não havia viewport, o ponto era o mesmo).
    void paintInspector(juce::Graphics& g) {
        inspHits_.clear();
        // `RASGO_INSPECIONAR=n` abre a caixa do n-ésimo cabo uma vez, no
        // primeiro quadro que tiver cabos — para capturas de tela e
        // documentação sem precisar mirar e clicar. Sem a variável, nada.
        if (!inspectEnvDone_ && !rack_.cableSnap.empty()) {
            inspectEnvDone_ = true;
            if (const char* v = std::getenv("RASGO_INSPECIONAR")) {
                const auto n = static_cast<std::size_t>(std::strtoul(v, nullptr, 10));
                if (n < rack_.cableSnap.size()) {
                    const auto& cv = rack_.cableSnap[n];
                    insp_ = {true, cv.target, cv.targetPort, 0, 0, 0, 0, 0, 0};
                }
            }
        }
        if (!insp_.open) return;
        const int si = snapIndexOfInspected();
        if (si < 0) { insp_.open = false; return; }     // o cabo sumiu

        const auto& c = rack_.cableSnap[static_cast<std::size_t>(si)];
        if (c.source >= rack_.graph.nodeCount() || c.target >= rack_.graph.nodeCount()
            || (c.hasRelation && c.companionNode >= rack_.graph.nodeCount())) {
            insp_.open = false;
            return;
        }
        const bool hasRel = c.hasRelation;
        // Linhas: título · relação · [companion · AMT] · GANHO · COND ·
        // romper/remover. Grupo 1 da caixa do cabo (2 out. 2026): GANHO e
        // REMOVER entraram, COND deixou de depender de haver relação (a
        // condutância sempre funcionou sozinha, e a caixa a escondia), o
        // companion aparece pelo nome, e o título traz a luz de condução e
        // a marca de realimentação.
        const int pad = 8, rowH = 20, bw = 210;
        const int rows = hasRel ? 8 : 6;   // o título ocupa duas
        const int bh = pad * 2 + rowH * rows;
        // Canto INFERIOR DIREITO da área visível (sugestão do autor, 2 out.
        // 2026), não mais ao lado do clique: ancorada no clique, a caixa
        // caía em cima de módulos e cabos vizinhos e mudava de lugar a cada
        // abertura. Fixa, ela está sempre onde o olho a espera; o cabo
        // inspecionado fica destacado (ver `paintCables`). Coordenadas da
        // view: acompanha a rolagem, sempre no canto da janela.
        juce::Rectangle<int> vis = getLocalBounds();
        if (auto* vp = findParentComponentOfClass<juce::Viewport>())
            vis = vp->getViewArea();
        insp_.bx = std::max(vis.getX() + 4, vis.getRight() - bw - 12);
        insp_.by = std::max(vis.getY() + 4, vis.getBottom() - bh - 12);
        insp_.bw = bw; insp_.bh = bh;

        g.setColour(T.surface);
        g.fillRect(insp_.bx, insp_.by, bw, bh);
        g.setColour(T.accent);
        g.drawRect(insp_.bx, insp_.by, bw, bh, 1);

        int ry = insp_.by + pad;
        // TÍTULO: as duas pontas com módulo E porta (sugestão do autor, 2
        // out. 2026). Com a caixa fixa no canto, longe do cabo, só os
        // módulos não bastavam: dois cabos entre os mesmos módulos eram
        // indistinguíveis. À direita: a luz de condução (acesa quando o
        // sorteio deixa passar NESTE quadro — com COND < 1 ela pisca) e a
        // marca de realimentação.
        {
            const auto portName = [&](std::size_t node, std::size_t port, bool out) {
                try {
                    const auto& n = rack_.graph.node(node);
                    return u8(out ? n.outputDescriptor(port).name
                                  : n.inputDescriptor(port).name);
                } catch (...) { return juce::String(); }
            };
            const juce::String dot = u8("  \xc2\xb7  ");
            const juce::String from = moduleLabel(c.source) + dot
                + portName(c.source, c.sourcePort, true);
            const juce::String to = u8("\xe2\x86\x92 ") + moduleLabel(c.target) + dot
                + portName(c.target, c.targetPort, false);
            const int tw = bw - pad * 2 - 16;
            g.setFont(juce::FontOptions(10.0f, juce::Font::bold));
            g.setColour(T.textPrimary);
            g.drawText(from, insp_.bx + pad, ry, tw, 14,
                       juce::Justification::centredLeft, true);
            g.drawText(to, insp_.bx + pad, ry + rowH - 4, tw, 14,
                       juce::Justification::centredLeft, true);
            const float lx = static_cast<float>(insp_.bx + bw - pad - 9);
            g.setColour(c.conducting && !c.ruptured ? T.accent : T.recessed);
            g.fillEllipse(lx, static_cast<float>(ry + 3), 8.0f, 8.0f);
            g.setColour(T.line);
            g.drawEllipse(lx, static_cast<float>(ry + 3), 8.0f, 8.0f, 1.0f);
            if (c.feedback) {
                g.setFont(juce::FontOptions(8.0f));
                g.setColour(T.warning);
                g.drawText(u8("\xe2\x86\xba ") + u8(rasgo::panel::tr(
                               rasgo::panel::strings::inspFeedback, lang_)),
                           insp_.bx + pad, ry + 2 * rowH - 8, bw - pad * 2, 10,
                           juce::Justification::centredRight, false);
            }
        }
        ry += 2 * rowH;

        const auto boxBtn = [&](int bx, int by, int bwp, int bhp,
                                const char* label, bool active, InspAct act) {
            if (active) { g.setColour(T.accent); g.fillRect(bx, by, bwp, bhp); }
            g.setColour(active ? T.accent : T.line);
            g.drawRect(bx, by, bwp, bhp, 1);
            g.setColour(active ? T.bg : T.textSecondary);
            g.setFont(juce::FontOptions(9.0f));
            g.drawText(u8(label), bx + 2, by, bwp - 4, bhp,
                       juce::Justification::centred, false);
            inspHits_.push_back({{bx, by, bwp, bhp}, act});
        };

        int cx = insp_.bx + pad;
        const int relW = (bw - pad * 2) / 4;
        // `Relation{}` é o enumerador zero (None). No painel X11 isso era
        // obrigatório porque `Xlib.h` define a macro `None`; aqui não é,
        // mas mantenho a forma pra os dois lerem igual.
        boxBtn(cx, ry, relW, rowH - 2, "NONE",
               c.relation == Relation{}, InspAct::RelNone);
        cx += relW;
        boxBtn(cx, ry, relW, rowH - 2, "RING",
               c.relation == Relation::RingMod, InspAct::RelRing);
        cx += relW;
        boxBtn(cx, ry, relW, rowH - 2, "FOLD",
               c.relation == Relation::Fold, InspAct::RelFold);
        cx += relW;
        boxBtn(cx, ry, bw - pad - cx + insp_.bx, rowH - 2, "DIFF",
               c.relation == Relation::Difference, InspAct::RelDiff);
        ry += rowH;

        const auto sliderRow = [&](const char* label, float v, InspAct act,
                                   bool centreMark) {
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(9.0f));
            g.drawText(u8(label), insp_.bx + pad, ry, 40, rowH - 2,
                       juce::Justification::centredLeft, false);
            const int trackX = insp_.bx + pad + 42;
            const int trackW = bw - pad * 2 - 42;
            g.setColour(T.line);
            g.drawRect(trackX, ry + 3, trackW, rowH - 8, 1);
            const int fillW = static_cast<int>(
                static_cast<float>(trackW) * juce::jlimit(0.0f, 1.0f, v));
            if (fillW > 0) {
                g.setColour(T.accent);
                g.fillRect(trackX, ry + 3, fillW, rowH - 8);
            }
            if (centreMark) {   // ganho neutro (1,0) no meio da trilha
                g.setColour(T.textSecondary.withAlpha(0.8f));
                g.drawVerticalLine(trackX + trackW / 2,
                                   static_cast<float>(ry + 4),
                                   static_cast<float>(ry + rowH - 6));
            }
            inspHits_.push_back({{trackX, ry, trackW, rowH - 2}, act});
            ry += rowH;
        };

        if (hasRel) {
            // o segundo sinal, pelo nome; clicar volta ao modo de escolha
            juce::String comp = moduleLabel(c.companionNode);
            try {
                comp += u8("  \xc2\xb7  ") + u8(rack_.graph.node(c.companionNode)
                            .outputDescriptor(c.companionPort).name);
            } catch (...) {}
            const juce::Rectangle<int> cr(insp_.bx + pad, ry, bw - pad * 2, rowH - 2);
            g.setColour(T.line);
            g.drawRect(cr, 1);
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(9.0f));
            g.drawText(u8("COMP  ") + comp, cr.reduced(4, 0),
                       juce::Justification::centredLeft, false);
            inspHits_.push_back({cr, InspAct::Companion});
            ry += rowH;
            sliderRow("AMT", c.amount, InspAct::Amount, false);
        }
        sliderRow("GAIN", c.gain * 0.5f, InspAct::Gain, true);   // 0..2
        sliderRow("COND", c.conductance, InspAct::Conductance, false);

        const bool ruptured = c.ruptured;
        const int half = (bw - pad * 2 - 4) / 2;
        boxBtn(insp_.bx + pad, ry, half, rowH - 2,
               rasgo::panel::tr(ruptured ? rasgo::panel::strings::inspReconnect
                                         : rasgo::panel::strings::inspRupture,
                                lang_).c_str(),
               ruptured, InspAct::Rupture);
        boxBtn(insp_.bx + pad + half + 4, ry, half, rowH - 2,
               rasgo::panel::tr(rasgo::panel::strings::inspRemove, lang_).c_str(),
               false, InspAct::Remove);
    }

    // Prepara a afordância do cabeamento: quem alcança a saída, e se a
    // fonte de onde se está puxando tem sinal agora.
    void beginDragAffordance(std::size_t sourceNode) {
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            dragFeeds_ = rack_.graph.nodesFeeding(rack_.sink);
        }
        const auto it = rack_.scopeSnap.find(sourceNode);
        dragSourceSilent_ = it == rack_.scopeSnap.end()
                            || it->second.peak() < 1.0e-4f;
    }

    // `true` se ligar NESTE nó produz som agora — isto é, se ele alcança a
    // saída. Puxando de uma ENTRADA, quem precisa alcançar é o dono dela,
    // e a resposta é a mesma pra todos os destinos.
    bool audibleTarget(std::size_t node) const {
        const std::size_t n = cdrag_.fromOutput ? node : cdrag_.node;
        return n < dragFeeds_.size() && dragFeeds_[n] != 0;
    }

    // índice do cabo inspecionado no SNAPSHOT (-1 se já não existe)
    int snapIndexOfInspected() const {
        for (std::size_t i = 0; i < rack_.cableSnap.size(); ++i)
            if (rack_.cableSnap[i].target == insp_.tnode
                && rack_.cableSnap[i].targetPort == insp_.tport)
                return static_cast<int>(i);
        return -1;
    }
    // …e no grafo VIVO (chamar sob `gmx`)
    int liveIndexOfInspected() const {
        for (std::size_t i = 0; i < rack_.graph.cableCount(); ++i) {
            const auto& c = rack_.graph.cable(i);
            if (c.target().node == insp_.tnode && c.target().port == insp_.tport)
                return static_cast<int>(i);
        }
        return -1;
    }

    // "OSC", "OSC 2"… — desambigua quando há vários do mesmo tipo, como no
    // painel X11
    juce::String moduleLabel(std::size_t nodeId) const {
        if (nodeId >= rack_.graph.nodeCount()) return "?";
        const std::string ty = rack_.graph.node(nodeId).type();
        int count = 0, mine = -1;
        for (const auto& m : mods_) {
            if (m.id >= rack_.graph.nodeCount()) continue;
            if (rack_.graph.node(m.id).type() != ty) continue;
            if (m.id == nodeId) mine = count;
            ++count;
        }
        if (count <= 1 || mine < 0) return u8(ty);
        return u8(ty) + " " + juce::String(mine + 1);
    }

    // O selo de relação no meio do cabo (ver `paintCables`). Desenhado com
    // `Path`, não com fonte: os glifos ×/−/zigue-zague ficam iguais em
    // qualquer sistema e em qualquer idioma.
    void paintRelationBadge(juce::Graphics& g, float x, float y, float cx,
                            float cy, bool hasComp, juce::Colour col,
                            Relation rel, float amount, bool lit) const {
        const float r = 9.0f;
        if (hasComp) {
            juce::Path line;
            line.startNewSubPath(cx, cy);
            line.lineTo(x, y);
            const float dash[] = {1.5f, 3.0f};
            juce::Path dotted;
            juce::PathStrokeType(1.0f).createDashedStroke(dotted, line, dash, 2);
            g.setColour(col.withMultipliedAlpha(lit ? 0.95f : 0.6f));
            g.fillPath(dotted);
        }
        g.setColour(T.surface);
        g.fillEllipse(x - r, y - r, 2 * r, 2 * r);
        g.setColour(col.withMultipliedAlpha(0.45f));
        g.drawEllipse(x - r, y - r, 2 * r, 2 * r, 1.0f);
        if (amount > 0.0f) {        // AMT: arco a partir do topo, horário
            juce::Path arc;
            arc.addCentredArc(x, y, r, r, 0.0f, 0.0f,
                              juce::MathConstants<float>::twoPi
                                  * juce::jlimit(0.0f, 1.0f, amount), true);
            g.setColour(col);
            g.strokePath(arc, juce::PathStrokeType(2.0f));
        }
        juce::Path glyph;
        const float a = 4.0f;
        switch (rel) {
        case Relation::RingMod:
            glyph.startNewSubPath(x - a, y - a); glyph.lineTo(x + a, y + a);
            glyph.startNewSubPath(x + a, y - a); glyph.lineTo(x - a, y + a);
            break;
        case Relation::Fold:
            glyph.startNewSubPath(x - a, y + a * 0.6f);
            glyph.lineTo(x - a * 0.35f, y - a * 0.6f);
            glyph.lineTo(x + a * 0.35f, y + a * 0.6f);
            glyph.lineTo(x + a, y - a * 0.6f);
            break;
        case Relation::Difference:
            glyph.startNewSubPath(x - a, y); glyph.lineTo(x + a, y);
            break;
        case Relation::None:
            break;
        }
        g.setColour(lit ? T.textPrimary : col.brighter(0.3f));
        g.strokePath(glyph, juce::PathStrokeType(1.6f));
    }

    void strokeCable(juce::Graphics& g, int x0, int y0, int x1, int y1,
                     juce::Colour col, bool dashed, float width = 2.0f) const {
        const auto pts = ui::cablePoints(
            static_cast<float>(x0), static_cast<float>(y0),
            static_cast<float>(x1), static_cast<float>(y1));
        juce::Path path;
        path.startNewSubPath(pts[0].x, pts[0].y);
        for (std::size_t k = 1; k < pts.size(); ++k)
            path.lineTo(pts[k].x, pts[k].y);
        g.setColour(col);
        if (dashed) {
            const float dash[] = {5.0f, 4.0f};
            juce::Path dashedPath;
            juce::PathStrokeType(width * 0.5f).createDashedStroke(dashedPath, path,
                                                                  dash, 2);
            g.fillPath(dashedPath);
        } else {
            g.strokePath(path, juce::PathStrokeType(width));
        }
    }

    void mouseDown(const juce::MouseEvent& e) override {
        arrastouAntes_ = arrastou_; arrastou_ = false;
        mouse_ = e.getPosition();
        if (onFocusWanted) onFocusWanted();

        // Botão do MEIO paneia o rack, como no painel X11 — inclusive
        // durante o cabeamento, pra alcançar um jack fora da tela sem
        // largar o cabo.
        if (e.mods.isMiddleButtonDown()) {
            if (auto* vp = findParentComponentOfClass<juce::Viewport>())
                pan_ = {true, e.getPosition().y, vp->getViewPositionY()};
            return;
        }

        // ---- escolhendo o companion de uma relação de cabo ------------
        // qualquer SAÍDA serve, inclusive a própria origem do cabo (a
        // auto-relação é legítima — ver `guia/RELACAO_DE_CABO.md` §1)
        if (picking_) {
            const int ji = jackAt(e.getPosition());
            if (ji >= 0 && jacks_[static_cast<std::size_t>(ji)].isOut) {
                const JackScreen j = jacks_[static_cast<std::size_t>(ji)];
                std::lock_guard<std::mutex> lk(rack_.gmx);
                const int li = liveIndexOfInspected();
                if (li >= 0) {
                    Cable& c = rack_.graph.cable(static_cast<std::size_t>(li));
                    c.setRelation(c.relation(), j.node,
                                  static_cast<std::size_t>(j.port),
                                  c.relationAmount());
                }
            }
            picking_ = false;
            repaint();
            return;
        }

        // ---- inspector aberto: seus botões, ou fecha ------------------
        if (insp_.open && handleInspectorClick(e)) { repaint(); return; }

        // ---- jack: começa a cabear, ou (botão direito) desliga --------
        const int ji = jackAt(e.getPosition());
        if (ji >= 0) {
            const JackScreen j = jacks_[static_cast<std::size_t>(ji)];
            if (e.mods.isRightButtonDown()) {
                bool any = false;
                rack_.pushUndo();          // cortar cabo é desfazível
                {
                    std::lock_guard<std::mutex> lk(rack_.gmx);
                    const auto before = rack_.graph.nodesFeeding(rack_.sink);
                    if (!j.isOut) {
                        any = rack_.graph.disconnect(
                            j.node, static_cast<std::size_t>(j.port));
                    } else {
                        // tira todos os cabos que SAEM deste jack — menos
                        // a ligação final à saída de som, que não aparece
                        // no rack e não teria como ser refeita (ver
                        // `Rack::clearCables`)
                        for (std::size_t i = rack_.graph.cableCount(); i-- > 0;) {
                            const auto& c = rack_.graph.cable(i);
                            if (c.target().node == rack_.sink) continue;
                            if (c.source().node == j.node
                                && static_cast<int>(c.source().port) == j.port) {
                                rack_.graph.disconnect(c.target().node,
                                                       c.target().port);
                                any = true;
                            }
                        }
                    }
                    if (any) {
                        rack_.reprepare();   // sem isto o corte não vale
                        keepVisibleAfterCut(before);
                    }
                }
                if (any) layoutFor(viewportW_, viewportH_);  // vista filtrada
                repaint();
                return;
            }

            // botão esquerdo numa ENTRADA já cabeada: "pega" a ponta —
            // desliga e ancora o arrasto na saída de origem, que é o gesto
            // de repatchear sem ter que ir até a outra ponta
            if (!j.isOut) {
                int from = -1;
                std::size_t srcNode = 0;
                rack_.pushUndo();          // repatchear é desfazível
                {
                    std::lock_guard<std::mutex> lk(rack_.gmx);
                    for (std::size_t i = 0; i < rack_.graph.cableCount(); ++i) {
                        const auto& c = rack_.graph.cable(i);
                        if (c.target().node == j.node
                            && static_cast<int>(c.target().port) == j.port) {
                            from = static_cast<int>(i); break;
                        }
                    }
                    if (from >= 0) {
                        const auto src = rack_.graph.cable(
                            static_cast<std::size_t>(from)).source();
                        const auto before = rack_.graph.nodesFeeding(rack_.sink);
                        rack_.graph.disconnect(
                            j.node, static_cast<std::size_t>(j.port));
                        rack_.reprepare();
                        keepVisibleAfterCut(before);
                        rebuildJacks();
                        const JackScreen* sj = findJack(
                            src.node, static_cast<int>(src.port), true);
                        cdrag_ = {true, src.node, static_cast<int>(src.port),
                                  true, sj ? sj->kind : PortKind::Audio,
                                  sj ? sj->x : e.getPosition().x,
                                  sj ? sj->y : e.getPosition().y};
                        srcNode = src.node;
                    }
                }
                // FORA do lock: `beginDragAffordance` trava o `gmx` por
                // conta própria, e `std::mutex` não é reentrante. Chamada
                // aqui dentro (como foi de ab316bf até a v0.1.0), travar
                // duas vezes na mesma thread é comportamento indefinido. No
                // Linux a thread de mensagens congela esperando a si mesma
                // (comprovado com um teste mínimo em 1 out. 2026); a STL
                // da MSVC detecta a reentrada e lança exceção, o que é
                // compatível com o relato de um usuário do Windows 10 no
                // mesmo dia: "crash ao tirar um cabo de um módulo". O
                // gesto era o mais comum de repatchear — clicar numa
                // entrada já cabeada para pegar a ponta do cabo.
                if (from >= 0) {
                    beginDragAffordance(srcNode);
                    repaint();
                    return;
                }
            }

            cdrag_ = {true, j.node, j.port, j.isOut, j.kind, j.x, j.y};
            beginDragAffordance(j.node);
            juce::Desktop::getInstance().beginDragAutoRepeat(40);
            repaint();
            return;
        }

        for (const auto& m : mods_) {
            if (!m.bounds.contains(e.getPosition())) continue;
            // [x] de remover — só ao SOLTAR sobre ele, sem arrastar (11/11/2026,
            // autor: "às vezes chega até a remover o módulo"). Antes removia
            // no instante do clique: um clique que escorregava perto do canto
            // tirava o módulo.
            if (removeBox(m).contains(e.getPosition())) {
                pendingRemove_ = static_cast<int>(m.id);
                downAt_ = e.getPosition();
                return;
            }
            Signal& node = rack_.graph.node(m.id);

            // MATRIX: arrasto vertical numa célula ajusta `g<jk>` — mesma
            // via do knob genérico, só a área de pega é outra
            if (node.type() == "MATRIX") {
                for (int j = 0; j < 4; ++j)
                    for (int k = 0; k < 4; ++k) {
                        const ui::RectMM rm = ui::matrixCellMM(j, k);
                        const juce::Rectangle<int> cell(
                            m.bounds.getX() + mmpx(rm.x),
                            m.bounds.getY() + mmpx(rm.y),
                            mmpx(rm.w), mmpx(rm.h));
                        if (!cell.contains(e.getPosition())) continue;
                        const char id[4] = {'g', static_cast<char>('1' + j),
                                            static_cast<char>('1' + k), 0};
                        drag_ = {true, m.id, std::string(id),
                                 rack_.graph.parameterUserValue(m.id, id),
                                 -1.0f, 1.0f, e.getPosition().y};
                        return;
                    }
            }

            for (const auto& w : m.panel.widgets) {
                if (node.type() == "MATRIX" && w.kind == Widget::Kind::Knob
                    && ui::isMatrixCellBind(w.bind)) continue;
                if (w.kind != Widget::Kind::Knob
                    && w.kind != Widget::Kind::Slider
                    && w.kind != Widget::Kind::Toggle) continue;
                if (!widgetBounds(m, w).contains(e.getPosition())) continue;
                if (w.kind == Widget::Kind::Toggle) {
                    // toggle vira na hora (não arrasta)
                    float from = 0.0f, to = 0.0f;
                    {
                        std::lock_guard<std::mutex> lk(rack_.gmx);
                        from = rack_.graph.parameterUserValue(m.id, w.bind);
                        to = from >= 0.5f ? 0.0f : 1.0f;
                        rack_.graph.setParameterBase(m.id, w.bind, to);
                    }
                    if (onParamGesture) onParamGesture(m.id, w.bind, from, to);
                    repaint();
                } else {
                    const ParameterDescriptor* d = paramDesc(node, w.bind);
                    drag_ = {true, m.id, w.bind,
                             rack_.graph.parameterUserValue(m.id, w.bind),
                             d ? d->minimum : 0.0f, d ? d->maximum : 1.0f,
                             e.getPosition().y};
                }
                return;
            }
            // QUANTIZER: clicar no visor abre o banco de escalas (23/11/2026)
            if (node.type() == "QUANTIZER" && onOpenScaleBank)
                for (const auto& w : m.panel.widgets)
                    if (w.kind == Widget::Kind::Display
                        && widgetBounds(m, w).contains(e.getPosition())) {
                        onOpenScaleBank(m.id);
                        return;
                    }
            // SCOPE: clicar no Display alterna onda ↔ espectro
            if (node.type() == "SCOPE")
                for (const auto& w : m.panel.widgets)
                    if (w.kind == Widget::Kind::Display
                        && widgetBounds(m, w).contains(e.getPosition())) {
                        scopeView_[m.id] = (scopeView_[m.id] + 1) % 2;
                        repaint();
                        return;
                    }
            // Corpo do módulo COM um cabo passando por cima: as duas
            // ações querem o mesmo pixel — abrir o inspector do cabo e
            // arrastar o módulo. Dar prioridade a uma delas quebra a
            // outra (foi o que aconteceu: priorizar o cabo matou o
            // arrasto de módulo). Quem decide é o GESTO, não a posição:
            // soltar sem mover = clique = inspector; mover além do limiar
            // = arrasto de módulo. Só decidimos no `mouseDrag`/`mouseUp`.
            //
            // Regra do autor (2 out. 2026), que substitui a decisão pelo
            // gesto descrita acima: clique SOBRE UM CABO é sempre do cabo —
            // abre o inspector ao soltar, e arrastar dali não move nada. O
            // módulo só se desloca se o clique começar numa área SEM cabo e
            // o arrasto passar de `kDragSlopPx`. Antes, um clique que errava
            // o cabo por um pixel virava arrasto, e a menor tremida da mão
            // tirava o módulo do lugar — era preciso DESFAZ e recomeçar.
            downAt_ = e.getPosition();
            if (const int ci = cableUnder(e.getPosition()); ci >= 0) {
                pendingInspect_ = ci;
                return;
            }
            // PEGA GENEROSA (11/11/2026, autor: "quando quero alterar o valor
            // do knob com o mouse o módulo se desloca de lugar"): um clique
            // que errou o knob por pouco (até ~4 mm) vai para o knob ou
            // slider mais próximo, em vez de pegar o módulo.
            if (const Widget* nw = nearestControl(m, e.getPosition(), 4.0f)) {
                const ParameterDescriptor* d = paramDesc(node, nw->bind);
                drag_ = {true, m.id, nw->bind,
                         rack_.graph.parameterUserValue(m.id, nw->bind),
                         d ? d->minimum : 0.0f, d ? d->maximum : 1.0f,
                         e.getPosition().y};
                return;
            }
            // O MÓDULO SÓ SE MOVE PELA FAIXA DO NOME (o topo, onde está o
            // nome) — arrastar no resto do painel não o desloca mais.
            if (!titleStrip(m).contains(e.getPosition())) return;
            mdrag_ = {true, m.id, false};
            juce::Desktop::getInstance().beginDragAutoRepeat(40);
            return;
        }

        // fora de qualquer módulo: ainda pode ser o corpo de um cabo
        return (void)tryOpenInspector(e);
    }

    // Clique no CORPO de um cabo → abre o inspector daquele cabo.
    //
    // Ordem de prioridade: jack e CONTROLE ganham sempre (são alvos
    // pequenos e intencionais). Mas o cabo ganha do CORPO do módulo, e
    // isso é deliberado: os cabos são desenhados POR CIMA dos módulos, e
    // como os módulos ocupam quase toda a case, deixar o corpo do módulo
    // ganhar fazia quase todo o comprimento do cabo virar zona morta — só
    // dava pra abrir o inspector nas frestas entre fileiras. Era o relato
    // "preciso clicar várias vezes até achar o ponto certo". Arrastar o
    // módulo continua funcionando em toda parte onde não passa cabo.
    //
    // Alcance proporcional ao zoom: fixo em pixel ficava minúsculo em
    // zoom alto, e mirar numa curva fina já é mais difícil que num jack.
    // índice do cabo sob o ponto (-1 se nenhum)
    //
    // De 15 set. a 2 out. 2026 esta função passava o PONTO por último a
    // `pointNearCable`, que o espera primeiro: testava se o jack de origem
    // estava perto de uma curva do destino até o mouse. O clique no cabo
    // acertava por acaso — o "fico tentando várias vezes" do autor. Agora
    // usa `nearestCable`, testada no ctest, que também escolhe o MAIS
    // PRÓXIMO quando dois cabos passam perto.
    int cableUnder(juce::Point<int> p) const {
        const float tol = static_cast<float>(mmpx(5.0f) + 3);
        std::vector<ui::CableEnds> ends;
        ends.reserve(cableHits_.size());
        for (const auto& ch : cableHits_)
            ends.push_back({static_cast<float>(ch.x0), static_cast<float>(ch.y0),
                            static_cast<float>(ch.x1), static_cast<float>(ch.y1)});
        const int k = ui::nearestCable(static_cast<float>(p.x),
                                       static_cast<float>(p.y), ends, tol);
        return k < 0 ? -1 : static_cast<int>(cableHits_[static_cast<std::size_t>(k)].cable);
    }

    // Há um controle (jack, knob, slider, toggle, célula da MATRIX, [x])
    // sob o ponto? Esses ganham do cabo no clique, então o destaque de
    // cabo não acende sobre eles — o destaque tem que mostrar exatamente
    // o que o clique vai pegar.
    bool controlAt(juce::Point<int> p) const {
        if (jackAt(p) >= 0) return true;
        for (const auto& m : mods_) {
            if (!m.bounds.contains(p)) continue;
            if (juce::Rectangle<int>(m.bounds.getRight() - 15, m.bounds.getY() + 2,
                                     13, 13).contains(p))
                return true;
            const std::string ty = rack_.graph.node(m.id).type();
            if (ty == "MATRIX")
                for (int j = 0; j < 4; ++j)
                    for (int k = 0; k < 4; ++k) {
                        const ui::RectMM rm = ui::matrixCellMM(j, k);
                        if (juce::Rectangle<int>(m.bounds.getX() + mmpx(rm.x),
                                                 m.bounds.getY() + mmpx(rm.y),
                                                 mmpx(rm.w), mmpx(rm.h)).contains(p))
                            return true;
                    }
            for (const auto& w : m.panel.widgets) {
                const bool interactive = w.kind == Widget::Kind::Knob
                    || w.kind == Widget::Kind::Slider
                    || w.kind == Widget::Kind::Toggle
                    || (w.kind == Widget::Kind::Display && ty == "SCOPE");
                if (interactive && widgetBounds(m, w).contains(p)) return true;
            }
            return false;
        }
        return false;
    }

    // Destaque do cabo sob o mouse (sugestão do autor, 2 out. 2026): sem
    // ele só se sabia se o ponteiro estava no cabo DEPOIS de clicar.
    void mouseMove(const juce::MouseEvent& e) override {
        setHoverCable(controlAt(e.getPosition()) ? -1 : cableUnder(e.getPosition()));
    }
    void mouseExit(const juce::MouseEvent&) override { setHoverCable(-1); }
    void setHoverCable(int h) {
        if (h == hoverCable_) return;
        hoverCable_ = h;
        setMouseCursor(h >= 0 ? juce::MouseCursor::PointingHandCursor
                              : juce::MouseCursor::NormalCursor);
        repaint();
    }

    void openInspectorFor(int snapIdx, juce::Point<int> at) {
        if (snapIdx < 0
            || static_cast<std::size_t>(snapIdx) >= rack_.cableSnap.size()) return;
        const auto& cv = rack_.cableSnap[static_cast<std::size_t>(snapIdx)];
        insp_ = {true, cv.target, cv.targetPort, at.x, at.y, 0, 0, 0, 0};
        repaint();
    }

    bool tryOpenInspector(const juce::MouseEvent& e) {
        if (!e.mods.isLeftButtonDown()) return false;
        const int ci = cableUnder(e.getPosition());
        if (ci < 0) return false;
        openInspectorFor(ci, e.getPosition());
        return true;
    }

    // Levar o cabo (ou o módulo) para perto da borda rola o rack, como no
    // painel X11. Duas peças são necessárias:
    //  - `Viewport::autoScroll`, que faz a rolagem em si;
    //  - `beginDragAutoRepeat`, sem o qual o JUCE só entrega `mouseDrag`
    //    quando o ponteiro SE MOVE — parado na borda, a rolagem parava
    //    depois de um passo só.
    // Devolve true se rolou (aí o repinte tem que ser do rack inteiro: o
    // conteúdo andou sob o ponteiro e o retângulo sujo do cabo não vale).
    bool autoScrollAtEdge(const juce::MouseEvent& e) {
        auto* vp = findParentComponentOfClass<juce::Viewport>();
        if (vp == nullptr) return false;
        const auto p = vp->getLocalPoint(this, e.getPosition());
        return vp->autoScroll(p.x, p.y, 48, 14);
    }

    void mouseDrag(const juce::MouseEvent& e) override {
        if (pan_.active) {
            if (auto* vp = findParentComponentOfClass<juce::Viewport>())
                vp->setViewPosition(0, std::max(0,
                    pan_.startView + (pan_.startY - e.getPosition().y)));
            return;
        }
        // slider AMT/COND do inspector: barra HORIZONTAL, o valor segue a
        // posição X do mouse na trilha (não um delta vertical)
        if (cslide_.active) {
            // sem `pushUndo` aqui: o clique que iniciou o arrasto já
            // empilhou. Um snapshot por pixel encheria a pilha e faria o
            // desfazer andar um pixel de cada vez.
            std::lock_guard<std::mutex> lk(rack_.gmx);
            const int li = liveIndexOfInspected();
            if (li >= 0)
                applyCableSlider(rack_.graph.cable(static_cast<std::size_t>(li)),
                                 e.getPosition().x);
            repaint();
            return;
        }
        // clique que começou num cabo: arrastar além do limiar desiste do
        // clique, e não move nada (regra do autor — ver `mouseDown`)
        if (pendingInspect_ >= 0 && !mdrag_.active) {
            if (e.getPosition().getDistanceFrom(downAt_) > kDragSlopPx)
                pendingInspect_ = -1;
            return;
        }
        if (pendingRemove_ >= 0) {   // escorregou do [x]: não remove
            if (e.getPosition().getDistanceFrom(downAt_) > kDragSlopPx)
                pendingRemove_ = -1;
            return;
        }
        if (mdrag_.active) {
            if (!mdrag_.moved) {          // ainda é clique: zona morta
                if (e.getPosition().getDistanceFrom(downAt_) <= kDragSlopPx)
                    return;
                mdrag_.moved = true;
                // a fotografia do DESFAZ é tirada ANTES de o módulo sair do
                // lugar: desfazer devolve-o à posição de antes do arrasto
                // (antes, a remoção na paleta fotografava já na posição nova)
                rack_.pushUndo();
            }
            autoScrollAtEdge(e);
            mouse_ = e.getPosition();
            // reordenar ao vivo — só na vista TODOS: nas filtradas a ordem
            // visível é parcial e a conta do índice de destino não fecha.
            // Arrastar pra a paleta pra remover continua valendo nas duas.
            reorderTo(mdrag_.id, e.getPosition());
            repaint();
            return;
        }
        if (cdrag_.active) {
            if (autoScrollAtEdge(e)) {
                mouse_ = e.getPosition();
                repaint();
                return;
            }
            // Repinta só o que o cabo elástico tocou: a união do traçado
            // anterior com o novo, com folga. Repintar o rack inteiro a
            // cada evento de mouse fazia o cabo ficar atrás do ponteiro —
            // era o "puxo o cabo e não me obedece".
            const juce::Point<int> a{cdrag_.ax, cdrag_.ay};
            juce::Rectangle<int> dirty =
                juce::Rectangle<int>(a, mouse_)
                    .getUnion(juce::Rectangle<int>(a, e.getPosition()));
            mouse_ = e.getPosition();
            // a BARRIGA do cabo desce abaixo dos dois extremos, e a folga
            // cresce com a distância horizontal (`cablePoints`: 18 + dx/6)
            // — sem somar isso, o retângulo sujo corta a curva e deixa
            // rastro
            const int sag = 18 + std::max(std::abs(a.x - mouse_.x),
                                          std::abs(a.x - e.getPosition().x)) / 6;
            dirty.setBottom(dirty.getBottom() + sag);
            repaint(dirty.expanded(mmpx(6.0f) + 6));
            return;
        }
        if (!drag_.active) return;
        // MESMA matemática do painel X11: 220 px = curso inteiro; faixa
        // larga (razão > 30, tipo frequência) é exponencial, senão linear.
        // Shift: ajuste fino, quatro vezes mais lento (como na roda)
        drag_.curso += static_cast<float>(drag_.lastY - e.getPosition().y) / 220.0f
                     * (e.mods.isShiftDown() ? 0.25f : 1.0f);
        drag_.lastY = e.getPosition().y;
        if (std::abs(drag_.startY - drag_.lastY) > 3) arrastou_ = true;
        const float dy = drag_.curso;
        float v;
        if (drag_.lo > 0.0f && drag_.hi / drag_.lo > 30.0f) {
            const float k = std::log(drag_.hi / drag_.lo);
            float t = std::log(drag_.startVal / drag_.lo) / k + dy;
            t = juce::jlimit(0.0f, 1.0f, t);
            v = drag_.lo * std::exp(k * t);
        } else {
            v = drag_.startVal + dy * (drag_.hi - drag_.lo);
        }
        v = juce::jlimit(drag_.lo, drag_.hi, v);
        // sem o `gmx` (20/11/2026): só a interface muda a estrutura do
        // grafo, e o valor e a base da modulação são `RtFloat` — o áudio
        // não espera a mão do músico
        rack_.graph.setParameterBase(drag_.node, drag_.bind, v);
        repaint();
    }

    void mouseUp(const juce::MouseEvent& e) override {
        juce::Desktop::getInstance().beginDragAutoRepeat(0);
        if (pan_.active) { pan_.active = false; return; }
        if (cslide_.active) { cslide_.active = false; return; }
        if (pendingInspect_ >= 0 && !mdrag_.active) {   // clique num cabo
            openInspectorFor(pendingInspect_, downAt_);
            pendingInspect_ = -1;
            return;
        }
        if (pendingRemove_ >= 0) {
            const int pr = pendingRemove_;
            pendingRemove_ = -1;
            for (const auto& m : mods_)
                if (static_cast<int>(m.id) == pr && removeBox(m).contains(e.getPosition())
                    && e.getPosition().getDistanceFrom(downAt_) <= kDragSlopPx
                    && onRemoveModule) {
                    onRemoveModule(m.id, true);
                    break;
                }
            repaint();
            return;
        }
        if (mdrag_.active) {
            const std::size_t id = mdrag_.id;
            const bool moved = mdrag_.moved;
            mdrag_.active = false;
            // soltou sobre a paleta = tira o módulo da case — só se houve
            // arrasto de verdade, nunca num clique parado
            if (moved && overPalette && overPalette(e.getScreenPosition())
                && onRemoveModule)
                onRemoveModule(id, false);   // o DESFAZ já foi empilhado no arrasto
            repaint();
            return;
        }
        if (drag_.active) {
            // Registra no SYSTEM SCORE a mudança feita à mão, do valor em
            // que o controle estava ao soltar — um evento por gesto, não
            // um por pixel de arrasto.
            const float to = rack_.graph.parameterUserValue(drag_.node, drag_.bind);
            if (to != drag_.startVal && onParamGesture)
                onParamGesture(drag_.node, drag_.bind, drag_.startVal, to);
            drag_.active = false;
        }
        if (!cdrag_.active) return;
        const int ji = jackAt(e.getPosition());
        if (ji >= 0) {
            const JackScreen j = jacks_[static_cast<std::size_t>(ji)];
            if (j.isOut != cdrag_.fromOutput) {   // polaridade oposta
                // O caso que mais precisa de desfazer: o músico liga um
                // cabo, o resultado não é o esperado, e ele já não sabe
                // ao certo qual ligação fez.
                rack_.pushUndo();
                const std::size_t s = cdrag_.fromOutput ? cdrag_.node : j.node;
                const int sp = cdrag_.fromOutput ? cdrag_.port : j.port;
                const std::size_t d = cdrag_.fromOutput ? j.node : cdrag_.node;
                const int dp = cdrag_.fromOutput ? j.port : cdrag_.port;
                {
                    std::lock_guard<std::mutex> lk(rack_.gmx);
                    tryPatch(s, sp, d, dp);
                }
                // Retorno DEPOIS do ato, em vez de restrição antes: se o
                // caminho recém-ligado ainda não chega ao som, a caixa
                // LEARN diz isso numa linha. Não impede nada — ensina a
                // topologia enquanto a pessoa explora.
                if (!audibleTarget(d) && onNotice)
                    onNotice(rasgo::panel::tr(
                        rasgo::panel::strings::cableNotAudible, lang_));
            }
        }
        cdrag_.active = false;
        // `layoutFor`, não `relayout`: a vista SAÍDA pode passar a mostrar
        // um módulo novo, e só o `layoutFor` reajusta o tamanho do
        // componente — sem ele o Viewport fica com a faixa de rolagem
        // antiga e o último módulo não alcança.
        layoutFor(viewportW_, viewportH_);
        repaint();
    }

    // Liga, e se o motor recusar por ciclo, tenta de novo como feedback —
    // mesma política do painel X11 (`tryPatch`): ciclo vira conexão de
    // realimentação automaticamente, em vez de recusar o gesto.
    // devolve true se o clique foi consumido pelo inspector
    bool handleInspectorClick(const juce::MouseEvent& e) {
        const auto p = e.getPosition();
        const InspHit* hit = nullptr;
        for (const auto& h : inspHits_)
            if (h.bounds.contains(p)) { hit = &h; break; }

        if (hit == nullptr) {
            const juce::Rectangle<int> box(insp_.bx, insp_.by, insp_.bw, insp_.bh);
            if (box.contains(p)) return true;   // dentro da caixa, sem alvo
            insp_.open = false;                 // fora: fecha
            return false;                       // e o clique segue seu curso
        }

        if (hit->act == InspAct::Companion) {   // volta a escolher o companion
            picking_ = true;
            return true;
        }
        if (hit->act == InspAct::Remove) {
            // tirar o cabo pela caixa (antes só pelo clique direito no
            // jack). Desfazível como o clique direito.
            rack_.pushUndo();
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                if (const int li = liveIndexOfInspected(); li >= 0) {
                    const auto before = rack_.graph.nodesFeeding(rack_.sink);
                    rack_.graph.disconnect(insp_.tnode, insp_.tport);
                    rack_.reprepare();
                    keepVisibleAfterCut(before);
                }
            }
            insp_.open = false;
            hoverCable_ = -1;
            // FORA do lock: `layoutFor` → `relayout` trava o `gmx` por
            // conta própria (a vista SAÍDA pode mudar sem o cabo)
            layoutFor(viewportW_, viewportH_);
            return true;
        }

        rack_.pushUndo();   // relação, condutância, ganho e ruptura são desfazíveis
        std::lock_guard<std::mutex> lk(rack_.gmx);
        const int li = liveIndexOfInspected();
        if (li < 0) { insp_.open = false; return true; }
        Cable& c = rack_.graph.cable(static_cast<std::size_t>(li));

        switch (hit->act) {
        case InspAct::RelNone:
            c.setRelation(Relation{}, 0, 0, 0.0f);
            break;
        case InspAct::RelRing:
        case InspAct::RelFold:
        case InspAct::RelDiff: {
            const Relation r = hit->act == InspAct::RelRing ? Relation::RingMod
                : (hit->act == InspAct::RelFold ? Relation::Fold
                                                : Relation::Difference);
            if (!c.hasRelation()) {
                // relação nova: começa AUTO-relacionada (companion = a
                // própria origem) e abre o modo de escolha pra trocar
                c.setRelation(r, c.source().node, c.source().port, 0.5f);
                picking_ = true;
            } else {
                // só troca o tipo; mantém companion e amount
                c.setRelation(r, c.companion().node, c.companion().port,
                              c.relationAmount());
            }
            break;
        }
        case InspAct::Amount:
        case InspAct::Conductance:
        case InspAct::Gain: {
            cslide_ = {true, hit->act == InspAct::Amount ? 0
                             : (hit->act == InspAct::Conductance ? 1 : 2),
                       hit->bounds.getX(), hit->bounds.getWidth()};
            applyCableSlider(c, p.x);
            break;
        }
        case InspAct::Rupture:
            if (c.state() == CableState::Ruptured) c.reconnect();
            else                                   c.rupture();
            break;
        case InspAct::Companion:   // tratados antes do lock
        case InspAct::Remove:
            break;
        }
        return true;
    }

    void applyCableSlider(Cable& c, int mouseX) {
        const float v = juce::jlimit(0.0f, 1.0f,
            static_cast<float>(mouseX - cslide_.trackX)
                / static_cast<float>(std::max(1, cslide_.trackW)));
        if (cslide_.which == 0)
            c.setRelation(c.relation(), c.companion().node, c.companion().port, v);
        else if (cslide_.which == 1)
            c.setConductance(v);
        else
            c.setGain(v * 2.0f);   // GAIN: 0..2, neutro (1,0) no meio
    }

    // Liga src→dst ao vivo; em ciclo, tenta de novo como feedback; deixa o
    // grafo consistente sempre. Deve rodar sob `gmx`.
    //
    // Cada caminho termina em `reprepare()`: é o `prepare` que recalcula a
    // ordem de processamento. Sem ele o cabo é registrado e não passa a
    // valer — o sintoma é exatamente "não consigo cabear".
    void tryPatch(std::size_t s, int sp, std::size_t d, int dp) {
        const auto sP = static_cast<std::size_t>(sp);
        const auto dP = static_cast<std::size_t>(dp);
        rack_.graph.disconnect(d, dP);
        try {
            rack_.graph.connect(s, sP, d, dP);
            rack_.reprepare();
            // recabear DURANTE a tomada também é gesto de performance e
            // entra no score (o painel X11 só guardava a topologia do
            // instante zero — mesma adição lá)
            if (rack_.recording.load(std::memory_order_relaxed))
                rack_.score.connection(rack_.recElapsed(), s, sP, d, dP);
        } catch (const std::logic_error&) {          // ciclo
            rack_.graph.disconnect(d, dP);
            try {
                rack_.graph.connect(s, sP, d, dP, /*feedback=*/true);
                rack_.reprepare();
            } catch (...) {
                rack_.graph.disconnect(d, dP);
                rack_.reprepare();
            }
        } catch (...) {
            rack_.graph.disconnect(d, dP);
            rack_.reprepare();
        }
    }

private:
    // O `Panel` fica CACHEADO aqui. `Signal::panel()` devolve por valor e
    // CONSTRÓI a lista de widgets a cada chamada — chamá-lo por módulo a
    // cada quadro (60 módulos × 30 fps) era boa parte da lentidão que o
    // autor sentiu. O painel de um módulo é estático; só muda quando o
    // patch é refeito, e é aí que o `relayout()` o reconstrói.
    struct ModBox { std::size_t id; int hp; juce::Rectangle<int> bounds;
                    Panel panel;
                    // Camada fixa do módulo, rasterizada uma vez (ver
                    // `paintChrome`). Nasce vazia a cada `relayout()`,
                    // que é exatamente quando a geometria muda.
                    juce::Image chrome; };
    enum class Pass { Static, Dynamic };
    struct Drag { bool active = false; std::size_t node = 0; std::string bind;
        float startVal = 0, lo = 0, hi = 1; int startY = 0;
        // o movimento somado aos poucos: ligar ou soltar o Shift (ajuste
        // fino) no meio do gesto não faz o valor saltar (29/11/2026)
        int lastY = startY; float curso = 0.0f; };
    bool arrastou_ = false, arrastouAntes_ = false;   // dois puxões não são um duplo clique
    struct JackScreen { std::size_t node; int port; bool isOut;
        PortKind kind; int x, y; };
    // `moved`: o módulo só se desloca depois de `kDragSlopPx` de arrasto
    // (ver `mouseDown`) — antes disso o gesto ainda é um clique.
    struct ModDrag { bool active = false; std::size_t id = 0; bool moved = false; };
    static constexpr int kDragSlopPx = 6;
    int pendingRemove_ = -1;   // o [x] apertado, à espera de soltar
    struct CableHit { std::size_t cable; int x0, y0, x1, y1; };
    enum class InspAct { RelNone, RelRing, RelFold, RelDiff,
                         Amount, Conductance, Gain, Companion, Rupture, Remove };
    struct InspHit { juce::Rectangle<int> bounds; InspAct act; };
    // O inspector guarda a PONTA DE DESTINO do cabo, não o índice dele.
    // Cada porta de entrada aceita um cabo só, então (nó, porta) identifica
    // o cabo de forma estável. Guardar o índice era um bug silencioso e
    // destrutivo: qualquer conexão ou desconexão feita com a caixa aberta
    // desloca os índices, e o clique seguinte editaria a relação — ou
    // romperia — um cabo DIFERENTE do que está na tela.
    struct Inspector { bool open = false;
                       std::size_t tnode = 0, tport = 0;
                       int ax = 0, ay = 0;              // âncora (clique)
                       int bx = 0, by = 0, bw = 0, bh = 0; };
    // A barra AMT/COND é HORIZONTAL: o valor segue a posição X do mouse na
    // trilha desde o primeiro clique — não um delta vertical como o knob
    // genérico de módulo. `relationAmount()`/`conductance()` não são
    // `ParameterDescriptor`, não passam por `setParameterBase`, daí o
    // estado à parte.
    struct CableSlider { bool active = false; int which = 0;
                         int trackX = 0, trackW = 1; };

    // Calculado UMA vez, ao começar o arrasto: a topologia não muda no
    // meio do gesto. Diz quais nós alcançam a saída — é a diferença entre
    // "dá pra ligar aqui" e "aqui você vai OUVIR".
    std::vector<char> dragFeeds_;
    bool dragSourceSilent_ = false;

    struct CableDrag { bool active = false; std::size_t node = 0; int port = 0;
        bool fromOutput = true; PortKind kind = PortKind::Audio;
        int ax = 0, ay = 0; };

    // saco de cabos — os mesmos tons do painel X11 (quentes = áudio,
    // frios = controle), escolhidos por hash determinístico do cabo
    static inline const juce::Colour kCableAudio[4] = {
        juce::Colour(0xffd97b4a), juce::Colour(0xffc96f6f),
        juce::Colour(0xffd9a24a), juce::Colour(0xffb5734f)};
    static inline const juce::Colour kCableCtrl[4] = {
        juce::Colour(0xff5cb0d4), juce::Colour(0xff6f96c9),
        juce::Colour(0xff4aa9b5), juce::Colour(0xff7f8fd9)};

    static const ParameterDescriptor* paramDesc(const Signal& n,
                                                const std::string& b) {
        for (const auto& p : n.parameters())
            if (p.descriptor.id == b) return &p.descriptor;
        return nullptr;
    }

    juce::Rectangle<int> widgetBounds(const ModBox& m, const Widget& w) const {
        const ui::RectMM r = ui::footprintMM(w);
        return {m.bounds.getX() + mmpx(r.x), m.bounds.getY() + mmpx(r.y),
                mmpx(r.w), mmpx(r.h)};
    }
    // o [x] de remover, no canto de cima à direita
    static juce::Rectangle<int> removeBox(const ModBox& m) {
        return {m.bounds.getRight() - 15, m.bounds.getY() + 2, 13, 13};
    }
    // a faixa do nome (o topo do módulo, acima dos controles): a única
    // pega para mover o módulo (11/11/2026)
    juce::Rectangle<int> titleStrip(const ModBox& m) const {
        return m.bounds.withHeight(mmpx(6.0f)).withTrimmedRight(17);
    }
    // o knob ou slider sob o ponto, ou o mais próximo a até `tolMM` mm
    const Widget* nearestControl(const ModBox& m, const juce::Point<int> p,
                                 const float tolMM) {
        const Widget* best = nullptr;
        int bestD = mmpx(tolMM) + 1;
        const bool matrix = rack_.graph.node(m.id).type() == "MATRIX";
        for (const auto& w : m.panel.widgets) {
            if (w.kind != Widget::Kind::Knob && w.kind != Widget::Kind::Slider) continue;
            if (matrix && ui::isMatrixCellBind(w.bind)) continue;
            const auto r = widgetBounds(m, w);
            const int dx = std::max({r.getX() - p.x, 0, p.x - r.getRight()});
            const int dy = std::max({r.getY() - p.y, 0, p.y - r.getBottom()});
            const int d = std::max(dx, dy);
            if (d < bestD) { bestD = d; best = &w; }
        }
        return best;
    }

    // a caixa do valor, embaixo do controle que o músico está girando
    // (`ui/ValueTip.hpp`, 29/11/2026); por cima se não couber embaixo
    void paintValueTip(juce::Graphics& g) {
        if (!drag_.active) return;
        for (const auto& m : mods_) {
            if (m.id != drag_.node) continue;
            for (const auto& w : m.panel.widgets) {
                if (w.bind != drag_.bind
                    || (w.kind != Widget::Kind::Knob && w.kind != Widget::Kind::Slider)) continue;
                const ParameterDescriptor* d = paramDesc(rack_.graph.node(m.id), w.bind);
                if (!d) return;
                const juce::String t = u8(ui::valueTip(rack_.graph.parameterUserValue(m.id, w.bind),
                                                       d->minimum, d->maximum, d->unit,
                                                       lang_ != rasgo::panel::Lang::en));
                const juce::Font f(juce::FontOptions(11.0f));
                const int lw = static_cast<int>(std::ceil(juce::GlyphArrangement::getStringWidth(f, t)))
                             + 2 * ui::kTipPad;
                const bool knob = w.kind == Widget::Kind::Knob;
                const int diam = mmpx(knob ? ui::knobDiameterMM(w) : 6.0f);
                const int alto = knob ? diam : mmpx(33.5f);   // slider: abaixo do nome dele
                const int x0 = m.bounds.getX() + mmpx(w.x), y0 = m.bounds.getY() + mmpx(w.y);
                juce::Rectangle<int> vista = getLocalBounds();
                if (auto* vp = findParentComponentOfClass<juce::Viewport>()) vista = vp->getViewArea();
                const int x = juce::jlimit(vista.getX() + 2, std::max(vista.getX() + 2, vista.getRight() - lw - 2),
                                           x0 + diam / 2 - lw / 2);
                int y = y0 + alto + ui::kTipGap;
                if (y + ui::kTipHeight > vista.getBottom() - 2) y = y0 - ui::kTipGap - ui::kTipHeight;
                const juce::Rectangle<int> r(x, y, lw, ui::kTipHeight);
                g.setColour(T.recessed);
                g.fillRect(r);
                g.setColour(familyColour(familyOfType(rack_.graph.node(m.id).type())));
                g.drawRect(r, 1);
                g.setColour(T.textPrimary);
                g.setFont(f);
                g.drawText(t, r, juce::Justification::centred, false);
                return;
            }
        }
    }

    // DUPLO CLIQUE num knob ou slider: o valor padrão do módulo (29/11/2026,
    // aprovado). Entra no DESFAZ, porque apaga um ajuste de uma vez. As
    // chaves ficam de fora: nelas cada clique já liga e desliga.
    void mouseDoubleClick(const juce::MouseEvent& e) override {
        if (!e.mods.isLeftButtonDown() || arrastou_ || arrastouAntes_) return;
        if (jackAt(e.getPosition()) >= 0) return;
        for (const auto& m : mods_) {
            if (!m.bounds.contains(e.getPosition())) continue;
            const Widget* w = nearestControl(m, e.getPosition(), 0.0f);
            if (!w) return;
            const ParameterDescriptor* d = paramDesc(rack_.graph.node(m.id), w->bind);
            if (!d) return;
            const float from = rack_.graph.parameterUserValue(m.id, w->bind), to = d->defaultValue;
            if (from == to) return;
            const std::size_t id = m.id;
            const std::string bind = w->bind;
            rack_.pushUndo();
            rack_.graph.setParameterBase(id, bind, to);
            if (onParamGesture) onParamGesture(id, bind, from, to);
            repaint();
            return;
        }
    }

    // RODA DO MOUSE sobre um knob ou slider (11/11/2026, aprovado): ~2 % da
    // faixa por clique da roda (Shift: ~0,5 %); faixas exponenciais
    // (frequência) andam em escala exponencial, como no arrasto; seletores
    // (faixa inteira de 2 a 16 valores) andam um passo. Fora de um
    // controle, a roda faz o que fazia (rola o rack).
    void mouseWheelMove(const juce::MouseEvent& e,
                        const juce::MouseWheelDetails& wd) override {
        if (wd.deltaY == 0.0f || !wheelOnControl(e, wd))
            juce::Component::mouseWheelMove(e, wd);
    }
    bool wheelOnControl(const juce::MouseEvent& e, const juce::MouseWheelDetails& wd) {
        for (const auto& m : mods_) {
            if (!m.bounds.contains(e.getPosition())) continue;
            const Widget* w = nearestControl(m, e.getPosition(), 2.0f);
            if (!w) return false;
            Signal& node = rack_.graph.node(m.id);
            const ParameterDescriptor* d = paramDesc(node, w->bind);
            if (!d) return false;
            const float lo = d->minimum, hi = d->maximum;
            const float dir = wd.deltaY > 0.0f ? 1.0f : -1.0f;
            const float from = rack_.graph.parameterUserValue(m.id, w->bind);
            const bool discrete = hi - lo >= 2.0f && hi - lo <= 16.0f
                && std::floor(lo) == lo && std::floor(hi) == hi;
            const float step = e.mods.isShiftDown() ? 0.005f : 0.02f;
            float v;
            if (discrete) {
                v = std::round(from) + dir;
            } else if (lo > 0.0f && hi / lo > 30.0f) {
                const float k = std::log(hi / lo);
                const float tt = juce::jlimit(0.0f, 1.0f,
                    std::log(std::max(from, lo) / lo) / k + dir * step);
                v = lo * std::exp(k * tt);
            } else {
                v = from + dir * step * (hi - lo);
            }
            v = juce::jlimit(lo, hi, v);
            if (v != from) {
                rack_.graph.setParameterBase(m.id, w->bind, v);   // sem `gmx`: ver o arrasto
                if (onParamGesture) onParamGesture(m.id, w->bind, from, v);
                repaint();
            }
            return true;
        }
        return false;
    }

    // quebra o rack em linhas, como o `relayout()` do painel X11.
    //
    // A escala vem da altura do VIEWPORT, não da altura deste componente:
    // a altura do componente É o conteúdo, e o conteúdo depende da escala
    // — tirar a escala dela mesma fecharia um laço (foi o bug que deixou
    // o rack sem rolagem: a altura do conteúdo era calculada tarde demais
    // pro `Viewport` saber que havia o que rolar).
    // Onde o módulo arrastado cai na ordem de `shown`: conta quantos
    // módulos ficam ANTES do cursor (linha acima, ou mesma linha e centro
    // à esquerda). Transliterado do `moduleReorderTo` do painel X11.
    // Onde o módulo arrastado cai na ordem de `shown`.
    //
    // O índice é calculado entre os módulos VISÍVEIS e depois TRADUZIDO
    // pra a lista completa. É isso que faz o gesto funcionar também na
    // vista SAÍDA: o painel X11 desistia dela ("a ordem visível é parcial
    // e a conta não fecha") e simplesmente ignorava o arrasto — o que
    // deixava o músico sem conseguir posicionar um módulo que ele acabou
    // de adicionar ali. A conta fecha ancorando no vizinho visível: o
    // módulo entra imediatamente antes (ou depois) de um módulo que se
    // está vendo, e os invisíveis ficam onde estão, com a ordem relativa
    // intacta.
    void reorderTo(std::size_t id, juce::Point<int> p) {
        // no máximo ~25 reordenações por segundo: `mouseDrag` dispara por
        // evento do mouse, e cada reordenação refaz o layout inteiro
        const auto now = std::chrono::steady_clock::now();
        if (now - lastReorder_ < std::chrono::milliseconds(40)) return;
        lastReorder_ = now;

        const int rowH = modH_ + kPadPx;
        const int cursorRow = std::max(0, (p.y - kPadPx) / std::max(1, rowH));
        int dropIdx = 0;
        for (const auto& m : mods_) {
            if (m.id == id) continue;
            const int mrow = (m.bounds.getY() - kPadPx) / std::max(1, rowH);
            const int mcx = m.bounds.getCentreX();
            if (mrow < cursorRow || (mrow == cursorRow && mcx < p.x)) ++dropIdx;
        }
        // ordem dos VISÍVEIS (sem o arrastado), pra ancorar a tradução
        std::vector<std::size_t> vis;
        vis.reserve(mods_.size());
        for (const auto& m : mods_) if (m.id != id) vis.push_back(m.id);

        std::vector<std::size_t> next;
        next.reserve(rack_.shown.size());
        for (const auto sid : rack_.shown) if (sid != id) next.push_back(sid);

        const auto posOf = [&](std::size_t what) {
            return std::find(next.begin(), next.end(), what) - next.begin();
        };
        std::ptrdiff_t at;
        if (vis.empty())            at = static_cast<std::ptrdiff_t>(next.size());
        else if (dropIdx <= 0)      at = posOf(vis.front());
        else if (dropIdx >= static_cast<int>(vis.size()))
                                    at = posOf(vis.back()) + 1;
        else                        at = posOf(vis[static_cast<std::size_t>(dropIdx)]);
        at = std::max<std::ptrdiff_t>(0, std::min<std::ptrdiff_t>(at,
                 static_cast<std::ptrdiff_t>(next.size())));
        next.insert(next.begin() + at, id);
        if (next != rack_.shown) {
            rack_.shown = next;
            relayout();
        }
    }

    void relayout() {
        const int availH = std::max(120, viewportH_);
        // A escala tem que caber `kTargetRows` fileiras COM o padding —
        // e era isso que faltava. O cálculo antigo dividia a altura pelas
        // fileiras e só descontava um `kPadPx`, ignorando o respiro do
        // topo e o arredondamento de `mmpx`. O conteúdo saía de 1 a 3 px
        // MAIS ALTO que a viewport: o bastante pra barra de rolagem
        // aparecer mostrando exatamente as três fileiras que deviam
        // caber — um pixel de conta errada virando um elemento de
        // interface.
        //
        // `- kTopPadPx` desconta o respiro do topo; `- 0.5f` garante que o
        // arredondamento de `mmpx` caia pra baixo e não devolva o pixel.
        const float rowBudget =
            static_cast<float>(availH - kTopPadPx) / kTargetRows;
        scale_ = juce::jlimit(kSMin, kSMax,
            (rowBudget - kPadPx - 0.5f) / ui::kMM3U) * zoom_;
        modH_ = mmpx(ui::kMM3U);
        mods_.clear();

        // vista SAÍDA: só os módulos que chegam ao sink (o mesmo
        // `nodesFeeding` do painel X11 — é só uma VISTA, não remove nada
        // do patch)
        std::vector<char> feeds;
        if (outputOnly_) {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            feeds = rack_.graph.nodesFeeding(rack_.sink);
            // Um módulo recém-adicionado ainda NÃO chega à saída — ele
            // acabou de nascer sem cabo nenhum. Filtrado pela regra
            // normal, ele simplesmente não aparecia: o músico pedia um
            // módulo e nada acontecia na tela, sendo obrigado a trocar
            // pra vista TODOS pra encontrá-lo. O filtro estava CERTO e
            // ainda assim escondia justamente a coisa que a pessoa acabou
            // de pedir pra existir.
            //
            // Exceção: quem entrou agora fica à vista até chegar à saída.
            // Ela se limpa sozinha — no instante em que o módulo é cabeado
            // até o som, a regra normal passa a mostrá-lo e a exceção sai.
            for (auto it = pending_.begin(); it != pending_.end();) {
                if (*it < feeds.size() && feeds[*it]) it = pending_.erase(it);
                else ++it;
            }
        } else {
            pending_.clear();   // na vista TODOS a exceção não tem sentido
        }

        // Topo SEM o padding cheio: a faixa de crédito já é um componente
        // próprio acima do rack, então somar `kPadPx` aqui empilhava dois
        // espaços e afastava a primeira fileira. No painel X11 o crédito é
        // desenhado DENTRO da faixa de respiro da case (em `kCaseTop+11`,
        // com os módulos começando em `kCasePad`), não acima dela — por
        // isso lá o vão é menor. `kPadPx` segue valendo pras laterais e
        // pro intervalo entre fileiras.
        int x = kPadPx, y = kTopPadPx;
        for (const auto id : rack_.shown) {
            if (outputOnly_ && (id >= feeds.size() || !feeds[id])
                && pending_.count(id) == 0) continue;
            const Panel& p = rack_.panelOf(id);
            const int w = mmpx(ui::panelWidthMM(p.hp));
            if (x + w > viewportW_ - kPadPx && x > kPadPx) {
                x = kPadPx;
                y += modH_ + kPadPx;
            }
            // `{}` explícito pra `chrome`: ela nasce vazia de propósito
            // (é rasterizada no 1º `paintModule`), e deixar implícito
            // fazia o compilador avisar com razão
            // instâncias (11/11/2026): com mais de uma cópia do mesmo tipo,
            // o título da CÓPIA do painel ganha o número ("OSC 2") — o
            // módulo em si não muda (ver `panel/Instances.hpp`)
            Panel shownPanel = p;
            const int inst = rasgo::panel::instanceNumber(rack_.graph, rack_.shown, id);
            if (inst > 0 && !shownPanel.widgets.empty()
                && shownPanel.widgets.front().kind == Widget::Kind::Label)
                shownPanel.widgets.front().label += " " + std::to_string(inst);
            mods_.push_back({id, p.hp, {x, y, w, modH_}, shownPanel, {}});
            x += w + mmpx(kGapMM);
        }
        contentH_ = y + modH_ + kPadPx;
        rebuildJacks();
    }

    // `bind` de jack ("out:<porta>" / "in:<porta>") → índice de porta e
    // tipo de sinal, a mesma resolução que o painel X11 faz. Fica num só
    // lugar porque dois consumidores precisam CONCORDAR: `rebuildJacks`
    // (onde o jack está) e `paintWidget` (se ele acende como destino
    // válido). Concordar por cópia é como se desalinha.
    static bool resolveJack(const Signal& node, const std::string& bind,
                            bool& isOut, int& port, PortKind& kind) {
        isOut = bind.rfind("out:", 0) == 0;
        if (!isOut && bind.rfind("in:", 0) != 0) return false;
        const std::string name = bind.substr(isOut ? 4 : 3);
        const std::size_t n = isOut ? node.outputCount() : node.inputCount();
        for (std::size_t i = 0; i < n; ++i) {
            const auto& d = isOut ? node.outputDescriptor(i)
                                  : node.inputDescriptor(i);
            if (d.name == name) {
                port = static_cast<int>(i);
                kind = d.kind;
                return true;
            }
        }
        return false;
    }

    // posições de tela de todo jack visível
    void rebuildJacks() {
        jacks_.clear();
        for (const auto& m : mods_) {
            Signal& node = rack_.graph.node(m.id);
            for (const auto& w : m.panel.widgets) {
                if (w.kind != Widget::Kind::Jack) continue;
                bool isOut = false;
                int pidx = -1;
                PortKind kind = PortKind::Audio;
                if (!resolveJack(node, w.bind, isOut, pidx, kind)) continue;
                jacks_.push_back({m.id, pidx, isOut, kind,
                                  m.bounds.getX() + mmpx(w.x),
                                  m.bounds.getY() + mmpx(w.y)});
            }
        }
    }

    int jackAt(juce::Point<int> p) const {
        const int r = mmpx(3.2f) + 2;
        for (std::size_t i = 0; i < jacks_.size(); ++i) {
            const int dx = p.x - jacks_[i].x, dy = p.y - jacks_[i].y;
            if (dx * dx + dy * dy <= r * r) return static_cast<int>(i);
        }
        return -1;
    }
    const JackScreen* findJack(std::size_t n, int port, bool out) const {
        for (const auto& j : jacks_)
            if (j.node == n && j.port == port && j.isOut == out) return &j;
        return nullptr;
    }

public:
    // O dono passa o tamanho VISÍVEL (do viewport); daí sai a escala, e a
    // altura própria deste componente passa a ser a do conteúdo — que é o
    // que faz o `Viewport` saber que há o que rolar.
    void layoutFor(int viewportW, int viewportH) {
        viewportW_ = std::max(200, viewportW);
        viewportH_ = std::max(120, viewportH);
        relayout();
        setSize(viewportW_, std::max(viewportH_, contentH_));
        repaint();
    }
    int contentHeight() const { return contentH_; }
    void setOutputOnly(bool v) { outputOnly_ = v; layoutFor(viewportW_, viewportH_); }

    // `RASGO_EXPORTAR_VALOR=TIPO.controle`: a exportação da tela mostra a
    // caixa do valor desse controle, para conferir sem mouse
    void fingirPega(const juce::String& alvo) {
        const juce::String tipo = alvo.upToFirstOccurrenceOf(".", false, false);
        const std::string bind = alvo.fromFirstOccurrenceOf(".", false, false).toStdString();
        for (const auto& m : mods_)
            if (u8(rack_.graph.node(m.id).type()) == tipo)
                if (const auto* d = paramDesc(rack_.graph.node(m.id), bind)) {
                    drag_ = {true, m.id, bind, 0.0f, d->minimum, d->maximum, 0};
                    return;
                }
    }

    // Exporta o painel de cada módulo como PNG (`TIPO.png`), desenhado
    // direto na imagem em `scale`× — sem passar pelo cache de chrome de
    // 1×, para sair nítido — e sem cabos por cima. Para as imagens do guia
    // de módulos do site (pedido do autor, 3 out. 2026); chamado por
    // `RASGO_EXPORTAR_PAINEIS=pasta`. Devolve quantos salvou.
    int exportPanels(const juce::File& dir, const float scale,
                     const juce::StringArray& only = {}) {
        const bool eraSaida = outputOnly_;
        outputOnly_ = false;
        layoutFor(viewportW_, viewportH_);
        dir.createDirectory();
        int n = 0;
        for (auto& m : mods_) {
            Signal& node = rack_.graph.node(m.id);
            if (!only.isEmpty() && !only.contains(u8(node.type()))) continue;
            juce::Image img(juce::Image::ARGB,
                            juce::roundToInt(static_cast<float>(m.bounds.getWidth()) * scale),
                            juce::roundToInt(static_cast<float>(m.bounds.getHeight()) * scale),
                            true);
            {
                juce::Graphics g(img);
                g.addTransform(juce::AffineTransform::scale(scale));
                g.setOrigin(-m.bounds.getX(), -m.bounds.getY());
                paintChrome(g, m, node);
                g.setColour(T.line);
                g.drawRect(m.bounds, 1);
                const juce::Graphics::ScopedSaveState clip(g);
                g.reduceClipRegion(m.bounds.reduced(1));
                const bool matrix = node.type() == "MATRIX";
                for (const auto& w : m.panel.widgets) {
                    if (matrix && w.kind == Widget::Kind::Knob
                        && ui::isMatrixCellBind(w.bind)) continue;
                    paintWidget(g, m, node, w, Pass::Dynamic);
                }
                if (matrix) paintMatrix(g, m, node);
            }
            juce::FileOutputStream os(dir.getChildFile(u8(node.type()) + ".png"));
            if (os.openedOk()) {
                os.setPosition(0);
                os.truncate();
                juce::PNGImageFormat png;
                if (png.writeImageToStream(img, os)) ++n;
            }
        }
        outputOnly_ = eraSaida;
        layoutFor(viewportW_, viewportH_);
        return n;
    }
    bool outputOnly() const { return outputOnly_; }
    std::size_t visibleModuleCount() const { return mods_.size(); }

    // Um módulo que acabou de entrar: fica visível mesmo na vista SAÍDA
    // até ser cabeado até o som. Ver `relayout`.
    void markPending(std::size_t id) { pending_.insert(id); }

    // Desplugar na vista SAÍDA: quem chegava ao som antes do corte e deixou
    // de chegar fica à vista POR EXCEÇÃO (borda tracejada), como o módulo
    // recém-adicionado. Sem isto o módulo — e tudo o que o alimentava —
    // sumia da tela no instante do corte: continuava no patch, mas para
    // quem toca era igual a ter sido apagado (relato do autor, 2 out.
    // 2026: "o módulo está sendo removido"). Chamar sob `gmx`, com o
    // `nodesFeeding` tirado ANTES do corte.
    void keepVisibleAfterCut(const std::vector<char>& before) {
        if (!outputOnly_) return;
        const auto after = rack_.graph.nodesFeeding(rack_.sink);
        for (std::size_t i = 0; i < before.size(); ++i)
            if (before[i] && !(i < after.size() && after[i]))
                pending_.insert(i);
    }

    // O rack desenha o inspector de cabo, que tem PROSA (romper /
    // reconectar) — então ele precisa saber o idioma. Não sabia: o
    // inspector inteiro estava fora do sistema de tradução, e os dois
    // botões saíam sempre em português.
    void setLanguage(rasgo::panel::Lang l) { lang_ = l; repaint(); }

    // [Esc] — desiste do gesto em curso: solta o cabo que está sendo
    // puxado, fecha o inspector, cancela a escolha de companion. Devolve
    // true se havia algo pra cancelar. Sem isto, começar a puxar um cabo
    // e mudar de ideia obrigava a soltar em algum lugar inofensivo e
    // torcer — desistir é um gesto legítimo e precisa de tecla.
    bool cancelInteraction() {
        const bool had = cdrag_.active || picking_ || insp_.open || mdrag_.active;
        cdrag_.active = false;
        picking_ = false;
        insp_.open = false;
        mdrag_.active = false;
        pendingInspect_ = -1;
        if (had) repaint();
        return had;
    }

    // Ligações com o resto da janela: a paleta é componente irmão, então
    // quem sabe se o ponteiro está sobre ela (pra soltar = remover) é o
    // MainComponent. `spawn*` desenha o fantasma do módulo que vem da
    // paleta enquanto ele ainda não foi solto.
    std::function<bool(juce::Point<int>)> overPalette;   // pos. de TELA
    std::function<void(std::size_t, bool)> onRemoveModule;   // (id, empilhar o DESFAZ?)
    // clicar no rack devolve o teclado aos atalhos (a caixa de seed é um
    // TextEditor e retém o foco enquanto ninguém o tira dela)
    std::function<void()> onFocusWanted;
    std::function<void(const std::string&)> onNotice;
    // gesto de parâmetro concluído (pra o SYSTEM SCORE da gravação)
    std::function<void(std::size_t, const std::string&, float, float)>
        onParamGesture;
    // clique no visor do QUANTIZER: abrir o banco de escalas
    std::function<void(std::size_t)> onOpenScaleBank;

    // Tipo sob o mouse na paleta: o módulo correspondente no rack ganha
    // borda de acento. É a ponte entre a lista e a case — sem ela, achar
    // no rack o módulo que você está lendo na paleta é caça ao tesouro.
    void setPaletteHover(const std::string& t) {
        if (t == palHover_) return;
        palHover_ = t;
        repaint();
    }
    // saída silenciada (STANDBY): os cabos ficam esmaecidos
    void setSilenced(bool v) { if (v != silenced_) { silenced_ = v; repaint(); } }

    void setSpawnGhost(const std::string& type, juce::Point<int> at) {
        spawnType_ = type; spawnAt_ = at; repaint();
    }
    void clearSpawnGhost() { spawnType_.clear(); repaint(); }

    // LEARN sobre o rack: widget sob o mouse → o que AQUELE controle faz;
    // corpo do módulo → o que o MÓDULO é. `key` identifica o objeto pra o
    // dwell saber que o mouse continua no mesmo lugar.
    struct LearnHit { const rasgo::panel::LearnEntry* entry = nullptr;
                      juce::String title; std::string key;
                      std::optional<std::string> value = std::nullopt; };
    LearnHit learnWidget(const ModBox& m, const Widget& w) const {
        const auto& node = rack_.graph.node(m.id);
        const auto type = node.type();
        const auto* entry = rasgo::panel::lookupLearn(type, w.bind, lang_);
        if (!entry) return {};
        LearnHit hit{entry, u8(type) + u8("  \xc2\xb7  ") + u8(w.label),
                     std::to_string(m.id) + "|" + w.bind};
        // Só a thread da UI formata strings. Se o áudio está com o grafo,
        // não esperar nem ler um float simultaneamente à modulação.
        const ParameterDescriptor* descriptor = nullptr;
        float base = 0, dsp = 0;
        {
            std::unique_lock<std::mutex> lock(rack_.gmx, std::try_to_lock);
            if (lock.owns_lock()) {
                descriptor = paramDesc(node, w.bind);
                if (descriptor) {
                    base = rack_.graph.parameterUserValue(m.id, w.bind);
                    dsp = node.parameterValue(w.bind);
                }
            }
        }
        // Descritores não mudam no áudio; a UI é a única dona da vida dos
        // nós. Formatação/alocação fica FORA do lock e do callback.
        if (descriptor)
            hit.value = "BASE " + rasgo::panel::formatLearnValue(base, descriptor->unit)
                + "\nDSP " + rasgo::panel::formatLearnValue(dsp, descriptor->unit);
        return hit;
    }
    LearnHit learnAt(juce::Point<int> p) const {
        // O gesto continua sendo daquele controle, mesmo que o arrasto
        // leve o ponteiro para fora da sua pegada ou da viewport.
        if (drag_.active)
            for (const auto& m : mods_)
                if (m.id == drag_.node)
                    for (const auto& w : m.panel.widgets)
                        if (w.bind == drag_.bind) return learnWidget(m, w);
        // PRIORIDADE, e ela é a MESMA do clique do mouse — não por
        // simetria estética, mas porque foi corrigida aqui depois de eu
        // quebrá-la:
        //
        //   1. widget (knob, slider, toggle, jack) — alvo pequeno e
        //      intencional, ganha sempre;
        //   2. cabo — ganha do CORPO do módulo;
        //   3. corpo/nome do módulo.
        //
        // Em 25 set. 2026 eu pus o cabo em PRIMEIRO lugar, para que a
        // ideia do cabo-objeto deixasse de ficar escondida. Quebrou o
        // LEARN de vários controles de uma vez: os cabos são desenhados
        // POR CIMA dos módulos e a tolerância de acerto é folgada (5 mm +
        // 3 px), então todo knob com um cabo passando perto passou a
        // explicar o cabo em vez de si mesmo. O autor reportou no BODY e
        // disse que "outros itens também".
        //
        // O cabo continua alcançável: sobra todo o comprimento dele que
        // não cruza um widget, que é a maior parte.

        // 1. widget
        for (const auto& m : mods_) {
            if (!m.bounds.contains(p)) continue;
            for (const auto& w : m.panel.widgets) {
                if (w.bind.empty()) continue;
                if (!widgetBounds(m, w).contains(p)) continue;
                // com o IDIOMA, pelo mesmo motivo do verbete de módulo
                // adiante: sem a língua, os 803 verbetes de widget
                // traduzidos ficariam escritos e invisíveis.
                const auto hit = learnWidget(m, w);
                if (hit.entry) return hit;
                break;   // widget sem verbete: cai pro módulo, adiante
            }
        }

        // 2. cabo
        if (const int ci = cableUnder(p); ci >= 0)
            return {&rasgo::panel::learnCable(lang_),
                    u8(rasgo::panel::tr(rasgo::panel::strings::learnCableHead,
                                        lang_)),
                    "cabo|" + std::to_string(ci)};

        // 3. corpo do módulo
        for (const auto& m : mods_) {
            if (!m.bounds.contains(p)) continue;
            const std::string mt = rack_.graph.node(m.id).type();
            // passa o IDIOMA: os verbetes de módulo estão traduzidos
            // desde 27 set. 2026, e chamar sem língua devolveria português
            // a quem escolheu outra
            if (const auto* e = rasgo::panel::lookupLearnModule(mt, lang_))
                return {e, u8(mt), std::to_string(m.id) + "|\x01mod"};
            return {};
        }
        return {};
    }
    // mão do músico num controle ou num cabo — o VARIA não disputa o knob
    // com quem está mexendo nele
    bool interacting() const { return drag_.active || cdrag_.active; }
    bool editingParameter() const { return drag_.active; }
    void nudgeZoom(int dir) {
        zoom_ = juce::jlimit(0.55f, 1.40f, zoom_ + 0.10f * static_cast<float>(dir));
        layoutFor(viewportW_, viewportH_);
    }
    void refresh() { layoutFor(viewportW_, viewportH_); }

    // IDs, cabos e gestos pertencem ao grafo anterior. A janela pode pintar
    // antes do próximo tick do timer; não deixar o inspector apontar para
    // um cabo cuja ponta já não existe no patch carregado.
    void resetForPatch() {
        juce::Desktop::getInstance().beginDragAutoRepeat(0);
        pan_ = {}; mdrag_ = {}; cdrag_ = {}; drag_ = {}; cslide_ = {};
        insp_ = {}; pendingInspect_ = hoverCable_ = -1;
        picking_ = false;
        inspectEnvDone_ = true;
        dragFeeds_.clear(); cableHits_.clear(); inspHits_.clear();
        pending_.clear(); scopeView_.clear(); clipSeen_.clear();
        spawnType_.clear();
    }

    bool openInspectorForAudit(std::size_t index) {
        if (index >= rack_.cableSnap.size()) return false;
        const auto& c = rack_.cableSnap[index];
        insp_ = {true, c.target, c.targetPort, 0, 0, 0, 0, 0, 0};
        return true;
    }
    bool inspectorOpenForAudit() const { return insp_.open; }

private:
    void paintModule(juce::Graphics& g, ModBox& m) {
        Signal& node = rack_.graph.node(m.id);

        // ---- camada FIXA: rasterizada uma vez, depois só copiada ------
        if (!m.chrome.isValid()
            || m.chrome.getWidth() != m.bounds.getWidth()
            || m.chrome.getHeight() != m.bounds.getHeight()) {
            // imagem de SOFTWARE explícita: no Windows o tipo padrão do
            // JUCE é Direct2D (GPU); o caminho testado é o do Linux
            m.chrome = juce::Image(juce::Image::ARGB, std::max(1, m.bounds.getWidth()),
                                   std::max(1, m.bounds.getHeight()), true,
                                   juce::SoftwareImageType());
            juce::Graphics ig(m.chrome);
            // desloca a origem pra o código de desenho seguir usando as
            // MESMAS coordenadas absolutas nas duas passadas
            ig.setOrigin(-m.bounds.getX(), -m.bounds.getY());
            paintChrome(ig, m, node);
        }
        g.drawImageAt(m.chrome, m.bounds.getX(), m.bounds.getY());

        // ---- borda: fora da camada fixa porque muda com hover/arrasto -
        const bool dragging = mdrag_.active && mdrag_.moved && mdrag_.id == m.id;
        const bool palHit = !palHover_.empty() && node.type() == palHover_;
        g.setColour(T.line);
        g.drawRect(m.bounds, 1);
        if (dragging || palHit) {
            // em prata desde que o laranja saiu: anel de 2 px e um halo em
            // volta, senão se perdia nos detalhes prata do painel (autor, 27/11/2026)
            g.setColour(T.accent.withAlpha(0.28f));
            g.drawRect(m.bounds.expanded(7), 6);
            g.setColour(T.accent);
            g.drawRect(m.bounds.expanded(2), 2);
        }

        // Módulo à vista por EXCEÇÃO (entrou agora e ainda não chega à
        // saída): borda tracejada, pra ficar claro que ele está ali porque
        // é novo e não porque está soando. Sem essa marca a vista SAÍDA
        // passaria a mentir — mostraria algo que não chega ao som sem
        // dizer que é diferente.
        if (outputOnly_ && pending_.count(m.id)) {
            g.setColour(T.accent);
            const float dash[] = {4.0f, 3.0f};
            const auto r = m.bounds.toFloat().reduced(0.5f);
            juce::Path p;
            p.addRectangle(r);
            juce::Path dashed;
            juce::PathStrokeType(1.0f).createDashedStroke(dashed, p, dash, 2);
            g.fillPath(dashed);
        }

        const juce::Graphics::ScopedSaveState clip(g);
        g.reduceClipRegion(m.bounds.reduced(1));
        const bool matrix = node.type() == "MATRIX";
        for (const auto& w : m.panel.widgets) {
            if (matrix && w.kind == Widget::Kind::Knob
                && ui::isMatrixCellBind(w.bind)) continue;
            paintWidget(g, m, node, w, Pass::Dynamic);
        }
        if (matrix) paintMatrix(g, m, node);
    }

    // MATRIX (#33): a grade 4×4 como células clicáveis, não 16 knobs
    // minúsculos — o mesmo desenho do painel X11, agora a partir da
    // célula compartilhada em `ui::matrixCellMM`. Barra a partir do
    // CENTRO: pra cima é ganho positivo, pra baixo negativo, que é o que
    // faz a matriz ser lida de relance.
    void paintMatrix(juce::Graphics& g, const ModBox& m, Signal& node) {
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 4; ++k) {
                const ui::RectMM rm = ui::matrixCellMM(j, k);
                const int cx = m.bounds.getX() + mmpx(rm.x);
                const int cy = m.bounds.getY() + mmpx(rm.y);
                const int cw = mmpx(rm.w), chh = mmpx(rm.h);
                const char id[4] = {'g', static_cast<char>('1' + j),
                                    static_cast<char>('1' + k), 0};
                float v = 0.0f;
                try { v = node.parameterValue(id); } catch (...) {}

                g.setColour(T.recessed);
                g.fillRect(cx, cy, cw, chh);
                const int mid = cy + chh / 2;
                const int bar = static_cast<int>(v * (chh / 2 - 2));
                if (bar != 0) {
                    // a cor da família (autor, 26/11/2026: "deveria ser da cor
                    // do degradê"); o negativo, a mesma cor apagada
                    const auto fc = familyColour(familyOfType(node.type()));
                    g.setColour(v >= 0.0f ? fc : fc.withAlpha(0.45f));
                    g.fillRect(cx + 2, bar > 0 ? mid - bar : mid,
                               cw - 4, bar > 0 ? bar : -bar);
                }
                g.setColour(T.line);
                g.drawHorizontalLine(mid, static_cast<float>(cx + 1),
                                     static_cast<float>(cx + cw - 2));
                const bool hot = drag_.active && drag_.node == m.id
                    && drag_.bind.size() == 3 && drag_.bind[1] == id[1]
                    && drag_.bind[2] == id[2];
                g.setColour(hot ? T.accent : T.line);
                g.drawRect(cx, cy, cw, chh, 1);
            }
    }

    // Tudo que NÃO depende de valor nem de interação: fundo, trilhos de
    // parafuso, [x] e a parte fixa de cada widget — inclusive TODOS os
    // rótulos. É esta passada que sai do quadro: no renderizador do JUCE
    // cada `drawText` refaz layout de glifos, e a 30 fps, com centenas de
    // rótulos visíveis, isso dominava o tempo de pintura (era a lentidão
    // que o autor sentia, e o que fazia o cabo arrastado atrasar).
    //
    // O NOME do módulo não é desenhado à parte: cada módulo já o declara
    // no próprio `Panel` como um `Widget::Kind::Label` (ex.: `MIXER` em
    // `src/dsp/Mixer.hpp`). O recorte à área útil garante que rótulo
    // comprido de módulo estreito não invada o vizinho — mesma proteção
    // do `clipTo` do painel X11.
    void paintChrome(juce::Graphics& g, const ModBox& m, Signal& node) {
        g.setColour(T.surface);
        g.fillRect(m.bounds);
        // faixa da família: na camada fixa, então custa zero por quadro
        if (const std::string fam = familyOfType(node.type()); !fam.empty()) {
            // em degradê (visual novo, 24/11/2026): a cor cheia à esquerda,
            // transparente à direita
            const auto c = familyColour(fam);
            g.setGradientFill(juce::ColourGradient(c, static_cast<float>(m.bounds.getX() + 1), 0.0f,
                                                   c.withAlpha(0.0f), static_cast<float>(m.bounds.getRight() - 1), 0.0f, false));
            g.fillRect(m.bounds.getX() + 1, m.bounds.getY() + 1,
                       m.bounds.getWidth() - 2, 3);
        }
        g.setColour(T.line);
        // trilhos de parafuso (a "cara" do painel Eurorack), como no X11
        g.drawHorizontalLine(m.bounds.getY() + 3,
                             static_cast<float>(m.bounds.getX() + 2),
                             static_cast<float>(m.bounds.getRight() - 2));
        g.drawHorizontalLine(m.bounds.getBottom() - 3,
                             static_cast<float>(m.bounds.getX() + 2),
                             static_cast<float>(m.bounds.getRight() - 2));
        {   // [x] de remover, canto superior direito — como no painel X11
            const int xx = m.bounds.getRight() - 12, xy = m.bounds.getY() + 5;
            g.setColour(T.textSecondary);
            g.drawLine(static_cast<float>(xx), static_cast<float>(xy),
                       static_cast<float>(xx + 6), static_cast<float>(xy + 6));
            g.drawLine(static_cast<float>(xx + 6), static_cast<float>(xy),
                       static_cast<float>(xx), static_cast<float>(xy + 6));
        }
        const juce::Graphics::ScopedSaveState clip(g);
        g.reduceClipRegion(m.bounds.reduced(1));
        const bool matrix = node.type() == "MATRIX";
        // a área das saídas (`ui::outputPlates`), na camada FIXA e antes dos
        // controles: na dinâmica ela cobria os furos e os nomes das saídas
        // (defeito de 26/11, corrigido em 28/11/2026)
        g.setColour(juce::Colour(0xff000000u | ui::kOutputPlate));
        for (const auto& r : ui::outputPlates(m.panel))
            g.fillRoundedRectangle(static_cast<float>(m.bounds.getX() + mmpx(r.x)),
                                   static_cast<float>(m.bounds.getY() + mmpx(r.y)),
                                   static_cast<float>(mmpx(r.w)), static_cast<float>(mmpx(r.h)),
                                   static_cast<float>(mmpx(ui::kOutputPlateRadius)));
        for (const auto& w : m.panel.widgets) {
            // as 16 células da matriz não são knobs: ver `paintMatrix`
            if (matrix && w.kind == Widget::Kind::Knob
                && ui::isMatrixCellBind(w.bind)) continue;
            paintWidget(g, m, node, w, Pass::Static);
        }
        paintWordmark(g, m);
        if (matrix) {
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(9.0f));
            g.drawText(u8("IN \xe2\x86\x93   OUT \xe2\x86\x92"),
                       m.bounds.getX() + mmpx(50.0f),
                       m.bounds.getY() + mmpx(16.0f), mmpx(40.0f), mmpx(5.0f),
                       juce::Justification::centredLeft, false);
        }
    }

    // O wordmark RASGO na base de cada módulo (visual novo, 24/11/2026), no
    // tamanho cheio (22 mm) e na mesma altura em todos; no centro, ou encostado
    // à esquerda se um controle de baixo esbarraria. Camada fixa: custo zero
    // por quadro.
    void paintWordmark(juce::Graphics& g, const ModBox& m) {
        static const juce::Path marca = [] {
            juce::Path p = juce::Drawable::parseSVGPath(ui::kWordmarkPath);
            p.applyTransform(juce::AffineTransform::translation(-ui::kWordmarkX, -ui::kWordmarkY));
            return p;
        }();
        // o lugar sai de `ui::wordmarkXMM` (o mesmo do navegador)
        const float xmm = ui::wordmarkXMM(m.panel, ui::kWordmarkH / ui::kWordmarkW);
        if (xmm < 0.0f) return;
        const float lw = static_cast<float>(mmpx(22.0f));
        const float lh = lw * ui::kWordmarkH / ui::kWordmarkW;
        const float topo = static_cast<float>(m.bounds.getY() + mmpx(ui::kMM3U - 2.5f)) - lh;
        const float x = static_cast<float>(m.bounds.getX() + mmpx(xmm));
        g.setColour(kPrata.withAlpha(0.85f));
        g.fillPath(marca, juce::AffineTransform::scale(lw / ui::kWordmarkW).translated(x, topo));
    }

    // Cabe o rótulo à direita do botão sem encostar no próximo controle da
    // mesma fileira nem passar da borda? (autor, 24/11/2026)
    bool rotuloCabeADireita(const ModBox& m, const Widget& w, const juce::Font& f) const {
        const float tw = juce::GlyphArrangement::getStringWidth(f, w.label);
        float limite = static_cast<float>(m.bounds.getRight() - 3);
        for (const auto& o : m.panel.widgets) {
            if (&o == &w || o.kind == Widget::Kind::Label) continue;
            float ox = o.x, oy0 = o.y, oy1 = o.y + 4.0f;
            if (o.kind == Widget::Kind::Jack) { ox = o.x - 2.4f; oy0 = o.y - 7.0f; oy1 = o.y + 2.4f; }
            else if (o.kind == Widget::Kind::Knob) { ox = o.x - 2.0f; oy0 = o.y - 4.0f; oy1 = o.y + ui::knobDiameterMM(o); }
            else if (o.kind == Widget::Kind::Slider) { ox = o.x - 2.0f; oy1 = o.y + 33.5f; }
            else if (o.kind == Widget::Kind::Display) { oy1 = o.y + o.height; }
            if (ox <= w.x || oy1 < w.y || oy0 > w.y + 4.0f) continue;
            limite = std::min(limite, static_cast<float>(m.bounds.getX() + mmpx(ox)) - 2.0f);
        }
        return static_cast<float>(m.bounds.getX() + mmpx(w.x) + mmpx(4.0f) + 2) + tw <= limite;
    }

    // Rótulo centrado na caixa dada, mas sempre DENTRO do módulo: perto da
    // borda ele desliza para dentro em vez de ser cortado (DERIVA, COMB;
    // autor, 24/11/2026). Comprime até 70% só se nem assim couber.
    void rotulo(juce::Graphics& g, const ModBox& m, const std::string& texto,
                int x, int y, int w, int h) const {
        const int tw = std::min(w, static_cast<int>(std::ceil(
            juce::GlyphArrangement::getStringWidth(g.getCurrentFont(), texto))) + 2);
        int rx = x + (w - tw) / 2;
        const int lo = m.bounds.getX() + 2, hi = m.bounds.getRight() - 2;
        int rw = std::min(tw, hi - lo);
        rx = std::clamp(rx, lo, hi - rw);
        g.drawFittedText(texto, rx, y, rw, h, juce::Justification::centred, 1, 0.7f);
    }

    void paintWidget(juce::Graphics& g, const ModBox& m, Signal& node,
                     const Widget& w, Pass pass) {
        const bool st = pass == Pass::Static;
        const int wx = m.bounds.getX() + mmpx(w.x);
        const int wy = m.bounds.getY() + mmpx(w.y);
        const float value = [&] {
            if (st || w.bind.empty()) return 0.0f;
            try { return node.parameterValue(w.bind); } catch (...) { return 0.0f; }
        }();
        const ParameterDescriptor* d = (st || w.bind.empty())
            ? nullptr : paramDesc(node, w.bind);
        const float norm = (d && d->maximum > d->minimum)
            ? (w.kind == Widget::Kind::Slider && ui::envelopeTimeSlider(node.type(), w.bind)
                ? ui::logarithmicControlFraction(value, d->minimum, d->maximum)
                : juce::jlimit(0.0f, 1.0f,
                           (value - d->minimum) / (d->maximum - d->minimum))
              )
            : 0.0f;

        g.setFont(juce::FontOptions(9.0f));
        switch (w.kind) {
        case Widget::Kind::Knob: {
            const int r = mmpx(ui::knobDiameterMM(w) * 0.5f);
            const juce::Rectangle<int> box(wx, wy, 2 * r, 2 * r);
            const bool principal = ui::isPrimaryControl(node.type(), w.bind);
            // o atenuverter (`ui/Attenuverter.hpp`): faixa simétrica em torno de zero
            const bool bipolar = [&] {
                if (principal || w.bind.empty()) return false;
                const ParameterDescriptor* dd = paramDesc(node, w.bind);
                return dd && ui::isBipolar(dd->minimum, dd->maximum);
            }();
            if (st && bipolar) {   // "−" e "+" nas pontas do curso, por fora do knob
                const auto c = box.getCentre().toFloat();
                const float sz = static_cast<float>(mmpx(ui::kSignSize));
                const float rs = static_cast<float>(r + mmpx(1.6f));
                g.setColour(T.textSecondary);
                for (const float deg : {-135.0f, 135.0f}) {
                    const float a = juce::degreesToRadians(deg);
                    const float sx = c.x + std::sin(a) * rs, sy = c.y - std::cos(a) * rs;
                    g.drawLine(sx - sz, sy, sx + sz, sy, 1.0f);
                    if (deg > 0.0f) g.drawLine(sx, sy - sz, sx, sy + sz, 1.0f);
                }
            }
            if (st && principal) {   // o controle principal: escala e corpo invertido
                const auto c = box.getCentre().toFloat();
                g.setColour(T.textSecondary);
                for (int k = 0; k < ui::kScaleTicks; ++k) {
                    const float a = juce::degreesToRadians(-135.0f + 27.0f * static_cast<float>(k));
                    const float r0 = static_cast<float>(r + mmpx(0.5f));
                    const float r1 = static_cast<float>(r + mmpx(k % 5 == 0 ? 1.5f : 1.2f));
                    g.drawLine(c.x + std::sin(a) * r0, c.y - std::cos(a) * r0,
                               c.x + std::sin(a) * r1, c.y - std::cos(a) * r1, 1.0f);
                }
                const auto bf = box.toFloat();
                g.setGradientFill(juce::ColourGradient(juce::Colour(0xffeef1f6), bf.getX(), bf.getY(),
                                                       juce::Colour(0xffaab2c0), bf.getX(), bf.getBottom(), false));
                g.fillEllipse(bf);
                g.setColour(T.line);
                g.drawEllipse(bf, 1.0f);
                g.setColour(T.textSecondary);
                rotulo(g, m, w.label, wx - mmpx(2.0f), wy - mmpx(4.6f),
                       2 * r + mmpx(4.0f), mmpx(3.5f));
                break;
            }
            if (st) {
                // corpo escuro com leve volume (mais claro em cima) e o reflexo
                // prata no contorno, claro no alto à esquerda e sumindo embaixo
                // à direita (visual novo, 24/11/2026: desenho nosso)
                const auto bf = box.toFloat();
                g.setGradientFill(juce::ColourGradient(T.recessed.brighter(0.35f), bf.getX(), bf.getY(),
                                                       T.recessed, bf.getX(), bf.getBottom(), false));
                g.fillEllipse(bf);
                g.setColour(T.line);
                g.drawEllipse(bf, 1.0f);
                g.setGradientFill(juce::ColourGradient(juce::Colour(0xd0d8dde6), bf.getX(), bf.getY(),
                                                       juce::Colour(0x00d8dde6), bf.getX() + bf.getWidth() * 0.8f,
                                                       bf.getY() + bf.getHeight() * 0.8f, false));
                g.drawEllipse(bf.reduced(1.0f), 1.4f);
                g.setColour(T.textSecondary);
                // drawFittedText: rótulo que não cabe é comprimido na
                // horizontal (até 70%) em vez de cortado ("RANG", "ROO")
                rotulo(g, m, w.label, wx - mmpx(2.0f), wy - mmpx(4.0f),
                       2 * r + mmpx(4.0f), mmpx(3.5f));
                break;
            }
            // ponteiro: -135° a +135°, como o painel X11
            const float a = juce::degreesToRadians(-135.0f + 270.0f * norm);
            const auto c = box.getCentre().toFloat();
            g.setColour(principal ? juce::Colour(0xff000000u | ui::kPrimaryPointer)
                                  : juce::Colour(0xffd8dde6));   // ponteiro prata (autor, 24/11/2026)
            g.drawLine(c.x, c.y, c.x + std::sin(a) * static_cast<float>(r) * 0.8f,
                       c.y - std::cos(a) * static_cast<float>(r) * 0.8f, 2.0f);
            if (bipolar && std::fabs(a) > 0.02f) {   // o arco do zero ao ponteiro, na cor da família
                const float ra = static_cast<float>(r) + static_cast<float>(mmpx(ui::kArcGap));
                juce::Path arco;
                arco.addCentredArc(c.x, c.y, ra, ra, 0.0f, 0.0f, a, true);
                g.setColour(familyColour(familyOfType(node.type())));
                g.strokePath(arco, juce::PathStrokeType(std::max(1.3f, static_cast<float>(mmpx(ui::kArcWidth)))));
            }
            // o lugar de AGORA do canal do MIXER, na borda do knob PAN
            // (5/12/2026, autor: "faça o visor e o ponto nos knobs"): o
            // ponteiro é a CASA, que a mão ajusta; o ponto anda com o palco e
            // com as entradas P1–P4 (o PENDULUM), na cor do canal no visor.
            // Some com o canal em silêncio ou parado na casa.
            if (node.type() == "MIXER" && w.bind.size() == 4 && w.bind.rfind("pan", 0) == 0
                && w.bind[3] >= '1' && w.bind[3] <= '4') {
                const int ch = w.bind[3] - '1';
                if (const auto* mx = dynamic_cast<const rasgo::modular::Mixer*>(&node);
                    mx && mx->stageWeight(ch) > 0.0f) {
                    const float p = juce::jlimit(-1.0f, 1.0f, mx->stagePosition(ch));
                    const float ap = juce::degreesToRadians(-135.0f + 270.0f * (p + 1.0f) * 0.5f);
                    if (std::fabs(ap - a) >= 0.05f) {
                        const std::string famT = familyOfType(node.type());
                        const juce::Colour traco = famT.empty() || famT == "OUT" ? kPrata : familyColour(famT);
                        const juce::Colour cols[4] = {T.textPrimary, traco, T.warning, T.textSecondary};
                        const float rp = static_cast<float>(r) + static_cast<float>(mmpx(1.5f));
                        const float rd = std::max(1.6f, static_cast<float>(mmpx(0.55f)));
                        g.setColour(cols[ch]);
                        g.fillEllipse(c.x + std::sin(ap) * rp - rd, c.y - std::cos(ap) * rp - rd, 2 * rd, 2 * rd);
                    }
                }
            }
            break;
        }
        case Widget::Kind::Slider: {
            const juce::Rectangle<int> box(wx, wy, mmpx(6.0f), mmpx(30.0f));
            if (st) {
                g.setColour(T.recessed);
                g.fillRect(box);
                g.setColour(T.line);
                g.drawRect(box, 1);
                g.setColour(T.textSecondary);
                rotulo(g, m, w.label, box.getX() - mmpx(2.0f), box.getBottom(),
                       box.getWidth() + mmpx(4.0f), mmpx(3.5f));
                break;
            }
            const int fill = juce::roundToInt(box.getHeight() * norm);
            if (fill > 0) {
                g.setColour(familyColour(familyOfType(node.type())));   // cor da família (autor, 24/11/2026)
                g.fillRect(box.getX() + 1, box.getBottom() - fill,
                           box.getWidth() - 2, fill - 1);
            }
            {   // a pega prateada no nível (visual novo, 24/11/2026)
                const float y = static_cast<float>(std::min(box.getBottom() - 4, box.getBottom() - fill - 2));
                const float x0 = static_cast<float>(box.getX() - 1), x1 = static_cast<float>(box.getRight() + 1);
                g.setGradientFill(juce::ColourGradient(juce::Colour(0xffe2e6ee), x0, y,
                                                       juce::Colour(0xff8a93a4), x0, y + 4.0f, false));
                g.fillRect(juce::Rectangle<float>(x0, y, x1 - x0, 4.0f));
            }
            break;
        }
        case Widget::Kind::Toggle: {
            const int s = mmpx(4.0f);
            const juce::Rectangle<int> box(wx, wy, s, s);
            if (st) {
                g.setColour(T.textSecondary);
                if (w.span > 1.0f) {
                    const int width = mmpx(w.span);
                    g.drawFittedText(w.label, box.getCentreX() - width / 2,
                                     box.getBottom() + mmpx(1.0f), width, mmpx(3.5f),
                                     juce::Justification::centred, 1, 0.7f);
                } else {
                    // rótulo à direita só se couber até o próximo controle da
                    // mesma fileira (ou a borda); senão vai para baixo do botão,
                    // centrado — o texto não encosta em botão vizinho (pedido do
                    // autor, 24/11/2026: MUTE do MIXER, HOLD do MEMORY)
                    bool aDireita = rotuloCabeADireita(m, w, g.getCurrentFont());
                    for (const auto& o : m.panel.widgets)   // a fileira toda igual
                        if (aDireita && &o != &w && o.kind == Widget::Kind::Toggle && o.span <= 1.0f
                            && std::abs(o.y - w.y) < 0.5f && !rotuloCabeADireita(m, o, g.getCurrentFont()))
                            aDireita = false;
                    if (aDireita) {
                        g.drawText(w.label, box.getRight() + 2, wy, mmpx(12.0f), s,
                                   juce::Justification::centredLeft, false);
                    } else {
                        const int width = mmpx(9.0f);
                        rotulo(g, m, w.label, box.getCentreX() - width / 2,
                               box.getBottom() + mmpx(1.0f), width, mmpx(3.5f));
                    }
                }
                break;
            }
            g.setColour(value >= 0.5f ? kPrata : T.recessed);   // ligado = prata (autor, 24/11/2026)
            g.fillRect(box);
            g.setColour(T.line);
            g.drawRect(box, 1);
            // brilho prata na borda de cima e da esquerda (visual novo)
            g.setColour(juce::Colour(0x90d8dde6));
            g.drawHorizontalLine(box.getY() + 1, static_cast<float>(box.getX() + 1), static_cast<float>(box.getRight() - 1));
            g.drawVerticalLine(box.getX() + 1, static_cast<float>(box.getY() + 1), static_cast<float>(box.getBottom() - 1));
            break;
        }
        case Widget::Kind::Jack: {
            // (não há mais `isOut` aqui: o anel base passou a depender só
            // do halo quando alinhei a cor ao painel X11 — saída e entrada
            // em repouso usam o mesmo `T.line`)
            const int r = mmpx(2.4f);
            const juce::Rectangle<float> box(static_cast<float>(wx - r),
                                             static_cast<float>(wy - r),
                                             static_cast<float>(2 * r),
                                             static_cast<float>(2 * r));

            // Afordância de cabeamento (a mesma do painel X11): ao puxar
            // um cabo, os destinos de polaridade OPOSTA acendem — halo
            // duplo quando o tipo de sinal casa (áudio→áudio,
            // controle→controle), simples quando cruza domínio; os
            // inválidos apagam. É o que ensina onde dá pra ligar.
            bool luzSaida = false;
            int luzPorta = -1;
            {
                PortKind lk = PortKind::Audio;
                if (!resolveJack(node, w.bind, luzSaida, luzPorta, lk)) luzSaida = false;
            }
            const float lx = static_cast<float>(wx + mmpx(ui::kLightDX));
            const float ly = static_cast<float>(wy + mmpx(ui::kLightDY));
            const float lr = static_cast<float>(mmpx(ui::kLightRadius));
            if (st) {
                g.setColour(T.recessed);
                g.fillEllipse(box);
                if (luzSaida) {   // o LED apagado
                    g.setColour(juce::Colour(0xff000000u | ui::kLightOff));
                    g.fillEllipse(lx - lr, ly - lr, 2 * lr, 2 * lr);
                }
                g.setColour(T.textSecondary);
                rotulo(g, m, w.label, wx - mmpx(5.0f), wy - mmpx(6.5f),
                       mmpx(10.0f), mmpx(3.5f));
                break;
            }
            // o LED aceso: verde no positivo, vermelho no negativo (`ui/OutputLights.hpp`)
            if (luzSaida && luzPorta >= 0 && static_cast<std::size_t>(luzPorta) < ui::ScopeTrace::kLights) {
                const auto li = rack_.lightShown.find(m.id);
                const float v = li == rack_.lightShown.end() ? 0.0f : li->second[static_cast<std::size_t>(luzPorta)];
                const float b = ui::lightBrightness(v);
                if (b > 0.0f) {
                    const auto cor = juce::Colour(0xff000000u | (v > 0.0f ? ui::kLightPositive : ui::kLightNegative));
                    g.setColour(cor.withAlpha(b));
                    g.fillEllipse(lx - lr, ly - lr, 2 * lr, 2 * lr);
                    if (b > 0.5f) {
                        g.setColour(cor.withAlpha(0.18f * b));
                        g.fillEllipse(lx - 2.2f * lr, ly - 2.2f * lr, 4.4f * lr, 4.4f * lr);
                    }
                }
            }

            int halo = 0;   // 0 nada · 1 forte · 2 válido · 3 apagado
            if (cdrag_.active) {
                bool jo = false;
                int jp = -1;
                PortKind jk = PortKind::Audio;
                if (!resolveJack(node, w.bind, jo, jp, jk))
                    halo = 3;
                else if (jo == cdrag_.fromOutput)
                    halo = 3;   // mesma polaridade: saída→saída não existe
                else
                    halo = (jk == cdrag_.kind) ? 1 : 2;
            }
            // DOIS canais visuais independentes, e a distinção entre eles
            // é o ponto: o halo diz "dá pra ligar", o brilho diz "você vai
            // OUVIR".
            //
            //  · quantidade de anéis = TIPO de sinal casa (duplo) ou cruza
            //    domínio (simples) — como sempre foi;
            //  · brilho = o destino alcança a saída. Cheio: ligar aqui soa
            //    agora. Apagado: a ligação é válida e legítima, mas este
            //    caminho ainda não chega ao som.
            //
            // O apagado NÃO é aviso de erro. Construir uma cadeia inteira
            // longe da saída e ligá-la ao som por último é um jeito
            // legítimo de trabalhar — o que faltava era distinguir isso de
            // um engano, que até agora eram indistinguíveis.
            if (halo == 1 || halo == 2) {
                const bool soa = audibleTarget(m.id);
                const float hr = static_cast<float>(r + mmpx(halo == 1 ? 2.4f : 1.6f));
                const auto c = box.getCentre();

                // A distinção é de FORMA, não só de brilho: contínuo = vai
                // soar, tracejado = ainda não chega ao som. Só a diferença
                // de alfa era fraca demais pra ler como duas categorias —
                // o autor olhou e não distinguiu. Forma também sobrevive a
                // monitor ruim e a quem enxerga cor de outro jeito.
                const auto ring = [&](float rad, float w) {
                    if (soa) {
                        g.setColour(T.accent);
                        g.drawEllipse(c.x - rad, c.y - rad, 2 * rad, 2 * rad, w);
                        return;
                    }
                    juce::Path p;
                    p.addEllipse(c.x - rad, c.y - rad, 2 * rad, 2 * rad);
                    const float dash[] = {3.0f, 3.0f};
                    juce::Path d;
                    juce::PathStrokeType(w).createDashedStroke(d, p, dash, 2);
                    g.setColour(T.accent.withAlpha(0.55f));
                    g.fillPath(d);
                };
                ring(hr, soa ? 1.8f : 1.2f);
                if (halo == 1) ring(hr + 2.0f, soa ? 1.8f : 1.2f);

                // destino que SOA ganha ainda um miolo aceso — a leitura
                // "vai dar som" tem que ser instantânea
                if (soa) {
                    g.setColour(T.accent.withAlpha(0.28f));
                    g.fillEllipse(box);
                }
            }

            // Jack INVÁLIDO durante o cabeamento continua com o anel
            // visível, só recuado. Apagá-lo de todo (era `T.recessed`, o
            // mesmo tom do miolo — e é o que o painel X11 fazia) sumia com
            // o jack: você perdia o mapa do painel justo no momento em que
            // está mirando. Guiar é destacar o válido, não cegar o resto.
            // Recuado em direção à SUPERFÍCIE DO MÓDULO, que é o que
            // está atrás do jack — não em direção ao fundo da janela.
            // Misturar com `T.bg` dava #2b323a, a cinco unidades da
            // superfície (#262b36): o anel sumia por completo. É preciso
            // mirar no que está atrás, não no fundo geral.
            g.setColour(halo == 3 ? T.line.interpolatedWith(T.surface, 0.45f)
                                  : (halo ? T.accent : T.line));
            g.drawEllipse(box, 1.5f);
            break;
        }
        case Widget::Kind::Display:
            paintDisplay(g, m, node, w, wx, wy, st);
            break;
        case Widget::Kind::Label: {
            if (!st) break;
            // O NOME do módulo é o primeiro Label do painel e vale como
            // título: entra maior e em negrito, no tom primário. Os demais
            // Labels (rótulos de seção) seguem discretos. Sem isso o nome
            // se perdia no meio dos rótulos de controle — pedido do autor.
            const bool isTitle = !m.panel.widgets.empty()
                && &w == &m.panel.widgets.front();
            g.setColour(isTitle ? T.textPrimary : T.textSecondary);
            g.setFont(juce::FontOptions(isTitle ? 12.0f : 10.0f,
                                        isTitle ? juce::Font::bold
                                                : juce::Font::plain));
            // o título vai até antes do [x] de fechar (~5 mm da borda)
            const int lw = isTitle
                ? std::max(mmpx(10.0f), m.bounds.getRight() - mmpx(5.5f) - wx)
                : mmpx(24.0f);
            g.drawFittedText(w.label, wx, wy, lw,
                             mmpx(isTitle ? 4.2f : 3.5f),
                             juce::Justification::centredLeft, 1, 0.7f);
            g.setFont(juce::FontOptions(10.0f));
            break;
        }
        }
    }

    // ---- os `Display` -------------------------------------------------
    // Quatro gráficos diferentes no mesmo retângulo, conforme o módulo —
    // exatamente os do painel X11. Os dados vêm de `rack_.scopeSnap`,
    // cópia sem bloqueio do anel que o thread de áudio enche.
    void paintDisplay(juce::Graphics& g, const ModBox& m, Signal& node,
                      const Widget& w, const int wx, const int wy,
                      const bool staticPass) {
        int dw = mmpx(w.span > 1.0f ? w.span : 16.0f);
        dw = std::min(dw, m.bounds.getWidth() - mmpx(w.x) - mmpx(2.0f));
        const int dh = mmpx(w.height);
        const juce::Rectangle<int> box(wx, wy, dw, dh);
        // visor redondo (ui::roundDisplay): o círculo inscrito, centrado
        const bool redondo = ui::roundDisplay(node.type());
        const int dd = std::min(dw, dh);
        const juce::Rectangle<float> roda(static_cast<float>(wx + (dw - dd) / 2),
                                          static_cast<float>(wy + (dh - dd) / 2),
                                          static_cast<float>(dd), static_cast<float>(dd));
        if (staticPass) {      // só a moldura; o conteúdo anima
            g.setColour(T.recessed);
            if (redondo) g.fillEllipse(roda); else g.fillRect(box);
            g.setColour(T.line);
            if (redondo) g.drawEllipse(roda.reduced(0.5f), 1.0f); else g.drawRect(box, 1);
            return;
        }
        std::optional<juce::Graphics::ScopedSaveState> recorte;
        g.setColour(T.recessed);
        if (redondo) {
            g.fillEllipse(roda.reduced(1.0f));
            juce::Path circulo;
            circulo.addEllipse(roda.reduced(1.0f));
            recorte.emplace(g);
            g.reduceClipRegion(circulo);
        } else {
            g.fillRect(box.reduced(1));
        }

        const std::string mtype = node.type();
        // o traço na cor da família do módulo, a mesma da faixa (visual novo,
        // 24/11/2026); o MASTER guarda as cores de aviso do medidor
        const std::string famT = familyOfType(mtype);
        const juce::Colour traco = famT.empty() || famT == "OUT" ? kPrata : familyColour(famT);   // OUT: prata (o laranja saiu, 24/11/2026)
        const auto si = rack_.scopeSnap.find(m.id);
        juce::String dlabel = w.label;

        if (si != rack_.scopeSnap.end() && dw > 6) {
            const rasgo::ui::ScopeTrace& sc = si->second;
            // variações de visor (aprovadas pelo autor em 27/11/2026), as
            // mesmas de `apps/web/visores.js`, cada uma ligada ao conceito
            const std::string variante =
                  mtype == "SCOPE" && scopeView_[m.id] == 0 ? "fosforo"
                : mtype == "POLYGON" || mtype == "ORBIT" || mtype == "EPICYCLE" || mtype == "SEASON" ? "polar"
                : mtype == "SPECTRA" || mtype == "VOCODER" ? "relevo"
                : mtype == "CHAOS" || mtype == "DRIFT" ? "fase"
                : mtype == "MASTER" ? "ponteiro" : "";
            const float fx = static_cast<float>(wx), fy = static_cast<float>(wy);
            const float fw = static_cast<float>(dw), fh = static_cast<float>(dh);
            const std::size_t NL = rasgo::ui::kLaneLen, NS = sc.buf.size();
            const float pico = sc.peak();
            if (!variante.empty() && !redondo) {   // o ponteiro e o brilho ficam dentro do visor
                recorte.emplace(g);
                g.reduceClipRegion(box.reduced(1));
            }

            if (variante == "fosforo") {
                // osciloscópio de fósforo: grade, traço verde com brilho,
                // o trecho mais antigo apagando (o rastro)
                g.setColour(juce::Colour(0x1478ffaa));
                for (int k = 1; k < 8; ++k) g.drawVerticalLine(wx + dw * k / 8, fy, fy + fh);
                for (int k = 1; k < 4; ++k) g.drawHorizontalLine(wy + dh * k / 4, fx, fx + fw);
                const float norm = 0.92f / std::max(pico, 1.0e-4f);
                const float meio = fy + fh / 2.0f, a = fh / 2.0f - 2.0f;
                constexpr int seg = 4;
                const std::size_t n = NS / seg;
                for (int s = 0; s < seg; ++s) {
                    juce::Path p;
                    for (std::size_t k = s * n; k <= std::min(NS - 1, (s + 1) * n); ++k) {
                        const float x = fx + 1.0f + static_cast<float>(k) * (fw - 2.0f) / static_cast<float>(NS - 1);
                        const float y = meio - sc.at(k) * norm * a;
                        if (k == s * n) p.startNewSubPath(x, y); else p.lineTo(x, y);
                    }
                    const float al = 0.25f + 0.75f * static_cast<float>(s + 1) / seg;
                    g.setColour(juce::Colour(0xff78ffaa).withAlpha(0.22f * al));   // o brilho
                    g.strokePath(p, juce::PathStrokeType(3.2f));
                    g.setColour(juce::Colour(0xff96ffbe).withAlpha(al));
                    g.strokePath(p, juce::PathStrokeType(1.3f));
                }
            } else if (variante == "polar") {
                // o ciclo como círculo: o tempo dá a volta, o valor é o raio
                const float cx = fx + fw / 2.0f, cy = fy + fh / 2.0f, R = std::min(fw, fh) / 2.0f - 2.0f;
                g.setColour(T.textSecondary.withAlpha(0.15f));
                for (const float f : {0.35f, 0.6f, 0.85f})
                    g.drawEllipse(cx - R * f, cy - R * f, 2.0f * R * f, 2.0f * R * f, 1.0f);
                float lm = 1.0e-4f;
                for (std::size_t k = 0; k < NL; ++k) lm = std::max(lm, std::fabs(sc.lane(0, k)));
                const auto raio = [&](std::size_t k) { return R * (0.6f + 0.38f * sc.lane(0, k) * 0.92f / lm); };
                juce::Path p;
                for (std::size_t k = 0; k <= NL; ++k) {
                    const float ang = 6.2831853f * static_cast<float>(k) / NL - 1.5707963f, r = raio(k % NL);
                    const float x = cx + std::cos(ang) * r, y = cy + std::sin(ang) * r;
                    if (k == 0) p.startNewSubPath(x, y); else p.lineTo(x, y);
                }
                g.setColour(traco);
                g.strokePath(p, juce::PathStrokeType(1.2f));
                const float rr = raio(NL - 1);   // o agora, no alto
                g.setColour(T.textPrimary);
                g.fillEllipse(cx - 2.0f, cy - rr - 2.0f, 4.0f, 4.0f);
                dlabel.clear();
            } else if (variante == "relevo") {
                // espectros sucessivos empilhados, do mais antigo (no fundo) ao de agora
                constexpr int janelas = 7, tam = 64, nb = 22;
                for (int j = 0; j < janelas; ++j) {
                    const std::size_t ini = static_cast<std::size_t>(j) * (NS - tam) / (janelas - 1);
                    float mag[nb], mmax = 1.0e-6f;
                    for (int b = 0; b < nb; ++b) {
                        const float f = 80.0f * std::pow(120.0f, static_cast<float>(b) / (nb - 1));
                        const float cr = std::cos(6.2831853f * f / rasgo::ui::kLegacySpectrumRateHz);
                        float s1 = 0.0f, s2 = 0.0f;
                        for (int k = 0; k < tam; ++k) { const float s0 = sc.at(ini + k) + 2.0f * cr * s1 - s2; s2 = s1; s1 = s0; }
                        mag[b] = std::sqrt(std::fabs(s1 * s1 + s2 * s2 - 2.0f * cr * s1 * s2));
                        mmax = std::max(mmax, mag[b]);
                    }
                    const float atras = static_cast<float>(janelas - 1 - j);
                    const float base = fy + fh - 3.0f - atras * fh * 0.09f, alt = fh * 0.42f;
                    const float x0 = fx + 3.0f + atras * 3.0f, larg = fw - 6.0f - atras * 6.0f;
                    juce::Path linha, corpo;
                    corpo.startNewSubPath(x0, base);
                    for (int b = 0; b < nb; ++b) {
                        const float db = 20.0f * std::log10(mag[b] / mmax + 1.0e-6f);
                        const float x = x0 + static_cast<float>(b) * larg / (nb - 1);
                        const float y = base - juce::jlimit(0.0f, 1.0f, 1.0f + db / 48.0f) * alt;
                        corpo.lineTo(x, y);
                        if (b == 0) linha.startNewSubPath(x, y); else linha.lineTo(x, y);
                    }
                    corpo.lineTo(x0 + larg, base);
                    corpo.closeSubPath();
                    g.setColour(juce::Colour(0xff0e1015));
                    g.fillPath(corpo);
                    g.setColour(traco.withAlpha(0.3f + 0.7f * static_cast<float>(j + 1) / janelas));
                    g.strokePath(linha, juce::PathStrokeType(1.0f));
                }
                dlabel.clear();
            } else if (variante == "fase") {
                // retrato de fase: x = saída 1, y = saída 2 (ou a 1 atrasada),
                // nos últimos ~4 s — o atrator desenhado
                const float cx = fx + fw / 2.0f, cy = fy + fh / 2.0f, R = std::min(fw, fh) / 2.0f - 3.0f;
                float m0 = 1.0e-4f, m1 = 1.0e-4f;
                bool temY = false;
                for (std::size_t k = 0; k < NL; ++k) {
                    m0 = std::max(m0, std::fabs(sc.lane(0, k)));
                    m1 = std::max(m1, std::fabs(sc.lane(1, k)));
                    if (sc.lane(1, k) != 0.0f) temY = true;
                }
                const auto X = [&](std::size_t k) { return cx + sc.lane(0, k) / m0 * R * 1.5f; };
                const auto Y = [&](std::size_t k) {
                    return cy - (temY ? sc.lane(1, k) / m1 : sc.lane(0, k > 6 ? k - 6 : 0) / m0) * R;
                };
                for (std::size_t k = 1; k < NL; ++k) {
                    g.setColour(traco.withAlpha(0.12f + 0.88f * static_cast<float>(k) / NL));
                    g.drawLine(X(k - 1), Y(k - 1), X(k), Y(k), 1.0f);
                }
                g.setColour(T.textPrimary);
                g.fillEllipse(X(NL - 1) - 2.0f, Y(NL - 1) - 2.0f, 4.0f, 4.0f);
                dlabel.clear();
            } else if (variante == "ponteiro") {
                // VU de ponteiro: arco de −40 a 0 dB, o vermelho no fim; o
                // ponteiro acende quando o LIMITADOR segurou algo (~2 s)
                if (auto* mst = dynamic_cast<rasgo::modular::Master*>(&node))
                    if (mst->gainReductionDb() > 0.05f)
                        clipSeen_[m.id] = std::chrono::steady_clock::now();
                const auto ic = clipSeen_.find(m.id);
                const bool clip = ic != clipSeen_.end()
                    && std::chrono::steady_clock::now() - ic->second < std::chrono::seconds(2);
                const float db = 20.0f * std::log10(std::max(pico, 1.0e-4f));
                const float f = juce::jlimit(0.0f, 1.0f, (db + 40.0f) / 40.0f);
                const float cx = fx + fw / 2.0f, cy = fy + fh * 1.25f, R = fh * 1.05f, a0 = -0.85f, a1 = 0.85f;
                for (int k = 0; k <= 10; ++k) {
                    const float ang = a0 + (a1 - a0) * static_cast<float>(k) / 10.0f, r0 = R - (k % 5 ? 3.0f : 6.0f);
                    g.setColour(k >= 9 ? T.warning : T.textSecondary);
                    g.drawLine(cx + std::sin(ang) * r0, cy - std::cos(ang) * r0,
                               cx + std::sin(ang) * R, cy - std::cos(ang) * R, 1.0f);
                }
                const float ang = a0 + (a1 - a0) * f;
                g.setColour(clip ? T.warning : kPrata);
                g.drawLine(cx, cy, cx + std::sin(ang) * (R - 1.0f), cy - std::cos(ang) * (R - 1.0f), 1.5f);
                dlabel = juce::String(juce::roundToInt(db)) + "dB";   // String(x, 0) mostra todas as casas

            } else if (mtype == "MASTER") {
                // VU com clip-latch — "o medidor esconde estouros" (achado
                // §3.3 da auditoria de saída, NAVALHA 2). A barra é o pico
                // da janela recente contra o teto de −1 dBFS (0,891); o
                // indicador vermelho acende quando o LIMITADOR de verdade
                // teve que segurar algo (`gainReductionDb()`), não quando o
                // pico bruto passa de um número — e decai após ~2 s.
                const float peak = sc.peak();
                const float frac = std::min(1.0f, peak / 0.891f);
                const int barW = static_cast<int>(frac * (dw - 2));
                if (barW > 0) {
                    g.setColour(frac < 0.7f ? kPrata : T.warning);
                    g.fillRect(wx + 1, wy + 1, barW, dh - 2);
                }
                if (auto* mst = dynamic_cast<rasgo::modular::Master*>(&node))
                    if (mst->gainReductionDb() > 0.05f)
                        clipSeen_[m.id] = std::chrono::steady_clock::now();
                const auto ic = clipSeen_.find(m.id);
                if (ic != clipSeen_.end()
                    && std::chrono::steady_clock::now() - ic->second
                       < std::chrono::seconds(2)) {
                    g.setColour(T.warning);
                    g.fillRect(wx + dw - 7, wy + 1, 6, dh - 2);
                }
                dlabel = juce::String(20.0f * std::log10(std::max(peak, 1.0e-4f)),
                                      0) + "dB";

            } else if (mtype == "LISTEN") {
                const int row = std::max(1, (dh - 2) / 3);
                const int label = std::max(10, dw / 10);
                const char* names[] = {"L", "M", "H"};
                int hits = 0;
                for (std::size_t k = rasgo::ui::kLaneLen - 20; k < rasgo::ui::kLaneLen; ++k)
                    hits |= static_cast<int>(sc.lane(3, k));
                for (int b = 0; b < 3; ++b) {
                    const float level = sc.lane(static_cast<std::size_t>(b), rasgo::ui::kLaneLen - 1);
                    const float fraction = juce::jlimit(0.0f, 1.0f,
                        1.0f + 20.0f * std::log10(std::max(level, 0.001f)) / 60.0f);
                    const int y = wy + 1 + b * row;
                    g.setColour(T.textPrimary);
                    g.drawText(names[b], wx + 2, y, label, row, juce::Justification::centredLeft);
                    g.setColour((hits & (1 << b)) != 0 ? T.warning : traco);
                    g.fillRect(wx + label + 2, y + 2,
                               static_cast<int>(fraction * std::max(0, dw - label - 8)), std::max(1, row - 4));
                }
                dlabel.clear();
            } else if (mtype == "DYNAMICS") {
                // ENV (0–1 = −60..0 dB) como linha; o limiar (THRES) como
                // linha tracejada na mesma escala; GR (0–1 = 0..24 dB) como
                // barras que descem do alto, na cor de alerta.
                const std::size_t nL = rasgo::ui::kLaneLen;
                const auto px = [&](std::size_t k) {
                    return static_cast<float>(wx + 1)
                        + static_cast<float>(k * static_cast<std::size_t>(dw - 2)) / static_cast<float>(nL - 1);
                };
                const auto yOf = [&](float v01) {
                    return static_cast<float>(wy + dh - 2)
                        - juce::jlimit(0.0f, 1.0f, v01) * static_cast<float>(dh - 4);
                };
                const float colw = std::max(1.0f, static_cast<float>(dw - 2) / static_cast<float>(nL));
                g.setColour(T.warning.withAlpha(0.55f));
                for (std::size_t k = 0; k < nL; ++k) {
                    const float r = juce::jlimit(0.0f, 1.0f, sc.lane(1, k));
                    if (r <= 0.002f) continue;
                    g.fillRect(px(k), static_cast<float>(wy + 1), colw,
                               r * static_cast<float>(dh - 2));
                }
                const float thr01 = (node.parameterValue("thresh") + 60.0f) / 60.0f;
                const float ty = yOf(thr01);
                g.setColour(T.textSecondary);
                for (float x = static_cast<float>(wx + 2); x < static_cast<float>(wx + dw - 2); x += 6.0f)
                    g.drawLine(x, ty, std::min(x + 3.0f, static_cast<float>(wx + dw - 2)), ty, 1.0f);
                juce::Path path;
                for (std::size_t k = 0; k < nL; ++k) {
                    if (k == 0) path.startNewSubPath(px(k), yOf(sc.lane(0, k)));
                    else path.lineTo(px(k), yOf(sc.lane(0, k)));
                }
                g.setColour(traco);
                g.strokePath(path, juce::PathStrokeType(1.5f));
                dlabel = node.parameterValue("mode") >= 0.5f ? "gate" : "comp";
            } else if (mtype == "CELL") {
                // as gerações rolando: uma coluna por bloco, uma linha por célula
                const std::size_t nL = rasgo::ui::kLaneLen;
                const int cells = std::clamp(static_cast<int>(std::lround(sc.lane(1, nL - 1))), 1, 24);
                const float colw = static_cast<float>(dw - 2) / static_cast<float>(nL);
                const float rowh = static_cast<float>(dh - 2) / static_cast<float>(cells);
                g.setColour(traco);
                for (std::size_t k = 0; k < nL; ++k) {
                    const auto row = static_cast<std::uint32_t>(std::max(0.0f, sc.lane(0, k)));
                    for (int i = 0; i < cells; ++i)
                        if ((row >> i) & 1U)
                            g.fillRect(static_cast<float>(wx + 1) + colw * static_cast<float>(k),
                                       static_cast<float>(wy + 1) + rowh * static_cast<float>(i),
                                       std::max(1.0f, colw), std::max(1.0f, rowh - 0.5f));
                }
                dlabel = "rule " + juce::String(static_cast<int>(std::lround(node.parameterValue("rule"))));
            } else if (mtype == "MOUSSE") {
                // a espuma vista de lado: a superfície afunda de cima para baixo
                const std::size_t nL = rasgo::ui::kLaneLen;
                const float colw = static_cast<float>(dw - 2) / static_cast<float>(nL);
                g.setColour(traco.withAlpha(0.35f));
                for (std::size_t k = 0; k < nL; ++k) {
                    const float d = juce::jlimit(0.0f, 1.0f, sc.lane(0, k));
                    const float top = static_cast<float>(wy + 1) + d * static_cast<float>(dh - 3);
                    g.fillRect(static_cast<float>(wx + 1) + colw * static_cast<float>(k), top,
                               std::max(1.0f, colw), static_cast<float>(wy + dh - 1) - top);
                }
                juce::Path path;
                for (std::size_t k = 0; k < nL; ++k) {
                    const float px = static_cast<float>(wx + 1) + colw * static_cast<float>(k);
                    const float py = static_cast<float>(wy + 1) + juce::jlimit(0.0f, 1.0f, sc.lane(0, k)) * static_cast<float>(dh - 3);
                    if (k == 0) path.startNewSubPath(px, py); else path.lineTo(px, py);
                }
                g.setColour(traco);
                g.strokePath(path, juce::PathStrokeType(1.5f));
                dlabel.clear();
            } else if (mtype == "KEY") {
                // O NOME DO TOM grande no alto, com a nota que soa agora ao
                // lado ("Dm · A"; autor, 11/11/2026: "ok, faça na próxima
                // versão" — antes o nome ia em 9 px cinza por cima das barras
                // e só a cor da tônica se lia). Embaixo, o histograma das 12
                // classes (ponderado por duração): a tônica cheia em
                // destaque, a nota atual com contorno, separada dela; a
                // certeza numa barra fina no pé.
                const auto* ky = dynamic_cast<const rasgo::modular::Key*>(&node);
                if (ky) {
                    static const char* kNames[12] = {"C", "C#", "D", "Eb", "E", "F",
                                                     "F#", "G", "Ab", "A", "Bb", "B"};
                    const auto h = ky->histogram();
                    float mx = 1.0e-6f;
                    for (const float v : h) mx = std::max(mx, v);
                    const int t = ky->tonic();
                    const int now = ky->currentNote();
                    const float x0 = static_cast<float>(wx + 2), ww = static_cast<float>(dw - 4);
                    const float textH = juce::jlimit(11.0f, 24.0f, static_cast<float>(dh) * 0.30f);
                    // o nome do tom e a nota atual
                    const juce::String tom = t >= 0 ? juce::String(kNames[t]) + (ky->minor() ? "m" : "")
                                                    : juce::String(juce::CharPointer_UTF8("\xe2\x80\x94"));
                    const juce::Font fTom(juce::FontOptions(textH, juce::Font::bold));
                    const juce::Font fNota(juce::FontOptions(textH * 0.8f));
                    const int ty = wy + 2;
                    const int tomW = static_cast<int>(std::ceil(juce::GlyphArrangement::getStringWidth(fTom, tom)));
                    g.setFont(fTom);
                    g.setColour(t >= 0 ? traco : T.textSecondary);
                    g.drawText(tom, wx + 4, ty, std::min(tomW + 2, dw - 6), static_cast<int>(textH) + 2,
                               juce::Justification::centredLeft, false);
                    if (now >= 0) {
                        g.setFont(fNota);
                        g.setColour(T.textPrimary);
                        g.drawText(juce::String(juce::CharPointer_UTF8("\xc2\xb7 ")) + kNames[now],
                                   wx + 4 + tomW + 6, ty, std::max(0, dw - tomW - 14),
                                   static_cast<int>(textH) + 2, juce::Justification::centredLeft, true);
                    }
                    // o histograma
                    const float top = static_cast<float>(ty) + textH + 6.0f;
                    const float bot = static_cast<float>(wy + dh) - 7.0f;
                    const float bw = ww / 12.0f;
                    if (bot - top > 4.0f) {
                        for (int k = 0; k < 12; ++k) {
                            const float bx = x0 + bw * static_cast<float>(k) + 1.0f;
                            const float bwk = std::max(1.0f, bw - 2.0f);
                            const float bh = (bot - top) * h[static_cast<std::size_t>(k)] / mx;
                            g.setColour(k == t ? traco : T.textSecondary.withAlpha(0.55f));
                            g.fillRect(bx, bot - bh, bwk, bh);
                            if (k == now) {   // a nota atual: contorno na altura toda
                                g.setColour(T.textPrimary);
                                g.drawRect(juce::Rectangle<float>(bx - 0.5f, top, bwk + 1.0f, bot - top), 1.2f);
                            }
                        }
                    }
                    g.setColour(traco.withAlpha(0.8f));
                    g.fillRect(x0, bot + 2.0f, ww * ky->certainty(), 2.0f);
                }
                dlabel.clear();
            } else if (mtype == "COHERENCE") {
                // As 12 classes de altura da janela (barras), a ORDEM (linha
                // clara) e a PRESSÃO (linha de destaque) rolando no tempo; um
                // clarão vertical em cada COLAPSO.
                const std::size_t nL = rasgo::ui::kLaneLen;
                const auto* co = dynamic_cast<const rasgo::modular::Coherence*>(&node);
                const float x0 = static_cast<float>(wx + 2), ww = static_cast<float>(dw - 4);
                const float hTop = static_cast<float>(wy + 2);
                const float hBot = static_cast<float>(wy) + static_cast<float>(dh) * 0.48f;
                if (co) {
                    const auto h = co->histogram();
                    int mx = 1;
                    for (const int v : h) mx = std::max(mx, v);
                    const float bw = ww / 12.0f;
                    g.setColour(traco.withAlpha(0.75f));
                    for (int k = 0; k < 12; ++k) {
                        const float bh = (hBot - hTop) * static_cast<float>(h[static_cast<std::size_t>(k)])
                                       / static_cast<float>(mx);
                        g.fillRect(x0 + bw * static_cast<float>(k) + 1.0f, hBot - bh,
                                   std::max(1.0f, bw - 2.0f), bh);
                    }
                }
                const float lTop = static_cast<float>(wy) + static_cast<float>(dh) * 0.55f;
                const float lBot = static_cast<float>(wy + dh - 3);
                auto lx = [&](std::size_t k) { return x0 + ww * static_cast<float>(k) / static_cast<float>(nL - 1); };
                auto ly = [&](float v) { return lBot - (lBot - lTop) * juce::jlimit(0.0f, 1.0f, v); };
                for (std::size_t k = 0; k < nL; ++k)
                    if (sc.lane(2, k) > 0.5f) {
                        g.setColour(T.warning.withAlpha(0.8f));
                        g.drawVerticalLine(static_cast<int>(lx(k)), lTop, lBot);
                    }
                for (int lane = 0; lane < 2; ++lane) {
                    juce::Path path;
                    for (std::size_t k = 0; k < nL; ++k) {
                        const float px = lx(k), py = ly(sc.lane(static_cast<std::size_t>(lane), k));
                        if (k == 0) path.startNewSubPath(px, py); else path.lineTo(px, py);
                    }
                    g.setColour(lane == 0 ? T.textPrimary : traco);
                    g.strokePath(path, juce::PathStrokeType(lane == 0 ? 1.2f : 1.6f));
                }
                dlabel.clear();
            } else if (mtype == "MIXER") {
                // PALCO: o tempo desce; cada canal deixa o rastro do seu
                // lugar (esquerda–direita); embaixo, o agora — o ponto cresce
                // com o peso — e o traço do centro de gravidade (o móbile).
                // (5/12/2026, autor: "preciso de uma referência da direção
                // em que canal está tocando") a escala inteira do PAN, −1..+1
                // — com as entradas P1–P4 (o PENDULUM) o canal passa do teto
                // 0,55 do palco automático —, as bordas E/D e o número de
                // cada canal sobre o ponto (era sem texto, 10/11)
                const std::size_t nL = rasgo::ui::kLaneLen;
                const float x0 = static_cast<float>(wx + 8), ww = static_cast<float>(dw - 16);
                auto px = [&](float p) { return x0 + (juce::jlimit(-1.0f, 1.0f, p) * 0.5f + 0.5f) * ww; };
                const float top = static_cast<float>(wy + 2), bot = static_cast<float>(wy + dh - 6);
                g.setColour(T.line);
                g.drawVerticalLine(static_cast<int>(px(0.0f)), top, bot + 4.0f);
                g.setFont(juce::FontOptions(8.0f));
                g.setColour(T.textSecondary);
                g.drawText(u8(rasgo::panel::tr(rasgo::panel::strings::stageLeft, lang_)),
                           wx + 2, wy + 2, 10, 9, juce::Justification::topLeft, false);
                g.drawText(u8(rasgo::panel::tr(rasgo::panel::strings::stageRight, lang_)),
                           wx + dw - 12, wy + 2, 10, 9, juce::Justification::topRight, false);
                const juce::Colour cols[4] = {T.textPrimary, traco, T.warning, T.textSecondary};
                const auto* mx = dynamic_cast<const rasgo::modular::Mixer*>(&node);
                for (int c = 0; c < 4; ++c) {
                    const float wgt = mx ? mx->stageWeight(c) : 0.0f;
                    if (wgt <= 0.0f) continue;
                    juce::Path path;
                    for (std::size_t k = 0; k < nL; ++k) {
                        const float y = top + (bot - top) * static_cast<float>(k) / static_cast<float>(nL - 1);
                        const float xx = px(sc.lane(static_cast<std::size_t>(c), k));
                        if (k == 0) path.startNewSubPath(xx, y); else path.lineTo(xx, y);
                    }
                    g.setColour(cols[c].withAlpha(0.6f));
                    g.strokePath(path, juce::PathStrokeType(1.0f));
                    const float r = 1.5f + 3.5f * juce::jlimit(0.0f, 1.0f, wgt);
                    const float xx = px(sc.lane(static_cast<std::size_t>(c), nL - 1));
                    g.setColour(cols[c]);
                    g.fillEllipse(xx - r, bot - r, 2 * r, 2 * r);
                    g.drawText(juce::String(c + 1), juce::roundToInt(xx) - 5, juce::roundToInt(bot - r) - 10,
                               10, 9, juce::Justification::centredBottom, false);
                }
                if (mx && node.parameterValue("stage") >= 0.5f) {
                    const float cx = px(mx->stageCentre());
                    g.setColour(traco);
                    g.drawLine(cx - 4.0f, bot + 4.0f, cx + 4.0f, bot + 4.0f, 1.5f);
                    g.drawLine(cx, bot + 1.0f, cx, bot + 4.0f, 1.5f);
                }
                // sem texto: o desenho basta (pedido do autor, 10/11)
                dlabel.clear();
            } else if (mtype == "PENDULUM") {
                // o pêndulo agora (as duas hastes) e o rastro da ponta de baixo
                const std::size_t nL = rasgo::ui::kLaneLen;
                const float cx = static_cast<float>(wx) + static_cast<float>(dw) * 0.5f;
                const float cy = static_cast<float>(wy) + static_cast<float>(dh) * 0.5f;
                const float r = static_cast<float>(dh) * 0.48f;
                juce::Path trail;
                for (std::size_t k = 0; k < nL; ++k) {
                    const float px = cx + sc.lane(2, k) * r, py = cy - sc.lane(3, k) * r;
                    if (k == 0) trail.startNewSubPath(px, py); else trail.lineTo(px, py);
                }
                g.setColour(traco.withAlpha(0.5f));
                g.strokePath(trail, juce::PathStrokeType(1.0f));
                const float x1 = cx + sc.lane(0, nL - 1) * r, y1 = cy - sc.lane(1, nL - 1) * r;
                const float x2 = cx + sc.lane(2, nL - 1) * r, y2 = cy - sc.lane(3, nL - 1) * r;
                g.setColour(T.textPrimary);
                g.drawLine(cx, cy, x1, y1, 1.5f);
                g.drawLine(x1, y1, x2, y2, 1.5f);
                g.setColour(traco);
                g.fillEllipse(x2 - 2.5f, y2 - 2.5f, 5.0f, 5.0f);
                dlabel.clear();
            } else if (mtype == "BOUNCE") {
                // a altura de cada bola rolando, o chão embaixo
                const std::size_t nL = rasgo::ui::kLaneLen;
                const int balls = std::clamp(static_cast<int>(std::lround(sc.lane(3, nL - 1))), 1, 3);
                g.setColour(T.line);
                g.drawHorizontalLine(wy + dh - 2, static_cast<float>(wx + 1), static_cast<float>(wx + dw - 1));
                const juce::Colour cols[3] = {traco, T.textPrimary, T.warning};
                for (int b = 0; b < balls; ++b) {
                    juce::Path path;
                    for (std::size_t k = 0; k < nL; ++k) {
                        const float px = static_cast<float>(wx + 1)
                            + static_cast<float>(k * static_cast<std::size_t>(dw - 2)) / static_cast<float>(nL - 1);
                        const float py = static_cast<float>(wy + dh - 2)
                            - juce::jlimit(0.0f, 1.0f, sc.lane(static_cast<std::size_t>(b), k)) * static_cast<float>(dh - 4);
                        if (k == 0) path.startNewSubPath(px, py); else path.lineTo(px, py);
                    }
                    g.setColour(cols[b]);
                    g.strokePath(path, juce::PathStrokeType(1.2f));
                }
                dlabel.clear();
            } else if (mtype == "ARP" || mtype == "MARKOV") {
                // As notas rolando: a altura (lane 0) em degraus, escalada
                // pela faixa da janela (no mínimo uma oitava); com gate
                // aberto o traço é grosso e na cor de destaque.
                const std::size_t nL = rasgo::ui::kLaneLen;
                float lo = sc.lane(0, 0), hi = lo;
                for (std::size_t k = 1; k < nL; ++k) {
                    lo = std::min(lo, sc.lane(0, k));
                    hi = std::max(hi, sc.lane(0, k));
                }
                if (!std::isfinite(lo) || !std::isfinite(hi)) { lo = 0.0f; hi = 1.0f; }
                const float mid = 0.5f * (lo + hi);
                const float span = std::max(1.0f, hi - lo);
                const auto px = [&](std::size_t k) {
                    return static_cast<float>(wx + 1)
                        + static_cast<float>(k * static_cast<std::size_t>(dw - 2)) / static_cast<float>(nL - 1);
                };
                const auto py = [&](std::size_t k) {
                    const float d = juce::jlimit(-0.5f, 0.5f, (sc.lane(0, k) - mid) / span);
                    return static_cast<float>(wy) + static_cast<float>(dh) * (0.5f - 0.84f * d);
                };
                for (std::size_t k = 0; k + 1 < nL; ++k) {
                    const bool on = sc.lane(1, k) >= 0.5f;
                    g.setColour(on ? traco : T.line);
                    g.drawLine(px(k), py(k), px(k + 1), py(k), on ? 2.0f : 1.0f);
                    if (std::fabs(py(k + 1) - py(k)) > 0.5f) {
                        g.setColour(T.line);
                        g.drawLine(px(k + 1), py(k), px(k + 1), py(k + 1), 1.0f);
                    }
                }
                dlabel = mtype == "MARKOV" ? "markov" : "arp";
            } else if (mtype == "PHRASE") {
                const int length = std::max(2, static_cast<int>(std::lround(node.parameterValue("length"))));
                const int step = 1 + static_cast<int>(std::lround(
                    sc.lane(3, rasgo::ui::kLaneLen - 1) * static_cast<float>(length - 1)));
                const float span = std::max(1.0f, node.parameterValue("span") / 12.0f);
                const float current = sc.lane(0, rasgo::ui::kLaneLen - 1);
                juce::Path path;
                for (std::size_t k = 0; k < rasgo::ui::kLaneLen; ++k) {
                    const float px = static_cast<float>(wx + 1)
                        + static_cast<float>(k * static_cast<std::size_t>(dw - 2)) / (rasgo::ui::kLaneLen - 1);
                    const float delta = juce::jlimit(-1.0f, 1.0f, (sc.lane(0, k) - current) / span);
                    const float py = static_cast<float>(wy) + static_cast<float>(dh) * (0.5f - 0.42f * delta);
                    if (k == 0) path.startNewSubPath(px, py); else path.lineTo(px, py);
                }
                g.setColour(traco);
                g.strokePath(path, juce::PathStrokeType(1.5f));
                dlabel = juce::String(step) + "/" + juce::String(length);
            } else if (mtype == "TRIGSEQ") {
                // 4 lanes de gate (t1–t4) rolando — piano-roll
                dlabel = "t1-t4";
                const int nL = static_cast<int>(rasgo::ui::kLaneLen);
                const int lh = std::max(2, (dh - 2) / 4);
                const int cellw = std::max(1, (dw - 2) / nL);
                for (int L = 0; L < 4; ++L) {
                    const int ly = wy + 1 + L * lh;
                    g.setColour(T.line);
                    g.drawHorizontalLine(ly + lh - 1, static_cast<float>(wx + 1),
                                         static_cast<float>(wx + dw - 2));
                    g.setColour(traco);
                    for (int k = 0; k < nL; ++k) {
                        if (sc.lane(static_cast<std::size_t>(L),
                                    static_cast<std::size_t>(k)) < 0.5f) continue;
                        g.fillRect(wx + 1 + k * (dw - 2) / nL, ly + 1,
                                   cellw, lh - 2);
                    }
                }

            } else if (scopeView_[m.id] == 1) {
                // espectro: banco Goertzel log de 24 bandas
                dlabel = "spec";
                constexpr int nb = 24;
                float mag[nb];
                rasgo::ui::scopeSpectrum(sc, mag, nb,
                                         rasgo::ui::kLegacySpectrumRateHz);
                float mmax = 1.0e-6f;
                for (int b = 0; b < nb; ++b) mmax = std::max(mmax, mag[b]);
                const int bw = std::max(1, (dw - 2) / nb);
                g.setColour(traco);
                for (int b = 0; b < nb; ++b) {
                    const float db = 20.0f * std::log10(mag[b] / mmax + 1.0e-6f);
                    const float t = juce::jlimit(0.0f, 1.0f, 1.0f + db / 54.0f);
                    const int hh = static_cast<int>(t * (dh - 3));
                    if (hh > 0)
                        g.fillRect(wx + 1 + b * bw, wy + dh - 1 - hh,
                                   std::max(1, bw - 1), hh);
                }

            } else {
                // onda (padrão) — osciloscópio da saída 0, normalizado
                const float norm = 0.92f / std::max(sc.peak(), 1.0e-4f);
                const int n = static_cast<int>(sc.buf.size());
                g.setColour(T.line);
                g.drawHorizontalLine(wy + dh / 2, static_cast<float>(wx + 1),
                                     static_cast<float>(wx + dw - 1));
                juce::Path p;
                for (int k = 0; k < n; ++k) {
                    const float v = sc.at(static_cast<std::size_t>(k)) * norm;
                    const float px = static_cast<float>(
                        wx + 1 + k * (dw - 2) / std::max(1, n - 1));
                    const float py = static_cast<float>(wy + dh / 2)
                        - v * static_cast<float>(dh / 2 - 1);
                    if (k == 0) p.startNewSubPath(px, py);
                    else        p.lineTo(px, py);
                }
                g.setColour(traco);
                g.strokePath(p, juce::PathStrokeType(1.0f));
            }
        }

        if (mtype == "QUANTIZER" && node.parameterValue("scale") > 12.5f) {
            // BANCO: o nome da escala no visor (o banco é imutável: leitura livre)
            const auto* e = rasgo::escalas::BancoEscalas::instancia().procura(
                static_cast<std::uint32_t>(std::lround(node.parameterValue("bank"))));
            dlabel = e ? u8(e->nome) : u8(rasgo::panel::tr(rasgo::panel::strings::scaleBankEmpty, lang_));
        }
        g.setColour(T.textSecondary);
        g.setFont(juce::FontOptions(9.0f));
        g.drawText(dlabel, wx + 3, wy + dh - 12, dw - 6, 11,
                   juce::Justification::bottomLeft, false);
    }

    Rack& rack_;
    std::vector<ModBox> mods_;
    std::vector<JackScreen> jacks_;
    struct Pan { bool active = false; int startY = 0, startView = 0; };
    Pan pan_;
    ModDrag mdrag_;
    juce::Point<int> downAt_;
    int pendingInspect_ = -1;   // clique-ou-arrasto ainda indeciso
    int hoverCable_ = -1;       // cabo sob o mouse (índice no `cableSnap`)
    bool inspectEnvDone_ = false;   // ver `RASGO_INSPECIONAR` em `paintInspector`
    std::chrono::steady_clock::time_point lastReorder_{};
    std::string palHover_;
    bool silenced_ = false;
    std::string spawnType_;
    juce::Point<int> spawnAt_;
    std::vector<CableHit> cableHits_;
    std::vector<InspHit> inspHits_;
    Inspector insp_;
    CableSlider cslide_;
    bool picking_ = false;                   // escolhendo companion
    rasgo::panel::Lang lang_ = rasgo::panel::Lang::pt;
    std::set<std::size_t> pending_;   // à vista por exceção
    std::map<std::size_t, int> scopeView_;   // SCOPE: 0 = onda, 1 = espectro
    std::map<std::size_t, std::chrono::steady_clock::time_point> clipSeen_;
    Drag drag_;
    CableDrag cdrag_;
    juce::Point<int> mouse_;
    float scale_ = 2.0f;
    float zoom_ = 1.0f;
    bool outputOnly_ = false;
    int modH_ = 0;
    int contentH_ = 0;
    int viewportW_ = 1000, viewportH_ = 600;
};

// ---- faixa de crédito --------------------------------------------------
// Padrão da família RASGO (cf. Antitotem, Rasgo Synth). No Modular ela vai
// na faixa acima da 1ª fileira de módulos, alinhada à direita, com o ano na
// frase e o carimbo de build ao fim — não no rodapé.
// ---- o navegador do banco de escalas (QUANTIZER, SCALE = BANCO) -------
// `dossies/PROPOSTA_banco_de_escalas.md`, opção A (23/11/2026). Clicar no
// visor do QUANTIZER abre: famílias à esquerda, escalas à direita, busca
// por nome ou família, os graus em cents, o período, a fonte citada e a
// régua dos graus. Clicar numa escala liga o BANCO com ela. Só leitura do
// banco (imutável depois de lido); nada aqui toca o áudio diretamente.
class ScaleBrowser : public juce::Component, private juce::TextEditor::Listener {
public:
    std::function<void(std::uint32_t)> onPick;
    std::function<void()> onClose;

    ScaleBrowser() {
        search_.setFont(juce::FontOptions(13.0f));
        search_.setColour(juce::TextEditor::backgroundColourId, T.recessed);
        search_.setColour(juce::TextEditor::textColourId, T.textPrimary);
        search_.setColour(juce::TextEditor::outlineColourId, T.line);
        search_.setColour(juce::TextEditor::focusedOutlineColourId, T.accent);
        search_.addListener(this);
        addAndMakeVisible(search_);
        const auto& b = rasgo::escalas::BancoEscalas::instancia();
        for (const auto& f : b.familias()) {
            int n = 0;
            for (const auto& e : b.escalas()) if (e.familia == f) ++n;
            counts_.push_back(n);
        }
    }

    void open(const std::uint32_t current, const rasgo::panel::Lang l) {
        lang_ = l;
        const auto& b = rasgo::escalas::BancoEscalas::instancia();
        sel_ = b.procura(current);
        fam_ = 0;
        if (sel_ != nullptr)
            for (std::size_t i = 0; i < b.familias().size(); ++i)
                if (b.familias()[i] == sel_->familia) fam_ = static_cast<int>(i);
        search_.setText({}, false);
        search_.setTextToShowWhenEmpty(str(rasgo::panel::strings::scaleBankSearch), T.textSecondary);
        famScroll_ = std::max(0, fam_ - 4);
        refilter();
        setVisible(true);
        toFront(true);
        search_.grabKeyboardFocus();
    }
    void close() {
        if (!isVisible()) return;
        setVisible(false);
        if (onClose) onClose();
    }

    void resized() override {
        const int w = std::min(820, getWidth() - 40), h = std::min(600, getHeight() - 40);
        card_ = juce::Rectangle<int>(w, std::max(200, h)).withCentre(getLocalBounds().getCentre());
        search_.setBounds(card_.getX() + 16, card_.getY() + 44, card_.getWidth() - 32, 26);
        const int listTop = card_.getY() + 82, listBottom = card_.getBottom() - 150;
        famBox_ = {card_.getX() + 12, listTop, card_.getWidth() * 2 / 5 - 12, std::max(40, listBottom - listTop)};
        scBox_ = {famBox_.getRight() + 10, listTop, card_.getRight() - 12 - famBox_.getRight() - 10, famBox_.getHeight()};
        closeBtn_ = {card_.getRight() - 30, card_.getY() + 8, 22, 22};
    }

    void paint(juce::Graphics& g) override {
        g.fillAll(juce::Colours::black.withAlpha(0.55f));
        g.setColour(T.surface);
        g.fillRect(card_);
        g.setColour(T.line);
        g.drawRect(card_, 2);
        g.setColour(T.textPrimary);
        g.setFont(juce::FontOptions(16.0f, juce::Font::bold));
        g.drawText(str(rasgo::panel::strings::scaleBankTitle), card_.getX() + 16, card_.getY() + 10,
                   card_.getWidth() - 60, 24, juce::Justification::centredLeft);
        g.drawText(u8("\xc3\x97"), closeBtn_, juce::Justification::centred);   // ×

        const auto& b = rasgo::escalas::BancoEscalas::instancia();
        g.setFont(juce::FontOptions(13.0f));
        // famílias (com a busca ativa, a lista da direita é o resultado)
        const bool searching = search_.getText().isNotEmpty();
        for (int r = 0; r < rows(); ++r) {
            const int i = famScroll_ + r;
            if (i >= static_cast<int>(b.familias().size())) break;
            const auto row = rowRect(famBox_, r);
            const bool on = !searching && i == fam_;
            if (on) { g.setColour(T.accent.withAlpha(0.18f)); g.fillRect(row); }
            g.setColour(on ? T.accent : T.textPrimary);
            g.drawText(u8(b.familias()[static_cast<std::size_t>(i)]) + "  (" + juce::String(counts_[static_cast<std::size_t>(i)]) + ")",
                       row.reduced(6, 0), juce::Justification::centredLeft, true);
        }
        g.setColour(T.line);
        g.drawVerticalLine(famBox_.getRight() + 4, static_cast<float>(famBox_.getY()),
                           static_cast<float>(famBox_.getBottom()));
        for (int r = 0; r < rows(); ++r) {
            const int i = scScroll_ + r;
            if (i >= static_cast<int>(list_.size())) break;
            const auto* e = list_[static_cast<std::size_t>(i)];
            const auto row = rowRect(scBox_, r);
            const bool on = e == sel_;
            if (on) { g.setColour(T.accent.withAlpha(0.18f)); g.fillRect(row); }
            g.setColour(on ? T.accent : T.textPrimary);
            juce::String t = u8(e->nome) + "  \xc2\xb7 " + juce::String(static_cast<int>(e->graus.size()));
            g.drawText(juce::String::fromUTF8(t.toRawUTF8()), row.reduced(6, 0), juce::Justification::centredLeft, true);
        }
        if (list_.size() > static_cast<std::size_t>(rows())) {
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(11.0f));
            g.drawText(juce::String(scScroll_ + 1) + "–" + juce::String(std::min<int>(scScroll_ + rows(), static_cast<int>(list_.size())))
                       + " / " + juce::String(static_cast<int>(list_.size())),
                       scBox_.getX(), scBox_.getBottom() + 2, scBox_.getWidth() - 6, 14, juce::Justification::centredRight);
        }

        // a escala escolhida: graus, período, fonte, régua
        const int y0 = card_.getBottom() - 132;
        g.setColour(T.line);
        g.drawHorizontalLine(y0, static_cast<float>(card_.getX() + 12), static_cast<float>(card_.getRight() - 12));
        const juce::Rectangle<int> info(card_.getX() + 16, y0 + 8, card_.getWidth() - 32, 116);
        if (sel_ != nullptr) {
            juce::String deg;
            for (float c : sel_->graus) deg << juce::String(c, c == std::floor(c) ? 0 : 1) << "  ";
            g.setColour(T.textPrimary);
            g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
            g.drawText(u8(sel_->nome), info.getX(), info.getY(), info.getWidth(), 18, juce::Justification::centredLeft, true);
            g.setFont(juce::FontOptions(12.0f));
            g.drawText(str(rasgo::panel::strings::scaleBankDegrees) + ": " + deg.trim()
                       + "   \xc2\xb7  " + str(rasgo::panel::strings::scaleBankPeriod) + " "
                       + juce::String(sel_->periodo, sel_->periodo == std::floor(sel_->periodo) ? 0 : 1),
                       info.getX(), info.getY() + 20, info.getWidth(), 16, juce::Justification::centredLeft, true);
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(11.0f));
            g.drawFittedText(str(rasgo::panel::strings::scaleBankSource) + ": " + u8(sel_->fonte),
                             info.getX(), info.getY() + 38, info.getWidth(), 28, juce::Justification::topLeft, 2, 0.9f);
            const juce::Rectangle<int> ruler(info.getX(), info.getY() + 70, info.getWidth(), 20);
            g.setColour(T.recessed);
            g.fillRect(ruler);
            g.setColour(T.accent);
            for (float c : sel_->graus) {
                const float x = static_cast<float>(ruler.getX() + 2)
                    + (c / sel_->periodo) * static_cast<float>(ruler.getWidth() - 4);
                g.drawLine(x, static_cast<float>(ruler.getY() + 2), x, static_cast<float>(ruler.getBottom() - 2), 2.0f);
            }
        }
        g.setColour(T.textSecondary);
        g.setFont(juce::FontOptions(11.0f));
        g.drawText(str(rasgo::panel::strings::scaleBankHint), info.getX(), info.getBottom() - 16,
                   info.getWidth(), 14, juce::Justification::centredLeft, true);
    }

    void mouseDown(const juce::MouseEvent& e) override {
        const auto p = e.getPosition();
        if (!card_.contains(p) || closeBtn_.contains(p)) { close(); return; }
        const auto& b = rasgo::escalas::BancoEscalas::instancia();
        if (famBox_.contains(p)) {
            const int i = famScroll_ + (p.y - famBox_.getY()) / kRow;
            if (i < static_cast<int>(b.familias().size())) {
                fam_ = i;
                search_.setText({}, false);
                refilter();
                repaint();
            }
            return;
        }
        if (scBox_.contains(p)) {
            const int i = scScroll_ + (p.y - scBox_.getY()) / kRow;
            if (i < static_cast<int>(list_.size())) {
                sel_ = list_[static_cast<std::size_t>(i)];
                if (onPick) onPick(sel_->id);
                repaint();
            }
        }
    }
    void mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& w) override {
        const int step = w.deltaY > 0 ? -3 : 3;
        const auto& b = rasgo::escalas::BancoEscalas::instancia();
        if (famBox_.contains(e.getPosition()))
            famScroll_ = juce::jlimit(0, std::max(0, static_cast<int>(b.familias().size()) - rows()), famScroll_ + step);
        else
            scScroll_ = juce::jlimit(0, std::max(0, static_cast<int>(list_.size()) - rows()), scScroll_ + step);
        repaint();
    }
    bool keyPressed(const juce::KeyPress& k) override {
        if (k == juce::KeyPress::escapeKey) { close(); return true; }
        return false;
    }

private:
    static constexpr int kRow = 22;
    int rows() const { return std::max(1, famBox_.getHeight() / kRow); }
    static juce::Rectangle<int> rowRect(const juce::Rectangle<int>& box, const int r) {
        return {box.getX(), box.getY() + r * kRow, box.getWidth(), kRow};
    }
    juce::String str(const rasgo::panel::L4& s) const { return u8(rasgo::panel::tr(s, lang_)); }
    void textEditorTextChanged(juce::TextEditor&) override { refilter(); repaint(); }
    void textEditorEscapeKeyPressed(juce::TextEditor&) override { close(); }
    void refilter() {
        const auto& b = rasgo::escalas::BancoEscalas::instancia();
        list_.clear();
        const juce::String q = search_.getText().trim().toLowerCase();
        for (const auto& e : b.escalas()) {
            if (q.isNotEmpty()) {
                if (u8(e.nome).toLowerCase().contains(q) || u8(e.familia).toLowerCase().contains(q))
                    list_.push_back(&e);
            } else if (fam_ < static_cast<int>(b.familias().size())
                       && e.familia == b.familias()[static_cast<std::size_t>(fam_)]) {
                list_.push_back(&e);
            }
        }
        scScroll_ = 0;
        for (std::size_t i = 0; i < list_.size(); ++i)
            if (list_[i] == sel_) scScroll_ = std::max(0, static_cast<int>(i) - 3);
    }

    juce::TextEditor search_;
    rasgo::panel::Lang lang_{};
    std::vector<int> counts_;
    std::vector<const rasgo::escalas::Escala*> list_;
    const rasgo::escalas::Escala* sel_ = nullptr;
    int fam_ = 0, famScroll_ = 0, scScroll_ = 0;
    juce::Rectangle<int> card_, famBox_, scBox_, closeBtn_;
};

class CreditsStrip : public juce::Component {
public:
    static constexpr int kHeight = 16;
    CreditsStrip() { setOpaque(true); setInterceptsMouseClicks(false, false); }
    void setLanguage(rasgo::panel::Lang l) { lang_ = l; repaint(); }
    void paint(juce::Graphics& g) override {
        g.fillAll(T.bg);
        g.setColour(T.textSecondary);
        g.setFont(juce::FontOptions(10.0f));
        g.drawText(u8(rasgo::panel::tr(rasgo::panel::strings::footerCredit,
                                       lang_))
                       + u8(RASGO_MODULAR_BUILD),
                   0, 0, getWidth() - 10, kHeight,
                   juce::Justification::centredRight, false);
    }
private:
    rasgo::panel::Lang lang_ = rasgo::panel::Lang::pt;
};

// ---- overlays TUTORIAL e SOBRE -----------------------------------------
// Véu escuro sobre o rack (os módulos continuam à vista) e um cartão
// centrado. Qualquer clique ou [Esc] fecha — igual ao painel X11. O
// tutorial é rolável; o SOBRE cabe num cartão baixo.
class OverlayView : public juce::Component {
public:
    enum class Mode { none, tutorial, about };

    // Tamanhos de texto dos overlays. 10 px servia pra rótulo de painel,
    // não pra LEITURA CORRIDA — tutorial e SOBRE são textos que a pessoa
    // lê de fato, e ficavam pequenos demais (relato do autor).
    static constexpr float kBodyPt  = 13.0f;
    static constexpr float kCardPt  = 14.0f;
    static constexpr float kTitlePt = 16.0f;

    OverlayView() { setWantsKeyboardFocus(false); }

    void show(Mode m, rasgo::panel::Lang l) {
        mode_ = m; lang_ = l; scroll_ = 0;
        setVisible(m != Mode::none);
        repaint();
    }
    void close() { mode_ = Mode::none; setVisible(false); }
    Mode mode() const { return mode_; }
    void scrollBy(int dy) {
        scroll_ = juce::jlimit(0, std::max(0, contentH_ - viewH_), scroll_ + dy);
        repaint();
    }
    void scrollTo(int y) { scroll_ = y; scrollBy(0); }

    void paint(juce::Graphics& g) override {
        g.fillAll(T.bg.withAlpha(0.82f));       // véu
        const int cw = std::min(820, getWidth() - 60);
        const int chh = std::min(getHeight() - 60,
                                 mode_ == Mode::tutorial ? getHeight() - 60 : 330);
        const int cx = (getWidth() - cw) / 2, cy = (getHeight() - chh) / 2;
        const juce::Rectangle<int> card(cx, cy, cw, chh);
        card_ = card;
        track_ = {};
        thumb_ = {};
        link_ = {};
        g.setColour(T.surface);
        g.fillRect(card);
        g.setColour(kPrata);
        g.drawRect(card, 1);

        namespace S = rasgo::panel::strings;
        // FECHAR: clique nele, fora do cartão ou [Esc] fecha
        {
            g.setFont(juce::FontOptions(11.0f));
            const juce::String cl = str(S::close);
            const int w = juce::roundToInt(juce::GlyphArrangement::getStringWidth(
                              g.getCurrentFont(), cl)) + 14;
            closeBtn_ = {cx + cw - w - 12, cy + 10, w, 20};
            g.setColour(T.line);
            g.drawRect(cx + cw - w - 12, cy + 10, w, 20, 1);
            g.setColour(T.textSecondary);
            g.drawText(cl, cx + cw - w - 12, cy + 10, w, 20,
                       juce::Justification::centred, false);
        }

        const int px = cx + 24, wrapW = cw - 56;
        const int top = cy + 30;

        if (mode_ == Mode::tutorial) {
            g.setColour(kPrata);
            g.setFont(juce::FontOptions(kTitlePt));
            g.drawText(str(S::tutTitle), px, top, wrapW, 18,
                       juce::Justification::topLeft, false);
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(kBodyPt));
            g.drawText(str(S::tutSubtitle), px, top + 20, wrapW, 17,
                       juce::Justification::topLeft, false);

            const int viewTop = top + 42;
            viewH_ = cy + chh - 16 - viewTop;
            // DESEMPENHO (relato do autor, 3 out. 2026: rolagem lenta e
            // FECHAR demorando). O conteúdo era diagramado e desenhado do
            // zero a cada quadro — 14 cartões de texto — e o rack por baixo
            // seguia repintando a 30 fps. Agora o conteúdo vira uma IMAGEM,
            // refeita só quando mudam idioma, largura ou escala da tela;
            // rolar é deslocar a imagem. O link é desenhado ao vivo por
            // cima (o destaque do mouse não refaz a imagem). E o timer não
            // repinta o rack enquanto o tutorial o cobre.
            const int readW = std::min(wrapW, 640);
            const float sc = std::max(1.0f,
                g.getInternalContext().getPhysicalPixelScaleFactor());
            if (cache_.isNull() || cacheW_ != readW || cacheLang_ != lang_
                || cacheSc_ != sc) {
                int ly = 0, lw = 0;
                const int h = layoutCards(nullptr, readW, ly, lw);
                cache_ = juce::Image(juce::Image::ARGB,
                                     std::max(1, juce::roundToInt(readW * sc)),
                                     std::max(1, juce::roundToInt(h * sc)), true,
                                     juce::SoftwareImageType());
                {
                    juce::Graphics ig(cache_);
                    ig.addTransform(juce::AffineTransform::scale(sc));
                    layoutCards(&ig, readW, ly, lw);
                }
                cacheW_ = readW; cacheLang_ = lang_; cacheSc_ = sc;
                cacheH_ = h; linkY_ = ly; linkW_ = lw;
            }
            contentH_ = cacheH_;
            scroll_ = juce::jlimit(0, std::max(0, contentH_ - viewH_), scroll_);
            const juce::Rectangle<int> view(cx + 1, viewTop, cw - 2, viewH_);
            const int oy = viewTop + 4 - scroll_;
            g.saveState();
            g.reduceClipRegion(view);
            g.drawImage(cache_, px, oy, readW, cacheH_,
                        0, 0, cache_.getWidth(), cache_.getHeight());
            // o link do guia, ao vivo
            g.setFont(juce::FontOptions(kBodyPt));
            g.setColour(linkHover_ ? T.textPrimary : kPrata);
            g.drawText(str(S::guideUrl), px, oy + linkY_, linkW_, 18,
                       juce::Justification::topLeft, true);
            g.drawHorizontalLine(oy + linkY_ + 16, static_cast<float>(px),
                                 static_cast<float>(px + linkW_));
            link_ = juce::Rectangle<int>(px, oy + linkY_, linkW_, 18)
                        .getIntersection(view);
            g.restoreState();

            // Barra de rolagem de VERDADE (relato do autor, 2 out. 2026: "a
            // barra de scroll não funciona direito"). Era só um traço de 4 px
            // desenhado — não arrastava, não tinha trilha, e como qualquer
            // clique fechava o tutorial, tentar arrastá-la FECHAVA a janela.
            // Agora: trilha visível, alvo de 14 px, polegar arrastável e
            // clique na trilha pula uma página.
            if (contentH_ > viewH_) {
                const int thH = std::max(32, viewH_ * viewH_ / contentH_);
                const int thY = viewTop
                    + (viewH_ - thH) * scroll_ / (contentH_ - viewH_);
                track_ = {cx + cw - 16, viewTop, 14, viewH_};
                thumb_ = {track_.getX(), thY, track_.getWidth(), thH};
                viewTop_ = viewTop;
                g.setColour(T.recessed);
                g.fillRect(track_.reduced(3, 0));
                g.setColour(dragging_ ? kPrata : T.line);
                g.fillRect(thumb_.reduced(3, 0));
            }
        } else {
            g.saveState();
            g.reduceClipRegion({cx + 1, cy + 1, cw - 2, chh - 2});
            int py = top;
            g.setColour(kPrata);
            g.setFont(juce::FontOptions(kTitlePt));
            g.drawText("RASGO MODULAR", px, py, wrapW, 18,
                       juce::Justification::topLeft, false);
            py += 21;
            g.setColour(T.textSecondary);
            g.setFont(juce::FontOptions(kBodyPt));
            g.drawText(u8(RASGO_MODULAR_BUILD)
                           + u8("  \xc2\xb7  ")
                           + str(rasgo::panel::strings::builtOn) + u8(" ")
                           + u8(__DATE__ " " __TIME__),
                       px, py, wrapW, 17, juce::Justification::topLeft, false);
            py += 24;
            if (onLoudness) {
                const auto lu = onLoudness();
                g.setColour(T.textSecondary);
                g.setFont(juce::FontOptions(kBodyPt));
                g.drawText(u8("LUFS   M ") + lufsText(lu.m)
                               + u8("   S ") + lufsText(lu.s)
                               + u8("   I ") + lufsText(lu.i)
                               + u8("   (BS.1770-4)"),
                           px, py, wrapW, 17,
                           juce::Justification::topLeft, false);
                py += 19;

                // FORMATO REAL da saída, não o presumido. O app adota a
                // taxa do dispositivo em vez de impor uma; sem esta linha
                // a única forma de saber em que taxa se está tocando era
                // ler o código.
                // "blocos perdidos" em cor de aviso quando há algum: é o
                // sinal de que a interface está atropelando o áudio, e a
                // causa provável de estalo. Zero é o esperado.
                if (lu.starved > 0) g.setColour(T.warning);
                g.drawText(juce::String(juce::roundToInt(lu.sr)) + u8(" Hz")
                               + u8("   \xc2\xb7   REC 24 bits PCM")
                               + u8("   \xc2\xb7   ")
                               + str(S::aboutStarved) + u8(" ")
                               + juce::String((int)lu.starved),
                           px, py, wrapW, 17,
                           juce::Justification::topLeft, false);
                g.setColour(T.textSecondary);
                py += 19;

                // Distância até o alvo declarado (streaming). Os dois
                // números que importam estão aqui: o quanto falta em LU
                // para −14, e se o true-peak já passou de −1 dBTP — que é
                // o que estoura na recodificação e NÃO aparece no pico de
                // amostra. Nada disto normaliza nada; é leitura para
                // quem está ouvindo decidir.
                using LM = rasgo::modular::LoudnessMeter;
                const bool overTp = lu.tp > LM::kTargetDbtp;
                g.setColour(overTp ? T.warning : T.textSecondary);
                juce::String alvo = str(S::aboutTarget) + u8("  ")
                    + juce::String(LM::kTargetLufs, 0) + u8(" LUFS / ")
                    + juce::String(LM::kTargetDbtp, 0) + u8(" dBTP   \xc2\xb7   TP ")
                    + (lu.tp <= -119.0f ? u8("--")
                                        : juce::String(lu.tp, 1) + u8(" dBTP"));
                if (lu.i > LM::kSilence) {
                    const float d = LM::kTargetLufs - lu.i;
                    alvo += u8("   \xc2\xb7   ")
                          + juce::String(d >= 0.0f ? "+" : "")
                          + juce::String(d, 1) + u8(" LU");
                }
                g.drawText(alvo, px, py, wrapW, 17,
                           juce::Justification::topLeft, false);
                g.setColour(T.textSecondary);
                py += 26;
            }
            drawWrapped(g, str(S::aboutBody), px, py, wrapW, T.textSecondary);
            g.restoreState();
        }
    }

    // Dentro do cartão o clique NÃO fecha (era o que fazia a barra de
    // rolagem fechar o tutorial): só FECHAR, clique fora do cartão ou [Esc].
    void mouseDown(const juce::MouseEvent& e) override {
        const auto p = e.getPosition();
        if (!thumb_.isEmpty() && thumb_.contains(p)) {
            dragging_ = true;
            dragGrab_ = p.y - thumb_.getY();
            repaint();
            return;
        }
        if (!track_.isEmpty() && track_.contains(p)) {   // pula uma página
            scrollBy(p.y < thumb_.getY() ? -(viewH_ - 40) : (viewH_ - 40));
            return;
        }
        if (!link_.isEmpty() && link_.contains(p)) {
            juce::URL(str(rasgo::panel::strings::guideUrl)).launchInDefaultBrowser();
            return;
        }
        if (card_.contains(p) && !closeBtn_.contains(p)) return;
        close();
        if (onClose) onClose();
    }
    void mouseDrag(const juce::MouseEvent& e) override {
        if (!dragging_ || contentH_ <= viewH_) return;
        const int span = std::max(1, viewH_ - thumb_.getHeight());
        const int y = juce::jlimit(0, span, e.getPosition().y - dragGrab_ - viewTop_);
        scrollTo(y * (contentH_ - viewH_) / span);
    }
    void mouseUp(const juce::MouseEvent&) override {
        if (dragging_) { dragging_ = false; repaint(); }
    }
    void mouseMove(const juce::MouseEvent& e) override {
        const bool h = !link_.isEmpty() && link_.contains(e.getPosition());
        if (h != linkHover_) {
            linkHover_ = h;
            setMouseCursor(h ? juce::MouseCursor::PointingHandCursor
                             : juce::MouseCursor::NormalCursor);
            repaint();
        }
    }
    void mouseWheelMove(const juce::MouseEvent&,
                        const juce::MouseWheelDetails& w) override {
        // ~70 px por clique da roda. Era `deltaY * 60`: no Linux o JUCE
        // entrega deltaY ≈ 0,14 por clique, ou seja ~8 px — menos de uma
        // linha por clique, e a rolagem parecia não responder.
        const int step = juce::roundToInt(w.deltaY * 500.0f);
        scrollBy(-(step == 0 ? (w.deltaY > 0 ? 40 : -40) : step));
    }

    std::function<void()> onClose;
    // `tp` = true-peak em dBTP; `sr` = a taxa REAL do dispositivo, que o
    // app adota em vez de impor (foi a pergunta do autor em 21 set. 2026:
    // "a saída é 48 kHz?" — e a resposta só podia vir da tela, porque
    // depende do dispositivo).
    struct Lufs { float m, s, i, tp; double sr; unsigned starved; };
    std::function<Lufs()> onLoudness;

private:
    static juce::String lufsText(const float v) {
        return v <= rasgo::modular::LoudnessMeter::kSilence
            ? juce::String("--") : juce::String(v, 1);
    }
    juce::String str(const rasgo::panel::L4& s) const {
        return u8(rasgo::panel::tr(s, lang_));
    }
    // Os cartões do tutorial a partir de (0,0), na largura `w`. Com `g`
    // nulo só MEDE (a altura é preciso saber antes de criar a imagem).
    // Devolve a altura; `linkY`/`linkW` = onde fica o link do guia, que é
    // desenhado ao vivo no `paint`. A ordem e a diagramação (coluna de até
    // 640 px; listas " · " um item por linha; régua entre cartões) são as
    // pedidas pelo autor em 3 out. 2026.
    int layoutCards(juce::Graphics* g, const int w, int& linkY, int& linkW) const {
        namespace S = rasgo::panel::strings;
        static const rasgo::panel::L4* const cards[][2] = {
            {&S::tutWhatTitle,    &S::tutWhatBody},
            {&S::tutSeedTitle,    &S::tutSeedBody},
            {&S::tutSeedBoxTitle, &S::tutSeedBoxBody},
            {&S::tutVaryTitle,    &S::tutVaryBody},
            {&S::tutStoreTitle,   &S::tutStoreBody},
            {&S::tutRecTitle,     &S::tutRecBody},
            {&S::tutHdrTitle,     &S::tutHdrBody},
            {&S::tutCableTitle,   &S::tutCableBody},
            {&S::tutNavTitle,     &S::tutNavBody},
            {&S::tutKeysTitle,    &S::tutKeysBody},
            {&S::tutModTitle,     &S::tutModBody},
            {&S::tutScratchTitle, &S::tutScratchBody},
            {&S::tutFamTitle,     &S::tutFamBody},
            {&S::tutLearnTitle,   &S::tutLearnBody},
        };
        int py = 0;
        bool first = true;
        for (const auto& c : cards) {
            if (!first) {
                if (g) {
                    g->setColour(T.line);
                    g->drawHorizontalLine(py, 0.0f, static_cast<float>(w));
                }
                py += 14;
            }
            first = false;
            if (g) {
                g->setColour(kPrata);
                g->setFont(juce::FontOptions(kCardPt, juce::Font::bold));
                g->drawText(str(*c[0]), 0, py, w, 18,
                            juce::Justification::topLeft, false);
            }
            py += 24;
            juce::String body = str(*c[1]);
            if (body.contains(u8(" \xc2\xb7 ")))
                body = u8("\xe2\x80\xa2  ")
                     + body.replace(u8(" \xc2\xb7 "), u8("\n\xe2\x80\xa2  "));
            py += g ? drawWrapped(*g, body, 0, py, w, T.textSecondary)
                    : wrappedHeight(body, w);
            if (c[0] == &S::tutLearnTitle) {
                py += 8;
                linkY = py;
                linkW = std::min(w, juce::roundToInt(
                    juce::GlyphArrangement::getStringWidth(
                        juce::Font(juce::FontOptions(kBodyPt)), str(S::guideUrl))) + 2);
                py += 18;
            }
            py += 18;
        }
        return py;
    }
    static int wrappedHeight(const juce::String& text, const int w) {
        juce::AttributedString as;
        as.append(text, juce::FontOptions(kBodyPt), T.textSecondary);
        juce::TextLayout tl;
        tl.createLayout(as, static_cast<float>(w));
        return static_cast<int>(tl.getHeight());
    }

    // devolve a altura consumida — os corpos têm quebras de parágrafo
    static int drawWrapped(juce::Graphics& g, const juce::String& text,
                           int x, int y, int w, juce::Colour c) {
        juce::AttributedString as;
        as.append(text, juce::FontOptions(kBodyPt), c);
        juce::TextLayout tl;
        tl.createLayout(as, static_cast<float>(w));
        tl.draw(g, {static_cast<float>(x), static_cast<float>(y),
                    static_cast<float>(w), tl.getHeight()});
        return static_cast<int>(tl.getHeight());
    }

    Mode mode_ = Mode::none;
    rasgo::panel::Lang lang_ = rasgo::panel::Lang::pt;
    int scroll_ = 0, contentH_ = 0, viewH_ = 1;
    // geometria do último quadro, para o mouse (o desenho é que a calcula)
    juce::Rectangle<int> card_, closeBtn_, track_, thumb_, link_;
    // imagem do conteúdo do tutorial (ver o comentário no `paint`)
    juce::Image cache_;
    int cacheW_ = 0, cacheH_ = 0, linkY_ = 0, linkW_ = 0;
    float cacheSc_ = 0.0f;
    rasgo::panel::Lang cacheLang_ = rasgo::panel::Lang::pt;
    int viewTop_ = 0, dragGrab_ = 0;
    bool dragging_ = false, linkHover_ = false;
};

// ---- diagnóstico de arranque -------------------------------------------
// Relato do Audiofanzine (3 out. 2026): no Windows 10 o app fechava em
// 2–3 s sem mostrar a janela, e a máquina da CI não reproduz (sem placa de
// som, MIDI nem GPU). Para o próximo teste de quem tem o problema:
// `arranque.log` recebe uma linha por etapa da abertura (a última linha
// diz onde parou) e `crash.log` a pilha, se o processo cair. Os dois na
// pasta de dados do app (Windows: %APPDATA%\rasgo-modular).
namespace arranque {
inline juce::File pasta() {
    return applicationDataDir();
}
inline void marca(const char* etapa) {
    static const juce::uint32 t0 = juce::Time::getMillisecondCounter();
    static bool primeira = true;
    // o plugin tem o seu, para não apagar o diagnóstico do aplicativo
#if RASGO_PLUGIN
    auto f = pasta().getChildFile("arranque-plugin.log");
#else
    auto f = pasta().getChildFile("arranque.log");
#endif
    if (primeira) {
        primeira = false;
        f.replaceWithText(juce::String::fromUTF8(RASGO_MODULAR_BUILD) + "  "
                          + juce::SystemStats::getOperatingSystemName() + "\n");
    }
    f.appendText(juce::String(juce::Time::getMillisecondCounter() - t0) + " ms  "
                 + juce::String::fromUTF8(etapa) + "\n");
}
inline void aoCair(void*) {
    pasta().getChildFile("crash.log").replaceWithText(
        juce::String::fromUTF8(RASGO_MODULAR_BUILD) + "  "
        + juce::SystemStats::getOperatingSystemName() + "\n\n"
        + juce::SystemStats::getStackBacktrace());
}
}  // namespace arranque

// ---- áudio + janela ----------------------------------------------------
// Base de áudio. No APLICATIVO, o `AudioAppComponent` abre a placa. No
// PLUGIN (`RASGO_PLUGIN`, 20/11/2026), quem entrega o áudio é a DAW: a base
// é só Component + AudioSource, `setAudioChannels`/`shutdownAudio` não
// fazem nada e o `deviceManager` nunca abre dispositivo. O resto do
// MainComponent é o mesmo nos dois.
#if RASGO_PLUGIN
class AppAudioBase : public juce::Component, public juce::AudioSource {
public:
    void setAudioChannels(int, int) {}
    void shutdownAudio() {}
    juce::AudioDeviceManager deviceManager;
};
#else
using AppAudioBase = juce::AudioAppComponent;
#endif

#if RASGO_PLUGIN
constexpr bool kPlugin = true;
#else
constexpr bool kPlugin = false;
#endif

// pedir para fechar: no plugin não há aplicativo (quem fecha é a DAW)
inline void appQuit() {
    if (auto* app = juce::JUCEApplicationBase::getInstance())
        app->systemRequestedQuit();
}

class MainComponent : public AppAudioBase,
                      private juce::Timer,
                      private juce::MidiInputCallback {
public:
    MainComponent() {
        arranque::marca("MainComponent: início");
        // o banco de escalas (lido aqui, antes do áudio; depois é imutável)
        rasgo::escalas::BancoEscalas::ligarAoQuantizer();
        loadPrefs();
        palette_.setReadingPreferences(reading_);
        palette_.onReadingSettings = [this] { showReadingMenu(); };
        header_.onHelp = [this](HeaderBar::Act action, bool pin) {
            showHeaderHelp(action);
            if (pin) palette_.focusLearn();
        };
        arranque::marca("preferências lidas");
        rack_.build();
        arranque::marca("rack montado");
        rack_.allocScopes();
        rack_.populateMotion();
        view_ = std::make_unique<RackView>(rack_);
        viewport_.setViewedComponent(view_.get(), false);
        viewport_.setScrollBarsShown(true, false);
        addAndMakeVisible(viewport_);
        addAndMakeVisible(palette_);
        addAndMakeVisible(header_);

        header_.onSeed = [this] {
            rack_.pushUndo();
            seed_ = nextRandomSeed();
            rack_.curSeed = seed_;
            rack_.applySeed(seed_, sampleRate_, blockSize_);
            rack_.populateMotion();
            view_->resetForPatch();   // ver a nota em onSeedTyped
            view_->setOutputOnly(true);   // toda seed abre em RACK · SAÍDA (autor, 26/11)
            view_->refresh();
            syncHeader();
        };
        header_.onStartup = [this] {
            namespace S = rasgo::panel::strings;
            // No plugin (20/11/2026, achado no Infinite): a abertura é a do
            // projeto da DAW. Antes, o ABRE do plugin gravava a escolha e o
            // init.rmp do APLICATIVO.
            if (kPlugin) {
                palette_.setNotice(u8(rasgo::panel::tr(S::startNotePlugin, lang_)));
                return;
            }
            startMode_ = rasgo::panel::nextStartMode(startMode_);
            const rasgo::panel::L4* note = &S::startNoteSeed;
            switch (startMode_) {
            case rasgo::panel::StartMode::seed: note = &S::startNoteSeed; break;
            case rasgo::panel::StartMode::uncabled: note = &S::startNoteUncabled; break;
            case rasgo::panel::StartMode::initPatch:
                // escolher MEU PATCH guarda o patch de agora como o de abertura
                savePatch(dataDir().getChildFile("init.rmp"));
                note = &S::startNoteInit;
                break;
            case rasgo::panel::StartMode::lastSession: note = &S::startNoteLast; break;
            }
            saveStartPref();
            palette_.setNotice(u8(rasgo::panel::tr(*note, lang_)));
            syncHeader();
            grabKeyboardFocus();
        };
        header_.onLang = [this] {
            lang_ = rasgo::panel::nextLang(lang_);
            saveLangPref();
            palette_.setLanguage(lang_);
            credits_.setLanguage(lang_);
            view_->setLanguage(lang_);
            // A caixa LEARN guardava o verbete do idioma ANTERIOR até o
            // próximo hover — interface em inglês com o LEARN em português
            // (captura do autor, 3 out. 2026). Volta à dica inicial, que já
            // sai no idioma novo; o próximo hover traz o verbete traduzido.
            palette_.setLearn(nullptr, {});
            learnKey_.clear();
            if (overlay_.mode() != OverlayView::Mode::none)
                overlay_.show(overlay_.mode(), lang_);
            syncHeader();
        };
        header_.onRackView = [this] {
            view_->setOutputOnly(!view_->outputOnly());
            saveRackViewPref();
            syncHeader();
            // O rótulo sozinho não diz se TODOS acrescentou algo: num
            // patch curto em que todos chegam ao som, as duas vistas são
            // idênticas. Informar o alcance real evita parecer que o
            // botão não funcionou ou que TODOS significa catálogo inteiro.
            const rasgo::panel::L4 noticeAll{
                "ALL: modules in this patch; more in the palette: ",
                "TODOS: módulos deste patch; demais na paleta: ",
                "TOUS : modules de ce patch ; autres dans la palette : ",
                "TODOS: módulos de este patch; otros en la paleta: "};
            const rasgo::panel::L4 noticeOutput{
                "OUTPUT: modules reaching audio: ",
                "SAÍDA: módulos que chegam ao áudio: ",
                "SORTIE : modules reliés à l'audio : ",
                "SALIDA: módulos que llegan al audio: "};
            const auto count = juce::String(static_cast<int>(view_->visibleModuleCount()))
                + "/" + juce::String(static_cast<int>(rack_.shown.size()));
            palette_.setNotice(u8(rasgo::panel::tr(view_->outputOnly()
                ? noticeOutput : noticeAll, lang_)) + count);
        };
        // COMPACTO: os painéis refeitos pela vista compacta (CompactPanel.hpp)
        header_.onCompact = [this] {
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                rack_.compact = !rack_.compact;
                rack_.invalidatePanels();
            }
            header_.setCompact(rack_.compact);
            saveCompactPref();
            view_->refresh();
        };
        header_.onStandby = [this] {
            standby_ = !standby_;
            view_->setSilenced(standby_);
            std::lock_guard<std::mutex> lk(rack_.gmx);
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                if (rack_.graph.node(i).type() == "MASTER")
                    rack_.graph.setParameterBase(i, "mute", standby_ ? 1.0f : 0.0f);
            syncHeader();
        };
        header_.onZoom = [this](int dir) {
            view_->nudgeZoom(dir);
            layoutRack();
        };

        // ---- VARIA e as operações genéticas ----------------------------
        // O código já existia, framework-free, em `panel/MotionEngine.hpp` e
        // `panel/PatchGenetics.hpp` — o que faltava aqui era só a fiação.
        header_.onVary = [this] {
            rack_.motionOn = !rack_.motionOn;
            if (rack_.recording.load()) {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                rack_.score.instrument(rack_.recElapsed(),
                                       rack_.motionOn ? "varia ligado" : "varia desligado");
            }
            syncHeader();
        };
        header_.onMutate = [this] {
            rack_.pushUndo();
            // reamostra ~25% dos parâmetros não-estruturais dos nós
            // alcançados por cabo, uma vez
            std::unordered_set<std::size_t> frozen;
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                rack_.freezeMixMaster(frozen);
                rasgo::panel::mutatePatch(rack_.graph, nextRandomSeed(),
                                          0.25f, frozen);
            }
            rack_.populateMotion();
        };
        header_.onEvolve = [this] {
            rack_.pushUndo();
            // mesmo destino de um MUTA grande, em 6 passos de 12% —
            // transição gradual em vez de salto
            std::unordered_set<std::size_t> frozen;
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                rack_.freezeMixMaster(frozen);
                rasgo::panel::evolvePatch(rack_.graph, nextRandomSeed(),
                                          6, 0.12f, frozen);
            }
            rack_.populateMotion();
        };
        header_.onCross = [this] {
            rack_.pushUndo();
            // recombina com um DOADOR novo: o catálogo inteiro semeado
            // com um seed fresco. O doador é um grafo solto — nunca
            // processa áudio, só é lido por `crossPatch`.
            SignalGraph donor;
            for (const auto& fam : rasgo::panel::seedModuleCatalog())
                for (const char* t : fam.types)
                    if (auto n = rasgo::panel::makeModule(t))
                        donor.add(std::move(n));
            rasgo::panel::seedPatch(donor, nextRandomSeed());
            std::unordered_set<std::size_t> frozen;
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                rack_.freezeMixMaster(frozen);
                rasgo::panel::crossPatch(rack_.graph, donor, nextRandomSeed(),
                                         0.5f, frozen);
            }
            rack_.populateMotion();
        };
        header_.onSeedTyped = [this](std::uint64_t v) {
            rack_.pushUndo();
            seed_ = v;
            rack_.curSeed = v;
            rack_.applySeed(v, sampleRate_, blockSize_);
            rack_.populateMotion();
            // Seed nova = patch novo: a lista "à vista por exceção" (módulo
            // recém-adicionado ou recém-desplugado, borda tracejada) é do
            // patch anterior. Sem limpar, um VCA/LADDER solto da edição
            // anterior continuava na vista SAÍDA sem cabo nenhum — relato do
            // autor, 11/11/2026: "não era pra aparecer módulos descabeados
            // no seed".
            view_->resetForPatch();
            view_->setOutputOnly(true);   // toda seed abre em RACK · SAÍDA (autor, 26/11)
            view_->refresh();
            syncHeader();
            grabKeyboardFocus();   // devolve o teclado aos atalhos
        };
        header_.onRec = [this] { toggleRec(); };
        header_.onOpen = [this] { openPatchDialog(); };
        header_.onUndo = [this] { undoLast(); grabKeyboardFocus(); };
        // REPOR — volta o patch ao estado ORIGINAL do seed atual, jogando
        // fora toda a edição manual de uma vez. Diferente do desfazer, que
        // anda um passo: aqui o destino é conhecido e não depende de
        // quantas alterações houve pelo caminho. Entra no desfazer, então
        // repor não é irreversível.
        header_.onRestore = [this] {
            const std::uint64_t s = rack_.curSeed;
            if (s == 0) return;
            rack_.pushUndo();
            rack_.applySeed(s, sampleRate_, blockSize_);
            rack_.curSeed = s;
            rack_.populateMotion();
            syncSignalIn();
            view_->resetForPatch();   // ver a nota em onSeedTyped
            view_->setOutputOnly(true);   // toda seed abre em RACK · SAÍDA (autor, 26/11)
            view_->refresh();
            syncHeader();
            grabKeyboardFocus();
        };
        header_.onUncable = [this] { clearCablesAndRefresh(); grabKeyboardFocus(); };
        header_.onSave = [this] { savePatch(dataDir().getChildFile("session.rmp")); };
        header_.onBank = [this] {
            // se o músico gostou de um seed, BANCO registra o patch num
            // arquivo próprio — não sobrescreve a sessão
            auto dir = dataDir().getChildFile("patches");
            dir.createDirectory();
            const juce::String name = bankPatchName(
                rack_.curSeed, juce::Time::currentTimeMillis() / 1000);
            savePatch(dir.getChildFile(name + ".rmp"));
        };

        header_.onTutorial = [this] { toggleOverlay(OverlayView::Mode::tutorial); };
        header_.onAbout    = [this] { toggleOverlay(OverlayView::Mode::about); };

        // ---- arrastar módulo: remover, e adicionar da paleta -----------
        view_->overPalette = [this](juce::Point<int> screenPos) {
            return palette_.getScreenBounds().contains(screenPos);
        };
        view_->onRemoveModule = [this](std::size_t id, bool push) { removeModule(id, push); };
        view_->onFocusWanted = [this] { grabKeyboardFocus(); };
        view_->onNotice = [this](const std::string& t) {
            palette_.setNotice(u8(t));
        };
        view_->onParamGesture = [this](std::size_t node, const std::string& bind,
                                       float from, float to) {
            if (!rack_.recording.load()) return;
            std::lock_guard<std::mutex> lk(rack_.gmx);
            rack_.score.parameterChange(rack_.recElapsed(), node, bind, from, to);
        };

        palette_.onSpawnDrag = [this](const std::string& t,
                                      juce::Point<int> screenPos) {
            if (viewport_.getScreenBounds().contains(screenPos))
                view_->setSpawnGhost(t, view_->getLocalPoint(nullptr, screenPos));
            else
                view_->clearSpawnGhost();
        };
        palette_.onSpawnDrop = [this](const std::string& t,
                                      juce::Point<int> screenPos) {
            view_->clearSpawnGhost();
            if (viewport_.getScreenBounds().contains(screenPos)) addModule(t);
        };

        addAndMakeVisible(credits_);
        addChildComponent(overlay_);
        // o banco de escalas do QUANTIZER (23/11/2026)
        addChildComponent(scaleBrowser_);
        view_->onOpenScaleBank = [this](std::size_t id) {
            if (id >= rack_.graph.nodeCount()) return;
            scaleNode_ = id;
            scaleBrowser_.open(static_cast<std::uint32_t>(std::lround(
                rack_.graph.parameterUserValue(id, "bank"))), lang_);
        };
        scaleBrowser_.onPick = [this](std::uint32_t bankId) {
            if (scaleNode_ >= rack_.graph.nodeCount()
                || rack_.graph.node(scaleNode_).type() != "QUANTIZER") return;
            float from = 0.0f;
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                from = rack_.graph.parameterUserValue(scaleNode_, "scale");
                rack_.graph.setParameterBase(scaleNode_, "bank", static_cast<float>(bankId));
                rack_.graph.setParameterBase(scaleNode_, "scale", 13.0f);
            }
            if (view_->onParamGesture) view_->onParamGesture(scaleNode_, "scale", from, 13.0f);
            view_->repaint();
        };
        scaleBrowser_.onClose = [this] { grabKeyboardFocus(); };
        overlay_.onClose = [this] { header_.setOverlay(0); grabKeyboardFocus(); };
        header_.onVaryAmount = [this](const float v) {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            rack_.motion.setIntensity(v);
            // intensidade na partitura, só quando andou ≥ 0,05 desde a
            // última anotação (o knob dispara a cada pixel do arrasto)
            if (rack_.recording.load()
                && std::fabs(rack_.motion.intensity() - variaAmountLogged_) >= 0.05f) {
                variaAmountLogged_ = rack_.motion.intensity();
                char b[48];
                std::snprintf(b, sizeof b, "varia intensidade=%.2f",
                              static_cast<double>(rack_.motion.intensity()));
                rack_.score.instrument(rack_.recElapsed(), b);
            }
        };
        header_.setVaryAmount(rack_.motion.intensity());

        overlay_.onLoudness = [this] {
            return OverlayView::Lufs{
                rack_.lufsM.load(std::memory_order_relaxed),
                rack_.lufsS.load(std::memory_order_relaxed),
                rack_.lufsI.load(std::memory_order_relaxed),
                rack_.lufsTP.load(std::memory_order_relaxed),
                sampleRate_,
                rack_.starvedBlocks.load(std::memory_order_relaxed)};
        };

        // a seed abre em RACK · SAÍDA (autor, 26/11/2026); um patch aberto
        // de arquivo ou sem cabos segue a vista guardada
        if (rackOutputPref_ || startMode_ == rasgo::panel::StartMode::seed) view_->setOutputOnly(true);
        palette_.setLanguage(lang_);
        credits_.setLanguage(lang_);
        view_->setLanguage(lang_);
        syncHeader();
        setWantsKeyboardFocus(true);
        // Abertura pela MESMA política do painel X11
        // (`panel/WindowPolicy.hpp`, geometria pura — o comentário do
        // próprio header diz "sem X11 nem ALSA"): ~88% do monitor
        // primário, com o canvas de referência como mínimo desejável.
        //
        // Abrir fixo em 1280×760 num monitor grande dava uma janela BAIXA
        // demais — e era parte do "antes não tinha barra de rolagem com 3
        // fileiras": o painel X11 abria alto o bastante pras três caberem,
        // o app JUCE não.
        {
            rasgo::panel::MonitorRect mon;
            if (const auto* d = juce::Desktop::getInstance().getDisplays()
                                    .getPrimaryDisplay()) {
                // `userBounds` (não o `userArea`, obsoleto): a área útil,
                // já sem barra de tarefas e menu. É `Rectangle<float>`,
                // então arredonda — pixel fracionário de monitor não
                // existe, e truncar perderia uma linha em telas com
                // escala fracionária.
                const auto b = d->userBounds.toNearestInt();
                mon.x = b.getX();      mon.y = b.getY();
                mon.w = b.getWidth();  mon.h = b.getHeight();
            }
            const auto b = rasgo::panel::firstOpen(mon, 1280, 760, 0.88f);
            setSize(b.w, b.h);
        }
        // Exportação de um patch escolhido: mesmos painéis do instrumento,
        // sem dispositivo de áudio/MIDI, seed aleatória ou salvar sessão.
        // O caminho antigo de exportação por seed continua disponível.
        if (const char* patch = std::getenv("RASGO_EXPORTAR_PATCH")) {
            panelExport_ = true;
            const char* destination = std::getenv("RASGO_EXPORTAR_PAINEIS");
            const auto finish = [](int code) {
                juce::JUCEApplication::getInstance()->setApplicationReturnValue(code);
                juce::JUCEApplication::getInstance()->systemRequestedQuit();
            };
            if (!destination || !*destination || !*patch || !loadPatch(juce::File(u8(patch)))) {
                std::fprintf(stderr, "[panels] invalid patch or missing export directory\n");
                juce::Timer::callAfterDelay(1, [finish] { finish(1); });
                return;
            }
            view_->setOutputOnly(false);
            syncHeader();
            const auto only = juce::StringArray::fromTokens(
                u8(std::getenv("RASGO_EXPORTAR_TIPOS") ? std::getenv("RASGO_EXPORTAR_TIPOS") : ""),
                ",", "");
            // Esperar a geometria da janela estabilizar. Processamento é
            // limitado a 4 s simulados, em memória, na thread de mensagem.
            const juce::Component::SafePointer<MainComponent> self(this);
            juce::Timer::callAfterDelay(600, [this, self, dir = u8(destination), only, finish] {
                if (self == nullptr) return;
                try {
                    if (std::getenv("RASGO_TEST_GUIDANCE") && !validateGuidanceExport(juce::File(dir))) {
                        finish(1); return;
                    }
                    rack_.graph.prepare(48000.0f, 2, 128);
                    rack_.graph.evaluateAllNodes();
                    AudioBlock block(48000.0f, 2, 128);
                    for (int i = 0; i < 1500; ++i) {
                        rack_.graph.process(block, rack_.sink, 0);
                        rack_.feedScopes(128);
                    }
                    for (const auto& [id, trace] : rack_.scopes) rack_.scopeSnap[id] = trace;
                    const int count = view_->exportPanels(juce::File(dir), 2.0f, only);
                    std::fprintf(stderr, "[panels] %d exported offline\n", count);
                    // o navegador do banco de escalas, para conferir sem
                    // tocar na tela (`RASGO_EXPORTAR_BANCO=1`, 23/11/2026)
                    if (std::getenv("RASGO_EXPORTAR_BANCO"))
                        for (std::size_t n = 0; n < rack_.graph.nodeCount(); ++n)
                            if (rack_.graph.node(n).type() == "QUANTIZER") {
                                view_->onOpenScaleBank(n);
                                const auto img = scaleBrowser_.createComponentSnapshot(
                                    scaleBrowser_.getLocalBounds(), true, 1.0f);
                                juce::FileOutputStream os(juce::File(dir).getChildFile("BANCO.png"));
                                if (os.openedOk()) { os.setPosition(0); os.truncate(); juce::PNGImageFormat().writeImageToStream(img, os); }
                                scaleBrowser_.close();
                                break;
                            }
                    // a tela inteira, só os módulos que chegam à saída, para
                    // a captura do site (`RASGO_EXPORTAR_TELA=1920x1006`,
                    // 24/11/2026): tela.png ao lado dos painéis
                    if (const char* tela = std::getenv("RASGO_EXPORTAR_TELA")) {
                        int tw = 1920, th = 1006;
                        std::sscanf(tela, "%dx%d", &tw, &th);
                        view_->setOutputOnly(true);
                        if (const char* sd = std::getenv("RASGO_EXPORTAR_SEED"))
                            rack_.curSeed = std::strtoull(sd, nullptr, 10);   // só o número no cabeçalho
                        syncHeader();
                        setSize(tw, th); resized();
                        header_.setReadout(view_->visibleModuleCount(), rack_.shown.size(),
                                           rack_.graph.cableCount(), 0.5f, false, false, 0.0);
                        if (const char* valor = std::getenv("RASGO_EXPORTAR_VALOR")) view_->fingirPega(u8(valor));
                        const auto img = createComponentSnapshot(getLocalBounds(), true, 1.0f);
                        juce::FileOutputStream os(juce::File(dir).getChildFile("tela.png"));
                        if (os.openedOk()) { os.setPosition(0); os.truncate(); juce::PNGImageFormat().writeImageToStream(img, os); }
                    }
                    bool valid = count > 0 && (only.isEmpty() || count == only.size());
                    if (valid && std::getenv("RASGO_TEST_PATCH_SWAP"))
                        valid = validatePatchSwap();
                    if (valid && std::getenv("RASGO_TEST_RACK_VIEW"))
                        valid = validateRackView();
                    finish(valid ? 0 : 1);
                } catch (const std::exception& error) {
                    std::fprintf(stderr, "[panels] %s\n", error.what());
                    finish(1);
                }
            });
            return;
        }
        arranque::marca("abrindo o áudio");
        setAudioChannels(0, 2);
        arranque::marca(deviceManager.getCurrentAudioDevice() != nullptr
                            ? "áudio aberto" : "áudio: nenhum dispositivo aberto");

        // ---- que patch abrir -------------------------------------------
        // Mesma política do painel X11, e ela é uma posição de projeto: o
        // Rasgo Modular abre TOCANDO um patch novo, não retomando um
        // documento congelado. `RASGO_SEED=N` reproduz um seed específico
        // (render determinístico); `RASGO_RESUME=1` é o único caminho que
        // volta à sessão salva — pra quem estava no meio de um patch feito
        // à mão. Ctrl+S e o BANCO continuam sendo como se guarda de
        // propósito.
        //
        // Desde 6 out. 2026 a abertura é uma PREFERÊNCIA (botão ABRE), com
        // o seed como padrão — retorno do fórum do VCV Rack. A regra está
        // em `panel/StartupPolicy.hpp`, testada sem JUCE.
        if (kPlugin) {
            // no plugin, o estado vive no projeto da DAW
            // (`setStateInformation`); ao ser inserido, soa um seed novo
            seed_ = nextRandomSeed();
            rack_.curSeed = seed_;
            rack_.applySeed(seed_, sampleRate_, blockSize_);
            rack_.populateMotion();
        } else {
            rasgo::panel::StartInputs in;
            in.envSeed = std::getenv("RASGO_SEED") != nullptr;
            in.envResume = std::getenv("RASGO_RESUME") != nullptr;
            in.pref = startMode_;
            in.previousCrashed = openMarker().existsAsFile();
            in.initExists = dataDir().getChildFile("init.rmp").existsAsFile();
            in.lastExists = dataDir().getChildFile("session.rmp").existsAsFile();
            const auto plan = rasgo::panel::planStartup(in);
            openMarker().replaceWithText("aberto");

            const auto freshSeed = [this](std::uint64_t s) {
                seed_ = s;
                rack_.curSeed = seed_;
                rack_.applySeed(seed_, sampleRate_, blockSize_);
                rack_.populateMotion();
            };
            bool loaded = false;
            switch (plan.action) {
            case rasgo::panel::StartAction::fixedSeed:
                freshSeed(std::strtoull(std::getenv("RASGO_SEED"), nullptr, 10));
                loaded = true;
                break;
            case rasgo::panel::StartAction::loadInit:
                loaded = loadPatch(dataDir().getChildFile("init.rmp"));
                break;
            case rasgo::panel::StartAction::loadLast:
                loaded = loadPatch(dataDir().getChildFile("session.rmp"));
                break;
            case rasgo::panel::StartAction::newSeedUncabled:
                freshSeed(nextRandomSeed());
                // como a tecla n: tira os cabos, o seed fica como retorno (r)
                rack_.clearCables();
                rack_.populateMotion();
                loaded = true;
                break;
            case rasgo::panel::StartAction::newSeed:
                break;
            }
            if (loaded && (plan.action == rasgo::panel::StartAction::loadInit
                           || plan.action == rasgo::panel::StartAction::loadLast))
                seed_ = rack_.curSeed;
            if (!loaded)  // seed novo — também quando o arquivo não abriu
                freshSeed(nextRandomSeed());
            if (plan.safeStart)
                palette_.setNotice(u8(rasgo::panel::tr(
                    rasgo::panel::strings::startNoteSafe, lang_)));
        }
        arranque::marca("seed aplicado");
        if (std::getenv("RASGO_MAESTRUC") != nullptr)
            enableMaestrucLink();
        view_->refresh();
        syncHeader();
        syncSignalIn();
        arranque::marca("entradas conferidas");
        // `RASGO_EXPORTAR_PAINEIS=pasta`: desenha o painel de cada módulo
        // em PNG nessa pasta e fecha (imagens do guia do site). Espera 4 s (era 1,5)
        // 1,5 s para a janela ter tamanho e os displays terem sinal.
        if (const char* d = std::getenv("RASGO_EXPORTAR_PAINEIS")) {
            // DEMONSTRAÇÃO: para cada módulo aparecer FUNCIONANDO (pedido do
            // autor), toda entrada livre recebe uma fonte de teste — áudio
            // ← serra do OSC, disparo/gate ← CLK do CLOCK, controle ← BI do
            // FUNCTION. Os displays então desenham o que o módulo faz com
            // sinal de verdade. Só neste modo de exportação.
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                const auto fonte = [&](const char* t) {
                    const auto it = rack_.byType.find(t);
                    return it == rack_.byType.end() ? rack_.sink : it->second;
                };
                const std::size_t osc = fonte("OSC"), clk = fonte("CLOCK"),
                                  fun = fonte("FUNCTION");
                std::vector<char> ligada;
                for (const auto id : rack_.shown) {
                    if (id == osc || id == clk || id == fun) continue;
                    auto& nd = rack_.graph.node(id);
                    for (std::size_t p = 0; p < nd.inputCount(); ++p) {
                        bool ocupada = false;
                        for (std::size_t i = 0; i < rack_.graph.cableCount(); ++i)
                            if (rack_.graph.cable(i).target().node == id
                                && rack_.graph.cable(i).target().port == p)
                                ocupada = true;
                        if (ocupada) continue;
                        const auto& pd = nd.inputDescriptor(p);
                        std::size_t src = fun, sp = 1;
                        if (pd.kind == rasgo::modular::PortKind::Audio) { src = osc; sp = 2; }
                        else if (pd.unit == "trig" || pd.unit == "gate"
                                 || pd.name == "clock" || pd.name == "clk"
                                 || pd.name == "trig" || pd.name == "trigger"
                                 || pd.name == "gate" || pd.name == "advance"
                                 || pd.name == "step") { src = clk; sp = 0; }
                        if (src == rack_.sink) continue;
                        // `tryPatch`, o mesmo caminho do cabo feito à mão: se a
                        // ligação fechar um laço, ele refaz como realimentação
                        // em vez de deixar o `prepare` lançar (uma ligação
                        // direta aqui abortou o app numa exportação)
                        view_->tryPatch(src, static_cast<int>(sp), id, static_cast<int>(p));
                    }
                }
                // relógio mais rápido: em 4 s, os displays de sequenciador
                // precisam de vários pulsos para mostrar um padrão
                if (clk != rack_.sink) rack_.graph.node(clk).setParameter("bpm", 140.0f);
                // e uma modulação que se veja em 4 s (o seed pode ter deixado
                // o FUNCTION em fração de Hz)
                if (fun != rack_.sink) rack_.graph.node(fun).setParameter("rate", 3.0f);
                rack_.reprepare();
                // o motor só calcula quem chega à saída de som; aqui todos
                // precisam rodar para os displays terem o que desenhar
                rack_.graph.evaluateAllNodes();
            }
            juce::Timer::callAfterDelay(4000, [this, dir = juce::String(d)] {
                const int n = view_->exportPanels(juce::File(dir), 2.0f);
                std::fprintf(stderr, "[painéis] %d salvos em %s\n", n,
                             dir.toRawUTF8());
                appQuit();
            });
        }
        // `RASGO_TUTORIAL=1` abre o tutorial ao iniciar — para medir e
        // capturar a tela sem precisar clicar (como `RASGO_INSPECIONAR`).
        // `RASGO_TUTORIAL=fim` abre já rolado até o último cartão (LEARN e
        // o link do guia), que não se alcança sem rolar.
        if (const char* tut = std::getenv("RASGO_TUTORIAL"))
            juce::MessageManager::callAsync([this, fim = std::string(tut) == "fim"] {
                toggleOverlay(OverlayView::Mode::tutorial);
                if (fim) {
                    overlay_.repaint();
                    // depois de a janela maximizar (≈300 ms), senão a
                    // altura do conteúdo ainda é a da janela pequena
                    juce::Timer::callAfterDelay(1500, [this] {
                        overlay_.scrollTo(1 << 20);
                    });
                }
            });

        // O QUADRO. Sem isto o app só repinta quando o mouse se mexe, e
        // tudo que anima sozinho fica congelado: osciloscópio, espectro,
        // VU, lanes do TRIGSEQ, o anel do knob quando o parâmetro está
        // MODULADO (o valor já é lido do motor, faltava repintar) e o
        // flash do botão acionado. 30 Hz é a cadência do painel X11
        // (33 ms, `panel_main.cpp`) — o instrumento é o mesmo, o
        // movimento na tela também tem que ser.
        startTimerHz(30);
    }

    ~MainComponent() override {
        maestrucPortao_.fecharEsperar();   // o áudio deixa de usar a ponte do Maestruc
        maestrucAudio_.closeWait();        // e a carga e os acontecimentos
        maestrucLink_.reset();   // antes de tudo: nenhum comando chega a meio desmonte
        stopTimer();
        for (auto* in : midiIns_) in->stop();
        midiIns_.clear();
        shutdownAudio();
        // A versão de entrega em curso (ou na fila) termina antes de sair
        // (17/11/2026): o destrutor do juce::ThreadPool só espera 5 s e depois
        // mata o fio à força; removeAllJobs descarta o que ainda está na fila.
        while (streamingPool_.getNumJobs() > 0)
            juce::Thread::sleep(20);
        if (panelExport_ || kPlugin) return;   // plugin: o estado está na DAW
        // continua daqui na próxima sessão (ABRE · ÚLTIMA, ou `RASGO_RESUME=1`)
        savePatch(dataDir().getChildFile("session.rmp"));
        // fechou normalmente: a próxima abertura não precisa ser a segura
        openMarker().deleteFile();
    }

    void resized() override {
        overlay_.setBounds(getLocalBounds());
        scaleBrowser_.setBounds(getLocalBounds());
        auto area = getLocalBounds();
        header_.setBounds(area.removeFromTop(
            header_.preferredHeight(getWidth())));
        palette_.setBounds(area.removeFromLeft(palette_.preferredWidth()));
        credits_.setBounds(area.removeFromTop(CreditsStrip::kHeight));
        viewport_.setBounds(area);
        layoutRack();
    }

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override {
        // `AudioBlock` do motor tem teto de 256 amostras — o bloco do host
        // pode ser maior, então o grafo roda em sub-blocos e o resto fica
        // no `carry_` até a próxima chamada.
        blockSize_ = static_cast<std::size_t>(
            std::min(256, std::max(1, samplesPerBlockExpected)));
        sampleRate_ = sampleRate;
        std::lock_guard<std::mutex> lk(rack_.gmx);
        rack_.sampleRate = static_cast<float>(sampleRate);
        rack_.blockFrames = blockSize_;
        rack_.loudness.prepare(static_cast<float>(sampleRate));
        rack_.graph.prepare(static_cast<float>(sampleRate), 2, blockSize_);
        st_ = std::make_unique<AudioBlock>(static_cast<float>(sampleRate), 2,
                                           blockSize_);
        carryL_.assign(blockSize_, 0.0f);
        carryR_.assign(blockSize_, 0.0f);
        carryUsed_ = blockSize_;   // vazio
        lastL_.assign(blockSize_, 0.0f);
        lastR_.assign(blockSize_, 0.0f);
        lastOutL_ = 0.0f;
        lastOutR_ = 0.0f;
        starve_ = 1.0f;
        // reserva da fila de entrada: quatro blocos do host, ou oito
        // sub-blocos, o que for maior — pra `push_back` nunca alocar
        // dentro do callback de áudio
        inFifo_.clear();
        inFifo_.reserve(std::max<std::size_t>(
            static_cast<std::size_t>(std::max(1, samplesPerBlockExpected)) * 8,
            blockSize_ * 16));
        // Ponte do Maestruc: reabre na taxa nova pelo fio de mensagens (até
        // lá, o Modular toca nas próprias caixas).
        maestrucPortao_.fecharEsperar();
        juce::MessageManager::callAsync([safe = juce::Component::SafePointer<MainComponent>(this)] {
            if (safe != nullptr) safe->openMaestrucBridge();
        });
    }

    void getNextAudioBlock(const juce::AudioSourceChannelInfo& info) override {
        // A entrada TEM que ser copiada antes de qualquer coisa: o JUCE
        // entrega o mesmo buffer pra ler e escrever, e a primeira coisa
        // que fazemos é escrever a saída por cima.
        if (info.buffer == nullptr || info.buffer->getNumChannels() == 0)
            return;   // sem canal de saída não há o que escrever

        // A entrada TEM que ser copiada antes de qualquer escrita, e vai
        // pra uma FILA — não pra um buffer do tamanho do bloco do host.
        // O grafo consome em sub-blocos de 256 e o que sobra de um callback
        // fica no `carry_`; com bloco de host que não é múltiplo de 256, a
        // conta não fecha e a versão anterior DESCARTAVA a sobra — entrada
        // picotada. A fila também nunca realoca em tempo real: a reserva é
        // feita no `prepareToPlay`.
        if (signalIn_.load(std::memory_order_relaxed)) {
            const float* iL = info.buffer->getReadPointer(0, info.startSample);
            const float* iR = info.buffer->getNumChannels() > 1
                ? info.buffer->getReadPointer(1, info.startSample) : iL;
            const std::size_t want = static_cast<std::size_t>(info.numSamples) * 2;
            if (inFifo_.size() + want > inFifo_.capacity())
                inFifo_.clear();          // atrasou demais: recomeça limpo
            for (int i = 0; i < info.numSamples; ++i) {
                inFifo_.push_back(iL[i]);
                inFifo_.push_back(iR[i]);
            }
        } else if (!inFifo_.empty()) {
            inFifo_.clear();
        }

        auto* L = info.buffer->getWritePointer(0, info.startSample);
        auto* R = info.buffer->getNumChannels() > 1
            ? info.buffer->getWritePointer(1, info.startSample) : nullptr;

        const auto loadT0 = juce::Time::getHighResolutionTicks();
        int done = 0;
        if (signalIn_.load(std::memory_order_relaxed))
            cbWall_ = hostTime_ >= 0.0 ? hostTime_
                                       : juce::Time::getMillisecondCounterHiRes() * 0.001;
        while (done < info.numSamples) {
            if (carryUsed_ >= blockSize_) {
                blockWall_ = cbWall_ + static_cast<double>(done) / sampleRate_;
                renderBlock();
            }
            const int n = std::min<int>(info.numSamples - done,
                static_cast<int>(blockSize_ - carryUsed_));
            for (int i = 0; i < n; ++i) {
                L[done + i] = carryL_[carryUsed_ + static_cast<std::size_t>(i)];
                if (R) R[done + i] = carryR_[carryUsed_ + static_cast<std::size_t>(i)];
            }
            carryUsed_ += static_cast<std::size_t>(n);
            done += n;
        }
        // Maestruc: a mistura vai pela ponte; enquanto ele lê, o Modular cala
        // a própria saída (o som não sai em dobro). Sem trava nem alocação.
        {
            const float* const bridge[2] { L, R != nullptr ? R : L };
            if (maestrucPortao_.escrever(bridge, 2, info.numSamples))
                info.clearActiveBufferRegion();
        }
        // carga do callback (fração do tempo do bloco) e blocos perdidos
        maestrucAudio_.use([&](rasgo::maestruc::Link& l) {
            const double spent = juce::Time::highResolutionTicksToSeconds(
                juce::Time::getHighResolutionTicks() - loadT0);
            const double budget = info.numSamples / std::max(1.0, sampleRate_);
            loadAvg_ += (static_cast<float>(spent / budget) - loadAvg_) * 0.05f;
            l.setAudioLoad(loadAvg_, static_cast<int>(
                rack_.starvedBlocks.load(std::memory_order_relaxed)));
        });
    }

    void releaseResources() override {}

    // ---- teclado -------------------------------------------------------
    // Os atalhos do painel X11. Faltavam TODOS: o app JUCE não tinha
    // `keyPressed`, então nenhuma tecla fazia nada — incluindo [espaço],
    // que é o gesto que rompe/reata todos os cabos (e portanto o que muda
    // a cor deles; o STANDBY nunca fez isso).
    //
    // Este método NÃO decide mais quais teclas existem: quem decide é a
    // tabela de `src/ui/Shortcuts.hpp`, que é testada. Aqui ficam só as
    // teclas especiais (que têm constante própria no JUCE) e a tradução
    // de `Shortcut` para a ação. Ter a decisão em um lugar só foi a
    // correção de raiz das três quebras seguidas do teclado — cada
    // remendo anterior consertava um ramo e deixava os outros com a
    // regra antiga.
    bool keyPressed(const juce::KeyPress& k) override {
        const int c = k.getKeyCode();
        const bool ctrl = k.getModifiers().isCommandDown();

        if (overlay_.mode() != OverlayView::Mode::none) {
            if (c == juce::KeyPress::escapeKey) { closeOverlay(); return true; }
            if (c == juce::KeyPress::downKey)     { overlay_.scrollBy(+40); return true; }
            if (c == juce::KeyPress::upKey)       { overlay_.scrollBy(-40); return true; }
            if (c == juce::KeyPress::pageDownKey) { overlay_.scrollBy(+320); return true; }
            if (c == juce::KeyPress::pageUpKey)   { overlay_.scrollBy(-320); return true; }
            if (c == juce::KeyPress::homeKey)     { overlay_.scrollTo(0); return true; }
            if (c == juce::KeyPress::endKey)      { overlay_.scrollTo(1 << 20); return true; }
            closeOverlay();
            return true;
        }

        if (c == juce::KeyPress::F1Key) {
            palette_.focusLearn();
            return true;
        }
        if (c == juce::KeyPress::F2Key) { showReadingMenu(); return true; }
        if (c == juce::KeyPress::F6Key) {
            if (header_.hasKeyboardFocus(false)) grabKeyboardFocus();
            else header_.focusCommands();
            return true;
        }

        // Teclas especiais primeiro — elas têm constante própria no JUCE
        // e não passam pela tabela. if/else e não switch: essas constantes
        // são `static const int` de runtime, não expressões constantes.
        if (c == juce::KeyPress::escapeKey) {
            view_->cancelInteraction();   // desistir é um gesto legítimo
            return true;
        }
        if (c == juce::KeyPress::spaceKey) {
            rack_.toggleRupture();      // rompe/reata TODOS os cabos
            view_->repaint();
            return true;
        }
        if (c == juce::KeyPress::downKey) {
            viewport_.setViewPosition(0, viewport_.getViewPositionY() + 40);
            return true;
        }
        if (c == juce::KeyPress::upKey) {
            viewport_.setViewPosition(0,
                std::max(0, viewport_.getViewPositionY() - 40));
            return true;
        }

        // E o resto pela tabela testada. Todo atalho que TEM botão passa
        // por `header_.trigger`, que acende o botão correspondente por
        // ~160 ms além de executar a ação — sem isso o atalho agia sem
        // sinal nenhum na tela, e era impossível saber o que funcionava.
        using S = rasgo::ui::Shortcut;
        using A = HeaderBar::Act;
        switch (rasgo::ui::lookupShortcut(
                    c, static_cast<int>(k.getTextCharacter()), ctrl)) {
        case S::seed:    header_.trigger(A::seed);    return true;
        case S::vary:    header_.trigger(A::vary);    return true;
        case S::mutate:  header_.trigger(A::mutate);  return true;
        case S::evolve:  header_.trigger(A::evolve);  return true;
        case S::cross:   header_.trigger(A::cross);   return true;
        case S::uncable: header_.trigger(A::uncable); return true;
        case S::restore: header_.trigger(A::restore); return true;
        case S::save:    header_.trigger(A::save);    return true;
        case S::bank:    header_.trigger(A::bank);    return true;
        case S::rec:     header_.trigger(A::rec);     return true;
        case S::undo:    header_.trigger(A::undo);    return true;
        case S::open:    header_.trigger(A::open);    return true;
        case S::zoomIn:  header_.trigger(A::zoomIn);  return true;
        case S::zoomOut: header_.trigger(A::zoomOut); return true;
        case S::zoomReset: view_->nudgeZoom(0); layoutRack(); return true;
        case S::quit:
            appQuit();
            return true;
        case S::none: return false;
        }
        return false;
    }

    // ---- para o plugin (20/11/2026) -------------------------------------
    // Parâmetros da DAW (21/11/2026): o processador escreve, a interface
    // aplica no próprio timer (fio de mensagens), pelos mesmos caminhos do
    // slider do VARIA e do knob GAIN do MASTER.
    std::function<void()> onTimerHook;
    void hostSetVaria(const bool on, const float amount) {
        if (on != rack_.motionOn && header_.onVary) header_.onVary();
        const float v = juce::jlimit(0.0f, 2.0f, amount);
        if (std::fabs(v - header_.varyAmount()) > 1e-4f) {
            header_.setVaryAmount(v);
            if (header_.onVaryAmount) header_.onVaryAmount(v);
        }
    }
    void hostSetMasterDb(const float db) {
        const float v = juce::jlimit(-60.0f, 12.0f, db);
        for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
            if (rack_.graph.node(i).type() == "MASTER")
                rack_.graph.setParameterBase(i, "gain", v);
    }
    // O patch como texto (o mesmo do `.rmp`), para o projeto da DAW.
    std::string patchText() {
        std::lock_guard<std::mutex> lk(rack_.gmx);
        std::string text = rack_.graph.serialize();
        if (rack_.curSeed)
            text += "seed " + std::to_string(rack_.curSeed) + "\n";
        text += "panel shown";
        for (const auto id : rack_.shown) text += ' ' + std::to_string(id);
        text += '\n';
        return text;
    }
    // Abrir um patch vindo da DAW (fio de mensagens).
    bool loadPatchText(const std::string& text) {
        return applyPatchText(text, "DAW");
    }
    // O relógio do bloco em segundos, dado pela DAW (posição em amostras /
    // taxa). Com ele, os carimbos do MIDI da DAW são exatos; sem ele (< 0),
    // o relógio do sistema, como no aplicativo.
    void setHostTime(const double seconds) noexcept { hostTime_ = seconds; }
    // Um evento MIDI da DAW (notas, CC, e o clock sintético do transporte),
    // no instante `seconds` do mesmo relógio de `setHostTime`.
    void pushHostMidi(const std::uint8_t st, const std::uint8_t d1,
                      const std::uint8_t d2, const double seconds) {
        if (!signalIn_.load(std::memory_order_relaxed)) return;
        pushMidiEvent(st, d1, d2, seconds);
    }

private:
    double hostTime_ = -1.0;

    // DESFAZER. Cobre toda ação que muda o patch — inclusive CADA CABO
    // ligado ou cortado, que é o caso mais comum: o músico cabeia, o
    // resultado não é o esperado, e ele já não sabe ao certo qual ligação
    // fez. Sem isso a única saída era caçar o cabo na tela.
    void undoLast() {
        std::string prev;
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            if (rack_.undoStack.empty()) return;
            prev = rack_.undoStack.back();
            rack_.undoStack.pop_back();
        }
        // `applyPatchText` empilharia de novo se passasse pelo caminho
        // normal — aqui a pilha já foi consumida de propósito
        applyPatchText(prev, "desfeito");
        seed_ = rack_.curSeed;
        syncHeader();
    }

    void clearCablesAndRefresh() {
        rack_.pushUndo();
        rack_.clearCables();
        rack_.populateMotion();
        syncSignalIn();
        // O seed NÃO é zerado aqui. Ontem tirei o zeramento de
        // `Rack::curSeed` e deixei ESTE passar — o seed vive em dois
        // lugares (o do rack e o do cabeçalho), e corrigir um só deixou o
        // REPOR sumindo do mesmo jeito. Foi por isso que o autor
        // continuou sem ver o `r` funcionar depois da "correção".
        view_->refresh();
        syncHeader();
    }

    void toggleOverlay(OverlayView::Mode m) {
        const bool same = overlay_.mode() == m;
        overlay_.show(same ? OverlayView::Mode::none : m, lang_);
        header_.setOverlay(same ? 0
            : (m == OverlayView::Mode::tutorial ? 1 : 2));
        grabKeyboardFocus();
    }
    void closeOverlay() {
        overlay_.close();
        header_.setOverlay(0);
        grabKeyboardFocus();
    }

    // Snapshot dos osciloscópios SEM bloquear: se o thread de áudio está
    // com o `gmx`, a UI redesenha o snapshot anterior e segue — nunca
    // congela à espera do áudio (`redraw()` do painel X11 faz igual).
    void timerCallback() override {
        if (!primeiroQuadro_) { primeiroQuadro_ = true; arranque::marca("primeiro quadro"); }
        if (onTimerHook) onTimerHook();
        if (maestrucLink_ != nullptr && ++maestrucMixerTick_ >= 6) {
            // o mixer do patch mudou à mão (knob, patch novo): o Maestruc fica sabendo
            maestrucMixerTick_ = 0;
            std::vector<rasgo::maestruc::MixerChannel> agora;
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                maestrucMixerList(agora);
            }
            std::vector<float> resumo;
            for (const auto& c : agora) {
                resumo.push_back(static_cast<float>(c.index));
                resumo.push_back(c.levelDb);
                resumo.push_back(c.mute ? 1.0f : 0.0f);
            }
            if (resumo != maestrucMixerSeen_) { maestrucMixerSeen_ = std::move(resumo); maestrucLink_->mixerChanged(); }
        }
        if (++signalInTick_ >= 15) { signalInTick_ = 0; syncSignalIn(); }
        // O TECLADO só chega aqui se este componente tiver o foco. O único
        // filho focável é a caixa de seed (um TextEditor), e o JUCE dá o
        // foco inicial ao primeiro filho que o queira — então, ao abrir, o
        // campo ficava com ele e engolia tudo: `n` não é dígito e era
        // ignorado, `Ctrl+Z` virava desfazer DO CAMPO. Os atalhos pareciam
        // não existir até o músico clicar no rack por acaso.
        // Reaver o foco a cada quadro é barato e se auto-corrige — menos
        // isso quando a pessoa está de fato digitando um seed.
        // GUARDAS, e a primeira delas é a que importa mais:
        //
        // `isForegroundProcess()` — sem isto o app reavia o teclado mesmo
        // com a janela em SEGUNDO PLANO, 30 vezes por segundo, e roubava o
        // foco de qualquer outra janela: o autor não conseguia digitar no
        // terminal enquanto o app estivesse aberto. Uma correção que fazia
        // os atalhos funcionarem tornou o resto do computador inutilizável
        // — reaver foco só faz sentido quando a janela já é a ativa.
        //
        // `hasKeyboardFocus(true)` (com filhos) em vez de `false`: se
        // QUALQUER filho já tem o foco, não há nada a reaver.
        //
        // As outras duas: não disputar com um diálogo modal nem com o
        // seletor de arquivo nativo do ABRIR, que é assíncrono.
        // No plugin, a DAW é o processo da frente: reaver o foco a cada
        // quadro roubaria o teclado dela. Lá o foco vem do clique.
        if (!kPlugin && juce::Process::isForegroundProcess()
            && isShowing() && !chooserOpen_
            && juce::Component::getCurrentlyModalComponent() == nullptr
            && !hasKeyboardFocus(true) && !header_.seedBoxFocused())
            grabKeyboardFocus();

        if (rack_.gmx.try_lock()) {
            // atribui entrada a entrada em vez de `scopeSnap = scopes`:
            // reaproveita os vetores já alocados. A troca do mapa inteiro
            // realocava ~175 KB por quadro, 30×/s, à toa.
            for (auto& [id, sc] : rack_.scopes) {
                rack_.scopeSnap[id] = sc;
                sc.outPeak.fill(0.0f);   // as luzes: lido, zera
            }
            rack_.snapshotCables();
            for (const auto& [id, sc] : rack_.scopeSnap) {
                auto& luz = rack_.lightShown[id];
                for (std::size_t p = 0; p < luz.size(); ++p) luz[p] = ui::lightFollow(luz[p], sc.outPeak[p]);
            }
            rack_.gmx.unlock();
        }

        // VARIA: um passo de variação por quadro (dt = 1/30 s, a mesma
        // cadência do painel X11). Até 20/11/2026 rodava sob o `gmx`,
        // porque `tick` escreve as bases de parâmetro que o áudio lê — e
        // segurar o lock 30 vezes por segundo deixava o áudio sem bloco
        // (os estalos com o VARIA ligado eram isso: xruns, não DSP). Agora
        // as bases e os valores são `RtFloat` (atômicos, nunca rasgados) e
        // a estrutura do grafo só muda nesta mesma thread; o passo roda
        // sem lock. A partitura continua sob o `gmx` (o áudio também
        // escreve nela). Não roda enquanto o músico está com a mão num
        // controle: a máquina não disputa o knob com quem está mexendo.
        float vu = 0.0f;
        if (rack_.motionOn && !view_->interacting()) {
            if (++motionThrottle_ >= 30) {
                motionThrottle_ = 0;
                rack_.motion.refreshCables(rack_.graph);
            }
            // se o limitador do MASTER já está segurando, o patch está
            // QUENTE mesmo que o RMS não pareça — dobra a redução de ganho
            // na energia pra o duck puxar de volta (~5 dB = duck cheio)
            float grDb = 0.0f;
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                if (auto* ms = dynamic_cast<rasgo::modular::Master*>(
                        &rack_.graph.node(i)))
                    grDb = std::max(grDb, ms->gainReductionDb());
            const float energy = std::min(1.0f, std::max(
                rack_.outRms.load(std::memory_order_relaxed) * 2.2f,
                grDb * 0.18f));
            // o LUFS de curto prazo da saída guia o chão e teto da mão
            rack_.motion.setLoudnessTarget(rasgo::panel::kSeedTargetLufs);
            rack_.motion.tick(rack_.graph, 1.0f / 30.0f, energy,
                              rack_.lufsS.load(std::memory_order_relaxed));
            // A mão do VARIA na partitura (10/11/2026): 1×/s, cada fibra que
            // andou mais de 2 % do curso desde a última anotação. Sem isto
            // uma tomada com o VARIA ligado não se reconstrói pelo .score.txt.
            if (rack_.recording.load(std::memory_order_relaxed)
                && ++variaScoreTick_ >= 30) {
                variaScoreTick_ = 0;
                const double t = rack_.recElapsed();
                // fibras novas (seed trocada, módulo adicionado): recomeça
                // a referência sem anotar o salto — a troca já está na
                // partitura pelo seu próprio evento
                if (rack_.motion.generation() != variaGen_) {
                    variaGen_ = rack_.motion.generation();
                    variaLogged_.clear();
                }
                std::size_t i = 0;
                rack_.motion.forEachFiber([&](std::size_t node, const std::string& pid,
                                              float v, float lo, float hi) {
                    if (i >= variaLogged_.size()) { variaLogged_.push_back(v); ++i; return; }
                    const float last = variaLogged_[i];
                    if (std::fabs(v - last) > 0.02f * std::max(1e-4f, hi - lo)) {
                        std::lock_guard<std::mutex> lk(rack_.gmx);
                        rack_.score.parameterChange(t, node, pid, last, v, /*byVaria=*/true);
                        variaLogged_[i] = v;
                    }
                    ++i;
                });
            }
        }
        for (const auto& [id, sc] : rack_.scopeSnap)
            if (rack_.graph.node(id).type() == "MASTER")
                vu = std::max(vu, sc.peak());

        header_.setReadout(view_->visibleModuleCount(), rack_.shown.size(),
                           rack_.graph.cableCount(), vu, rack_.motionOn,
                           rack_.recording.load(std::memory_order_relaxed),
                           static_cast<double>(rack_.recFrames.load(std::memory_order_relaxed))
                               / static_cast<double>(sampleRate_));
        tickLearn();
        pollRecAutoStop();
        view_->setPaletteHover(palette_.hoveredType());

        // sob o tutorial/SOBRE o rack fica coberto pelo véu: repintá-lo a
        // 30 fps só atrasava a rolagem e o FECHAR (o som segue normal)
        const int every = maestrucBudget_ == 0 ? 1 : (maestrucBudget_ == 1 ? 2 : 4);
        const bool drawNow = (++budgetFrame_ % every) == 0;
        if (!overlay_.isVisible()) {
            if (drawNow) {
                view_->repaint();
                header_.repaint();
            }
        } else if (overlay_.mode() == OverlayView::Mode::about) {
            overlay_.repaint();   // as leituras ao vivo do SOBRE (LUFS, blocos)
        }

        // `RASGO_DIAG=1`: imprime no terminal, a cada 10 s, quantos blocos
        // de áudio se perderam (o mesmo número do SOBRE). Existe para medir
        // a disputa do `gmx` entre interface e áudio (estalos relatados em
        // 2-3 out. 2026: 2247 blocos perdidos numa sessão).
        if (diag_ && ++diagFrames_ >= 300) {
            diagFrames_ = 0;
            std::fprintf(stderr, "[diag] blocos perdidos: %u\n",
                         rack_.starvedBlocks.load(std::memory_order_relaxed));
        }
    }
    const bool diag_ = std::getenv("RASGO_DIAG") != nullptr;
    int diagFrames_ = 0;

    // Caixa LEARN: o que está sob o mouse — um widget do rack, o corpo de
    // um módulo, ou uma linha da paleta. O conteúdo só troca depois de 1 s
    // parado sobre o MESMO objeto (senão pisca a cada movimento), e fora
    // de qualquer objeto mantém o último. Regra do painel X11.
    void tickLearn() {
        // F1/clicar no LEARN fixa o verbete para ler com o teclado.
        // Mover o mouse por outros módulos não troca o texto nessa leitura.
        if (palette_.hasKeyboardFocus(false) || header_.hasKeyboardFocus(false)) return;
        RackView::LearnHit hit;
        const auto mp = juce::Desktop::getInstance().getMainMouseSource()
                            .getScreenPosition().roundToInt();
        const auto inView = view_->getLocalPoint(nullptr, mp);
        if (viewport_.getScreenBounds().contains(mp) || view_->editingParameter())
            hit = view_->learnAt(inView);
        else if (header_.getScreenBounds().contains(mp)) {
            const auto action = header_.helpAt(header_.getLocalPoint(nullptr, mp));
            if (action)
                if (const auto* row = rasgo::panel::headerHelp(*action))
                    hit = {&row->entries[static_cast<std::size_t>(rasgo::panel::langIndex(lang_))],
                           u8(rasgo::panel::tr(row->title, lang_)), std::string("header|") + row->key,
                           header_.helpValue(*action)};
        }
        if (hit.entry == nullptr) {
            const std::string& t = palette_.hoveredType();
            if (!t.empty())
                if (const auto* e = rasgo::panel::lookupLearnModule(t, lang_))
                    hit = {e, u8(t), "pal|" + t};
        }

        // Dwell de 1 s: o texto troca depois de UM SEGUNDO parado sobre o
        // MESMO objeto (jack, controle ou corpo/nome do módulo). Sem isso
        // a caixa pisca a cada movimento do mouse.
        //
        // A contagem NÃO reinicia quando o ponteiro fica sobre nada: as
        // pegadas dos widgets têm folga entre si, e atravessar um vão de
        // um pixel zerava o relógio — na prática o segundo quase nunca
        // fechava. Só um objeto DIFERENTE reinicia.
        const auto now = std::chrono::steady_clock::now();
        if (hit.key.empty()) return;              // nada sob o mouse: espera
        if (hit.key != learnKey_) {
            learnKey_ = hit.key;
            learnSince_ = now;
            if (!view_->editingParameter()) return;
        }
        if (view_->editingParameter()) palette_.clearNotice();
        if ((view_->editingParameter() || now - learnSince_ >= kLearnDwell)
            && !palette_.noticeActive())
            palette_.setLearn(hit.entry, hit.title, hit.key, hit.value);
    }

    static constexpr auto kLearnDwell = std::chrono::milliseconds(1000);

    // Entropia de várias fontes independentes + splitmix64, como no painel
    // X11: o relógio sozinho podia repetir entre acionamentos rápidos.
    std::uint64_t nextRandomSeed() {
        static std::random_device rd;
        std::uint64_t s = (static_cast<std::uint64_t>(rd()) << 32) ^ rd();
        s ^= static_cast<std::uint64_t>(
            std::chrono::steady_clock::now().time_since_epoch().count());
        s ^= lastSeed_ * 0x9E3779B97F4A7C15ULL;
        s += 0x9E3779B97F4A7C15ULL;
        s = (s ^ (s >> 30)) * 0xBF58476D1CE4E5B9ULL;
        s = (s ^ (s >> 27)) * 0x94D049BB133111EBULL;
        lastSeed_ = s ^ (s >> 31);
        return lastSeed_;
    }

    // `userApplicationDataDirectory` em vez do XDG cru do painel X11: no
    // Linux dá o MESMO `~/.local/share` (patches intercambiáveis entre os
    // dois front-ends), e no macOS/Windows dá o lugar nativo em vez de
    // espalhar um diretório de convenção Linux por lá.
    static juce::File dataDir() {
        return applicationDataDir();
    }

    // Tira um módulo da CASE sem tocar nos outros cabos: desliga só os que
    // encostam nele; o nó fica órfão no grafo (silencioso, sem custo de
    // DSP, porque `setActiveOutput` poda o que não chega à saída). Mesma
    // semântica do painel X11 — remover da vista não é apagar do patch.
    void removeModule(std::size_t id, const bool pushUndo = true) {
        if (pushUndo) rack_.pushUndo();
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            for (std::size_t i = rack_.graph.cableCount(); i-- > 0;) {
                const auto& c = rack_.graph.cable(i);
                if (c.source().node == id || c.target().node == id)
                    rack_.graph.disconnect(c.target().node, c.target().port);
            }
            rack_.reprepare();
            rack_.shown.erase(
                std::remove(rack_.shown.begin(), rack_.shown.end(), id),
                rack_.shown.end());
            rack_.scopes.erase(id);
            rack_.scopeSnap.erase(id);
            rack_.panelCache.erase(id);
        }
        rack_.populateMotion();
        syncSignalIn();
        view_->refresh();
    }

    void addModule(const std::string& type) {
        // instâncias (11/11/2026): o que é do rack inteiro não duplica, e os
        // demais vão até `kMaxInstances` cópias (ver `panel/Instances.hpp`)
        {
            rasgo::panel::AddRefusal why;
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                why = rasgo::panel::canAddInstance(rack_.graph, rack_.shown, type);
            }
            if (why != rasgo::panel::AddRefusal::none) {
                palette_.setNotice(u8(type + rasgo::panel::tr(
                    why == rasgo::panel::AddRefusal::singleton
                        ? rasgo::panel::strings::instanceSingle
                        : rasgo::panel::strings::instanceMax, lang_)));
                return;
            }
        }
        rack_.pushUndo();
        std::size_t newId = static_cast<std::size_t>(-1);
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            auto n = rasgo::panel::makeModule(type);
            if (!n) return;
            const std::size_t id = rack_.graph.add(std::move(n));
            const auto at = rasgo::panel::moduleInsertionIndex(
                rack_.shown, type,
                [this](std::size_t i) { return rack_.graph.node(i).type(); });
            rack_.shown.insert(rack_.shown.begin() + static_cast<std::ptrdiff_t>(at), id);
            rack_.scopes[id];
            rack_.byType[type] = id;
            // Um MASTER novo, com a saída de som vazia (o anterior foi
            // removido), vai direto à saída — ela não aparece no rack e
            // não teria como ser cabeada à mão (ver `Rack::clearCables`).
            if (type == "MASTER") {
                bool saidaLigada = false;
                for (std::size_t i = 0; i < rack_.graph.cableCount(); ++i)
                    if (rack_.graph.cable(i).target().node == rack_.sink)
                        saidaLigada = true;
                if (!saidaLigada)
                    try { rack_.graph.connect(id, 0, rack_.sink, 0); } catch (...) {}
            }
            rack_.reprepare();
            newId = id;
        }
        if (newId != static_cast<std::size_t>(-1)) view_->markPending(newId);
        rack_.populateMotion();
        syncSignalIn();
        view_->refresh();
    }

    // Carregar um `.rmp`. O formato é o do motor (`serialize`), então um
    // patch salvo no painel X11 abre aqui e vice-versa — no Linux os dois
    // front-ends inclusive gravam no mesmo diretório.
    bool loadPatch(const juce::File& path) {
        if (!path.existsAsFile()) return false;
        return applyPatchText(path.loadFileAsString().toStdString(),
                              path.getFullPathName());
    }

    // Instala um patch a partir do texto serializado. Serve pro `.rmp` e
    // pro DESFAZER — que é a mesma operação: uma fotografia do grafo
    // voltando a ser o grafo.
    bool applyPatchText(const std::string& text, const juce::String& origem) {

        // ordem de exibição e SEED, se o arquivo trouxer
        std::vector<std::size_t> ord;
        std::uint64_t seedInFile = 0;
        {
            std::istringstream is(text);
            std::string line;
            while (std::getline(is, line)) {
                if (line.rfind("panel shown", 0) == 0) {
                    std::istringstream ls(line);
                    std::string a, b;
                    std::size_t id = 0;
                    ls >> a >> b;
                    while (ls >> id) ord.push_back(id);
                } else if (line.rfind("seed ", 0) == 0) {
                    // `savePatch`/`snapshot` SEMPRE escreveram esta linha e
                    // o carregador nunca a lia. Efeito: desfazer uma troca
                    // de seed restaurava o patch certo e deixava o NÚMERO
                    // do anterior na tela — a caixa passava a mentir sobre
                    // qual patch está soando, que é justamente a única
                    // coisa que ela existe pra dizer.
                    seedInFile = std::strtoull(line.c_str() + 5, nullptr, 10);
                }
            }
        }
        try {
            SignalGraph g2 = SignalGraph::deserialize(text, patchFactory);
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                rack_.graph = std::move(g2);
                rack_.invalidatePanels();   // ids passam a significar outra coisa
                rack_.sink = 0;
                for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                    if (rack_.graph.node(i).type() == "OUT") rack_.sink = i;
                rack_.shown.clear();
                // Validar os ids do arquivo NÃO é paranoia: `shown` é
                // percorrido pelo thread de áudio (`feedScopes`,
                // `collectNotes`) e `SignalGraph::node()` é `nodes_.at()`,
                // que LANÇA. Um `.rmp` de um patch maior — ou corrompido —
                // derrubaria o áudio com uma exceção escapando do
                // callback. Ids fora de faixa são descartados.
                if (!ord.empty()) {
                    for (const auto id : ord)
                        if (id < rack_.graph.nodeCount()
                            && rack_.graph.node(id).type() != "OUT")
                            rack_.shown.push_back(id);
                }
                if (rack_.shown.empty())
                    for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                        if (rack_.graph.node(i).type() != "OUT")
                            rack_.shown.push_back(i);
                rack_.byType.clear();
                for (const auto id : rack_.shown)
                    rack_.byType[rack_.graph.node(id).type()] = id;
                rack_.scopes.clear();
                rack_.scopeSnap.clear();
                rack_.cableSnap.clear();
                rack_.graph.prepare(static_cast<float>(sampleRate_), 2, blockSize_);
                // o move zerou o alvo ativo — reancorar, senão não sai som
                rack_.graph.setActiveOutput(rack_.sink);
                rack_.curSeed = seedInFile;   // 0 = patch editado à mão
                rack_.allocScopes();
                rack_.populateMotion();
                rack_.snapshotCables();
            }
            view_->resetForPatch();
            palette_.setLearn(nullptr, {});
            learnKey_.clear();
            syncSignalIn();
            view_->refresh();
            std::fprintf(stderr, "[patch] %s\n", origem.toRawUTF8());
            return true;
        } catch (const std::exception& e) {
            std::fprintf(stderr, "[patch] falhou ao carregar: %s\n", e.what());
            return false;
        }
    }

    // `OUT` é o sink deste app, não vem do catálogo de módulos
    static std::unique_ptr<Signal> patchFactory(const std::string& t) {
        if (t == "OUT") return std::make_unique<Out>();
        return rasgo::panel::makeModule(t);
    }

    static juce::String bankPatchName(std::uint64_t seed, juce::int64 epochSeconds) {
        return seed ? "seed-" + juce::String(static_cast<juce::uint64>(seed))
                    : "patch-" + juce::String(epochSeconds);
    }

    // ---- preferências -------------------------------------------------
    bool validatePatchSwap() {
        // Exercita o caso do crash: inspector aberto sobre um cabo do patch
        // antigo; em seguida um grafo menor substitui aquele patch antes
        // do próximo tick. Toda a prova ocorre na configuração de exportação.
        if (!panelExport_) return false;
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            rack_.snapshotCables();
        }
        if (rack_.cableSnap.empty()
            || !view_->openInspectorForAudit(rack_.cableSnap.size() - 1)) return false;
        const auto before = view_->createComponentSnapshot(view_->getLocalBounds());
        SignalGraph smaller;
        smaller.add(std::make_unique<Out>());
        if (!applyPatchText(smaller.serialize(), "auditoria isolada de troca de patch"))
            return false;
        const auto after = view_->createComponentSnapshot(view_->getLocalBounds());
        const bool valid = before.isValid() && after.isValid()
            && rack_.graph.nodeCount() == 1 && rack_.cableSnap.empty()
            && !view_->inspectorOpenForAudit() && view_->visibleModuleCount() == 0;
        std::fprintf(stderr, "[patch-swap] inspector e snapshots do grafo anterior: %s\n",
                     valid ? "limpos" : "FALHA");
        return valid;
    }

    bool validateRackView() {
        // Um patch com um módulo órfão torna observável a diferença entre
        // SAÍDA e TODOS. Exercita o mesmo despacho do botão, sem áudio nem
        // preferências pessoais (a exportação usa configuração isolada).
        if (!panelExport_) return false;
        view_->setOutputOnly(false);
        const auto exampleAll = view_->visibleModuleCount();
        view_->setOutputOnly(true);
        const auto exampleOutput = view_->visibleModuleCount();
        std::fprintf(stderr, "[rack-view] exemplo: TODOS %zu, SAIDA %zu\n",
                     exampleAll, exampleOutput);
        SignalGraph audit;
        const auto drum = audit.add(rasgo::panel::makeModule("DRUM"));
        const auto master = audit.add(rasgo::panel::makeModule("MASTER"));
        audit.add(rasgo::panel::makeModule("NOISE"));
        const auto output = audit.add(std::make_unique<Out>());
        audit.connect(drum, 0, master, 0);
        audit.connect(master, 0, output, 0);
        if (!applyPatchText(audit.serialize(), "auditoria isolada RACK")) return false;
        view_->setOutputOnly(false);
        syncHeader();
        const auto allBefore = view_->visibleModuleCount();
        header_.trigger(HeaderBar::Act::rackView);
        const auto outputCount = view_->visibleModuleCount();
        header_.trigger(HeaderBar::Act::rackView);
        const auto allAfter = view_->visibleModuleCount();
        const bool valid = allBefore == 3 && outputCount == 2 && allAfter == 3
            && !view_->outputOnly() && rack_.shown.size() == 3;
        std::fprintf(stderr, "[rack-view] TODOS %zu -> SAIDA %zu -> TODOS %zu: %s\n",
                     allBefore, outputCount, allAfter, valid ? "ok" : "FALHA");
        return valid;
    }

    bool validateGuidanceExport(const juce::File& directory) {
        // Só é chamado no modo de exportação isolado, antes de abrir áudio.
        if (!panelExport_) return false;
        const auto original = reading_;
        const juce::Point<int> originalSize(getWidth(), getHeight());
        const auto originalLanguage = lang_;
        int errors = 0;
        if (bankPatchName(std::numeric_limits<std::uint64_t>::max(), 123)
                != "seed-18446744073709551615"
            || bankPatchName(0, 123) != "patch-123") ++errors;
        for (const int width : {1024, 1920}) {
            for (int size = 0; size < 3; ++size) {
                reading_ = {size, size == 2};
                palette_.setReadingPreferences(reading_);
                setSize(width, 780); resized();
                const auto chrome = header_.createComponentSnapshot(header_.getLocalBounds());
                if (!chrome.isValid()) ++errors;
                errors += header_.auditGuidance();
                header_.keyPressed(juce::KeyPress(juce::KeyPress::F1Key));
                if (!palette_.hasKeyboardFocus(false)) ++errors;
                palette_.keyPressed(juce::KeyPress(juce::KeyPress::escapeKey));
                for (auto language : {rasgo::panel::Lang::en, rasgo::panel::Lang::pt,
                                      rasgo::panel::Lang::fr, rasgo::panel::Lang::es}) {
                    lang_ = language;
                    for (const auto& row : rasgo::panel::headerHelpRows()) {
                        showHeaderHelp(row.action);
                        if (palette_.readingState().entry != &row.entries[static_cast<std::size_t>(
                                rasgo::panel::langIndex(language))]) ++errors;
                    }
                }
                const auto pref = dataDir().getChildFile("reading-ui");
                if (!pref.replaceWithText(u8(reading_.serialize()))
                    || rasgo::panel::ReadingPreferences::parse(pref.loadFileAsString().toStdString())
                           .serialize() != reading_.serialize()) ++errors;
                if (size == 2) {
                    lang_ = rasgo::panel::Lang::pt;
                    palette_.setLanguage(lang_); syncHeader();
                    showHeaderHelp(HeaderBar::Act::bank);
                    const auto image = createComponentSnapshot(getLocalBounds());
                    juce::FileOutputStream stream(directory.getChildFile(
                        "reading-" + juce::String(width) + ".png"));
                    if (!stream.openedOk()) { ++errors; continue; }
                    stream.setPosition(0); stream.truncate();
                    juce::PNGImageFormat png;
                    if (!png.writeImageToStream(image, stream)) ++errors;
                }
            }
        }
        reading_ = original; lang_ = originalLanguage;
        palette_.setReadingPreferences(reading_); palette_.setLanguage(lang_);
        dataDir().getChildFile("reading-ui").replaceWithText(u8(reading_.serialize()));
        setSize(originalSize.x, originalSize.y); resized(); syncHeader();
        std::fprintf(stderr, "[guidance] 2 widths / 3 sizes / 4 languages / 22 topics; errors=%d\n", errors);
        return errors == 0;
    }

    void showHeaderHelp(HeaderBar::Act action) {
        if (const auto* row = rasgo::panel::headerHelp(action)) {
            palette_.clearNotice();
            learnKey_ = std::string("header|") + row->key;
            palette_.setLearn(&row->entries[static_cast<std::size_t>(rasgo::panel::langIndex(lang_))],
                u8(rasgo::panel::tr(row->title, lang_)), learnKey_, header_.helpValue(action));
        }
    }

    void showReadingMenu() {
        using rasgo::panel::L4;
        const auto label = [this](L4 text) { return u8(rasgo::panel::tr(text, lang_)); };
        juce::PopupMenu menu;
        menu.addSectionHeader(label({"LEARN reading", "Leitura do LEARN", "Lecture du LEARN", "Lectura del LEARN"}));
        const L4 names[] = {
            {"Standard — 12 px", "Padrão — 12 px", "Standard — 12 px", "Normal — 12 px"},
            {"Large — 14 px", "Grande — 14 px", "Grand — 14 px", "Grande — 14 px"},
            {"Larger — 16 px", "Maior — 16 px", "Plus grand — 16 px", "Mayor — 16 px"}};
        for (int i = 0; i < 3; ++i) menu.addItem(i + 1, label(names[i]), true, reading_.validSize() == i);
        menu.addSeparator();
        menu.addItem(4, label({"White reading text", "Texto de leitura branco", "Texte de lecture blanc", "Texto de lectura blanco"}), true, reading_.whiteText);
        menu.addItem(5, label({"Restore reading defaults", "Restaurar padrão de leitura", "Rétablir la lecture par défaut", "Restaurar lectura predeterminada"}));
        const juce::Component::SafePointer<MainComponent> self(this);
        menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&palette_)
            .withTargetScreenArea(palette_.localAreaToGlobal(palette_.readingButton()))
            .withMinimumWidth(270).withStandardItemHeight(28), [self](int chosen) {
                if (self == nullptr || chosen == 0) return;
                if (chosen >= 1 && chosen <= 3) self->reading_.size = chosen - 1;
                else if (chosen == 4) self->reading_.whiteText = !self->reading_.whiteText;
                else if (chosen == 5) self->reading_ = {};
                else return;
                self->palette_.setReadingPreferences(self->reading_);
                self->resized();
                const bool saved = self->dataDir().getChildFile("reading-ui")
                    .replaceWithText(u8(self->reading_.serialize()));
                if (!saved) {
                    const rasgo::panel::L4 error{
                        "Reading changed, but the preference could not be saved.",
                        "Leitura alterada, mas não foi possível salvar a preferência.",
                        "Lecture modifiée, mais la préférence n'a pas pu être enregistrée.",
                        "Lectura cambiada, pero no se pudo guardar la preferencia."};
                    self->palette_.setNotice(u8(rasgo::panel::tr(error, self->lang_)));
                }
            });
    }

    // Idioma e vista do rack em arquivos próprios de UMA linha, separados
    // do patch: sobrevivem a abrir num seed novo, não só ao `--resume`.
    // Mesma divisão do painel X11 — preferência de quem usa não é estado
    // do documento.
    void loadPrefs() {
        const auto reading = dataDir().getChildFile("reading-ui");
        if (reading.existsAsFile() && reading.getSize() <= 64)
            reading_ = rasgo::panel::ReadingPreferences::parse(reading.loadFileAsString().toStdString());
        const auto lf = dataDir().getChildFile("ui-lang");
        if (lf.existsAsFile())
            lang_ = rasgo::panel::langFromCode(
                lf.loadFileAsString().trim().toStdString());
        else
            // Primeira abertura: o idioma do sistema ("pt", "fr", "es";
            // qualquer outro cai no inglês). Antes abria em português para
            // todo mundo, e quem não lê português precisava achar sozinho o
            // botão de idioma (auditoria de idiomas, 3 out. 2026).
            lang_ = rasgo::panel::langFromCode(
                juce::SystemStats::getUserLanguage().substring(0, 2)
                    .toLowerCase().toStdString());
        const auto rf = dataDir().getChildFile("rack-view");
        if (rf.existsAsFile())
            rackOutputPref_ = rf.loadFileAsString().trim() == "output";
        const auto cf = dataDir().getChildFile("rack-compact");
        if (cf.existsAsFile()) rack_.compact = cf.loadFileAsString().trim() == "1";
        const auto sf = dataDir().getChildFile("startup");
        if (sf.existsAsFile())
            startMode_ = rasgo::panel::startModeFromCode(
                sf.loadFileAsString().trim().toStdString());
    }
    void saveStartPref() const {
        dataDir().getChildFile("startup")
            .replaceWithText(rasgo::panel::startModeCode(startMode_));
    }
    // "sessão aberta": criado ao abrir, apagado ao fechar normalmente. Se
    // ele já existe na abertura, a sessão anterior caiu ou foi derrubada —
    // e a próxima abre sem cabos (StartupPolicy.hpp, segurança).
    juce::File openMarker() const { return dataDir().getChildFile("sessao-aberta"); }
    void saveLangPref() const {
        dataDir().getChildFile("ui-lang")
            .replaceWithText(u8(rasgo::panel::langCode(lang_)));
    }
    void saveCompactPref() const {
        if (kPlugin) return;   // como a vista RACK: o plugin não muda a do aplicativo
        dataDir().getChildFile("rack-compact").replaceWithText(rack_.compact ? "1" : "0");
    }
    void saveRackViewPref() const {
        if (kPlugin) return;   // a vista do plugin não muda a do aplicativo
        dataDir().getChildFile("rack-view")
            .replaceWithText(view_->outputOnly() ? "output" : "all");
    }

    // ---- SIGNAL-IN: áudio e MIDI de fora ------------------------------
    // Abrir entrada de áudio e MIDI só quando o patch TEM um SIGNAL-IN é
    // decisão de projeto, não economia: o Rasgo Modular soa sozinho, e
    // MIDI/áudio são adaptadores opcionais. Pedir microfone a quem nunca
    // vai usar é ruído — e no macOS é um diálogo de permissão do sistema
    // aparecendo sem motivo. Mesma regra do `syncSignalIn` do painel X11.
    void syncSignalIn() {
        if (panelExport_) return;
        // "Presente" = alguma SAÍDA do SIGNAL-IN está cabeada. Até a
        // v0.1.2 bastava o módulo existir no grafo — e o rack nasce com
        // um de cada módulo, então o app abria o microfone e TODOS os
        // MIDI em toda abertura, contra a própria regra (e no construtor,
        // antes da janela: suspeito do fechamento no arranque relatado no
        // Windows, Audiofanzine 3 out. 2026). O timer reavalia a cada
        // meio segundo, então ligar ou cortar o cabo abre ou fecha a
        // entrada sem precisar de gancho em cada gesto.
        // O SIGNAL-IN abre o áudio de entrada e o MIDI; o POLY-IN (20/11/2026)
        // só o MIDI — com ele sozinho, nenhum microfone é pedido.
        bool audioIn = false, midiIn = false;
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i) {
                const std::string ty = rack_.graph.node(i).type();
                if (ty != "SIGNAL-IN" && ty != "POLY-IN") continue;
                // e com o ON ligado (nasce desligado: v0.1.3)
                if (rack_.graph.node(i).parameterValue("listen") < 0.5f) continue;
                bool cabled = false;
                for (std::size_t c = 0; c < rack_.graph.cableCount(); ++c)
                    if (rack_.graph.cable(c).source().node == i) { cabled = true; break; }
                if (!cabled) continue;
                midiIn = true;
                if (ty == "SIGNAL-IN") audioIn = true;
            }
        }
        const bool present = midiIn;
        if (present == signalIn_.load() && audioIn == audioIn_) return;
        const bool midiChanged = present != signalIn_.load();
        signalIn_.store(present);

        // canais de entrada: trocar reabre o dispositivo, por isso só é
        // feito quando o estado de fato muda
        if (audioIn != audioIn_) {
            audioIn_ = audioIn;
            setAudioChannels(audioIn ? 2 : 0, 2);
        }
        if (!midiChanged) return;

        if (present && !kPlugin) {   // no plugin, o MIDI vem da DAW
            for (const auto& d : juce::MidiInput::getAvailableDevices()) {
                if (auto in = juce::MidiInput::openDevice(d.identifier, this)) {
                    in->start();
                    midiIns_.add(std::move(in));
                }
            }
            if (midiIns_.isEmpty())
                std::fprintf(stderr, "[signal-in] nenhuma entrada MIDI encontrada\n");
        } else {
            for (auto* in : midiIns_) in->stop();
            midiIns_.clear();
        }
    }

    // Chamado pelo thread de MIDI do JUCE, não pelo de áudio nem pelo de
    // interface. Até 20/11/2026 tomava o `gmx` com `try_lock` e DESCARTAVA
    // o evento se a interface estivesse com o grafo — tolerável para um
    // CC, não para o MIDI clock (24 por semínima: cada um perdido atrasa o
    // patch). Agora o evento vai para um anel próprio do app (`midiRing_`,
    // com um mutex só entre as entradas MIDI) e o áudio o entrega aos
    // SIGNAL-IN no começo de cada bloco, já sob o `gmx`. Nada se perde, e o
    // áudio nunca espera: se uma entrada MIDI estiver escrevendo, o áudio
    // deixa para o bloco seguinte. Mensagens de 1 byte (clock, start,
    // continue, stop) agora passam; SysEx (0xF0) e os demais comuns de
    // sistema, não.
    void handleIncomingMidiMessage(juce::MidiInput*,
                                   const juce::MidiMessage& msg) override {
        if (!signalIn_.load(std::memory_order_relaxed)) return;
        const auto* raw = msg.getRawData();
        const int size = msg.getRawDataSize();
        if (size < 1) return;
        const std::uint8_t st = raw[0];
        if (st < 0x80) return;
        if (st >= 0xF0 && st != 0xF2 && st < 0xF8) return;   // SysEx etc.
        const std::uint8_t d1 = size > 1 ? raw[1] : 0;
        const std::uint8_t d2 = size > 2 ? raw[2] : 0;
        // carimbo: o JUCE marca a chegada em segundos do contador de
        // milissegundos de alta resolução; sem carimbo, agora
        double ts = msg.getTimeStamp();
        if (!(ts > 0.0)) ts = juce::Time::getMillisecondCounterHiRes() * 0.001;
        pushMidiEvent(st, d1, d2, ts);
    }

    void pushMidiEvent(const std::uint8_t st, const std::uint8_t d1,
                       const std::uint8_t d2, const double ts) {
        std::lock_guard<std::mutex> lk(midiMx_);
        if (midiW_ - midiR_ >= midiRing_.size()) return;      // anel cheio
        midiTs_[midiW_ % midiRing_.size()] = ts;
        midiRing_[midiW_ % midiRing_.size()] =
            (static_cast<std::uint32_t>(st) << 16)
            | (static_cast<std::uint32_t>(d1) << 8) | d2;
        ++midiW_;
    }

    // No áudio, sob o `gmx`: entrega o MIDI pendente aos SIGNAL-IN.
    void deliverMidi() {
        std::unique_lock<std::mutex> lk(midiMx_, std::try_to_lock);
        if (!lk || midiR_ == midiW_) return;
        while (midiR_ != midiW_) {
            const std::uint32_t ev = midiRing_[midiR_ % midiRing_.size()];
            // quando, em amostras, relativo ao começo deste bloco: o bloco
            // começa a soar em `blockWall_` (início do callback + o que já
            // saiu nele); o evento, em `midiTs_`
            const float off = static_cast<float>(
                (midiTs_[midiR_ % midiRing_.size()] - blockWall_) * sampleRate_);
            ++midiR_;
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i) {
                auto& nd = rack_.graph.node(i);
                if (auto* si = dynamic_cast<rasgo::modular::SignalIn*>(&nd))
                    si->pushMidi(static_cast<std::uint8_t>(ev >> 16),
                                 static_cast<std::uint8_t>(ev >> 8),
                                 static_cast<std::uint8_t>(ev), off);
                else if (auto* pi = dynamic_cast<rasgo::modular::PolyIn*>(&nd))
                    pi->pushMidi(static_cast<std::uint8_t>(ev >> 16),
                                 static_cast<std::uint8_t>(ev >> 8),
                                 static_cast<std::uint8_t>(ev));
            }
        }
    }

    // ABRIR um `.rmp`. Até 2026-09-15 o BANCO era um botão que só
    // escrevia: os patches iam pra `patches/` e NÃO havia como reabri-los
    // por dentro do app — o único caminho de carga era a variável
    // `RASGO_RESUME=1` com o `session.rmp`. Uma gaveta sem puxador.
    //
    // O seletor começa na pasta do banco, mas aceita qualquer `.rmp`:
    // trocar patch com outra pessoa é o mesmo gesto que reabrir o próprio.
    void openPatchDialog() {
        auto dir = dataDir().getChildFile("patches");
        dir.createDirectory();
        chooserOpen_ = true;
        chooser_ = std::make_unique<juce::FileChooser>(
            u8(rasgo::panel::tr(rasgo::panel::strings::openPatch, lang_)),
            dir, "*.rmp");
        chooser_->launchAsync(
            juce::FileBrowserComponent::openMode
                | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc) {
                chooserOpen_ = false;
                const juce::File f = fc.getResult();
                if (f == juce::File{}) return;      // cancelou
                rack_.pushUndo();                   // abrir é desfazível
                if (!loadPatch(f)) {
                    std::fprintf(stderr, "[patch] não abriu: %s\n",
                                 f.getFullPathName().toRawUTF8());
                    return;
                }
                seed_ = rack_.curSeed;
                syncHeader();
                grabKeyboardFocus();
            });
    }

    // REC. As GRAVAÇÕES não vão pro diretório de dados: vão pra a pasta de
    // música do usuário, como no painel X11 (`RASGO_REC_DIR` sobrepõe) —
    // são obra, não estado interno do app.
    // `RASGO_REC_TAP` = post (padrão) · pre · both
    static Rack::RecTap tapFromEnv() {
        const char* v = std::getenv("RASGO_REC_TAP");
        if (v == nullptr) return Rack::RecTap::post;
        const std::string t = v;
        if (t == "pre")  return Rack::RecTap::pre;
        if (t == "both") return Rack::RecTap::both;
        return Rack::RecTap::post;
    }

    static juce::File recDir() {
        if (const char* over = std::getenv("RASGO_REC_DIR"); over && *over) {
            juce::File d(juce::String::fromUTF8(over));
            d.createDirectory();
            return d;
        }
        auto d = juce::File::getSpecialLocation(juce::File::userMusicDirectory)
                     .getChildFile("RasgoModular");
        d.createDirectory();
        return d;
    }

    void toggleRec() {
        if (rack_.recording.load()) { finishRec(); return; }
        startRec();
    }

    // A gravação pode parar SOZINHA quando a reserva enche (o thread de
    // áudio baixa o atômico pra nunca realocar em tempo real). Sem
    // perceber isso, o próximo clique em REC caía no ramo de INÍCIO e
    // limpava o buffer: a tomada inteira ia pro lixo em silêncio. O timer
    // vigia a transição e finaliza o arquivo.
    void pollRecAutoStop() {
        const bool on = rack_.recording.load(std::memory_order_relaxed);
        if (recWasOn_ && !on) {
            std::fprintf(stderr, "[rec] reserva cheia — tomada encerrada\n");
            finishRec();
        }
        recWasOn_ = rack_.recording.load(std::memory_order_relaxed);
    }

    std::uint64_t recSeed_ = 0;   // seed no início da tomada
    int variaScoreTick_ = 0;      // a mão do VARIA na partitura, 1×/s
    std::vector<float> variaLogged_;   // último valor anotado por fibra
    std::uint64_t variaGen_ = 0;       // geração das fibras anotadas
    float variaAmountLogged_ = -1.0f;  // última intensidade anotada

    void startRec() {
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            rack_.recBuf.clear();
            rack_.recPreBuf.clear();
            rack_.recFrames.store(0, std::memory_order_relaxed);
            rack_.recTap = tapFromEnv();
            rack_.reserveRec();
            rack_.findMasterTap();
            // t = 0 da tomada: a fiação inteira, pra o score dizer de onde
            // o som partiu e não só o que mudou depois
            rack_.score.clear();
            for (std::size_t i = 0; i < rack_.graph.cableCount(); ++i) {
                const auto& c = rack_.graph.cable(i);
                rack_.score.connection(0.0, c.source().node, c.source().port,
                                       c.target().node, c.target().port);
            }
            // DICIONÁRIO da partitura: nomes de módulo, de porta e a
            // regulagem. Sem isto o `.score.txt` sai como `33:1 -> 38:2`
            // — cronologicamente correto e ilegível, que foi o relato do
            // autor na sessão de escuta de 23 set. 2026.
            rack_.score.setSeed(rack_.curSeed);
            recSeed_ = rack_.curSeed;   // vai para o nome do arquivo
            // ponto de partida da mão do VARIA nesta tomada, e o estado dele
            variaLogged_.clear();
            rack_.motion.forEachFiber([&](std::size_t, const std::string&, float v, float, float) {
                variaLogged_.push_back(v);
            });
            variaScoreTick_ = 0;
            variaGen_ = rack_.motion.generation();
            variaAmountLogged_ = rack_.motion.intensity();
            {
                char b[64];
                std::snprintf(b, sizeof b, "varia %s intensidade=%.2f",
                              rack_.motionOn ? "ligado" : "desligado",
                              static_cast<double>(rack_.motion.intensity()));
                rack_.score.instrument(0.0, b);
            }
            rack_.score.setSampleRate(sampleRate_);
            for (const auto id : rack_.shown) {
                auto& nd = rack_.graph.node(id);
                rasgo::panel::ScoreNodeInfo info;
                info.type = nd.type();
                for (std::size_t p = 0; p < nd.inputCount(); ++p)
                    info.inPorts.push_back(nd.inputDescriptor(p).name);
                for (std::size_t p = 0; p < nd.outputCount(); ++p)
                    info.outPorts.push_back(nd.outputDescriptor(p).name);
                for (const auto& pr : nd.parameters())
                    info.params.emplace_back(pr.descriptor.id, pr.value);
                rack_.score.describe(id, std::move(info));
            }
            {   // o sink também aparece nas ligações, então precisa de nome
                auto& so = rack_.graph.node(rack_.sink);
                rasgo::panel::ScoreNodeInfo info;
                info.type = so.type();
                for (std::size_t p = 0; p < so.inputCount(); ++p)
                    info.inPorts.push_back(so.inputDescriptor(p).name);
                rack_.score.describe(rack_.sink, std::move(info));
            }

            rack_.loudness.reset();   // o integrado é DA TOMADA
            rack_.recording.store(true);
        }
        recWasOn_ = true;
    }

    void finishRec() {
        rack_.recording.store(false);
        recWasOn_ = false;
        // nome por data/hora; se já existir (2ª tomada no mesmo segundo),
        // acrescenta -2, -3… — decidido ANTES da partitura, que agora
        // cita o arquivo de áudio no cabeçalho
        const juce::Time agora = juce::Time::getCurrentTime();
        // o número da seed no nome (pedido do autor, 9/11/2026): a seed em
        // que a tomada COMEÇOU; `manual` quando o patch foi editado à mão
        // (curSeed = 0). O `.score.txt` registra o resto da história.
        // Seed trocada durante a tomada → `-montage` depois da primeira
        // (decisão do autor, 10/11/2026: "uma forma de edição manual, mas
        // com uso de seeds"); o número sozinho não reproduz a tomada, a
        // partitura sim. REPOR na mesma seed não conta.
        bool montagem = false;
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            for (const auto& e : rack_.score.events())
                if (e.type == rasgo::panel::RasgoEvent::Type::Seed && e.seed != recSeed_)
                    montagem = true;
        }
        const juce::String stamp = agora.formatted("rec-%Y%m%d-%H%M%S")
            + (recSeed_ != 0
                   ? "-seed" + juce::String(std::to_string(recSeed_))
                   : juce::String("-manual"))
            + (montagem ? juce::String("-montage") : juce::String());
        juce::File out = recDir().getChildFile(stamp + ".wav");
        for (int n = 2; out.existsAsFile(); ++n)
            out = recDir().getChildFile(stamp + "-" + juce::String(n) + ".wav");

        std::vector<float> take, takePre;
        std::string scoreText, midiBytes;
        {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            take.swap(rack_.recBuf);
            takePre.swap(rack_.recPreBuf);
            // CABEÇALHO da partitura (pedido do autor, 3 out. 2026): quando,
            // com o quê, de quem. A data vem daqui — o gravador não lê
            // relógio, para os renders seguirem determinísticos.
            const double segundos = static_cast<double>(
                std::max(take.size(), takePre.size())) / 2.0 / sampleRate_;
            const int tz = agora.getUTCOffsetSeconds() / 60;
            const juce::String fuso = juce::String::formatted(
                "%c%02d%02d", tz < 0 ? '-' : '+', std::abs(tz) / 60, std::abs(tz) % 60);
            rack_.score.setHeader({
                {"data", (agora.formatted("%Y-%m-%d %H:%M:%S ") + fuso).toStdString()},
                {"audio", (out.getFileName() + " (24 bits, "
                           + juce::String(static_cast<int>(sampleRate_)) + " Hz, "
                           + juce::String(segundos, 1) + " s)").toStdString()},
                {"instrumento", std::string("Rasgo Modular ") + RASGO_MODULAR_BUILD},
                // literais PARTIDOS depois de cada \x: o escape hexadecimal
                // engole todo dígito hexa seguinte ("\xbac" de "Lúcio"), e
                // Clang e MSVC recusam — o rc2 caiu no macOS e no Windows
                {"autoria", "instrumento criado por L\xc3\xba" "cio Ara\xc3\xba" "jo "
                            "\xe2\x80\x94 fam\xc3\xad" "lia RASGO, rasgoinstruments.arquiviagem.net"},
                {"licenca", "instrumento sob GNU AGPL-3.0-or-later"},
                {"contato", "rasgo.instruments@gmail.com"},
            });
            scoreText = rack_.score.toText();
            // as notas do NOTE-OUT em .mid (23/11/2026, dossiê 38), no
            // andamento do primeiro CLOCK (ou 120)
            double bpm = 120.0;
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                if (rack_.graph.node(i).type() == "CLOCK") {
                    bpm = rack_.graph.parameterUserValue(i, "bpm");
                    break;
                }
            midiBytes = rasgo::panel::scoreToMidi(rack_.score.events(), bpm);
        }
        if (take.empty() && takePre.empty()) return;

        ++recCount_;

        // PCM 24 bits desde 21 set. 2026, quando o alvo de publicação foi
        // declarado (streaming). A tomada do músico não é o arquivo final
        // — vai ser comparada com o tap `pre-safety` e possivelmente
        // masterizada depois, e 16 bits jogariam fora resolução que não
        // volta. Sem dither: em 24 bits o degrau de quantização está bem
        // abaixo do ruído do material, então TPDF só somaria ruído sem
        // corrigir defeito nenhum (a justificativa longa está no
        // `WavWriter.hpp`).
        const auto write = [&](const juce::File& f, const std::vector<float>& v) {
            if (v.empty()) return;
            rasgo::modular::writeWav24(f.getFullPathName().toStdString(), v,
                                       static_cast<std::uint32_t>(sampleRate_), 2);
        };
        // O nome DIZ o tap. Um `.wav` sem essa marca seria uma armadilha:
        // dois arquivos da mesma tomada soando diferente sem explicação.
        if (!take.empty())
            write(rack_.recTap == Rack::RecTap::post
                      ? out
                      : out.getSiblingFile(out.getFileNameWithoutExtension()
                                           + ".post-safety.wav"), take);
        if (!takePre.empty())
            write(out.getSiblingFile(out.getFileNameWithoutExtension()
                                     + ".pre-safety.wav"), takePre);
        // versão de entrega a -14 LUFS (16/11/2026, saida-ref 1.1), da tomada
        // pós-safety (o que se ouviu), num fio próprio: a tela não espera
        if (!take.empty()) {
            const juce::File postFile = rack_.recTap == Rack::RecTap::post
                ? out : out.getSiblingFile(out.getFileNameWithoutExtension() + ".post-safety.wav");
            const juce::File streamingFile =
                out.getSiblingFile(out.getFileNameWithoutExtension() + ".streaming.wav");
            streamingPool_.addJob([copy = take, rate = sampleRate_,
                                   wav = streamingFile.getFullPathName().toStdString(),
                                   txt = streamingFile.withFileExtension("txt").getFullPathName().toStdString(),
                                   name = postFile.getFileName().toStdString()] {
                rasgo::modular::writeStreamingVersion(copy, rate, wav, txt, name);
            });
        }
        // o .score.txt vai ao lado, com o MESMO nome — é o par do áudio
        const juce::File scoreFile =
            out.getSiblingFile(out.getFileNameWithoutExtension() + ".score.txt");
        scoreFile.replaceWithText(u8(scoreText));
        if (!midiBytes.empty())
            out.getSiblingFile(out.getFileNameWithoutExtension() + ".mid")
                .replaceWithData(midiBytes.data(), midiBytes.size());
        std::fprintf(stderr, "[rec] %.1f s -> %s (+ %s)\n",
                     static_cast<double>(take.size()) / 2.0 / sampleRate_,
                     out.getFullPathName().toRawUTF8(),
                     scoreFile.getFileName().toRawUTF8());
    }

    void savePatch(const juce::File& path) {
        const std::string text = patchText();
        if (path.replaceWithText(u8(text)))
            std::fprintf(stderr, "[patch] salvo em %s\n",
                         path.getFullPathName().toRawUTF8());
    }

    // Um bloco do grafo. Disciplina de lock IDÊNTICA à do painel X11
    // (`panel_main.cpp:512`): o áudio NÃO espera a UI. Se a interface está
    // com o mutex (editando o grafo), reemite o último bloco com um fade —
    // zerar duro seria um degrau na onda, ou seja, um clique audível a
    // cada mexida na interface.
    void renderBlock() {
        std::unique_lock<std::mutex> lk(rack_.gmx, std::try_to_lock);
        // ESPERA CURTA antes de desistir (3 out. 2026). Desistir na
        // primeira tentativa perdia ~2 blocos por segundo num patch comum:
        // a interface segura o `gmx` por frações de milissegundo a cada
        // quadro (o VARIA mexe nos parâmetros sob ele), e o áudio, que
        // chega a cada ~6 ms, esbarrava nessas janelas. Cada bloco perdido
        // é uma queda de ~6 ms no som — muitas por minuto soavam como
        // estalos (relato do autor: 2247 perdidos numa sessão, e a
        // gravação limpa, porque o bloco perdido não entra nela). As
        // seções da interface são curtas; esperar até 1,5 ms dos ~6 ms do
        // bloco cobre quase todas sem arriscar o prazo do dispositivo.
        if (!lk) {
            const auto limite = std::chrono::steady_clock::now()
                              + std::chrono::microseconds(1500);
            while (!lk.try_lock() && std::chrono::steady_clock::now() < limite)
                std::this_thread::yield();
        }
        if (!lk.owns_lock()) {
            rack_.starvedBlocks.fetch_add(1, std::memory_order_relaxed);

            // FOME: a interface está com o grafo e não há bloco novo.
            //
            // Antes isto REPRODUZIA o bloco anterior com ganho menor, e
            // era essa a causa do estalo que o autor relatou em 23 set.
            // 2026: a primeira amostra do bloco repetido não tem relação
            // com a última que saiu, então há um SALTO na onda. Salto na
            // onda é clique, por definição — o fade de 0,86 por bloco
            // reduzia a amplitude do problema sem tocar na sua natureza.
            //
            // Agora o preenchimento CONTINUA de onde a onda parou e desce
            // até zero dentro do bloco. Não há descontinuidade no início
            // (começa exatamente no último valor emitido) nem no fim
            // (chega a zero), então não há o que estalar. O custo é uma
            // queda curta de volume em vez de um clique — que é o defeito
            // certo a ter quando falta dado: audível se acontecer muito,
            // inofensivo se acontecer pouco, e nunca confundível com som
            // do instrumento.
            //
            // O contador acima existe justamente para dizer se acontece
            // muito: ele aparece no cartão SOBRE.
            const float l0 = lastOutL_, r0 = lastOutR_;
            const float n = static_cast<float>(blockSize_);
            for (std::size_t i = 0; i < blockSize_; ++i) {
                const float k = 1.0f - static_cast<float>(i + 1) / n;
                carryL_[i] = l0 * k;
                carryR_[i] = r0 * k;
            }
            lastOutL_ = 0.0f;
            lastOutR_ = 0.0f;
            starve_ = 0.0f;   // a volta é por amostra, no bloco seguinte
            carryUsed_ = 0;
            return;
        }
        // entrega a fatia de entrada deste sub-bloco aos SIGNAL-IN antes
        // de processar — já estamos sob o `gmx`
        if (signalIn_.load(std::memory_order_relaxed)) deliverMidi();
        if (inFifo_.size() >= blockSize_ * 2) {
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                if (auto* si = dynamic_cast<rasgo::modular::SignalIn*>(
                        &rack_.graph.node(i)))
                    si->pushSamples(inFifo_.data(), blockSize_);
            inFifo_.erase(inFifo_.begin(),
                          inFifo_.begin()
                              + static_cast<std::ptrdiff_t>(blockSize_ * 2));
        }
        rack_.graph.process(*st_, rack_.sink, 0);
        rack_.feedScopes(blockSize_);   // ainda sob `gmx`, como no X11
        rack_.collectNotes();
        // Volta do fade POR AMOSTRA. Saltar `starve_` de volta pra 1.0 de
        // uma vez era um degrau na onda — ou seja, um clique — toda vez
        // que a UI soltava o lock. Agora o ganho sobe ao longo do bloco.
        const float g0 = starve_;
        const float step = (1.0f - g0) / static_cast<float>(blockSize_);
        double sum = 0.0;
        for (std::size_t i = 0; i < blockSize_; ++i) {
            const float gain = g0 + step * static_cast<float>(i);
            carryL_[i] = lastL_[i] = st_->at(0, i) * gain;
            carryR_[i] = lastR_[i] = st_->at(1, i) * gain;
            // a última amostra emitida é o ponto de partida do
            // preenchimento, se o bloco seguinte faltar
            lastOutL_ = carryL_[i];
            lastOutR_ = carryR_[i];
            sum += static_cast<double>(carryL_[i]) * carryL_[i];
        }
        starve_ = 1.0f;
        // energia do bloco — o duck do VARIA lê isto pra recuar quando o
        // patch já está cheio
        rack_.outRms.store(static_cast<float>(
            std::sqrt(sum / static_cast<double>(blockSize_))),
            std::memory_order_relaxed);
        // Maestruc: "ataque" quando a energia do bloco salta acima da média
        // lenta (e passa de −50 dBFS), no máximo um a cada 80 ms; "silencio"
        // uma vez, depois de 2 s abaixo de −60 dBFS. Sem Maestruc, nada.
        {
            const double e = sum / static_cast<double>(blockSize_);
            const auto sr = static_cast<std::size_t>(std::max(1.0, sampleRate_));
            maestrucAudio_.use([&](rasgo::maestruc::Link& l) {
                if (onsetHold_ > 0) onsetHold_ = onsetHold_ > blockSize_ ? onsetHold_ - blockSize_ : 0;
                if (onsetHold_ == 0 && e > 1e-5 && e > 4.0 * onsetSlow_) {
                    l.pushEvent("ataque", static_cast<float>(std::sqrt(e)));
                    onsetHold_ = sr * 8 / 100;
                }
                if (e < 1e-6) {
                    quietFrames_ += blockSize_;
                    if (!quietSent_ && quietFrames_ >= sr * 2) {
                        l.pushEvent("silencio", static_cast<float>(quietFrames_) / static_cast<float>(sr));
                        quietSent_ = true;
                    }
                } else {
                    quietFrames_ = 0; quietSent_ = false;
                }
            });
            onsetSlow_ = 0.95 * onsetSlow_ + 0.05 * e;
        }

        // loudness do que de fato sai
        for (std::size_t i = 0; i < blockSize_; ++i)
            rack_.loudness.push(carryL_[i], carryR_[i]);
        rack_.lufsM.store(rack_.loudness.momentary(), std::memory_order_relaxed);
        rack_.lufsS.store(rack_.loudness.shortTerm(), std::memory_order_relaxed);
        rack_.lufsI.store(rack_.loudness.integrated(), std::memory_order_relaxed);
        rack_.lufsTP.store(rack_.loudness.truePeakDbtp(), std::memory_order_relaxed);

        // REC: intercala L/R no buffer reservado. Para sozinho se a
        // reserva encher — realocar aqui seria alocação em tempo real.
        if (rack_.recording.load(std::memory_order_relaxed)) {
            const bool wantPost = rack_.recTap != Rack::RecTap::pre;
            const bool wantPre  = rack_.recTap != Rack::RecTap::post;
            const bool roomPost = !wantPost
                || rack_.recBuf.size() + blockSize_ * 2 <= rack_.recBuf.capacity();
            const bool roomPre = !wantPre
                || rack_.recPreBuf.size() + blockSize_ * 2 <= rack_.recPreBuf.capacity();
            if (!roomPost || !roomPre) {
                rack_.recording.store(false, std::memory_order_relaxed);
            } else {
                if (wantPost)
                    for (std::size_t i = 0; i < blockSize_; ++i) {
                        rack_.recBuf.push_back(carryL_[i]);
                        rack_.recBuf.push_back(carryR_[i]);
                    }
                rack_.recFrames.fetch_add(blockSize_, std::memory_order_relaxed);
                if (wantPre
                    && rack_.masterTapNode != static_cast<std::size_t>(-1)) {
                    if (auto* ms = dynamic_cast<rasgo::modular::Master*>(
                            &rack_.graph.node(rack_.masterTapNode))) {
                        const float* pl = ms->preSafety(0);
                        const float* pr = ms->preSafety(1);
                        const std::size_t n =
                            std::min(blockSize_, ms->preSafetyFrames());
                        for (std::size_t i = 0; i < n; ++i) {
                            rack_.recPreBuf.push_back(pl[i]);
                            rack_.recPreBuf.push_back(pr[i]);
                        }
                    }
                }
            }
        }
        carryUsed_ = 0;
    }

    void layoutRack() {
        view_->layoutFor(viewport_.getMaximumVisibleWidth(),
                         viewport_.getMaximumVisibleHeight());
    }
    // Fonte ÚNICA do seed: `rack_.curSeed`. Manter uma cópia em `seed_`
    // foi o que permitiu a correção pela metade — dois lugares pra
    // esquecer um. `seed_` segue existindo só como o que o usuário
    // digitou/sorteou nesta sessão, mas quem manda na tela é o rack.
    void syncHeader() {
        seed_ = rack_.curSeed;
        header_.setState(seed_, lang_, view_->outputOnly(), standby_);
        header_.setCompact(rack_.compact);
        header_.setStartMode(startMode_);
    }

    Rack rack_;
    std::unique_ptr<RackView> view_;
    juce::Viewport viewport_;
    PaletteColumn palette_;
    HeaderBar header_;
    CreditsStrip credits_;
    OverlayView overlay_;
    ScaleBrowser scaleBrowser_;
    std::size_t scaleNode_ = 0;
    std::uint64_t seed_ = 0;
    rasgo::panel::Lang lang_ = rasgo::panel::Lang::pt;
    bool standby_ = false;
    std::unique_ptr<AudioBlock> st_;
    std::vector<float> carryL_, carryR_, lastL_, lastR_;
    // Última amostra que de fato saiu pelos alto-falantes. É a âncora do
    // preenchimento quando falta bloco: começar dali é o que impede a
    // descontinuidade — ou seja, o estalo.
    float lastOutL_ = 0.0f, lastOutR_ = 0.0f;
    std::size_t blockSize_ = 256, carryUsed_ = 256;
    double sampleRate_ = 48000.0;
    float starve_ = 1.0f;
    int motionThrottle_ = 0;
    std::uint64_t lastSeed_ = 0;
    // RACK · SAÍDA por padrão (autor, 26/11/2026: "que o seed abra em rack
    // output por padrão"); a escolha guardada em rack-view continua mandando
    bool rackOutputPref_ = true;
    rasgo::panel::ReadingPreferences reading_;
    rasgo::panel::StartMode startMode_ = rasgo::panel::StartMode::seed;
    std::atomic<bool> signalIn_{false};   // há SIGNAL-IN/POLY-IN no patch?
    bool audioIn_ = false;                // a entrada de áudio está aberta?
    std::vector<float> inFifo_;           // entrada intercalada L/R
    // MIDI de fora → áudio (20/11/2026): ver `handleIncomingMidiMessage`
    std::mutex midiMx_;
    std::array<std::uint32_t, 2048> midiRing_{};
    std::array<double, 2048> midiTs_{};
    double cbWall_ = 0.0, blockWall_ = 0.0;   // relógio do callback (s)
    std::size_t midiW_ = 0, midiR_ = 0;
    juce::OwnedArray<juce::MidiInput> midiIns_;
    int recCount_ = 0;
    // a versão de entrega da última tomada (16/11/2026); o destrutor espera
    juce::ThreadPool streamingPool_ { juce::ThreadPoolOptions {}
        .withThreadName("Rasgo Modular streaming master").withNumberOfThreads(1) };
    bool recWasOn_ = false;
    std::unique_ptr<juce::FileChooser> chooser_;
    int signalInTick_ = 0;   // syncSignalIn a cada 15 quadros (~0,5 s)
    bool primeiroQuadro_ = false;
    bool panelExport_ = false;
    bool chooserOpen_ = false;
    std::string learnKey_;
    std::chrono::steady_clock::time_point learnSince_{};

    // Maestruc (maestruc.link/1, 15/11/2026): o regente da família pode trocar
    // a seed com o app aberto (o mesmo caminho de digitar no campo SEED, com
    // desfazer), pôr em repouso e tirar dele (o botão de repouso: cala o
    // MASTER, o patch segue) e saber o estado. Desligado por padrão; liga com
    // `./run --maestruc` (RASGO_MAESTRUC=1).
    void enableMaestrucLink() {
        if (maestrucLink_ != nullptr) return;
        maestrucLink_ = std::make_unique<rasgo::maestruc::Link>(
            "Rasgo Modular", JUCE_APPLICATION_VERSION_STRING,
            juce::StringArray{}, juce::StringArray{"event", "load"});
        auto& h = maestrucLink_->handlers;
        // Andamento comum (20/11/2026): o BPM do CLOCK do patch, pelo mesmo
        // caminho do knob (como no Batruc e no Asterismus, que põem o
        // andamento no próprio controle). Patch sem CLOCK: nada a fazer.
        h.tempo = [this](const float bpm) {
            if (!(bpm >= 20.0f && bpm <= 300.0f)) return;
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                if (rack_.graph.node(i).type() == "CLOCK")
                    rack_.graph.setParameterBase(i, "bpm", bpm);
            repaint();
        };
        // Orçamento (protocolo §5): só a TELA desenha menos (30 → 15 → 8
        // quadros); o som, o VARIA e a composição seguem iguais.
        h.budget = [this](const int level) { maestrucBudget_ = juce::jlimit(0, 2, level); };
        h.seed = [this](const juce::String& text) {
            const auto t = text.trim();
            if (t.isEmpty() || !t.containsOnly("0123456789") || t.length() > 19) return;   // inválida: ignorada
            const auto v = std::strtoull(t.toRawUTF8(), nullptr, 10);
            if (v == 0 || !header_.onSeedTyped) return;
            header_.onSeedTyped(static_cast<std::uint64_t>(v));
        };
        h.play = [this](juce::int64) { if (standby_ && header_.onStandby) header_.onStandby(); };
        h.stop = [this] { if (!standby_ && header_.onStandby) header_.onStandby(); };
        h.state = [this](bool& playing, juce::String& seed, float& bpm) {
            playing = !standby_;
            seed = juce::String(static_cast<juce::uint64>(seed_));
            bpm = 0.0f;   // o do CLOCK do patch, se houver
            for (std::size_t i = 0; i < rack_.graph.nodeCount(); ++i)
                if (rack_.graph.node(i).type() == "CLOCK") {
                    bpm = rack_.graph.parameterUserValue(i, "bpm");
                    break;
                }
        };
        // Mixer pelo Maestruc (16/11/2026; o autor: "os mesmos objetos dos
        // mixers de cada instrumento"): os módulos MIXER do patch (CH1–CH4:
        // ganho −60…+12 dB e MUTE; OUT: ganho −24…+12 dB) e o MASTER (ganho e
        // mudo), pelo mesmo caminho dos knobs do painel. Índice = nó × 8 + k
        // (k 0–3 = CH1–CH4, 4 = OUT); o MASTER do patch é o −1.
        h.mixerList = [this](std::vector<rasgo::maestruc::MixerChannel>& channels) {
            std::lock_guard<std::mutex> lk(rack_.gmx);
            maestrucMixerList(channels);
        };
        h.mixerSet = [this](int index, const juce::String& what, float value) {
            std::size_t node = 0;
            std::string bind;
            float lo = 0.0f, hi = 1.0f;
            {
                std::lock_guard<std::mutex> lk(rack_.gmx);
                if (!maestrucMixerBind(index, what, node, bind, lo, hi)) return false;
                const float v = what == "nivel" ? juce::jlimit(lo, hi, value) : (value > 0.5f ? 1.0f : 0.0f);
                rack_.graph.setParameterBase(node, bind, v);
            }
            if (view_) view_->repaint();
            return true;
        };
        if (!maestrucLink_->start()) { maestrucLink_.reset(); return; }
        maestrucAudio_.open(maestrucLink_.get());
        openMaestrucBridge();
    }
    // Sob `gmx`: os canais do mixer do patch, na ordem do rack.
    void maestrucMixerList(std::vector<rasgo::maestruc::MixerChannel>& channels) {
        int mixers = 0;
        for (const std::size_t id : rack_.shown) {
            if (id >= rack_.graph.nodeCount()) continue;
            const std::string type = rack_.graph.node(id).type();
            const auto value = [&](const std::string& bind) { return rack_.graph.parameterUserValue(id, bind); };
            if (type == "MIXER") {
                ++mixers;
                const juce::String prefixo = mixers > 1 ? "MIXER " + juce::String(mixers) + " " : juce::String();
                for (int k = 1; k <= 4; ++k) {
                    const std::string n = std::to_string(k);
                    channels.push_back({static_cast<int>(id * 8) + k - 1, prefixo + "CH" + juce::String(k),
                                        value("gain" + n), value("mute" + n) >= 0.5f, false, "nivel,mudo", -60.0f, 12.0f});
                }
                channels.push_back({static_cast<int>(id * 8) + 4, prefixo + "OUT", value("out_gain"), false, false,
                                    "nivel", -24.0f, 12.0f});
            } else if (type == "MASTER") {
                channels.push_back({-1, "MASTER", value("gain"), value("mute") >= 0.5f, false, "nivel,mudo", -60.0f, 12.0f});
            }
        }
    }
    // Sob `gmx`: de um índice do Maestruc ao nó e ao parâmetro do patch.
    bool maestrucMixerBind(int index, const juce::String& what, std::size_t& node, std::string& bind,
                           float& lo, float& hi) {
        if (what != "nivel" && what != "mudo") return false;   // o MIXER não tem SOLO
        if (index == -1) {
            for (const std::size_t id : rack_.shown)
                if (id < rack_.graph.nodeCount() && rack_.graph.node(id).type() == "MASTER") {
                    node = id; bind = what == "nivel" ? "gain" : "mute"; lo = -60.0f; hi = 12.0f;
                    return true;
                }
            return false;
        }
        if (index < 0) return false;
        const auto id = static_cast<std::size_t>(index / 8);
        const int k = index % 8;
        if (k > 4 || std::find(rack_.shown.begin(), rack_.shown.end(), id) == rack_.shown.end()
            || id >= rack_.graph.nodeCount() || rack_.graph.node(id).type() != "MIXER") return false;
        if (k == 4) {
            if (what != "nivel") return false;
            node = id; bind = "out_gain"; lo = -24.0f; hi = 12.0f;
            return true;
        }
        node = id; bind = (what == "nivel" ? "gain" : "mute") + std::to_string(k + 1); lo = -60.0f; hi = 12.0f;
        return true;
    }
    // Fio de mensagens. A ponte leva a mistura do MASTER (um par estéreo) na
    // taxa da placa.
    void openMaestrucBridge() {
        maestrucPortao_.fecharEsperar();
        if (maestrucLink_ == nullptr || sampleRate_ <= 0.0) return;
        if (maestrucLink_->openSoundBridge(1, sampleRate_, {"mix"}))
            maestrucPortao_.abrir(maestrucLink_.get());
    }
    int maestrucMixerTick_ = 0;
    std::vector<float> maestrucMixerSeen_;
    rasgo::maestruc::PortaoDeSom maestrucPortao_;
    // Carga e acontecimentos para o Maestruc, do callback de áudio
    // (20/11/2026). Mesmo desenho do portão da ponte: o áudio só usa o Link
    // com o portão aberto, e fechar espera o bloco em curso sair.
    struct MaestrucAudioGate {
        std::atomic<rasgo::maestruc::Link*> link{nullptr};
        std::atomic<int> busy{0};
        void open(rasgo::maestruc::Link* l) noexcept { link.store(l); }
        void closeWait() noexcept {
            link.store(nullptr);
            for (int i = 0; busy.load() != 0 && i < 100000; ++i) std::this_thread::yield();
        }
        template <class F> void use(F&& f) noexcept {
            busy.fetch_add(1);
            if (auto* l = link.load()) f(*l);
            busy.fetch_sub(1);
        }
    } maestrucAudio_;
    int maestrucBudget_ = 0;     // 0 normal, 1 econômico, 2 mínimo (só a tela)
    int budgetFrame_ = 0;
    // detecção de ataque e de silêncio na saída (callback de áudio)
    double onsetSlow_ = 0.0;
    std::size_t onsetHold_ = 0, quietFrames_ = 0;
    bool quietSent_ = false;
    float loadAvg_ = 0.0f;
    std::unique_ptr<rasgo::maestruc::Link> maestrucLink_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};

// Pedido de saída vindo do sistema (SIGTERM ao desligar ou encerrar a sessão,
// SIGINT/SIGHUP no terminal). Sem isso o processo morria sem passar pelo
// destrutor: a sessão não era salva e o marcador "sessao-aberta" ficava,
// e a abertura seguinte vinha sem cabos como se o app tivesse caído. O
// handler só levanta uma flag atômica; quem fecha o app é o timer abaixo,
// no message thread.
namespace saida {
std::atomic<bool> pedida{false};
static_assert(std::atomic<bool>::is_always_lock_free);
extern "C" inline void aoSinal(int) { pedida.store(true); }
} // namespace saida

#if !RASGO_PLUGIN
class RasgoModularApplication : public juce::JUCEApplication,
                                private juce::Timer {
public:
    const juce::String getApplicationName() override { return "Rasgo Modular"; }
    const juce::String getApplicationVersion() override
    { return JUCE_APPLICATION_VERSION_STRING; }
    bool moreThanOneInstanceAllowed() override { return true; }

    void initialise(const juce::String&) override {
        juce::SystemStats::setApplicationCrashHandler(arranque::aoCair);
        arranque::marca("initialise");
        window_ = std::make_unique<Window>(getApplicationName());
        arranque::marca("janela criada");
        std::signal(SIGTERM, saida::aoSinal);
        std::signal(SIGINT, saida::aoSinal);
#ifdef SIGHUP
        std::signal(SIGHUP, saida::aoSinal);
#endif
        startTimerHz(10);
    }
    void shutdown() override { stopTimer(); window_ = nullptr; }
    void timerCallback() override {
        if (saida::pedida.exchange(false)) systemRequestedQuit();
    }
    void systemRequestedQuit() override { quit(); }

private:
    class Window : public juce::DocumentWindow {
    public:
        explicit Window(const juce::String& name)
            : DocumentWindow(name, T.bg, DocumentWindow::allButtons) {
            setUsingNativeTitleBar(true);
            setContentOwned(new MainComponent(), true);
            setResizable(true, true);
            // Abre sempre MAXIMIZADO no monitor PRINCIPAL (pedido do autor,
            // 1 out. 2026). Maximizar age sobre o monitor onde a janela
            // está, então primeiro ela é posta dentro do principal. Isso é
            // feito DUAS vezes: antes de mostrar e de novo depois, porque o
            // gerenciador de janelas pode reposicioná-la ao mapear — o
            // Cinnamon abre janela nova no monitor do MOUSE, e com só a
            // primeira colocação ela maximizava no monitor secundário
            // (conferido com `xprop`/`xwininfo`). O mapeamento é
            // assíncrono, então a segunda colocação espera a janela
            // aparecer (150 ms) e a maximização espera o gerenciador
            // aplicar a posição (mais 150 ms).
            // Com barra de título nativa, o `setFullScreen` do JUCE pede ao
            // gerenciador o estado MAXIMIZADO, não tela cheia: barra de
            // título e painel do sistema continuam à vista, e restaurar
            // volta ao tamanho de antes (~88% do monitor, calculado em
            // `MainComponent`).
            placeOnPrimaryDisplay();
            setVisible(true);
           #if JUCE_WINDOWS
            // Desenho por SOFTWARE no Windows, o mesmo caminho do Linux
            // (o único testado pelo autor). O padrão do JUCE no Windows é
            // Direct2D, pela GPU — suspeito do fechamento no arranque
            // relatado num notebook com RTX. `RASGO_RENDER=gpu` volta ao
            // Direct2D.
            if (auto* peer = getPeer()) {
                const char* r = std::getenv("RASGO_RENDER");
                if (r == nullptr || std::string(r) != "gpu")
                    peer->setCurrentRenderingEngine(0);
            }
           #endif
            arranque::marca("janela visível");
            const juce::Component::SafePointer<Window> self(this);
            juce::Timer::callAfterDelay(150, [self] {
                if (self == nullptr) return;
                self->placeOnPrimaryDisplay();
                juce::Timer::callAfterDelay(150, [self] {
                    if (self != nullptr) self->setFullScreen(true);
                });
            });
        }
        void placeOnPrimaryDisplay() {
            if (const auto* d = juce::Desktop::getInstance().getDisplays()
                                    .getPrimaryDisplay())
                setBounds(d->userBounds.toNearestInt()
                              .withSizeKeepingCentre(getWidth(), getHeight()));
            else
                centreWithSize(getWidth(), getHeight());
        }
        void closeButtonPressed() override {
            JUCEApplication::getInstance()->systemRequestedQuit();
        }
    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Window)
    };

    std::unique_ptr<Window> window_;
};
#endif  // !RASGO_PLUGIN

} // namespace

#if RASGO_PLUGIN
#include "RasgoModularPlugin.inc"
#else
START_JUCE_APPLICATION(RasgoModularApplication)
#endif
