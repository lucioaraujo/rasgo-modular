#pragma once

// ============================================================================
// SeedLife — o que cada módulo precisa para soar (o mapa de vida da seed)
// ============================================================================
//
// (4/12/2026, autor: "preciso que melhore isso, em todas as saídas" e
// "explore o potencial dos módulos".) A auditoria de 83 seeds mostrou que
// 32 % dos módulos postos por uma seed não mudavam nada no som: a poda de
// `seedPatch` só olhava a ESTRUTURA (há cabo até a saída?), não a VIDA (o
// módulo de origem produz algo? a porta de destino age?). Um FILTER sem
// nada na entrada, um SCOPE que não ouve nada, um KEY sem notas chegavam à
// saída pelo grafo e eram mudos.
//
// Este mapa foi MEDIDO no motor, não suposto: cada tipo foi tocado sozinho
// no rack (todas as saídas, 20 s) — os que soam sem nada ligado são
// "autônomos" e não estão aqui; para os outros, cada entrada recebeu um
// serra (áudio), um CLOCK (gatilho) e um TURING (CV) e anotou-se o que os
// acorda (`.local-build/manual-ferramentas/vida_modulos.py`). `test_seed_life`
// confere o mapa contra os módulos: se um módulo mudar, o teste avisa.
//
// Cada linha: o tipo e as ALTERNATIVAS que o acordam; cada alternativa é a
// lista de entradas que precisam estar ligadas a uma fonte viva, com o tipo
// de fonte que a seed usa quando precisa reanimar o módulo:
//   A = áudio (a voz da seed), G = gatilho (o CLOCK), P = altura (o
//   QUANTIZER), C = controle (uma CV lenta já viva no patch).
// O VCA e o VCA4 têm regra própria em `seedPatch` (vivem pelo nível).
// SIGNAL-IN e POLY-IN são externos: numa seed (sem microfone nem teclado)
// nunca estão vivos.

#include <cstring>

namespace rasgo::panel {

struct SeedNeed { const char* input; char kind; };
// até 4 entradas por alternativa, até 6 alternativas; `nullptr` termina
struct SeedLifeRule {
    const char* type;
    SeedNeed alt[6][4];
};

inline constexpr SeedLifeRule kSeedLife[] = {
    // corpos e golpes
    {"MATTER",    {{{"strike", 'G'}}, {{"in", 'A'}}}},
    {"STRING",    {{{"pluck", 'G'}}, {{"in", 'A'}}}},
    {"ELASTIC",   {{{"pluck", 'G'}}, {{"in", 'A'}}}},
    {"DRUM",      {{{"gate", 'G'}}}},
    {"ENVELOPE",  {{{"gate", 'G'}}}},
    {"LPG",       {{{"in", 'A'}, {"strike", 'G'}}, {{"in", 'A'}, {"cv", 'C'}}}},
    // processadores de áudio: vivem do que entra
    {"FILTER",    {{{"in", 'A'}}}},
    {"LADDER",    {{{"in", 'A'}}}},
    {"FORMANT",   {{{"in", 'A'}}}},
    {"VOCODER",   {{{"mod", 'A'}}, {{"carrier", 'A'}}}},
    {"WASP",      {{{"in", 'A'}}}},
    {"SHAPE",     {{{"in", 'A'}}}},
    {"SHIFTER",   {{{"in", 'A'}}}},
    {"PARAMETRIC",{{{"in", 'A'}}}},
    {"DYNAMICS",  {{{"in", 'A'}}}},
    {"TAPE",      {{{"in", 'A'}}}},
    {"VIA",       {{{"in", 'A'}}}},
    {"SPACE",     {{{"in", 'A'}}}},
    {"HALL",      {{{"in", 'A'}}}},
    {"LOOPER",    {{{"in", 'A'}}}},
    {"SWIRL",     {{{"in", 'A'}}}},
    {"MEMORY",    {{{"in", 'A'}}}},
    {"SPRING",    {{{"in", 'A'}}, {{"kick", 'G'}}}},
    {"PRISM",     {{{"in", 'A'}}}},
    {"APOCRIFO",  {{{"in", 'A'}}}},
    {"CUTUP",     {{{"in", 'A'}}}},
    {"LENS",      {{{"in", 'A'}}}},
    {"SAMPLER",   {{{"in", 'A'}, {"rec", 'G'}, {"trig", 'G'}}}},
    {"TURNTABLE", {{{"in", 'A'}, {"rec", 'G'}, {"trig", 'G'}}}},
    {"RELATE",    {{{"a", 'A'}}, {{"b", 'A'}}}},
    {"MATRIX",    {{{"in1", 'A'}}, {{"in2", 'A'}}, {{"in3", 'A'}}, {{"in4", 'A'}}}},
    // ouvintes: vivem do que escutam
    {"SCOPE",     {{{"in", 'A'}}}},
    {"LISTEN",    {{{"in", 'A'}}}},
    {"TAP",       {{{"tap", 'G'}}}},
    {"KEY",       {{{"pitch", 'P'}, {"gate", 'G'}}}},
    {"FRONTEIRA", {{{"pitch", 'P'}, {"gate", 'G'}}}},
    {"COHERENCE", {{{"pitch", 'P'}, {"gate", 'G'}}}},
    {"ACCENT",    {{{"gate", 'G'}}}},
    {"BLEFE",     {{{"in", 'G'}}}},
    {"HARMONY",   {{{"advance", 'G'}}}},
    {"PHRASE",    {{{"clock", 'G'}}}},
    {"BUDGET",    {{{"g1", 'G'}}, {{"g2", 'G'}}, {{"g3", 'G'}}, {{"g4", 'G'}}}},
    {"QUANTIZER", {{{"cv", 'C'}}, {{"transpose", 'C'}}}},
    {"GLIDE",     {{{"pitch", 'P'}}}},
    {"NOTE-OUT",  {{{"gate", 'G'}}}},
    // utilitários de controle: vivem do que passam adiante
    {"CONTROL",   {{{"in1", 'C'}}, {{"in2", 'C'}}}},
    {"MULT",      {{{"in", 'C'}}}},
    {"SUM",       {{{"in1", 'C'}}, {{"in2", 'C'}}, {{"in3", 'C'}}, {{"in4", 'C'}}}},
    {"PLANAR",    {{{"a", 'C'}}, {{"b", 'C'}}, {{"c", 'C'}}, {{"d", 'C'}}, {{"x", 'C'}}, {{"y", 'C'}}}},
    {"VERSUS",    {{{"a", 'C'}}, {{"b", 'C'}}}},
    {"SWITCH",    {{{"a", 'C'}}, {{"b", 'C'}}}},
    // externos: nunca vivos numa seed
    {"SIGNAL-IN", {}},
    {"POLY-IN",   {}},
};

inline const SeedLifeRule* seedLifeRule(const char* type) noexcept {
    for (const auto& r : kSeedLife)
        if (std::strcmp(r.type, type) == 0) return &r;
    return nullptr;   // autônomo: soa sem nada ligado
}

}  // namespace rasgo::panel
