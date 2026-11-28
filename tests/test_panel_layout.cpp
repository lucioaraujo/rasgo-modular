// Auditoria de LAYOUT de painel (todos os módulos do catálogo).
// Modela a pegada REAL: knob/slider/toggle/jack + o rótulo de texto na
// posição em que o `panel_main.cpp` desenha (rótulo acima do knob/jack,
// abaixo do toggle, com a fonte de legenda menor). Zoom "médio" — o
// `panel_main` também roda um audit de sobreposição de widget ao abrir.
//
// Gate contra regressão: um módulo novo com knobs apertados / rótulo
// longo demais quebra este teste.

#include <cmath>
#include <set>
#include "core/SignalGraph.hpp"
#include "panel/ModuleCatalog.hpp"   // o catálogo inteiro (ver o fim de main)
#include "dsp/Abacus.hpp"
#include "dsp/Additive.hpp"
#include "dsp/Boxcar.hpp"
#include "dsp/SignalIn.hpp"
#include "dsp/Chaos.hpp"
#include "dsp/Chord.hpp"
#include "dsp/Control.hpp"
#include "dsp/Crush.hpp"
#include "dsp/Decision.hpp"
#include "dsp/Drift.hpp"
#include "dsp/Drum.hpp"
#include "dsp/Envelope.hpp"
#include "dsp/EuclidClock.hpp"
#include "dsp/Filter.hpp"
#include "dsp/Formant.hpp"
#include "dsp/FunctionGenerator.hpp"
#include "dsp/Wavetable.hpp"
#include "dsp/Glide.hpp"
#include "dsp/Hall.hpp"
#include "dsp/Harmony.hpp"
#include "dsp/Logic.hpp"
#include "dsp/Looper.hpp"
#include "dsp/Lpg.hpp"
#include "dsp/Master.hpp"
#include "dsp/Matrix.hpp"
#include "dsp/Matter.hpp"
#include "dsp/Memory.hpp"
#include "dsp/Mixer.hpp"
#include "dsp/Mult.hpp"
#include "dsp/Noise.hpp"
#include "dsp/NoteOut.hpp"
#include "dsp/Operator.hpp"
#include "dsp/Oscillator.hpp"
#include "dsp/Parametric.hpp"
#include "dsp/Planar.hpp"
#include "dsp/Pulsar.hpp"
#include "dsp/Pll.hpp"
#include "dsp/Quantizer.hpp"
#include "dsp/Spectra.hpp"
#include "dsp/SampleHold.hpp"
#include "dsp/Sampler.hpp"
#include "dsp/Scope.hpp"
#include "dsp/Listen.hpp"
#include "dsp/Dynamics.hpp"
#include "dsp/Arp.hpp"
#include "dsp/Bounce.hpp"
#include "dsp/Cell.hpp"
#include "dsp/Markov.hpp"
#include "dsp/Mousse.hpp"
#include "dsp/Pendulum.hpp"
#include "dsp/Prism.hpp"
#include "dsp/Spring.hpp"
#include "dsp/Phrase.hpp"
#include "dsp/Resonator.hpp"
#include "dsp/Shape.hpp"
#include "dsp/Shifter.hpp"
#include "dsp/Space.hpp"
#include "dsp/Swirl.hpp"
#include "dsp/Stages.hpp"
#include "dsp/StepSequencer.hpp"
#include "dsp/StringVoice.hpp"
#include "dsp/Switch.hpp"
#include "dsp/TrigSeq.hpp"
#include "dsp/Turntable.hpp"
#include "dsp/TuringLoop.hpp"
#include "dsp/Vca.hpp"
#include "dsp/Vca4.hpp"
#include "dsp/Vocoder.hpp"
#include "dsp/Wasp.hpp"
#include "ui/PanelGeometry.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace rasgo::modular;

namespace {

int g_failures = 0;

struct Rect { float x, y, w, h; std::string tag; };

// mm por caractere do rótulo, no zoom "médio" (fonte de legenda ~9 px,
// g_s ~2 px/mm). `panel_main.cpp` desenha essa fonte menor pros rótulos.
// 2,8 (era 2,5) + folga menor: pega rótulos de jack "colados" que o
// modelo frouxo deixava passar (passe de ergonomia 2026-09-06).
constexpr float kCharMM = 2.8f;
constexpr float kKn = 9.0f;
constexpr float kTg = 4.4f;

// a legenda de um toggle simples cabe à direita? (ver o uso abaixo)
bool cabeADireita(const Panel& p, const Widget& w) {
    const float W = static_cast<float>(p.hp) * 5.08f;
    float limite = W - 3.0f;
    for (const auto& o : p.widgets) {
        if (&o == &w || o.kind == Widget::Kind::Label) continue;
        float ox = o.x, oy0 = o.y, oy1 = o.y + 4.0f;
        if (o.kind == Widget::Kind::Jack) { ox = o.x - 2.4f; oy0 = o.y - 7.0f; oy1 = o.y + 2.4f; }
        else if (o.kind == Widget::Kind::Knob) { ox = o.x - 2.0f; oy0 = o.y - 4.0f; oy1 = o.y + (o.span > 1.0f ? o.span : 8.0f); }
        else if (o.kind == Widget::Kind::Slider) { ox = o.x - 2.0f; oy1 = o.y + 33.5f; }
        else if (o.kind == Widget::Kind::Display) { oy1 = o.y + o.height; }
        if (ox <= w.x || oy1 < w.y || oy0 > w.y + 4.0f) continue;
        limite = std::min(limite, ox - 0.5f);
    }
    return w.x + 4.0f + 0.5f + static_cast<float>(w.label.size()) * kCharMM <= limite;
}
bool toggleADireita(const Panel& p, const Widget& w) {
    if (!cabeADireita(p, w)) return false;
    for (const auto& o : p.widgets)
        if (&o != &w && o.kind == Widget::Kind::Toggle && o.span <= 1.0f
            && std::fabs(o.y - w.y) < 0.5f && !cabeADireita(p, o)) return false;
    return true;
}

std::vector<Rect> footprints(const std::string& type, const Panel& p) {
    std::vector<Rect> v;
    // MATRIX: os 16 g<jk> NÃO são desenhados como knobs — `panel_main.cpp`
    // os pula e desenha uma grade 4×4 clicável via `matrixCellMM`
    // (cx = 27 + k·17, cy = 35 + j·18, 16×17 mm) + um texto-guia
    // "IN↓ OUT→" em ~(50, 24). Modelar a pegada REAL, não os knobs.
    const bool matrixGrid = (type == "MATRIX");
    if (matrixGrid) {
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 4; ++k) {
                const float cx = 27.0f + static_cast<float>(k) * 17.0f;
                const float cy = 35.0f + static_cast<float>(j) * 18.0f;
                v.push_back({cx - 8.0f, cy - 8.5f, 16.0f, 17.0f,
                             std::string("cell:g")
                                 + static_cast<char>('1' + j)
                                 + static_cast<char>('1' + k)});
            }
        v.push_back({50.0f, 16.5f, 11.0f * kCharMM, 4.0f, "rot:matrixhint"});
    }
    for (const auto& w : p.widgets) {
        const float tw = static_cast<float>(w.label.size()) * kCharMM;
        if (matrixGrid && w.kind == Widget::Kind::Knob
            && w.bind.size() == 3 && w.bind[0] == 'g')
            continue;   // já modelado como célula de grade acima
        switch (w.kind) {
        case Widget::Kind::Knob: {
            const float diameter = w.span > 1.0f ? w.span : kKn;
            v.push_back({w.x, w.y, diameter, diameter, "knob:" + w.label});
            v.push_back({w.x + diameter / 2 - tw / 2, w.y - 4.5f, tw, 4.0f,
                         "rot:" + w.label});
            break;
        }
        case Widget::Kind::Slider:
            v.push_back({w.x, w.y, 8.0f, 32.0f, "sld:" + w.label});
            v.push_back({w.x + 4.0f - tw / 2, w.y + 32.0f, tw, 4.0f,
                         "rot:" + w.label});
            break;
        case Widget::Kind::Toggle:
            v.push_back({w.x, w.y, kTg, kTg, "tgl:" + w.label});
            // A legenda do toggle segue a regra dos desenhos (`rack.js`
            // `rotuloCabeADireita`, a mesma no app): à direita da caixa se
            // couber antes da margem e do próximo controle da fileira (e se
            // os toggles da mesma fileira couberem também); senão, centrada
            // embaixo em 9 mm. O modelo antigo punha sempre embaixo e acusava
            // VIA e POLY-IN à toa (28/11/2026).
            if (w.span > 1.0f)
                v.push_back({w.x + kTg / 2 - tw / 2, w.y + kTg + 1.0f, tw, 4.0f,
                             "rot:" + w.label});
            else if (toggleADireita(p, w))
                v.push_back({w.x + kTg + 0.5f, w.y, tw, kTg, "rot:" + w.label});
            else
                v.push_back({w.x + kTg / 2 - 4.5f, w.y + kTg + 1.0f, 9.0f, 4.0f,
                             "rot:" + w.label});
            break;
        case Widget::Kind::Jack:
            v.push_back({w.x - 2.6f, w.y - 2.6f, 5.2f, 5.2f, "jack:" + w.label});
            v.push_back({w.x - tw / 2, w.y - 2.6f - 4.5f, tw, 4.0f,
                         "rot:" + w.label});
            break;
        case Widget::Kind::Display:
            v.push_back({w.x - 0.5f, w.y,
                         (w.span > 1.0f ? w.span : 16.0f) + 1.0f, w.height + 0.5f, "disp"});
            break;
        case Widget::Kind::Label:
            v.push_back({w.x - 0.5f, w.y - 0.5f, tw, 4.0f, "hdr"});
            break;
        }
    }
    return v;
}

bool isText(const std::string& t) { return t.rfind("rot:", 0) == 0; }

bool overlap(const Rect& a, const Rect& b) {
    // folga de 0,3 mm — só um fio de respiro conta como "não colado"
    return a.x < b.x + b.w - 0.3f && b.x < a.x + a.w - 0.3f
        && a.y < b.y + b.h - 0.3f && b.y < a.y + a.h - 0.3f;
}

// Passe de ergonomia 2026-09-06: todos os módulos do catálogo revistos.
// O modelo apertado (kCharMM 2,8 / folga 0,3) é o gate contra regressão.
// 28/11/2026: ao passar a auditar o catálogo inteiro (ver o fim de main),
// apareceram problemas em módulos que estavam fora da lista. Ficam aqui como
// PENDENTES (o teste mostra cada um, mas não falha) até serem corrigidos no
// próximo lote da revisão de painéis — cada módulo sai desta lista ao ser
// corrigido. Registro em TAREFAS.md.
bool ergonomiaPendente(const std::string& t) {
    // vazia desde 28/11/2026: os 11 achados foram corrigidos (POLY-IN e VIA
    // eram o modelo antigo da legenda do toggle)
    static const std::set<std::string> pend = {};
    return pend.count(t) > 0;
}

void audit(const char* type, const Panel& p) {
    const float W = static_cast<float>(p.hp) * 5.08f;
    const bool pend = ergonomiaPendente(type);
    const auto v = footprints(type, p);
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (isText(v[i].tag)
            && (v[i].x < -1.5f || v[i].x + v[i].w > W + 1.5f)) {
            std::cerr << (pend ? "LAYOUT (pendente) " : "LAYOUT ") << type << ": rótulo fora do painel: "
                      << v[i].tag << " (x " << v[i].x << ".."
                      << v[i].x + v[i].w << " / W " << W << ")\n";
            if (!pend) ++g_failures;
        }
        for (std::size_t j = i + 1; j < v.size(); ++j) {
            const std::string li = v[i].tag.substr(v[i].tag.find(':') + 1);
            const std::string lj = v[j].tag.substr(v[j].tag.find(':') + 1);
            if (li == lj && !li.empty()) continue;   // knob e o próprio rótulo
            if (!isText(v[i].tag) && !isText(v[j].tag)) continue;
            if (overlap(v[i], v[j])) {
                std::cerr << (pend ? "LAYOUT (pendente) " : "LAYOUT ") << type
                          << ": '" << v[i].tag << "' x '" << v[j].tag << "'\n";
                if (!pend) ++g_failures;
            }
        }
    }
}

}  // namespace

int main() {
    const auto envelopePanel = Envelope{}.panel();
    int sliders = 0;
    for (const auto& w : envelopePanel.widgets) {
        const bool adsr = w.bind == "attack" || w.bind == "decay"
                       || w.bind == "sustain" || w.bind == "release";
        if (adsr && w.kind == Widget::Kind::Slider) ++sliders;
        if (w.bind == "mode") {
            const auto area = rasgo::ui::footprintMM(w);
            if (w.span <= 1 || area.x < 0
                || area.x + area.w > rasgo::ui::panelWidthMM(envelopePanel.hp)
                || area.h < 8) {
                std::cerr << "TRIG e sua área de leitura devem caber no painel\n";
                ++g_failures;
            }
        }
    }
    if (sliders != 4) { std::cerr << "ADSR exige quatro sliders\n"; ++g_failures; }
    const auto close = [](float a, float b) { return std::fabs(a - b) < 1e-5f; };
    using namespace rasgo::ui;
    if (!envelopeTimeSlider("ENVELOPE", "attack")
        || envelopeTimeSlider("ENVELOPE", "sustain")
        || envelopeTimeSlider("MIXER", "attack")
        || !close(logarithmicControlFraction(0.001f, 0.001f, 10), 0)
        || !close(logarithmicControlFraction(0.1f, 0.001f, 10), 0.5f)
        || !close(logarithmicControlFraction(10, 0.001f, 10), 1)
        || !close(logarithmicControlFraction(-1, 0.001f, 10), 0)
        || !close(logarithmicControlFraction(20, 0.001f, 10), 1)) {
        std::cerr << "Escala visual dos sliders de tempo incorreta\n"; ++g_failures;
    }
    float cutoffDiameter = 0, resonanceDiameter = 0;
    for (const auto& w : Filter{}.panel().widgets) {
        if (w.bind == "cutoff") {
            cutoffDiameter = knobDiameterMM(w);
            if (footprintMM(w).w < cutoffDiameter) ++g_failures;
        }
        if (w.bind == "resonance") resonanceDiameter = knobDiameterMM(w);
    }
    if (!(cutoffDiameter > resonanceDiameter && resonanceDiameter > 0)) {
        std::cerr << "CUT deve ser maior que RESO\n"; ++g_failures;
    }
    std::vector<std::pair<std::string, std::unique_ptr<Signal>>> mods;
    mods.emplace_back("OSC", std::make_unique<Oscillator>());
    mods.emplace_back("WAVETABLE", std::make_unique<Wavetable>());
    mods.emplace_back("ADDITIVE", std::make_unique<Additive>());
    mods.emplace_back("OPERATOR", std::make_unique<Operator>());
    mods.emplace_back("PULSAR", std::make_unique<Pulsar>());
    mods.emplace_back("SPECTRA", std::make_unique<Spectra>());
    mods.emplace_back("NOISE", std::make_unique<Noise>());
    mods.emplace_back("CHORD", std::make_unique<Chord>());
    mods.emplace_back("FUNCTION", std::make_unique<FunctionGenerator>());
    mods.emplace_back("FILTER", std::make_unique<Filter>());
    mods.emplace_back("FORMANT", std::make_unique<Formant>());
    mods.emplace_back("RESONATOR", std::make_unique<Resonator>());
    mods.emplace_back("WASP", std::make_unique<Wasp>());
    mods.emplace_back("VCA", std::make_unique<Vca>());
    mods.emplace_back("VCA4", std::make_unique<Vca4>());
    mods.emplace_back("VOCODER", std::make_unique<Vocoder>());
    mods.emplace_back("CONTROL", std::make_unique<Control>());
    mods.emplace_back("GLIDE", std::make_unique<Glide>());
    mods.emplace_back("SH", std::make_unique<SampleHold>());
    mods.emplace_back("SAMPLER", std::make_unique<Sampler>());
    mods.emplace_back("TURNTABLE", std::make_unique<Turntable>());
    mods.emplace_back("SCOPE", std::make_unique<Scope>());
    mods.emplace_back("LISTEN", std::make_unique<Listen>());
    mods.emplace_back("DYNAMICS", std::make_unique<Dynamics>());
    mods.emplace_back("ARP", std::make_unique<Arp>());
    mods.emplace_back("CELL", std::make_unique<Cell>());
    mods.emplace_back("MARKOV", std::make_unique<Markov>());
    mods.emplace_back("BOUNCE", std::make_unique<Bounce>());
    mods.emplace_back("SPRING", std::make_unique<Spring>());
    mods.emplace_back("MOUSSE", std::make_unique<Mousse>());
    mods.emplace_back("PENDULUM", std::make_unique<Pendulum>());
    mods.emplace_back("PRISM", std::make_unique<Prism>());
    mods.emplace_back("PHRASE", std::make_unique<Phrase>());
    mods.emplace_back("SHAPE", std::make_unique<Shape>());
    mods.emplace_back("SHIFTER", std::make_unique<Shifter>());
    mods.emplace_back("CRUSH", std::make_unique<Crush>());
    mods.emplace_back("LPG", std::make_unique<Lpg>());
    mods.emplace_back("DECISION", std::make_unique<Decision>());
    mods.emplace_back("DRIFT", std::make_unique<Drift>());
    mods.emplace_back("DRUM", std::make_unique<Drum>());
    mods.emplace_back("ABACUS", std::make_unique<Abacus>());
    mods.emplace_back("BOXCAR", std::make_unique<Boxcar>());
    mods.emplace_back("CLOCK", std::make_unique<EuclidClock>());
    mods.emplace_back("ENVELOPE", std::make_unique<Envelope>());
    mods.emplace_back("STAGES", std::make_unique<Stages>());
    mods.emplace_back("LOGIC", std::make_unique<Logic>());
    mods.emplace_back("MEMORY", std::make_unique<Memory>());
    mods.emplace_back("TURING", std::make_unique<TuringLoop>());
    mods.emplace_back("MATTER", std::make_unique<Matter>());
    mods.emplace_back("SPACE", std::make_unique<Space>());
    mods.emplace_back("SWIRL", std::make_unique<Swirl>());
    mods.emplace_back("HALL", std::make_unique<Hall>());
    mods.emplace_back("LOOPER", std::make_unique<Looper>());
    mods.emplace_back("STRING", std::make_unique<StringVoice>());
    mods.emplace_back("QUANTIZER", std::make_unique<Quantizer>());
    mods.emplace_back("PARAMETRIC", std::make_unique<Parametric>());
    mods.emplace_back("PLANAR", std::make_unique<Planar>());
    mods.emplace_back("HARMONY", std::make_unique<Harmony>());
    mods.emplace_back("SEQUENCE", std::make_unique<StepSequencer>());
    mods.emplace_back("SWITCH", std::make_unique<Switch>());
    mods.emplace_back("TRIGSEQ", std::make_unique<TrigSeq>());
    mods.emplace_back("MIXER", std::make_unique<Mixer>());
    mods.emplace_back("MATRIX", std::make_unique<Matrix>());
    mods.emplace_back("MULT", std::make_unique<Mult>());
    mods.emplace_back("MASTER", std::make_unique<Master>());
    mods.emplace_back("PLL", std::make_unique<Pll>());
    mods.emplace_back("CHAOS", std::make_unique<Chaos>());
    mods.emplace_back("NOTE-OUT", std::make_unique<NoteOut>());
    mods.emplace_back("SIGNAL-IN", std::make_unique<SignalIn>());

    // regra: rótulo de knob/toggle no máximo 5 caracteres
    for (const auto& m : mods) {
        for (const auto& w : m.second->panel().widgets) {
            if ((w.kind == Widget::Kind::Knob || w.kind == Widget::Kind::Toggle
                 || w.kind == Widget::Kind::Slider)
                && w.label.size() > 5) {
                std::cerr << "LABEL " << m.first << ": rótulo > 5 chars: '"
                          << w.label << "'\n";
                ++g_failures;
            }
        }
        audit(m.first.c_str(), m.second->panel());
    }

    // O CATÁLOGO INTEIRO (28/11/2026): a lista acima é escrita à mão e parou
    // de crescer — o SEASON e outros módulos novos ficaram de fora, e as
    // legendas LIGHT/DAWN/DUSK do SEASON se tocavam sem o teste ver. Todo tipo
    // do catálogo que não está na lista passa pela mesma auditoria.
    std::set<std::string> vistos;
    for (const auto& m : mods) vistos.insert(m.first);
    for (const auto& fam : rasgo::panel::seedModuleCatalog())
        for (const char* t : fam.types) {
            if (vistos.count(t)) continue;
            auto n = rasgo::panel::makeModule(t);
            if (!n) continue;
            vistos.insert(t);
            for (const auto& w : n->panel().widgets)
                if ((w.kind == Widget::Kind::Knob || w.kind == Widget::Kind::Toggle
                     || w.kind == Widget::Kind::Slider) && w.label.size() > 5) {
                    std::cerr << (ergonomiaPendente(t) ? "LABEL (pendente) " : "LABEL ") << t
                              << ": rótulo > 5 chars: '" << w.label << "'\n";
                    if (!ergonomiaPendente(t)) ++g_failures;
                }
            audit(t, n->panel());
        }

    if (g_failures == 0) std::cout << "test_panel_layout: OK\n";
    return g_failures == 0 ? 0 : 1;
}
