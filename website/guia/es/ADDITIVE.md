## O que é
ADDITIVE construye el sonido sumando 64 senoidales, cada una en una frecuencia distinta. Esas senoidales se llaman parciales: juntas forman el timbre. En lugar de partir de un sonido rico y recortarlo, como hace un filtro, aquí usted decide cuánta fuerza recibe cada parcial. Así se llega a órganos, campanas, vibráfonos y texturas.

## Como pensar nele
Las cuatro perillas centrales moldean todo el espectro a la vez, sin que tenga que tocar 64 controles. TILT decide el brillo, ODD equilibra parciales pares e impares, STRCH desafina los parciales entre sí para que suenen como metal o vidrio, y COMB abre valles en el espectro. Todas aceptan modulación: una envolvente en TILT hace que cada nota abra su brillo en el ataque, como un instrumento acústico.

## Controles
- FREQ: la nota fundamental, de 8 a 8000 Hz.
- FINE: afinación fina, hasta un semitono hacia cada lado.
- TILT: el brillo. Hacia la izquierda, solo suenan los parciales graves y el timbre es oscuro; hacia la derecha, todos suenan fuertes.
- ODD: el equilibrio entre parciales. En el centro, la serie completa; a la derecha, solo los impares, con el sonido hueco de un clarinete; a la izquierda, solo los pares, más nasal.
- STRCH: estira o comprime la distancia entre parciales. En el centro el sonido está afinado; hacia los lados se vuelve campana, metal o algo indefinido.
- COMB: abre valles regulares en el espectro, como un filtro de peine. En cero no cambia nada.
- FM: cuánto mueve la altura la señal de la entrada FM.
- DRIFT: hace que cada parcial se desafine y respire un poco, despacio. En cero, el sonido es totalmente estable.
- TENS: la tensión sobre el haz de parciales. Cada uno de los 64 parciales es una fibra con su propia resistencia; bajo tensión, las fibras se rompen una a una, a veces en avalancha, y el timbre se vacía. La ruptura es para siempre, hasta un pulso en RST.
Entradas: 1V/O para la altura, TILT y STRCH para modular esos dos controles, y FM.
La entrada TENS suma tensión por CV, RST restaura el haz, la salida RSG pulsa con cada fibra rota e INT indica cuánto del haz sigue entero.

## Experimente
1. Conecte OUT a una entrada del MIXER, con TILT en el centro. Oye una nota suave.
2. Suba TILT hasta unos tres cuartos y lleve STRCH despacio hacia la derecha. La nota afinada se convierte en campana.
3. Vuelva STRCH al centro y mueva ODD de un lado al otro. Escuche el timbre pasar de nasal a hueco.
4. Conecte la salida ENV de un ENVELOPE a la entrada TILT, y la salida CLK del CLOCK a la entrada GATE del ENVELOPE. Con cada pulso, el sonido empieza brillante y se oscurece, como una cuerda pulsada.
