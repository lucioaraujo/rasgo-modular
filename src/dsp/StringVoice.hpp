#pragma once

#include "core/SignalGraph.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

// ============================================================================
// STRING — corda por guia-de-onda (Módulo 11)
// ============================================================================
//
// A outra face do MATTER: em vez de somar modos, um laço de atraso com
// perda - o modelo de corda de Karplus-Strong estendido. Uma corda
// pinçada (ou arcada, com entrada contínua) cuja altura é o comprimento do
// laço, cujo brilho é o filtro no laço, cujo sustain é o ganho de
// realimentação. `position` = onde a corda é pinçada (filtro pente na
// excitação).
//
// Ver o dossiê: `RASGO_MODULAR/dossies/11_string.md`.
//
// Fontes ESTUDADAS (comportamento, não código):
//   - Karplus & Strong (1983), "Digital Synthesis of Plucked-String and
//     Drum Timbres"; Jaffe & Smith (1983), "Extensions of the
//     Karplus-Strong Plucked-String Algorithm" - afinação por all-pass
//     fracionário, decaimento dependente de frequência, posição de pinça;
//   - J. O. Smith, *Physical Audio Signal Processing* - guia-de-onda,
//     estabilidade do laço, filtro de perda;
//   - Mutable Elements / Rings (modo corda) - `position`/`brightness`/
//     `damping` como eixos tocáveis; excitação externa ou interna.
//
// Determinístico: rajada de excitação = ruído xorshift semeado em
// prepare(). Buffer alocado em prepare(); process() não aloca.

namespace rasgo::modular {

class StringVoice final : public Signal {
public:
    StringVoice()
        : Signal(
              {{"in", PortKind::Audio, ""},
               {"pluck", PortKind::Control, "trig"},
               {"freq_mod", PortKind::Control, "v/oct"},
               {"damp_mod", PortKind::Control, ""}},
              {{"out", PortKind::Audio, ""}},
              {{"freq", 20.0f, 4000.0f, 110.0f, "Hz"},
               {"decay", 0.0f, 1.0f, 0.7f, ""},
               {"damping", 0.0f, 1.0f, 0.4f, ""},
               {"position", 0.02f, 0.5f, 0.14f, ""},
               {"exciter", 0.0f, 1.0f, 0.6f, ""},
               {"drive", 0.0f, 1.0f, 0.0f, ""},
               {"mix", 0.0f, 1.0f, 1.0f, ""}}) {}

    std::string type() const override { return "STRING"; }

    // Layout: 12 HP.
    Panel panel() const override {
        // coordenadas em mm; painel 3U (128,5 mm) x hp*5,08 mm
        Panel p;
        // Revisão de painel (autor, 26/11/2026): colunas pelo centro, knobs e jacks
        // nas mesmas colunas, rótulos com folga; mais estreito onde sobrava (G1–G4).
        // Arquétipo das FONTES (autor, 26/11/2026: "variar as ideias de
        // distribuição de acordo com o módulo", "o layout pode trazer algo
        // do conceito"): o knob herói (14 mm) no centro, com o
        // corpo da corda (DECAY e DAMP) nos lados; a excitação embaixo.
        p.hp = 11;
        p.add(Widget::Kind::Label, "STRING", "", 2.5f, 2.0f);
        p.add(Widget::Kind::Display, "string", "", 2.5f, 6.0f, 50.88f);
        p.add(Widget::Kind::Knob, "DECAY", "decay", 6.94f, 31.0f);
        p.add(Widget::Kind::Knob, "FREQ", "freq", 20.94f, 27.0f, 14.0f);   // o herói
        p.add(Widget::Kind::Knob, "DAMP", "damping", 40.94f, 31.0f);
        p.add(Widget::Kind::Knob, "POS", "position", 9.94f, 50.0f);
        p.add(Widget::Kind::Knob, "EXCIT", "exciter", 23.94f, 50.0f);
        p.add(Widget::Kind::Knob, "DRIVE", "drive", 37.94f, 50.0f);
        p.add(Widget::Kind::Knob, "MIX", "mix", 23.94f, 66.0f);
        p.add(Widget::Kind::Jack, "IN", "in:in", 8.89f, 92.0f);
        p.add(Widget::Kind::Jack, "PLK", "in:pluck", 21.59f, 92.0f);
        p.add(Widget::Kind::Jack, "1V/O", "in:freq_mod", 34.29f, 92.0f);
        p.add(Widget::Kind::Jack, "DMP", "in:damp_mod", 46.99f, 92.0f);
        p.add(Widget::Kind::Jack, "OUT", "out:out", 27.94f, 110.0f);
        return p;
    }

    void prepare(const float sampleRate, const std::size_t blockSize) override {
        Signal::prepare(sampleRate, blockSize);
        bufLen_ = static_cast<std::size_t>(std::max(64.0f, sampleRate / 15.0f));
        buffer_.assign(bufLen_, 0.0f);
        strike_.assign(bufLen_, 0.0f);
        writePos_ = 0;
        lpState_ = 0.0f;
        apState_ = 0.0f;
        lastApOut_ = 0.0f;
        prevPluck_ = 0.0f;
        driveDc_ = 0.0f;
        rngState_ = 0x6A09E667F3BCC909ULL;
    }

    void process(const std::vector<const AudioBlock*>& inputs,
                 std::vector<AudioBlock>& outputs) noexcept override {
        AudioBlock& out = outputs[0];
        const std::size_t frames = out.frames();
        const std::size_t channels = out.channels();

        const float freqParam = parameterValue("freq");
        const float decay = parameterValue("decay");
        const float dampingParam = parameterValue("damping");
        const float position = parameterValue("position");
        const float exciter = parameterValue("exciter");
        const float drive = parameterValue("drive");
        const float mix = parameterValue("mix");

        const AudioBlock* in = inputs[0];
        const AudioBlock* pluck = inputs[1];
        const AudioBlock* freqMod = inputs[2];
        const AudioBlock* dampMod = inputs[3];

        // (6/12/2026, sugestão da sessão aceita pelo autor) FRQ e DMP são
        // lidos no começo do bloco e DE NOVO no instante de cada pinçada:
        // uma nota nova nasce com a altura e o abafamento daquele instante
        // (antes, uma pinçada no meio do bloco tocava com os valores de
        // até um bloco atrás, e um DMP que muda a cada nota quase não se
        // ouvia).
        float lpA = 0.0f, apCoeff = 0.0f;
        int intDelay = 2;
        auto tune = [&](const std::size_t at) noexcept {
        float f0 = freqParam;
        if (freqMod)
            f0 *= std::exp2(freqMod->at(0, at));
        f0 = clampf(f0, 15.0f, sampleRate_ * 0.45f);
        float damping = dampingParam;
        if (dampMod)
            damping = clampf(damping + dampMod->at(0, at), 0.0f, 1.0f);

        // filtro de perda no laço: 1-polo LP, mais fechado com `damping`
        lpA = 0.05f + (1.0f - damping) * 0.9f;

        // atraso total do laço = sr/f0 = D (inteiro) + frac + atraso do
        // filtro de perda; frac via all-pass de 1ª ordem (Jaffe & Smith).
        // (10/11/2026) O filtro de perda também atrasa: atraso de fase do
        // 1-polo y += a·(x − y) em ω0 = atan2(b·sin ω0, 1 − b·cos ω0)/ω0,
        // b = 1 − a — de ~0,7 amostra (DAMP padrão) a ~19 (DAMP no
        // máximo). Sem descontá-lo a corda soava baixa, até ~49 cents
        // (440 Hz, DAMP 0,8; `test_string` mede em cents). J. O. Smith,
        // *Physical Audio Signal Processing* (afinação do laço de KS).
        const float w0 = 6.28318531f * f0 / sampleRate_;
        const float lpB = 1.0f - lpA;
        const float lpDelay =
            std::atan2(lpB * std::sin(w0), 1.0f - lpB * std::cos(w0)) / w0;
        const float loopDelay = std::max(2.5f, sampleRate_ / f0 - lpDelay);
        intDelay = static_cast<int>(loopDelay - 0.5f);
        if (intDelay < 2) intDelay = 2;
        if (static_cast<std::size_t>(intDelay) >= bufLen_ - 2)
            intDelay = static_cast<int>(bufLen_) - 3;
        const float frac = loopDelay - static_cast<float>(intDelay);
        // coeficiente EXATO do all-pass para o atraso de fase `frac` em ω0
        // (a forma (1−d)/(1+d) só vale perto de ω = 0 e deixava ~+10 cents
        // nas notas agudas): c = sin(ω0(1−d)/2) / sin(ω0(1+d)/2)
        const float apDen = std::sin(0.5f * w0 * (1.0f + frac));
        apCoeff = std::fabs(apDen) > 1e-6f
            ? clampf(std::sin(0.5f * w0 * (1.0f - frac)) / apDen, -0.99f, 0.99f)
            : (1.0f - frac) / (1.0f + frac);
        };
        tune(0);
        // ganho de realimentação (sustain), sempre < 1
        // o DRIVE também alonga a nota, sem o laço passar de 1
        const float fbBase = 0.86f + decay * 0.139f;
        const float fbGain = fbBase + (0.9992f - fbBase) * 0.6f * drive;   // 0,86 .. 0,999
        // DRIVE = um amplificador DEPOIS da corda (1/12/2026, sugestão da
        // sessão de trabalho, ouvida e aceita pelo autor). Antes o ganho ia dentro do laço: com DRIVE ≥ 0,05
        // ele passava de 1 e a nota nunca morria. Ganho exponencial até 250×
        // (o corpo da corda fica ~46 dB abaixo do estalo do golpe), curva um
        // pouco assimétrica e sem DC. Em 0, a corda limpa.
        const float ampGain = std::exp(drive * std::log(250.0f));
        const float ampLevel = std::pow(ampGain, -0.27f);
        const float ampBias = 0.25f * drive;
        const float ampOffset = std::tanh(ampBias);
        const float dcCoef = 1.0f - std::exp(-33.6f / sampleRate_);

        for (std::size_t frame = 0; frame < frames; ++frame) {
            if (pluck) {
                const float pk = pluck->at(0, frame);
                if (prevPluck_ < 0.5f && pk >= 0.5f) {
                    if (frame > 0 && (freqMod || dampMod)) tune(frame);
                    excite(intDelay, position, exciter);
                }
                prevPluck_ = pk;
            }

            // lê a amostra atrasada
            const std::size_t rp =
                (writePos_ + bufLen_ - static_cast<std::size_t>(intDelay))
                % bufLen_;
            const float delayed = buffer_[rp];

            // filtro de perda
            lpState_ += lpA * (delayed - lpState_);
            // all-pass fracionário (afinação fina)
            const float ap = apCoeff * lpState_ + apState_
                - apCoeff * lastApOut_;
            apState_ = lpState_;
            lastApOut_ = ap;

            // realimentação + excitação contínua (arco). O tanh no laço
            // garante estabilidade (o arco leva a um ciclo-limite, não à
            // divergência) - princípio do FILTER auto-oscilante.
            float v = fbGain * ap;
            if (in)
                v += 0.35f * in->at(0, frame);
            v = std::tanh(v);
            buffer_[writePos_] = v;
            writePos_ = (writePos_ + 1) % bufLen_;

            const float dry = in ? in->at(0, frame) : 0.0f;
            float body = ap;
            if (drive > 0.0f) {
                const float q = std::tanh(ap * ampGain + ampBias) - ampOffset;
                driveDc_ += (q - driveDc_) * dcCoef;
                body = (q - driveDc_) * ampLevel;
            }
            const float outValue = mix * body + (1.0f - mix) * dry;
            for (std::size_t channel = 0; channel < channels; ++channel)
                out.at(channel, frame) = outValue;
        }
    }

private:
    static float clampf(const float v, const float lo, const float hi) noexcept {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    float whiteNoise() noexcept {
        rngState_ ^= rngState_ >> 12;
        rngState_ ^= rngState_ << 25;
        rngState_ ^= rngState_ >> 27;
        const std::uint64_t x = rngState_ * 0x2545F4914F6CDD1DULL;
        return static_cast<float>(static_cast<std::int32_t>(x >> 32))
            / 2147483648.0f;
    }

    // Excitação: enche o segmento do laço com ruído filtrado por um pente
    // na posição de pinça (um modo cujo nó cai em `position` não é excitado).
    void excite(const int intDelay, const float position,
                const float exciter) noexcept {
        const int combLag = std::max(
            1, static_cast<int>(position * static_cast<float>(intDelay)));
        // O ruído do golpe (a diferença de vizinhas tira o grave e suaviza o
        // ataque) passa pelo pente da posição, e o pente DÁ A VOLTA no laço:
        // a excitação é um período da corda. Até 1/12/2026 subtraía-se a
        // amostra anterior em vez da atrasada por `position`, e o POS quase
        // não agia. O tanh do laço reenche parte dos vales nos golpes fortes
        // (é o caráter da corda; sugestão da sessão, aceita
        // pelo autor: fica).
        float prev = 0.0f;
        for (int i = 0; i < intDelay; ++i) {
            const float n = whiteNoise();
            strike_[static_cast<std::size_t>(i)] = 0.5f * (n - prev);
            prev = n;
        }
        for (int i = 0; i < intDelay; ++i) {
            const int j = i >= combLag ? i - combLag : i - combLag + intDelay;
            const float comb = strike_[static_cast<std::size_t>(i)]
                - strike_[static_cast<std::size_t>(j)];
            // preenche o trecho do laço que será lido a seguir; √½ mantém o
            // nível de antes do pente
            const std::size_t idx =
                (writePos_ + bufLen_ - static_cast<std::size_t>(intDelay)
                 + static_cast<std::size_t>(i))
                % bufLen_;
            buffer_[idx] += exciter * 0.70710678f * comb;
        }
    }

    std::vector<float> strike_;   // o ruído do golpe, alocado no `prepare`
    std::vector<float> buffer_;
    std::size_t bufLen_ = 1;
    std::size_t writePos_ = 0;
    float lpState_ = 0.0f;
    float apState_ = 0.0f;
    float lastApOut_ = 0.0f;
    float prevPluck_ = 0.0f;
    float driveDc_ = 0.0f;
    std::uint64_t rngState_ = 0x6A09E667F3BCC909ULL;
};

}  // namespace rasgo::modular
