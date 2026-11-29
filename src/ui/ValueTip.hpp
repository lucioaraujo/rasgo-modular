#pragma once

// A CAIXA DO VALOR (29/11/2026, pedido do autor): enquanto o músico gira um
// knob ou slider, uma caixa pequena embaixo dele mostra o valor que ele está
// pondo (sem a modulação), com a unidade, e some ao soltar. O texto é um só
// para o app e a página; no VCV a dica é a do próprio Rack.

#include <cmath>
#include <locale>
#include <sstream>
#include <string>

namespace rasgo::ui {

inline constexpr int kTipHeight = 17, kTipPad = 6, kTipGap = 4;   // px

// faixa 0–1 ou −1–1 sem unidade: em porcentagem. Faixa simétrica: sinal "+"
// no positivo. `virgula`: pt, fr e es. Locale fixa: o LC_NUMERIC não entra.
inline std::string valueTip(const float v, const float mn, const float mx,
                            const std::string& unidade, const bool virgula) {
    if (!std::isfinite(v)) return "--";
    const bool simetrica = mn < 0.0f && std::fabs(mn + mx) <= 1e-4f * (mx - mn);
    const bool porCento = unidade.empty() && mx == 1.0f && (mn == 0.0f || mn == -1.0f);
    const bool inteira = !porCento && std::floor(mn) == mn && std::floor(mx) == mx && mx - mn >= 2.0f
                      && std::fabs(v - std::round(v)) < 1e-4f;
    const float x = porCento ? v * 100.0f : v, a = std::fabs(x);
    std::ostringstream o;
    o.imbue(std::locale::classic());
    o << std::fixed;
    o.precision(porCento || inteira || a >= 100.0f ? 0 : a >= 10.0f ? 1 : a >= 0.1f ? 2 : 3);
    o << a;
    std::string n = o.str();
    const bool zero = n.find_first_not_of("0.") == std::string::npos;
    if (virgula)
        if (const auto p = n.find('.'); p != std::string::npos) n[p] = ',';
    const std::string sinal = zero ? "" : x < 0.0f ? "\xe2\x88\x92" : simetrica ? "+" : "";
    return sinal + n + (porCento ? " %" : unidade.empty() ? "" : " " + unidade);
}

}  // namespace rasgo::ui
