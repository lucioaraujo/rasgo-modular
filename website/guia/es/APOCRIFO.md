## O que é
APOCRIFO trae el pasado lejano al presente, como una ruptura. El LOOPER repite el ahora; el APOCRIFO cita lo que sonó hace al menos IDADE segundos. Graba la entrada, nunca su propia salida: el apócrifo no se cita a sí mismo.

## Como pensar nele
Hay tres modos de citar. Corroída: el fragmento vuelve al revés y roído, con el presente bajado por debajo, como una memoria corrompida. Corte: un corte de montaje, el fragmento vuelve limpio una vez y los empalmes caen en el cruce por cero, como la cuchilla del editor de cinta. Paréntesis: el ahora tartamudea un instante mientras el patch sigue por debajo, y vuelve exactamente donde el patch ya está. La cita llega por un disparo en CIT o sola, por PROB.

## Controles
- MODO: corroída (0), corte (1) o paréntesis (2).
- IDADE: de cuán lejos viene la cita, de 5 a 55 s.
- DUR: cuánto dura el fragmento citado.
- PROB: la frecuencia de las citas espontáneas; en 0, solo por disparo.
- PROF: la profundidad de la cita sobre el presente.
- SEED: la semilla que elige los fragmentos.
Entradas: IN recibe el sonido, CIT dispara una cita. Salidas: OUT es el sonido con las citas, ATIVO un gate mientras suena la cita, IDADE de cuán lejos vino.

## Experimente
1. Conecte la salida del MIXER a IN y OUT al MASTER.
2. Ponga PROB en 0,3, MODO en corroída e IDADE en 30: de vez en cuando, la pieza de hace medio minuto rasga el medio.
3. Cambie al modo corte y conecte el COL del COHERENCE a CIT: cuando la línea se vuelve demasiado previsible, la pieza corta hacia el pasado.
4. Pase la salida IDADE por un CONTROL con SCALE en −2 hasta la entrada FC de un FILTER: cuanto más antigua la cita, más oscura.
