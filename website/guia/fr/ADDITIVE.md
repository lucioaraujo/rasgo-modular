## O que é
ADDITIVE construit le son en additionnant 64 sinus, chacun à une fréquence différente. Ces sinus s'appellent des partiels : ensemble, ils forment le timbre. Au lieu de partir d'un son riche et de le couper, comme le fait un filtre, vous décidez ici de la force de chaque partiel. C'est ainsi qu'on obtient orgues, cloches, vibraphones et nappes.

## Como pensar nele
Les quatre boutons centraux modèlent tout le spectre d'un coup, sans que vous ayez à toucher 64 réglages. TILT règle la brillance, ODD équilibre partiels pairs et impairs, STRCH désaccorde les partiels entre eux pour sonner comme du métal ou du verre, et COMB creuse des vallées dans le spectre. Tous acceptent une modulation : une enveloppe sur TILT fait s'ouvrir la brillance de chaque note à l'attaque, comme sur un instrument acoustique.

## Controles
- FREQ : la fondamentale, de 8 à 8000 Hz.
- FINE : l'accord fin, jusqu'à un demi-ton de chaque côté.
- TILT : la brillance. Vers la gauche, seuls les partiels graves sonnent et le timbre est sombre ; vers la droite, tous sonnent fort.
- ODD : l'équilibre entre partiels. Au milieu, la série complète ; à droite, seulement les impairs, avec le son creux d'une clarinette ; à gauche, seulement les pairs, plus nasillard.
- STRCH : étire ou resserre l'écart entre les partiels. Au milieu, le son est juste ; de chaque côté, il devient cloche, métal ou quelque chose d'indéfini.
- COMB : creuse des vallées régulières dans le spectre, comme un filtre en peigne. À zéro, rien ne change.
- FM : à quel point le signal sur l'entrée FM fait bouger la hauteur.
- DRIFT : fait se désaccorder et respirer un peu chaque partiel, lentement. À zéro, le son est parfaitement stable.
- TENS : la tension sur le faisceau de partiels. Chacun des 64 partiels est une fibre avec sa propre résistance ; sous tension, les fibres cèdent une à une, parfois en avalanche, et le timbre se vide. La rupture est définitive, jusqu'à une impulsion sur RST.
Entrées : 1V/O pour la hauteur, TILT et STRCH pour moduler ces deux réglages, et FM.
L'entrée TENS ajoute de la tension par CV, RST restaure le faisceau, la sortie RSG pulse à chaque fibre rompue et INT indique la part du faisceau encore intacte.

## Experimente
1. Branchez OUT sur une entrée du MIXER, TILT au milieu. Vous entendez une note douce.
2. Montez TILT aux trois quarts environ et amenez STRCH lentement vers la droite. La note juste devient une cloche.
3. Ramenez STRCH au milieu et faites aller ODD d'un côté à l'autre. Le timbre passe de nasillard à creux.
4. Branchez la sortie ENV d'un ENVELOPE sur l'entrée TILT, et la sortie CLK du CLOCK sur l'entrée GATE de l'ENVELOPE. À chaque impulsion, le son commence brillant et s'assombrit, comme une corde pincée.
