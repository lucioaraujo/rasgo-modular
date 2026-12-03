## O que é
O APOCRIFO traz o passado distante para dentro do presente, como uma ruptura. O LOOPER repete o agora; o APÓCRIFO cita o que soou pelo menos IDADE segundos atrás. Ele guarda a entrada, nunca a própria saída: o apócrifo não cita a si mesmo.

## Como pensar nele
São três modos de citar. Corroída: o trecho volta ao contrário e roído, com o presente abaixado por baixo, como uma memória corrompida. Corte: um corte de montagem, o trecho volta limpo uma vez e as emendas caem no cruzamento de zero, como a lâmina do editor de fita. Parêntese: o agora gagueja por um instante enquanto o patch segue por baixo, e volta exatamente onde o patch já está. A citação vem por um gatilho em CIT ou sozinha, pela PROB.

## Controles
- MODO: corroída (0), corte (1) ou parêntese (2).
- IDADE: de quão longe vem a citação, de 5 a 55 s.
- DUR: quanto dura o trecho citado.
- PROB: a frequência das citações espontâneas; em 0, só por gatilho.
- PROF: a profundidade da citação sobre o presente.
- SEED: a semente que escolhe os trechos.
Entradas: IN recebe o som, CIT dispara uma citação. Saídas: OUT é o som com as citações, ATIVO um gate enquanto a citação soa, IDADE de quão longe ela veio.

## Experimente
1. Ligue a saída do MIXER em IN e OUT no MASTER.
2. Ponha PROB em 0,3, MODO em corroída e IDADE em 30: de vez em quando, a peça de meio minuto atrás rasga o meio.
3. Troque para o modo corte e ligue o COL do COHERENCE em CIT: quando a linha fica previsível demais, a peça corta para o passado.
4. Passe a saída IDADE por um CONTROL com SCALE em −2 até a entrada FC de um FILTER: quanto mais antiga a citação, mais escura.
