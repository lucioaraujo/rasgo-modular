#pragma once

// O ATENUVERTER (28/11/2026, frente de human polish): o knob cuja faixa é
// simétrica em torno de zero — escala e inverte (as quantidades de CV do VCA
// e do VCA4, as células da MATRIX, os desvios). Hoje ele se parecia com
// qualquer knob; passa a ter a leitura de um atenuverter de hardware: "−" e "+"
// nas duas pontas e um arco na cor da família do zero (12 horas) até o
// ponteiro (à direita positivo, à esquerda invertido).
// Regra única para o app, a página e o plugin do VCV. Só cálculo em mm.

#include <cmath>

namespace rasgo::ui {

inline bool isBipolar(const float minimum, const float maximum) {
    return minimum < 0.0f && maximum > 0.0f
        && std::fabs(minimum + maximum) <= 1e-4f * (maximum - minimum);
}

// geometria, em mm, a partir da borda do knob
inline constexpr float kArcGap = 0.35f;     // o arco corre por fora do knob
inline constexpr float kArcWidth = 0.45f;   // espessura do arco
inline constexpr float kSignSize = 0.9f;    // o "−" e o "+" nas pontas

}  // namespace rasgo::ui
