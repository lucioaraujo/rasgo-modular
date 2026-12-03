## O que é
O MOUSSE é uma espuma. Aperte, e parte dela afunda na hora e parte escorre devagar; solte, e ela volta sem pressa. A saída DEPTH é o quanto ela está afundada: um envelope que não é feito de retas, mas de matéria.

## Como pensar nele
Um envelope comum sobe e desce por linhas. A espuma tem memória: golpes seguidos a afundam mais, e com FATG ela amolece com o uso. STIFF é a dureza, SLOW o quanto ela é fluida, RET quantas vezes a volta é mais lenta que a descida. Sem nada em HIT, ela é tocada sozinha no ritmo de RATE.

## Controles
- STIFF: a dureza. Dura, afunda pouco e volta rápido.
- VISC: a viscosidade, o tempo de escorrer, de 0,05 a 8 s.
- SLOW: quanto do afundamento é lento em vez de imediato.
- RET: quantas vezes a volta é mais lenta, de 1 a 8.
- FORCE: a força de cada golpe.
- FATG: a fadiga; golpes seguidos amolecem a espuma.
- RATE: o ritmo dos golpes internos, quando nada está ligado em HIT.
Entradas: HIT dá um golpe, PRESS apoia a mão com força contínua. Saídas: DEPTH é o afundamento, SPEED a velocidade dele, REST um gate quando a espuma descansa.

## Experimente
1. Ligue um DRUM em HIT e passe DEPTH por um CONTROL com SCALE em −1 até a entrada FC de um FILTER: cada golpe escurece e o brilho volta devagar.
2. Suba FATG e toque golpes seguidos: a espuma vai cedendo.
3. Ligue a saída ENV do DYNAMICS em PRESS: a própria mistura empurra a espuma.
4. Ligue REST no gate de um ENVELOPE: um som só quando a espuma descansa.
