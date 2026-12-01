## O que é
O ADDITIVE constrói o som somando 64 senos, cada um numa frequência diferente. Esses senos se chamam parciais: juntos, formam o timbre. Em vez de começar com um som rico e cortar, como faz um filtro, aqui você decide quanta força cada parcial recebe. É assim que se chega a órgãos, sinos, vibrafones e pads.

## Como pensar nele
Os quatro knobs centrais moldam o espectro inteiro de uma vez, sem que você precise mexer em 64 controles. TILT decide o brilho, ODD equilibra parciais pares e ímpares, STRCH desafina as parciais entre si para soar como metal ou vidro, e COMB abre vales no espectro. Todos aceitam modulação: um envelope em TILT faz cada nota abrir o brilho no ataque, como um instrumento acústico.

## Controles
- FREQ: a nota fundamental, de 8 a 8000 Hz.
- FINE: afinação fina, até um semitom para cada lado.
- TILT: o brilho. Para a esquerda, só as parciais graves soam e o timbre fica escuro; para a direita, todas soam fortes.
- ODD: o equilíbrio entre parciais. No meio, a série completa; à direita, só as ímpares, com um som oco de clarinete; à esquerda, só as pares, mais anasalado.
- STRCH: estica ou comprime a distância entre as parciais. No meio, o som é afinado; para os lados, vira sino, metal ou algo indefinido.
- COMB: abre vales regulares no espectro, como um filtro em pente. Em zero, nada muda.
- FM: quanto o sinal na entrada FM mexe na altura.
- DRIFT: faz cada parcial desafinar e respirar um pouco, de forma lenta. Em zero, o som é totalmente estável.
- TENS: a tensão sobre o feixe de parciais. Cada um dos 64 parciais é uma fibra com a sua resistência; sob tensão, as fibras rompem uma a uma, às vezes em avalanche, e o timbre se esvazia. A ruptura é para sempre, até um pulso em RST.
Entradas: 1V/O para a altura, TILT e STRCH para modular esses dois controles, e FM.
A entrada TENS soma tensão por CV, RST restaura o feixe, a saída RSG pulsa a cada fibra rompida e INT diz quanto do feixe continua inteiro.

## Experimente
1. Ligue OUT numa entrada do MIXER, com TILT no meio. Você ouve uma nota suave.
2. Suba TILT até uns três quartos e leve STRCH devagar para a direita. A nota afinada vira um som de sino.
3. Volte STRCH ao meio e mova ODD de um lado ao outro. Ouça o timbre passar de anasalado a oco.
4. Ligue a saída ENV de um ENVELOPE na entrada TILT, e a saída CLK do CLOCK na entrada GATE do ENVELOPE. A cada pulso, o som começa brilhante e escurece, como uma corda tocada.
