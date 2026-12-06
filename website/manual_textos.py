"""O patch de exemplo de cada módulo com página própria (`gerar_manual.py`): o
que se ouve e o que mexer, nas quatro línguas. O patch é `patches/TIPO.rmp`.
A ordem é a das páginas; um módulo entra aqui depois de o autor escutar o lote."""
TEXTOS = {
"OSC": {
 "pt": ("A saída PLS do OSC, com a largura do pulso movida por um FUNCTION lento: o timbre vai do oco ao fino e volta.", "Gire RATE do FUNCTION, depois FREQ. Troque o cabo de PLS para SAW: a largura deixa de agir."),
 "en": ("The PLS output of OSC, its pulse width moved by a slow FUNCTION: the tone goes from hollow to thin and back.", "Turn RATE on FUNCTION, then FREQ. Move the cable from PLS to SAW: the width no longer acts."),
 "fr": ("La sortie PLS de l’OSC, dont la largeur d’impulsion est déplacée par un FUNCTION lent : le timbre passe du creux au fin, puis revient.", "Tournez RATE du FUNCTION, puis FREQ. Déplacez le câble de PLS à SAW : la largeur n’agit plus."),
 "es": ("La salida PLS del OSC, con el ancho de pulso movido por un FUNCTION lento: el timbre va de hueco a fino y vuelve.", "Gire RATE del FUNCTION, después FREQ. Pase el cable de PLS a SAW: el ancho deja de actuar.")},
"FILTER": {
 "pt": ("Um OSC grave passa pelo FILTER, e a cada pulso do CLOCK o ENVELOPE abre o corte. Ouça pela saída LO.", "Gire CUT enquanto toca, depois suba RESO. Troque o cabo de LO para HI e compare."),
 "en": ("A low OSC goes through FILTER, and on every CLOCK pulse ENVELOPE opens the cutoff. Listen to the LO output.", "Turn CUT while it plays, then raise RESO. Move the cable from LO to HI and compare."),
 "fr": ("Un OSC grave traverse le FILTER et, à chaque impulsion du CLOCK, l’ENVELOPE ouvre la coupure. Écoutez la sortie LO.", "Tournez CUT pendant que ça joue, puis montez RESO. Déplacez le câble de LO à HI et comparez."),
 "es": ("Un OSC grave pasa por el FILTER y, con cada pulso del CLOCK, el ENVELOPE abre el corte. Escuche la salida LO.", "Gire CUT mientras suena, después suba RESO. Pase el cable de LO a HI y compare.")},
"ENVELOPE": {
 "pt": ("O ENVELOPE transforma o som contínuo do OSC em notas, no ritmo do CLOCK.", "Suba ATK e cada nota entra devagar. Mexa em DEC para deixá-las curtas ou longas."),
 "en": ("ENVELOPE turns the continuous sound of OSC into notes, in time with CLOCK.", "Raise ATK and each note comes in slowly. Play with DEC to make them short or long."),
 "fr": ("L’ENVELOPE transforme le son continu de l’OSC en notes, au rythme du CLOCK.", "Montez ATK et chaque note entre doucement. Jouez avec DEC pour les rendre courtes ou longues."),
 "es": ("El ENVELOPE convierte el sonido continuo del OSC en notas, al ritmo del CLOCK.", "Suba ATK y cada nota entra despacio. Mueva DEC para hacerlas cortas o largas.")},
"VCA": {
 "pt": ("O VCA fica fechado, com LVL1 em zero, e o ENVELOPE o abre a cada pulso.", "Suba LVL1: o som passa também entre os pulsos. Leve o knob CV1 para a esquerda."),
 "en": ("VCA stays closed, with LVL1 at zero, and ENVELOPE opens it on every pulse.", "Raise LVL1: the sound also passes between the pulses. Turn the CV1 knob to the left."),
 "fr": ("Le VCA reste fermé, LVL1 à zéro, et l’ENVELOPE l’ouvre à chaque impulsion.", "Montez LVL1 : le son passe aussi entre les impulsions. Tournez le bouton CV1 vers la gauche."),
 "es": ("El VCA queda cerrado, con LVL1 en cero, y el ENVELOPE lo abre con cada pulso.", "Suba LVL1: el sonido pasa también entre los pulsos. Lleve el mando CV1 a la izquierda.")},
"CLOCK": {
 "pt": ("O padrão do CLOCK toca um DRUM: 5 batidas em 8 passos, com acentos.", "Mova FILL de 1 a 8 e gire ROT. Mude ACC-A e ouça os acentos mudarem de lugar."),
 "en": ("CLOCK’s pattern plays a DRUM: 5 hits over 8 steps, with accents.", "Move FILL from 1 to 8 and turn ROT. Change ACC-A and hear the accents move."),
 "fr": ("Le motif du CLOCK joue un DRUM : 5 frappes sur 8 pas, avec des accents.", "Faites aller FILL de 1 à 8 et tournez ROT. Changez ACC-A et écoutez les accents se déplacer."),
 "es": ("El patrón del CLOCK toca un DRUM: 5 golpes en 8 pasos, con acentos.", "Mueva FILL de 1 a 8 y gire ROT. Cambie ACC-A y escuche los acentos cambiar de lugar.")},
"SEQUENCE": {
 "pt": ("Oito passos viram uma frase afinada pelo QUANTIZER.", "Mexa em P1 a P8, desligue passos com G1 a G8 e troque MODE."),
 "en": ("Eight steps become a phrase tuned by QUANTIZER.", "Move P1 to P8, switch steps off with G1 to G8 and change MODE."),
 "fr": ("Huit pas deviennent une phrase accordée par le QUANTIZER.", "Bougez P1 à P8, coupez des pas avec G1 à G8 et changez MODE."),
 "es": ("Ocho pasos se vuelven una frase afinada por el QUANTIZER.", "Mueva P1 a P8, apague pasos con G1 a G8 y cambie MODE.")},
"QUANTIZER": {
 "pt": ("O TURING sorteia valores e o QUANTIZER os põe numa escala.", "Troque SCALE: a mesma sequência vira outra melodia. ROOT transpõe."),
 "en": ("TURING draws values at random and QUANTIZER places them in a scale.", "Change SCALE: the same sequence becomes another melody. ROOT transposes."),
 "fr": ("Le TURING tire des valeurs au sort et le QUANTIZER les place dans une gamme.", "Changez SCALE : la même suite devient une autre mélodie. ROOT transpose."),
 "es": ("El TURING sortea valores y el QUANTIZER los pone en una escala.", "Cambie SCALE: la misma secuencia se vuelve otra melodía. ROOT transporta.")},
"MIXER": {
 "pt": ("Um OSC à esquerda e uma STRING à direita, equilibrados pelo MIXER.", "Mova os PAN e use MUTE para ouvir cada voz sozinha. Depois gire MODO até Roda: as duas vozes passeiam em volta do lugar que o PAN marcou."),
 "en": ("An OSC on the left and a STRING on the right, balanced by MIXER.", "Move the PAN knobs and use MUTE to hear each voice alone. Then turn MODO to Roda: the two voices wander around the place their PAN marked."),
 "fr": ("Un OSC à gauche et une STRING à droite, équilibrés par le MIXER.", "Bougez les PAN et utilisez MUTE pour écouter chaque voix seule. Puis tournez MODO jusqu'à Roda : les deux voix se promènent autour de la place marquée par leur PAN."),
 "es": ("Un OSC a la izquierda y una STRING a la derecha, equilibrados por el MIXER.", "Mueva los PAN y use MUTE para oír cada voz sola. Luego gire MODO hasta Roda: las dos voces pasean alrededor del lugar que marcó su PAN.")},
"MASTER": {
 "pt": ("Um OSC passa pelo SWIRL, que separa os dois lados, e o MASTER abre a largura.", "Leve WIDTH de zero ao máximo. Ele age sobre a diferença entre os dois lados do som."),
 "en": ("An OSC goes through SWIRL, which separates the two sides, and MASTER opens the width.", "Take WIDTH from zero to maximum. It acts on the difference between the two sides of the sound."),
 "fr": ("Un OSC traverse le SWIRL, qui sépare les deux côtés, et le MASTER ouvre la largeur.", "Faites aller WIDTH de zéro au maximum. Il agit sur la différence entre les deux côtés du son."),
 "es": ("Un OSC pasa por el SWIRL, que separa los dos lados, y el MASTER abre el ancho.", "Lleve WIDTH de cero al máximo. Actúa sobre la diferencia entre los dos lados del sonido.")},
"NOISE": {
 "pt": ("O S&H do NOISE sorteia um valor a cada pulso do CLOCK, e o QUANTIZER o afina.", "Tire o cabo de TRIG: os saltos seguem o RATE do NOISE."),
 "en": ("NOISE’s S&H draws a value on every CLOCK pulse, and QUANTIZER tunes it.", "Unplug the TRIG cable: the jumps follow NOISE’s RATE."),
 "fr": ("Le S&H du NOISE tire une valeur à chaque impulsion du CLOCK, et le QUANTIZER l’accorde.", "Retirez le câble de TRIG : les sauts suivent le RATE du NOISE."),
 "es": ("El S&H del NOISE sortea un valor con cada pulso del CLOCK, y el QUANTIZER lo afina.", "Quite el cable de TRIG: los saltos siguen el RATE del NOISE.")},
"STRING": {
 "pt": ("Uma corda pinçada no ritmo do CLOCK toca a frase de uma SEQUENCE.", "Gire DECAY: das notas secas às que se emendam. Suba DAMP e a corda escurece. Com EXCIT baixo, mova POS."),
 "en": ("A string plucked in time with CLOCK plays the phrase of a SEQUENCE.", "Turn DECAY: from dry notes to notes that run together. Raise DAMP and the string darkens. With EXCIT low, move POS."),
 "fr": ("Une corde pincée au rythme du CLOCK joue la phrase d’une SEQUENCE.", "Tournez DECAY : des notes sèches à celles qui se fondent. Montez DAMP et la corde s’assombrit. Avec EXCIT bas, bougez POS."),
 "es": ("Una cuerda pulsada al ritmo del CLOCK toca la frase de una SEQUENCE.", "Gire DECAY: de las notas secas a las que se funden. Suba DAMP y la cuerda se oscurece. Con EXCIT bajo, mueva POS.")},
"DRUM": {
 "pt": ("Um bumbo marca o tempo do CLOCK.", "Suba TONE e SNAP e baixe DECAY: ele vira uma caixa. Tire o cabo de GATE e suba ROLL: um rufo."),
 "en": ("A kick drum keeps CLOCK’s time.", "Raise TONE and SNAP and lower DECAY: it becomes a snare. Unplug the GATE cable and raise ROLL: a drum roll."),
 "fr": ("Une grosse caisse marque le temps du CLOCK.", "Montez TONE et SNAP et baissez DECAY : elle devient une caisse claire. Retirez le câble de GATE et montez ROLL : un roulement."),
 "es": ("Un bombo marca el tiempo del CLOCK.", "Suba TONE y SNAP y baje DECAY: se vuelve una caja. Quite el cable de GATE y suba ROLL: un redoble.")},
"WAVETABLE": {
 "pt": ("Um FUNCTION lento percorre a tabela do WAVETABLE, e o timbre se move sozinho.", "Gire RATE do FUNCTION, depois WARP. Tire o cabo de POS e percorra a tabela à mão."),
 "en": ("A slow FUNCTION travels through WAVETABLE’s table, and the tone moves by itself.", "Turn RATE on FUNCTION, then WARP. Unplug the POS cable and travel through the table by hand."),
 "fr": ("Un FUNCTION lent parcourt la table du WAVETABLE, et le timbre bouge tout seul.", "Tournez RATE du FUNCTION, puis WARP. Retirez le câble de POS et parcourez la table à la main."),
 "es": ("Un FUNCTION lento recorre la tabla del WAVETABLE, y el timbre se mueve solo.", "Gire RATE del FUNCTION, después WARP. Quite el cable de POS y recorra la tabla a mano.")},
"LPG": {
 "pt": ("Cada batida do CLOCK abre o LPG, e o OSC vira uma linha de marimba.", "Gire RESP para encurtar ou alongar as notas. Leve MODE de um extremo ao outro."),
 "en": ("Each CLOCK hit opens LPG, and OSC becomes a marimba line.", "Turn RESP to shorten or lengthen the notes. Take MODE from one end to the other."),
 "fr": ("Chaque frappe du CLOCK ouvre le LPG, et l’OSC devient une ligne de marimba.", "Tournez RESP pour raccourcir ou allonger les notes. Faites aller MODE d’un extrême à l’autre."),
 "es": ("Cada golpe del CLOCK abre el LPG, y el OSC se vuelve una línea de marimba.", "Gire RESP para acortar o alargar las notas. Lleve MODE de un extremo al otro.")},
"LADDER": {
 "pt": ("Um baixo ácido: DIODO em 1, RESO e DRIVE altos, e o ENVELOPE abrindo o corte.", "Gire CUT enquanto toca. Leve DIODO a 0 e baixe COMP para ouvir o grave afundar."),
 "en": ("An acid bass: DIODO at 1, RESO and DRIVE high, and ENVELOPE opening the cutoff.", "Turn CUT while it plays. Take DIODO to 0 and lower COMP to hear the low end sink."),
 "fr": ("Une basse acide : DIODO à 1, RESO et DRIVE hauts, et l’ENVELOPE qui ouvre la coupure.", "Tournez CUT pendant que ça joue. Ramenez DIODO à 0 et baissez COMP pour entendre le grave s’enfoncer."),
 "es": ("Un bajo ácido: DIODO en 1, RESO y DRIVE altos, y el ENVELOPE abriendo el corte.", "Gire CUT mientras suena. Lleve DIODO a 0 y baje COMP para oír hundirse el grave.")},
"VCA4": {
 "pt": ("Um RESONATOR separa o som em três regiões, e cada uma sobe e desce no seu ritmo.", "Mova os LVL para equilibrar as regiões. Leve CV1 para a esquerda: ela passa a fazer o contrário."),
 "en": ("A RESONATOR splits the sound into three regions, and each rises and falls at its own pace.", "Move the LVL knobs to balance the regions. Turn CV1 to the left: its region now does the opposite."),
 "fr": ("Un RESONATOR sépare le son en trois régions, et chacune monte et descend à son rythme.", "Bougez les LVL pour équilibrer les régions. Tournez CV1 vers la gauche : sa région fait alors l’inverse."),
 "es": ("Un RESONATOR separa el sonido en tres regiones, y cada una sube y baja a su ritmo.", "Mueva los LVL para equilibrar las regiones. Lleve CV1 a la izquierda: su región pasa a hacer lo contrario.")},
"FUNCTION": {
 "pt": ("Um FUNCTION lento abre e fecha o filtro, sozinho.", "Suba RATE aos poucos: o movimento vira pulsação e depois timbre. Gire SLOPE."),
 "en": ("A slow FUNCTION opens and closes the filter by itself.", "Raise RATE little by little: the movement becomes a pulse and then a tone. Turn SLOPE."),
 "fr": ("Un FUNCTION lent ouvre et ferme le filtre, tout seul.", "Montez RATE peu à peu : le mouvement devient pulsation, puis timbre. Tournez SLOPE."),
 "es": ("Un FUNCTION lento abre y cierra el filtro, solo.", "Suba RATE poco a poco: el movimiento se vuelve pulsación y después timbre. Gire SLOPE.")},
"LOGIC": {
 "pt": ("Dois ritmos entram no LOGIC, e o DRUM toca quando só um deles está ligado (XOR).", "Passe o cabo de XOR para AND e depois para OR: os mesmos dois ritmos dão outros."),
 "en": ("Two rhythms go into LOGIC, and DRUM plays when only one of them is on (XOR).", "Move the cable from XOR to AND and then to OR: the same two rhythms give others."),
 "fr": ("Deux rythmes entrent dans le LOGIC, et le DRUM joue quand un seul est actif (XOR).", "Déplacez le câble de XOR à AND, puis à OR : les deux mêmes rythmes en donnent d’autres."),
 "es": ("Dos ritmos entran en el LOGIC, y el DRUM toca cuando solo uno está activo (XOR).", "Pase el cable de XOR a AND y después a OR: los mismos dos ritmos dan otros.")},
"TURING": {
 "pt": ("O TURING inventa a melodia, o QUANTIZER a afina e o PLS dá o ritmo.", "Com LOCK no meio a frase muda aos poucos. Quando gostar, leve LOCK ao máximo: ela fica."),
 "en": ("TURING invents the melody, QUANTIZER tunes it and PLS gives the rhythm.", "With LOCK in the middle the phrase changes little by little. When you like it, take LOCK to maximum: it stays."),
 "fr": ("Le TURING invente la mélodie, le QUANTIZER l’accorde et PLS donne le rythme.", "Avec LOCK au milieu, la phrase change peu à peu. Quand elle vous plaît, montez LOCK au maximum : elle reste."),
 "es": ("El TURING inventa la melodía, el QUANTIZER la afina y PLS da el ritmo.", "Con LOCK en el medio la frase cambia poco a poco. Cuando le guste, lleve LOCK al máximo: se queda.")},
"SPRING": {
 "pt": ("Um DRUM curto passa pela mola, com DRIP alto e DAMP baixo: o som de surf.", "Suba DAMP e o eco escurece. Gire TENS: as repetições da mola se aproximam ou se afastam."),
 "en": ("A short DRUM goes through the spring, with DRIP high and DAMP low: the surf sound.", "Raise DAMP and the echo darkens. Turn TENS: the spring’s repeats move closer together or farther apart."),
 "fr": ("Un DRUM court traverse le ressort, avec DRIP haut et DAMP bas : le son surf.", "Montez DAMP et l’écho s’assombrit. Tournez TENS : les répétitions du ressort se rapprochent ou s’éloignent."),
 "es": ("Un DRUM corto pasa por el muelle, con DRIP alto y DAMP bajo: el sonido surf.", "Suba DAMP y el eco se oscurece. Gire TENS: las repeticiones del muelle se acercan o se alejan.")},
"PLL": {
 "pt": ("Uma SEQUENCE move o OSC, e o PLL o persegue, um de cada lado.", "Mude RATIO para 2. Baixe LOCK: nas notas distantes ele se solta e bate contra o OSC."),
 "en": ("A SEQUENCE moves OSC, and PLL chases it, one on each side.", "Set RATIO to 2. Lower LOCK: on distant notes it lets go and beats against OSC."),
 "fr": ("Une SEQUENCE déplace l’OSC, et le PLL le poursuit, un de chaque côté.", "Mettez RATIO à 2. Baissez LOCK : sur les notes lointaines il lâche et bat contre l’OSC."),
 "es": ("Una SEQUENCE mueve el OSC, y el PLL lo persigue, uno a cada lado.", "Ponga RATIO en 2. Baje LOCK: en las notas lejanas se suelta y bate contra el OSC.")},
"ADDITIVE": {
 "pt": ("A cada pulso o ENVELOPE abre o TILT: o som começa brilhante e escurece, como uma corda tocada.", "Leve STRCH para a direita: vira sino. Mova ODD de um lado ao outro."),
 "en": ("On every pulse ENVELOPE opens TILT: the sound starts bright and darkens, like a plucked string.", "Move STRCH to the right: it becomes a bell. Move ODD from one side to the other."),
 "fr": ("À chaque impulsion, l’ENVELOPE ouvre TILT : le son commence brillant et s’assombrit, comme une corde jouée.", "Amenez STRCH vers la droite : il devient cloche. Faites aller ODD d’un côté à l’autre."),
 "es": ("Con cada pulso el ENVELOPE abre TILT: el sonido empieza brillante y se oscurece, como una cuerda tocada.", "Lleve STRCH a la derecha: se vuelve campana. Mueva ODD de un lado al otro.")},
"OPERATOR": {
 "pt": ("O ENVELOPE abre a modulação a cada nota: brilhante no ataque, suave no fim, como um piano elétrico.", "Suba INDEX. Troque RB por um valor quebrado: vira sino. Percorra ALGO."),
 "en": ("ENVELOPE opens the modulation on every note: bright on the attack, soft at the end, like an electric piano.", "Raise INDEX. Set RB to a fractional value: it becomes a bell. Go through ALGO."),
 "fr": ("L’ENVELOPE ouvre la modulation à chaque note : brillante à l’attaque, douce à la fin, comme un piano électrique.", "Montez INDEX. Donnez à RB une valeur fractionnaire : il devient cloche. Parcourez ALGO."),
 "es": ("El ENVELOPE abre la modulación en cada nota: brillante en el ataque, suave al final, como un piano eléctrico.", "Suba INDEX. Ponga en RB un valor fraccionario: se vuelve campana. Recorra ALGO.")},
"CHORD": {
 "pt": ("Um acorde de quatro vozes anda com uma SEQUENCE lenta, atrás de um FILTER.", "Gire CHORD e ouça os formatos. Suba DTUNE: as vozes se alargam. Mexa no VLEAD."),
 "en": ("A four-voice chord walks with a slow SEQUENCE, behind a FILTER.", "Turn CHORD and hear the shapes. Raise DTUNE: the voices widen. Play with VLEAD."),
 "fr": ("Un accord à quatre voix avance avec une SEQUENCE lente, derrière un FILTER.", "Tournez CHORD et écoutez les formes. Montez DTUNE : les voix s’élargissent. Jouez avec VLEAD."),
 "es": ("Un acorde de cuatro voces anda con una SEQUENCE lenta, detrás de un FILTER.", "Gire CHORD y escuche las formas. Suba DTUNE: las voces se ensanchan. Mueva VLEAD.")},
"PULSAR": {
 "pt": ("Um trem de pulsos na mesma nota, com o timbre movido por um FUNCTION lento, aberto em estéreo.", "Baixe FREQ até ouvir pulso a pulso, depois suba MASK e JITR: uma chuva."),
 "en": ("A train of pulses on one note, its tone moved by a slow FUNCTION, open in stereo.", "Lower FREQ until you hear each pulse, then raise MASK and JITR: rain."),
 "fr": ("Un train d’impulsions sur une même note, au timbre déplacé par un FUNCTION lent, ouvert en stéréo.", "Baissez FREQ jusqu’à entendre chaque impulsion, puis montez MASK et JITR : une pluie."),
 "es": ("Un tren de pulsos en la misma nota, con el timbre movido por un FUNCTION lento, abierto en estéreo.", "Baje FREQ hasta oír cada pulso, después suba MASK y JITR: una lluvia.")},
"WASP": {
 "pt": ("Um baixo ácido: o ENVELOPE abre o WASP a cada pulso, com RESO e DRIVE altos.", "Gire CUT e GRIT. Leve MODE de um extremo ao outro."),
 "en": ("An acid bass: ENVELOPE opens WASP on every pulse, with RESO and DRIVE high.", "Turn CUT and GRIT. Take MODE from one end to the other."),
 "fr": ("Une basse acide : l’ENVELOPE ouvre le WASP à chaque impulsion, avec RESO et DRIVE hauts.", "Tournez CUT et GRIT. Faites aller MODE d’un extrême à l’autre."),
 "es": ("Un bajo ácido: el ENVELOPE abre el WASP con cada pulso, con RESO y DRIVE altos.", "Gire CUT y GRIT. Lleve MODE de un extremo al otro.")},
"RESONATOR": {
 "pt": ("O CLOCK golpeia um corpo afinado, que toca a frase de uma SEQUENCE: uma marimba.", "Gire STRC: a marimba vira sino. Suba DECAY e as notas se prolongam."),
 "en": ("CLOCK strikes a tuned body, which plays the phrase of a SEQUENCE: a marimba.", "Turn STRC: the marimba becomes a bell. Raise DECAY and the notes ring longer."),
 "fr": ("Le CLOCK frappe un corps accordé, qui joue la phrase d’une SEQUENCE : un marimba.", "Tournez STRC : le marimba devient cloche. Montez DECAY et les notes se prolongent."),
 "es": ("El CLOCK golpea un cuerpo afinado, que toca la frase de una SEQUENCE: una marimba.", "Gire STRC: la marimba se vuelve campana. Suba DECAY y las notas se prolongan.")},
"SHAPE": {
 "pt": ("Um seno dobrado pelo SHAPE, e um FUNCTION lento abre e fecha a dobra.", "Suba FOLD. Mova SYM para um lado: fica anasalado. Suba TEAR: cada ciclo rasga diferente."),
 "en": ("A sine folded by SHAPE, and a slow FUNCTION opens and closes the fold.", "Raise FOLD. Move SYM to one side: it turns nasal. Raise TEAR: each cycle tears differently."),
 "fr": ("Un sinus plié par le SHAPE, et un FUNCTION lent ouvre et ferme le pli.", "Montez FOLD. Déplacez SYM d’un côté : le son devient nasal. Montez TEAR : chaque cycle se déchire autrement."),
 "es": ("Un seno plegado por el SHAPE, y un FUNCTION lento abre y cierra el pliegue.", "Suba FOLD. Mueva SYM hacia un lado: se vuelve nasal. Suba TEAR: cada ciclo se rasga distinto.")},
"CHAOS": {
 "pt": ("O CHAOS move o corte do filtro: fica um tempo numa região e salta para outra.", "Baixe DRIVE ou suba DAMP: os saltos rareiam. Troque MODO."),
 "en": ("CHAOS moves the filter’s cutoff: it stays in one region for a while and jumps to another.", "Lower DRIVE or raise DAMP: the jumps become rarer. Change MODO."),
 "fr": ("Le CHAOS déplace la coupure du filtre : il reste un temps dans une région et saute à une autre.", "Baissez DRIVE ou montez DAMP : les sauts se raréfient. Changez MODO."),
 "es": ("El CHAOS mueve el corte del filtro: se queda un tiempo en una región y salta a otra.", "Baje DRIVE o suba DAMP: los saltos se hacen más raros. Cambie MODO.")},
"ARP": {
 "pt": ("Um acorde aberto em três oitavas vira uma linha, com alguns silêncios.", "Gire MODE: o mesmo acorde, outros desenhos. Troque CHORD e suba SKIP."),
 "en": ("A chord spread over three octaves becomes a line, with some silences.", "Turn MODE: the same chord, other shapes. Change CHORD and raise SKIP."),
 "fr": ("Un accord ouvert sur trois octaves devient une ligne, avec quelques silences.", "Tournez MODE : le même accord, d’autres dessins. Changez CHORD et montez SKIP."),
 "es": ("Un acorde abierto en tres octavas se vuelve una línea, con algunos silencios.", "Gire MODE: el mismo acorde, otros dibujos. Cambie CHORD y suba SKIP.")},
"SWARM": {
 "pt": ("Quatro sons tocam nos pulsos do SWARM, cada um no seu andamento.", "Suba COHES devagar: o cardume se forma, e os quatro passam a bater juntos."),
 "en": ("Four sounds play on SWARM’s pulses, each at its own tempo.", "Raise COHES slowly: the school forms, and the four begin to beat together."),
 "fr": ("Quatre sons jouent sur les impulsions du SWARM, chacun à son tempo.", "Montez COHES lentement : le banc se forme, et les quatre se mettent à battre ensemble."),
 "es": ("Cuatro sonidos tocan en los pulsos del SWARM, cada uno a su tempo.", "Suba COHES despacio: el cardumen se forma, y los cuatro pasan a batir juntos.")},
"SWIRL": {
 "pt": ("Um acorde passa pelo SWIRL em chorus e se abre no estéreo.", "Troque TYPE. Em flanger, suba FBK e baixe RATE: um varrido metálico. Leve SPRD a zero."),
 "en": ("A chord goes through SWIRL as a chorus and opens in stereo.", "Change TYPE. As a flanger, raise FBK and lower RATE: a metallic sweep. Take SPRD to zero."),
 "fr": ("Un accord traverse le SWIRL en chorus et s’ouvre en stéréo.", "Changez TYPE. En flanger, montez FBK et baissez RATE : un balayage métallique. Ramenez SPRD à zéro."),
 "es": ("Un acorde pasa por el SWIRL en chorus y se abre en estéreo.", "Cambie TYPE. En flanger, suba FBK y baje RATE: un barrido metálico. Lleve SPRD a cero.")},
"HALL": {
 "pt": ("Um acorde curto a cada pulso, numa sala grande.", "Suba DECAY e DAMP. Gire SIZE e PRE: o espaço muda de tamanho."),
 "en": ("A short chord on every pulse, in a large room.", "Raise DECAY and DAMP. Turn SIZE and PRE: the space changes size."),
 "fr": ("Un accord court à chaque impulsion, dans une grande salle.", "Montez DECAY et DAMP. Tournez SIZE et PRE : l’espace change de taille."),
 "es": ("Un acorde corto con cada pulso, en una sala grande.", "Suba DECAY y DAMP. Gire SIZE y PRE: el espacio cambia de tamaño.")},
"TAPE": {
 "pt": ("Uma melodia passa pela fita, lenta e gasta.", "Suba WOW e FLUT: a fita balança. Suba WEAR: as falhas aparecem. Mude SPEED."),
 "en": ("A melody goes through the tape, slow and worn.", "Raise WOW and FLUT: the tape wavers. Raise WEAR: dropouts appear. Change SPEED."),
 "fr": ("Une mélodie passe par la bande, lente et usée.", "Montez WOW et FLUT : la bande tangue. Montez WEAR : les pertes apparaissent. Changez SPEED."),
 "es": ("Una melodía pasa por la cinta, lenta y gastada.", "Suba WOW y FLUT: la cinta se balancea. Suba WEAR: aparecen los fallos. Cambie SPEED.")},
"VOCODER": {
 "pt": ("Cada batida de um DRUM abre o acorde no seu próprio timbre.", "Suba REL: as batidas se emendam. Gire SHIFT e BANDS."),
 "en": ("Each hit of a DRUM opens the chord in its own tone.", "Raise REL: the hits run together. Turn SHIFT and BANDS."),
 "fr": ("Chaque frappe d’un DRUM ouvre l’accord dans son propre timbre.", "Montez REL : les frappes se fondent. Tournez SHIFT et BANDS."),
 "es": ("Cada golpe de un DRUM abre el acorde en su propio timbre.", "Suba REL: los golpes se funden. Gire SHIFT y BANDS.")},
"FORMANT": {
 "pt": ("Um acorde canta vogais, movido por um FUNCTION lento.", "Tire o cabo de VOW e gire VOWEL à mão. Suba RES e gire SHIFT."),
 "en": ("A chord sings vowels, moved by a slow FUNCTION.", "Unplug the VOW cable and turn VOWEL by hand. Raise RES and turn SHIFT."),
 "fr": ("Un accord chante des voyelles, déplacé par un FUNCTION lent.", "Retirez le câble de VOW et tournez VOWEL à la main. Montez RES et tournez SHIFT."),
 "es": ("Un acorde canta vocales, movido por un FUNCTION lento.", "Quite el cable de VOW y gire VOWEL a mano. Suba RES y gire SHIFT.")},
"DYNAMICS": {
 "pt": ("O acorde abaixa a cada bumbo e volta: a respiração do sidechain.", "Mude REL e RATIO. Suba BRTH."),
 "en": ("The chord ducks on every kick and returns: the breathing of a sidechain.", "Change REL and RATIO. Raise BRTH."),
 "fr": ("L’accord baisse à chaque grosse caisse et revient : la respiration du sidechain.", "Changez REL et RATIO. Montez BRTH."),
 "es": ("El acorde baja con cada bombo y vuelve: la respiración del sidechain.", "Cambie REL y RATIO. Suba BRTH.")},
"CRUSH": {
 "pt": ("Uma melodia em escada e poucos degraus, com falhas.", "Baixe RATE e BITS. Suba GLTCH, depois WRAP com DRIVE alto."),
 "en": ("A stepped melody with few levels, and glitches.", "Lower RATE and BITS. Raise GLTCH, then WRAP with DRIVE high."),
 "fr": ("Une mélodie en escalier, avec peu de niveaux et des ratés.", "Baissez RATE et BITS. Montez GLTCH, puis WRAP avec DRIVE haut."),
 "es": ("Una melodía en escalera, con pocos niveles y fallos.", "Baje RATE y BITS. Suba GLTCH, después WRAP con DRIVE alto.")},
"POLYGON": {
 "pt": ("Três contra quatro: G1 num DRUM, G2 numa STRING, e os encontros num RESONATOR.", "Ponha N2 em 5. Gire F2: os encontros somem e voltam."),
 "en": ("Three against four: G1 on a DRUM, G2 on a STRING, and the meetings on a RESONATOR.", "Set N2 to 5. Turn F2: the meetings vanish and return."),
 "fr": ("Trois contre quatre : G1 sur un DRUM, G2 sur une STRING, et les rencontres sur un RESONATOR.", "Mettez N2 à 5. Tournez F2 : les rencontres disparaissent et reviennent."),
 "es": ("Tres contra cuatro: G1 en un DRUM, G2 en una STRING, y los encuentros en un RESONATOR.", "Ponga N2 en 5. Gire F2: los encuentros desaparecen y vuelven.")},
"SH": {
 "pt": ("Cada pulso do CLOCK sorteia uma nota e um timbre.", "Gire CORR: num lado, notas agudas vêm escuras; no outro, brilhantes. Suba SLW1."),
 "en": ("Each CLOCK pulse draws a note and a tone.", "Turn CORR: on one side, high notes come dark; on the other, bright. Raise SLW1."),
 "fr": ("Chaque impulsion du CLOCK tire une note et un timbre.", "Tournez CORR : d’un côté, les notes aiguës viennent sombres ; de l’autre, brillantes. Montez SLW1."),
 "es": ("Cada pulso del CLOCK sortea una nota y un timbre.", "Gire CORR: de un lado, las notas agudas salen oscuras; del otro, brillantes. Suba SLW1.")},
"RUNGLER": {
 "pt": ("Os degraus do RUNGLER, afinados pelo QUANTIZER, viram uma melodia que pensa sozinha.", "Suba LOOP até o fim: o padrão se prende. Baixe um pouco e ele muda. Suba MODA e MODB."),
 "en": ("RUNGLER’s steps, tuned by QUANTIZER, become a melody that thinks for itself.", "Raise LOOP all the way: the pattern locks. Lower it a little and it changes. Raise MODA and MODB."),
 "fr": ("Les marches du RUNGLER, accordées par le QUANTIZER, deviennent une mélodie qui pense toute seule.", "Montez LOOP à fond : le motif se fige. Baissez un peu et il change. Montez MODA et MODB."),
 "es": ("Los escalones del RUNGLER, afinados por el QUANTIZER, se vuelven una melodía que piensa sola.", "Suba LOOP hasta el final: el patrón se fija. Baje un poco y cambia. Suba MODA y MODB.")},
"MATTER": {
 "pt": ("O CLOCK golpeia um objeto afinado, que toca a frase de uma SEQUENCE.", "Gire STRC de corda a sino. Suba DAMP: os golpes se emendam. Mova POS até o meio."),
 "en": ("CLOCK strikes a tuned object, which plays the phrase of a SEQUENCE.", "Turn STRC from string to bell. Raise DAMP: the strikes run together. Move POS to the middle."),
 "fr": ("Le CLOCK frappe un objet accordé, qui joue la phrase d’une SEQUENCE.", "Tournez STRC de la corde à la cloche. Montez DAMP : les coups se fondent. Déplacez POS jusqu’au milieu."),
 "es": ("El CLOCK golpea un objeto afinado, que toca la frase de una SEQUENCE.", "Gire STRC de cuerda a campana. Suba DAMP: los golpes se funden. Mueva POS hasta el medio.")},
"GENDYN": {
 "pt": ("Uma onda que se redesenha a cada ciclo toca a frase de uma SEQUENCE.", "Suba BAND e AMP: a massa de ruído de Xenakis. Mude PTS."),
 "en": ("A wave that redraws itself on every cycle plays the phrase of a SEQUENCE.", "Raise BAND and AMP: Xenakis’s mass of noise. Change PTS."),
 "fr": ("Une onde qui se redessine à chaque cycle joue la phrase d’une SEQUENCE.", "Montez BAND et AMP : la masse de bruit de Xenakis. Changez PTS."),
 "es": ("Una onda que se redibuja en cada ciclo toca la frase de una SEQUENCE.", "Suba BAND y AMP: la masa de ruido de Xenakis. Cambie PTS.")},
"SPECTRA": {
 "pt": ("Um acorde é refeito em tons puros, aberto no estéreo.", "Baixe VOICE: vira um esboço. Suba BLUR e gire STRCH."),
 "en": ("A chord is rebuilt from pure tones, open in stereo.", "Lower VOICE: it becomes a sketch. Raise BLUR and turn STRCH."),
 "fr": ("Un accord est refait en sons purs, ouvert en stéréo.", "Baissez VOICE : il devient une esquisse. Montez BLUR et tournez STRCH."),
 "es": ("Un acorde se rehace en tonos puros, abierto en estéreo.", "Baje VOICE: se vuelve un esbozo. Suba BLUR y gire STRCH.")},
"PARAMETRIC": {
 "pt": ("Um objeto golpeado passa pelo equalizador, e um FUNCTION lento desloca as faixas.", "Na faixa 3, suba Q e mova FREQ: você encontra as ressonâncias. Tire o cabo de SWP."),
 "en": ("A struck object goes through the equaliser, and a slow FUNCTION shifts the bands.", "On band 3, raise Q and move FREQ: you find the resonances. Unplug the SWP cable."),
 "fr": ("Un objet frappé traverse l’égaliseur, et un FUNCTION lent déplace les bandes.", "Sur la bande 3, montez Q et déplacez FREQ : vous trouvez les résonances. Retirez le câble de SWP."),
 "es": ("Un objeto golpeado pasa por el ecualizador, y un FUNCTION lento desplaza las bandas.", "En la banda 3, suba Q y mueva FREQ: encuentra las resonancias. Quite el cable de SWP.")},
"GLIDE": {
 "pt": ("As notas de uma SEQUENCE escorregam umas nas outras.", "Gire TIME e CURVE. Leve FALL para um lado: a descida muda de velocidade."),
 "en": ("The notes of a SEQUENCE slide into one another.", "Turn TIME and CURVE. Move FALL to one side: the descent changes speed."),
 "fr": ("Les notes d’une SEQUENCE glissent les unes dans les autres.", "Tournez TIME et CURVE. Amenez FALL d’un côté : la descente change de vitesse."),
 "es": ("Las notas de una SEQUENCE se deslizan unas en otras.", "Gire TIME y CURVE. Lleve FALL hacia un lado: la bajada cambia de velocidad.")},
"EPICYCLE": {
 "pt": ("A ponta de três círculos move o filtro e o lugar do som.", "Suba CIRC, troque MODO e suba DESV: a figura deixa de se fechar."),
 "en": ("The tip of three circles moves the filter and the place of the sound.", "Raise CIRC, change MODO and raise DESV: the figure no longer closes."),
 "fr": ("La pointe de trois cercles déplace le filtre et la place du son.", "Montez CIRC, changez MODO et montez DESV : la figure ne se referme plus."),
 "es": ("La punta de tres círculos mueve el filtro y el lugar del sonido.", "Suba CIRC, cambie MODO y suba DESV: la figura deja de cerrarse.")},
"ORBIT": {
 "pt": ("A posição de um planeta vira melodia; as conjunções e o periélio viram golpes.", "Suba MASS: as órbitas se desfazem. Mude RATIO e SPEED."),
 "en": ("A planet’s position becomes melody; conjunctions and perihelion become strikes.", "Raise MASS: the orbits come apart. Change RATIO and SPEED."),
 "fr": ("La position d’une planète devient mélodie ; les conjonctions et le périhélie deviennent des coups.", "Montez MASS : les orbites se défont. Changez RATIO et SPEED."),
 "es": ("La posición de un planeta se vuelve melodía; las conjunciones y el perihelio se vuelven golpes.", "Suba MASS: las órbitas se deshacen. Cambie RATIO y SPEED.")},
"PENDULUM": {
 "pt": ("Um pêndulo duplo escolhe as notas, e cada passagem pelo centro toca uma.", "Gire SPEED e RATIO. Mude ENRGY: vale a partir do próximo empurrão."),
 "en": ("A double pendulum chooses the notes, and each pass through the centre plays one.", "Turn SPEED and RATIO. Change ENRGY: it takes effect at the next push."),
 "fr": ("Un double pendule choisit les notes, et chaque passage par le centre en joue une.", "Tournez SPEED et RATIO. Changez ENRGY : il agit à partir de la poussée suivante."),
 "es": ("Un péndulo doble elige las notas, y cada paso por el centro toca una.", "Gire SPEED y RATIO. Cambie ENRGY: actúa a partir del próximo empujón.")},
"BOUNCE": {
 "pt": ("Duas bolas quicam num DRUM, e a altura de uma delas vira melodia.", "Mude GRAV e ELAST: os quiques aceleram ou duram. Suba BALLS para 3."),
 "en": ("Two balls bounce on a DRUM, and the height of one becomes melody.", "Change GRAV and ELAST: the bounces speed up or last. Raise BALLS to 3."),
 "fr": ("Deux balles rebondissent sur un DRUM, et la hauteur de l’une devient mélodie.", "Changez GRAV et ELAST : les rebonds accélèrent ou durent. Montez BALLS à 3."),
 "es": ("Dos bolas rebotan en un DRUM, y la altura de una se vuelve melodía.", "Cambie GRAV y ELAST: los rebotes se aceleran o duran. Suba BALLS a 3.")},
}
ROTULOS = {
 "pt": dict(exemplo="Patch de exemplo", ouvir="Ouvir no navegador →", baixar="Baixar o patch (.rmp)", abrir="O arquivo abre no aplicativo e na página, pelo botão ABRIR.", todos="Todos os módulos", pagina="Página do módulo, com patch para ouvir →", ganho="GAIN do cabo em %s", desc="O módulo %s do Rasgo Modular: o que faz, os controles, os dados técnicos e um patch de exemplo para ouvir no navegador."),
 "en": dict(exemplo="Example patch", ouvir="Listen in the browser →", baixar="Download the patch (.rmp)", abrir="The file opens in the application and the page, with the OPEN button.", todos="All modules", pagina="Module page, with a patch to listen to →", ganho="cable GAIN at %s", desc="Rasgo Modular’s %s module: what it does, its controls, technical data and an example patch to listen to in the browser."),
 "fr": dict(exemplo="Patch d’exemple", ouvir="Écouter dans le navigateur →", baixar="Télécharger le patch (.rmp)", abrir="Le fichier s’ouvre dans l’application et la page, avec le bouton OUVRIR.", todos="Tous les modules", pagina="Page du module, avec un patch à écouter →", ganho="GAIN du câble à %s", desc="Le module %s de Rasgo Modular : ce qu’il fait, ses commandes, ses données techniques et un patch d’exemple à écouter dans le navigateur."),
 "es": dict(exemplo="Patch de ejemplo", ouvir="Escuchar en el navegador →", baixar="Descargar el patch (.rmp)", abrir="El archivo se abre en la aplicación y en la página, con el botón ABRIR.", todos="Todos los módulos", pagina="Página del módulo, con un patch para escuchar →", ganho="GAIN del cable en %s", desc="El módulo %s de Rasgo Modular: qué hace, sus controles, sus datos técnicos y un patch de ejemplo para escuchar en el navegador."),
}
