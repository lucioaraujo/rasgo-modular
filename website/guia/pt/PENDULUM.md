## O que é
O PENDULUM é um pêndulo duplo: um pêndulo com outro pendurado na ponta. Com pouca energia, ele balança quase como um relógio; com muita, o braço de baixo dá voltas e o movimento nunca se repete. As posições das duas pontas saem como CV.

## Como pensar nele
É o exemplo clássico de caos: uma lei simples, um resultado imprevisível. ENRGY é o botão do caos. Embaixo, ordem; em cima, voltas. CROSS marca o ritmo do balanço, e FLIP marca cada volta inteira, o instante em que o caos aparece.

## Controles
- ENRGY: a energia do balanço; acima da metade, o caos aparece.
- RATIO: a razão entre os comprimentos dos dois braços.
- MASS: a razão entre as massas.
- SPEED: a velocidade do tempo do pêndulo.
- DAMP: o atrito; com ele, o pêndulo vai perdendo força.
- AUTO: dá um empurrão quando o pêndulo quase para.
Entradas: KICK dá um empurrão, SPD move a velocidade por CV. Saídas: X1 e Y1 são a ponta do primeiro braço, X2 e Y2 a do segundo, CROSS um gate a cada passagem pelo centro, FLIP um gate a cada volta inteira.

## Experimente
1. Ligue X2 num QUANTIZER e o QUANTIZER num OSC, e CROSS num ENVELOPE que controla o VCA da voz: uma melodia que balança.
2. Ligue um CLOCK lento em KICK e suba ENRGY, que vale a partir do próximo empurrão: a melodia passa de regular a imprevisível.
3. Ligue FLIP no ADV do HARMONY: o acorde muda quando o caos aparece.
4. Ligue X1 no pan de um canal do MIXER: o som gira no espaço.
