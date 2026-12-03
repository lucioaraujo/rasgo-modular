## O que é
MOUSSE es una espuma. Apriete, y parte de ella se hunde enseguida y parte se escurre despacio; suelte, y vuelve sin prisa. La salida DEPTH es cuánto está hundida: una envolvente que no está hecha de rectas, sino de materia.

## Como pensar nele
Una envolvente común sube y baja por líneas. La espuma tiene memoria: golpes seguidos la hunden más, y con FATG se ablanda con el uso. STIFF es la dureza, SLOW cuán fluida es, RET cuántas veces la vuelta es más lenta que la bajada. Sin nada en HIT, se toca sola al ritmo de RATE.

## Controles
- STIFF: la dureza. Dura, se hunde poco y vuelve rápido.
- VISC: la viscosidad, el tiempo de escurrir, de 0,05 a 8 s.
- SLOW: cuánto del hundimiento es lento en lugar de inmediato.
- RET: cuántas veces la vuelta es más lenta, de 1 a 8.
- FORCE: la fuerza de cada golpe.
- FATG: la fatiga; golpes seguidos ablandan la espuma.
- RATE: el ritmo de los golpes internos, cuando no hay nada conectado en HIT.
Entradas: HIT da un golpe, PRESS apoya la mano con fuerza continua. Salidas: DEPTH es el hundimiento, SPEED su velocidad, REST un gate cuando la espuma descansa.

## Experimente
1. Conecte un DRUM a HIT y pase DEPTH por un CONTROL con SCALE en −1 hasta la entrada FC de un FILTER: cada golpe oscurece y el brillo vuelve despacio.
2. Suba FATG y toque golpes seguidos: la espuma va cediendo.
3. Conecte la salida ENV del DYNAMICS a PRESS: la propia mezcla empuja la espuma.
4. Conecte REST al gate de un ENVELOPE: un sonido solo cuando la espuma descansa.
