#pragma once

// ============================================================================
// PatchSeed — gerador de patch por SEED (gramática probabilística de portas)
// ============================================================================
//
// NÃO é um banco de arquétipos. O seed é um passeio ALEATÓRIO PONDERADO
// pelo grafo de portas do rack: classifica toda saída/entrada por função
// musical, usa uma matriz de compatibilidade `W[fonte][destino]` (com um
// bônus "experimental" escalado por `wildness`), e sorteia cabo a cabo.
// Não há limitação de cabeamento — qualquer conexão é possível, só mais ou
// menos provável.
//
// Espaço: rack de 27 módulos, 80 entradas, 68 saídas → ~10^16 (patch de
// 6 cabos) a ~10^44 (20 cabos). Seed `uint64` = 1,8·10^19 sementes.
//
// GARANTIAS: sempre há um caminho voz → ... → MASTER → sink (audível); o
// CLOCK sempre tica; detector de ciclo liga como feedback. Do mínimo
// (3 cabos) à teia densa conforme `complexity`.
//
// (2026-09-10) NENHUM CABO SEM FUNÇÃO SONORA: o passeio e a DRIFT só
// cabeiam em módulos que já chegam à saída (`feeds`, recalculado a cada
// cabo — CRESCE conforme fontes de áudio se ligam a entradas audíveis);
// uma poda final varre os cabos de montagem que ficaram órfãos. Antes,
// ~62% dos cabos tinham destino que não chegava à saída (fiação de
// exploração pelo rack inteiro). Efeito colateral: o stream de RNG
// diverge, então TODO `RASGO_SEED=N` anterior a esta data produz um
// patch diferente. Verificado em `tests/test_seed_patch.cpp`.
//
// Genes (poucos, via SplitMix64 — stream separado por decisão): complexity,
// wildness, energy, space, motion, voiceBias, root/scale, bpm. O resto
// emerge do passeio semeado. Determinístico: mesmo número → mesmo patch.
//
// Modelado no "fator de escolha" do RASGO Synth Studio + a DERIVA do
// ANTITOTEM (o módulo `DRIFT` faz o patch evoluir sozinho). Consultados,
// não editados.
//
// Específico do painel de teste (não é regra RASGO comum).

#include "core/SignalGraph.hpp"
#include "panel/SeedGrammar.hpp"
#include "panel/SeedLife.hpp"
#include "panel/SeedLifeMap.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace rasgo::panel {

struct SeedIdentity {
    float complexity = 0.4f;  // 0 = mínimo (3 cabos) .. 1 = denso (~43)
    float wildness = 0.3f;    // 0 = convencional .. 1 = experimental
    float energy = 0.5f;      // alvo de dinâmica
    float space = 0.3f;       // quantidade de reverb
    float motion = 0.5f;      // quanto o DRIFT/LFO mexe a estrutura
    int voiceBias = 0;        // 0..6: osc/físico/acorde/ruído/granular/fold/feedback
    int root = 0, scale = 2;
    float bpm = 112.0f;
    int mult = 1;
    // (10/11/2026) quantas vozes o patch tem no MIXER: 1 = só a voz;
    // 2 = + contravoz (altura própria); 3 = + textura; 4 = + eco ou pulso.
    // Ver `dossies/PROPOSTA_quatro_canais_da_seed.md`.
    int ensemble = 1;
};

// A seed abre os canais nas suas casas do palco (pans fora do centro)?
// Ligado em 10/11/2026 junto com o PALCO do MIXER — o autor: "precisamos
// encontrar um meio de trabalhar o pan que não seja no centro, porém que
// não seja aleatório" (antes: centro em toda seed, pedido de 8/9/2026).
inline constexpr bool kSeedOpensStage = true;

inline std::uint64_t seedBits(std::uint64_t seed, std::uint64_t stream) {
    std::uint64_t z = seed + 0x9E3779B97F4A7C15ULL * (stream + 1ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}
inline float seedUnit(std::uint64_t seed, std::uint64_t stream) {
    return static_cast<float>(seedBits(seed, stream) >> 40) / 16777216.0f;
}

inline SeedIdentity seedIdentity(std::uint64_t seed) {
    SeedIdentity id;
    const std::uint64_t s = seed ? seed : 0x9E3779B97F4A7C15ULL;
    // complexity: curva pra dar bastante patch simples E bastante complexo
    const float cx = seedUnit(s, 1);
    id.complexity = cx * cx * (0.6f + 0.4f * seedUnit(s, 2));
    // minimalista mas AINDA VARIADO — o hard-clamp pra 0,02 fazia ~15% dos
    // seeds colapsarem num punhado de esqueletos quase idênticos (nProc=0,
    // nCables=3); agora fica 0,05..0,20, então nProc/nCables ainda variam.
    if (seedUnit(s, 3) < 0.13f)
        id.complexity = 0.05f + 0.15f * seedUnit(s, 15);
    if (seedUnit(s, 3) > 0.9f) id.complexity = 0.8f + 0.2f * cx;  // 10% máximo
    id.wildness = seedUnit(s, 4) * seedUnit(s, 4);
    if (seedUnit(s, 5) < 0.12f) id.wildness = 0.7f + 0.3f * seedUnit(s, 6);
    id.energy = 0.35f + 0.6f * seedUnit(s, 7);
    id.space = seedUnit(s, 8);
    id.motion = seedUnit(s, 9);
    id.voiceBias = static_cast<int>(seedBits(s, 10) % 7);
    id.root = static_cast<int>(seedBits(s, 11) % 12);
    id.scale = 1 + static_cast<int>(seedBits(s, 12) % 6);
    const float t = seedUnit(s, 13);
    id.bpm = 46.0f + t * t * 110.0f;   // 46..156, enviesado pra devagar
    id.mult = seedUnit(s, 14) < 0.18f ? 2 : (seedUnit(s, 14) > 0.93f ? 4 : 1);
    // conjunto: fluxo próprio (16), ligado à complexidade — patch simples
    // tende a poucas vozes, denso a muitas (média ~20/30/30/20 %)
    {
        static constexpr float cum[3][3] = {
            {0.35f, 0.70f, 0.90f},   // simples: 35/35/20/10 %
            {0.15f, 0.45f, 0.75f},   // média:   15/30/30/25 %
            {0.05f, 0.25f, 0.60f}};  // densa:    5/20/35/40 %
        const int band = id.complexity < 0.25f ? 0 : (id.complexity < 0.55f ? 1 : 2);
        const float u = seedUnit(s, 16);
        id.ensemble = u < cum[band][0] ? 1 : u < cum[band][1] ? 2 : u < cum[band][2] ? 3 : 4;
    }
    return id;
}

// ============================================================================

// `forceEnsemble` (1..4) só para teste: força o tamanho do conjunto (a
// régua de qualidade roda também com 4 vozes, o pior caso de soma).
//
// `makeCopy` (11/11/2026, instâncias — decisão do autor: "gostaria que já
// abrissem seeds com os módulos repetidos"): fábrica de módulos. Com ela, a
// seed garante um PAR FIXO de cópias no rack (uma segunda instância de
// cada tipo de `kSeedCopyPool`, criada só se ainda não houver, sempre na
// mesma ordem) e cada seed decide se USA a cópia. Rack novo e rack usado
// ficam com a mesma estrutura — a mesma seed dá o mesmo patch. Sem fábrica
// (painel X11, CRUZA), nada muda: uma instância de cada, como antes.
using SeedModuleFactory =
    std::function<std::unique_ptr<rasgo::modular::Signal>(const std::string&)>;
// (6/12/2026) piso do SUB da voz: abaixo disto o OSC pelo SUB é infrassom
inline constexpr float kSubFloorHz = 30.0f;
// (6/12/2026, autor "avance nas suas sugestões") profundidade máxima do
// passeio: um cabo novo só entra num módulo a no máximo (kSeedMaxWalkDepth−1)
// elos do que já soava antes do passeio. Cadeias mais longas diluíam a
// modulação até ela não mudar o som (medido: 24+ módulos, 13,9 % mortos).
inline constexpr int kSeedMaxWalkDepth = 3;

inline const char* const kSeedCopyPool[] = {"OSC", "VCA", "ENVELOPE", "LPG", "STRING", "MATTER"};

// Gene Heisenberg (11/11/2026): −1 = não entra; senão o equilíbrio b ∈ [0,1).
inline float seedHeisenberg(std::uint64_t seed) {
    const std::uint64_t s = seed ? seed : 0x9E3779B97F4A7C15ULL;
    return seedUnit(s, 17) < 0.25f ? seedUnit(s, 18) : -1.0f;
}

inline void seedPatch(rasgo::modular::SignalGraph& g, std::uint64_t seed,
                      int forceEnsemble = 0, const SeedModuleFactory& makeCopy = {}) {
    using namespace rasgo::modular;
    if (makeCopy)
        for (const char* t : kSeedCopyPool) {
            int n = 0;
            for (std::size_t i = 0; i < g.nodeCount(); ++i)
                if (g.node(i).type() == t) ++n;
            if (n == 1)
                if (auto m = makeCopy(t)) g.add(std::move(m));
        }
    SeedIdentity id = seedIdentity(seed);
    if (forceEnsemble >= 1 && forceEnsemble <= 4) id.ensemble = forceEnsemble;
    std::uint64_t rs = seed ? seed : 0x9E3779B97F4A7C15ULL;
    auto rnd = [&rs]() -> std::uint64_t {
        rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs;
    };
    auto f01 = [&] { return static_cast<float>((rnd() >> 40)) / 16777216.0f; };
    auto rng = [&](float a, float b) { return a + f01() * (b - a); };
    auto chance = [&](float p) { return f01() < p; };
    auto pick4 = [&](int a, int b, int c, int d) {
        const int v[4] = {a, b, c, d}; return v[rnd() % 4];
    };
    auto pickS5 = [&](const char* a, const char* b, const char* c,
                      const char* d, const char* e) {
        const char* v[5] = {a, b, c, d, e}; return v[rnd() % 5];
    };

    const std::size_t N = g.nodeCount();
    std::size_t sink = 0; bool haveSink = false;
    for (std::size_t i = 0; i < N; ++i)
        if (g.node(i).type() == "OUT") { sink = i; haveSink = true; }

    auto typ = [&](std::size_t n) { return g.node(n).type(); };
    auto hasT = [&](const char* t) {
        for (std::size_t i = 0; i < N; ++i) if (typ(i) == t) return true;
        return false;
    };
    auto firstT = [&](const char* t) -> std::size_t {
        for (std::size_t i = 0; i < N; ++i) if (typ(i) == t) return i;
        return 0;
    };
    auto setP = [&](std::size_t n, const char* p, float v) {
        try { g.node(n).setParameter(p, v); } catch (...) {}
    };
    auto setT = [&](const char* t, const char* p, float v) {
        if (hasT(t)) setP(firstT(t), p, v);
    };
    // a segunda instância de um tipo (a cópia do par), ou N se não há
    auto copyOf = [&](const char* t) -> std::size_t {
        bool seen = false;
        for (std::size_t i = 0; i < N; ++i)
            if (typ(i) == t) { if (seen) return i; seen = true; }
        return N;
    };

    // ---- classificação de portas -----------------------------------
    // Movida pra `SeedGrammar.hpp` (nomeada, documentada, mapeada pro
    // vocabulário SOURCE/TRANSFORM/CONTROL/MODULATE/FEEDBACK/OUTPUT da
    // conversa de origem — ver o comentário do topo daquele arquivo).
    // Refactor comprovado: mesma lógica, byte a byte, nenhum seed muda.
    using Port = SeedPort;
    std::vector<Port> src[6];      // por classe SeedSrc
    std::vector<Port> dst[5];      // por classe SeedDst
    std::vector<std::vector<char>> inUsed(N);
    std::vector<char> spine(N, 0);
    for (std::size_t n = 0; n < N; ++n)
        inUsed[n].assign(g.node(n).inputCount(), 0);
    seedClassifyPorts(g, src, dst);

    // ---- matriz de compatibilidade + bônus experimental -----------
    float W[6][5];
    seedCompatibilityMatrix(id.wildness, W);

    auto pOut = [&](std::size_t n, const char* nm) -> int {
        Signal& node = g.node(n);
        for (std::size_t i = 0; i < node.outputCount(); ++i)
            if (node.outputDescriptor(i).name == nm) return static_cast<int>(i);
        return -1;
    };
    auto pIn = [&](std::size_t n, const char* nm) -> int {
        Signal& node = g.node(n);
        for (std::size_t i = 0; i < node.inputCount(); ++i)
            if (node.inputDescriptor(i).name == nm) return static_cast<int>(i);
        return -1;
    };
    // caminho a -> ... -> b pelos cabos não-feedback?
    auto reaches = [&](std::size_t a, std::size_t b) -> bool {
        std::vector<char> seen(N, 0);
        std::vector<std::size_t> st{a};
        while (!st.empty()) {
            const std::size_t x = st.back(); st.pop_back();
            if (x == b) return true;
            if (x < N) { if (seen[x]) continue; seen[x] = 1; }
            for (std::size_t i = 0; i < g.cableCount(); ++i) {
                const auto& c = g.cable(i);
                if (!c.isFeedback() && c.source().node == x)
                    st.push_back(c.target().node);
            }
        }
        return false;
    };
    auto connect = [&](Port s, Port d) -> bool {
        if (d.node < N && d.port < inUsed[d.node].size()
            && inUsed[d.node][d.port]) return false;
        const bool fb = reaches(d.node, s.node);
        try {
            g.connect(s.node, s.port, d.node, d.port, fb);
        } catch (const std::logic_error&) {
            try { g.connect(s.node, s.port, d.node, d.port, true); }
            catch (...) { return false; }
        } catch (...) { return false; }
        if (d.node < N && d.port < inUsed[d.node].size()) inUsed[d.node][d.port] = 1;
        return true;
    };
    auto connectByName = [&](const char* st, const char* sp,
                             const char* dt, const char* dp) -> bool {
        if (!hasT(st) || !hasT(dt)) return false;
        const int so = pOut(firstT(st), sp), di = pIn(firstT(dt), dp);
        if (so < 0 || di < 0) return false;
        return connect({firstT(st), static_cast<std::size_t>(so)},
                       {firstT(dt), static_cast<std::size_t>(di)});
    };
    // liga por NÓ (para as cópias, que `connectByName` não alcança)
    auto connectIds = [&](std::size_t sn, const char* sp, std::size_t dn,
                          const char* dp) -> bool {
        if (sn >= N || dn >= N) return false;
        const int so = pOut(sn, sp), di = pIn(dn, dp);
        if (so < 0 || di < 0) return false;
        return connect({sn, static_cast<std::size_t>(so)},
                       {dn, static_cast<std::size_t>(di)});
    };

    // ---- rack de fábrica: a seed é a identidade do patch ---------
    // (9/11/2026) Toda seed parte do rack de FÁBRICA — cada parâmetro de
    // cada módulo volta ao seu valor padrão antes de compor. Antes, a seed
    // só redefinia o que ela mesma sorteava, e o resto passava de uma seed
    // para a outra: em 40 seeds clicadas em sequência, 39 saíam diferentes
    // da mesma seed num rack novo, e o `out_gain` do MIXER (posto pelo
    // equilíbrio de volume) subia de clique em clique até +12 dB.
    // Num rack novo isto não muda nada (os valores já são os padrões),
    // então nenhuma seed muda de som; só deixa de herdar o clique anterior.
    // Ficam de fora só as escolhas do MÚSICO que nenhuma seed sorteia: o
    // MUTE do MASTER (proteção dos ouvidos) e o ganho/monitor da entrada
    // de áudio (SIGNAL-IN gain/listen, ajuste do dispositivo).
    // `test_seed_identity.cpp` fixa o invariante.
    // As modulações de parâmetro (as da DRIFT, abaixo) também são do patch
    // anterior: sem limpar, elas se somavam clique a clique — o patch salvo
    // do autor tinha dezenas empilhadas no cutoff e na ressonância.
    g.clearModulations();
    for (std::size_t n = 0; n < N; ++n) {
        Signal& node = g.node(n);
        const std::string t = node.type();
        for (const auto& pr : node.parameters()) {
            const std::string& pid = pr.descriptor.id;
            if (t == "MASTER" && pid == "mute") continue;
            if (t == "SIGNAL-IN" && (pid == "gain" || pid == "listen" || pid == "clk_div")) continue;
            if (t == "POLY-IN" && pid == "listen") continue;
            if (pr.value != pr.descriptor.defaultValue)
                setP(n, pid.c_str(), pr.descriptor.defaultValue);
        }
    }

    // ---- limpa tudo ---------------------------------------------
    for (std::size_t i = g.cableCount(); i-- > 0;) {
        const auto tg = g.cable(i).target();
        g.disconnect(tg.node, tg.port);
    }

    // ================ CLOCK sempre ================================
    setT("CLOCK", "bpm", id.bpm);
    setT("CLOCK", "mult", static_cast<float>(id.mult));
    setT("CLOCK", "fill", rng(4.0f, 15.0f));
    setT("CLOCK", "length", 16.0f);
    setT("CLOCK", "rotate", static_cast<float>(rnd() % 5 == 0 ? (rnd() % 5) : 0));
    setT("CLOCK", "swing", chance(0.4f) ? rng(0.0f, 0.2f) : 0.0f);
    setT("CLOCK", "drift", rng(0.0f, 0.2f));
    setT("CLOCK", "gate_len", rng(0.2f, 0.7f));

    // ================ ESPINHA (garante audível) ===================
    // fonte de altura
    setT("QUANTIZER", "scale", static_cast<float>(id.scale));
    setT("QUANTIZER", "root", static_cast<float>(id.root));
    // faixa da melodia: 1..2 oitavas. Era 1..3,5 — 3,5 oitavas a partir
    // de uma base de ~300–500 Hz levava o OSC a ~5–6 kHz nas notas altas:
    // o "assobio de oscilador" que atormentava.
    setT("QUANTIZER", "range", rng(1.0f, 2.0f));
    setT("QUANTIZER", "glide", chance(0.4f) ? rng(0.0f, 0.25f) : 0.0f);
    connectByName("CLOCK", "euclid", "QUANTIZER", "trigger");
    bool pitched = false;
    if (hasT("SEQUENCE") && chance(0.6f)) {
        setT("SEQUENCE", "mode", static_cast<float>(rnd() % 5));
        setT("SEQUENCE", "length", static_cast<float>(pick4(3, 4, 6, 8)));
        connectByName("CLOCK", "clock", "SEQUENCE", "clock");
        pitched = connectByName("SEQUENCE", "pitch", "QUANTIZER", "cv");
    }
    if (!pitched && hasT("TURING")) {
        setT("TURING", "lock", rng(0.2f, 0.85f));
        setT("TURING", "length", static_cast<float>(pick4(6, 8, 12, 16)));
        connectByName("CLOCK", "clock", "TURING", "clock");
        pitched = connectByName("TURING", "cv", "QUANTIZER", "cv");
    }
    (void)pitched;

    // voz — segundo o voiceBias (com folga pra outras)
    struct VC { const char* mod; const char* out; };
    const VC voiceOpts[7][3] = {
        {{"OSC", "saw"}, {"OSC", "pulse"}, {"OSC", "tri"}},
        {{"MATTER", "out"}, {"STRING", "out"}, {"OSC", "tri"}},
        {{"CHORD", "out"}, {"CHORD", "out"}, {"OSC", "saw"}},
        // ruído SEMPRE rosa/marrom — branco cru como voz é chiado de
        // banda cheia (~55% da energia acima de 10 kHz), o "hiper agudo
        // que se repete" reportado pelo autor; e sempre passa por um LP
        // depois (garantia mais abaixo).
        {{"NOISE", "pink"}, {"NOISE", "brown"}, {"NOISE", "pink"}},
        {{"MEMORY", "out"}, {"OSC", "tri"}, {"NOISE", "pink"}},
        {{"SHAPE", "out"}, {"OSC", "tri"}, {"OSC", "sub"}},
        {{"FILTER", "all"}, {"OSC", "saw"}, {"MATTER", "out"}},   // feedback filter
    };
    VC vc = voiceOpts[id.voiceBias][rnd() % 3];
    if (!hasT(vc.mod)) vc = {"OSC", "saw"};
    std::size_t voiceNode = firstT(vc.mod);
    const char* voiceOutNm = vc.out;
    float voiceHz = 0.0f;   // base de altura da voz (0 = sem altura: ruído)

    // parâmetros + excitação da voz
    if (std::string(vc.mod) == "OSC") {
        // registro variado: ~70% grave, ~30% médio. Teto do médio em
        // 340 Hz — com +2 oitavas do QUANTIZER a nota mais alta chega a
        // ~1,4 kHz (musical), não a ~5 kHz.
        voiceHz = chance(0.7f) ? rng(38.0f, 175.0f) : rng(175.0f, 340.0f);
        setP(voiceNode, "freq", voiceHz);
        setP(voiceNode, "pw", rng(0.25f, 0.75f));   // não vira trem de picos
        setP(voiceNode, "drift", rng(0.0f, 0.4f));
        setP(voiceNode, "sub_div", chance(0.4f) ? 4.0f : 2.0f);   // = a antiga chave SUB2
        // (6/12/2026) a voz pelo SUB: um 40 Hz ÷ 4 = 10 Hz é infrassom, a
        // voz some (seed 3341217161504443168). O sub fica em ≥ 30 Hz: primeiro
        // divide por 2, depois sobe a oitava do OSC (sem novo sorteio)
        if (std::string(voiceOutNm) == "sub") {
            if (voiceHz / g.node(voiceNode).parameterValue("sub_div") < kSubFloorHz)
                setP(voiceNode, "sub_div", 2.0f);
            while (voiceHz / 2.0f < kSubFloorHz) voiceHz *= 2.0f;
            setP(voiceNode, "freq", voiceHz);
        }
        if (pIn(voiceNode, "pitch") >= 0)
            connectByName("QUANTIZER", "pitch", "OSC", "pitch");
    } else if (std::string(vc.mod) == "CHORD") {
        voiceHz = rng(50.0f, 180.0f);
        setP(voiceNode, "freq", voiceHz);
        setP(voiceNode, "chord", rng(0.0f, 1.0f));
        setP(voiceNode, "voices", static_cast<float>(2 + rnd() % 3));
        setP(voiceNode, "detune", rng(0.0f, 0.5f));
        setP(voiceNode, "wave", rng(0.0f, 1.0f));
        connectByName("QUANTIZER", "pitch", "CHORD", "pitch");
    } else if (std::string(vc.mod) == "MATTER" || std::string(vc.mod) == "STRING") {
        voiceHz = rng(60.0f, 260.0f);
        setP(voiceNode, "freq", voiceHz);
        setP(voiceNode, "exciter", rng(0.4f, 0.95f));
        setP(voiceNode, "damping", rng(0.05f, 0.6f));
        if (std::string(vc.mod) == "MATTER")
            setP(voiceNode, "structure", rng(0.0f, 0.9f));
        else setP(voiceNode, "decay", rng(0.55f, 0.97f));
        if (pIn(voiceNode, "freq_mod") >= 0)
            connectByName("QUANTIZER", "pitch", vc.mod, "freq_mod");
        connectByName("CLOCK", "euclid", vc.mod, vc.mod == std::string("MATTER")
            ? "strike" : "pluck");
        // fio de arco pra nunca ficar mudo
        if (hasT("NOISE")) {
            setT("NOISE", "rate", rng(30.0f, 300.0f));
            const int bi = pIn(voiceNode, "in");
            if (bi >= 0) {
                // via VCA canal 2 atenuado
                if (hasT("VCA")) {
                    setT("VCA", "level2", rng(0.06f, 0.16f));
                    connectByName("NOISE", "brown", "VCA", "in2");
                    connect({firstT("VCA"), static_cast<std::size_t>(pOut(firstT("VCA"), "out2"))},
                            {voiceNode, static_cast<std::size_t>(bi)});
                }
            }
        }
    } else if (std::string(vc.mod) == "NOISE") {
        setP(voiceNode, "rate", rng(1.0f, 500.0f));   // taxa alta = chiado
        setP(voiceNode, "spread", rng(0.0f, 0.7f));
        setP(voiceNode, "slew", rng(0.0f, 0.6f));
    } else if (std::string(vc.mod) == "MEMORY") {
        setP(voiceNode, "grain", rng(0.03f, 0.35f));
        setP(voiceNode, "density", rng(4.0f, 40.0f));
        setP(voiceNode, "spray", rng(0.0f, 0.5f));
        setP(voiceNode, "feedback", rng(0.0f, 0.7f));
        setP(voiceNode, "blend", rng(0.5f, 1.0f));
        if (hasT("OSC")) { voiceHz = rng(50.0f, 200.0f); setT("OSC", "freq", voiceHz);
            connectByName("QUANTIZER", "pitch", "OSC", "pitch");
            connectByName("OSC", "saw", "MEMORY", "in"); }
    } else if (std::string(vc.mod) == "SHAPE") {
        setP(voiceNode, "fold", rng(0.2f, 0.9f));
        setP(voiceNode, "symmetry", rng(-0.8f, 0.8f));
        setP(voiceNode, "sat", rng(0.0f, 0.5f));
        setP(voiceNode, "level", 0.9f);
        if (hasT("OSC")) { voiceHz = rng(50.0f, 180.0f); setT("OSC", "freq", voiceHz);
            connectByName("QUANTIZER", "pitch", "OSC", "pitch");
            connectByName("OSC", "tri", "SHAPE", "in");
            if (chance(0.5f)) connectByName("OSC", "sub", "SHAPE", "mod"); }
    } else if (std::string(vc.mod) == "FILTER") {   // feedback / auto-osc
        // ressonante e com CARÁTER, sem ser um seno puro perfurante fixo
        // em ~2,6 kHz (era `resonance 0.88..0.99` + cutoff travado em
        // 2600 — o "hiper agudo que se repete"). Base de corte variada e
        // geralmente mais baixa; a melodia do QUANTIZER move junto.
        setP(voiceNode, "resonance", rng(0.55f, 0.9f));
        setP(voiceNode, "drive", rng(0.1f, 0.6f));
        if (hasT("NOISE")) { setT("NOISE", "rate", rng(0.5f, 8.0f));
            connectByName("NOISE", "brown", "FILTER", "in"); }
        const float fcBase = rng(110.0f, 900.0f);
        const float fcDepth = rng(200.0f, 1800.0f);
        try { g.connectToParameter(firstT("QUANTIZER"),
            static_cast<std::size_t>(pOut(firstT("QUANTIZER"), "pitch")),
            firstT("FILTER"), "cutoff", fcDepth, fcBase, true); } catch (...) {}
    }

    // ---- LADDER na voz grave (11/11/2026, autor: "de acordo") ---------
    // Voz OSC abaixo de ~110 Hz: em ~40 % dessas seeds a escada entra no
    // lugar do FILTER (na cadeia ou na rede de segurança). A decisão vem de
    // uma corrente própria (20) e o ramo da escada consome os MESMOS
    // sorteios do FILTER — as seeds sem escada não mudam por causa disto.
    const std::uint64_t seedS = seed ? seed : 0x9E3779B97F4A7C15ULL;
    const bool bassLadder = std::string(vc.mod) == "OSC" && voiceHz > 0.0f
        && voiceHz < 110.0f && hasT("LADDER") && seedUnit(seedS, 20) < 0.4f;
    std::size_t ladderNode = N;
    auto setLadder = [&](std::size_t ln, float cut01, float res01) {
        setP(ln, "cutoff", 120.0f + 1300.0f * cut01);
        setP(ln, "resonance", 0.25f + 0.55f * res01);
        setP(ln, "diode", seedUnit(seedS, 21));
        setP(ln, "drive", 0.1f + 0.4f * seedUnit(seedS, 23));
        setP(ln, "comp", 1.0f);   // o grave nunca some
    };

    // a VOZ é sacrossanta: o passeio não mexe nas entradas dela (senão
    // FM/sync/mod aleatório emudece o timbre). Sobram 79 outras entradas.
    spine[voiceNode] = 1;
    for (std::size_t p = 0; p < g.node(voiceNode).inputCount(); ++p)
        inUsed[voiceNode][p] = 1;

    // cadeia de processamento: 0-3 bus processors em série (por complexity)
    std::size_t bodyNode = voiceNode;
    const char* bodyOut = voiceOutNm;

    // ---- PAR DE OSC (11/11/2026, instâncias) ---------------------------
    // Às vezes a voz OSC ganha a cópia do OSC: levemente desafinada (a
    // espessura do batimento) ou num intervalo (oitava, quinta) — somadas
    // no VCA de cópia antes da cadeia. Por que vários VCOs: o autor
    // perguntou em 10/11 ("porque muitos synth possuem vários vcos?").
    bool rawPair = false;
    if (makeCopy && std::string(vc.mod) == "OSC" && voiceHz > 0.0f
        && chance(0.25f + 0.3f * id.complexity)) {
        const std::size_t o2 = copyOf("OSC"), mx2 = copyOf("VCA");
        if (o2 < N && mx2 < N) {
            float factor;
            if (chance(0.6f)) {                         // espessura
                const float cents = rng(3.0f, 12.0f) * (chance(0.5f) ? 1.0f : -1.0f);
                factor = std::exp2(cents / 1200.0f);
            } else {                                    // intervalo
                const float v[3] = {0.5f, 2.0f, 1.5f};
                factor = v[rnd() % 3];
            }
            // pela saída SUB, o intervalo para baixo vira para cima (o sub
            // do segundo OSC também fica em ≥ 30 Hz; SUBD dele = 2)
            if (std::string(voiceOutNm) == "sub" && voiceHz * factor / 2.0f < kSubFloorHz)
                factor = factor < 1.0f ? 1.0f / factor : factor * 2.0f;
            setP(o2, "freq", std::clamp(voiceHz * factor, 20.0f, 700.0f));
            setP(o2, "pw", rng(0.25f, 0.75f));
            setP(o2, "drift", rng(0.0f, 0.3f));
            setP(mx2, "level1", 0.6f);
            setP(mx2, "level2", factor > 0.9f && factor < 1.1f ? 0.6f : 0.4f);
            const bool ok = connectIds(firstT("QUANTIZER"), "pitch", o2, "pitch")
                && connectIds(voiceNode, voiceOutNm, mx2, "in1")
                && connectIds(o2, voiceOutNm, mx2, "in2");
            if (ok) {
                bodyNode = mx2; bodyOut = "sum"; rawPair = true;
                spine[o2] = 1; spine[mx2] = 1;
            }
        }
    }
    // DYNAMICS desde 9/11 (decisão do autor; as seeds anteriores mudaram);
    // SPRING e PRISM também em 9/11 — processadores de áudio só entram no
    // patch pela cadeia; o passeio quase nunca os alcança (2,7 % das seeds).
    const char* procs[8] = {"FILTER", "SHAPE", "LPG", "PARAMETRIC", "SPACE", "DYNAMICS",
                            "SPRING", "PRISM"};
    const int nProc = static_cast<int>(std::lround(id.complexity * 3.0f))
        + (chance(0.4f) ? 1 : 0);
    for (int pi = 0; pi < nProc; ++pi) {
        const char* pr = procs[rnd() % 8];
        if (!hasT(pr) || firstT(pr) == bodyNode) continue;
        const bool asLadder = bassLadder && ladderNode >= N && std::string(pr) == "FILTER";
        const std::size_t prNode = asLadder ? firstT("LADDER") : firstT(pr);
        const int ai = pIn(prNode, "in");
        const int so = pOut(bodyNode, bodyOut);
        if (ai < 0 || so < 0) continue;
        if (!connect({bodyNode, static_cast<std::size_t>(so)},
                     {prNode, static_cast<std::size_t>(ai)})) continue;
        bodyNode = prNode;
        spine[bodyNode] = 1;
        if (asLadder) {
            // os mesmos 4–5 sorteios do FILTER, levados à faixa da escada
            const float cut = (rng(150.0f, 6000.0f) - 150.0f) / 5850.0f;
            const float res = (rng(0.05f, 0.85f) - 0.05f) / 0.8f;
            (void)rng(0.0f, 0.5f);
            (void)(chance(0.3f) ? rng(0.1f, 0.6f) : 0.0f);
            const char* o = pickS5("all", "all", "low", "center", "high");
            setLadder(bodyNode, cut * 0.6f, res);
            bodyOut = std::string(o) == "high" ? "lp2" : "lp4";
            ladderNode = bodyNode;
        } else if (std::string(pr) == "FILTER") {
            setP(bodyNode, "cutoff", rng(150.0f, 6000.0f));
            setP(bodyNode, "resonance", rng(0.05f, 0.85f));
            setP(bodyNode, "spread", rng(0.0f, 0.5f));
            setP(bodyNode, "drive", chance(0.3f) ? rng(0.1f, 0.6f) : 0.0f);
            bodyOut = pickS5("all", "all", "low", "center", "high");
            // (6/12/2026) passa-alta ou banda muito acima da nota apaga a
            // voz (seed 3341217161504443168: sub a 10 Hz numa passa-alta de
            // 5 kHz). O corte fica a poucos harmônicos da fundamental.
            const float f0 = voiceHz <= 0.0f ? 0.0f
                : std::string(voiceOutNm) == "sub"
                    ? voiceHz / g.node(voiceNode).parameterValue("sub_div") : voiceHz;
            const bool hp = std::string(bodyOut) == "high", bp = std::string(bodyOut) == "center";
            if (f0 > 0.0f && (hp || bp)) {
                const float top = std::max(150.0f, f0 * (hp ? 6.0f : 12.0f));
                if (g.node(bodyNode).parameterValue("cutoff") > top) setP(bodyNode, "cutoff", top);
            }
        } else if (std::string(pr) == "SHAPE") {
            setP(bodyNode, "fold", rng(0.1f, 0.8f));
            setP(bodyNode, "symmetry", rng(-0.6f, 0.6f));
            setP(bodyNode, "wrap", chance(0.3f) ? rng(0.0f, 0.6f) : 0.0f);
            setP(bodyNode, "sat", rng(0.0f, 0.5f));
            setP(bodyNode, "level", 0.9f);
            bodyOut = "out";
        } else if (std::string(pr) == "LPG") {
            setP(bodyNode, "mode", rng(0.0f, 1.0f));
            setP(bodyNode, "response", rng(0.05f, 0.6f));
            setP(bodyNode, "resonance", rng(0.0f, 0.6f));
            setP(bodyNode, "offset", chance(0.5f) ? rng(0.0f, 0.3f) : 0.0f);
            connectByName("CLOCK", "euclid", "LPG", "strike");
            bodyOut = "out";
        } else if (std::string(pr) == "PARAMETRIC") {
            setP(bodyNode, "type2", 3.0f);
            setP(bodyNode, "freq2", rng(180.0f, 2200.0f));
            // realce contido: Q até 2,5 e ganho até +6 dB. Q 5 + +9 dB
            // era um pico-agulha ressonante que "assobiava" em cada nota.
            setP(bodyNode, "gain2", rng(-6.0f, 6.0f));
            setP(bodyNode, "q2", rng(0.6f, 2.5f));
            setP(bodyNode, "mix", 1.0f);
            bodyOut = "out";
        } else if (std::string(pr) == "DYNAMICS") {
            // compressão musical, nunca um susto: limiar −30..−12 dB,
            // ratio 2–6, ataque 2–30 ms, release 60–400 ms; o GAIN devolve
            // só parte do que a curva tira (nunca mais que ela abaixa).
            const float thr = rng(-30.0f, -12.0f);
            const float ratio = rng(2.0f, 6.0f);
            setP(bodyNode, "thresh", thr);
            setP(bodyNode, "ratio", ratio);
            setP(bodyNode, "attack", rng(2.0f, 30.0f));
            setP(bodyNode, "release", rng(60.0f, 400.0f));
            setP(bodyNode, "knee", rng(3.0f, 10.0f));
            setP(bodyNode, "makeup", std::min(12.0f, -thr * (1.0f - 1.0f / ratio) * 0.35f));
            setP(bodyNode, "detect", chance(0.5f) ? 1.0f : 0.0f);
            setP(bodyNode, "breath", chance(0.35f) ? rng(0.3f, 1.0f) : 0.0f);
            setP(bodyNode, "drift", chance(0.3f) ? rng(0.1f, 0.6f) : 0.0f);
            // às vezes o bumbo abaixa a voz: o pad que respira
            if (hasT("DRUM") && chance(0.35f)
                && connectByName("DRUM", "out", "DYNAMICS", "side"))
                setP(bodyNode, "side_mix", 1.0f);
            else
                setP(bodyNode, "side_mix", 0.0f);
            bodyOut = "out";
        } else if (std::string(pr) == "SPRING") {
            // a mola como espaço: cauda média, gotejamento presente,
            // mistura contida — nunca o "boing" no máximo por sorteio
            setP(bodyNode, "decay", rng(0.6f, 0.92f));
            setP(bodyNode, "tension", rng(0.2f, 0.8f));
            setP(bodyNode, "damp", rng(0.2f, 0.7f));
            setP(bodyNode, "drip", rng(0.3f, 0.8f));
            setP(bodyNode, "mix", rng(0.2f, 0.5f));
            bodyOut = "out";
        } else if (std::string(pr) == "PRISM") {
            // dispersão audível sem desfazer a nota: atraso por banda
            // até 250 ms, realimentação contida
            setP(bodyNode, "disp", rng(20.0f, 250.0f));
            setP(bodyNode, "curve", rng(-1.0f, 1.0f));
            setP(bodyNode, "spread", rng(0.3f, 0.9f));
            setP(bodyNode, "feedback", rng(0.0f, 0.5f));
            setP(bodyNode, "mix", rng(0.3f, 0.7f));
            bodyOut = "out";
        } else {  // SPACE
            setP(bodyNode, "time", rng(0.02f, 1.0f));
            setP(bodyNode, "feedback", rng(0.1f, 0.8f));
            setP(bodyNode, "diffusion", rng(0.3f, 0.95f));
            setP(bodyNode, "mix", rng(0.3f, 0.8f));
            bodyOut = "out";
        }
    }

    // REDE DE SEGURANÇA — voz brilhante que NÃO passou por nenhum
    // processador (nProc=0, comum nos seeds minimalistas) ganha UM
    // passa-baixa musical à força. Sem isto, um ruído rosa cru ou uma
    // serra crua vão direto pro MIXER — o "hiper agudo" que se repetia.
    {
        const std::string vt = typ(voiceNode);
        const bool brightRaw = rawPair || (bodyNode == voiceNode
            && (vt == "NOISE" || vt == "OSC" || vt == "SHAPE"
                || vt == "FILTER"));
        if (brightRaw && hasT("FILTER") && firstT("FILTER") != voiceNode) {
            const bool asLadder = bassLadder && ladderNode >= N;
            const std::size_t flt = asLadder ? firstT("LADDER") : firstT("FILTER");
            const int ai = pIn(flt, "in");
            const int so = pOut(bodyNode, bodyOut);
            if (ai >= 0 && so >= 0
                && connect({bodyNode, static_cast<std::size_t>(so)},
                           {flt, static_cast<std::size_t>(ai)})) {
                if (asLadder) {
                    const float cut = (rng(400.0f, 3200.0f) - 400.0f) / 2800.0f;
                    const float res = (rng(0.05f, 0.4f) - 0.05f) / 0.35f;
                    setLadder(flt, 0.03f + 0.5f * cut, 0.2f + 0.8f * res);
                    bodyOut = "lp4";
                    ladderNode = flt;
                } else {
                    setP(flt, "cutoff", rng(400.0f, 3200.0f));
                    setP(flt, "resonance", rng(0.05f, 0.4f));
                    bodyOut = "all";
                }
                bodyNode = flt;
                spine[flt] = 1;
            }
        }
    }

    // ---- ENVELOPE DO FILTRO (11/11/2026, instâncias) -------------------
    // Quando o FILTER está na cadeia da voz, às vezes a cópia do ENVELOPE o
    // abre e fecha a cada nota — o contorno de filtro separado do de
    // volume, a gramática do baixo (pesquisa do grave, 10/11).
    // (11/11/2026) com a escada na voz, o envelope abre a escada
    if (makeCopy && (ladderNode < N || (hasT("FILTER") && firstT("FILTER") != voiceNode))
        && spine[ladderNode < N ? ladderNode : firstT("FILTER")]
        && chance(0.3f + 0.3f * id.complexity)) {
        const std::size_t e2 = copyOf("ENVELOPE"),
                          flt = ladderNode < N ? ladderNode : firstT("FILTER");
        if (e2 < N) {
            setP(e2, "mode", 1.0f);
            setP(e2, "attack", rng(0.002f, 0.02f));
            setP(e2, "decay", rng(0.08f, 0.6f));
            setP(e2, "sustain", 0.0f);
            setP(e2, "release", rng(0.05f, 0.3f));
            setP(e2, "level", 1.0f);
            if (connectIds(firstT("CLOCK"), "euclid", e2, "gate")
                && connectIds(e2, "env", flt, "cutoff_mod")) {
                // 1–2 oitavas de abertura (ganho do cabo) a partir de um
                // corte mais baixo: o envelope é quem abre
                g.cable(g.cableCount() - 1).setGain(rng(1.0f, 2.0f));
                setP(flt, "cutoff", rng(150.0f, 700.0f));
                spine[e2] = 1;
            }
        }
    }

    // dinâmica: ENVELOPE gatilhado (se ainda não passou por LPG e a voz
    // não é um ressoador com decay próprio)
    const bool bodyIsLpg = typ(bodyNode) == "LPG";
    const bool voiceRings = typ(voiceNode) == "MATTER" || typ(voiceNode) == "STRING";
    if (hasT("ENVELOPE") && !bodyIsLpg && (!voiceRings || chance(0.4f))) {
        std::size_t e = firstT("ENVELOPE");
        setP(e, "mode", chance(0.5f) ? 0.0f : 1.0f);
        setP(e, "attack", rng(0.002f, 0.4f));
        setP(e, "decay", rng(0.05f, 1.6f));
        setP(e, "sustain", chance(0.45f) ? rng(0.1f, 0.7f) : 0.0f);
        setP(e, "release", rng(0.03f, 1.4f));
        setP(e, "curve", rng(0.2f, 0.9f));
        const int ai = pIn(e, "in"), so = pOut(bodyNode, bodyOut);
        if (ai >= 0 && so >= 0
            && connect({bodyNode, static_cast<std::size_t>(so)},
                       {e, static_cast<std::size_t>(ai)})) {
            connectByName("CLOCK", "euclid", "ENVELOPE", "gate");
            bodyNode = e; bodyOut = "out"; spine[e] = 1;
        }
    }

    // ---- ACCENT com a escada (11/11/2026, autor: "de acordo") ----------
    // Em ~40 % das seeds com escada: o acento escuta a linha (o gate da voz
    // e a altura) e mexe em três coisas ao mesmo tempo — DEC encurta o
    // envelope, SWP empilha a ressonância, FC abre a escada (se o FC
    // estiver livre). Ganhos de cabo contidos. Corrente própria (22, 24…).
    if (ladderNode < N && hasT("ACCENT") && !spine[firstT("ACCENT")]
        && seedUnit(seedS, 22) < 0.4f) {
        const std::size_t ac = firstT("ACCENT");
        setP(ac, "metric", 0.5f + 0.3f * seedUnit(seedS, 24));
        setP(ac, "leap", 0.3f + 0.3f * seedUnit(seedS, 25));
        setP(ac, "apex", 0.3f + 0.4f * seedUnit(seedS, 26));
        setP(ac, "external", 0.0f);
        setP(ac, "agogic", 0.2f);
        setP(ac, "synco", 0.0f);
        setP(ac, "cycle", seedUnit(seedS, 27) < 0.5f ? 4.0f : 8.0f);
        setP(ac, "inherit", 0.3f);
        setP(ac, "suppress", 0.3f);
        setP(ac, "depth", 0.5f + 0.3f * seedUnit(seedS, 28));
        if (connectIds(firstT("CLOCK"), "euclid", ac, "gate")) {
            connectIds(firstT("QUANTIZER"), "pitch", ac, "pitch");
            spine[ac] = 1;
            const std::size_t env = firstT("ENVELOPE");
            if (hasT("ENVELOPE") && spine[env] && connectIds(ac, "decay", env, "time_mod"))
                g.cable(g.cableCount() - 1).setGain(0.5f);
            if (connectIds(ac, "sweep", ladderNode, "res_mod"))
                g.cable(g.cableCount() - 1).setGain(0.2f);
            if (connectIds(ac, "cutoff", ladderNode, "cutoff_mod"))
                g.cable(g.cableCount() - 1).setGain(0.6f);
        }
    }

    for (const char* st : {"CLOCK", "QUANTIZER", "SEQUENCE", "TURING",
                           "MIXER", "MASTER", "DRIFT", "HARMONY"})
        if (hasT(st)) spine[firstT(st)] = 1;

    // ================ MIXER <- corpo + soltos ; MASTER -> sink =====
    // canal da voz mira ~−6 dBFS de barramento — folga pra as camadas,
    // os cabos do passeio e a modulação. Era rng(-2, +5): +5 dB mandava
    // o barramento pra +2..+8 dBFS e o MASTER limitava demais (o "clipe").
    const float gain1 = rng(-10.0f, -2.0f);
    setT("MIXER", "gain1", gain1);
    // pan SEMPRE no centro em todo seed (pedido do autor, 2026-09-08) — ele
    // abre no palco à mão se quiser. Era rng(-0.4, 0.4).
    setT("MIXER", "pan1", 0.0f);
    if (hasT("MIXER")) {
        const int ci = pIn(firstT("MIXER"), "ch1"), so = pOut(bodyNode, bodyOut);
        if (ci >= 0 && so >= 0)
            connect({bodyNode, static_cast<std::size_t>(so)},
                    {firstT("MIXER"), static_cast<std::size_t>(ci)});
    }
    if (hasT("MASTER") && hasT("MIXER")) {
        setT("MASTER", "width", rng(0.85f, 1.5f));
        // fixo (não sorteado) — 75% do slider (faixa -60..+12 -> -6 dB) em
        // TODO seed, sem exceção; o autor ajusta a partir daí. O limitador
        // true-peak + body-guard do MASTER (ligados por default) seguram o
        // teto em -1 dBFS. (30% / -38,4 dB até 2026-09-05; 50% / -24 dB
        // até 2026-09-10; a pedido do autor.)
        setT("MASTER", "gain", -6.0f);
        // O `out_gain` do MIXER volta a 0 dB em TODA seed (9/11/2026). O
        // equilíbrio de volume (`SeedBalance.hpp`) põe ali o que não coube
        // no MASTER; como nada o zerava, ele só subia de clique em clique e
        // travava em +12 dB — o patch do autor estava 12 LU acima do alvo
        // ("percebi que o som estava alto"). 0 é o valor do rack de prova
        // da medição, então rack vivo e prova voltam a coincidir.
        setT("MIXER", "out_gain", 0.0f);
        connectByName("MIXER", "out", "MASTER", "in");
        if (haveSink) {
            const int mo = pOut(firstT("MASTER"), "out");
            if (mo >= 0) {
                g.disconnect(sink, 0);
                try { g.connect(firstT("MASTER"), static_cast<std::size_t>(mo), sink, 0); }
                catch (...) {}
            }
        }
    }

    // ================ CONJUNTO: os quatro canais (10/11/2026) =========
    // Um papel por canal (`dossies/PROPOSTA_quatro_canais_da_seed.md`):
    //   ch1 voz (acima) · ch2 contravoz · ch3 textura (depois do passeio)
    //   · ch4 eco ou pulso. Quantos soam é o gene `ensemble`.
    // Pedido do autor: "mais seeds utilizando os quatro canais, sobretudo
    // para resultados polifônicos e mais espacialidades de pan"; condição:
    // nenhum problema técnico de qualidade de som (`test_seed_quality`).
    // Antes: 48 % das seeds com 1 canal, 0 % com 4, e nenhuma camada com
    // altura própria.
    const bool wantStage = kSeedOpensStage;
    const float side = chance(0.5f) ? 1.0f : -1.0f;   // lado da contravoz
    auto toChannel = [&](std::size_t n, const char* out, int ch,
                         float gainDb, float home) -> bool {
        if (!hasT("MIXER")) return false;
        const std::size_t mx = firstT("MIXER");
        const std::string c = std::to_string(ch);
        const int ci = pIn(mx, ("ch" + c).c_str()), so = pOut(n, out);
        if (ci < 0 || so < 0) return false;
        if (!connect({n, static_cast<std::size_t>(so)}, {mx, static_cast<std::size_t>(ci)}))
            return false;
        setP(mx, ("gain" + c).c_str(), std::max(-30.0f, gainDb));
        setP(mx, ("pan" + c).c_str(), wantStage ? home : 0.0f);
        return true;
    };
    auto freeNode = [&](const char* t) { return hasT(t) && !spine[firstT(t)]; };
    int voices = 1;
    // a contravoz, para as regras de limite (o BLEFE se põe no gatilho dela)
    std::size_t cvGenNode = N, cvTrigNode = N;
    const char* cvTrigIn = nullptr;

    // ---- ch2 CONTRAVOZ: segunda linha com altura própria -----------
    // As notas vêm da voz: ARP (raiz = a nota da voz → acorde em torno da
    // melodia) ou MARKOV (aprende as transições da voz e improvisa na
    // mesma língua). Num relógio próprio, mais lento quando há mais vozes.
    // Registro: uma oitava acima ou abaixo da voz, para não se mascararem;
    // e nunca acima de 330 Hz de base (com a melodia e o arpejo por cima,
    // a nota mais alta fica em ~2,6 kHz, não no assobio).
    if (id.ensemble >= 2 && hasT("QUANTIZER")) {
        const bool up = voiceHz <= 0.0f || voiceHz * 2.0f <= 330.0f;
        // ARP abaixo só com a voz alta o bastante para duas oitavas
        // abaixo (o arpejo sobe até uma oitava a partir da raiz)
        const bool arpOk = freeNode("ARP") && (up || voiceHz >= 220.0f);
        const bool mkOk = freeNode("MARKOV") && (up || voiceHz >= 110.0f);
        const bool useArp = arpOk && (!mkOk || chance(0.5f));
        float singerHz = voiceHz <= 0.0f ? rng(90.0f, 220.0f)
                       : up ? voiceHz * 2.0f
                       : voiceHz * (useArp ? 0.25f : 0.5f);
        singerHz = std::clamp(singerHz, 55.0f, 330.0f);

        // quem canta: STRING/MATTER (golpe próprio, corpo e decaimento)
        // ou um oscilador → LPG (o LPG é o envelope e o filtro)
        struct SG { const char* mod; const char* pitchIn; const char* trigIn; bool lpg; };
        // (11/11/2026, instâncias) a contravoz também pode cantar num OSC só
        // dela, e usa a CÓPIA de STRING/MATTER/LPG/OSC quando a voz já
        // ocupa a primeira instância — "a contravoz também é importante"
        const SG opts[7] = {{"STRING", "freq_mod", "pluck", false},
                            {"MATTER", "freq_mod", "strike", false},
                            {"PULSAR", "pitch", nullptr, true},
                            {"WAVETABLE", "pitch", nullptr, true},
                            {"ADDITIVE", "pitch", nullptr, true},
                            {"OPERATOR", "pitch", nullptr, true},
                            {"OSC", "pitch", nullptr, true}};
        // o nó livre de um tipo: a primeira instância, ou a cópia
        auto nodeFor = [&](const char* t) -> std::size_t {
            if (hasT(t) && !spine[firstT(t)] && firstT(t) != voiceNode) return firstT(t);
            const std::size_t c = makeCopy ? copyOf(t) : N;
            return (c < N && !spine[c]) ? c : N;
        };
        const SG* sg = nullptr;
        std::size_t sn = N, lpN = N;
        for (int tries = 0; tries < 10 && !sg; ++tries) {
            const SG& o = opts[rnd() % 7];
            const std::size_t cand = nodeFor(o.mod);
            if (cand >= N) continue;
            const std::size_t lp = o.lpg ? nodeFor("LPG") : N;
            if (o.lpg && lp >= N) continue;
            sg = &o; sn = cand; lpN = lp;
        }
        const char* gen = useArp ? "ARP" : "MARKOV";
        if (sg && (arpOk || mkOk)) {
            const std::size_t gn = firstT(gen);
            // relógio: CLOCK dividido pela LOGIC; a contravoz não passa
            // de ~4 notas/s (2,5 com 3–4 vozes)
            const float clockHz = id.bpm / 60.0f * static_cast<float>(id.mult);
            const float maxHz = id.ensemble >= 3 ? 2.5f : 4.0f;
            int div = id.ensemble >= 3 ? pick4(2, 3, 4, 4) : pick4(1, 2, 2, 3);
            div = std::clamp(std::max(div, static_cast<int>(std::ceil(clockHz / maxHz))), 1, 32);
            bool clocked = false;
            if (freeNode("LOGIC")) {
                setT("LOGIC", "divide", static_cast<float>(div));
                setT("LOGIC", "gate_len", rng(0.3f, 0.7f));
                clocked = connectByName("CLOCK", "clock", "LOGIC", "clock")
                       && connectByName("LOGIC", "div", gen, "clock");
                if (clocked) spine[firstT("LOGIC")] = 1;
            }
            setP(gn, "rate", std::clamp(clockHz / static_cast<float>(div), 0.2f, maxHz));
            setP(gn, "gate_len", rng(0.3f, 0.75f));
            if (useArp) {
                setP(gn, "chord", static_cast<float>(rnd() % 10));
                setP(gn, "inversion", static_cast<float>(rnd() % 3));
                setP(gn, "octaves", 1.0f);
                setP(gn, "mode", static_cast<float>(rnd() % 8));
                setP(gn, "skip", chance(0.4f) ? rng(0.1f, 0.35f) : 0.0f);
                connectByName("QUANTIZER", "pitch", "ARP", "root");
            } else {
                setP(gn, "temp", rng(0.5f, 1.4f));
                setP(gn, "memory", rng(0.5f, 0.95f));
                setP(gn, "learn", 1.0f);
                setP(gn, "octave", 0.0f);
                connectByName("QUANTIZER", "pitch", "MARKOV", "learn_pitch");
                connectByName("QUANTIZER", "gate", "MARKOV", "learn_gate");
            }
            spine[gn] = 1;

            std::size_t outNode = sn; const char* outNm = "out";
            setP(sn, "freq", singerHz);
            bool sung = connectIds(gn, "pitch", sn, sg->pitchIn);
            if (!sg->lpg) {
                if (std::string(sg->mod) == "STRING") {
                    setP(sn, "decay", rng(0.5f, 0.9f));
                    // (6/12/2026, autor "o 1 com um pouco do 2") 0,2–0,55:
                    // acima disso a corda abafa e some no mix
                    setP(sn, "damping", rng(0.2f, 0.55f));
                } else {
                    setP(sn, "structure", rng(0.0f, 0.8f));
                    setP(sn, "brightness", rng(0.25f, 0.6f));
                    setP(sn, "damping", rng(0.25f, 0.65f));
                }
                setP(sn, "exciter", rng(0.4f, 0.85f));
                sung = sung && connectIds(gn, "gate", sn, sg->trigIn);
            } else {
                const std::size_t lp = lpN;
                setP(lp, "mode", rng(0.3f, 1.0f));
                setP(lp, "response", rng(0.1f, 0.45f));
                setP(lp, "resonance", rng(0.0f, 0.35f));
                setP(lp, "offset", 0.0f);
                const std::string m = sg->mod;
                if (m == "PULSAR") { setP(sn, "formant", rng(0.8f, 3.0f)); setP(sn, "level", 0.7f); }
                if (m == "OPERATOR") setP(sn, "index", rng(0.05f, 0.4f));
                if (m == "ADDITIVE") setP(sn, "tilt", rng(0.2f, 0.6f));
                if (m == "WAVETABLE") setP(sn, "pos", rng(0.0f, 1.0f));
                const char* sOut = m == "OSC" ? (chance(0.5f) ? "saw" : "tri") : "out";
                sung = sung && connectIds(sn, sOut, lp, "in")
                            && connectIds(gn, "gate", lp, "strike");
                if (sung) { spine[lp] = 1; outNode = lp; }
            }
            if (sung && toChannel(outNode, outNm, 2, gain1 - rng(4.0f, 8.0f), 0.30f * side)) {
                spine[sn] = 1;
                ++voices;
                cvGenNode = gn;
                cvTrigNode = sg->lpg ? lpN : sn;
                cvTrigIn = sg->lpg ? "strike" : sg->trigIn;
            }
        }
    }

    // ---- ch4 ECO (o corpo da voz num lugar) ou PULSO (percussão) -------
    if (id.ensemble >= 4) {
        bool done = false;
        if (chance(0.6f)) {
            struct EC { const char* mod; const char* wet; };
            const EC ecs[5] = {{"SPRING", "wet"}, {"PRISM", "wet"}, {"SPACE", "wet"},
                               {"LOOPER", "wet"}, {"HALL", "l"}};
            // um espaço que já está na cadeia da voz dá a sua cauda
            // separada; senão, um espaço livre ouve o corpo da voz
            for (const EC& e : ecs)
                if (!done && hasT(e.mod) && spine[firstT(e.mod)] && firstT(e.mod) != voiceNode
                    && toChannel(firstT(e.mod), e.wet, 4, gain1 - rng(3.0f, 8.0f), -0.40f * side))
                    done = true;
            for (int tries = 0; tries < 6 && !done; ++tries) {
                const EC& e = ecs[rnd() % 5];
                if (!freeNode(e.mod)) continue;
                const std::size_t en = firstT(e.mod);
                const int ai = pIn(en, "in"), so = pOut(bodyNode, bodyOut);
                if (ai < 0 || so < 0) continue;
                if (!connect({bodyNode, static_cast<std::size_t>(so)}, {en, static_cast<std::size_t>(ai)}))
                    continue;
                const std::string m = e.mod;
                if (m == "SPRING") { setP(en, "decay", rng(0.6f, 0.9f)); setP(en, "damp", rng(0.3f, 0.7f));
                                     setP(en, "drip", rng(0.2f, 0.6f)); }
                if (m == "PRISM") { setP(en, "disp", rng(40.0f, 250.0f)); setP(en, "feedback", rng(0.0f, 0.4f)); }
                if (m == "SPACE") { setP(en, "time", rng(0.15f, 0.9f)); setP(en, "feedback", rng(0.2f, 0.6f));
                                    setP(en, "diffusion", rng(0.5f, 0.95f)); }
                if (m == "LOOPER") { setP(en, "time", rng(0.2f, 1.2f)); setP(en, "feedback", rng(0.2f, 0.6f));
                                     setP(en, "age", rng(0.2f, 0.6f)); }
                if (m == "HALL") { setP(en, "size", rng(0.4f, 0.9f)); setP(en, "decay", rng(0.4f, 0.8f));
                                   setP(en, "damp", rng(0.3f, 0.7f)); setP(en, "mix", 1.0f); }
                spine[en] = 1;
                done = toChannel(en, e.wet, 4, gain1 - rng(3.0f, 8.0f), -0.40f * side);
            }
        }
        if (!done && freeNode("DRUM")) {
            const std::size_t dn = firstT("DRUM");
            setP(dn, "tone", rng(40.0f, 140.0f));
            setP(dn, "bend", rng(0.2f, 0.7f));
            setP(dn, "decay", rng(0.15f, 0.55f));
            setP(dn, "snap", rng(0.05f, 0.4f));
            setP(dn, "drive", chance(0.3f) ? rng(0.0f, 0.3f) : 0.0f);
            if (connectByName("CLOCK", chance(0.5f) ? "accent" : "euclid", "DRUM", "gate")) {
                spine[dn] = 1;
                done = toChannel(dn, "out", 4, rng(-20.0f, -12.0f), -0.40f * side);
            }
        }
        if (done) ++voices;
    }

    // ================ PASSEIO PONDERADO (o coração) ================
    // teto por passeio: mínimo 3 (inalterado); topo ×75 — o autor pediu
    // patches bem densos pra testar vários módulos de uma vez (2026-09-08,
    // era ×40). O laço já se auto-limita (12 tentativas por cabo, só porta
    // livre), então pedir 75 não põe 75 — põe o que couber.
    const int nCables = 3 + static_cast<int>(std::lround(id.complexity * 75.0f));
    // O passeio só cabeia em módulos que JÁ CHEGAM À SAÍDA (`feeds`) —
    // assim todo cabo tem função sonora. `feeds` CRESCE durante o passeio:
    // ligar `OSC.saw → SHAPE.mod` (SHAPE audível) faz o OSC e o que o
    // alimenta passarem a chegar à saída, abrindo novos destinos válidos.
    // Recalculado a cada cabo (O(nós+cabos), microssegundos).
    std::vector<char> feeds = haveSink ? g.nodesFeeding(sink)
                                       : std::vector<char>(N, 1);
    // distância (em cabos) de cada nó até o que já soava antes do passeio
    const std::vector<char> walkBase = feeds;
    std::vector<int> walkDepth(N, 0);
    auto computeWalkDepth = [&]() {
        std::fill(walkDepth.begin(), walkDepth.end(), 1 << 20);
        std::vector<std::size_t> q;
        for (std::size_t n = 0; n < N; ++n)
            if (n < walkBase.size() && walkBase[n]) { walkDepth[n] = 0; q.push_back(n); }
        for (std::size_t h = 0; h < q.size(); ++h)
            for (std::size_t i = 0; i < g.cableCount(); ++i) {
                const std::size_t t = g.cable(i).target().node, f = g.cable(i).source().node;
                if (t == q[h] && f < N && walkDepth[f] > walkDepth[t] + 1) {
                    walkDepth[f] = walkDepth[t] + 1; q.push_back(f);
                }
            }
    };
    for (int c = 0; c < nCables; ++c) {
        if (haveSink) feeds = g.nodesFeeding(sink);
        computeWalkDepth();
        // 1) escolhe uma classe de destino, depois um destino livre nela
        float dw[5] = {3.0f, 1.5f, 6.0f, 4.0f, 1.5f};
        // mais cedo prioriza gate/pitch/audio; mais tarde, mod
        if (c < 4) { dw[SEED_DST_GATE] = 5.0f; dw[SEED_DST_PITCH] = 3.0f; dw[SEED_DST_AUDIO] = 4.0f; }
        float dtot = 0.0f; for (float x : dw) dtot += x;
        float dr = f01() * dtot; int dc = 0;
        for (; dc < 4; ++dc) { if (dr < dw[dc]) break; dr -= dw[dc]; }
        // destino livre aleatório — SÓ em módulo que chega à saída
        Port d{0, 0}; bool okD = false;
        for (int tries = 0; tries < 16 && !okD; ++tries) {
            if (dst[dc].empty()) break;
            const Port cand = dst[dc][rnd() % dst[dc].size()];
            // MIXER/MASTER não são destino do passeio — as camadas
            // extras entram pela seção controlada abaixo (senão o passeio
            // joga fonte crua direto no barramento de saída)
            if (typ(cand.node) == "MIXER" || typ(cand.node) == "MASTER")
                continue;
            if (cand.node < feeds.size() && !feeds[cand.node])
                continue;   // destino não soa — cabo seria sem função
            if (cand.node < N && walkDepth[cand.node] >= kSeedMaxWalkDepth - 1)
                continue;   // longe demais da voz: a modulação se diluiria
            // (6/12/2026, seed 5556938585949004919) o RESET do LOGIC fica
            // fora do passeio: um gatilho mais rápido que a divisão zera a
            // contagem e o DIV nunca sai — calava a cadeia inteira depois dele
            if (typ(cand.node) == "LOGIC" && pIn(cand.node, "reset") == static_cast<int>(cand.port))
                continue;
            if (cand.node < N && cand.port < inUsed[cand.node].size()
                && !inUsed[cand.node][cand.port]) { d = cand; okD = true; }
        }
        if (!okD) continue;
        // 2) escolhe a fonte ponderada por W[src][dc]
        float sw[6];
        for (int sc = 0; sc < 6; ++sc)
            sw[sc] = src[sc].empty() ? 0.0f : W[sc][dc];
        float stot = 0.0f; for (float x : sw) stot += x;
        if (stot <= 0.0f) continue;
        float sr2 = f01() * stot; int sc = 0;
        for (; sc < 5; ++sc) { if (sr2 < sw[sc]) break; sr2 -= sw[sc]; }
        const Port sp = src[sc][rnd() % src[sc].size()];
        if (sp.node == d.node) continue;
        // uma cópia (2ª instância) só entra no passeio se a seed já a pôs
        // num papel — senão o rack ganharia cópias por acaso (11/11/2026)
        if (copyOf(typ(sp.node).c_str()) == sp.node && !spine[sp.node]) continue;
        connect(sp, d);
    }

    // ================ camadas soltas -> mixer ch2/3 ==============
    // No máx 2 camadas extras, BEM baixas, e SÓ de fontes JÁ PROCESSADAS
    // — a saída de um FILTER/WASP/LPG/SPACE/PARAMETRIC. Um oscilador CRU
    // (OSC/PLL/CHORD/NOISE/FUNCTION/CHAOS) direto no mixer é um
    // drone/assobio brigando com a voz — o "som do PLL no canal 2"
    // reportado pelo autor (o `seedPatch` cabeava `PLL.out → MIXER.ch2` e
    // o passe genérico jogava o `PLL.freq` pra alguns kHz).
    auto isProcessedBus = [&](std::size_t n) {
        const std::string t = typ(n);
        return t == "FILTER" || t == "WASP" || t == "LPG"
            || t == "SPACE" || t == "PARAMETRIC";
    };
    // (10/11/2026) A textura é o papel do canal 3: entra com 3 ou mais
    // vozes no conjunto (antes: ch2/ch3 em metade das seeds). Com 4 vozes,
    // mais baixa — mais vozes, menos espaço para cada uma.
    if (hasT("MIXER") && id.ensemble >= 3) {
        bool layered = false;
        const float tex = id.ensemble >= 4 ? rng(-26.0f, -14.0f) : rng(-24.0f, -11.0f);
        for (int sc = 0; sc < 6 && !layered; ++sc)
            for (const Port& p : src[sc]) {
                if (layered) break;
                if (p.node == bodyNode || !isProcessedBus(p.node)) continue;
                if (copyOf(typ(p.node).c_str()) == p.node) continue;   // cópia: não
                if (reaches(p.node, sink)) continue;      // já chega à saída
                if (toChannel(p.node, g.node(p.node).outputDescriptor(p.port).name.c_str(),
                              3, tex, -0.45f * side))
                    layered = true;
            }
        if (layered) ++voices;
    }

    // ================ PALCO: o trajeto da seed (10/11/2026) ============
    // Com 2+ vozes no MIXER, a seed escolhe um trajeto (RODA, CÂNONE,
    // GESTO ou PÊNDULO) e o móbile do MIXER equilibra pelo peso do som.
    // Com 1 voz, MANUAL e centro (não há o que equilibrar).
    if (hasT("MIXER")) {
        const std::size_t mx = firstT("MIXER");
        int mode = 0;
        if (voices >= 2) {
            const float u = f01();
            mode = u < 0.30f ? 1 : u < 0.55f ? 2 : u < 0.85f ? 3 : 4;
            if (mode == 4 && !freeNode("PENDULUM")) mode = 1;
        }
        setP(mx, "stage", static_cast<float>(mode));
        setP(mx, "stage_rate", rng(0.15f, 0.65f));
        setP(mx, "stage_width", rng(0.4f, 0.9f));
        if (mode == 0) setP(mx, "pan1", 0.0f);
        if (mode == 3 && hasT("ARP") && spine[firstT("ARP")])
            connectByName("ARP", "eos", "MIXER", "phrase");   // gesto por frase
        if (mode == 4) {
            const std::size_t pn = firstT("PENDULUM");
            setP(pn, "damp", rng(0.0f, 0.2f));
            setP(pn, "speed", rng(0.1f, 0.35f));   // período ~6–20 s: o palco anda, não treme
            const bool a = connectByName("PENDULUM", "x1", "MIXER", "pan2");
            const bool b = connectByName("PENDULUM", "x2", "MIXER", chance(0.5f) ? "pan3" : "pan4");
            if (a || b) spine[pn] = 1;
            else setP(mx, "stage", 1.0f);
        }
    }

    // ================ DRIFT: o patch evolui sozinho ===============
    if (hasT("DRIFT") && id.motion > 0.1f) {
        std::size_t dn = firstT("DRIFT");
        setP(dn, "rate", 0.006f + id.motion * id.motion * 0.15f);
        setP(dn, "depth", 0.25f + id.motion * 0.6f);
        setP(dn, "momentum", rng(0.3f, 0.95f));
        setP(dn, "stride", rng(0.1f, 0.9f));
        setP(dn, "bias", rng(-0.3f, 0.3f));
        if (chance(0.5f)) connectByName("CLOCK", "euclid", "DRIFT", "advance");
        // pluga a/b/c/d em parâmetros estruturais aleatórios
        struct PT { const char* mod; const char* par; float depth; float off; };
        const PT tgts[] = {
            {"FILTER", "cutoff", 2200.0f, 700.0f},
            {"FILTER", "resonance", 0.28f, 0.35f},   // não deriva pra auto-osc
            {"SPACE", "mix", 0.4f, 0.4f},
            {"SPACE", "feedback", 0.4f, 0.45f},
            {"SHAPE", "fold", 0.45f, 0.35f},
            {"OSC", "pw", 0.4f, 0.5f},
            {"MEMORY", "position", 0.5f, 0.5f},
            {"CHORD", "detune", 0.35f, 0.3f},
            {"MATTER", "structure", 0.5f, 0.4f},
            {"QUANTIZER", "range", 0.7f, 1.6f},   // melodia não sobe demais
        };
        const int nDrift = 2 + static_cast<int>(std::lround(id.motion * 2.0f));
        const char* outs[4] = {"a", "b", "c", "d"};
        const std::vector<char> dfeeds = haveSink ? g.nodesFeeding(sink)
                                                  : std::vector<char>(N, 1);
        for (int i = 0; i < nDrift && i < 4; ++i) {
            const PT& tp = tgts[rnd() % (sizeof(tgts) / sizeof(tgts[0]))];
            if (!hasT(tp.mod)) continue;
            if (firstT(tp.mod) < dfeeds.size() && !dfeeds[firstT(tp.mod)])
                continue;   // DRIFT num módulo mudo = deriva sem função
            const int so = pOut(dn, outs[i]);
            if (so < 0) continue;
            try {
                g.connectToParameter(dn, static_cast<std::size_t>(so),
                                     firstT(tp.mod), tp.par,
                                     tp.depth * (0.3f + id.motion), tp.off, true);
            } catch (...) {}
        }
    }

    // ================ REGRAS da seed (11/11/2026, autor: "ok para as 3
    // perguntas"; `dossies/PROPOSTA_regras_da_seed.md`) ================
    // GARANTIA DE LIMITE: cinco papéis de ruptura, cada um com chance baixa
    // e independente; se nenhum sair, a seed força um entre os que cabem
    // (conceito do Rasgo Synth Studio: "a rede de segurança decide QUE algo
    // aconteça, nunca QUAL"). Correntes próprias (30…) — nada antes muda.
    {
        auto u = [&](int k) { return seedUnit(seedS, static_cast<std::uint64_t>(30 + k)); };
        auto freeIn = [&](std::size_t n, const char* nm) {
            const int pi = pIn(n, nm);
            if (pi < 0) return;
            for (std::size_t i = g.cableCount(); i-- > 0;)
                if (g.cable(i).target().node == n
                    && g.cable(i).target().port == static_cast<std::size_t>(pi)) {
                    g.disconnect(n, static_cast<std::size_t>(pi));
                    break;
                }
            inUsed[n][static_cast<std::size_t>(pi)] = 0;
        };
        // quem cabe neste patch
        const bool canCite = hasT("APOCRIFO") && hasT("MIXER") && hasT("MASTER");
        std::size_t seqSrc = N;
        if (hasT("QUANTIZER")) {
            const int qcv = pIn(firstT("QUANTIZER"), "cv");
            for (std::size_t i = 0; i < g.cableCount(); ++i)
                if (g.cable(i).target().node == firstT("QUANTIZER")
                    && static_cast<int>(g.cable(i).target().port) == qcv)
                    seqSrc = g.cable(i).source().node;
        }
        const bool canOrder = hasT("COHERENCE") && seqSrc < N && pIn(seqSrc, "reset") >= 0
            && !inUsed[seqSrc][static_cast<std::size_t>(pIn(seqSrc, "reset"))];
        bool harmonyWired = false;
        if (hasT("HARMONY"))
            for (std::size_t i = 0; i < g.cableCount(); ++i)
                if (g.cable(i).source().node == firstT("HARMONY")) harmonyWired = true;
        const bool canModulate = hasT("HARMONY") && hasT("QUANTIZER") && !harmonyWired;
        const bool canTrust = hasT("BLEFE") && cvGenNode < N && cvTrigNode < N && cvTrigIn;
        std::size_t addNode = N;
        if (hasT("ADDITIVE") && spine[firstT("ADDITIVE")]) addNode = firstT("ADDITIVE");
        const bool canTear = addNode < N;

        // 6º papel (11/11/2026, "pode desenvolver os seeds incluindo os novos
        // módulos"): RECORTE, o CUT-UP no barramento — alternativa à CITAÇÃO
        // (as duas não se somam no mesmo barramento)
        const bool canCut = hasT("CUTUP") && hasT("MIXER") && hasT("MASTER") && hasT("CLOCK");
        bool roles[6] = {canCite && u(0) < 0.15f, canOrder && u(1) < 0.15f,
                         canModulate && u(2) < 0.15f, canTrust && u(3) < 0.10f,
                         canTear && u(4) < 0.10f, canCut && u(24) < 0.10f};
        if (roles[0]) roles[5] = false;
        if (!roles[0] && !roles[1] && !roles[2] && !roles[3] && !roles[4] && !roles[5]) {
            const bool can[6] = {canCite, canOrder, canModulate, canTrust, canTear, canCut};
            int nCan = 0;
            for (const bool c : can) nCan += c ? 1 : 0;
            if (nCan > 0) {
                int k = static_cast<int>(u(5) * static_cast<float>(nCan)) % nCan;
                for (int r = 0; r < 6; ++r)
                    if (can[r] && k-- == 0) { roles[r] = true; break; }
            }
        }
        if (roles[5]) {   // RECORTE: o CUT-UP no barramento, no relógio da seed
            const std::size_t cu = firstT("CUTUP"), ms = firstT("MASTER");
            freeIn(ms, "in");
            setP(cu, "chance", 0.08f + 0.17f * u(25));
            setP(cu, "micro_n", 2.0f + std::floor(5.0f * u(26)));
            setP(cu, "mix", 0.85f);
            setP(cu, "seed", std::floor(999.0f * u(27)));
            if (connectIds(firstT("MIXER"), "out", cu, "in") && connectIds(cu, "out", ms, "in")) {
                connectIds(firstT("CLOCK"), "clock", cu, "clock");
                spine[cu] = 1;
            } else {
                connectIds(firstT("MIXER"), "out", ms, "in");   // nunca sem som
            }
        }
        if (roles[0]) {   // CITAÇÃO: o APÓCRIFO no barramento
            const std::size_t ap = firstT("APOCRIFO"), ms = firstT("MASTER");
            freeIn(ms, "in");
            setP(ap, "mode", static_cast<float>(static_cast<int>(u(6) * 3.0f) % 3));
            setP(ap, "min_age", 20.0f + 20.0f * u(7));
            setP(ap, "length", 0.4f + 1.2f * u(8));
            setP(ap, "chance", 0.15f + 0.25f * u(9));
            setP(ap, "depth", 0.7f);
            setP(ap, "seed", std::floor(999.0f * u(10)));
            if (connectIds(firstT("MIXER"), "out", ap, "in") && connectIds(ap, "out", ms, "in"))
                spine[ap] = 1;
            else
                connectIds(firstT("MIXER"), "out", ms, "in");   // nunca sem som
        }
        if (roles[1]) {   // RUPTURA DA ORDEM: a linha que se repete se refaz
            const std::size_t co = firstT("COHERENCE");
            setP(co, "window", 8.0f + 8.0f * u(11));
            setP(co, "threshold", 0.55f + 0.2f * u(12));
            setP(co, "patience", 4.0f + 6.0f * u(13));
            setP(co, "scar", 4.0f + 4.0f * u(14));
            if (connectIds(firstT("QUANTIZER"), "pitch", co, "pitch")
                && connectIds(firstT("QUANTIZER"), "gate", co, "gate")
                && connectIds(co, "collapse", seqSrc, "reset"))
                spine[co] = 1;
        }
        if (roles[2]) {   // MODULAÇÃO: o HARMONY sai do quase parado
            const std::size_t hm = firstT("HARMONY");
            static constexpr float kMoves[5] = {0.0f, 1.0f, 2.0f, 5.0f, 6.0f};
            const float mv = kMoves[static_cast<int>(u(15) * 5.0f) % 5];
            setP(hm, "movement", mv);
            setP(hm, "rate", 0.02f + 0.05f * u(16));
            setP(hm, "root_start", static_cast<float>(id.root));
            setP(hm, "scale_lo", static_cast<float>(id.scale));
            setP(hm, "scale_hi", static_cast<float>(id.scale));
            setP(hm, "nr_cycle", static_cast<float>(static_cast<int>(u(17) * 4.0f) % 4));
            setP(hm, "hold", 0.0f);
            connectIds(hm, "root", firstT("QUANTIZER"), "root_cv");
            connectIds(hm, "scale", firstT("QUANTIZER"), "scale_cv");
        }
        if (roles[3]) {   // CONFIANÇA: a contravoz responde enquanto confia
            const std::size_t bl = firstT("BLEFE");
            setP(bl, "truthfulness", 0.55f + 0.3f * u(18));
            setP(bl, "window", 0.05f + 0.1f * u(19));
            setP(bl, "memory", 0.1f + 0.2f * u(20));
            setP(bl, "threshold", 0.3f + 0.1f * u(21));
            setP(bl, "seed", std::floor(999.0f * u(22)));
            freeIn(cvTrigNode, cvTrigIn);
            if (connectIds(cvGenNode, "gate", bl, "in")
                && connectIds(bl, "response", cvTrigNode, cvTrigIn))
                spine[bl] = 1;
            else
                connectIds(cvGenNode, "gate", cvTrigNode, cvTrigIn);   // como era
        }
        if (roles[4])     // RASGO DA MATÉRIA: o timbre se esvazia devagar
            setP(addNode, "tension", 0.08f + 0.17f * u(23));
    }
    // GENE HEISENBERG (Studio, Fase 71): em ~25 % das seeds, um equilíbrio b
    // troca precisão de ritmo por precisão de afinação. b ≈ 0: grade rígida,
    // afinação vaga (DRIFT, glide, às vezes 19/31-EDO); b ≈ 1: afinação presa
    // (Justa), ritmo fraturado (DRIFT e SWING do CLOCK).
    if (const float hb = seedHeisenberg(seed); hb >= 0.0f) {
        if (std::string(vc.mod) == "OSC") setP(voiceNode, "drift", 0.6f * (1.0f - hb));
        setT("QUANTIZER", "glide", 0.15f * (1.0f - hb));
        if (hb < 0.3f && seedUnit(seedS, 19) < 0.5f)
            setT("QUANTIZER", "tuning", seedUnit(seedS, 19) < 0.25f ? 4.0f : 5.0f);
        else if (hb > 0.7f)
            setT("QUANTIZER", "tuning", 1.0f);
        else
            setT("QUANTIZER", "tuning", 0.0f);
        setT("CLOCK", "drift", 0.5f * hb);
        setT("CLOCK", "swing", 0.35f * hb);
    }

    // ================ PAPÉIS DOS MÓDULOS NOVOS (11/11/2026) ===========
    // Pedido do autor: "pode desenvolver os seeds incluindo os novos módulos".
    // No máximo DOIS papéis por seed (nada de densidade só por densidade),
    // sorteados numa ordem semeada; cada um só onde cabe; correntes próprias
    // (60…). TAP, FRONTEIRA e KEY ficam de fora: escutam quem toca ao vivo, e
    // a seed não liga o microfone.
    {
        auto v = [&](int k) { return seedUnit(seedS, static_cast<std::uint64_t>(60 + k)); };
        // TAMANHO da seed (21/11/2026, proposta dos papéis): camerístico (até
        // 1 papel), médio (2) ou orquestral (3, e a forma: FORM e TEMPO)
        const float sizeU = seedUnit(seedS, 95);
        const int sizeClass = sizeU < 0.3f ? 0 : (sizeU < 0.8f ? 1 : 2);
        const int maxRoles = sizeClass + 1;
        auto freeIn2 = [&](std::size_t n, const char* nm) {
            const int pi = pIn(n, nm);
            if (pi < 0) return;
            for (std::size_t i = g.cableCount(); i-- > 0;)
                if (g.cable(i).target().node == n
                    && g.cable(i).target().port == static_cast<std::size_t>(pi)) {
                    g.disconnect(n, static_cast<std::size_t>(pi));
                    break;
                }
            inUsed[n][static_cast<std::size_t>(pi)] = 0;
        };
        // a fonte que hoje entra numa porta (nó, porta de saída), ou N
        auto sourceOf = [&](std::size_t n, const char* nm, std::size_t& sp) -> std::size_t {
            const int pi = pIn(n, nm);
            if (pi < 0) return N;
            for (std::size_t i = 0; i < g.cableCount(); ++i)
                if (g.cable(i).target().node == n
                    && g.cable(i).target().port == static_cast<std::size_t>(pi)) {
                    sp = g.cable(i).source().port;
                    return g.cable(i).source().node;
                }
            return N;
        };
        const bool hasContra = cvGenNode < N;
        const bool oscVoice = std::string(vc.mod) == "OSC" && voiceHz > 0.0f;
        const std::size_t fltNode = ladderNode < N ? ladderNode
            : (hasT("FILTER") && spine[firstT("FILTER")] ? firstT("FILTER") : N);
        auto freeFor = [&](const char* t) { return hasT(t) && !spine[firstT(t)]; };
        // 0 INTÉRPRETE · 1 RELAÇÃO · 2 POLÍMETRO · 3 ÍMÃS · 4 EPICICLO · 5 CORPO
        const bool can[6] = {
            oscVoice && freeFor("INTERPRET") && hasT("QUANTIZER"),
            hasContra && freeFor("RELATE") && hasT("MIXER"),
            hasContra && freeFor("POLYGON"),
            hasContra && freeFor("MAGNET"),
            fltNode < N && freeFor("EPICYCLE") && pIn(fltNode, "cutoff_mod") >= 0
                && !inUsed[fltNode][static_cast<std::size_t>(pIn(fltNode, "cutoff_mod"))],
            hasContra && freeFor("VIA") && hasT("MIXER")};
        const float chance[6] = {0.25f, 0.15f, 0.15f, 0.10f, 0.15f, 0.10f};
        // ordem semeada (Fisher–Yates pela corrente 60)
        int order[6] = {0, 1, 2, 3, 4, 5};
        for (int i = 5; i > 0; --i) {
            const int j = static_cast<int>(v(i) * static_cast<float>(i + 1)) % (i + 1);
            std::swap(order[i], order[j]);
        }
        bool clockTaken = false, ch2Taken = false;
        int picked = 0;
        for (const int r : order) {
            if (picked >= maxRoles || !can[r] || v(10 + r) >= chance[r]) continue;
            if ((r == 2 || r == 3) && clockTaken) continue;   // um relógio só
            if ((r == 1 || r == 5) && ch2Taken) continue;     // um caminho do ch2
            bool done = false;
            if (r == 0) {   // INTÉRPRETE: a linha da voz passa a ser tocada
                const std::size_t in = firstT("INTERPRET"), q = firstT("QUANTIZER");
                setP(in, "expression", 0.5f + 0.3f * v(20));
                setP(in, "glide", 0.02f + 0.06f * v(21));
                setP(in, "vibrato", 0.2f + 0.3f * v(22));
                setP(in, "drift", 0.3f);
                if (connectIds(q, "pitch", in, "pitch") && connectIds(firstT("CLOCK"), "euclid", in, "gate")) {
                    // todo OSC que tocava a altura crua do QUANTIZER passa a tocar a interpretada
                    for (std::size_t n = 0; n < N; ++n) {
                        if (typ(n) != "OSC") continue;
                        std::size_t sp = 0;
                        if (sourceOf(n, "pitch", sp) == q) {
                            freeIn2(n, "pitch");
                            connectIds(in, "pitch", n, "pitch");
                        }
                    }
                    spine[in] = 1;
                    done = true;
                }
            } else if (r == 1 || r == 5) {   // RELAÇÃO / CORPO: o caminho do ch2
                const std::size_t mx = firstT("MIXER");
                std::size_t sp2 = 0, sp1 = 0;
                const std::size_t s2 = sourceOf(mx, "ch2", sp2), s1 = sourceOf(mx, "ch1", sp1);
                if (s2 < N && (r == 5 || s1 < N)) {
                    if (r == 1) {
                        const std::size_t re = firstT("RELATE");
                        static constexpr float kVerbs[3] = {0.0f, 1.0f, 2.0f};   // SOMBRA, HOQUETO, CONTÁGIO
                        setP(re, "verb", kVerbs[static_cast<int>(v(23) * 3.0f) % 3]);
                        setP(re, "intensity", 0.5f + 0.3f * v(24));
                        setP(re, "time", 0.1f + 0.3f * v(25));
                        freeIn2(mx, "ch1"); freeIn2(mx, "ch2");
                        const int ia = pIn(re, "a"), ib = pIn(re, "b");
                        const bool ok = connect({s1, sp1}, {re, static_cast<std::size_t>(ia)})
                                     && connect({s2, sp2}, {re, static_cast<std::size_t>(ib)})
                                     && connectIds(re, "out_a", mx, "ch1")
                                     && connectIds(re, "out_b", mx, "ch2");
                        if (ok) { spine[re] = 1; done = true; }
                        else {   // como era
                            connect({s1, sp1}, {mx, static_cast<std::size_t>(pIn(mx, "ch1"))});
                            connect({s2, sp2}, {mx, static_cast<std::size_t>(pIn(mx, "ch2"))});
                        }
                    } else {
                        const std::size_t vi = firstT("VIA");
                        for (const char* gp : {"diode", "capacitor", "pulse", "transistor", "reflux"})
                            setP(vi, gp, 0.0f);
                        setP(vi, "res", 1.0f);
                        setP(vi, "speaker", 1.0f);
                        setP(vi, "body", 60.0f + 160.0f * v(26));
                        setP(vi, "level", 0.9f);
                        freeIn2(mx, "ch2");
                        const int ii = pIn(vi, "in");
                        if (connect({s2, sp2}, {vi, static_cast<std::size_t>(ii)}) && connectIds(vi, "out", mx, "ch2")) {
                            spine[vi] = 1; done = true;
                        } else {
                            connect({s2, sp2}, {mx, static_cast<std::size_t>(pIn(mx, "ch2"))});
                        }
                    }
                    if (done) ch2Taken = true;
                }
            } else if (r == 2 || r == 3) {   // POLÍMETRO / ÍMÃS: o relógio da contravoz
                const std::size_t gn = cvGenNode;
                freeIn2(gn, "clock");
                if (r == 2) {
                    const std::size_t po = firstT("POLYGON");
                    static constexpr float kN[3] = {3.0f, 5.0f, 7.0f};
                    setP(po, "n1", kN[static_cast<int>(v(27) * 3.0f) % 3]);
                    for (const char* z : {"n2", "n3", "n4"}) setP(po, z, 0.0f);
                    setP(po, "steps", 8.0f);
                    done = connectIds(firstT("CLOCK"), "clock", po, "clock") && connectIds(po, "g1", gn, "clock");
                    if (done) spine[po] = 1;
                } else {
                    const std::size_t mg = firstT("MAGNET");
                    const float clockHz = id.bpm / 60.0f * static_cast<float>(id.mult);
                    setP(mg, "temp", 2.0f + 0.6f * v(28));
                    setP(mg, "coupling", 1.0f);
                    setP(mg, "sweep", 0.4f);
                    setP(mg, "rate", std::clamp(clockHz * 0.5f, 0.5f, 6.0f));
                    setP(mg, "gate_len", 0.4f);
                    done = connectIds(mg, "gate", gn, "clock");
                    if (done) spine[mg] = 1;
                }
                if (!done && hasT("LOGIC") && spine[firstT("LOGIC")])
                    connectIds(firstT("LOGIC"), "div", gn, "clock");   // como era
                if (done) clockTaken = true;
            } else if (r == 4) {   // EPICICLO: um gesto lento no corte do filtro da voz
                const std::size_t ep = firstT("EPICYCLE");
                setP(ep, "rate", 0.03f + 0.12f * v(29));
                setP(ep, "circles", 2.0f + std::floor(3.0f * v(30)));
                setP(ep, "mode", std::floor(4.0f * v(31)));
                setP(ep, "detune", 0.3f + 0.7f * v(32));
                if (connectIds(ep, "x", fltNode, "cutoff_mod")) {
                    g.cable(g.cableCount() - 1).setGain(0.5f);
                    spine[ep] = 1; done = true;
                }
            }
            if (done) ++picked;
        }

        // ===== PAPÉIS DA LEVA DE 20–21/11 (21/11/2026) =====================
        // `PROPOSTA_papeis_seed_modulos_novos.md`, "ok para suas
        // recomendações". Os módulos novos ganham um papel cada, no mesmo
        // molde dos de cima, depois deles e até o teto do TAMANHO da seed
        // (camerístico 1 · médio 2 · orquestral 3). Corrente própria (120…).
        // Cada papel só onde cabe; se um cabo falha, volta como era.
        {
            auto w = [&](int k) { return seedUnit(seedS, static_cast<std::uint64_t>(120 + k)); };
            const std::size_t mx = hasT("MIXER") ? firstT("MIXER") : N;
            const std::size_t ms = hasT("MASTER") ? firstT("MASTER") : N;
            std::size_t seqSp = 0;   // a linha que entra no QUANTIZER
            const std::size_t seqSrc = hasT("QUANTIZER") ? sourceOf(firstT("QUANTIZER"), "cv", seqSp) : N;
            auto chanFree = [&](const char* ch) {
                std::size_t sp = 0;
                return mx < N && pIn(mx, ch) >= 0 && sourceOf(mx, ch, sp) == N;
            };
            const char* freeChan = chanFree("ch3") ? "ch3" : (chanFree("ch4") ? "ch4" : nullptr);
            std::size_t msp = 0;
            const bool busDirect = ms < N && mx < N && sourceOf(ms, "in", msp) == mx;
            // o canal do MIXER que o DRUM toca (para o corpo e os gatilhos)
            const char* drumCh = nullptr;
            if (mx < N && hasT("DRUM"))
                for (const char* ch : {"ch1", "ch2", "ch3", "ch4"}) {
                    std::size_t sp = 0;
                    if (sourceOf(mx, ch, sp) == firstT("DRUM")) { drumCh = ch; break; }
                }
            std::size_t gsp = 0;
            const std::size_t drumGateSrc = hasT("DRUM") ? sourceOf(firstT("DRUM"), "gate", gsp) : N;
            const int cutIn = fltNode < N ? pIn(fltNode, "cutoff_mod") : -1;
            const bool cutFree = cutIn >= 0 && !inUsed[fltNode][static_cast<std::size_t>(cutIn)];
            std::size_t cutSp = 0;
            const std::size_t cutSrc = cutIn >= 0 ? sourceOf(fltNode, "cutoff_mod", cutSp) : N;
            bool busTaken = !busDirect, drumGateTaken = false, cutTaken = !cutFree;
            bool chanTaken = freeChan == nullptr;   // o canal livre do MIXER (GENDYN ou ELASTIC)
            // 0 VOZ ESTOCÁSTICA · 1 CORAÇÃO · 2 CORPO ELÁSTICO · 3 LENTE · 4 FITA
            // 5 GÁS · 6 RAIO · 7 FRANJAS · 8 ECOLOGIA · 9 CARDUME · 10 ECLIPSE
            // 11 ESTAÇÃO · 12 VOLTA · 13 DUAS MÃOS
            const bool can2[14] = {
                freeChan != nullptr && freeFor("GENDYN") && voiceHz > 0.0f,
                cutFree && freeFor("RUNGLER"),
                (drumCh != nullptr || (freeChan != nullptr && hasT("CLOCK") && voiceHz > 0.0f))
                    && freeFor("ELASTIC"),
                busDirect && freeFor("LENS"),
                busDirect && freeFor("TAPE"),
                drumGateSrc < N && freeFor("PRESSURE"),
                cutFree && freeFor("REFRACT"),
                drumGateSrc < N && freeFor("INTERFERENCE"),
                cutFree && freeFor("PREDATOR"),
                hasContra && freeFor("SWARM"),
                hasT("TRIGSEQ") && spine[firstT("TRIGSEQ")] && hasT("CLOCK") && freeFor("ECLIPSE"),
                hasT("CLOCK") && hasT("QUANTIZER") && freeFor("SEASON"),
                seqSrc < N && typ(seqSrc) == "TURING" && freeFor("VOLTA"),
                cutSrc < N && hasT("DRIFT") && freeFor("SUM")};
            const float chance2[14] = {0.12f, 0.12f, 0.10f, 0.08f, 0.12f, 0.10f, 0.08f,
                                       0.08f, 0.08f, 0.08f, 0.06f, 0.06f, 0.10f, 0.10f};
            int order2[14];
            for (int i = 0; i < 14; ++i) order2[i] = i;
            for (int i = 13; i > 0; --i) {
                const int j = static_cast<int>(w(i) * static_cast<float>(i + 1)) % (i + 1);
                std::swap(order2[i], order2[j]);
            }
            for (const int r : order2) {
                if (picked >= maxRoles || !can2[r] || w(20 + r) >= chance2[r]) continue;
                bool done = false;
                switch (r) {
                case 0: {   // VOZ ESTOCÁSTICA: GENDYN como a textura
                    if (chanTaken) break;
                    const std::size_t gd = firstT("GENDYN");
                    setP(gd, "freq", std::clamp(voiceHz * 0.5f, 30.0f, 400.0f));
                    setP(gd, "band", 0.1f + 0.2f * w(40));
                    if (connectIds(gd, "out", mx, freeChan)) {
                        const std::string gk = std::string("gain") + freeChan[2];
                        setP(mx, gk.c_str(), -16.0f + 6.0f * w(41));
                        spine[gd] = 1; done = true; chanTaken = true;
                    }
                    break; }
                case 1: case 6: case 8: {   // CORAÇÃO / RAIO / ECOLOGIA no corte do filtro
                    if (cutTaken) break;
                    const char* t = r == 1 ? "RUNGLER" : (r == 6 ? "REFRACT" : "PREDATOR");
                    const char* o = r == 1 ? "rung" : (r == 6 ? "a1" : "prey");
                    const std::size_t n = firstT(t);
                    if (connectIds(n, o, fltNode, "cutoff_mod")) {
                        g.cable(g.cableCount() - 1).setGain(r == 1 ? 0.35f : 0.45f);
                        spine[n] = 1; done = true; cutTaken = true;
                    }
                    break; }
                case 2: {   // CORPO ELÁSTICO: o golpe do DRUM vira um corpo
                    const std::size_t el = firstT("ELASTIC");
                    if (drumCh == nullptr) {
                        // sem DRUM (23/11/2026): a corda de massas vira uma voz
                        // pinçada pelo euclidiano do CLOCK, no canal livre
                        if (chanTaken) break;
                        setP(el, "tune", std::clamp(voiceHz * (w(52) < 0.5f ? 1.0f : 2.0f), 30.0f, 1500.0f));
                        setP(el, "damping", 0.2f + 0.4f * w(53));
                        setP(el, "mix", 1.0f);
                        if (connectIds(firstT("CLOCK"), w(54) < 0.5f ? "euclid" : "accent", el, "pluck")
                            && connectIds(el, "l", mx, freeChan)) {
                            const std::string gk = std::string("gain") + freeChan[2];
                            setP(mx, gk.c_str(), -14.0f + 6.0f * w(55));
                            spine[el] = 1; done = true; chanTaken = true;
                        }
                        break;
                    }
                    const std::size_t dr = firstT("DRUM");
                    setP(el, "mix", 0.6f + 0.3f * w(42));
                    freeIn2(mx, drumCh);
                    if (connectIds(dr, "out", el, "in") && connectIds(el, "l", mx, drumCh)) {
                        spine[el] = 1; done = true;
                    } else {
                        connectIds(dr, "out", mx, drumCh);   // como era
                    }
                    break; }
                case 3: case 4: {   // LENTE / FITA no barramento
                    if (busTaken) break;
                    const char* t = r == 3 ? "LENS" : "TAPE";
                    const std::size_t n = firstT(t);
                    if (r == 4) { setP(n, "wear", 0.05f + 0.1f * w(43)); setP(n, "drive", 0.3f + 0.3f * w(44)); }
                    else { setP(n, "depth", 0.2f + 0.3f * w(45)); }
                    freeIn2(ms, "in");
                    if (connectIds(mx, "out", n, "in") && connectIds(n, r == 3 ? "l" : "out", ms, "in")) {
                        spine[n] = 1; done = true; busTaken = true;
                    } else {
                        connectIds(mx, "out", ms, "in");   // nunca sem som
                    }
                    break; }
                case 5: case 7: {   // GÁS / FRANJAS: os golpes do DRUM
                    if (drumGateTaken) break;
                    const char* t = r == 5 ? "PRESSURE" : "INTERFERENCE";
                    const std::size_t n = firstT(t), dr = firstT("DRUM");
                    freeIn2(dr, "gate");
                    if (connectIds(n, r == 5 ? "hit" : "fringe", dr, "gate")) {
                        spine[n] = 1; done = true; drumGateTaken = true;
                    } else {
                        connect({drumGateSrc, gsp}, {dr, static_cast<std::size_t>(pIn(dr, "gate"))});
                    }
                    break; }
                case 9: {   // CARDUME: o relógio da contravoz vem do cardume
                    if (clockTaken) break;
                    const std::size_t sw = firstT("SWARM");
                    setP(sw, "cohesion", 0.3f + 0.6f * w(46));
                    freeIn2(cvGenNode, "clock");
                    if (connectIds(sw, "g1", cvGenNode, "clock")) {
                        spine[sw] = 1; done = true; clockTaken = true;
                    } else if (hasT("LOGIC") && spine[firstT("LOGIC")]) {
                        connectIds(firstT("LOGIC"), "div", cvGenNode, "clock");   // como era
                    }
                    break; }
                case 10: {  // ECLIPSE: o evento raro abre o fill da percussão
                    const std::size_t ec = firstT("ECLIPSE"), ts = firstT("TRIGSEQ");
                    if (connectIds(firstT("CLOCK"), "clock", ec, "clock")
                        && connectIds(ec, "align", ts, "fill")) { spine[ec] = 1; done = true; }
                    break; }
                case 11: {  // ESTAÇÃO: o modo da estação no QUANTIZER, o andamento no CLOCK
                    const std::size_t se = firstT("SEASON");
                    const bool a = connectIds(se, "scale", firstT("QUANTIZER"), "scale_cv");
                    const bool b = connectIds(se, "tempo", firstT("CLOCK"), "rate");
                    if (b) g.cable(g.cableCount() - 1).setGain(0.25f);
                    if (a || b) { spine[se] = 1; done = true; }
                    break; }
                case 12: {  // VOLTA no lugar do TURING na linha
                    const std::size_t vo = firstT("VOLTA"), q = firstT("QUANTIZER");
                    std::size_t csp = 0;
                    const std::size_t clkSrc = sourceOf(seqSrc, "clock", csp);
                    setP(vo, "mutate", 0.15f + 0.3f * w(48));
                    setP(vo, "length", 6.0f + std::floor(8.0f * w(49)));
                    setP(vo, "seed", std::floor(1.0f + 999.0f * w(50)));
                    std::size_t qsp = 0;
                    const std::size_t qSrc = sourceOf(q, "cv", qsp);
                    freeIn2(q, "cv");
                    bool ok = connectIds(vo, "cv", q, "cv");
                    if (ok && clkSrc < N) ok = connect({clkSrc, csp}, {vo, static_cast<std::size_t>(pIn(vo, "clock"))});
                    if (ok) { spine[vo] = 1; done = true; }
                    else { freeIn2(q, "cv"); if (qSrc < N) connect({qSrc, qsp}, {q, static_cast<std::size_t>(pIn(q, "cv"))}); }
                    break; }
                case 13: {  // DUAS MÃOS: o que movia o corte + a DRIFT, somados
                    const std::size_t su = firstT("SUM"), dr = firstT("DRIFT");
                    setP(su, "amt2", 0.3f + 0.3f * w(51));
                    freeIn2(fltNode, "cutoff_mod");
                    const bool ok = connect({cutSrc, cutSp}, {su, static_cast<std::size_t>(pIn(su, "in1"))})
                                 && connectIds(dr, "a", su, "in2")
                                 && connectIds(su, "sum", fltNode, "cutoff_mod");
                    if (ok) { spine[su] = 1; done = true; }
                    else connect({cutSrc, cutSp}, {fltNode, static_cast<std::size_t>(cutIn)});   // como era
                    break; }
                default: break;
                }
                if (done) ++picked;
            }

            // ORQUESTRAL: a forma da peça — as vozes passam pelo FORM, o
            // CLOCK pelo TEMPO (a decisão maior da proposta de forma)
            // ORQUESTRAL: cópias de vozes (23/11/2026, proposta §3.1 — "ok
            // para suas recomendações"). Os canais vazios do MIXER recebem
            // uma corda (STRING) ou um corpo (MATTER) ainda sem cabos no rack,
            // pinçado pelo CLOCK e seguindo a altura do QUANTIZER — a mesma
            // harmonia —, cada cópia num registro: a primeira uma oitava
            // abaixo (o baixo), as outras uma oitava acima.
            if (sizeClass == 2 && mx < N && hasT("CLOCK") && hasT("QUANTIZER")
                && spine[firstT("QUANTIZER")] && voiceHz > 0.0f) {
                auto untouched = [&](std::size_t n) {
                    if (spine[n]) return false;
                    for (std::size_t c = 0; c < g.cableCount(); ++c)
                        if (g.cable(c).source().node == n || g.cable(c).target().node == n) return false;
                    return true;
                };
                const std::size_t ck = firstT("CLOCK"), q = firstT("QUANTIZER");
                static const char* kVc[4] = {"ch1", "ch2", "ch3", "ch4"};
                static const char* kGate[3] = {"accent", "euclid", "clock"};
                int copies = 0;
                for (int k = 0; k < 4; ++k) {
                    if (!chanFree(kVc[k])) continue;
                    // a cópia: STRING ou MATTER livre, a ordem sorteada
                    const bool strFirst = w(70 + k) < 0.5f;
                    std::size_t v = N;
                    for (const char* ty : {strFirst ? "STRING" : "MATTER", strFirst ? "MATTER" : "STRING"}) {
                        for (std::size_t n = 0; n < N && v == N; ++n)
                            if (typ(n) == ty && untouched(n)) v = n;
                        if (v < N) break;
                    }
                    if (v == N) break;
                    const bool isStr = typ(v) == "STRING";
                    const float reg = copies == 0 ? 0.5f : 2.0f;
                    setP(v, "freq", std::clamp(voiceHz * reg, 30.0f, 1200.0f));
                    // (6/12/2026) a corda 0,2–0,55 (era 0,3–0,7); o MATTER como era
                    setP(v, "damping", isStr ? 0.2f + 0.35f * w(75 + k) : 0.3f + 0.4f * w(75 + k));
                    if (!isStr) setP(v, "structure", 0.5f * w(80 + k));
                    const char* gate = kGate[static_cast<int>(w(85 + k) * 3.0f) % 3];
                    if (connectIds(ck, gate, v, isStr ? "pluck" : "strike")
                        && connectIds(q, "pitch", v, "freq_mod")
                        && connectIds(v, "out", mx, kVc[k])) {
                        const std::string gk = std::string("gain") + kVc[k][2];
                        setP(mx, gk.c_str(), (copies == 0 ? -12.0f : -16.0f) + 4.0f * w(90 + k));
                        spine[v] = 1; ++copies;
                    } else {
                        // como era: nenhuma ponta solta
                        freeIn2(v, isStr ? "pluck" : "strike");
                        freeIn2(v, "freq_mod");
                        break;
                    }
                }
            }

            if (sizeClass == 2 && mx < N && hasT("FORM") && hasT("TEMPO") && hasT("CLOCK")) {
                const std::size_t fo = firstT("FORM"), te = firstT("TEMPO"), ck = firstT("CLOCK");
                setP(fo, "grammar", std::floor(5.0f * w(60)));
                setP(fo, "length", 3.0f + 4.0f * w(61));
                setP(fo, "depth", 6.0f + 3.0f * w(62));
                setP(fo, "gesture", 0.3f + 0.5f * w(63));
                setP(fo, "seed", std::floor(1.0f + 999.0f * w(64)));
                setP(te, "mode", w(65) < 0.5f ? 1.0f : 2.0f);
                setP(te, "accel", 0.05f + 0.1f * w(66));
                int layers = 0;
                static const char* kCh[4] = {"ch1", "ch2", "ch3", "ch4"};
                static const char* kIn[4] = {"in1", "in2", "in3", "in4"};
                static const char* kOut[4] = {"out1", "out2", "out3", "out4"};
                for (int k = 0; k < 4; ++k) {
                    std::size_t sp = 0;
                    const std::size_t s = sourceOf(mx, kCh[k], sp);
                    if (s >= N) continue;
                    freeIn2(mx, kCh[k]);
                    // (6/12/2026) as cópias de voz seguem o arco pela metade:
                    // com SEG 1 elas abriam até −11 dB abaixo, somados aos
                    // −12/−16 dB do canal, e mal se ouviam nos 30 s iniciais
                    if (typ(s) == "STRING" || typ(s) == "MATTER")
                        setP(fo, (std::string("follow") + kCh[k][2]).c_str(), 0.5f);
                    if (connect({s, sp}, {fo, static_cast<std::size_t>(pIn(fo, kIn[k]))})
                        && connectIds(fo, kOut[k], mx, kCh[k])) ++layers;
                    else connect({s, sp}, {mx, static_cast<std::size_t>(pIn(mx, kCh[k]))});   // como era
                }
                if (layers > 0) {
                    spine[fo] = 1;
                    if (connectIds(te, "rate", ck, "rate")) {
                        connectIds(fo, "tension", te, "tension");
                        connectIds(fo, "section", te, "section");
                        connectIds(fo, "end", te, "coda");
                        spine[te] = 1;
                    }
                }
            }
        }
    }

    // ================ a corda no mix (6/12/2026, autor "faça o 1 com um
    // pouco do 2") ===================================================
    // A STRING pinçada tem fator de crista de ~26 dB (pico −11, RMS −37 a
    // ganho 1): no mesmo ganho de canal das outras vozes, ela some. O canal
    // que recebe uma corda — direto ou pelo FORM — ganha +8 dB, até 0 dB.
    // A voz principal fica de fora: o SeedBalance já acerta o ch1.
    if (hasT("MIXER")) {
        const std::size_t mxS = firstT("MIXER");
        auto srcInto = [&](std::size_t n, int port) -> std::size_t {
            for (std::size_t i = 0; i < g.cableCount(); ++i)
                if (g.cable(i).target().node == n && static_cast<int>(g.cable(i).target().port) == port)
                    return g.cable(i).source().node;
            return N;
        };
        static const char* kChS[4] = {"ch1", "ch2", "ch3", "ch4"};
        for (int k = 0; k < 4; ++k) {
            const int pi = pIn(mxS, kChS[k]);
            if (pi < 0) continue;
            std::size_t s = srcInto(mxS, pi);
            if (s < N && typ(s) == "FORM") {
                const std::string fin = std::string("in") + kChS[k][2];
                const int fp = pIn(s, fin.c_str());
                s = fp < 0 ? N : srcInto(s, fp);
            }
            if (s >= N || typ(s) != "STRING") continue;
            // (6/12/2026, "faça a sua sugestão") o timbre de cada nota: o CV2
            // do TURING (muda a cada passo) no DMP da corda, ±0,12 de
            // abafamento — a corda lê o DMP na pinçada. Só com o TURING já
            // no relógio, e em ~60 % das seeds: é escolha do patch.
            if (hasT("TURING") && seedUnit(seedS, 400u + static_cast<std::uint64_t>(k)) < 0.6f) {
                const std::size_t tu = firstT("TURING");
                const int tclk = pIn(tu, "clock");
                const int dm = pIn(s, "damp_mod");
                if (tclk >= 0 && dm >= 0 && srcInto(tu, tclk) < N && srcInto(s, dm) >= N
                    && connectIds(tu, "cv2", s, "damp_mod"))
                    g.cable(g.cableCount() - 1).setGain(0.12f);
            }
            if (s == voiceNode) continue;
            const std::string gk = std::string("gain") + kChS[k][2];
            const float gv = g.node(mxS).parameterValue(gk);
            setP(mxS, gk.c_str(), std::min(0.0f, gv + 8.0f));
        }
    }

    // ================ poda: nenhum cabo sem função sonora =========
    // O passeio e a DRIFT já são restritos ao subgrafo audível; isto
    // varre os cabos de MONTAGEM que ficaram órfãos — ex.: quando a voz
    // é ruído e nenhum oscilador consome a altura, `CLOCK→QUANTIZER` e
    // `TURING→QUANTIZER` não têm pra onde ir. Remover um cabo pode secar
    // outro (era o único elo audível de um ramo), então repete até
    // estabilizar (limitado pelo nº de cabos).
    if (haveSink) {
        for (std::size_t guard = 0; guard <= g.cableCount() + 1; ++guard) {
            const std::vector<char> pf = g.nodesFeeding(sink);
            bool cut = false;
            for (std::size_t i = g.cableCount(); i-- > 0;) {
                const auto& cb = g.cable(i);
                if (cb.target().node < pf.size() && !pf[cb.target().node]) {
                    g.disconnect(cb.target().node, cb.target().port);
                    cut = true;
                    break;
                }
            }
            if (!cut) break;
        }
        // modulação num módulo que já não chega à saída (os cabos dele
        // foram podados) também não tem função sonora
        const std::vector<char> pf = g.nodesFeeding(sink);
        for (std::size_t i = g.parameterLinkCount(); i-- > 0;) {
            if (i >= g.parameterLinkCount()) continue;   // a remoção anterior levou mais de um
            const ParameterLink l = g.parameterLink(i);
            if (l.targetNode < pf.size() && !pf[l.targetNode])
                g.disconnectParameterLinks(l.targetNode, l.parameterId);
        }
    }

    // ================ parâmetros: todo módulo cabeado, faixa ampla =
    std::vector<char> touched(N, 0);
    for (std::size_t i = 0; i < g.cableCount(); ++i) {
        touched[g.cable(i).source().node] = 1;
        touched[g.cable(i).target().node] = 1;
    }
    for (std::size_t n = 0; n < N; ++n) {
        if (!touched[n] || spine[n]) continue;   // espinha fica intocada
        Signal& node = g.node(n);
        for (const auto& pr : node.parameters()) {
            const auto& dsc = pr.descriptor;
            const std::string nm = dsc.id;
            // pula estruturais / o que emudece fácil
            if (nm == "bpm" || nm == "mult" || nm == "length" || nm == "scale"
                || nm == "root" || nm == "mode" || nm == "sub_2"
                || nm == "sync_enable" || nm == "dc_block" || nm == "limit"
                || nm == "voices" || nm == "freeze" || nm == "mono"
                || nm == "gain" || nm == "output" || nm == "out_gain"
                || nm == "fm_amount" || nm == "listen"
                // MIDI clock do SIGNAL-IN (20/11/2026): escolha de quem liga a DAW
                || nm == "clk_div"
                // SAT do VCA4 (21/11/2026): fora do sorteio, como o lote do oscilador
                || (nm == "saturation" && node.type() == "VCA4")
                // máquina de escalas do QUANTIZER (21/11/2026): escolha de quem toca
                || nm == "scale_b" || nm == "morph" || nm == "bank"
                // depois da v0.1.7 — fora do sorteio (seeds antigas iguais)
                || nm == "pit_keep" || nm == "pit_oct"
                // lote do oscilador (11/11/2026): fora do sorteio genérico
                || nm == "pd" || nm == "unison" || nm == "sub_div"
                // lote da harmonia (11/11/2026): escolhas de estrutura
                || nm == "tuning" || nm.rfind("sieve_", 0) == 0 || nm == "nr_cycle"
                // FIBRA do ADDITIVE: a tensão rasga para sempre — escolha
                // de quem toca (o "tension" do SPRING continua no sorteio)
                || (nm == "tension" && node.type() == "ADDITIVE")
                // GAIN do DYNAMICS: nível, como os outros ganhos
                || nm == "makeup")
                continue;
            if (f01() > 0.55f) continue;
            const float lo = dsc.minimum, hi = dsc.maximum;
            float v;
            // toggles: 0/1
            if (lo == 0.0f && hi == 1.0f && (nm.find("enable") != std::string::npos
                || nm == "hold" || nm == "accent_mode")) v = chance(0.5f) ? 1.0f : 0.0f;
            // parâmetros que geram agudo/aspereza forte: faixa contida
            // (sorteio de faixa CHEIA levava a auto-oscilação / folding
            // travado / EQ +24 dB — o viés de agudo reportado). Ainda
            // varre bastante, só não vai pro extremo perigoso.
            else if (nm == "resonance") v = rng(lo, lo + 0.72f * (hi - lo));
            else if (nm == "grit" || nm == "fold")
                v = rng(lo, lo + 0.6f * (hi - lo));
            else if (nm == "drive") v = rng(lo, lo + 0.65f * (hi - lo));
            else if (nm.rfind("gain", 0) == 0 && hi >= 12.0f)
                v = rng(std::max(lo, -9.0f), std::min(hi, 6.0f));
            else if (nm == "cutoff")
                v = rng(std::max(lo, 90.0f), std::min(hi, 8000.0f));
            // frequência de um oscilador NÃO-espinha cabeado como camada:
            // faixa musical, não sorteio até 8–12 kHz (era o "assobio de
            // oscilador"). `freq2..4` do PARAMETRIC são bandas de EQ,
            // outra coisa — só `freq` puro e `rate` de faixa larga.
            else if (nm == "freq")
                v = rng(std::max(lo, 40.0f), std::min(hi, 1200.0f));
            else if (nm == "rate" && hi > 200.0f)
                v = rng(lo, std::min(hi, 220.0f));
            else v = rng(lo, hi);
            setP(n, nm.c_str(), v);
        }
    }

    // A VIDA roda DEPOIS do sorteio de parâmetros: as portas que dependem
    // de um knob (FM AMOUNT, RING, LEVEL2…) são julgadas com o valor final.
    // ================ VIDA: todo módulo do patch soa (4/12/2026) =======
    // A auditoria de 83 seeds: 32 % dos módulos postos não mudavam o som —
    // chegavam à saída pelo grafo, mas eram mudos (FILTER sem entrada, SCOPE
    // sem ouvir nada, KEY sem notas), saíam por uma saída parada (o LOCK de
    // um PLL sem referência) ou entravam numa porta que não age (PW de um
    // OSC cujo pulso ninguém ouve). Autor: "melhore isso" e "explore o
    // potencial dos módulos". Então, antes da poda, SAÍDA A SAÍDA, com o
    // mapa medido de cada módulo (`SeedLife.hpp`, `SeedLifeMap.hpp`):
    //   (1) três correções de papel (ACCENT externo, ACC do DRUM);
    //   (2) REANIMAR: um módulo do patch cuja saída usada está parada recebe
    //       o que a acorda, tirado do que já vive na seed — a voz, os
    //       gatilhos do CLOCK, a altura do QUANTIZER, uma CV lenta;
    //   (3) o que ainda assim não vive, ou entra numa porta que não muda
    //       nenhuma saída usada, sai.
    // Correntes próprias (300…), sem consumir `rnd()`.
    if (haveSink) {
        auto lu = [&](std::uint64_t k) { return seedUnit(seedS, 300 + k); };
        std::uint64_t draw = 0;
        auto cableInto = [&](std::size_t n, int port) -> long {
            if (port < 0) return -1;
            for (std::size_t i = 0; i < g.cableCount(); ++i)
                if (g.cable(i).target().node == n
                    && static_cast<int>(g.cable(i).target().port) == port)
                    return static_cast<long>(i);
            return -1;
        };
        auto drop = [&](std::size_t n, int pi) {
            if (pi < 0) return;
            g.disconnect(n, static_cast<std::size_t>(pi));
            inUsed[n][static_cast<std::size_t>(pi)] = 0;
        };
        auto isBus = [&](std::size_t n) {
            const std::string t = typ(n);
            return t == "MIXER" || t == "MASTER" || t == "OUT";
        };
        // (1) papéis e portas que pedem um knob aberto (o FM só age com FM
        // AMOUNT > 0, que o sorteio de parâmetros nunca mexe; o MOD do SHAPE
        // só com RING > 0): o cabo que chega abre a porta, contido
        for (std::size_t n = 0; n < N; ++n) {
            const std::string t = typ(n);
            if ((t == "OSC" || t == "ADDITIVE" || t == "WAVETABLE" || t == "PLL")
                && cableInto(n, pIn(n, "fm")) >= 0 && g.node(n).parameterValue("fm_amount") <= 0.0f)
                setP(n, "fm_amount", 0.05f + 0.2f * lu(draw++));
            if (t == "SHAPE" && cableInto(n, pIn(n, "mod")) >= 0 && g.node(n).parameterValue("ring") <= 0.0f)
                setP(n, "ring", 0.2f + 0.5f * lu(draw++));
            if (t == "DYNAMICS" && cableInto(n, pIn(n, "side")) >= 0 && g.node(n).parameterValue("side_mix") <= 0.0f)
                setP(n, "side_mix", 0.4f + 0.5f * lu(draw++));
            if ((t == "OSC" || t == "FUNCTION") && cableInto(n, pIn(n, "sync")) >= 0
                && g.node(n).parameterValue("sync_enable") < 0.5f)
                setP(n, "sync_enable", 1.0f);
            if (t == "VCA" || t == "VCA4")   // canal com sinal e sem CV: o nível abre
                for (int k = 1; k <= (t == "VCA" ? 2 : 4); ++k) {
                    const std::string c = std::to_string(k);
                    if (cableInto(n, pIn(n, ("in" + c).c_str())) >= 0
                        && cableInto(n, pIn(n, ("cv" + c).c_str())) < 0
                        && g.node(n).parameterValue("level" + c) <= 0.0f)
                        setP(n, ("level" + c).c_str(), 0.3f + 0.4f * lu(draw++));
                }
            if (t == "ACCENT" && cableInto(n, pIn(n, "accent")) >= 0
                && g.node(n).parameterValue("external") <= 0.0f) {
                setP(n, "external", 0.4f + 0.5f * lu(draw++));   // a entrada passa a contar
            } else if (t == "DRUM") {
                // ACC é o nível do golpe: um gatilho esparso zera os golpes
                // que caem fora dele (a seed 9632931214563377924 ficava sem bumbo)
                const long ci = cableInto(n, pIn(n, "accent"));
                // — e uma CV bipolar (DRIFT, TURING) fica negativa metade do
                // tempo e zera os golpes também (seed 5927432802200630593):
                // o ACC só fica quando vem do ACCENT, feito pra isso
                if (ci >= 0 && typ(g.cable(static_cast<std::size_t>(ci)).source().node) != "ACCENT")
                    drop(n, pIn(n, "accent"));
            }
        }
        // (6/12/2026) STAGES com o LOOP desligado só corre num GATE: sem
        // cabo no GATE fica parado para sempre (seed 12181866691238665008,
        // LOOP 0,47 do sorteio genérico). Sem gate, corre livre — o padrão
        // do próprio módulo. Sem sorteio novo.
        for (std::size_t n = 0; n < N; ++n)
            if (typ(n) == "STAGES" && g.node(n).parameterValue("loop") < 0.5f
                && cableInto(n, pIn(n, "gate")) < 0)
                g.node(n).setParameter("loop", 1.0f);
        // saídas vivas, nó a nó (ponto fixo)
        std::vector<std::vector<char>> lo(N);
        auto fedLive = [&](std::size_t n, int pi) {
            const long ci = cableInto(n, pi);
            if (ci < 0) return false;
            const auto s = g.cable(static_cast<std::size_t>(ci)).source();
            return s.port < lo[s.node].size() && lo[s.node][s.port];
        };
        auto driven = [&](std::size_t n) {
            const std::string t = typ(n);
            if (t == "VCA" || t == "VCA4") {
                const int chans = t == "VCA" ? 2 : 4;
                for (int k = 1; k <= chans; ++k) {
                    const std::string c = std::to_string(k);
                    if (fedLive(n, pIn(n, ("in" + c).c_str()))
                        && (fedLive(n, pIn(n, ("cv" + c).c_str()))
                            || g.node(n).parameterValue("level" + c) > 0.0f)) return true;
                }
                return t == "VCA4" && fedLive(n, pIn(n, "chain"));
            }
            const SeedLifeRule* r = seedLifeRule(t.c_str());
            if (!r) return true;   // autônomo
            for (const auto& alt : r->alt) {
                if (!alt[0].input) break;
                bool all = true;
                for (const auto& need : alt) {
                    if (!need.input) break;
                    if (!fedLive(n, pIn(n, need.input))) { all = false; break; }
                }
                if (all) return true;
            }
            return false;
        };
        auto computeLive = [&]() {
            for (std::size_t n = 0; n < N; ++n) lo[n].assign(g.node(n).outputCount(), 0);
            for (bool grew = true; grew;) {
                grew = false;
                for (std::size_t n = 0; n < N; ++n) {
                    const std::size_t no = lo[n].size();
                    if (typ(n) == "VCA" || typ(n) == "VCA4") {   // canal a canal
                        const bool four = typ(n) == "VCA4";
                        bool any = four && fedLive(n, pIn(n, "chain"));
                        for (int k = 1; k <= (four ? 4 : 2); ++k) {
                            const std::string c = std::to_string(k);
                            const bool on = fedLive(n, pIn(n, ("in" + c).c_str()))
                                && (fedLive(n, pIn(n, ("cv" + c).c_str()))
                                    || g.node(n).parameterValue("level" + c) > 0.0f);
                            const int po = pOut(n, ("out" + c).c_str());
                            if (on && po >= 0 && !lo[n][static_cast<std::size_t>(po)]) {
                                lo[n][static_cast<std::size_t>(po)] = 1; grew = true;
                            }
                            any = any || on;
                        }
                        const int pm = pOut(n, four ? "mix" : "sum");
                        if (any && pm >= 0 && !lo[n][static_cast<std::size_t>(pm)]) {
                            lo[n][static_cast<std::size_t>(pm)] = 1; grew = true;
                        }
                        continue;
                    }
                    const SeedTypeMap* m = seedTypeMap(typ(n).c_str());
                    const bool all = isBus(n) || !m || static_cast<std::size_t>(m->outputs) != no;
                    const bool dv = all ? true : driven(n);
                    // saídas que a medida conhece (já as viu vivas); uma saída
                    // que ela nunca viu viva (precisa de duas entradas juntas
                    // ou de um parâmetro) tem o benefício da dúvida
                    std::uint32_t known = 0;
                    if (!all) {
                        known = m->alone;
                        for (const auto& im : m->in) if (im.input) known |= im.wakes | im.mods;
                    }
                    const bool external = !all && seedLifeRule(typ(n).c_str())
                        && !seedLifeRule(typ(n).c_str())->alt[0][0].input;
                    for (std::size_t p = 0; p < no; ++p) {
                        if (lo[n][p]) continue;
                        bool v;
                        if (all) v = isBus(n) || driven(n);
                        else if (external) v = false;
                        else if (!(known >> p & 1u)) {
                            // a sonda nunca a viu viva: parada, salvo as saídas
                            // que as funções da seed usam de propósito
                            const std::string on = g.node(n).outputDescriptor(p).name, tn = typ(n);
                            const bool role = (tn == "COHERENCE" && on == "collapse")
                                || ((tn == "HARMONY" || tn == "SEASON") && on == "scale")
                                || (tn == "INTERPRET" && (on == "pitch" || on == "phrase"));
                            v = role && dv;
                        }
                        else {
                            v = dv && (m->alone >> p & 1u);
                            for (std::size_t i = 0; i < g.node(n).inputCount() && !v; ++i) {
                                const SeedInMap* im = seedInMap(*m, g.node(n).inputDescriptor(i).name.c_str());
                                if (!im || !fedLive(n, static_cast<int>(i))) continue;
                                v = (im->wakes >> p & 1u) || (dv && (im->mods >> p & 1u));
                            }
                        }
                        if (v) { lo[n][p] = 1; grew = true; }
                    }
                }
            }
        };
        // saídas usadas: com cabo ou modulação saindo
        auto usedMask = [&](std::size_t n) {
            std::uint32_t u = 0;
            for (std::size_t i = 0; i < g.cableCount(); ++i)
                if (g.cable(i).source().node == n) u |= 1u << g.cable(i).source().port;
            for (std::size_t i = 0; i < g.parameterLinkCount(); ++i)
                if (g.parameterLink(i).sourceNode == n) u |= 1u << g.parameterLink(i).sourcePort;
            return u;
        };
        auto liveMask = [&](std::size_t n) {
            std::uint32_t u = 0;
            for (std::size_t p = 0; p < lo[n].size(); ++p) if (lo[n][p]) u |= 1u << p;
            return u;
        };
        // fontes vivas por tipo (A/G/P/C), preferindo as que já estão no
        // patch (não traz módulo novo para reanimar outro)
        auto pickSource = [&](char kind, std::size_t forNode) -> Port {
            std::vector<char> wired(N, 0);
            for (std::size_t i = 0; i < g.cableCount(); ++i) {
                wired[g.cable(i).source().node] = 1;
                wired[g.cable(i).target().node] = 1;
            }
            std::vector<Port> cand;
            auto ok = [&](const Port& p) {
                return p.node != forNode && p.port < lo[p.node].size() && lo[p.node][p.port]
                    && (wired[p.node] || spine[p.node]) && !isBus(p.node);
            };
            auto addFrom = [&](const std::vector<Port>& v) { for (const Port& p : v) if (ok(p)) cand.push_back(p); };
            auto addNamed = [&](const char* t, const char* o) {
                if (!hasT(t)) return;
                const int po = pOut(firstT(t), o);
                if (po >= 0) { const Port p{firstT(t), static_cast<std::size_t>(po)}; if (ok(p)) cand.push_back(p); }
            };
            if (kind == 'A') {
                // a voz da seed, crua (sem laço); o corpo só se não houver
                const int vo = pOut(voiceNode, voiceOutNm), bo = pOut(bodyNode, bodyOut);
                if (vo >= 0 && ok({voiceNode, static_cast<std::size_t>(vo)}))
                    cand.push_back({voiceNode, static_cast<std::size_t>(vo)});
                else if (bo >= 0 && ok({bodyNode, static_cast<std::size_t>(bo)}))
                    cand.push_back({bodyNode, static_cast<std::size_t>(bo)});
                if (cand.empty()) { addFrom(src[SEED_SRC_VOICE]); addFrom(src[SEED_SRC_BUS]); }
            } else if (kind == 'G') {
                for (const char* o : {"euclid", "accent", "clock"}) addNamed("CLOCK", o);
                addNamed("QUANTIZER", "gate");
            } else if (kind == 'P') {
                addNamed("QUANTIZER", "pitch");
                if (cand.empty()) addFrom(src[SEED_SRC_PITCH]);
            } else {   // 'C': uma CV lenta viva; senão a DRIFT; senão a altura
                addFrom(src[SEED_SRC_SLOW]);
                if (cand.empty()) for (const char* o : {"a", "b", "c", "d"}) {
                    if (!hasT("DRIFT") || firstT("DRIFT") == forNode) break;
                    const int po = pOut(firstT("DRIFT"), o);
                    if (po >= 0) cand.push_back({firstT("DRIFT"), static_cast<std::size_t>(po)});
                }
                if (cand.empty()) addFrom(src[SEED_SRC_PITCH]);
            }
            if (cand.empty()) return {N, 0};
            return cand[static_cast<std::size_t>(lu(draw++) * static_cast<float>(cand.size())) % cand.size()];
        };
        auto feed = [&](std::size_t n, int pi, char kind) {
            if (pi < 0) return false;
            const Port s = pickSource(kind, n);
            if (s.node >= N) return false;
            drop(n, pi);
            return connect(s, {n, static_cast<std::size_t>(pi)});
        };
        // (2) reanimar
        for (int round = 0; round < 6; ++round) {
            computeLive();
            const std::vector<char> pf = g.nodesFeeding(sink);
            bool changed = false;
            for (std::size_t n = 0; n < N; ++n) {
                if (isBus(n) || n >= pf.size() || !pf[n]) continue;
                const std::uint32_t used = usedMask(n), dead = used & ~liveMask(n);
                if (!used || !dead) continue;
                const std::string t = typ(n);
                // a) alimentação mínima, se ainda não tem
                if (!driven(n)) {
                    if (t == "VCA" || t == "VCA4") {
                        bool fixed = false;
                        const int chans = t == "VCA" ? 2 : 4;
                        for (int k = 1; k <= chans && !fixed; ++k)
                            if (fedLive(n, pIn(n, ("in" + std::to_string(k)).c_str()))) {
                                setP(n, ("level" + std::to_string(k)).c_str(), 0.4f + 0.4f * lu(draw++));
                                fixed = true;
                            }
                        if (!fixed && feed(n, pIn(n, "in1"), 'A')) {
                            setP(n, "level1", 0.4f + 0.4f * lu(draw++));
                            fixed = true;
                        }
                        changed = changed || fixed;
                        continue;
                    }
                    const SeedLifeRule* r = seedLifeRule(t.c_str());
                    if (r && r->alt[0][0].input) {
                        // a alternativa que pede menos cabos novos
                        int best = -1, bestMissing = 99;
                        for (int a = 0; a < 6 && r->alt[a][0].input; ++a) {
                            int missing = 0;
                            for (const auto& need : r->alt[a]) {
                                if (!need.input) break;
                                if (!fedLive(n, pIn(n, need.input))) ++missing;
                            }
                            if (missing < bestMissing) { bestMissing = missing; best = a; }
                        }
                        bool all = best >= 0;
                        for (int k = 0; all && k < 4 && r->alt[best][k].input; ++k) {
                            const auto& need = r->alt[best][k];
                            if (fedLive(n, pIn(n, need.input))) continue;
                            all = feed(n, pIn(n, need.input), need.kind);
                        }
                        changed = changed || all;
                        continue;
                    }
                }
                // b) uma saída usada e parada: a entrada que a acorda
                const SeedTypeMap* m = seedTypeMap(t.c_str());
                if (!m) continue;
                for (std::size_t p = 0; p < 32; ++p) {
                    if (!(dead >> p & 1u)) continue;
                    for (std::size_t i = 0; i < g.node(n).inputCount(); ++i) {
                        const SeedInMap* im = seedInMap(*m, g.node(n).inputDescriptor(i).name.c_str());
                        if (!im || !(im->wakes >> p & 1u) || im->wakeKind == '-') continue;
                        if (fedLive(n, static_cast<int>(i))) continue;
                        // entrada de gatilho recebe gatilho, de altura recebe
                        // altura — a sonda anota a primeira fonte que acorda,
                        // e um ruído de áudio no NEXT do FORM o fazia trocar
                        // de seção a cada amostra
                        const auto& dsc = g.node(n).inputDescriptor(i);
                        char kind = im->wakeKind;
                        if (seedIsGateName(dsc.name) || dsc.unit == "gate" || dsc.unit == "trig"
                            || dsc.name == "next" || dsc.name == "tap" || dsc.name == "advance") kind = 'G';
                        else if (dsc.name == "pitch" || dsc.unit == "v/oct") kind = 'P';
                        if (feed(n, static_cast<int>(i), kind)) { changed = true; break; }
                    }
                }
            }
            if (!changed) break;
        }
        // saídas que CHEGAM ao som (de trás pra frente, a partir do
        // barramento): a vida acima olha se o sinal entra num módulo; isto
        // olha se o que sai dele vai dar em algum lugar. Uma corrente que
        // termina numa porta sem efeito (o RESET do ADDITIVE, o FM com FM
        // AMOUNT em 0) é toda ela muda — medido cabo a cabo em 40 seeds
        // (manual-ferramentas/ligacoes_inertes_5dez.jsonl).
        std::vector<std::uint32_t> eff(N, 0);
        auto isSink = [&](std::size_t n) { return isBus(n) || typ(n) == "NOTE-OUT"; };
        // saídas de `d` que a entrada `i` pode mudar
        auto inEffect = [&](std::size_t d, std::size_t i) -> std::uint32_t {
            const std::string t = typ(d), in = g.node(d).inputDescriptor(i).name;
            if (t == "VCA" || t == "VCA4") {
                if (in.size() == 3 && (in.rfind("in", 0) == 0 || in.rfind("cv", 0) == 0)) {
                    std::uint32_t e = 0;
                    const int po = pOut(d, ("out" + in.substr(2)).c_str());
                    const int pm = pOut(d, t == "VCA4" ? "mix" : "sum");
                    if (po >= 0) e |= 1u << po;
                    if (pm >= 0) e |= 1u << pm;
                    return e ? e : ~0u;
                }
                return ~0u;
            }
            const SeedTypeMap* m = seedTypeMap(t.c_str());
            if (!m || static_cast<std::size_t>(m->outputs) != g.node(d).outputCount()) return ~0u;
            const SeedInMap* im = seedInMap(*m, in.c_str());
            if (!im) return ~0u;
            // portas que só um knob abre
            if (in == "fm" && (t == "OSC" || t == "ADDITIVE" || t == "WAVETABLE" || t == "PLL"))
                return g.node(d).parameterValue("fm_amount") > 0.0f ? ~0u : 0u;
            if (in == "sync" && (t == "OSC" || t == "FUNCTION"))
                return g.node(d).parameterValue("sync_enable") > 0.0f ? ~0u : 0u;
            if ((t == "ADDITIVE" && in == "reset") || (t == "INTERFERENCE" && in == "ratio_cv")) return 0u;
            // (6/12/2026, decisão do autor "faça o 2b") portas que quase não
            // agem: cortadas uma a uma em 53 seeds × 30 s, num módulo vivo,
            // ficaram abaixo de −60 dB em 2/3 ou mais das vezes — ou se
            // repetiram mudas nas rodadas de 5/12 (GLIDE, MAGNET, PREDATOR…)
            // (manual-ferramentas/ligacoes_inertes_6dez.jsonl)
            static const char* const kWeakIn[][2] = {
                {"SPRING", "kick"}, {"SEASON", "reset"}, {"TRIGSEQ", "reset"},
                {"LADDER", "res_mod"}, {"INTERPRET", "character"},
                {"QUANTIZER", "scale_cv"},
                {"ADDITIVE", "tension"}, {"ACCENT", "accent"}, {"POLYGON", "reset"},
                {"ARP", "reset"}, {"BLEFE", "reset"}, {"BUDGET", "g1"},
                {"GLIDE", "gate"}, {"GLIDE", "slide"}, {"MAGNET", "quench"},
                {"PREDATOR", "catch"}, {"ORBIT", "nudge"}, {"PHRASE", "reset"},
                {"TAP", "reset"}, {"STAGES", "reset"}, {"MEMORY", "pitch_mod"},
                {"MEMORY", "position_mod"}, {"FORMANT", "mod"},
                // (6/12/2026, caminho 1) sem efeito em ≥ 2/3 das medidas
                // cabo a cabo: LOAD do SUPPLY 4/5, RESET do ABACUS 2/3, TAP
                // do TAP 6/8 (sem toque regular ele não trava)
                {"SUPPLY", "load"}, {"ABACUS", "reset"}, {"TAP", "tap"}};
            for (const auto& w : kWeakIn)
                if (t == w[0] && in == w[1]) return 0u;
            // (6/12/2026, lido no DSP) a CAPTURA do WAVETABLE só grava na
            // borda do GRAB; os cantos do PLANAR só entram no OUT (X'/Y' são
            // a posição); as entradas do SWITCH não movem o STEP
            if (t == "WAVETABLE" && in == "capture")
                return fedLive(d, pIn(d, "grab")) ? ~0u : 0u;
            // o GESTO do PLANAR grava o caminho do ponto: sem CV em X/Y e
            // sem DRIFT, o ponto está parado e o gesto gravado também
            // (seed 12181866691238665008)
            if (t == "PLANAR" && in == "gesture" && !fedLive(d, pIn(d, "x"))
                && !fedLive(d, pIn(d, "y")) && g.node(d).parameterValue("drift") <= 0.0f)
                return 0u;
            const bool sigIn = in == "a" || in == "b" || in == "c" || in == "d";
            if (t == "PLANAR" && sigIn) {
                const int po = pOut(d, "out");
                return po >= 0 ? 1u << po : ~0u;
            }
            if (t == "SWITCH" && sigIn) {
                const int ps = pOut(d, "step");
                const std::uint32_t moved = ps >= 0 ? ~(1u << ps) : ~0u;
                // (6/12/2026, seed 5556938585949004919, lido no DSP) em DIR
                // 1→N só o A entra; sem ADDR e sem CLOCK (ou no modo 3) o
                // passo fica no 1 e só o A passa — B/C/D ficavam mudos
                if (in != "a") {
                    if (g.node(d).parameterValue("dir") >= 0.5f) return 0u;
                    const bool walks = fedLive(d, pIn(d, "addr"))
                        || (fedLive(d, pIn(d, "clock"))
                            && std::lround(g.node(d).parameterValue("mode")) != 3);
                    if (!walks) return 0u;
                }
                return moved;
            }
            // (6/12/2026, lido no DSP) MULT: com o IN2 ligado, O3/O4 seguem
            // o IN2 e o IN só chega a O1/O2 (o mapa de vida via o IN2 mudo)
            if (t == "MULT" && (in == "in" || in == "in2")) {
                const bool dual = cableInto(d, pIn(d, "in2")) >= 0;
                if (in == "in2") return 0xcu;
                return dual ? 0x3u : 0xfu;
            }
            // a sonda mede uma entrada por vez com o módulo sozinho: só vale
            // quando as saídas que importam já viviam sozinhas (o GATE do
            // ENVELOPE só muda o OUT junto com o IN)
            if (eff[d] & ~m->alone) return ~0u;
            const std::uint32_t e = im->wakes | im->mods;
            return e ? e : ~0u;   // nunca visto agir: precisa de outra entrada
        };
        // (6/12/2026, "faça o 2b") saídas de evento raro: em 30 s quase
        // nunca disparam, e o que elas alimentam fica parado (mesma medida)
        auto rareOut = [&](std::size_t n, std::size_t p) {
            static const char* const kRare[][2] = {
                {"COHERENCE", "collapse"}, {"KEY", "changed"}, {"LISTEN", "mid_hit"},
                {"LISTEN", "high_hit"}, {"ORBIT", "conj"}, {"PENDULUM", "flip"},
                {"SUPPLY", "fail"}, {"ECLIPSE", "align"},
                // as demandas D2–D4 do SUPPLY ficam perto de zero (pico
                // 0,002 na seed 17198495436922140657; 5 de 6 mudas)
                {"SUPPLY", "d2"}, {"SUPPLY", "d3"}, {"SUPPLY", "d4"},
                // (6/12/2026, caminho 1) sem efeito em ≥ 2/3 das medidas:
                // SURPRISE do COHERENCE 7/9, EOC/STEP do STAGES 4/4, CARRY
                // do ABACUS 2/3, CLOCK/LOCKED do TAP 6/8, SPEED do MOUSSE 2/2
                {"COHERENCE", "surprise"}, {"STAGES", "eoc"}, {"STAGES", "step"},
                {"ABACUS", "carry"}, {"TAP", "clock"}, {"TAP", "locked"},
                {"MOUSSE", "speed"},
                // DUSK do SEASON (uma vez por "dia") e BETRAYAL do BLEFE: num
                // RESET ou CAPTURE, 0 de efeito em 30 s nas duas medidas
                {"SEASON", "dusk"}, {"BLEFE", "betrayal"},
                // COMP do VERSUS: 2/2 sem efeito (6/12, medida filtrada)
                {"VERSUS", "comp"}};
            const std::string t = typ(n), o = g.node(n).outputDescriptor(p).name;
            for (const auto& r : kRare)
                if (t == r[0] && o == r[1]) return true;
            return false;
        };
        auto cableEffective = [&](std::size_t i) {
            const auto d = g.cable(i).target();
            const auto sp = g.cable(i).source();
            if (!isSink(d.node) && rareOut(sp.node, sp.port)) return false;
            // (6/12/2026, seeds 16102328880794266965, 6059198466281118000,
            // 4905687566578630568) CV lento numa entrada de GATILHO: o SEASON
            // (dia de minutos), o ORBIT e o DRIFT contínuos quase não cruzam o
            // limiar em 30 s — YEAR no CLOCK do CELL, DIST no RESEED do CHAOS,
            // LIGHT no RESET do MARKOV deixavam o destino parado
            if (!isSink(d.node)) {
                const std::string du = g.node(d.node).inputDescriptor(d.port).unit;
                const std::string st = typ(sp.node);
                const auto& so = g.node(sp.node).outputDescriptor(sp.port);
                const bool slow = st == "SEASON"
                    || ((st == "ORBIT" || st == "DRIFT") && so.unit.empty() && so.name != "event");
                if ((du == "trig" || du == "gate") && slow) return false;
                // ... e no TRANSPOSE/ROOT do QUANTIZER, que arredondam a
                // semitons: a deriva lenta e pequena vira zero (YEAR 2/2)
                const std::string dn = g.node(d.node).inputDescriptor(d.port).name;
                if (slow && typ(d.node) == "QUANTIZER" && (dn == "transpose" || dn == "root_cv"))
                    return false;
            }
            if (typ(d.node) == "MIXER") {
                // o PAN de um canal vazio não move nada
                const std::string in = g.node(d.node).inputDescriptor(d.port).name;
                if (in.rfind("pan", 0) == 0) return fedLive(d.node, pIn(d.node, ("ch" + in.substr(3)).c_str()));
            }
            return isSink(d.node) || (inEffect(d.node, d.port) & eff[d.node]) != 0;
        };
        auto computeEff = [&]() {
            std::fill(eff.begin(), eff.end(), 0u);
            for (bool grew = true; grew;) {
                grew = false;
                for (std::size_t i = 0; i < g.cableCount(); ++i) {
                    const auto s = g.cable(i).source();
                    const std::uint32_t b = 1u << s.port;
                    if (!(eff[s.node] & b) && cableEffective(i)) { eff[s.node] |= b; grew = true; }
                }
                for (std::size_t i = 0; i < g.parameterLinkCount(); ++i) {
                    const ParameterLink& l = g.parameterLink(i);
                    const std::uint32_t b = 1u << l.sourcePort;
                    if (!(eff[l.sourceNode] & b) && (eff[l.targetNode] || isSink(l.targetNode))) {
                        eff[l.sourceNode] |= b; grew = true;
                    }
                }
            }
        };
        // (3) poda pela vida: fonte parada, porta inerte, modulação sem alvo,
        // e ligação que não chega ao som
        for (std::size_t guard = 0; guard < 512; ++guard) {
            computeLive();
            computeEff();
            bool cut = false;
            for (std::size_t i = g.cableCount(); i-- > 0 && !cut;) {
                const auto s = g.cable(i).source(), d = g.cable(i).target();
                bool useless = !(s.port < lo[s.node].size() && lo[s.node][s.port])
                    || !cableEffective(i);
                if (!useless && (typ(d.node) == "VCA" || typ(d.node) == "VCA4")) {
                    const std::string in = g.node(d.node).inputDescriptor(d.port).name;
                    if (in.rfind("cv", 0) == 0 && in.size() == 3
                        && !fedLive(d.node, pIn(d.node, ("in" + in.substr(2)).c_str())))
                        useless = true;   // CV de um canal sem sinal
                } else if (!useless && !isBus(d.node)) {
                    // a entrada muda alguma saída usada do destino?
                    const SeedTypeMap* m = seedTypeMap(typ(d.node).c_str());
                    if (m && static_cast<std::size_t>(m->outputs) == g.node(d.node).outputCount()) {
                        // só quando a medida sabe: a entrada muda ALGUMA saída
                        // (não é caso de parâmetro), nenhuma das usadas, e
                        // todas as usadas estavam VIVAS na medida de base —
                        // senão a sonda (uma entrada por vez) não viu o efeito
                        // dela (o GATE do ENVELOPE só muda o OUT junto com IN)
                        const SeedInMap* im = seedInMap(*m, g.node(d.node).inputDescriptor(d.port).name.c_str());
                        const std::uint32_t used = usedMask(d.node);
                        if (im && used && (im->wakes | im->mods) && !(used & ~m->alone)
                            && !((im->wakes | im->mods) & used)) useless = true;
                    }
                }
                if (useless) { drop(d.node, static_cast<int>(d.port)); cut = true; }
            }
            for (std::size_t i = g.parameterLinkCount(); i-- > 0 && !cut;) {
                const ParameterLink l = g.parameterLink(i);   // cópia: o vetor muda abaixo
                const bool srcDead = !(l.sourcePort < lo[l.sourceNode].size() && lo[l.sourceNode][l.sourcePort]);
                const bool tgtDead = (!liveMask(l.targetNode) || !eff[l.targetNode]) && !isSink(l.targetNode);
                const bool pwInert = typ(l.targetNode) == "OSC" && l.parameterId == "pw"
                    && pOut(l.targetNode, "pulse") >= 0
                    && !(usedMask(l.targetNode) >> pOut(l.targetNode, "pulse") & 1u);
                if (srcDead) { g.disconnectParameterLinksFrom(l.sourceNode, l.sourcePort); cut = true; }
                else if (tgtDead || pwInert) { g.disconnectParameterLinks(l.targetNode, l.parameterId); cut = true; }
            }
            if (!cut) break;
        }
    }

    // ================ poda de novo, depois da VIDA ==================
    // O passeio e a DRIFT já são restritos ao subgrafo audível; isto
    // varre os cabos de MONTAGEM que ficaram órfãos — ex.: quando a voz
    // é ruído e nenhum oscilador consome a altura, `CLOCK→QUANTIZER` e
    // `TURING→QUANTIZER` não têm pra onde ir. Remover um cabo pode secar
    // outro (era o único elo audível de um ramo), então repete até
    // estabilizar (limitado pelo nº de cabos).
    if (haveSink) {
        for (std::size_t guard = 0; guard <= g.cableCount() + 1; ++guard) {
            const std::vector<char> pf = g.nodesFeeding(sink);
            bool cut = false;
            for (std::size_t i = g.cableCount(); i-- > 0;) {
                const auto& cb = g.cable(i);
                if (cb.target().node < pf.size() && !pf[cb.target().node]) {
                    g.disconnect(cb.target().node, cb.target().port);
                    cut = true;
                    break;
                }
            }
            if (!cut) break;
        }
        // modulação num módulo que já não chega à saída (os cabos dele
        // foram podados) também não tem função sonora
        const std::vector<char> pf = g.nodesFeeding(sink);
        for (std::size_t i = g.parameterLinkCount(); i-- > 0;) {
            if (i >= g.parameterLinkCount()) continue;   // a remoção anterior levou mais de um
            const ParameterLink l = g.parameterLink(i);
            if (l.targetNode < pf.size() && !pf[l.targetNode])
                g.disconnectParameterLinks(l.targetNode, l.parameterId);
        }
    }

}

}  // namespace rasgo::panel
