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
 "pt": ("Um OSC à esquerda e uma STRING à direita, equilibrados pelo MIXER.", "Mova os PAN e use MUTE para ouvir cada voz sozinha."),
 "en": ("An OSC on the left and a STRING on the right, balanced by MIXER.", "Move the PAN knobs and use MUTE to hear each voice alone."),
 "fr": ("Un OSC à gauche et une STRING à droite, équilibrés par le MIXER.", "Bougez les PAN et utilisez MUTE pour écouter chaque voix seule."),
 "es": ("Un OSC a la izquierda y una STRING a la derecha, equilibrados por el MIXER.", "Mueva los PAN y use MUTE para oír cada voz sola.")},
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
}
ROTULOS = {
 "pt": dict(exemplo="Patch de exemplo", ouvir="Ouvir no navegador →", baixar="Baixar o patch (.rmp)", abrir="O arquivo abre no aplicativo e na página, pelo botão ABRIR.", todos="Todos os módulos", pagina="Página do módulo, com patch para ouvir →", ganho="GAIN do cabo em %s", desc="O módulo %s do Rasgo Modular: o que faz, os controles, os dados técnicos e um patch de exemplo para ouvir no navegador."),
 "en": dict(exemplo="Example patch", ouvir="Listen in the browser →", baixar="Download the patch (.rmp)", abrir="The file opens in the application and the page, with the OPEN button.", todos="All modules", pagina="Module page, with a patch to listen to →", ganho="cable GAIN at %s", desc="Rasgo Modular’s %s module: what it does, its controls, technical data and an example patch to listen to in the browser."),
 "fr": dict(exemplo="Patch d’exemple", ouvir="Écouter dans le navigateur →", baixar="Télécharger le patch (.rmp)", abrir="Le fichier s’ouvre dans l’application et la page, avec le bouton OUVRIR.", todos="Tous les modules", pagina="Page du module, avec un patch à écouter →", ganho="GAIN du câble à %s", desc="Le module %s de Rasgo Modular : ce qu’il fait, ses commandes, ses données techniques et un patch d’exemple à écouter dans le navigateur."),
 "es": dict(exemplo="Patch de ejemplo", ouvir="Escuchar en el navegador →", baixar="Descargar el patch (.rmp)", abrir="El archivo se abre en la aplicación y en la página, con el botón ABRIR.", todos="Todos los módulos", pagina="Página del módulo, con un patch para escuchar →", ganho="GAIN del cable en %s", desc="El módulo %s de Rasgo Modular: qué hace, sus controles, sus datos técnicos y un patch de ejemplo para escuchar en el navegador."),
}
