#pragma once

// Tradução dos verbetes de WIDGET do LEARN, por LOTES.
//
// ATENÇÃO (2/12/2026): nasceu gerado por `tools/traducao/gerar.py`, mas os
// JSON de `tools/traducao/` pararam na v0.1.3 (806 verbetes por língua) e
// este arquivo foi sendo editado à mão desde então (1473). NÃO rode o
// gerador: ele apagaria centenas de traduções. Este arquivo é a fonte.
//
// ---- por que por lotes -------------------------------------------------
//
// Sao 803 verbetes, 986 campos preenchidos, 73.203 caracteres — ~220.000
// nos tres idiomas. Traduzir tudo de uma vez produziria uma mudanca
// impossivel de revisar e facil de abandonar pela metade. Por FAMILIA de
// modulos, cada lote e verificavel, commitavel, e o medidor
// (`rasgo_modular_learn_coverage`) mostra exatamente o que falta.
//
// ---- regras do lote ----------------------------------------------------
//
// 1. quando um verbete e traduzido, TODOS os campos preenchidos no
//    portugues vao juntos. A queda e por VERBETE, nao por campo: traduzir
//    so o `quick` daria uma caixa com duas linguas dentro, pior que uma
//    caixa numa lingua so;
// 2. nomes de modulo, siglas, rotulos de knob e unidades ficam como estao
//    (OSC, VCA, 1 V/oct, TORQ, S&H) — sao o vocabulario do modular em
//    qualquer idioma, e traduzi-los esconde o que o painel mostra;
// 3. a mao, nao por maquina. O conteudo descreve comportamento real de
//    cada parametro naquele modulo; traducao automatica produz texto que
//    PARECE explicacao sem ser, e num instrumento didatico isso e pior
//    que nao ter texto.

#include "panel/LearnCatalog.hpp"

namespace rasgo::panel::detail {

// Uma função por lote de até 40 verbetes (2/12/2026): numa função só, o
// compilador da página (wasm, sem otimização) passava de 6 GB de memória.
// // ---- familia DECISION (72 verbetes) ----, En
inline void lote001() {
    LearnTable& t = learnTableEnMutable();
    t["QUANTIZER"]["scale"] = LearnEntry{"Musical scale (12 curated tables — chromatic, major, modes, pentatonics, whole tone, octave). With a cable on the SCL input, the cable takes over. The 13th, SIEVE, is drawn by the M1/R1/M2/R2 knobs. The 14th is the BANK: Trioio’s 2576 scales, each with its source cited — click the display to choose.", "", ""};
    t["QUANTIZER"]["root"] = LearnEntry{"Tonic of the scale (0=C ... 11=B). With a cable on the ROOT input, the cable takes over.", "", ""};
    t["QUANTIZER"]["range"] = LearnEntry{"How many octaves the input CV covers before quantising.", "", ""};
    t["QUANTIZER"]["glide"] = LearnEntry{"Portamento time between one quantised note and the next.", "", ""};
    t["QUANTIZER"]["tuning"] = LearnEntry{"Tuning: 12-EDO (the usual temperament) · Just (pure 5-limit ratios) · Pythagorean (pure fifths) · ¼-comma meantone — these three measured from the tonic, so they follow HARMONY and KEY — · 19-EDO · 31-EDO (another grid of notes).", "", ""};
    t["QUANTIZER"]["sieve_m1"] = LearnEntry{"SIEVE: the 1st modulus (2–13). Notes n ≡ R1 (mod M1), counted from the tonic, are allowed. With a modulus that does not divide 12 the scale does not repeat at the octave.", "", ""};
    t["QUANTIZER"]["sieve_r1"] = LearnEntry{"SIEVE: the 1st residue — where the 1st sieve starts.", "", ""};
    t["QUANTIZER"]["sieve_m2"] = LearnEntry{"SIEVE: the 2nd modulus (2–13).", "", ""};
    t["QUANTIZER"]["sieve_r2"] = LearnEntry{"SIEVE: the 2nd residue.", "", ""};
    t["QUANTIZER"]["sieve_and"] = LearnEntry{"SIEVE: off = union (notes of one OR the other sieve); on = intersection (only those of both — rare scales). An empty intersection falls back to the union.", "", ""};
    t["QUANTIZER"]["hysteresis"] = LearnEntry{"Dead zone before changing degree — avoids flickering between two neighbouring degrees with unstable CV.", "", ""};
    t["QUANTIZER"]["in:cv"] = LearnEntry{"Continuous CV to quantise.", "", ""};
    t["QUANTIZER"]["in:transpose"] = LearnEntry{"1 V/oct CV that adds before quantising — transposes the whole scale.", "", ""};
    t["QUANTIZER"]["in:trigger"] = LearnEntry{"Sample & hold — present, the note only updates on the pulse (that is how TURING/DECISION become melody).", "", ""};
    t["QUANTIZER"]["in:root_cv"] = LearnEntry{"Root by cable (semitone/12), replacing the ROOT knob — plug the ROOT output of HARMONY here.", "", ""};
    t["QUANTIZER"]["in:scale_cv"] = LearnEntry{"Scale by cable (index/11), replacing the SCALE knob — plug the SCALE output of HARMONY here.", "", ""};
    t["QUANTIZER"]["out:pitch"] = LearnEntry{"Quantised CV, in 1 V/oct — ready to feed OSC.pitch.", "", ""};
    t["QUANTIZER"]["out:gate"] = LearnEntry{"Short pulse (~5 ms) every time the note really changes.", "", ""};
    t["QUANTIZER"]["out:semitone"] = LearnEntry{"The same note, normalised to ±1 instead of octaves — useful as a control CV.", "", ""};
    t["HARMONY"]["movement"] = LearnEntry{"Harmonic movement technique: Coltrane / tritone substitution+ii-V / chromatic mediant / modal interchange / modal jazz / backdoor ii-V / NEO-RIEMANN (P, L, R: each step moves a single note of the triad).", "Each technique has its own root-interval pattern — Coltrane is always +4 st (a cycle of 3), backdoor always +2 st, modal jazz almost always standing still.", "Compare MOVE=Coltrane (moves fast, cyclic) with MOVE=modal jazz (stands still, takes a rare step)."};
    t["HARMONY"]["rate"] = LearnEntry{"Internal clock, used only if ADV is free.", "", ""};
    t["HARMONY"]["root_start"] = LearnEntry{"Root note at reset/start (0=C ... 11=B).", "", ""};
    t["HARMONY"]["scale_lo"] = LearnEntry{"Lowest scale index that can be drawn on a change.", "", ""};
    t["HARMONY"]["scale_hi"] = LearnEntry{"Highest scale index that can be drawn on a change.", "", ""};
    t["HARMONY"]["nr_cycle"] = LearnEntry{"NEO-RIEMANN only: the path through the triads — 0 free walk (never undoes the step), 1 hexatonic (P L…: closes in 6), 2 octatonic (P R…: closes in 8), 3 LR (the walking fifths).", "", ""};
    t["HARMONY"]["out:op"] = LearnEntry{"Which transformation happened at the last NEO-RIEMANN advance: P = ⅓, L = ⅔, R = 1. For the patch to react to each kind of motion.", "", ""};
    t["HARMONY"]["hold"] = LearnEntry{"Probability of SKIPPING a scheduled change, keeping the current tonal centre.", "", ""};
    t["HARMONY"]["in:advance"] = LearnEntry{"Trigger — moves on to the next tonal centre on the rising edge; present, it replaces RATE.", "", ""};
    t["HARMONY"]["in:reset"] = LearnEntry{"Back to the initial ROOT/scale.", "", ""};
    t["HARMONY"]["out:root"] = LearnEntry{"New root, as CV (semitone/12) — plug it into the ROOT input of QUANTIZER.", "On ROOT alone, the root changes which notes are allowed and each note moves to the nearest one: the change is subtle. For the melody to JUMP to the new centre, also plug this output into the TRSP input of QUANTIZER.", ""};
    t["HARMONY"]["out:scale"] = LearnEntry{"New scale index, as CV (index/11) — plug it into the SCL input of QUANTIZER.", "", ""};
    t["HARMONY"]["out:change"] = LearnEntry{"Short pulse (~20 ms) every time ROOT or SCALE really change.", "", ""};
    t["ABACUS"]["op"] = LearnEntry{"Operation between A and B: 0 add, 1 subtract, 2 multiply, 3 remainder (mod RANGE), 4-7 bitwise (AND/OR/XOR/NAND).", "0-3 is continuous arithmetic; 4-7 treats A/B as 5-bit integers (the ±RANGE window → 0..31) and operates on the bits — a Lunetta idea (Numeric Repetitor).", "Compare OP=add with OP=XOR on the same input — the bitwise version breaks the signal into unpredictable steps."};
    t["ABACUS"]["modulus"] = LearnEntry{"Modulus of the binary counter — it restarts every MOD ticks of CLOCK.", "", ""};
    t["ABACUS"]["steps"] = LearnEntry{"Number of quantisation steps in QNT.", "", ""};
    t["ABACUS"]["range"] = LearnEntry{"Voltage window (±RNG) used by MATH/QNT/RECT and by the counter's internal ramp (when A is not connected).", "", ""};
    t["ABACUS"]["rect_mode"] = LearnEntry{"Rectifier mode: positive half-wave, negative half-wave, full wave, or sign (±RANGE/0).", "", ""};
    t["ABACUS"]["count_step"] = LearnEntry{"How much the counter adds (or subtracts, if negative) at each CLOCK.", "", ""};
    t["ABACUS"]["pattern"] = LearnEntry{"Chooses which bit of the counter becomes P1 (and the P1/P2 pair).", "PAT shifts the 2-bit window read from the counter — low bits change fast (a fine divider), high bits change slowly (a coarse divider).", ""};
    t["ABACUS"]["slew"] = LearnEntry{"Smooths MATH and QNT — 0 is an instant step.", "", ""};
}

// // ---- familia DECISION (72 verbetes) ----, En
inline void lote002() {
    LearnTable& t = learnTableEnMutable();
    t["ABACUS"]["rate"] = LearnEntry{"Internal clock of the counter, used only if CLK is free.", "", ""};
    t["ABACUS"]["in:a"] = LearnEntry{"Input A — with no cable, the source is the counter's own ramp (the ABACUS plays melody and rhythm on its own).", "", ""};
    t["ABACUS"]["in:b"] = LearnEntry{"Input B — used in add/subtract/multiply and in the bitwise operations.", "", ""};
    t["ABACUS"]["in:clock"] = LearnEntry{"Advances the counter on the rising edge — if free, it uses RATE.", "", ""};
    t["ABACUS"]["in:reset"] = LearnEntry{"Zeroes the counter and the internal phase.", "", ""};
    t["ABACUS"]["out:math"] = LearnEntry{"A ⊕ B by OP.", "", ""};
    t["ABACUS"]["out:quant"] = LearnEntry{"A quantised into STEPS steps within RANGE.", "", ""};
    t["ABACUS"]["out:rect"] = LearnEntry{"A rectified according to RECT.", "", ""};
    t["ABACUS"]["out:p1"] = LearnEntry{"Bit of the counter chosen by PAT — a clean pulse, a divider.", "", ""};
    t["ABACUS"]["out:p2"] = LearnEntry{"P1 XOR the next bit — syncopated.", "", ""};
    t["ABACUS"]["out:carry"] = LearnEntry{"Short pulse whenever the counter crosses a multiple of MOD — the \"turnaround\" of the rhythm.", "", ""};
    t["DECISION"]["rate"] = LearnEntry{"Internal clock, used only if TRIG is free.", "", ""};
    t["DECISION"]["bias"] = LearnEntry{"Probability of the GATE firing at each step (0 never, 1 always).", "", ""};
    t["DECISION"]["spread"] = LearnEntry{"Span of X/Y — 0 locks close to 0, 1 uses the whole ±1 range.", "", ""};
    t["DECISION"]["shape"] = LearnEntry{"Shape of the X/Y distribution: 0 uniform, 1 bell-shaped (a sum of 4 uniforms — central limit, no log/cos).", "", ""};
    t["DECISION"]["steps"] = LearnEntry{"Quantises X/Y into STEPS steps — 1 is continuous.", "", ""};
    t["DECISION"]["slew"] = LearnEntry{"Smooths the transition between drawn values.", "", ""};
    t["DECISION"]["dejavu"] = LearnEntry{"Probability of RE-READING the memory instead of drawing again — the \"déjà-vu\".", "With DEJA high, the same stretch of LOOP steps tends to repeat; with DEJA=0 it is always a new draw.", "Raise DEJA little by little with a short LOOP: the patch starts repeating phrases, like a loop that locks on its own."};
    t["DECISION"]["loop_length"] = LearnEntry{"Size of the circular memory re-read by the déjà-vu.", "", ""};
    t["DECISION"]["in:trigger"] = LearnEntry{"Advances one step on the rising edge — present, it replaces RATE.", "", ""};
    t["DECISION"]["in:bias_mod"] = LearnEntry{"CV that adds to BIAS.", "", ""};
    t["DECISION"]["in:spread_mod"] = LearnEntry{"CV that adds to SPRD.", "", ""};
    t["DECISION"]["out:x"] = LearnEntry{"Drawn CV (or re-read from the déjà-vu), channel X.", "", ""};
    t["DECISION"]["out:y"] = LearnEntry{"Drawn CV (or re-read), channel Y — independent of X.", "", ""};
    t["DECISION"]["out:gate"] = LearnEntry{"Bernoulli gate — fires with probability BIAS at each step.", "", ""};
    t["BOXCAR"]["delay"] = LearnEntry{"Where the sampling window opens, as a fraction of the period measured by TRIG. It turns a \"read head\" around inside the captured waveform.", "Inspired by the boxcar averager (a gated integrator) — nuclear test equipment. DELAY is the instrument's \"aperture delay\".", ""};
    t["BOXCAR"]["aperture"] = LearnEntry{"Width of the window, a fraction of the period. →0 = a point sample (it becomes a fixed-phase S&H); wide = the average blurs an arc of the wave.", "", ""};
    t["BOXCAR"]["average"] = LearnEntry{"Depth N of the average: how many captures stack up on the same phase point. A high N = uncorrelated noise disappears (~1/√N), the coherent signal stays.", "A running average with a floor of 1/min(N, captures) — the first captures count for more, then it settles.", ""};
    t["BOXCAR"]["scan"] = LearnEntry{"Speed and direction with which DELAY sweeps the period on its own. 0 = static (a single point). ≠0 = the window strolls and reconstructs the WHOLE wave (a scanning boxcar).", "The RECONSTRUCT and OSC modes need SCAN≠0 for the phase buffer to fill.", ""};
    t["BOXCAR"]["mode"] = LearnEntry{"0 FOLLOWER — the output holds the average of the last window (a window S&H). 1 RECONSTRUCT — it plays the reconstructed wave in sync with TRIG. 2 OSC — it re-reads the reconstructed buffer at RATE, free of TRIG.", "In mode 2 the \"wavetable\" is what the module heard, averaged — the wave comes from its own history (a Warps/Rings deviation: the relation is the process).", ""};
    t["BOXCAR"]["rate"] = LearnEntry{"Internal clock (if TRIG is free) and re-reading frequency in OSC mode.", "", ""};
    t["BOXCAR"]["thresh"] = LearnEntry{"Threshold of the auto-trigger: with no cable in TRIG, a rising crossing of IN through this level is the repetition reference (an oscilloscope edge trigger). The THR jack adds CV.", "", ""};
    t["BOXCAR"]["geiger"] = LearnEntry{"Density of a free POISSON gate train on the GEIG output — not tied to any clock. 0 = the output is mute.", "t = −ln(U)/λ, λ ≈ 0.5 + geiger²·40 ev/s. Seeded (xorshift) — two identical renders. It is the \"Geiger counter\"; NOISE has the same mode (POIS).", ""};
    t["BOXCAR"]["blend"] = LearnEntry{"IN ↔ result. 0 = the dry passes through (bypass); 1 = only the processed.", "", ""};
    t["BOXCAR"]["in:in"] = LearnEntry{"Signal to analyse (audio or CV). Disconnected, the module uses an internal noise floor of −34 dB so it has something to reconstruct (it sounds on load).", "", ""};
    t["BOXCAR"]["in:trig"] = LearnEntry{"Repetition reference — the event the captures lock onto. With no cable: crossings of the threshold (THRSH) or the internal clock (RATE).", "", ""};
    t["BOXCAR"]["in:sweep"] = LearnEntry{"CV added to DELAY — sweeps the position of the window across the wave (a phrase of positions coming from a SEQUENCE).", "", ""};
    t["BOXCAR"]["in:thr"] = LearnEntry{"CV added to the auto-trigger's THRSH threshold.", "", ""};
    t["BOXCAR"]["out:out"] = LearnEntry{"The followed / reconstructed signal, mixed with the dry by BLEND. Safety clamp at ±8.", "", ""};
    t["BOXCAR"]["out:geiger"] = LearnEntry{"Free Poisson gate train (see GEI). A gate of ~5 ms.", "", ""};
}

// // ---- familia DECISION (72 verbetes) ----, Fr
inline void lote003() {
    LearnTable& t = learnTableFrMutable();
    t["QUANTIZER"]["scale"] = LearnEntry{"Gamme musicale (12 tables choisies — chromatique, majeure, modes, pentatoniques, par tons, octave). Avec un câble sur l’entrée SCL, c’est le câble qui commande. La 13e, le CRIBLE, est dessinée par les boutons M1/R1/M2/R2. La 14e est la BANQUE : les 2576 gammes du Trioio, chacune avec sa source citée — cliquez sur l’écran pour choisir.", "", ""};
    t["QUANTIZER"]["root"] = LearnEntry{"Tonique de la gamme (0=C ... 11=B). Avec un câble sur l’entrée ROOT, c’est le câble qui commande.", "", ""};
    t["QUANTIZER"]["range"] = LearnEntry{"Combien d’octaves couvre la CV d’entrée avant la quantification.", "", ""};
    t["QUANTIZER"]["glide"] = LearnEntry{"Temps de portamento entre une note quantifiée et la suivante.", "", ""};
    t["QUANTIZER"]["tuning"] = LearnEntry{"Accord : 12-EDO (le tempérament habituel) · Juste (rapports purs de limite 5) · Pythagoricien (quintes pures) · Mésotonique ¼ de comma — ces trois mesurés depuis la tonique, donc ils suivent HARMONY et KEY — · 19-EDO · 31-EDO (une autre grille de notes).", "", ""};
    t["QUANTIZER"]["sieve_m1"] = LearnEntry{"CRIBLE : le 1er module (2–13). Les notes n ≡ R1 (mod M1), comptées depuis la tonique, sont permises. Avec un module qui ne divise pas 12, la gamme ne se répète pas à l’octave.", "", ""};
    t["QUANTIZER"]["sieve_r1"] = LearnEntry{"CRIBLE : le 1er résidu — là où commence le 1er crible.", "", ""};
    t["QUANTIZER"]["sieve_m2"] = LearnEntry{"CRIBLE : le 2e module (2–13).", "", ""};
    t["QUANTIZER"]["sieve_r2"] = LearnEntry{"CRIBLE : le 2e résidu.", "", ""};
    t["QUANTIZER"]["sieve_and"] = LearnEntry{"CRIBLE : éteint = union (les notes de l’un OU de l’autre crible) ; allumé = intersection (seulement celles des deux — gammes rares). Une intersection vide revient à l’union.", "", ""};
    t["QUANTIZER"]["hysteresis"] = LearnEntry{"Zone morte avant de changer de degré — évite le papillotement entre deux degrés voisins avec une CV instable.", "", ""};
    t["QUANTIZER"]["in:cv"] = LearnEntry{"CV continue à quantifier.", "", ""};
    t["QUANTIZER"]["in:transpose"] = LearnEntry{"CV 1 V/oct qui s’ajoute avant la quantification — transpose la gamme entière.", "", ""};
    t["QUANTIZER"]["in:trigger"] = LearnEntry{"Sample & hold — présent, la note ne se met à jour que sur l’impulsion (c’est ainsi que TURING/DECISION deviennent mélodie).", "", ""};
    t["QUANTIZER"]["in:root_cv"] = LearnEntry{"Tonique par câble (demi-ton/12), à la place du bouton ROOT — branchez ici la sortie ROOT de HARMONY.", "", ""};
    t["QUANTIZER"]["in:scale_cv"] = LearnEntry{"Gamme par câble (indice/11), à la place du bouton SCALE — branchez ici la sortie SCALE de HARMONY.", "", ""};
    t["QUANTIZER"]["out:pitch"] = LearnEntry{"CV quantifiée, en 1 V/oct — prête à alimenter OSC.pitch.", "", ""};
    t["QUANTIZER"]["out:gate"] = LearnEntry{"Brève impulsion (~5 ms) chaque fois que la note change vraiment.", "", ""};
    t["QUANTIZER"]["out:semitone"] = LearnEntry{"La même note, normalisée à ±1 au lieu des octaves — utile comme CV de contrôle.", "", ""};
    t["HARMONY"]["movement"] = LearnEntry{"Technique de mouvement harmonique : Coltrane / substitution tritonique+ii-V / médiante chromatique / échange modal / jazz modal / ii-V backdoor / NÉO-RIEMANN (P, L, R : chaque pas déplace une seule note de l’accord).", "Chaque technique a son propre motif d’intervalle de fondamentale — Coltrane fait toujours +4 demi-tons (un cycle de 3), le backdoor toujours +2, le jazz modal reste presque toujours immobile.", "Comparez MOVE=Coltrane (avance vite, cyclique) et MOVE=jazz modal (reste immobile, fait un pas rare)."};
    t["HARMONY"]["rate"] = LearnEntry{"Horloge interne, utilisée seulement si ADV est libre.", "", ""};
    t["HARMONY"]["root_start"] = LearnEntry{"Note fondamentale au reset/démarrage (0=C ... 11=B).", "", ""};
    t["HARMONY"]["scale_lo"] = LearnEntry{"Plus petit indice de gamme tirable lors des changements.", "", ""};
    t["HARMONY"]["scale_hi"] = LearnEntry{"Plus grand indice de gamme tirable lors des changements.", "", ""};
    t["HARMONY"]["nr_cycle"] = LearnEntry{"NÉO-RIEMANN seulement : le chemin entre les accords — 0 promenade libre (ne défait jamais le pas), 1 hexatonique (P L… : se ferme en 6), 2 octatonique (P R… : se ferme en 8), 3 LR (les quintes qui marchent).", "", ""};
    t["HARMONY"]["out:op"] = LearnEntry{"Quelle transformation a eu lieu au dernier avancement NÉO-RIEMANN : P = ⅓, L = ⅔, R = 1. Pour que le patch réagisse à chaque type de mouvement.", "", ""};
    t["HARMONY"]["hold"] = LearnEntry{"Probabilité de SAUTER un changement prévu, en gardant le centre tonal actuel.", "", ""};
    t["HARMONY"]["in:advance"] = LearnEntry{"Trigger — passe au centre tonal suivant sur le front montant ; présent, il remplace RATE.", "", ""};
    t["HARMONY"]["in:reset"] = LearnEntry{"Retour au ROOT/gamme de départ.", "", ""};
    t["HARMONY"]["out:root"] = LearnEntry{"Nouvelle fondamentale, en CV (demi-ton/12) — à brancher sur l’entrée ROOT du QUANTIZER.", "Sur ROOT seul, la tonique change les notes permises et chaque note va à la voisine la plus proche : le changement est subtil. Pour que la mélodie SAUTE vers le nouveau centre, branchez aussi cette sortie sur l’entrée TRSP du QUANTIZER.", ""};
    t["HARMONY"]["out:scale"] = LearnEntry{"Nouvel indice de gamme, en CV (indice/11) — à brancher sur l’entrée SCL du QUANTIZER.", "", ""};
    t["HARMONY"]["out:change"] = LearnEntry{"Brève impulsion (~20 ms) chaque fois que ROOT ou SCALE changent vraiment.", "", ""};
    t["ABACUS"]["op"] = LearnEntry{"Opération entre A et B : 0 addition, 1 soustraction, 2 multiplication, 3 reste (mod RANGE), 4-7 bit à bit (AND/OR/XOR/NAND).", "0-3 c’est de l’arithmétique continue ; 4-7 traite A/B comme des entiers de 5 bits (la fenêtre ±RANGE → 0..31) et opère sur les bits — une idée Lunetta (Numeric Repetitor).", "Comparez OP=addition et OP=XOR sur la même entrée — la version bit à bit casse le signal en paliers imprévisibles."};
    t["ABACUS"]["modulus"] = LearnEntry{"Module du compteur binaire — il redémarre à chaque MOD tics de CLOCK.", "", ""};
    t["ABACUS"]["steps"] = LearnEntry{"Nombre de paliers de la quantification dans QNT.", "", ""};
    t["ABACUS"]["range"] = LearnEntry{"Fenêtre de tension (±RNG) utilisée par MATH/QNT/RECT et par la rampe interne du compteur (quand A n’est pas branchée).", "", ""};
    t["ABACUS"]["rect_mode"] = LearnEntry{"Mode du redresseur : demi-onde positive, demi-onde négative, onde complète, ou signe (±RANGE/0).", "", ""};
    t["ABACUS"]["count_step"] = LearnEntry{"De combien le compteur ajoute (ou retire, si négatif) à chaque CLOCK.", "", ""};
    t["ABACUS"]["pattern"] = LearnEntry{"Choisit quel bit du compteur devient P1 (et la paire P1/P2).", "PAT décale la fenêtre de 2 bits lue dans le compteur — les bits bas changent vite (diviseur fin), les bits hauts changent lentement (diviseur grossier).", ""};
    t["ABACUS"]["slew"] = LearnEntry{"Adoucit MATH et QNT — 0 c’est un palier instantané.", "", ""};
}

// // ---- familia DECISION (72 verbetes) ----, Fr
inline void lote004() {
    LearnTable& t = learnTableFrMutable();
    t["ABACUS"]["rate"] = LearnEntry{"Horloge interne du compteur, utilisée seulement si CLK est libre.", "", ""};
    t["ABACUS"]["in:a"] = LearnEntry{"Entrée A — sans câble, la source est la rampe du compteur lui-même (l’ABACUS joue mélodie et rythme tout seul).", "", ""};
    t["ABACUS"]["in:b"] = LearnEntry{"Entrée B — utilisée en addition/soustraction/multiplication et dans les opérations bit à bit.", "", ""};
    t["ABACUS"]["in:clock"] = LearnEntry{"Avance le compteur sur le front montant — si elle est libre, il utilise RATE.", "", ""};
    t["ABACUS"]["in:reset"] = LearnEntry{"Remet à zéro le compteur et la phase interne.", "", ""};
    t["ABACUS"]["out:math"] = LearnEntry{"A ⊕ B selon OP.", "", ""};
    t["ABACUS"]["out:quant"] = LearnEntry{"A quantifiée en STEPS paliers à l’intérieur de RANGE.", "", ""};
    t["ABACUS"]["out:rect"] = LearnEntry{"A redressée selon RECT.", "", ""};
    t["ABACUS"]["out:p1"] = LearnEntry{"Bit du compteur choisi par PAT — une impulsion propre, un diviseur.", "", ""};
    t["ABACUS"]["out:p2"] = LearnEntry{"P1 XOR le bit suivant — syncopé.", "", ""};
    t["ABACUS"]["out:carry"] = LearnEntry{"Brève impulsion chaque fois que le compteur franchit un multiple de MOD — la « relance » du rythme.", "", ""};
    t["DECISION"]["rate"] = LearnEntry{"Horloge interne, utilisée seulement si TRIG est libre.", "", ""};
    t["DECISION"]["bias"] = LearnEntry{"Probabilité que le GATE déclenche à chaque pas (0 jamais, 1 toujours).", "", ""};
    t["DECISION"]["spread"] = LearnEntry{"Amplitude de X/Y — 0 verrouille près de 0, 1 utilise toute la plage ±1.", "", ""};
    t["DECISION"]["shape"] = LearnEntry{"Forme de la distribution de X/Y : 0 uniforme, 1 en cloche (une somme de 4 uniformes — limite centrale, sans log/cos).", "", ""};
    t["DECISION"]["steps"] = LearnEntry{"Quantifie X/Y en STEPS paliers — 1 c’est continu.", "", ""};
    t["DECISION"]["slew"] = LearnEntry{"Adoucit la transition entre les valeurs tirées.", "", ""};
    t["DECISION"]["dejavu"] = LearnEntry{"Probabilité de RELIRE la mémoire au lieu de tirer de nouveau — le « déjà-vu ».", "Avec DEJA élevé, le même passage de LOOP pas tend à se répéter ; avec DEJA=0 c’est toujours un nouveau tirage.", "Montez DEJA peu à peu avec un LOOP court : le patch se met à répéter des phrases, comme une boucle qui se verrouille toute seule."};
    t["DECISION"]["loop_length"] = LearnEntry{"Taille de la mémoire circulaire relue par le déjà-vu.", "", ""};
    t["DECISION"]["in:trigger"] = LearnEntry{"Avance d’un pas sur le front montant — présent, il remplace RATE.", "", ""};
    t["DECISION"]["in:bias_mod"] = LearnEntry{"CV qui s’ajoute à BIAS.", "", ""};
    t["DECISION"]["in:spread_mod"] = LearnEntry{"CV qui s’ajoute à SPRD.", "", ""};
    t["DECISION"]["out:x"] = LearnEntry{"CV tirée (ou relue depuis le déjà-vu), canal X.", "", ""};
    t["DECISION"]["out:y"] = LearnEntry{"CV tirée (ou relue), canal Y — indépendante de X.", "", ""};
    t["DECISION"]["out:gate"] = LearnEntry{"Gate de Bernoulli — déclenche avec la probabilité BIAS à chaque pas.", "", ""};
    t["BOXCAR"]["delay"] = LearnEntry{"Où s’ouvre la fenêtre d’échantillonnage, en fraction de la période mesurée par TRIG. Elle fait tourner une « tête de lecture » à l’intérieur de la forme d’onde capturée.", "Inspiré du boxcar averager (intégrateur à porte) — un appareil de test nucléaire. Le DELAY est l’« aperture delay » de l’instrument.", ""};
    t["BOXCAR"]["aperture"] = LearnEntry{"Largeur de la fenêtre, en fraction de la période. →0 = un échantillon ponctuel (cela devient un S&H à phase fixe) ; large = la moyenne floute un arc de l’onde.", "", ""};
    t["BOXCAR"]["average"] = LearnEntry{"Profondeur N de la moyenne : combien de captures s’empilent sur un même point de phase. Un N élevé = le bruit décorrélé disparaît (~1/√N), le signal cohérent reste.", "Une moyenne glissante avec un plancher de 1/min(N, captures) — les premières captures comptent davantage, puis cela se stabilise.", ""};
    t["BOXCAR"]["scan"] = LearnEntry{"Vitesse et direction avec lesquelles DELAY balaie la période tout seul. 0 = statique (un seul point). ≠0 = la fenêtre se promène et reconstruit TOUTE l’onde (scanning boxcar).", "Les modes RECONSTRUCT et OSC ont besoin de SCAN≠0 pour que le tampon de phase se remplisse.", ""};
    t["BOXCAR"]["mode"] = LearnEntry{"0 FOLLOWER — la sortie maintient la moyenne de la dernière fenêtre (un S&H de fenêtre). 1 RECONSTRUCT — elle joue l’onde reconstruite en synchronie avec TRIG. 2 OSC — elle relit le tampon reconstruit à RATE, libérée de TRIG.", "En mode 2 la « wavetable » est ce que le module a entendu, moyenné — l’onde vient de sa propre histoire (un écart Warps/Rings : la relation est le processus).", ""};
    t["BOXCAR"]["rate"] = LearnEntry{"Horloge interne (si TRIG est libre) et fréquence de relecture en mode OSC.", "", ""};
    t["BOXCAR"]["thresh"] = LearnEntry{"Seuil de l’auto-trigger : sans câble dans TRIG, un franchissement ascendant d’IN à ce niveau sert de référence de répétition (edge trigger d’oscilloscope). Le jack THR ajoute de la CV.", "", ""};
    t["BOXCAR"]["geiger"] = LearnEntry{"Densité d’un train de gates de POISSON libre sur la sortie GEIG — non asservi à une horloge. 0 = la sortie est muette.", "t = −ln(U)/λ, λ ≈ 0,5 + geiger²·40 év/s. Semé (xorshift) — deux rendus identiques. C’est le « compteur Geiger » ; le NOISE a le même mode (POIS).", ""};
    t["BOXCAR"]["blend"] = LearnEntry{"IN ↔ résultat. 0 = le sec passe (bypass) ; 1 = seulement le traité.", "", ""};
    t["BOXCAR"]["in:in"] = LearnEntry{"Signal à analyser (audio ou CV). Débranchée, le module utilise un plancher de bruit interne de −34 dB pour avoir quelque chose à reconstruire (il sonne au chargement).", "", ""};
    t["BOXCAR"]["in:trig"] = LearnEntry{"Référence de répétition — l’événement auquel les captures se verrouillent. Sans câble : les franchissements du seuil (THRSH) ou l’horloge interne (RATE).", "", ""};
    t["BOXCAR"]["in:sweep"] = LearnEntry{"CV ajoutée à DELAY — balaie la position de la fenêtre le long de l’onde (une phrase de positions venue d’un SEQUENCE).", "", ""};
    t["BOXCAR"]["in:thr"] = LearnEntry{"CV ajoutée au seuil THRSH de l’auto-trigger.", "", ""};
    t["BOXCAR"]["out:out"] = LearnEntry{"Le signal suivi / reconstruit, mélangé au sec par BLEND. Clamp de sécurité à ±8.", "", ""};
    t["BOXCAR"]["out:geiger"] = LearnEntry{"Train de gates de Poisson libre (voir GEI). Un gate d’environ 5 ms.", "", ""};
}

// // ---- familia DECISION (72 verbetes) ----, Es
inline void lote005() {
    LearnTable& t = learnTableEsMutable();
    t["QUANTIZER"]["scale"] = LearnEntry{"Escala musical (12 tablas curadas — cromática, mayor, modos, pentatónicas, tonos enteros, octava). Con un cable en la entrada SCL, manda el cable. La 13.ª, la CRIBA, se dibuja con los knobs M1/R1/M2/R2. La 14.ª es el BANCO: las 2576 escalas del Trioio, cada una con su fuente citada — haga clic en el visor para elegir.", "", ""};
    t["QUANTIZER"]["root"] = LearnEntry{"Tónica de la escala (0=C ... 11=B). Con un cable en la entrada ROOT, manda el cable.", "", ""};
    t["QUANTIZER"]["range"] = LearnEntry{"Cuántas octavas cubre la CV de entrada antes de cuantizar.", "", ""};
    t["QUANTIZER"]["glide"] = LearnEntry{"Tiempo de portamento entre una nota cuantizada y la siguiente.", "", ""};
    t["QUANTIZER"]["tuning"] = LearnEntry{"Afinación: 12-EDO (el temperamento de siempre) · Justa (razones puras de límite 5) · Pitagórica (quintas puras) · Mesotónica ¼ de coma — estas tres medidas desde la tónica, así siguen a HARMONY y KEY — · 19-EDO · 31-EDO (otra rejilla de notas).", "", ""};
    t["QUANTIZER"]["sieve_m1"] = LearnEntry{"CRIBA: el 1.er módulo (2–13). Entran las notas n ≡ R1 (mod M1), contadas desde la tónica. Con un módulo que no divide 12, la escala no se repite en la octava.", "", ""};
    t["QUANTIZER"]["sieve_r1"] = LearnEntry{"CRIBA: el 1.er residuo — donde empieza la 1.ª criba.", "", ""};
    t["QUANTIZER"]["sieve_m2"] = LearnEntry{"CRIBA: el 2.º módulo (2–13).", "", ""};
    t["QUANTIZER"]["sieve_r2"] = LearnEntry{"CRIBA: el 2.º residuo.", "", ""};
    t["QUANTIZER"]["sieve_and"] = LearnEntry{"CRIBA: apagado = unión (las notas de una U otra criba); encendido = intersección (solo las de ambas — escalas raras). Una intersección vacía vuelve a la unión.", "", ""};
    t["QUANTIZER"]["hysteresis"] = LearnEntry{"Zona muerta antes de cambiar de grado — evita el temblor entre dos grados vecinos con CV inestable.", "", ""};
    t["QUANTIZER"]["in:cv"] = LearnEntry{"CV continua a cuantizar.", "", ""};
    t["QUANTIZER"]["in:transpose"] = LearnEntry{"CV 1 V/oct que se suma antes de cuantizar — transpone la escala entera.", "", ""};
    t["QUANTIZER"]["in:trigger"] = LearnEntry{"Sample & hold — si está presente, la nota sólo se actualiza en el pulso (así TURING/DECISION se vuelven melodía).", "", ""};
    t["QUANTIZER"]["in:root_cv"] = LearnEntry{"Tónica por cable (semitono/12), en lugar de la perilla ROOT — conecte aquí la salida ROOT de HARMONY.", "", ""};
    t["QUANTIZER"]["in:scale_cv"] = LearnEntry{"Escala por cable (índice/11), en lugar de la perilla SCALE — conecte aquí la salida SCALE de HARMONY.", "", ""};
    t["QUANTIZER"]["out:pitch"] = LearnEntry{"CV cuantizada, en 1 V/oct — lista para alimentar OSC.pitch.", "", ""};
    t["QUANTIZER"]["out:gate"] = LearnEntry{"Pulso corto (~5 ms) cada vez que la nota cambia de verdad.", "", ""};
    t["QUANTIZER"]["out:semitone"] = LearnEntry{"La misma nota, normalizada a ±1 en vez de octavas — útil como CV de control.", "", ""};
    t["HARMONY"]["movement"] = LearnEntry{"Técnica de movimiento armónico: Coltrane / sustitución tritonal+ii-V / mediante cromática / intercambio modal / jazz modal / ii-V backdoor / NEO-RIEMANN (P, L, R: cada paso mueve una sola nota de la tríada).", "Cada técnica tiene su propio patrón de intervalo de fundamental — Coltrane siempre +4 semitonos (un ciclo de 3), el backdoor siempre +2, el jazz modal casi siempre quieto.", "Compare MOVE=Coltrane (avanza rápido, cíclico) con MOVE=jazz modal (se queda quieto, da un paso raro)."};
    t["HARMONY"]["rate"] = LearnEntry{"Reloj interno, usado sólo si ADV está libre.", "", ""};
    t["HARMONY"]["root_start"] = LearnEntry{"Nota fundamental en el reset/inicio (0=C ... 11=B).", "", ""};
    t["HARMONY"]["scale_lo"] = LearnEntry{"Menor índice de escala sorteable en los cambios.", "", ""};
    t["HARMONY"]["scale_hi"] = LearnEntry{"Mayor índice de escala sorteable en los cambios.", "", ""};
    t["HARMONY"]["nr_cycle"] = LearnEntry{"Solo en NEO-RIEMANN: el camino por las tríadas — 0 paseo libre (nunca deshace el paso), 1 hexatónico (P L…: se cierra en 6), 2 octatónico (P R…: se cierra en 8), 3 LR (las quintas que caminan).", "", ""};
    t["HARMONY"]["out:op"] = LearnEntry{"Qué transformación ocurrió en el último avance NEO-RIEMANN: P = ⅓, L = ⅔, R = 1. Para que el patch reaccione a cada tipo de movimiento.", "", ""};
    t["HARMONY"]["hold"] = LearnEntry{"Probabilidad de SALTARSE un cambio previsto, manteniendo el centro tonal actual.", "", ""};
    t["HARMONY"]["in:advance"] = LearnEntry{"Trigger — avanza al siguiente centro tonal en el flanco de subida; si está presente, sustituye a RATE.", "", ""};
    t["HARMONY"]["in:reset"] = LearnEntry{"Vuelve al ROOT/escala inicial.", "", ""};
    t["HARMONY"]["out:root"] = LearnEntry{"Nueva fundamental, como CV (semitono/12) — conéctela a la entrada ROOT del QUANTIZER.", "Solo en ROOT, la tónica cambia qué notas valen y cada nota va a la vecina más cercana: el cambio es sutil. Para que la melodía SALTE al nuevo centro, conecte también esta salida a la entrada TRSP del QUANTIZER.", ""};
    t["HARMONY"]["out:scale"] = LearnEntry{"Nuevo índice de escala, como CV (índice/11) — conéctelo a la entrada SCL del QUANTIZER.", "", ""};
    t["HARMONY"]["out:change"] = LearnEntry{"Pulso corto (~20 ms) cada vez que ROOT o SCALE cambian de verdad.", "", ""};
    t["ABACUS"]["op"] = LearnEntry{"Operación entre A y B: 0 suma, 1 resta, 2 multiplica, 3 resto (mod RANGE), 4-7 bit a bit (AND/OR/XOR/NAND).", "0-3 es aritmética continua; 4-7 trata A/B como enteros de 5 bits (la ventana ±RANGE → 0..31) y opera en los bits — idea Lunetta (Numeric Repetitor).", "Compare OP=suma con OP=XOR en la misma entrada — la versión bit a bit rompe la señal en escalones imprevisibles."};
    t["ABACUS"]["modulus"] = LearnEntry{"Módulo del contador binario — se reinicia cada MOD tics de CLOCK.", "", ""};
    t["ABACUS"]["steps"] = LearnEntry{"Nº de escalones de la cuantización en QNT.", "", ""};
    t["ABACUS"]["range"] = LearnEntry{"Ventana de tensión (±RNG) usada por MATH/QNT/RECT y por la rampa interna del contador (cuando A no está conectada).", "", ""};
    t["ABACUS"]["rect_mode"] = LearnEntry{"Modo del rectificador: media onda positiva, media onda negativa, onda completa, o signo (±RANGE/0).", "", ""};
    t["ABACUS"]["count_step"] = LearnEntry{"Cuánto suma (o resta, si es negativo) el contador en cada CLOCK.", "", ""};
    t["ABACUS"]["pattern"] = LearnEntry{"Elige qué bit del contador se vuelve P1 (y el par P1/P2).", "PAT desplaza la ventana de 2 bits leída del contador — los bits bajos cambian rápido (divisor fino), los altos cambian despacio (divisor grueso).", ""};
    t["ABACUS"]["slew"] = LearnEntry{"Suaviza MATH y QNT — 0 es escalón instantáneo.", "", ""};
}

// // ---- familia DECISION (72 verbetes) ----, Es
inline void lote006() {
    LearnTable& t = learnTableEsMutable();
    t["ABACUS"]["rate"] = LearnEntry{"Reloj interno del contador, usado sólo si CLK está libre.", "", ""};
    t["ABACUS"]["in:a"] = LearnEntry{"Entrada A — sin cable, la fuente es la propia rampa del contador (el ABACUS toca melodía y ritmo solo).", "", ""};
    t["ABACUS"]["in:b"] = LearnEntry{"Entrada B — usada en suma/resta/multiplicación y en las operaciones bit a bit.", "", ""};
    t["ABACUS"]["in:clock"] = LearnEntry{"Avanza el contador en el flanco de subida — si está libre, usa RATE.", "", ""};
    t["ABACUS"]["in:reset"] = LearnEntry{"Pone a cero el contador y la fase interna.", "", ""};
    t["ABACUS"]["out:math"] = LearnEntry{"A ⊕ B según OP.", "", ""};
    t["ABACUS"]["out:quant"] = LearnEntry{"A cuantizada en STEPS escalones dentro de RANGE.", "", ""};
    t["ABACUS"]["out:rect"] = LearnEntry{"A rectificada según RECT.", "", ""};
    t["ABACUS"]["out:p1"] = LearnEntry{"Bit del contador elegido por PAT — pulso limpio, divisor.", "", ""};
    t["ABACUS"]["out:p2"] = LearnEntry{"P1 XOR el bit siguiente — sincopado.", "", ""};
    t["ABACUS"]["out:carry"] = LearnEntry{"Pulso corto siempre que el contador cruza un múltiplo de MOD — el \"remate\" del ritmo.", "", ""};
    t["DECISION"]["rate"] = LearnEntry{"Reloj interno, usado sólo si TRIG está libre.", "", ""};
    t["DECISION"]["bias"] = LearnEntry{"Probabilidad de que el GATE dispare en cada paso (0 nunca, 1 siempre).", "", ""};
    t["DECISION"]["spread"] = LearnEntry{"Alcance de X/Y — 0 traba cerca de 0, 1 usa todo el rango ±1.", "", ""};
    t["DECISION"]["shape"] = LearnEntry{"Forma de la distribución de X/Y: 0 uniforme, 1 en campana (una suma de 4 uniformes — límite central, sin log/cos).", "", ""};
    t["DECISION"]["steps"] = LearnEntry{"Cuantiza X/Y en STEPS escalones — 1 es continuo.", "", ""};
    t["DECISION"]["slew"] = LearnEntry{"Suaviza la transición entre valores sorteados.", "", ""};
    t["DECISION"]["dejavu"] = LearnEntry{"Probabilidad de RELEER la memoria en vez de sortear otra vez — el \"déjà-vu\".", "Con DEJA alto, el mismo tramo de LOOP pasos tiende a repetirse; con DEJA=0 siempre es un sorteo nuevo.", "Suba DEJA poco a poco con un LOOP corto: el patch empieza a repetir frases, como un bucle que se traba solo."};
    t["DECISION"]["loop_length"] = LearnEntry{"Tamaño de la memoria circular releída por el déjà-vu.", "", ""};
    t["DECISION"]["in:trigger"] = LearnEntry{"Avanza un paso en el flanco de subida — si está presente, sustituye a RATE.", "", ""};
    t["DECISION"]["in:bias_mod"] = LearnEntry{"CV que se suma a BIAS.", "", ""};
    t["DECISION"]["in:spread_mod"] = LearnEntry{"CV que se suma a SPRD.", "", ""};
    t["DECISION"]["out:x"] = LearnEntry{"CV sorteada (o releída del déjà-vu), canal X.", "", ""};
    t["DECISION"]["out:y"] = LearnEntry{"CV sorteada (o releída), canal Y — independiente de X.", "", ""};
    t["DECISION"]["out:gate"] = LearnEntry{"Gate de Bernoulli — dispara con probabilidad BIAS en cada paso.", "", ""};
    t["BOXCAR"]["delay"] = LearnEntry{"Dónde se abre la ventana de muestreo, como fracción del período medido por TRIG. Gira una \"cabeza de lectura\" por dentro de la forma de onda capturada.", "Inspirado en el boxcar averager (integrador de puerta) — equipo de ensayo nuclear. El DELAY es el \"aperture delay\" del instrumento.", ""};
    t["BOXCAR"]["aperture"] = LearnEntry{"Anchura de la ventana, fracción del período. →0 = muestra puntual (se vuelve un S&H de fase fija); ancha = el promedio difumina un arco de la onda.", "", ""};
    t["BOXCAR"]["average"] = LearnEntry{"Profundidad N del promedio: cuántas capturas se apilan en un mismo punto de fase. Un N alto = el ruido descorrelacionado desaparece (~1/√N), la señal coherente se queda.", "Promedio corriente con suelo de 1/min(N, capturas) — las primeras capturas cuentan más, después se estabiliza.", ""};
    t["BOXCAR"]["scan"] = LearnEntry{"Velocidad y dirección con que DELAY barre el período por sí solo. 0 = estático (un solo punto). ≠0 = la ventana pasea y reconstruye TODA la onda (scanning boxcar).", "Los modos RECONSTRUCT y OSC necesitan SCAN≠0 para que el búfer de fase se llene.", ""};
    t["BOXCAR"]["mode"] = LearnEntry{"0 FOLLOWER — la salida sostiene el promedio de la última ventana (un S&H de ventana). 1 RECONSTRUCT — toca la onda reconstruida en sincronía con TRIG. 2 OSC — relee el búfer reconstruido a RATE, libre de TRIG.", "En el modo 2 la \"wavetable\" es lo que el módulo oyó, promediado — la onda viene de su propia historia (desvío Warps/Rings: la relación es el proceso).", ""};
    t["BOXCAR"]["rate"] = LearnEntry{"Reloj interno (si TRIG está libre) y frecuencia de relectura en modo OSC.", "", ""};
    t["BOXCAR"]["thresh"] = LearnEntry{"Umbral del autodisparo: sin cable en TRIG, un cruce ascendente de IN por este nivel es la referencia de repetición (edge trigger de osciloscopio). El jack THR suma CV.", "", ""};
    t["BOXCAR"]["geiger"] = LearnEntry{"Densidad de un tren de gates de POISSON libre en la salida GEIG — no atado a ningún reloj. 0 = la salida queda muda.", "t = −ln(U)/λ, λ ≈ 0,5 + geiger²·40 ev/s. Sembrado (xorshift) — dos renders idénticos. Es el \"contador Geiger\"; el NOISE tiene el mismo modo (POIS).", ""};
    t["BOXCAR"]["blend"] = LearnEntry{"IN ↔ resultado. 0 = pasa el seco (bypass); 1 = sólo el procesado.", "", ""};
    t["BOXCAR"]["in:in"] = LearnEntry{"Señal a analizar (audio o CV). Desconectada, el módulo usa un suelo de ruido interno de −34 dB para tener qué reconstruir (suena al cargar).", "", ""};
    t["BOXCAR"]["in:trig"] = LearnEntry{"Referencia de repetición — el evento al que se traban las capturas. Sin cable: cruces del umbral (THRSH) o el reloj interno (RATE).", "", ""};
    t["BOXCAR"]["in:sweep"] = LearnEntry{"CV sumada a DELAY — barre la posición de la ventana por la onda (una frase de posiciones venida de un SEQUENCE).", "", ""};
    t["BOXCAR"]["in:thr"] = LearnEntry{"CV sumada al umbral THRSH del autodisparo.", "", ""};
    t["BOXCAR"]["out:out"] = LearnEntry{"La señal seguida / reconstruida, mezclada con el seco por BLEND. Clamp de seguridad a ±8.", "", ""};
    t["BOXCAR"]["out:geiger"] = LearnEntry{"Tren de gates de Poisson libre (ver GEI). Gate de ~5 ms.", "", ""};
}

// // ---- familia MODULATE (69 verbetes) ----, En
inline void lote007() {
    LearnTable& t = learnTableEnMutable();
    t["ENVELOPE"]["attack"] = LearnEntry{"Rise time — how long it takes to reach the peak after the gate.", "", ""};
    t["ENVELOPE"]["decay"] = LearnEntry{"Fall time after the peak (or down to SUS, if there is one).", "", ""};
    t["ENVELOPE"]["sustain"] = LearnEntry{"Level at which the envelope holds while the gate stays on.", "SUS=0 removes the plateau — it becomes an AD (pluck envelope, rises and falls on its own).", ""};
    t["ENVELOPE"]["release"] = LearnEntry{"Fall time after the gate turns off.", "", ""};
    t["ENVELOPE"]["curve"] = LearnEntry{"Shape of the curve — from concave to convex.", "Convex curves sound more \"hit\" (fast perceived attack); concave ones, softer.", ""};
    t["ENVELOPE"]["mode"] = LearnEntry{"TRIG: toggles ADSR ↔ AD (trigger).", "ADSR holds while the gate stays high; AD/trigger always completes the whole contour, ignoring how long the gate stays on.", ""};
    t["ENVELOPE"]["in:in"] = LearnEntry{"Audio input — the ENVELOPE has a VCA built in: it multiplies the audio by the contour.", "", ""};
    t["ENVELOPE"]["in:gate"] = LearnEntry{"Gate/trigger that fires the envelope.", "", ""};
    t["ENVELOPE"]["in:time_mod"] = LearnEntry{"CV that adds to the times (ATK/DEC/REL).", "", ""};
    t["ENVELOPE"]["out:out"] = LearnEntry{"Audio × the contour (the built-in VCA).", "", ""};
    t["ENVELOPE"]["loop"] = LearnEntry{"LOOP on: the envelope restarts by itself when it ends — an A·D·R cycle that plays without a gate (a gate resets the phase). SUS does not hold: it becomes the level between DEC and REL.", "", ""};
    t["ENVELOPE"]["out:eoc"] = LearnEntry{"A pulse at the end of each envelope (or each cycle, with LOOP): to chain envelopes, count cycles, trigger the next sound.", "", ""};
    t["ENVELOPE"]["out:env"] = LearnEntry{"The contour itself, as CV — patchable to modulate another parameter (e.g. FILTER.cutoff).", "", ""};
    t["FUNCTION"]["rate"] = LearnEntry{"Speed of the ramp — from an LFO (0.01 Hz) to an audio oscillator (12 kHz).", "The same maths at any rate: envelope, LFO and oscillator are one function, only the speed changes.", "Raise RATE little by little in a patch wired as an envelope — at some point the ramp turns into an audible tone."};
    t["FUNCTION"]["slope"] = LearnEntry{"Shape of the ramp: 0 falling sawtooth, 0.5 triangle, 1 rising sawtooth.", "", ""};
    t["FUNCTION"]["drift"] = LearnEntry{"Slow, correlated walk in the effective rate — time \"breathes\" with no input at all.", "drift=0 is deterministic.", ""};
    t["FUNCTION"]["sync_enable"] = LearnEntry{"Turns on the response to the SYNC jack (it restarts the phase).", "", ""};
    t["FUNCTION"]["in:rate_mod"] = LearnEntry{"1 V/oct CV that multiplies RATE.", "", ""};
    t["FUNCTION"]["in:slope_mod"] = LearnEntry{"CV that adds to SLOPE.", "", ""};
    t["FUNCTION"]["in:sync"] = LearnEntry{"Hard sync trigger (needs SYNC on).", "", ""};
    t["FUNCTION"]["out:uni"] = LearnEntry{"Unipolar output (0..1) — good for an amplitude envelope/LFO.", "", ""};
    t["FUNCTION"]["out:bi"] = LearnEntry{"Bipolar output (−1..1) — good for pitch/FM CV.", "", ""};
    t["STAGES"]["segments"] = LearnEntry{"How many steps/ramps in one round (2–8). More segments = more resolution in the shape.", "", ""};
    t["STAGES"]["rate"] = LearnEntry{"Speed of the round in LOOP mode (0.02–20 Hz, +CV). Each segment takes (1/rate)/segments, adjusted by TILT.", "", ""};
    t["STAGES"]["contour"] = LearnEntry{"The SHAPE of the target levels: 0 a rising staircase (0→1), 0.5 an arch (0→1→0), 1 a falling staircase — a continuous blend. It is the 'drawing' of the function.", "A generator, not a breakpoint editor (RASGO identity): you sculpt the shape with macros.", ""};
    t["STAGES"]["curve"] = LearnEntry{"Transition curve of each segment: <0 exponential (fast→slow), 0 linear, >0 logarithmic (slow→fast). It does nothing with HOLD=1 (there is no transition).", "", ""};
    t["STAGES"]["hold"] = LearnEntry{"0 = each segment SLIDES smoothly to the next level (a ramp — envelope/LFO); 1 = it JUMPS and holds (a step — S&H/sequence); in between, it ramps part of the way and holds the rest.", "It is the knob that turns STAGES into an envelope OR a sequencer without changing module.", ""};
    t["STAGES"]["tilt"] = LearnEntry{"Distortion of the durations: <0 the segments at the beginning are longer (slow attack), >0 those at the end (slow release).", "", ""};
    t["STAGES"]["jitter"] = LearnEntry{"Slow SEEDED walk in the levels and durations — the shape 'breathes' without ceasing to be reproducible (jitter=0 → no term at all, byte-identical).", "", ""};
    t["STAGES"]["loop"] = LearnEntry{"Runs free (a complex LFO of N segments) ↔ one shot (an envelope — it needs the GATE; it freezes at the last level until the next gate).", "", ""};
    t["STAGES"]["in:gate"] = LearnEntry{"One-shot mode (LOOP off): the rising edge starts a pass. Ignored in loop mode.", "", ""};
    t["STAGES"]["in:reset"] = LearnEntry{"Back to segment 0.", "", ""};
    t["STAGES"]["in:rate_mod"] = LearnEntry{"CV added to RATE.", "", ""};
    t["STAGES"]["out:out"] = LearnEntry{"The function — the contour of the N segments.", "", ""};
    t["STAGES"]["out:eoc"] = LearnEntry{"Pulse at the end of the round (end-of-cycle) — chain it into the RESET of another instance.", "", ""};
    t["STAGES"]["out:step"] = LearnEntry{"Pulse at every segment boundary — STEP → ENVELOPE.gate chains one AD per segment.", "", ""};
    t["DRIFT"]["rate"] = LearnEntry{"Pace of the shared field's walk — on the scale of MINUTES, not of audio.", "", ""};
    t["DRIFT"]["depth"] = LearnEntry{"Span of the walk — how far the field may move away from rest.", "", ""};
    t["DRIFT"]["momentum"] = LearnEntry{"How much the speed of the walk tends to carry on instead of reacting on the spot.", "vel = vel·(0.2+0.78·momentum) + impulse·(1.1−0.75·momentum) — high momentum = a smoother, less nervous trajectory.", ""};
    t["DRIFT"]["stride"] = LearnEntry{"0 = the 4 outputs (A-D) walk almost together; 1 = each goes its own way.", "Each output reads the same field with different WEIGHTS — STRIDE controls how far those weights diverge.", ""};
}

// // ---- familia MODULATE (69 verbetes) ----, En
inline void lote008() {
    LearnTable& t = learnTableEnMutable();
    t["DRIFT"]["bias"] = LearnEntry{"Pushes the field's rest point to one side (it does not stay centred on 0).", "", ""};
    t["DRIFT"]["anchor"] = LearnEntry{"Topology memory — every 8 ticks it records the state as a landmark; with probability ∝ anchor², it returns to the landmark instead of taking a new step.", "anchor=0 is a free walk (it never returns); a high anchor makes the drift orbit landscapes it has already visited instead of wandering forever.", ""};
    t["DRIFT"]["in:advance"] = LearnEntry{"Trigger — forces a step (a cadence per bar/phrase instead of the internal RATE).", "", ""};
    t["DRIFT"]["in:rate_mod"] = LearnEntry{"CV that adds to RATE.", "", ""};
    t["DRIFT"]["out:a"] = LearnEntry{"Correlated output A — it reads the field with a weight of its own.", "", ""};
    t["DRIFT"]["out:b"] = LearnEntry{"Correlated output B — a different weight from A.", "", ""};
    t["DRIFT"]["out:c"] = LearnEntry{"Correlated output C.", "", ""};
    t["DRIFT"]["out:d"] = LearnEntry{"Correlated output D.", "", ""};
    t["DRIFT"]["out:field"] = LearnEntry{"The raw shared walk, without the per-output weights.", "", ""};
    t["DRIFT"]["out:event"] = LearnEntry{"Pulse at every tick of the walk.", "", ""};
    t["CHAOS"]["rate"] = LearnEntry{"Speed of the dynamics — from very slow CV (0.02 Hz) to an audio texture (400 Hz).", "", ""};
    t["CHAOS"]["drive"] = LearnEntry{"Strength of the non-linearity — the higher it is, the harder the system is pulled between the two stable wells.", "", ""};
    t["CHAOS"]["damping"] = LearnEntry{"Damping — high settles into a single well; low lets the system oscillate/\"hunt\" between the two.", "", ""};
    t["CHAOS"]["freeze"] = LearnEntry{"Freezes the dynamics at the current value.", "", ""};
    t["CHAOS"]["in:reseed"] = LearnEntry{"Trigger — repositions x/y at a new random point, without waiting for the system to escape on its own.", "", ""};
    t["CHAOS"]["in:rate_mod"] = LearnEntry{"CV that adds to RATE.", "", ""};
    t["CHAOS"]["out:out"] = LearnEntry{"The position of the system, always in [−1,1] — the double-well chaotic signal.", "Without the periodic \"kick\" (tied to RATE), the system never crosses from one well to the other on its own — it is a deterministic ODE with no forcing.", "Raise DRIVE close to maximum with DAMP low: the system \"hunts\" between the two wells unpredictably."};
    t["SH"]["rate"] = LearnEntry{"Internal clock, used only if TRIG1/2 is free.", "", ""};
    t["SH"]["spread"] = LearnEntry{"Pulls the internal draw from uniform towards bell-shaped — it only affects the channels with no IN connected.", "", ""};
    t["SH"]["slope"] = LearnEntry{"Asymmetry of the slew: >0 it slides down slowly and rises fast (pluck portamento), <0 the opposite, 0 symmetric.", "", ""};
    t["SH"]["slew1"] = LearnEntry{"Slew time of channel 1 up to the sampled value — 0 is an instant step.", "", ""};
    t["SH"]["slew2"] = LearnEntry{"Same as SLW1, channel 2.", "", ""};
    t["SH"]["correlation"] = LearnEntry{"Correlation between the two internal chances: −1 mirrored, 0 independent, 1 twins.", "It only affects the channels using the internal draw (with no IN connected) — with IN1/IN2 patched, CORR has no effect.", "Raise CORR to 1 with both channels on internal: the two start drawing exactly the same value at each pulse."};
    t["SH"]["track1"] = LearnEntry{"TRK1 on: while the trigger stays high, it follows IN1 live (track & hold) instead of sampling only on the edge.", "", ""};
    t["SH"]["track2"] = LearnEntry{"Same as TRK1, channel 2.", "", ""};
    t["SH"]["in:in1"] = LearnEntry{"Source of channel 1 — with no cable, it uses the internal draw.", "", ""};
    t["SH"]["in:trig1"] = LearnEntry{"Trigger of channel 1 — present, it replaces RATE.", "", ""};
    t["SH"]["in:in2"] = LearnEntry{"Source of channel 2 — with no cable, it uses the internal draw (correlatable with channel 1 via CORR).", "", ""};
    t["SH"]["in:trig2"] = LearnEntry{"Trigger of channel 2.", "", ""};
    t["SH"]["out:out1"] = LearnEntry{"Sampled value of channel 1, with SLW1/SLOPE applied.", "", ""};
    t["SH"]["out:out2"] = LearnEntry{"Sampled value of channel 2.", "", ""};
}

// // ---- familia MODULATE (69 verbetes) ----, Fr
inline void lote009() {
    LearnTable& t = learnTableFrMutable();
    t["ENVELOPE"]["attack"] = LearnEntry{"Temps de montée — combien il faut pour atteindre le sommet après le gate.", "", ""};
    t["ENVELOPE"]["decay"] = LearnEntry{"Temps de chute après le sommet (ou jusqu’au SUS, s’il y en a un).", "", ""};
    t["ENVELOPE"]["sustain"] = LearnEntry{"Niveau auquel l’enveloppe se maintient tant que le gate reste ouvert.", "SUS=0 retire le plateau — cela devient un AD (enveloppe de pluck, monte et retombe toute seule).", ""};
    t["ENVELOPE"]["release"] = LearnEntry{"Temps de chute après la fermeture du gate.", "", ""};
    t["ENVELOPE"]["curve"] = LearnEntry{"Forme de la courbe — de concave à convexe.", "Les courbes convexes sonnent plus « frappées » (attaque perçue rapide) ; les concaves, plus douces.", ""};
    t["ENVELOPE"]["mode"] = LearnEntry{"TRIG : bascule ADSR ↔ AD (trigger).", "L’ADSR se maintient tant que le gate est haut ; AD/trigger achève toujours le contour entier, sans tenir compte de la durée du gate.", ""};
    t["ENVELOPE"]["in:in"] = LearnEntry{"Entrée audio — l’ENVELOPE intègre un VCA : elle multiplie l’audio par le contour.", "", ""};
    t["ENVELOPE"]["in:gate"] = LearnEntry{"Gate/trigger qui déclenche l’enveloppe.", "", ""};
    t["ENVELOPE"]["in:time_mod"] = LearnEntry{"CV qui s’ajoute aux temps (ATK/DEC/REL).", "", ""};
    t["ENVELOPE"]["out:out"] = LearnEntry{"Audio × le contour (le VCA intégré).", "", ""};
    t["ENVELOPE"]["loop"] = LearnEntry{"LOOP activé : l’enveloppe recommence seule à la fin — un cycle A·D·R qui joue sans gate (un gate réinitialise la phase). SUS ne tient pas : il devient le niveau entre DEC et REL.", "", ""};
    t["ENVELOPE"]["out:eoc"] = LearnEntry{"Une impulsion à la fin de chaque enveloppe (ou de chaque cycle, avec LOOP) : pour enchaîner des enveloppes, compter des cycles, déclencher le son suivant.", "", ""};
    t["ENVELOPE"]["out:env"] = LearnEntry{"Le contour lui-même, en CV — à brancher pour moduler un autre paramètre (par ex. FILTER.cutoff).", "", ""};
    t["FUNCTION"]["rate"] = LearnEntry{"Vitesse de la rampe — d’un LFO (0,01 Hz) à un oscillateur audio (12 kHz).", "Les mêmes maths à toute vitesse : enveloppe, LFO et oscillateur sont une seule fonction, seule la vitesse change.", "Montez RATE peu à peu dans un patch câblé comme une enveloppe — à un moment la rampe devient un son audible."};
    t["FUNCTION"]["slope"] = LearnEntry{"Forme de la rampe : 0 dent de scie descendante, 0,5 triangle, 1 dent de scie montante.", "", ""};
    t["FUNCTION"]["drift"] = LearnEntry{"Marche lente et corrélée dans la vitesse effective — le temps « respire » sans aucune entrée.", "drift=0 est déterministe.", ""};
    t["FUNCTION"]["sync_enable"] = LearnEntry{"Active la réponse au jack SYNC (il redémarre la phase).", "", ""};
    t["FUNCTION"]["in:rate_mod"] = LearnEntry{"CV 1 V/oct qui multiplie RATE.", "", ""};
    t["FUNCTION"]["in:slope_mod"] = LearnEntry{"CV qui s’ajoute à SLOPE.", "", ""};
    t["FUNCTION"]["in:sync"] = LearnEntry{"Trigger de hard sync (nécessite SYNC activé).", "", ""};
    t["FUNCTION"]["out:uni"] = LearnEntry{"Sortie unipolaire (0..1) — bonne pour une enveloppe/LFO d’amplitude.", "", ""};
    t["FUNCTION"]["out:bi"] = LearnEntry{"Sortie bipolaire (−1..1) — bonne pour une CV de hauteur/FM.", "", ""};
    t["STAGES"]["segments"] = LearnEntry{"Combien de paliers/rampes dans un tour (2–8). Plus de segments = plus de résolution dans la forme.", "", ""};
    t["STAGES"]["rate"] = LearnEntry{"Vitesse du tour en mode LOOP (0,02–20 Hz, +CV). Chaque segment prend (1/rate)/segments, ajusté par TILT.", "", ""};
    t["STAGES"]["contour"] = LearnEntry{"La FORME des niveaux cibles : 0 un escalier montant (0→1), 0,5 une arche (0→1→0), 1 un escalier descendant — un mélange continu. C’est le « dessin » de la fonction.", "Un générateur, pas un éditeur de points de rupture (identité RASGO) : on sculpte la forme avec des macros.", ""};
    t["STAGES"]["curve"] = LearnEntry{"Courbe de transition de chaque segment : <0 exponentielle (rapide→lent), 0 linéaire, >0 logarithmique (lent→rapide). Elle ne fait rien avec HOLD=1 (il n’y a pas de transition).", "", ""};
    t["STAGES"]["hold"] = LearnEntry{"0 = chaque segment GLISSE en douceur vers le niveau suivant (une rampe — enveloppe/LFO) ; 1 = il SAUTE et se maintient (un palier — S&H/séquence) ; entre les deux, il monte en rampe une partie du chemin et maintient le reste.", "C’est le potentiomètre qui fait du STAGES une enveloppe OU un séquenceur sans changer de module.", ""};
    t["STAGES"]["tilt"] = LearnEntry{"Distorsion des durées : <0 les segments du début sont plus longs (attaque lente), >0 ceux de la fin (relâchement lent).", "", ""};
    t["STAGES"]["jitter"] = LearnEntry{"Marche lente SEMÉE dans les niveaux et les durées — la forme « respire » sans cesser d’être reproductible (jitter=0 → aucun terme, identique à l’octet).", "", ""};
    t["STAGES"]["loop"] = LearnEntry{"Tourne librement (un LFO complexe de N segments) ↔ un coup unique (une enveloppe — elle a besoin du GATE ; elle gèle au dernier niveau jusqu’au gate suivant).", "", ""};
    t["STAGES"]["in:gate"] = LearnEntry{"Mode one-shot (LOOP éteint) : le front montant lance un passage. Ignoré en mode loop.", "", ""};
    t["STAGES"]["in:reset"] = LearnEntry{"Retour au segment 0.", "", ""};
    t["STAGES"]["in:rate_mod"] = LearnEntry{"CV ajoutée à RATE.", "", ""};
    t["STAGES"]["out:out"] = LearnEntry{"La fonction — le contour des N segments.", "", ""};
    t["STAGES"]["out:eoc"] = LearnEntry{"Impulsion à la fin du tour (end-of-cycle) — à enchaîner sur le RESET d’une autre instance.", "", ""};
    t["STAGES"]["out:step"] = LearnEntry{"Impulsion à chaque frontière de segment — STEP → ENVELOPE.gate enchaîne un AD par segment.", "", ""};
    t["DRIFT"]["rate"] = LearnEntry{"Rythme de la marche du champ partagé — à l’échelle des MINUTES, pas de l’audio.", "", ""};
    t["DRIFT"]["depth"] = LearnEntry{"Amplitude de la marche — jusqu’où le champ peut s’éloigner du repos.", "", ""};
    t["DRIFT"]["momentum"] = LearnEntry{"À quel point la vitesse de la marche tend à continuer au lieu de réagir sur le coup.", "vel = vel·(0,2+0,78·momentum) + impulsion·(1,1−0,75·momentum) — un momentum élevé = une trajectoire plus douce, moins nerveuse.", ""};
    t["DRIFT"]["stride"] = LearnEntry{"0 = les 4 sorties (A-D) marchent presque ensemble ; 1 = chacune part de son côté.", "Chaque sortie lit le même champ avec des POIDS différents — STRIDE contrôle à quel point ces poids divergent.", ""};
}

// // ---- familia MODULATE (69 verbetes) ----, Fr
inline void lote010() {
    LearnTable& t = learnTableFrMutable();
    t["DRIFT"]["bias"] = LearnEntry{"Pousse le point de repos du champ d’un côté (il ne reste pas centré sur 0).", "", ""};
    t["DRIFT"]["anchor"] = LearnEntry{"Mémoire de topologie — tous les 8 tics il enregistre l’état comme repère ; avec une probabilité ∝ anchor², il revient au repère au lieu de faire un nouveau pas.", "anchor=0 c’est une marche libre (il ne revient jamais) ; un anchor élevé fait orbiter la dérive autour de paysages déjà visités au lieu d’errer indéfiniment.", ""};
    t["DRIFT"]["in:advance"] = LearnEntry{"Trigger — force un pas (une cadence par mesure/phrase au lieu du RATE interne).", "", ""};
    t["DRIFT"]["in:rate_mod"] = LearnEntry{"CV qui s’ajoute à RATE.", "", ""};
    t["DRIFT"]["out:a"] = LearnEntry{"Sortie corrélée A — elle lit le champ avec un poids qui lui est propre.", "", ""};
    t["DRIFT"]["out:b"] = LearnEntry{"Sortie corrélée B — un poids différent d’A.", "", ""};
    t["DRIFT"]["out:c"] = LearnEntry{"Sortie corrélée C.", "", ""};
    t["DRIFT"]["out:d"] = LearnEntry{"Sortie corrélée D.", "", ""};
    t["DRIFT"]["out:field"] = LearnEntry{"La marche partagée brute, sans les poids par sortie.", "", ""};
    t["DRIFT"]["out:event"] = LearnEntry{"Impulsion à chaque tic de la marche.", "", ""};
    t["CHAOS"]["rate"] = LearnEntry{"Vitesse de la dynamique — d’une CV très lente (0,02 Hz) à une texture audio (400 Hz).", "", ""};
    t["CHAOS"]["drive"] = LearnEntry{"Force de la non-linéarité — plus elle est élevée, plus le système est tiré fort entre les deux puits stables.", "", ""};
    t["CHAOS"]["damping"] = LearnEntry{"Amortissement — élevé, il se pose dans un seul puits ; faible, il laisse le système osciller/« chasser » entre les deux.", "", ""};
    t["CHAOS"]["freeze"] = LearnEntry{"Gèle la dynamique à la valeur actuelle.", "", ""};
    t["CHAOS"]["in:reseed"] = LearnEntry{"Trigger — repositionne x/y en un nouveau point aléatoire, sans attendre que le système s’échappe tout seul.", "", ""};
    t["CHAOS"]["in:rate_mod"] = LearnEntry{"CV qui s’ajoute à RATE.", "", ""};
    t["CHAOS"]["out:out"] = LearnEntry{"La position du système, toujours dans [−1,1] — le signal chaotique à double puits.", "Sans le « coup de pied » périodique (lié à RATE), le système ne passe jamais d’un puits à l’autre tout seul — c’est une EDO déterministe sans forçage.", "Montez DRIVE près du maximum avec DAMP faible : le système « chasse » entre les deux puits de façon imprévisible."};
    t["SH"]["rate"] = LearnEntry{"Horloge interne, utilisée seulement si TRIG1/2 est libre.", "", ""};
    t["SH"]["spread"] = LearnEntry{"Tire le tirage interne de l’uniforme vers la cloche — il n’affecte que les canaux sans IN branchée.", "", ""};
    t["SH"]["slope"] = LearnEntry{"Asymétrie du slew : >0 il descend lentement et monte vite (portamento de pluck), <0 l’inverse, 0 symétrique.", "", ""};
    t["SH"]["slew1"] = LearnEntry{"Temps de slew du canal 1 jusqu’à la valeur échantillonnée — 0 c’est un palier instantané.", "", ""};
    t["SH"]["slew2"] = LearnEntry{"Comme SLW1, canal 2.", "", ""};
    t["SH"]["correlation"] = LearnEntry{"Corrélation entre les deux hasards internes : −1 en miroir, 0 indépendants, 1 jumeaux.", "Elle n’affecte que les canaux qui utilisent le tirage interne (sans IN branchée) — avec IN1/IN2 câblées, CORR n’a aucun effet.", "Montez CORR à 1 avec les deux canaux en interne : tous deux se mettent à tirer exactement la même valeur à chaque impulsion."};
    t["SH"]["track1"] = LearnEntry{"TRK1 activé : tant que le trigger reste haut, il suit IN1 en direct (track & hold) au lieu d’échantillonner seulement sur le front.", "", ""};
    t["SH"]["track2"] = LearnEntry{"Comme TRK1, canal 2.", "", ""};
    t["SH"]["in:in1"] = LearnEntry{"Source du canal 1 — sans câble, il utilise le tirage interne.", "", ""};
    t["SH"]["in:trig1"] = LearnEntry{"Trigger du canal 1 — présent, il remplace RATE.", "", ""};
    t["SH"]["in:in2"] = LearnEntry{"Source du canal 2 — sans câble, il utilise le tirage interne (corrélable au canal 1 via CORR).", "", ""};
    t["SH"]["in:trig2"] = LearnEntry{"Trigger du canal 2.", "", ""};
    t["SH"]["out:out1"] = LearnEntry{"Valeur échantillonnée du canal 1, avec SLW1/SLOPE appliqués.", "", ""};
    t["SH"]["out:out2"] = LearnEntry{"Valeur échantillonnée du canal 2.", "", ""};
}

// // ---- familia MODULATE (69 verbetes) ----, Es
inline void lote011() {
    LearnTable& t = learnTableEsMutable();
    t["ENVELOPE"]["attack"] = LearnEntry{"Tiempo de subida — cuánto tarda en llegar al pico tras el gate.", "", ""};
    t["ENVELOPE"]["decay"] = LearnEntry{"Tiempo de caída tras el pico (o hasta SUS, si lo hay).", "", ""};
    t["ENVELOPE"]["sustain"] = LearnEntry{"Nivel en el que la envolvente se sostiene mientras el gate está activo.", "SUS=0 quita el plató — se vuelve un AD (envolvente de pluck, sube y cae sola).", ""};
    t["ENVELOPE"]["release"] = LearnEntry{"Tiempo de caída después de que el gate se apaga.", "", ""};
    t["ENVELOPE"]["curve"] = LearnEntry{"Forma de la curva — de cóncava a convexa.", "Las curvas convexas suenan más \"golpeadas\" (ataque percibido rápido); las cóncavas, más suaves.", ""};
    t["ENVELOPE"]["mode"] = LearnEntry{"TRIG: alterna ADSR ↔ AD (trigger).", "El ADSR se sostiene mientras el gate está alto; AD/trigger siempre completa el contorno entero, ignorando cuánto dura el gate.", ""};
    t["ENVELOPE"]["in:in"] = LearnEntry{"Entrada de audio — el ENVELOPE lleva un VCA incorporado: multiplica el audio por el contorno.", "", ""};
    t["ENVELOPE"]["in:gate"] = LearnEntry{"Gate/trigger que dispara la envolvente.", "", ""};
    t["ENVELOPE"]["in:time_mod"] = LearnEntry{"CV que se suma a los tiempos (ATK/DEC/REL).", "", ""};
    t["ENVELOPE"]["out:out"] = LearnEntry{"Audio × el contorno (el VCA incorporado).", "", ""};
    t["ENVELOPE"]["loop"] = LearnEntry{"LOOP activado: la envolvente vuelve a empezar sola al terminar — un ciclo A·D·R que suena sin gate (un gate reinicia la fase). SUS no sostiene: pasa a ser el nivel entre DEC y REL.", "", ""};
    t["ENVELOPE"]["out:eoc"] = LearnEntry{"Un pulso al final de cada envolvente (o de cada ciclo, con LOOP): para encadenar envolventes, contar ciclos, disparar el siguiente sonido.", "", ""};
    t["ENVELOPE"]["out:env"] = LearnEntry{"El contorno en sí, como CV — conectable para modular otro parámetro (p. ej. FILTER.cutoff).", "", ""};
    t["FUNCTION"]["rate"] = LearnEntry{"Velocidad de la rampa — de LFO (0,01 Hz) a oscilador de audio (12 kHz).", "La misma matemática a cualquier velocidad: envolvente, LFO y oscilador son la misma función, sólo cambia la velocidad.", "Suba RATE poco a poco en un patch cableado como envolvente — en algún punto la rampa se vuelve tono audible."};
    t["FUNCTION"]["slope"] = LearnEntry{"Forma de la rampa: 0 diente de sierra descendente, 0,5 triángulo, 1 diente de sierra ascendente.", "", ""};
    t["FUNCTION"]["drift"] = LearnEntry{"Paseo lento y correlacionado en la velocidad efectiva — el tiempo \"respira\" sin ninguna entrada.", "drift=0 es determinista.", ""};
    t["FUNCTION"]["sync_enable"] = LearnEntry{"Activa la respuesta al jack SYNC (reinicia la fase).", "", ""};
    t["FUNCTION"]["in:rate_mod"] = LearnEntry{"CV 1 V/oct que multiplica RATE.", "", ""};
    t["FUNCTION"]["in:slope_mod"] = LearnEntry{"CV que se suma a SLOPE.", "", ""};
    t["FUNCTION"]["in:sync"] = LearnEntry{"Trigger de hard sync (necesita SYNC activado).", "", ""};
    t["FUNCTION"]["out:uni"] = LearnEntry{"Salida unipolar (0..1) — buena para envolvente/LFO de amplitud.", "", ""};
    t["FUNCTION"]["out:bi"] = LearnEntry{"Salida bipolar (−1..1) — buena para CV de altura/FM.", "", ""};
    t["STAGES"]["segments"] = LearnEntry{"Cuántos escalones/rampas en la vuelta (2–8). Más segmentos = más resolución en la forma.", "", ""};
    t["STAGES"]["rate"] = LearnEntry{"Velocidad de la vuelta en modo LOOP (0,02–20 Hz, +CV). Cada segmento tarda (1/rate)/segments, ajustado por TILT.", "", ""};
    t["STAGES"]["contour"] = LearnEntry{"La FORMA de los niveles objetivo: 0 una escalera ascendente (0→1), 0,5 un arco (0→1→0), 1 una escalera descendente — una mezcla continua. Es el 'dibujo' de la función.", "Un generador, no un editor de puntos de ruptura (identidad RASGO): la forma se esculpe con macros.", ""};
    t["STAGES"]["curve"] = LearnEntry{"Curva de transición de cada segmento: <0 exponencial (rápido→lento), 0 lineal, >0 logarítmica (lento→rápido). No hace nada con HOLD=1 (no hay transición).", "", ""};
    t["STAGES"]["hold"] = LearnEntry{"0 = cada segmento DESLIZA suave hasta el nivel siguiente (una rampa — envolvente/LFO); 1 = SALTA y se sostiene (un escalón — S&H/secuencia); en medio, sube en rampa parte del camino y sostiene el resto.", "Es el mando que convierte el STAGES en envolvente O en secuenciador sin cambiar de módulo.", ""};
    t["STAGES"]["tilt"] = LearnEntry{"Distorsión de las duraciones: <0 los segmentos del principio más largos (ataque lento), >0 los del final (relajo lento).", "", ""};
    t["STAGES"]["jitter"] = LearnEntry{"Paseo lento SEMBRADO en los niveles y las duraciones — la forma 'respira' sin dejar de ser reproducible (jitter=0 → sin término, idéntico byte a byte).", "", ""};
    t["STAGES"]["loop"] = LearnEntry{"Corre libre (un LFO complejo de N segmentos) ↔ un disparo (una envolvente — necesita el GATE; se congela en el último nivel hasta el próximo gate).", "", ""};
    t["STAGES"]["in:gate"] = LearnEntry{"Modo one-shot (LOOP apagado): el flanco de subida inicia una pasada. Ignorado en modo loop.", "", ""};
    t["STAGES"]["in:reset"] = LearnEntry{"Vuelve al segmento 0.", "", ""};
    t["STAGES"]["in:rate_mod"] = LearnEntry{"CV sumada a RATE.", "", ""};
    t["STAGES"]["out:out"] = LearnEntry{"La función — el contorno de los N segmentos.", "", ""};
    t["STAGES"]["out:eoc"] = LearnEntry{"Pulso al final de la vuelta (end-of-cycle) — encadénelo al RESET de otra instancia.", "", ""};
    t["STAGES"]["out:step"] = LearnEntry{"Pulso en cada frontera de segmento — STEP → ENVELOPE.gate encadena un AD por segmento.", "", ""};
    t["DRIFT"]["rate"] = LearnEntry{"Ritmo del paseo del campo compartido — en escala de MINUTOS, no de audio.", "", ""};
    t["DRIFT"]["depth"] = LearnEntry{"Alcance del paseo — cuánto puede alejarse el campo del reposo.", "", ""};
    t["DRIFT"]["momentum"] = LearnEntry{"Cuánto tiende la velocidad del paseo a continuar en vez de reaccionar al instante.", "vel = vel·(0,2+0,78·momentum) + impulso·(1,1−0,75·momentum) — momentum alto = trayectoria más suave, menos nerviosa.", ""};
    t["DRIFT"]["stride"] = LearnEntry{"0 = las 4 salidas (A-D) andan casi juntas; 1 = cada una por su lado.", "Cada salida lee el mismo campo con PESOS distintos — STRIDE controla cuánto divergen esos pesos.", ""};
}

// // ---- familia MODULATE (69 verbetes) ----, Es
inline void lote012() {
    LearnTable& t = learnTableEsMutable();
    t["DRIFT"]["bias"] = LearnEntry{"Empuja el reposo del campo hacia un lado (no queda centrado en 0).", "", ""};
    t["DRIFT"]["anchor"] = LearnEntry{"Memoria de topología — cada 8 tics graba el estado como hito; con probabilidad ∝ anchor², vuelve al hito en vez de dar un paso nuevo.", "anchor=0 es paseo libre (nunca vuelve); un anchor alto hace que la deriva orbite paisajes ya visitados en vez de vagar para siempre.", ""};
    t["DRIFT"]["in:advance"] = LearnEntry{"Trigger — fuerza un paso (una cadencia por compás/frase en vez del RATE interno).", "", ""};
    t["DRIFT"]["in:rate_mod"] = LearnEntry{"CV que se suma a RATE.", "", ""};
    t["DRIFT"]["out:a"] = LearnEntry{"Salida correlacionada A — lee el campo con un peso propio.", "", ""};
    t["DRIFT"]["out:b"] = LearnEntry{"Salida correlacionada B — peso distinto de A.", "", ""};
    t["DRIFT"]["out:c"] = LearnEntry{"Salida correlacionada C.", "", ""};
    t["DRIFT"]["out:d"] = LearnEntry{"Salida correlacionada D.", "", ""};
    t["DRIFT"]["out:field"] = LearnEntry{"El paseo crudo compartido, sin los pesos por salida.", "", ""};
    t["DRIFT"]["out:event"] = LearnEntry{"Pulso en cada tic del paseo.", "", ""};
    t["CHAOS"]["rate"] = LearnEntry{"Velocidad de la dinámica — de CV muy lenta (0,02 Hz) a textura de audio (400 Hz).", "", ""};
    t["CHAOS"]["drive"] = LearnEntry{"Fuerza de la no linealidad — cuanto más alta, con más fuerza se tira el sistema entre los dos pozos estables.", "", ""};
    t["CHAOS"]["damping"] = LearnEntry{"Amortiguamiento — alto se asienta en un solo pozo; bajo deja al sistema oscilar/\"cazar\" entre los dos.", "", ""};
    t["CHAOS"]["freeze"] = LearnEntry{"Congela la dinámica en el valor actual.", "", ""};
    t["CHAOS"]["in:reseed"] = LearnEntry{"Trigger — reposiciona x/y en un punto nuevo aleatorio, sin esperar a que el sistema escape solo.", "", ""};
    t["CHAOS"]["in:rate_mod"] = LearnEntry{"CV que se suma a RATE.", "", ""};
    t["CHAOS"]["out:out"] = LearnEntry{"La posición del sistema, siempre en [−1,1] — la señal caótica de pozo doble.", "Sin el \"empujón\" periódico (ligado a RATE), el sistema nunca cruza de un pozo al otro por sí solo — es una EDO determinista sin forzamiento.", "Suba DRIVE cerca del máximo con DAMP bajo: el sistema \"caza\" entre los dos pozos de forma imprevisible."};
    t["SH"]["rate"] = LearnEntry{"Reloj interno, usado sólo si TRIG1/2 está libre.", "", ""};
    t["SH"]["spread"] = LearnEntry{"Tira el sorteo interno de uniforme hacia campana — sólo afecta a los canales sin IN conectada.", "", ""};
    t["SH"]["slope"] = LearnEntry{"Asimetría del deslizamiento: >0 baja despacio y sube rápido (portamento de pluck), <0 lo contrario, 0 simétrico.", "", ""};
    t["SH"]["slew1"] = LearnEntry{"Tiempo de deslizamiento del canal 1 hasta el valor muestreado — 0 es escalón instantáneo.", "", ""};
    t["SH"]["slew2"] = LearnEntry{"Igual que SLW1, canal 2.", "", ""};
    t["SH"]["correlation"] = LearnEntry{"Correlación entre los dos azares internos: −1 en espejo, 0 independientes, 1 gemelos.", "Sólo afecta a los canales que usan el sorteo interno (sin IN conectada) — con IN1/IN2 cableadas, CORR no tiene efecto.", "Suba CORR a 1 con los dos canales en interno: los dos pasan a sortear exactamente el mismo valor en cada pulso."};
    t["SH"]["track1"] = LearnEntry{"TRK1 activado: mientras el trigger está alto, sigue IN1 en vivo (track & hold) en vez de muestrear sólo en el flanco.", "", ""};
    t["SH"]["track2"] = LearnEntry{"Igual que TRK1, canal 2.", "", ""};
    t["SH"]["in:in1"] = LearnEntry{"Fuente del canal 1 — sin cable, usa el sorteo interno.", "", ""};
    t["SH"]["in:trig1"] = LearnEntry{"Trigger del canal 1 — si está presente, sustituye a RATE.", "", ""};
    t["SH"]["in:in2"] = LearnEntry{"Fuente del canal 2 — sin cable, usa el sorteo interno (correlacionable con el canal 1 vía CORR).", "", ""};
    t["SH"]["in:trig2"] = LearnEntry{"Trigger del canal 2.", "", ""};
    t["SH"]["out:out1"] = LearnEntry{"Valor muestreado del canal 1, con SLW1/SLOPE aplicados.", "", ""};
    t["SH"]["out:out2"] = LearnEntry{"Valor muestreado del canal 2.", "", ""};
}

// // ---- familia OUT (47 verbetes) ----, En
inline void lote013() {
    LearnTable& t = learnTableEnMutable();
    t["MIXER"]["gain1"] = LearnEntry{"Gain of channel 1, in dB.", "", ""};
    t["MIXER"]["pan1"] = LearnEntry{"Stereo position of channel 1 (constant-power law). Outside the STAGE's MANUAL, it is the channel's home; the dot on the knob's rim shows where it is now.", "", ""};
    t["MIXER"]["mute1"] = LearnEntry{"Silences channel 1 without touching GAIN.", "", ""};
    t["MIXER"]["in:ch1"] = LearnEntry{"Audio input of channel 1.", "", ""};
    t["MIXER"]["gain2"] = LearnEntry{"Gain of channel 2, in dB.", "", ""};
    t["MIXER"]["pan2"] = LearnEntry{"Stereo position of channel 2. Outside MANUAL, it is the home; the dot on the rim shows where it is now.", "", ""};
    t["MIXER"]["mute2"] = LearnEntry{"Silences channel 2.", "", ""};
    t["MIXER"]["in:ch2"] = LearnEntry{"Audio input of channel 2.", "", ""};
    t["MIXER"]["gain3"] = LearnEntry{"Gain of channel 3, in dB.", "", ""};
    t["MIXER"]["pan3"] = LearnEntry{"Stereo position of channel 3. Outside MANUAL, it is the home; the dot on the rim shows where it is now.", "", ""};
    t["MIXER"]["mute3"] = LearnEntry{"Silences channel 3.", "", ""};
    t["MIXER"]["in:ch3"] = LearnEntry{"Audio input of channel 3.", "", ""};
    t["MIXER"]["gain4"] = LearnEntry{"Gain of channel 4, in dB.", "", ""};
    t["MIXER"]["pan4"] = LearnEntry{"Stereo position of channel 4. Outside MANUAL, it is the home; the dot on the rim shows where it is now.", "", ""};
    t["MIXER"]["mute4"] = LearnEntry{"Silences channel 4.", "", ""};
    t["MIXER"]["in:ch4"] = LearnEntry{"Audio input of channel 4.", "", ""};
    t["MIXER"]["out_gain"] = LearnEntry{"Output bus gain — after the sum of the 4 channels.", "", ""};
    t["MIXER"]["out:out"] = LearnEntry{"Stereo sum of the 4 channels — normally goes to the MASTER.", "", ""};
    t["MIXER"]["stage"] = LearnEntry{"STAGE: MANUAL (PAN is the place), RODA (wheel), CÂNONE (canon), GESTO (gesture) or PÊNDULO (pendulum). Outside MANUAL, PAN becomes the home and a mobile balances the stage by the weight of the sound: the loudest stays near the centre, the light one moves.", "", ""};
    t["MIXER"]["stage_rate"] = LearnEntry{"Speed of the STAGE path (period from 60 s to 6 s).", "", ""};
    t["MIXER"]["stage_width"] = LearnEntry{"Width of the path around the homes; the stage never goes beyond 0.55.", "", ""};
    t["MIXER"]["in:pan1"] = LearnEntry{"Pan CV for channel 1 (−1..+1), added to its place.", "", ""};
    t["MIXER"]["in:pan2"] = LearnEntry{"Pan CV for channel 2.", "", ""};
    t["MIXER"]["in:pan3"] = LearnEntry{"Pan CV for channel 3.", "", ""};
    t["MIXER"]["in:pan4"] = LearnEntry{"Pan CV for channel 4.", "", ""};
    t["MIXER"]["in:phrase"] = LearnEntry{"Phrase trigger: in GESTO, each pulse sends one channel to a new place that rebalances the stage.", "", ""};
    t["MASTER"]["gain"] = LearnEntry{"Final gain — after it, only the output protection (DC block + limiter) and the speakers.", "The VU meter shows the recent peak relative to the −1 dBFS ceiling; the square on the right lights up when the limiter really did have to hold something back.", ""};
    t["MASTER"]["width"] = LearnEntry{"Stereo width (mid/side) — 0 is mono, 1 is normal, 2 is double the side.", "It does nothing when the source is MONO, and that is not a fault: width works on the SIDE (the difference between the channels), and in a signal where L = R the side is zero. Most modules are mono — to hear WIDTH, feed the MASTER with two different sources, one per channel, or with a stereo output module such as the HALL.", ""};
    t["MASTER"]["mono"] = LearnEntry{"Forces L=R=(L+R)/2 — mono compatibility check.", "", ""};
    t["MASTER"]["dc_block"] = LearnEntry{"DC block (high-pass ~5 Hz) — removes offset that is not sound, it would only heat the limiter for nothing.", "", ""};
    t["MASTER"]["limit"] = LearnEntry{"Look-ahead limiter — it holds the peak BEFORE it arrives, without distorting the transient.", "The detector looks at the LARGER of the sample peak and an estimate of the peak BETWEEN samples — a peak that the sample alone would not see is caught too.", ""};
    t["MASTER"]["body_guard"] = LearnEntry{"BODY — body governor. It only acts on sound that is LOUD, SUSTAINED and CONCENTRATED in the 2.5 to 8 kHz band, which is where the ear tires and hurts.", "Slow attack (~250 ms) and a high threshold, on purpose: transient, rhythm and bursts of noise go through untouched — only what STAYS PUT, loud and concentrated there, trips it (a self-oscillating filter, a held square, locked folding). When it trips, it applies a few dB of high-shelf, following along. On the overwhelming majority of material it does NOT act, and that is why turning the knob usually changes nothing. The orange mark on the LEFT tip of the VU lights up when it really is acting — without it, a control that works in silence is indistinguishable from a broken one.", "put a FILTER into self-oscillation in the 3–5 kHz band and let it ring: that is where BODY shows what it is for. Compare it at 0 (exact bypass) and at 1."};
    t["MASTER"]["in:in"] = LearnEntry{"Stereo input — normally comes from the MIXER.", "", ""};
    t["MASTER"]["out:out"] = LearnEntry{"Final output, stereo.", "", ""};
    t["MASTER"]["out:level"] = LearnEntry{"Output peak with decay (~300 ms), 0..1 — CV for a module to FOLLOW the master's own volume.", "", ""};
    t["SCOPE"]["trigger"] = LearnEntry{"Trigger level of the comparator.", "", ""};
    t["SCOPE"]["edge"] = LearnEntry{"Triggers on the falling edge (on) or the rising edge (off).", "", ""};
    t["SCOPE"]["reject"] = LearnEntry{"Hysteresis zone around the trigger level — avoids multiple triggering from noise near the threshold.", "", ""};
    t["SCOPE"]["response"] = LearnEntry{"Speed of the LVL/BRT/PIT followers — attack always much faster than the release.", "", ""};
    t["SCOPE"]["hold"] = LearnEntry{"Freezes LVL/BRT/PIT at the current value.", "", ""};
}

// // ---- familia OUT (47 verbetes) ----, En
inline void lote014() {
    LearnTable& t = learnTableEnMutable();
    t["SCOPE"]["sens"] = LearnEntry{"Sensitivity of the ONSET (attack) detector: high = triggers on any rise in amplitude; low = only on strong attacks. Fast envelope vs slow.", "", ""};
    t["SCOPE"]["in:in"] = LearnEntry{"Signal to analyse/display.", "", ""};
    t["SCOPE"]["in:ext"] = LearnEntry{"External trigger source — with no cable, TRIG uses IN itself.", "", ""};
    t["SCOPE"]["out:thru"] = LearnEntry{"IN copied unchanged — it is what the panel Display draws.", "", ""};
    t["SCOPE"]["out:trig"] = LearnEntry{"Pulse when IN crosses TRIGGER in the direction of EDGE.", "", ""};
    t["SCOPE"]["out:level"] = LearnEntry{"Signal peak, as CV — the scope's measurement goes back into the patch.", "", ""};
    t["SCOPE"]["out:bright"] = LearnEntry{"Spectral centroid (treble↔bass), as CV — the higher it is, the brighter the signal.", "Computed by a simple differentiator (derivative energy / signal energy, Parseval) — no FFT, RT-safe.", ""};
    t["SCOPE"]["out:pitch"] = LearnEntry{"Detected pitch in 1 V/oct — autocorrelation (YIN) on a decimated signal, robust to harmonics (saw, chord). Range ~53–1000 Hz; noise → 0.", "The earlier ZCR reported the wrong octave on rich sound; YIN finds the period through the normalised cumulative difference.", "SCOPE.pitch → OSC.pitch: a second oscillator tunes to the pitch of the input."};
    t["SCOPE"]["out:onset"] = LearnEntry{"Pulse at every ATTACK/transient of the signal (fast envelope > slow × SENS). A gate of ~2 ms; it does not trigger on a steady tone.", "It is the classic transient detector (Maths ch2/3 for audio). Steady noise does not trigger it.", "SCOPE.onset ← a drum line → triggers an ENVELOPE/LPG in the metre of the audio; or re-triggers the SAMPLER."};
    t["SCOPE"]["pit_oct"] = LearnEntry{"Transposes PIT by whole octaves (−2..+2) — the oscillator that follows the input plays below or above it.", "", ""};
    t["SCOPE"]["pit_keep"] = LearnEntry{"On: in silence and noise, PIT holds the last reliable pitch. Off (default): PIT returns to 0 (110 Hz).", "Without KEEP, an oscillator patched to PIT drops to a low A at every pause in the input.", ""};
    t["SCOPE"]["out:conf"] = LearnEntry{"Gate that stays on while PIT is reliable (stable period and level above silence).", "", "SCOPE.conf → the VCA or LPG of the voice following PIT: it only sounds when there is a note at the input."};
    t["NOTE-OUT"]["in:gate"] = LearnEntry{"Gate/trigger of the voice to capture — the falling edge closes the complete note.", "", ""};
    t["NOTE-OUT"]["in:pitch"] = LearnEntry{"1 V/oct CV of the voice — captured at the instant the gate turns on.", "", ""};
    t["NOTE-OUT"]["in:velocity"] = LearnEntry{"Velocity (0-1) — captured at the instant the gate turns on; with no cable, 1.0.", "", ""};
    t["NOTE-OUT"]["in:accent"] = LearnEntry{"Accent — captured at the instant the gate turns on.", "", ""};
    t["NOTE-OUT"]["out:gate_thru"] = LearnEntry{"Exact copy of GATE — you need to chain through here for the NOTE-OUT to sit on the patch's real path.", "The engine only processes modules that reach the active sink (orphans cost no DSP) — without that chaining, the NOTE-OUT never runs.", "Patch SOMETHING.gate → NOTE-OUT.gate → NOTE-OUT.gate_thru → ENVELOPE.gate: the note keeps sounding the same, and now it is recorded in the MUSICAL SCORE."};
    t["NOTE-OUT"]["out:pitch_thru"] = LearnEntry{"Exact copy of PITCH — same reason as GTHR.", "", ""};
}

// // ---- familia OUT (47 verbetes) ----, Fr
inline void lote015() {
    LearnTable& t = learnTableFrMutable();
    t["MIXER"]["gain1"] = LearnEntry{"Gain du canal 1, en dB.", "", ""};
    t["MIXER"]["pan1"] = LearnEntry{"Position stéréo du canal 1 (loi de puissance constante). Hors du MANUAL de la SCÈNE, c’est la maison du canal ; le point sur le bord du bouton montre où il est maintenant.", "", ""};
    t["MIXER"]["mute1"] = LearnEntry{"Coupe le canal 1 sans toucher au GAIN.", "", ""};
    t["MIXER"]["in:ch1"] = LearnEntry{"Entrée audio du canal 1.", "", ""};
    t["MIXER"]["gain2"] = LearnEntry{"Gain du canal 2, en dB.", "", ""};
    t["MIXER"]["pan2"] = LearnEntry{"Position stéréo du canal 2. Hors du MANUAL, c’est la maison ; le point sur le bord montre où il est maintenant.", "", ""};
    t["MIXER"]["mute2"] = LearnEntry{"Coupe le canal 2.", "", ""};
    t["MIXER"]["in:ch2"] = LearnEntry{"Entrée audio du canal 2.", "", ""};
    t["MIXER"]["gain3"] = LearnEntry{"Gain du canal 3, en dB.", "", ""};
    t["MIXER"]["pan3"] = LearnEntry{"Position stéréo du canal 3. Hors du MANUAL, c’est la maison ; le point sur le bord montre où il est maintenant.", "", ""};
    t["MIXER"]["mute3"] = LearnEntry{"Coupe le canal 3.", "", ""};
    t["MIXER"]["in:ch3"] = LearnEntry{"Entrée audio du canal 3.", "", ""};
    t["MIXER"]["gain4"] = LearnEntry{"Gain du canal 4, en dB.", "", ""};
    t["MIXER"]["pan4"] = LearnEntry{"Position stéréo du canal 4. Hors du MANUAL, c’est la maison ; le point sur le bord montre où il est maintenant.", "", ""};
    t["MIXER"]["mute4"] = LearnEntry{"Coupe le canal 4.", "", ""};
    t["MIXER"]["in:ch4"] = LearnEntry{"Entrée audio du canal 4.", "", ""};
    t["MIXER"]["out_gain"] = LearnEntry{"Gain du bus de sortie — après la somme des 4 canaux.", "", ""};
    t["MIXER"]["out:out"] = LearnEntry{"Somme stéréo des 4 canaux — va normalement au MASTER.", "", ""};
    t["MIXER"]["stage"] = LearnEntry{"SCÈNE : MANUAL (le PAN est la place), RODA (roue), CÂNONE (canon), GESTO (geste) ou PÊNDULO (pendule). Hors MANUAL, le PAN devient la maison et un mobile équilibre la scène par le poids du son : le plus fort reste près du centre, le léger se déplace.", "", ""};
    t["MIXER"]["stage_rate"] = LearnEntry{"Vitesse du trajet de la SCÈNE (période de 60 s à 6 s).", "", ""};
    t["MIXER"]["stage_width"] = LearnEntry{"Ouverture du trajet autour des maisons ; la scène ne dépasse jamais 0,55.", "", ""};
    t["MIXER"]["in:pan1"] = LearnEntry{"CV de panoramique du canal 1 (−1..+1), ajoutée à sa place.", "", ""};
    t["MIXER"]["in:pan2"] = LearnEntry{"CV de panoramique du canal 2.", "", ""};
    t["MIXER"]["in:pan3"] = LearnEntry{"CV de panoramique du canal 3.", "", ""};
    t["MIXER"]["in:pan4"] = LearnEntry{"CV de panoramique du canal 4.", "", ""};
    t["MIXER"]["in:phrase"] = LearnEntry{"Déclencheur de phrase : en GESTO, chaque impulsion envoie un canal à une nouvelle place qui rééquilibre la scène.", "", ""};
    t["MASTER"]["gain"] = LearnEntry{"Gain final — après lui, seulement la protection de sortie (blocage DC + limiteur) et les enceintes.", "Le vumètre montre le pic récent par rapport au plafond de −1 dBFS ; le carré à droite s’allume quand le limiteur a vraiment dû retenir quelque chose.", ""};
    t["MASTER"]["width"] = LearnEntry{"Largeur stéréo (mid/side) — 0 c’est mono, 1 c’est normal, 2 c’est le double de côté.", "Elle ne fait rien quand la source est MONO, et ce n’est pas un défaut : la largeur agit sur le CÔTÉ (la différence entre les canaux), et dans un signal où L = R le côté vaut zéro. La plupart des modules sont mono — pour entendre le WIDTH, alimentez le MASTER avec deux sources différentes, une par canal, ou avec un module de sortie stéréo comme le HALL.", ""};
    t["MASTER"]["mono"] = LearnEntry{"Force L=R=(L+R)/2 — vérification de compatibilité mono.", "", ""};
    t["MASTER"]["dc_block"] = LearnEntry{"Blocage DC (passe-haut ~5 Hz) — retire l’offset qui n’est pas du son, il ne ferait que chauffer le limiteur pour rien.", "", ""};
    t["MASTER"]["limit"] = LearnEntry{"Limiteur à look-ahead — il retient le pic AVANT son arrivée, sans déformer le transitoire.", "Le détecteur regarde le PLUS GRAND entre le pic d’échantillon et une estimation du pic ENTRE les échantillons — un pic que l’échantillon seul ne verrait pas est attrapé aussi.", ""};
    t["MASTER"]["body_guard"] = LearnEntry{"BODY — gouverneur de corps. Il n’agit que sur un son FORT, SOUTENU et CONCENTRÉ dans la bande de 2,5 à 8 kHz, là où l’oreille se fatigue et souffre.", "Attaque lente (~250 ms) et seuil élevé, exprès : transitoire, rythme et rafale de bruit passent intacts — seul ce qui RESTE FIXE, fort et concentré là, le déclenche (filtre en auto-oscillation, carrée tenue, folding bloqué). Quand il se déclenche, il applique quelques dB de high-shelf, en accompagnant. Sur l’immense majorité du matériau il n’agit PAS, et c’est pourquoi tourner le potentiomètre ne change souvent rien. La marque orange à la pointe GAUCHE du vumètre s’allume quand il agit vraiment — sans elle, un contrôle qui travaille en silence est indiscernable d’un contrôle cassé.", "mettez un FILTER en auto-oscillation dans la bande 3–5 kHz et laissez-le sonner : c’est là que le BODY montre à quoi il sert. Comparez-le à 0 (bypass exact) et à 1."};
    t["MASTER"]["in:in"] = LearnEntry{"Entrée stéréo — vient normalement du MIXER.", "", ""};
    t["MASTER"]["out:out"] = LearnEntry{"Sortie finale, stéréo.", "", ""};
    t["MASTER"]["out:level"] = LearnEntry{"Pic de sortie avec décroissance (~300 ms), 0..1 — CV pour qu’un module SUIVE le volume du master lui-même.", "", ""};
    t["SCOPE"]["trigger"] = LearnEntry{"Niveau de déclenchement du comparateur.", "", ""};
    t["SCOPE"]["edge"] = LearnEntry{"Déclenche sur le front descendant (activé) ou montant (désactivé).", "", ""};
    t["SCOPE"]["reject"] = LearnEntry{"Zone d’hystérésis autour du niveau de déclenchement — évite les déclenchements multiples dus au bruit près du seuil.", "", ""};
    t["SCOPE"]["response"] = LearnEntry{"Vitesse des suiveurs LVL/BRT/PIT — attaque toujours bien plus rapide que le relâchement.", "", ""};
    t["SCOPE"]["hold"] = LearnEntry{"Gèle LVL/BRT/PIT à la valeur actuelle.", "", ""};
}

// // ---- familia OUT (47 verbetes) ----, Fr
inline void lote016() {
    LearnTable& t = learnTableFrMutable();
    t["SCOPE"]["sens"] = LearnEntry{"Sensibilité du détecteur d’ONSET (attaque) : élevée = déclenche à toute montée d’amplitude ; basse = seulement sur les attaques fortes. Enveloppe rapide contre lente.", "", ""};
    t["SCOPE"]["in:in"] = LearnEntry{"Signal à analyser/afficher.", "", ""};
    t["SCOPE"]["in:ext"] = LearnEntry{"Source de déclenchement externe — sans câble, TRIG utilise IN lui-même.", "", ""};
    t["SCOPE"]["out:thru"] = LearnEntry{"IN copiée sans modification — c’est ce que dessine l’afficheur du panneau.", "", ""};
    t["SCOPE"]["out:trig"] = LearnEntry{"Impulsion quand IN traverse TRIGGER dans le sens d’EDGE.", "", ""};
    t["SCOPE"]["out:level"] = LearnEntry{"Pic du signal, en CV — la mesure du scope retourne dans le patch.", "", ""};
    t["SCOPE"]["out:bright"] = LearnEntry{"Centroïde spectral (aigu↔grave), en CV — plus il est haut, plus le signal est brillant.", "Calculé par un différenciateur simple (énergie de la dérivée / énergie du signal, Parseval) — sans FFT, sûr en temps réel.", ""};
    t["SCOPE"]["out:pitch"] = LearnEntry{"Hauteur détectée en 1 V/oct — autocorrélation (YIN) sur un signal décimé, robuste aux harmoniques (scie, accord). Plage ~53–1000 Hz ; bruit → 0.", "Le ZCR précédent annonçait la mauvaise octave sur un son riche ; le YIN trouve la période par la différence cumulée normalisée.", "SCOPE.pitch → OSC.pitch : un second oscillateur s’accorde sur la hauteur de l’entrée."};
    t["SCOPE"]["out:onset"] = LearnEntry{"Impulsion à chaque ATTAQUE/transitoire du signal (enveloppe rapide > lente × SENS). Un gate d’environ 2 ms ; il ne déclenche pas sur un son stable.", "C’est le détecteur de transitoire classique (Maths ch2/3 pour l’audio). Un bruit stable ne le déclenche pas.", "SCOPE.onset ← une ligne de batterie → déclenche une ENVELOPE/LPG dans la mesure de l’audio ; ou redéclenche le SAMPLER."};
    t["SCOPE"]["pit_oct"] = LearnEntry{"Transpose PIT par octaves entières (−2..+2) — l’oscillateur qui suit l’entrée joue en dessous ou au-dessus d’elle.", "", ""};
    t["SCOPE"]["pit_keep"] = LearnEntry{"Activé : dans le silence et le bruit, PIT garde la dernière hauteur fiable. Désactivé (par défaut) : PIT revient à 0 (110 Hz).", "Sans KEEP, un oscillateur branché sur PIT tombe sur un La grave à chaque pause de l’entrée.", ""};
    t["SCOPE"]["out:conf"] = LearnEntry{"Gate actif tant que PIT est fiable (période stable et niveau au-dessus du silence).", "", "SCOPE.conf → le VCA ou le LPG de la voix qui suit PIT : elle ne sonne que s’il y a une note à l’entrée."};
    t["NOTE-OUT"]["in:gate"] = LearnEntry{"Gate/trigger de la voix à capturer — le front descendant ferme la note complète.", "", ""};
    t["NOTE-OUT"]["in:pitch"] = LearnEntry{"CV 1 V/oct de la voix — capturée à l’instant où le gate s’ouvre.", "", ""};
    t["NOTE-OUT"]["in:velocity"] = LearnEntry{"Vélocité (0-1) — capturée à l’instant où le gate s’ouvre ; sans câble, 1,0.", "", ""};
    t["NOTE-OUT"]["in:accent"] = LearnEntry{"Accent — capturé à l’instant où le gate s’ouvre.", "", ""};
    t["NOTE-OUT"]["out:gate_thru"] = LearnEntry{"Copie exacte de GATE — il faut enchaîner ici pour que le NOTE-OUT soit sur le vrai chemin du patch.", "Le moteur ne traite que les modules qui atteignent le sink actif (les orphelins ne coûtent pas de DSP) — sans cet enchaînement, le NOTE-OUT ne tourne jamais.", "Câblez QUELQUE CHOSE.gate → NOTE-OUT.gate → NOTE-OUT.gate_thru → ENVELOPE.gate : la note continue de sonner pareil, et la voilà consignée dans la MUSICAL SCORE."};
    t["NOTE-OUT"]["out:pitch_thru"] = LearnEntry{"Copie exacte de PITCH — même raison que GTHR.", "", ""};
}

// // ---- familia OUT (47 verbetes) ----, Es
inline void lote017() {
    LearnTable& t = learnTableEsMutable();
    t["MIXER"]["gain1"] = LearnEntry{"Ganancia del canal 1, en dB.", "", ""};
    t["MIXER"]["pan1"] = LearnEntry{"Posición estéreo del canal 1 (ley de potencia constante). Fuera del MANUAL del ESCENARIO, es la casa del canal; el punto en el borde de la perilla muestra dónde está ahora.", "", ""};
    t["MIXER"]["mute1"] = LearnEntry{"Silencia el canal 1 sin tocar el GAIN.", "", ""};
    t["MIXER"]["in:ch1"] = LearnEntry{"Entrada de audio del canal 1.", "", ""};
    t["MIXER"]["gain2"] = LearnEntry{"Ganancia del canal 2, en dB.", "", ""};
    t["MIXER"]["pan2"] = LearnEntry{"Posición estéreo del canal 2. Fuera de MANUAL, es la casa; el punto en el borde muestra dónde está ahora.", "", ""};
    t["MIXER"]["mute2"] = LearnEntry{"Silencia el canal 2.", "", ""};
    t["MIXER"]["in:ch2"] = LearnEntry{"Entrada de audio del canal 2.", "", ""};
    t["MIXER"]["gain3"] = LearnEntry{"Ganancia del canal 3, en dB.", "", ""};
    t["MIXER"]["pan3"] = LearnEntry{"Posición estéreo del canal 3. Fuera de MANUAL, es la casa; el punto en el borde muestra dónde está ahora.", "", ""};
    t["MIXER"]["mute3"] = LearnEntry{"Silencia el canal 3.", "", ""};
    t["MIXER"]["in:ch3"] = LearnEntry{"Entrada de audio del canal 3.", "", ""};
    t["MIXER"]["gain4"] = LearnEntry{"Ganancia del canal 4, en dB.", "", ""};
    t["MIXER"]["pan4"] = LearnEntry{"Posición estéreo del canal 4. Fuera de MANUAL, es la casa; el punto en el borde muestra dónde está ahora.", "", ""};
    t["MIXER"]["mute4"] = LearnEntry{"Silencia el canal 4.", "", ""};
    t["MIXER"]["in:ch4"] = LearnEntry{"Entrada de audio del canal 4.", "", ""};
    t["MIXER"]["out_gain"] = LearnEntry{"Ganancia del bus de salida — después de la suma de los 4 canales.", "", ""};
    t["MIXER"]["out:out"] = LearnEntry{"Suma estéreo de los 4 canales — normalmente va al MASTER.", "", ""};
    t["MIXER"]["stage"] = LearnEntry{"ESCENARIO: MANUAL (el PAN es el lugar), RODA (rueda), CÂNONE (canon), GESTO o PÊNDULO (péndulo). Fuera de MANUAL, el PAN se vuelve la casa y un móvil equilibra el escenario por el peso del sonido: el más fuerte queda cerca del centro, el liviano se mueve.", "", ""};
    t["MIXER"]["stage_rate"] = LearnEntry{"Velocidad del trayecto del ESCENARIO (período de 60 s a 6 s).", "", ""};
    t["MIXER"]["stage_width"] = LearnEntry{"Apertura del trayecto alrededor de las casas; el escenario nunca pasa de 0,55.", "", ""};
    t["MIXER"]["in:pan1"] = LearnEntry{"CV de paneo del canal 1 (−1..+1), sumada a su lugar.", "", ""};
    t["MIXER"]["in:pan2"] = LearnEntry{"CV de paneo del canal 2.", "", ""};
    t["MIXER"]["in:pan3"] = LearnEntry{"CV de paneo del canal 3.", "", ""};
    t["MIXER"]["in:pan4"] = LearnEntry{"CV de paneo del canal 4.", "", ""};
    t["MIXER"]["in:phrase"] = LearnEntry{"Disparo de frase: en GESTO, cada pulso lleva un canal a un lugar nuevo que reequilibra el escenario.", "", ""};
    t["MASTER"]["gain"] = LearnEntry{"Ganancia final — después de ella sólo la protección de salida (bloqueo de DC + limitador) y los altavoces.", "El vúmetro muestra el pico reciente respecto al techo de −1 dBFS; el cuadrado de la derecha se enciende cuando el limitador realmente tuvo que retener algo.", ""};
    t["MASTER"]["width"] = LearnEntry{"Anchura estéreo (mid/side) — 0 es mono, 1 es normal, 2 es el doble de lado.", "No hace nada cuando la fuente es MONO, y eso no es un defecto: la anchura actúa sobre el LADO (la diferencia entre los canales), y en una señal donde L = R el lado es cero. La mayoría de los módulos son mono — para oír el WIDTH, alimente el MASTER con dos fuentes distintas, una por canal, o con un módulo de salida estéreo como el HALL.", ""};
    t["MASTER"]["mono"] = LearnEntry{"Fuerza L=R=(L+R)/2 — comprobación de compatibilidad mono.", "", ""};
    t["MASTER"]["dc_block"] = LearnEntry{"Bloqueo de DC (paso alto ~5 Hz) — quita el offset que no es sonido, sólo calentaría el limitador en vano.", "", ""};
    t["MASTER"]["limit"] = LearnEntry{"Limitador con look-ahead — retiene el pico ANTES de que llegue, sin distorsionar el transitorio.", "El detector mira el MAYOR entre el pico de muestra y una estimación del pico ENTRE muestras — un pico que la muestra sola no vería también se atrapa.", ""};
    t["MASTER"]["body_guard"] = LearnEntry{"BODY — gobernador de cuerpo. Sólo actúa sobre sonido FUERTE, SOSTENIDO y CONCENTRADO en la banda de 2,5 a 8 kHz, que es donde el oído se cansa y duele.", "Ataque lento (~250 ms) y umbral alto, a propósito: transitorio, ritmo y ráfaga de ruido pasan intactos — sólo lo que se QUEDA QUIETO, fuerte y concentrado ahí, lo dispara (filtro autooscilando, cuadrada sostenida, folding trabado). Cuando dispara, aplica unos pocos dB de high-shelf, acompañando. En la inmensa mayoría del material NO actúa, y por eso girar el mando suele no cambiar nada. La marca naranja en la punta IZQUIERDA del vúmetro se enciende cuando está actuando de verdad — sin ella, un control que trabaja en silencio es indistinguible de un control roto.", "ponga un FILTER en autooscilación en la banda de 3–5 kHz y déjelo sonar: ahí es donde el BODY muestra para qué vino. Compárelo en 0 (bypass exacto) y en 1."};
    t["MASTER"]["in:in"] = LearnEntry{"Entrada estéreo — normalmente viene del MIXER.", "", ""};
    t["MASTER"]["out:out"] = LearnEntry{"Salida final, estéreo.", "", ""};
    t["MASTER"]["out:level"] = LearnEntry{"Pico de salida con caída (~300 ms), 0..1 — CV para que un módulo SIGA el propio volumen del master.", "", ""};
    t["SCOPE"]["trigger"] = LearnEntry{"Nivel de disparo del comparador.", "", ""};
    t["SCOPE"]["edge"] = LearnEntry{"Dispara en el flanco de bajada (activado) o de subida (desactivado).", "", ""};
    t["SCOPE"]["reject"] = LearnEntry{"Zona de histéresis alrededor del nivel de disparo — evita disparos múltiples por ruido cerca del umbral.", "", ""};
    t["SCOPE"]["response"] = LearnEntry{"Velocidad de los seguidores LVL/BRT/PIT — ataque siempre mucho más rápido que el relajo.", "", ""};
    t["SCOPE"]["hold"] = LearnEntry{"Congela LVL/BRT/PIT en el valor actual.", "", ""};
}

// // ---- familia OUT (47 verbetes) ----, Es
inline void lote018() {
    LearnTable& t = learnTableEsMutable();
    t["SCOPE"]["sens"] = LearnEntry{"Sensibilidad del detector de ONSET (ataque): alta = dispara en cualquier subida de amplitud; baja = sólo en los ataques fuertes. Envolvente rápida frente a lenta.", "", ""};
    t["SCOPE"]["in:in"] = LearnEntry{"Señal a analizar/mostrar.", "", ""};
    t["SCOPE"]["in:ext"] = LearnEntry{"Fuente externa de disparo — sin cable, TRIG usa el propio IN.", "", ""};
    t["SCOPE"]["out:thru"] = LearnEntry{"IN copiado sin alteración — es lo que dibuja el Display del panel.", "", ""};
    t["SCOPE"]["out:trig"] = LearnEntry{"Pulso cuando IN cruza TRIGGER en la dirección de EDGE.", "", ""};
    t["SCOPE"]["out:level"] = LearnEntry{"Pico de la señal, como CV — la medición del scope vuelve al patch.", "", ""};
    t["SCOPE"]["out:bright"] = LearnEntry{"Centroide espectral (agudo↔grave), como CV — cuanto más alto, más brillante la señal.", "Calculado por un diferenciador simple (energía de la derivada / energía de la señal, Parseval) — sin FFT, seguro en tiempo real.", ""};
    t["SCOPE"]["out:pitch"] = LearnEntry{"Altura detectada en 1 V/oct — autocorrelación (YIN) en una señal diezmada, robusta a los armónicos (sierra, acorde). Rango ~53–1000 Hz; ruido → 0.", "El ZCR anterior informaba la octava equivocada en sonido rico; el YIN halla el período por la diferencia acumulada normalizada.", "SCOPE.pitch → OSC.pitch: un segundo oscilador se afina por la altura de la entrada."};
    t["SCOPE"]["out:onset"] = LearnEntry{"Pulso en cada ATAQUE/transitorio de la señal (envolvente rápida > lenta × SENS). Un gate de ~2 ms; no dispara en un tono estable.", "Es el detector de transitorio clásico (Maths ch2/3 para audio). El ruido estable no lo dispara.", "SCOPE.onset ← una línea de batería → dispara una ENVELOPE/LPG en el compás del audio; o redispara el SAMPLER."};
    t["SCOPE"]["pit_oct"] = LearnEntry{"Transpone PIT en octavas enteras (−2..+2) — el oscilador que sigue la entrada suena por debajo o por encima de ella.", "", ""};
    t["SCOPE"]["pit_keep"] = LearnEntry{"Encendido: en el silencio y el ruido, PIT mantiene la última altura fiable. Apagado (por defecto): PIT vuelve a 0 (110 Hz).", "Sin KEEP, un oscilador conectado a PIT cae a un La grave en cada pausa de la entrada.", ""};
    t["SCOPE"]["out:conf"] = LearnEntry{"Gate encendido mientras PIT es fiable (período estable y nivel por encima del silencio).", "", "SCOPE.conf → el VCA o LPG de la voz que sigue a PIT: sólo suena cuando hay una nota en la entrada."};
    t["NOTE-OUT"]["in:gate"] = LearnEntry{"Gate/trigger de la voz a capturar — el flanco de bajada cierra la nota completa.", "", ""};
    t["NOTE-OUT"]["in:pitch"] = LearnEntry{"CV 1 V/oct de la voz — capturada en el instante en que el gate se activa.", "", ""};
    t["NOTE-OUT"]["in:velocity"] = LearnEntry{"Velocidad (0-1) — capturada en el instante en que el gate se activa; sin cable, 1,0.", "", ""};
    t["NOTE-OUT"]["in:accent"] = LearnEntry{"Acento — capturado en el instante en que el gate se activa.", "", ""};
    t["NOTE-OUT"]["out:gate_thru"] = LearnEntry{"Copia exacta de GATE — hay que encadenar por aquí para que el NOTE-OUT quede en el camino real del patch.", "El motor sólo procesa módulos que llegan al sink activo (los huérfanos no cuestan DSP) — sin ese encadenamiento, el NOTE-OUT nunca se ejecuta.", "Cablee ALGO.gate → NOTE-OUT.gate → NOTE-OUT.gate_thru → ENVELOPE.gate: la nota sigue sonando igual, y ahora queda registrada en la MUSICAL SCORE."};
    t["NOTE-OUT"]["out:pitch_thru"] = LearnEntry{"Copia exacta de PITCH — el mismo motivo que GTHR.", "", ""};
}

// // ---- familia ROUTE (78 verbetes) ----, En
inline void lote019() {
    LearnTable& t = learnTableEnMutable();
    t["SWITCH"]["steps"] = LearnEntry{"How many positions the switch uses (2-4).", "", ""};
    t["SWITCH"]["mode"] = LearnEntry{"Advance order: forward / ping-pong / random (never the same twice in a row) / by ADR only (ignores CLK).", "", ""};
    t["SWITCH"]["glide"] = LearnEntry{"Crossfade at the switching point — MUX mode only.", "", ""};
    t["SWITCH"]["slew"] = LearnEntry{"Always smooths the step of the switch (~1 ms more), anti-click in any mode.", "", ""};
    t["SWITCH"]["dir"] = LearnEntry{"DEMUX on: 1 input (A) distributed to N outputs according to the step. Off (MUX): N inputs to 1 output.", "", ""};
    t["SWITCH"]["in:a"] = LearnEntry{"Input A (MUX), or the single distributed input (DEMUX).", "", ""};
    t["SWITCH"]["in:b"] = LearnEntry{"Input B (MUX only).", "", ""};
    t["SWITCH"]["in:c"] = LearnEntry{"Input C (MUX only).", "", ""};
    t["SWITCH"]["in:d"] = LearnEntry{"Input D (MUX only).", "", ""};
    t["SWITCH"]["in:clock"] = LearnEntry{"Advances one step on the rising edge (ignored if ADR is connected).", "", ""};
    t["SWITCH"]["in:reset"] = LearnEntry{"Back to step 0.", "", ""};
    t["SWITCH"]["in:addr"] = LearnEntry{"CV that picks the step directly (0..1 mapped over STEPS) — when present it rules, and CLK/MODE are ignored.", "", ""};
    t["SWITCH"]["out:out"] = LearnEntry{"MUX output (the selected A/B/C/D) — or, in DEMUX, the slice of step 0.", "", ""};
    t["SWITCH"]["out:out_b"] = LearnEntry{"In DEMUX, the slice of step 1 (otherwise always 0).", "", ""};
    t["SWITCH"]["out:out_c"] = LearnEntry{"In DEMUX, the slice of step 2.", "", ""};
    t["SWITCH"]["out:out_d"] = LearnEntry{"In DEMUX, the slice of step 3.", "", ""};
    t["SWITCH"]["out:step"] = LearnEntry{"Current position, normalised (0..1).", "", ""};
    t["MATRIX"]["g11"] = LearnEntry{"Gain of IN1 → OUT1 (the diagonal — default 1, straight through).", "Each cell is an attenuverter (−1..1); negative inverts the phase. Two non-zero cells in the same COLUMN (same destination) add — or, with RING high, multiply (four-quadrant ring-mod).", ""};
    t["MATRIX"]["g12"] = LearnEntry{"Gain of IN1 → OUT2.", "", ""};
    t["MATRIX"]["g13"] = LearnEntry{"Gain of IN1 → OUT3.", "", ""};
    t["MATRIX"]["g14"] = LearnEntry{"Gain of IN1 → OUT4.", "", ""};
    t["MATRIX"]["in:in1"] = LearnEntry{"Matrix input 1.", "", ""};
    t["MATRIX"]["g21"] = LearnEntry{"Gain of IN2 → OUT1.", "", ""};
    t["MATRIX"]["g22"] = LearnEntry{"Gain of IN2 → OUT2 (the diagonal — default 1).", "", ""};
    t["MATRIX"]["g23"] = LearnEntry{"Gain of IN2 → OUT3.", "", ""};
    t["MATRIX"]["g24"] = LearnEntry{"Gain of IN2 → OUT4.", "", ""};
    t["MATRIX"]["in:in2"] = LearnEntry{"Matrix input 2.", "", ""};
    t["MATRIX"]["g31"] = LearnEntry{"Gain of IN3 → OUT1.", "", ""};
    t["MATRIX"]["g32"] = LearnEntry{"Gain of IN3 → OUT2.", "", ""};
    t["MATRIX"]["g33"] = LearnEntry{"Gain of IN3 → OUT3 (the diagonal — default 1).", "", ""};
    t["MATRIX"]["g34"] = LearnEntry{"Gain of IN3 → OUT4.", "", ""};
    t["MATRIX"]["in:in3"] = LearnEntry{"Matrix input 3.", "", ""};
    t["MATRIX"]["g41"] = LearnEntry{"Gain of IN4 → OUT1.", "", ""};
    t["MATRIX"]["g42"] = LearnEntry{"Gain of IN4 → OUT2.", "", ""};
    t["MATRIX"]["g43"] = LearnEntry{"Gain of IN4 → OUT3.", "", ""};
    t["MATRIX"]["g44"] = LearnEntry{"Gain of IN4 → OUT4 (the diagonal — default 1).", "", ""};
    t["MATRIX"]["in:in4"] = LearnEntry{"Matrix input 4.", "", ""};
    t["MATRIX"]["out:out1"] = LearnEntry{"Weighted sum of column 1 (every input × its g_1 gains).", "", ""};
    t["MATRIX"]["out:out2"] = LearnEntry{"Weighted sum of column 2.", "", ""};
    t["MATRIX"]["out:out3"] = LearnEntry{"Weighted sum of column 3.", "", ""};
}

// // ---- familia ROUTE (78 verbetes) ----, En
inline void lote020() {
    LearnTable& t = learnTableEnMutable();
    t["MATRIX"]["out:out4"] = LearnEntry{"Weighted sum of column 4.", "", ""};
    t["MATRIX"]["level"] = LearnEntry{"Overall output gain, before SAT.", "", ""};
    t["MATRIX"]["norm"] = LearnEntry{"Per-column normalisation — keeps the output level steady even with several high gains summed into the same destination.", "", ""};
    t["MATRIX"]["ring"] = LearnEntry{"Crosses each column between linear sum (0) and four-quadrant ring-mod (1) — two non-zero inputs into the same destination start to multiply instead of adding.", "", ""};
    t["MATRIX"]["sat"] = LearnEntry{"Saturates the matrix gently — it holds even inside a feedback loop.", "", ""};
    t["MATRIX"]["drift"] = LearnEntry{"The 16 gains breathe slowly (a sum of sines, no RNG) — the matrix is never 100% static.", "", ""};
    t["MULT"]["in:in"] = LearnEntry{"Input — feeds the 4 outputs (or only out1/2 in DUAL mode).", "", ""};
    t["MULT"]["in:in2"] = LearnEntry{"2nd input — used only in DUAL mode, feeds out3/4.", "", ""};
    t["MULT"]["dual"] = LearnEntry{"1→4 mode (off) or two independent 1→2 multiples (on, A-180-2): out1/2 follow IN, out3/4 follow IN2.", "", ""};
    t["MULT"]["slew"] = LearnEntry{"Smooths the 4 outputs (shared).", "", ""};
    t["MULT"]["scale1"] = LearnEntry{"Attenuverter for output 1 (negative inverts).", "", ""};
    t["MULT"]["offset1"] = LearnEntry{"Constant added to output 1 — with no IN connected, it becomes a manual voltage source.", "", ""};
    t["MULT"]["scale2"] = LearnEntry{"Attenuverter for output 2.", "", ""};
    t["MULT"]["offset2"] = LearnEntry{"Constant added to output 2.", "", ""};
    t["MULT"]["scale3"] = LearnEntry{"Attenuverter for output 3 (in DUAL, it follows IN2).", "", ""};
    t["MULT"]["offset3"] = LearnEntry{"Constant added to output 3.", "", ""};
    t["MULT"]["scale4"] = LearnEntry{"Attenuverter for output 4 (in DUAL, it follows IN2).", "", ""};
    t["MULT"]["offset4"] = LearnEntry{"Constant added to output 4.", "", ""};
    t["MULT"]["out:out1"] = LearnEntry{"Output 1: SCALE1·input + OFFSET1.", "", ""};
    t["MULT"]["out:out2"] = LearnEntry{"Output 2: SCALE2·input + OFFSET2.", "", ""};
    t["MULT"]["out:out3"] = LearnEntry{"Output 3: SCALE3·input + OFFSET3.", "", ""};
    t["MULT"]["out:out4"] = LearnEntry{"Output 4: SCALE4·input + OFFSET4.", "", ""};
    t["PLANAR"]["x"] = LearnEntry{"Horizontal position of the point in the square (0 = the A/C side, 1 = the B/D side). Adds to the X CV.", "With a gesture playing, the knob becomes a bipolar nudge: 0.5 = no offset, below 0.5 pushes to the left.", ""};
    t["PLANAR"]["y"] = LearnEntry{"Vertical position (0 = the A/B side at the top, 1 = the C/D side at the bottom). Adds to the Y CV.", "", ""};
    t["PLANAR"]["curve"] = LearnEntry{"Linear (0) ↔ constant power (1). Linear: the weights sum to 1 — the honest morph for CV. Constant power: scales the weights by 1/√Σw² so the AUDIO output does not dip ~6 dB in the middle of the square.", "", ""};
    t["PLANAR"]["smooth"] = LearnEntry{"One-pole glide on the point — τ from ~1 ms to ~0.5 s. From immediate response to a slew that drags the trajectory.", "", ""};
    t["PLANAR"]["rate"] = LearnEntry{"Speed of the gesture loop AND of the drift. 0.5 = 1×; 2^((rate−0.5)·4), so 1/16× to 16×.", "", ""};
    t["PLANAR"]["drift"] = LearnEntry{"Autonomous 2D walk of the point when there is no gesture — a Lissajous of three slow incommensurable sines. Deterministic, no RNG. 0 = the point stands still.", "", ""};
    t["PLANAR"]["in:a"] = LearnEntry{"Source at the top-left corner.", "", ""};
    t["PLANAR"]["in:b"] = LearnEntry{"Source at the top-right corner.", "", ""};
    t["PLANAR"]["in:c"] = LearnEntry{"Source at the bottom-left corner.", "", ""};
    t["PLANAR"]["in:d"] = LearnEntry{"Source at the bottom-right corner.", "", ""};
    t["PLANAR"]["in:x"] = LearnEntry{"CV added to X (an LFO, an envelope, another x_out…).", "", ""};
    t["PLANAR"]["in:y"] = LearnEntry{"CV added to Y.", "", ""};
    t["PLANAR"]["in:gesture"] = LearnEntry{"Gate: while high, it RECORDS the trajectory of the point (decimated 32×, up to ~4 s).", "On the falling edge, if it recorded enough, the gesture starts playing in a loop. A short tap (under ~2 ms) clears it and returns to live.", ""};
    t["PLANAR"]["out:out"] = LearnEntry{"The bilinear mix of the 4 sources, with a safety softclip.", "", ""};
    t["PLANAR"]["out:x_out"] = LearnEntry{"The effective X position (already smoothed) as CV — patch it into a FILTER cutoff, a WAVETABLE pos… the gesture drives the patch.", "", ""};
    t["PLANAR"]["out:y_out"] = LearnEntry{"The effective Y position as CV.", "", ""};
}

// // ---- familia ROUTE (78 verbetes) ----, Fr
inline void lote021() {
    LearnTable& t = learnTableFrMutable();
    t["SWITCH"]["steps"] = LearnEntry{"Combien de positions le commutateur utilise (2-4).", "", ""};
    t["SWITCH"]["mode"] = LearnEntry{"Ordre d’avancement : avant / ping-pong / aléatoire (jamais deux fois de suite le même) / par ADR seulement (ignore CLK).", "", ""};
    t["SWITCH"]["glide"] = LearnEntry{"Fondu enchaîné au point de bascule — mode MUX uniquement.", "", ""};
    t["SWITCH"]["slew"] = LearnEntry{"Adoucit toujours la marche de la bascule (~1 ms de plus), anti-clic dans tous les modes.", "", ""};
    t["SWITCH"]["dir"] = LearnEntry{"DEMUX activé : 1 entrée (A) distribuée vers N sorties selon le pas. Désactivé (MUX) : N entrées vers 1 sortie.", "", ""};
    t["SWITCH"]["in:a"] = LearnEntry{"Entrée A (MUX), ou l’unique entrée distribuée (DEMUX).", "", ""};
    t["SWITCH"]["in:b"] = LearnEntry{"Entrée B (MUX uniquement).", "", ""};
    t["SWITCH"]["in:c"] = LearnEntry{"Entrée C (MUX uniquement).", "", ""};
    t["SWITCH"]["in:d"] = LearnEntry{"Entrée D (MUX uniquement).", "", ""};
    t["SWITCH"]["in:clock"] = LearnEntry{"Avance d’un pas sur le front montant (ignoré si ADR est branchée).", "", ""};
    t["SWITCH"]["in:reset"] = LearnEntry{"Retour au pas 0.", "", ""};
    t["SWITCH"]["in:addr"] = LearnEntry{"CV qui choisit le pas directement (0..1 réparti sur STEPS) — présente, elle commande et CLK/MODE sont ignorés.", "", ""};
    t["SWITCH"]["out:out"] = LearnEntry{"Sortie MUX (le A/B/C/D sélectionné) — ou, en DEMUX, la tranche du pas 0.", "", ""};
    t["SWITCH"]["out:out_b"] = LearnEntry{"En DEMUX, la tranche du pas 1 (sinon toujours 0).", "", ""};
    t["SWITCH"]["out:out_c"] = LearnEntry{"En DEMUX, la tranche du pas 2.", "", ""};
    t["SWITCH"]["out:out_d"] = LearnEntry{"En DEMUX, la tranche du pas 3.", "", ""};
    t["SWITCH"]["out:step"] = LearnEntry{"Position actuelle, normalisée (0..1).", "", ""};
    t["MATRIX"]["g11"] = LearnEntry{"Gain de IN1 → OUT1 (la diagonale — par défaut 1, passage direct).", "Chaque cellule est un atténuverseur (−1..1) ; négatif inverse la phase. Deux cellules non nulles dans la même COLONNE (même destination) s’additionnent — ou, avec RING élevé, se multiplient (ring-mod quatre quadrants).", ""};
    t["MATRIX"]["g12"] = LearnEntry{"Gain de IN1 → OUT2.", "", ""};
    t["MATRIX"]["g13"] = LearnEntry{"Gain de IN1 → OUT3.", "", ""};
    t["MATRIX"]["g14"] = LearnEntry{"Gain de IN1 → OUT4.", "", ""};
    t["MATRIX"]["in:in1"] = LearnEntry{"Entrée 1 de la matrice.", "", ""};
    t["MATRIX"]["g21"] = LearnEntry{"Gain de IN2 → OUT1.", "", ""};
    t["MATRIX"]["g22"] = LearnEntry{"Gain de IN2 → OUT2 (la diagonale — par défaut 1).", "", ""};
    t["MATRIX"]["g23"] = LearnEntry{"Gain de IN2 → OUT3.", "", ""};
    t["MATRIX"]["g24"] = LearnEntry{"Gain de IN2 → OUT4.", "", ""};
    t["MATRIX"]["in:in2"] = LearnEntry{"Entrée 2 de la matrice.", "", ""};
    t["MATRIX"]["g31"] = LearnEntry{"Gain de IN3 → OUT1.", "", ""};
    t["MATRIX"]["g32"] = LearnEntry{"Gain de IN3 → OUT2.", "", ""};
    t["MATRIX"]["g33"] = LearnEntry{"Gain de IN3 → OUT3 (la diagonale — par défaut 1).", "", ""};
    t["MATRIX"]["g34"] = LearnEntry{"Gain de IN3 → OUT4.", "", ""};
    t["MATRIX"]["in:in3"] = LearnEntry{"Entrée 3 de la matrice.", "", ""};
    t["MATRIX"]["g41"] = LearnEntry{"Gain de IN4 → OUT1.", "", ""};
    t["MATRIX"]["g42"] = LearnEntry{"Gain de IN4 → OUT2.", "", ""};
    t["MATRIX"]["g43"] = LearnEntry{"Gain de IN4 → OUT3.", "", ""};
    t["MATRIX"]["g44"] = LearnEntry{"Gain de IN4 → OUT4 (la diagonale — par défaut 1).", "", ""};
    t["MATRIX"]["in:in4"] = LearnEntry{"Entrée 4 de la matrice.", "", ""};
    t["MATRIX"]["out:out1"] = LearnEntry{"Somme pondérée de la colonne 1 (chaque entrée × ses gains g_1).", "", ""};
    t["MATRIX"]["out:out2"] = LearnEntry{"Somme pondérée de la colonne 2.", "", ""};
    t["MATRIX"]["out:out3"] = LearnEntry{"Somme pondérée de la colonne 3.", "", ""};
}

// // ---- familia ROUTE (78 verbetes) ----, Fr
inline void lote022() {
    LearnTable& t = learnTableFrMutable();
    t["MATRIX"]["out:out4"] = LearnEntry{"Somme pondérée de la colonne 4.", "", ""};
    t["MATRIX"]["level"] = LearnEntry{"Gain de sortie général, avant SAT.", "", ""};
    t["MATRIX"]["norm"] = LearnEntry{"Normalisation par colonne — garde le niveau de sortie stable même avec plusieurs gains élevés additionnés vers la même destination.", "", ""};
    t["MATRIX"]["ring"] = LearnEntry{"Fait passer chaque colonne de la somme linéaire (0) au ring-mod quatre quadrants (1) — deux entrées non nulles vers la même destination se multiplient au lieu de s’additionner.", "", ""};
    t["MATRIX"]["sat"] = LearnEntry{"Sature doucement la matrice — elle tient même dans une boucle de rétroaction.", "", ""};
    t["MATRIX"]["drift"] = LearnEntry{"Les 16 gains respirent lentement (une somme de sinus, sans RNG) — la matrice n’est jamais 100 % statique.", "", ""};
    t["MULT"]["in:in"] = LearnEntry{"Entrée — alimente les 4 sorties (ou seulement out1/2 en mode DUAL).", "", ""};
    t["MULT"]["in:in2"] = LearnEntry{"2ᵉ entrée — utilisée seulement en mode DUAL, alimente out3/4.", "", ""};
    t["MULT"]["dual"] = LearnEntry{"Mode 1→4 (éteint) ou deux multiples 1→2 indépendants (allumé, A-180-2) : out1/2 suivent IN, out3/4 suivent IN2.", "", ""};
    t["MULT"]["slew"] = LearnEntry{"Adoucit les 4 sorties (partagé).", "", ""};
    t["MULT"]["scale1"] = LearnEntry{"Atténuverseur de la sortie 1 (négatif inverse).", "", ""};
    t["MULT"]["offset1"] = LearnEntry{"Constante ajoutée à la sortie 1 — sans IN branchée, elle devient une source de tension manuelle.", "", ""};
    t["MULT"]["scale2"] = LearnEntry{"Atténuverseur de la sortie 2.", "", ""};
    t["MULT"]["offset2"] = LearnEntry{"Constante ajoutée à la sortie 2.", "", ""};
    t["MULT"]["scale3"] = LearnEntry{"Atténuverseur de la sortie 3 (en DUAL, elle suit IN2).", "", ""};
    t["MULT"]["offset3"] = LearnEntry{"Constante ajoutée à la sortie 3.", "", ""};
    t["MULT"]["scale4"] = LearnEntry{"Atténuverseur de la sortie 4 (en DUAL, elle suit IN2).", "", ""};
    t["MULT"]["offset4"] = LearnEntry{"Constante ajoutée à la sortie 4.", "", ""};
    t["MULT"]["out:out1"] = LearnEntry{"Sortie 1 : SCALE1·entrée + OFFSET1.", "", ""};
    t["MULT"]["out:out2"] = LearnEntry{"Sortie 2 : SCALE2·entrée + OFFSET2.", "", ""};
    t["MULT"]["out:out3"] = LearnEntry{"Sortie 3 : SCALE3·entrée + OFFSET3.", "", ""};
    t["MULT"]["out:out4"] = LearnEntry{"Sortie 4 : SCALE4·entrée + OFFSET4.", "", ""};
    t["PLANAR"]["x"] = LearnEntry{"Position horizontale du point dans le carré (0 = côté A/C, 1 = côté B/D). S’ajoute à la CV de X.", "Avec un geste en lecture, le potentiomètre devient un décalage bipolaire : 0,5 = aucun décalage, en dessous de 0,5 il pousse vers la gauche.", ""};
    t["PLANAR"]["y"] = LearnEntry{"Position verticale (0 = côté A/B en haut, 1 = côté C/D en bas). S’ajoute à la CV de Y.", "", ""};
    t["PLANAR"]["curve"] = LearnEntry{"Linéaire (0) ↔ puissance constante (1). Linéaire : les poids font 1 — le morphing honnête pour la CV. Puissance constante : met les poids à l’échelle par 1/√Σw² pour que la sortie AUDIO ne creuse pas d’environ 6 dB au centre du carré.", "", ""};
    t["PLANAR"]["smooth"] = LearnEntry{"Glissement à un pôle sur le point — τ de ~1 ms à ~0,5 s. De la réponse immédiate à un slew qui traîne la trajectoire.", "", ""};
    t["PLANAR"]["rate"] = LearnEntry{"Vitesse de la boucle du geste ET de la dérive. 0,5 = 1× ; 2^((rate−0,5)·4), donc de 1/16× à 16×.", "", ""};
    t["PLANAR"]["drift"] = LearnEntry{"Marche 2D autonome du point en l’absence de geste — une Lissajous de trois sinus lents incommensurables. Déterministe, sans RNG. 0 = le point reste immobile.", "", ""};
    t["PLANAR"]["in:a"] = LearnEntry{"Source du coin supérieur gauche.", "", ""};
    t["PLANAR"]["in:b"] = LearnEntry{"Source du coin supérieur droit.", "", ""};
    t["PLANAR"]["in:c"] = LearnEntry{"Source du coin inférieur gauche.", "", ""};
    t["PLANAR"]["in:d"] = LearnEntry{"Source du coin inférieur droit.", "", ""};
    t["PLANAR"]["in:x"] = LearnEntry{"CV ajoutée à X (un LFO, une enveloppe, un autre x_out…).", "", ""};
    t["PLANAR"]["in:y"] = LearnEntry{"CV ajoutée à Y.", "", ""};
    t["PLANAR"]["in:gesture"] = LearnEntry{"Gate : tant qu’il est haut, il ENREGISTRE la trajectoire du point (décimée 32×, jusqu’à ~4 s).", "Au front descendant, s’il a enregistré assez, le geste se met à jouer en boucle. Une brève impulsion (moins de ~2 ms) l’effface et revient au direct.", ""};
    t["PLANAR"]["out:out"] = LearnEntry{"Le mélange bilinéaire des 4 sources, avec un softclip de sécurité.", "", ""};
    t["PLANAR"]["out:x_out"] = LearnEntry{"La position X effective (déjà lissée) en CV — branchez-la sur le cutoff d’un FILTER, le pos d’un WAVETABLE… le geste conduit le patch.", "", ""};
    t["PLANAR"]["out:y_out"] = LearnEntry{"La position Y effective en CV.", "", ""};
}

// // ---- familia ROUTE (78 verbetes) ----, Es
inline void lote023() {
    LearnTable& t = learnTableEsMutable();
    t["SWITCH"]["steps"] = LearnEntry{"Cuántas posiciones usa el conmutador (2-4).", "", ""};
    t["SWITCH"]["mode"] = LearnEntry{"Orden de avance: adelante / ping-pong / aleatorio (nunca el mismo dos veces seguidas) / sólo por ADR (ignora CLK).", "", ""};
    t["SWITCH"]["glide"] = LearnEntry{"Fundido cruzado en el punto de cambio — sólo en modo MUX.", "", ""};
    t["SWITCH"]["slew"] = LearnEntry{"Suaviza siempre el escalón del cambio (~1 ms más), anticlic en cualquier modo.", "", ""};
    t["SWITCH"]["dir"] = LearnEntry{"DEMUX activado: 1 entrada (A) distribuida a N salidas según el paso. Desactivado (MUX): N entradas a 1 salida.", "", ""};
    t["SWITCH"]["in:a"] = LearnEntry{"Entrada A (MUX), o la única entrada distribuida (DEMUX).", "", ""};
    t["SWITCH"]["in:b"] = LearnEntry{"Entrada B (sólo MUX).", "", ""};
    t["SWITCH"]["in:c"] = LearnEntry{"Entrada C (sólo MUX).", "", ""};
    t["SWITCH"]["in:d"] = LearnEntry{"Entrada D (sólo MUX).", "", ""};
    t["SWITCH"]["in:clock"] = LearnEntry{"Avanza un paso en el flanco de subida (ignorado si ADR está conectada).", "", ""};
    t["SWITCH"]["in:reset"] = LearnEntry{"Vuelve al paso 0.", "", ""};
    t["SWITCH"]["in:addr"] = LearnEntry{"CV que elige el paso directamente (0..1 repartido en STEPS) — si está presente manda, y CLK/MODE se ignoran.", "", ""};
    t["SWITCH"]["out:out"] = LearnEntry{"Salida MUX (el A/B/C/D seleccionado) — o, en DEMUX, la rodaja del paso 0.", "", ""};
    t["SWITCH"]["out:out_b"] = LearnEntry{"En DEMUX, la rodaja del paso 1 (si no, siempre 0).", "", ""};
    t["SWITCH"]["out:out_c"] = LearnEntry{"En DEMUX, la rodaja del paso 2.", "", ""};
    t["SWITCH"]["out:out_d"] = LearnEntry{"En DEMUX, la rodaja del paso 3.", "", ""};
    t["SWITCH"]["out:step"] = LearnEntry{"Posición actual, normalizada (0..1).", "", ""};
    t["MATRIX"]["g11"] = LearnEntry{"Ganancia de IN1 → OUT1 (la diagonal — por defecto 1, paso directo).", "Cada celda es un atenuversor (−1..1); negativo invierte la fase. Dos celdas no nulas en la misma COLUMNA (mismo destino) se suman — o, con RING alto, se multiplican (ring-mod de cuatro cuadrantes).", ""};
    t["MATRIX"]["g12"] = LearnEntry{"Ganancia de IN1 → OUT2.", "", ""};
    t["MATRIX"]["g13"] = LearnEntry{"Ganancia de IN1 → OUT3.", "", ""};
    t["MATRIX"]["g14"] = LearnEntry{"Ganancia de IN1 → OUT4.", "", ""};
    t["MATRIX"]["in:in1"] = LearnEntry{"Entrada 1 de la matriz.", "", ""};
    t["MATRIX"]["g21"] = LearnEntry{"Ganancia de IN2 → OUT1.", "", ""};
    t["MATRIX"]["g22"] = LearnEntry{"Ganancia de IN2 → OUT2 (la diagonal — por defecto 1).", "", ""};
    t["MATRIX"]["g23"] = LearnEntry{"Ganancia de IN2 → OUT3.", "", ""};
    t["MATRIX"]["g24"] = LearnEntry{"Ganancia de IN2 → OUT4.", "", ""};
    t["MATRIX"]["in:in2"] = LearnEntry{"Entrada 2 de la matriz.", "", ""};
    t["MATRIX"]["g31"] = LearnEntry{"Ganancia de IN3 → OUT1.", "", ""};
    t["MATRIX"]["g32"] = LearnEntry{"Ganancia de IN3 → OUT2.", "", ""};
    t["MATRIX"]["g33"] = LearnEntry{"Ganancia de IN3 → OUT3 (la diagonal — por defecto 1).", "", ""};
    t["MATRIX"]["g34"] = LearnEntry{"Ganancia de IN3 → OUT4.", "", ""};
    t["MATRIX"]["in:in3"] = LearnEntry{"Entrada 3 de la matriz.", "", ""};
    t["MATRIX"]["g41"] = LearnEntry{"Ganancia de IN4 → OUT1.", "", ""};
    t["MATRIX"]["g42"] = LearnEntry{"Ganancia de IN4 → OUT2.", "", ""};
    t["MATRIX"]["g43"] = LearnEntry{"Ganancia de IN4 → OUT3.", "", ""};
    t["MATRIX"]["g44"] = LearnEntry{"Ganancia de IN4 → OUT4 (la diagonal — por defecto 1).", "", ""};
    t["MATRIX"]["in:in4"] = LearnEntry{"Entrada 4 de la matriz.", "", ""};
    t["MATRIX"]["out:out1"] = LearnEntry{"Suma ponderada de la columna 1 (cada entrada × sus ganancias g_1).", "", ""};
    t["MATRIX"]["out:out2"] = LearnEntry{"Suma ponderada de la columna 2.", "", ""};
    t["MATRIX"]["out:out3"] = LearnEntry{"Suma ponderada de la columna 3.", "", ""};
}

// // ---- familia ROUTE (78 verbetes) ----, Es
inline void lote024() {
    LearnTable& t = learnTableEsMutable();
    t["MATRIX"]["out:out4"] = LearnEntry{"Suma ponderada de la columna 4.", "", ""};
    t["MATRIX"]["level"] = LearnEntry{"Ganancia general de salida, antes de SAT.", "", ""};
    t["MATRIX"]["norm"] = LearnEntry{"Normalización por columna — mantiene el nivel de salida estable incluso con varias ganancias altas sumadas al mismo destino.", "", ""};
    t["MATRIX"]["ring"] = LearnEntry{"Cruza cada columna entre suma lineal (0) y ring-mod de cuatro cuadrantes (1) — dos entradas no nulas al mismo destino pasan a multiplicarse en vez de sumarse.", "", ""};
    t["MATRIX"]["sat"] = LearnEntry{"Satura suavemente la matriz — se sostiene incluso dentro de un lazo de realimentación.", "", ""};
    t["MATRIX"]["drift"] = LearnEntry{"Las 16 ganancias respiran despacio (una suma de senos, sin RNG) — la matriz nunca queda 100% estática.", "", ""};
    t["MULT"]["in:in"] = LearnEntry{"Entrada — alimenta las 4 salidas (o sólo out1/2 en modo DUAL).", "", ""};
    t["MULT"]["in:in2"] = LearnEntry{"2.ª entrada — usada sólo en modo DUAL, alimenta out3/4.", "", ""};
    t["MULT"]["dual"] = LearnEntry{"Modo 1→4 (apagado) o dos múltiples 1→2 independientes (encendido, A-180-2): out1/2 siguen IN, out3/4 siguen IN2.", "", ""};
    t["MULT"]["slew"] = LearnEntry{"Suaviza las 4 salidas (compartido).", "", ""};
    t["MULT"]["scale1"] = LearnEntry{"Atenuversor de la salida 1 (negativo invierte).", "", ""};
    t["MULT"]["offset1"] = LearnEntry{"Constante sumada a la salida 1 — sin IN conectada, se vuelve una fuente de tensión manual.", "", ""};
    t["MULT"]["scale2"] = LearnEntry{"Atenuversor de la salida 2.", "", ""};
    t["MULT"]["offset2"] = LearnEntry{"Constante sumada a la salida 2.", "", ""};
    t["MULT"]["scale3"] = LearnEntry{"Atenuversor de la salida 3 (en DUAL, sigue IN2).", "", ""};
    t["MULT"]["offset3"] = LearnEntry{"Constante sumada a la salida 3.", "", ""};
    t["MULT"]["scale4"] = LearnEntry{"Atenuversor de la salida 4 (en DUAL, sigue IN2).", "", ""};
    t["MULT"]["offset4"] = LearnEntry{"Constante sumada a la salida 4.", "", ""};
    t["MULT"]["out:out1"] = LearnEntry{"Salida 1: SCALE1·entrada + OFFSET1.", "", ""};
    t["MULT"]["out:out2"] = LearnEntry{"Salida 2: SCALE2·entrada + OFFSET2.", "", ""};
    t["MULT"]["out:out3"] = LearnEntry{"Salida 3: SCALE3·entrada + OFFSET3.", "", ""};
    t["MULT"]["out:out4"] = LearnEntry{"Salida 4: SCALE4·entrada + OFFSET4.", "", ""};
    t["PLANAR"]["x"] = LearnEntry{"Posición horizontal del punto en el cuadrado (0 = lado A/C, 1 = lado B/D). Se suma a la CV de X.", "Con un gesto en reproducción, el mando se vuelve un empuje bipolar: 0,5 = sin desvío, por debajo de 0,5 empuja a la izquierda.", ""};
    t["PLANAR"]["y"] = LearnEntry{"Posición vertical (0 = lado A/B arriba, 1 = lado C/D abajo). Se suma a la CV de Y.", "", ""};
    t["PLANAR"]["curve"] = LearnEntry{"Lineal (0) ↔ potencia constante (1). Lineal: los pesos suman 1 — el morfismo honesto para CV. Potencia constante: escala los pesos por 1/√Σw² para que la salida de AUDIO no caiga unos 6 dB en el centro del cuadrado.", "", ""};
    t["PLANAR"]["smooth"] = LearnEntry{"Deslizamiento de un polo en el punto — τ de ~1 ms a ~0,5 s. De la respuesta inmediata a un slew que arrastra la trayectoria.", "", ""};
    t["PLANAR"]["rate"] = LearnEntry{"Velocidad del bucle del gesto Y de la deriva. 0,5 = 1×; 2^((rate−0,5)·4), o sea de 1/16× a 16×.", "", ""};
    t["PLANAR"]["drift"] = LearnEntry{"Paseo 2D autónomo del punto cuando no hay gesto — una Lissajous de tres senos lentos inconmensurables. Determinista, sin RNG. 0 = el punto se queda quieto.", "", ""};
    t["PLANAR"]["in:a"] = LearnEntry{"Fuente de la esquina superior izquierda.", "", ""};
    t["PLANAR"]["in:b"] = LearnEntry{"Fuente de la esquina superior derecha.", "", ""};
    t["PLANAR"]["in:c"] = LearnEntry{"Fuente de la esquina inferior izquierda.", "", ""};
    t["PLANAR"]["in:d"] = LearnEntry{"Fuente de la esquina inferior derecha.", "", ""};
    t["PLANAR"]["in:x"] = LearnEntry{"CV sumada a X (un LFO, una envolvente, otro x_out…).", "", ""};
    t["PLANAR"]["in:y"] = LearnEntry{"CV sumada a Y.", "", ""};
    t["PLANAR"]["in:gesture"] = LearnEntry{"Gate: mientras está alto, GRABA la trayectoria del punto (diezmada 32×, hasta ~4 s).", "En el flanco de bajada, si grabó lo suficiente, el gesto empieza a tocar en bucle. Un toque corto (menos de ~2 ms) lo borra y vuelve al vivo.", ""};
    t["PLANAR"]["out:out"] = LearnEntry{"La mezcla bilineal de las 4 fuentes, con un softclip de seguridad.", "", ""};
    t["PLANAR"]["out:x_out"] = LearnEntry{"La posición X efectiva (ya suavizada) como CV — conéctela al cutoff de un FILTER, al pos de un WAVETABLE… el gesto dirige el patch.", "", ""};
    t["PLANAR"]["out:y_out"] = LearnEntry{"La posición Y efectiva como CV.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, En
inline void lote025() {
    LearnTable& t = learnTableEnMutable();
    t["OSC"]["freq"] = LearnEntry{"Base frequency of the oscillator.", "1 V/oct: f = freq · 2^(fine/1200) · 2^(pitch) · 2^(drift).", "Connect SEQUENCE.pitch to 1V/O and hear the quantised melody play the OSC."};
    t["OSC"]["fine"] = LearnEntry{"Fine tuning in cents (±100).", "", "Detune two OSCs by ±5 cents and sum the outputs — a chorus beating."};
    t["OSC"]["pw"] = LearnEntry{"Pulse width — it only affects the PLS output.", "At 0.5 the pulse is a square wave; at the extremes it becomes a train of thin spikes.", "Modulate PWM with a slow LFO and hear the pulse \"breathe\"."};
    t["OSC"]["fm_amount"] = LearnEntry{"Amount of linear through-zero FM from the FM input.", "dp can go negative — the phase runs backwards, real FM (not phase FM, which \"breaks\" at audio rate).", "Raise FM with another OSC on the FM input: at audio rate it turns into a metallic timbre."};
    t["OSC"]["drift"] = LearnEntry{"Slow, correlated walk in the tuning (±half a semitone at most).", "", "drift=0 is deterministic; raise it little by little for a very slow natural vibrato."};
    t["OSC"]["pd"] = LearnEntry{"Phase distortion, SIN output only: the phase is bent before the sine and it gains brightness, up to a saw-like shape — no filter. An envelope here sweeps the timbre.", "", ""};
    t["OSC"]["unison"] = LearnEntry{"Unison, SAW output only: seven saws detuned around the note (like the supersaw). The volume does not rise. 0 = a single saw.", "", ""};
    t["OSC"]["sub_div"] = LearnEntry{"The SUB's subdivision: the note divided by 2 to 16 — the subharmonic series under the note. 2 = one octave below, 4 = two, 3 = an octave and a fifth below.", "", ""};
    t["OSC"]["in:sub_cv"] = LearnEntry{"CV on the SUB divisor: +1/15 V raises one divisor (1 V = the whole range). A TURING or SEQUENCE here walks the bass through the subharmonic series. The change lands on the oscillator's cycle, click-free.", "", ""};
    t["OSC"]["sub_2"] = LearnEntry{"Sub-oscillator one octave (off) or two (on) below.", "", ""};
    t["OSC"]["sync_enable"] = LearnEntry{"Turns on the response to the SYNC jack (hard sync).", "A rising edge on SYNC restarts the phase of the main oscillator (and of the SUB, which follows).", "Play a slow OSC2 into SYNC with SYNC_ENABLE on: the main OSC's tuning \"locks\" to OSC2's."};
    t["OSC"]["prox"] = LearnEntry{"Mixes in a muffled version of itself — \"depth\" with no need for another module.", "prox=0 is exactly the raw output; as it rises, it mixes a very gentle 1-pole low-pass on top.", "Raise PROX slowly on a harmonically rich SAW output: the sound darkens without needing a FILTER."};
    t["OSC"]["in:pitch"] = LearnEntry{"1 V/oct CV — adds to FREQ.", "", ""};
    t["OSC"]["in:fm"] = LearnEntry{"Through-zero FM input.", "", ""};
    t["OSC"]["in:pwm"] = LearnEntry{"CV that adds to PW.", "", ""};
    t["OSC"]["in:sync"] = LearnEntry{"Hard sync trigger (needs SYNC_ENABLE).", "", ""};
    t["OSC"]["out:sine"] = LearnEntry{"Sine output.", "", ""};
    t["OSC"]["out:tri"] = LearnEntry{"Triangle output.", "", ""};
    t["OSC"]["out:saw"] = LearnEntry{"Sawtooth output (PolyBLEP antialiasing).", "", ""};
    t["OSC"]["out:pulse"] = LearnEntry{"Pulse output (width = PW).", "", ""};
    t["OSC"]["out:sub"] = LearnEntry{"Sub-oscillator (one or two octaves below).", "", ""};
    t["WAVETABLE"]["freq"] = LearnEntry{"Base frequency. 1 V/oct through the 1V/O input.", "", ""};
    t["WAVETABLE"]["fine"] = LearnEntry{"Fine tuning in cents (±100).", "", ""};
    t["WAVETABLE"]["pos"] = LearnEntry{"Position on the SHAPE axis: 0 = saw, ⅓ = square, ⅔ = formant (a vowel), 1 = sine. It adds to the POS CV and to DRIFT.", "The 16 tables are generated by a fixed spectral recipe in prepare() — no data file; band-limited in 10 mip-maps so it does not alias at high tuning.", "Patch ENVELOPE.env → POS: the shape opens along with the note."};
    t["WAVETABLE"]["warp"] = LearnEntry{"Phase distortion (Casio CZ / the WAVE-6's WAVE CUT): it compresses the first half of the cycle into a shrinking window — from identity (0) to a bright near-pulse (1).", "It does not change the table, only how the phase travels through it — it creates high harmonics for free.", ""};
    t["WAVETABLE"]["fm_amount"] = LearnEntry{"Depth of the linear FM from the FM input.", "", ""};
    t["WAVETABLE"]["drift"] = LearnEntry{"Slow autonomous sweep of POS — the wavetable breathes. 0 = deterministic.", "", ""};
    t["WAVETABLE"]["in:pitch"] = LearnEntry{"1 V/oct CV.", "", ""};
    t["WAVETABLE"]["in:pos"] = LearnEntry{"CV added to POS (an LFO, an envelope, DRIFT…).", "", ""};
    t["WAVETABLE"]["in:fm"] = LearnEntry{"Audio for linear FM (× FM_AMOUNT).", "", ""};
    t["WAVETABLE"]["in:capture"] = LearnEntry{"Audio to capture as a table — from an AUDIO-IN, an OSC, any audio output in the graph.", "With no cable here, GRAB does nothing and POS=1 is the procedural sine.", ""};
    t["WAVETABLE"]["in:grab"] = LearnEntry{"Trigger: on the rising edge, it takes 1024 samples of CAPTURE (DC removed + normalised) — it becomes the frame at the top of POS (a crossfade from ~0.9 to 1.0). No pitch detection: tune the source by ear.", "Patch CLOCK → GRAB: the table renews itself every bar.", ""};
    t["WAVETABLE"]["out:out"] = LearnEntry{"The waveform as swept.", "", ""};
    t["ADDITIVE"]["freq"] = LearnEntry{"Base frequency. 1 V/oct through the 1V/O input.", "", ""};
    t["ADDITIVE"]["fine"] = LearnEntry{"Fine tuning in cents (±100).", "", ""};
    t["ADDITIVE"]["tilt"] = LearnEntry{"Brightness — the tilt of the spectrum. 0 = dark (the harmonics fall off fast, ~k^-2.6); 1 = almost flat (all 64 partials strong).", "It is the opposite of a filter: instead of cutting the treble, you choose how much energy each partial gets as it is built.", "Patch ENVELOPE.env → TILT: the timbre opens its brightness along with the note."};
    t["ADDITIVE"]["comb"] = LearnEntry{"Spectral comb: it digs valleys into the spectrum. 0 = flat; 1 = 12 teeth, deep valleys — a coarse formant or a comb-filter effect, without filtering anything.", "g_k = (1−comb) + comb·(0.5 + 0.5·cos(2π·teeth·k/64)), teeth = 1 + 11·comb.", ""};
    t["ADDITIVE"]["odd"] = LearnEntry{"Odd/even balance of the partials. 0 = the full series; +1 = odd only (square, clarinet, bright and hollow); −1 = even only (an octave up, a nasal sound).", "", ""};
    t["ADDITIVE"]["stretch"] = LearnEntry{"Inharmonicity — it stretches or compresses the partials. 0 = harmonic (ratio k); +1 = stretched (a bell, metal, the piano's treble); −1 = compressed (partials close together, dense beating).", "ratio_k = k + stretch·0.004·k·(k−1) — the effect is quadratic: almost nothing on the first partials, strong on the upper ones.", "Modulate STRCH with a slow LFO: the sound turns metallic and comes back."};
    t["ADDITIVE"]["tension"] = LearnEntry{"FIBRE: the tension on the bundle of partials. Each partial carries load in proportion to how loud it is; past its threshold it TEARS — crackles and falls silent — and its load goes to its neighbours (avalanches). The fundamental never tears. 0 = the usual ADDITIVE.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, En
inline void lote026() {
    LearnTable& t = learnTableEnMutable();
    t["ADDITIVE"]["in:tension"] = LearnEntry{"CV added to TENS — an envelope or a slow LFO here is pressure that builds up.", "", ""};
    t["ADDITIVE"]["in:reset"] = LearnEntry{"Weaves a new bundle: all fibres whole, new thresholds.", "", ""};
    t["ADDITIVE"]["out:tear"] = LearnEntry{"A pulse for each fibre that tears (an avalanche gives one pulse).", "", ""};
    t["ADDITIVE"]["out:intact"] = LearnEntry{"The fraction of the bundle still whole (1 = no scar; near 0 = only the fundamental).", "", ""};
    t["BLEFE"]["truthfulness"] = LearnEntry{"The truth rate: the chance that each signal is true (confirmed after the window) rather than a bluff.", "", ""};
    t["BLEFE"]["window"] = LearnEntry{"The expectation window: how long after the signal the truth is confirmed (0.05–4 s).", "", ""};
    t["BLEFE"]["memory"] = LearnEntry{"How fast trust moves at each resolution (moving average): high = forgets quickly.", "", ""};
    t["BLEFE"]["threshold"] = LearnEntry{"Where trust has to fall, once it was built, to count as betrayal.", "", ""};
    t["BLEFE"]["seed"] = LearnEntry{"Seed of the game: the same seed, the same truths and lies.", "", ""};
    t["BLEFE"]["in:in"] = LearnEntry{"Each trigger is a signal (a CLOCK, an ARP, a note).", "", ""};
    t["BLEFE"]["in:reset"] = LearnEntry{"Forgiveness: trust goes back to neutral and the refusal ends.", "", ""};
    t["BLEFE"]["out:signal"] = LearnEntry{"The signal — always the same pulse, truth or bluff: nobody can tell by the sound.", "", ""};
    t["BLEFE"]["out:truth"] = LearnEntry{"The hidden truth, at the moment of the signal — for whoever wants to cheat.", "", ""};
    t["BLEFE"]["out:confirm"] = LearnEntry{"The confirmation: a pulse when the window closes and the signal was true.", "", ""};
    t["BLEFE"]["out:trust"] = LearnEntry{"Trust (0–1): rises with truths, falls with bluffs.", "", ""};
    t["BLEFE"]["out:response"] = LearnEntry{"The response: a pulse at each resolution whose height = trust. After the betrayal it goes silent — the voice refuses.", "", ""};
    t["BLEFE"]["out:betrayal"] = LearnEntry{"A pulse at the moment of betrayal (only after trust had passed 0.65).", "", ""};
    t["APOCRIFO"]["mode"] = LearnEntry{"0 CORRODED: the past comes back reversed and eaten away, the present ducks. 1 CUT: the past comes back clean, splices at zero (a montage cut). 2 PARENTHESIS: the now stutters while the patch goes on.", "", ""};
    t["APOCRIFO"]["min_age"] = LearnEntry{"How far back, at least, the quotation comes from (5–55 s; up to 60 s of memory).", "", ""};
    t["APOCRIFO"]["length"] = LearnEntry{"How long the quotation lasts (0.1–3 s). In PARENTHESIS the stuttered passage is ¼ of this.", "", ""};
    t["APOCRIFO"]["chance"] = LearnEntry{"Quotations on their own: 0 = only by trigger; 1 = one every ~10 s on average.", "", ""};
    t["APOCRIFO"]["depth"] = LearnEntry{"How much the present ducks under the quotation (CORRODED, PARENTHESIS).", "", ""};
    t["APOCRIFO"]["seed"] = LearnEntry{"Seed: where the quotations come from and when they land (with PROB).", "", ""};
    t["APOCRIFO"]["in:in"] = LearnEntry{"The audio APOCRIFO listens to and remembers (the memory keeps the input, never its own output).", "", ""};
    t["APOCRIFO"]["in:trigger"] = LearnEntry{"Quote now (if there is enough past already).", "", ""};
    t["APOCRIFO"]["out:out"] = LearnEntry{"The audio, with the quotations.", "", ""};
    t["APOCRIFO"]["out:active"] = LearnEntry{"High while a quotation plays.", "", ""};
    t["APOCRIFO"]["out:age"] = LearnEntry{"How far back the last quotation came from (age/60 s).", "", ""};
    t["ADDITIVE"]["drift"] = LearnEntry{"Shimmer — each partial gets a micro-detune and an amplitude breathing from slow sinusoids. 0 = deterministic.", "No RNG: it is the sum of incommensurable sinusoids, so the path does not repeat but the render is reproducible.", ""};
    t["ADDITIVE"]["fm_amount"] = LearnEntry{"Depth of the linear FM from the FM input.", "", ""};
    t["ADDITIVE"]["in:pitch"] = LearnEntry{"1 V/oct CV.", "", ""};
    t["ADDITIVE"]["in:tilt"] = LearnEntry{"CV added to TILT.", "", ""};
    t["ADDITIVE"]["in:stretch"] = LearnEntry{"CV added to STRCH.", "", ""};
    t["ADDITIVE"]["in:fm"] = LearnEntry{"Audio for linear FM (× FM_AMOUNT).", "", ""};
    t["ADDITIVE"]["out:out"] = LearnEntry{"The sum of the 64 partials, with a gain follower + tanh so it does not blow up.", "", ""};
    t["OPERATOR"]["freq"] = LearnEntry{"Frequency of operator A. 1 V/oct through the 1V/O input.", "", ""};
    t["OPERATOR"]["fine"] = LearnEntry{"Fine tuning in cents (±100).", "", ""};
    t["OPERATOR"]["algo"] = LearnEntry{"Which operator modulates which — 8 algorithms, from 0 (A→B→C→D, the most 'FM') to 7 (A,B,C,D in parallel, additive/organ).", "The order is always A→B→C→D and only A has feedback, so there is no loop between operators — the calculation is a single pass.", "Start at 0 with a medium INDEX and turn ALGO slowly: the spectrum reorganises itself at each step."};
    t["OPERATOR"]["index"] = LearnEntry{"Global modulation depth. 0 = the 4 operators are pure sinusoids; 1 ≈ 6 cycles of phase deviation (very bright).", "In FM, the index controls how many sidebands appear and how strongly (Chowning's Bessel functions).", "Patch ENVELOPE.env → IDX: the bright attack that darkens into the tail — the 'DX sound'."};
    t["OPERATOR"]["feedback"] = LearnEntry{"Operator A modulates its own phase (the average of the last 2 samples, DX7-style).", "On its own it already takes A's sinusoid to a sawtooth — a source of harmonics with no need for another operator.", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, En
inline void lote027() {
    LearnTable& t = learnTableEnMutable();
    t["OPERATOR"]["ratio_b"] = LearnEntry{"Frequency ratio of operator B relative to A, QUANTISED: 0.5 / 1 / 1.5 / 2 / 2.5 / 3 / 4 / 5 / 7 / 9.", "A whole number = harmonic (a musical timbre); a fraction (2.5) = inharmonic (a bell, metal). It is the pitch QUANTIZER, but for timbre.", ""};
    t["OPERATOR"]["ratio_c"] = LearnEntry{"Ratio of operator C (the same table).", "", ""};
    t["OPERATOR"]["ratio_d"] = LearnEntry{"Ratio of operator D (the same table).", "", ""};
    t["OPERATOR"]["drift"] = LearnEntry{"Slow, independent micro-detune per operator. Deterministic (a sum of sines, no RNG). 0 = no detune.", "", ""};
    t["OPERATOR"]["in:pitch"] = LearnEntry{"1 V/oct CV.", "", ""};
    t["OPERATOR"]["in:index"] = LearnEntry{"CV added to INDEX.", "", ""};
    t["OPERATOR"]["out:out"] = LearnEntry{"The sum of the algorithm's carriers, ÷ the number of carriers + softclip.", "", ""};
    t["PULSAR"]["freq"] = LearnEntry{"Repetition rate of the pulsarets = the PITCH (20–2000 Hz, +1 V/oct CV). Each firing launches a grain; the silence between them is what defines the note.", "Pulsar synthesis (Curtis Roads): a train of pulsarets — a short grain + silence, total period p. freq = 1/p.", "SEQUENCE.pitch → PIT: a melody. Lower it to ~30 Hz and each pulsaret becomes a separate event (rhythm)."};
    t["PULSAR"]["formant"] = LearnEntry{"Internal frequency of the pulsaret = the TIMBRE, INDEPENDENT of the pitch (0.1–8×, +CV). Low = hollow/formantic; high = bright/nasal. It does NOT detune.", "It is the second frequency of pulsar synthesis: formant = 1/d (d = duration of the pulsaret). The harmonic comb stays at multiples of freq; formant only moves the spectral ENVELOPE.", "LFO → FQM: a 'wah' with no filter. At formant≈1 the pulsaret fills the whole period (100 % duty)."};
    t["PULSAR"]["shape"] = LearnEntry{"Shape of the pulsaret: 0 = 1 cycle of a sine; up to 1 = 2–3 cycles + a high harmonic (a narrower, richer pulse).", "", ""};
    t["PULSAR"]["window"] = LearnEntry{"Envelope of the grain: 0 ≈ rectangular (hard transients, bright), 0.4 = Hann (clean), 1 = expodec (fast attack + tail — percussive).", "The granular grain window. Rectangular leaks broadband at the edges; Hann/expodec soften it.", ""};
    t["PULSAR"]["jitter"] = LearnEntry{"SEEDED Rasgo deviation in each pulsaret's period and amplitude — from a rigid train to an irregular cloud. Deterministic (it reproduces with the seed).", "", ""};
    t["PULSAR"]["mask"] = LearnEntry{"Probability of SKIPPING a pulsaret (Roads): 0 = a full train, 1 = almost all silence. It thins the texture without changing the pitch.", "The masking of pulsar synthesis — it creates burlesque rhythmic patterns by subtraction.", ""};
    t["PULSAR"]["spread"] = LearnEntry{"Alternating pulsarets thrown to L/R (± spread) — stereo width by granulation. 0 = mono.", "", ""};
    t["PULSAR"]["level"] = LearnEntry{"Output, with a softclip (tanh) before it.", "", ""};
    t["PULSAR"]["in:pitch"] = LearnEntry{"1 V/oct CV added to FREQ.", "", ""};
    t["PULSAR"]["in:formant_mod"] = LearnEntry{"CV (in octaves) added to FORMANT — it moves the timbre without touching the pitch.", "", ""};
    t["PULSAR"]["out:out"] = LearnEntry{"Left channel (mono if SPREAD=0).", "", ""};
    t["PULSAR"]["out:r"] = LearnEntry{"Right channel.", "", ""};
    t["SPECTRA"]["voices"] = LearnEntry{"How many sinusoids the re-synthesis bank uses (2–24). Few = a caricature of the spectrum; many = a faithful re-synthesis. Each voice inherits one of the strongest partials the analysis found.", "Spectral resynthesis (Panharmonium / phase vocoder): the module LISTENS to `in`, finds the peaks of the short-term spectrum and re-oscillates. `ADDITIVE` builds from nothing; here the material is the sound coming in.", "A low VOICE + STRETCH = an inharmonic shadow of the sound. OSC/ADDITIVE → IN, a high VOICE = almost a clone."};
    t["SPECTRA"]["blur"] = LearnEntry{"How FAST each voice chases the partial it inherited: 0 = it locks onto the sound (transients get through), 1 = it drags ~0.6 s (it blurs, a ghost chorus, the sound 'melts').", "It is the time constant of the voices' freq/amp glide — no zipper at any position.", ""};
    t["SPECTRA"]["shift"] = LearnEntry{"Transposes the RE-SYNTHESIS (±2 octaves, +1 V/oct CV on PIT) without touching the analysis — a spectrum pitch-shift, formant and all.", "", "LFO → PIT: the whole spectrum rises and falls."};
    t["SPECTRA"]["stretch"] = LearnEntry{"Pushes apart/brings together the re-synthesis partials around the middle → inharmonic (a bell, metal) without changing the perceived pitch.", "", ""};
    t["SPECTRA"]["tone"] = LearnEntry{"Spectral tilt of the output: <0 it dulls the voices' treble, >0 it lifts it. 0 = faithful to the analysis.", "", ""};
    t["SPECTRA"]["jitter"] = LearnEntry{"Slow, SEEDED wobble in each voice's frequency (±3 %·jitter) — the re-synthesis 'breathes', never identical. Deterministic. 0 = static.", "", ""};
    t["SPECTRA"]["freeze"] = LearnEntry{"Freezes the voices' targets: the analysis stops, the bank goes on oscillating on the last spectrum. An infinite pad from any sound.", "It is the classic *spectral freeze*. Remove the input after freezing and the note stays.", "FRZ ← a CLOCK gate: windows of fixed spectrum alternating with the live sound."};
    t["SPECTRA"]["mix"] = LearnEntry{"Dry (what comes into IN) ↔ resynthesised. 0 = bypass. With no IN, only the wet matters.", "", ""};
    t["SPECTRA"]["in:in"] = LearnEntry{"The sound to ANALYSE — any voice, a DRUM, a recording. Left free → an internal noise of −30 dB with two slowly drifting partials (seeded) feeds the analysis: SPECTRA on its own is an evolving tonal drone.", "", ""};
    t["SPECTRA"]["in:pitch"] = LearnEntry{"1 V/oct CV added to SHIFT.", "", ""};
    t["SPECTRA"]["in:freeze"] = LearnEntry{"Gate: while high, it freezes (= the FRZ toggle).", "", ""};
    t["SPECTRA"]["out:out"] = LearnEntry{"Left channel of the resynthesised bank + MIX.", "", ""};
    t["SPECTRA"]["out:r"] = LearnEntry{"Right channel — odd/even voices panned.", "", ""};
    t["PLL"]["freq"] = LearnEntry{"Free frequency — used when REF is not connected, and as the starting point when it is.", "", ""};
    t["PLL"]["fine"] = LearnEntry{"Fine tuning in cents.", "", ""};
    t["PLL"]["shape"] = LearnEntry{"Continuous morph: sine → triangle → saw → square.", "", ""};
    t["PLL"]["ratio"] = LearnEntry{"Multiplies the reference's phase before comparing — the PLL locks onto sub/super-harmonics of REF, not only the same note.", "A low RATIO locks onto a very slow sub-multiple of the reference — almost a clock divider by way of a phase loop.", "Patch REF from a low OSC.saw and sweep RATIO: the PLL jumps between locking on the octave, the fifth, very deep dividers."};
    t["PLL"]["lock_gain"] = LearnEntry{"How hard the PLL chases the reference — low, it locks only onto nearby notes; high, it reaches distant ones (but is less stable if the ratio is not exact).", "", ""};
    t["PLL"]["fm_amount"] = LearnEntry{"Amount of linear FM from the FM input.", "", ""};
    t["PLL"]["feedback_amount"] = LearnEntry{"How much of the feedback network (FTYP) enters the phase as read.", "The network modulates the PHASE, not the frequency, and only on the READING of the shape — it never writes back into the phase accumulator (which is why it does not detune the PLL, it only creates texture).", ""};
    t["PLL"]["feedback_type"] = LearnEntry{"Type of feedback: direct / rectified / capacitive (slow memory) / pulse / \"transistor\" (asymmetric tanh) / reflux.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, En
inline void lote028() {
    LearnTable& t = learnTableEnMutable();
    t["PLL"]["in:pitch"] = LearnEntry{"1 V/oct CV — multiplies FREQ.", "", ""};
    t["PLL"]["in:fm"] = LearnEntry{"Linear FM input.", "", ""};
    t["PLL"]["in:ref"] = LearnEntry{"External reference (a bipolar saw, e.g. OSC.saw) — present, the PLL chases its phase instead of running free.", "", ""};
    t["PLL"]["out:out"] = LearnEntry{"The waveform (SHAPE), at the frequency corrected by the phase chase.", "", ""};
    t["PLL"]["out:ring"] = LearnEntry{"out × ref — the same classic heterodyne between two oscillators.", "", ""};
    t["PLL"]["out:lock"] = LearnEntry{"0..1 — how close the phase detector is to zero (1 = locked).", "", "Patch LOCK into a VCA: the volume rises on its own when the PLL locks onto the reference, and falls when it is \"hunting\"."};
    t["CHORD"]["freq"] = LearnEntry{"Base frequency — the root of the chord.", "", ""};
    t["CHORD"]["chord"] = LearnEntry{"Chooses the shape of the chord among 10 tables (unison, octaves, fifth, major, minor, sus4, maj7, min7, dim, add9).", "", ""};
    t["CHORD"]["voices"] = LearnEntry{"How many voices sound (2-4) — fewer voices is a simpler chord even with CHORD high.", "", ""};
    t["CHORD"]["inversion"] = LearnEntry{"Raises the lowest voices by one octave — an inversion of the chord.", "", ""};
    t["CHORD"]["detune"] = LearnEntry{"Slightly detunes the voices from each other — a chorus.", "", ""};
    t["CHORD"]["wave"] = LearnEntry{"Morphs the shape of each voice: saw → pulse → triangle.", "", ""};
    t["CHORD"]["drift"] = LearnEntry{"Slow, independent walk per voice.", "", ""};
    t["CHORD"]["voicing"] = LearnEntry{"Turns on voice leading: on a chord change, each voice slides to the tone CLOSEST to the one it was already playing, instead of jumping straight there.", "Without VLEAD every change is parallel (all the voices leap together); with VLEAD the movement is minimal — a greedy assignment by distance, with glide.", "Compare CHORD varying with VLEAD on/off: off it sounds \"in a block\", on it sounds like a choir leading voices."};
    t["CHORD"]["in:pitch"] = LearnEntry{"1 V/oct CV — adds to the FREQ base.", "", ""};
    t["CHORD"]["in:chord_cv"] = LearnEntry{"CV that adds to the CHORD knob — modulate it with HARMONY.root for progressions that change on their own.", "", ""};
    t["CHORD"]["in:fm"] = LearnEntry{"Simple linear FM over all the voices.", "", ""};
    t["CHORD"]["out:out"] = LearnEntry{"Normalised sum (1/√voices) of the active voices.", "", ""};
    t["NOISE"]["rate"] = LearnEntry{"Pace of the S&H/smooth internal clock (ignored if TRIG is connected).", "", ""};
    t["NOISE"]["slew"] = LearnEntry{"Glide time of the SMTH output — 0 is instant (a step, it becomes almost an S&H), 1 is ~2 s of sliding.", "", ""};
    t["NOISE"]["spread"] = LearnEntry{"Pulls the draw from uniform towards bell-shaped (the average of 4 uniforms) — it affects SH and SMTH.", "spread=0 is uniform (it lands equally on any value); spread=1 concentrates near 0.", ""};
    t["NOISE"]["poisson"] = LearnEntry{"Swaps the periodic internal clock for a FREE Poisson process — SH/SMTH update at random times, not tied to a clock. RATE becomes the mean rate.", "The interval is a mix between the regular period and an exponential draw (t = −ln(U)/λ); poisson=1 is pure Poisson. Ignored if TRIG is connected.", "It is the \"Geiger counter\" — the pair of the BOXCAR's GEIG output (#51). Seeded: two identical renders."};
    t["NOISE"]["in:trigger"] = LearnEntry{"External trigger for the S&H/SMTH — present, it replaces the internal clock (RATE).", "", ""};
    t["NOISE"]["in:in"] = LearnEntry{"Source for the S&H to sample — with no cable, the S&H uses the internal draw instead of the input.", "", ""};
    t["NOISE"]["out:white"] = LearnEntry{"White noise — equal energy at every frequency.", "", ""};
    t["NOISE"]["out:pink"] = LearnEntry{"Pink noise — falls ~3 dB/octave (a 7-pole Kellet filter). More natural for wind/sea than white.", "", ""};
    t["NOISE"]["out:brown"] = LearnEntry{"Brown noise — falls ~6 dB/octave (a filtered random walk). Low, muffled.", "", ""};
    t["NOISE"]["out:sh"] = LearnEntry{"Sample & hold — it holds a new value at each pulse (RATE or TRIG), in steps.", "", ""};
    t["NOISE"]["out:smooth"] = LearnEntry{"A voltage that slides to a new target at each pulse, instead of jumping — the Buchla 266 \"smooth random\".", "", "Compare SH and SMTH at the same RATE: SH jumps, SMTH slides."};
    t["NOISE"]["out:blue"] = LearnEntry{"Blue noise — rises ~3 dB/octave (differentiated white). Higher/harsher than white.", "", ""};
    t["NOISE"]["out:violet"] = LearnEntry{"Violet noise — rises ~6 dB/octave (differentiated twice). Even higher than blue — almost nothing but hiss.", "", ""};
    t["NOISE"]["out:bit"] = LearnEntry{"1 bipolar bit (+1/−1) straight from the generator, flipping at every sample — a hard digital texture, different from the S&H's step (which only changes on the pulse).", "", ""};
    t["MATTER"]["freq"] = LearnEntry{"Fundamental frequency of the mode bank.", "", ""};
    t["MATTER"]["structure"] = LearnEntry{"String (0, harmonic modes) → bell/metal (1, stretched/inharmonic modes).", "", ""};
    t["MATTER"]["brightness"] = LearnEntry{"How many high modes sound — the amplitude rolloff per mode.", "", ""};
    t["MATTER"]["damping"] = LearnEntry{"How long the modes go on sounding after being excited.", "", ""};
    t["MATTER"]["position"] = LearnEntry{"Where the object is excited — it decides WHICH modes receive energy (playing on a harmonic's node does not excite it).", "", "Sweep POS slowly with a constant strike: some modes disappear, others appear — it is the real physics of playing at a different point."};
    t["MATTER"]["exciter"] = LearnEntry{"How much noise goes into the internal strike's burst.", "", ""};
    t["MATTER"]["mix"] = LearnEntry{"Dry (raw excitation) ↔ wet (resonance of the modes).", "", ""};
    t["MATTER"]["in:in"] = LearnEntry{"Audio input to excite the modes (a click, noise, a voice).", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, En
inline void lote029() {
    LearnTable& t = learnTableEnMutable();
    t["MATTER"]["in:strike"] = LearnEntry{"Trigger — fires an internal strike (a short burst of noise).", "", ""};
    t["MATTER"]["in:freq_mod"] = LearnEntry{"1 V/oct CV that multiplies FREQ.", "", ""};
    t["MATTER"]["in:struct_mod"] = LearnEntry{"CV that adds to STRC.", "", ""};
    t["MATTER"]["out:out"] = LearnEntry{"Mix between the raw excitation and the resonance of the 24 modes.", "", ""};
    t["STRING"]["freq"] = LearnEntry{"Frequency of the string — the length of the delay loop.", "", ""};
    t["STRING"]["decay"] = LearnEntry{"Sustain — how long the string goes on sounding.", "", ""};
    t["STRING"]["damping"] = LearnEntry{"Brightness — high leaves the string darker, damping harmonics faster.", "", ""};
    t["STRING"]["position"] = LearnEntry{"Where the string is plucked — a comb filter on the excitation, whose node at POS is not excited.", "", "Sweep POS: at certain points some harmonics disappear — it is the real physics of plucking a string in different places."};
    t["STRING"]["exciter"] = LearnEntry{"How much noise goes into the strike (PLK).", "", ""};
    t["STRING"]["drive"] = LearnEntry{"An amplifier after the string: it lifts the body, flattens the strike and lengthens the note. The volume rises with it.", "", ""};
    t["STRING"]["mix"] = LearnEntry{"Dry ↔ resonance of the string.", "", ""};
    t["STRING"]["in:in"] = LearnEntry{"Continuous input — it excites the string like a bow, instead of a single strike.", "The tanh in the loop guarantees stability — the bow leads to a limit cycle, not to divergence (the same principle as the self-oscillating FILTER).", ""};
    t["STRING"]["in:pluck"] = LearnEntry{"Trigger — plucks the string (a burst of noise filtered by the position).", "", ""};
    t["STRING"]["in:freq_mod"] = LearnEntry{"1 V/oct CV that multiplies FREQ.", "", ""};
    t["STRING"]["in:damp_mod"] = LearnEntry{"CV that adds to DAMP.", "", ""};
    t["STRING"]["out:out"] = LearnEntry{"Dry + resonance of the string, mixed by MIX.", "", ""};
    t["DRUM"]["tone"] = LearnEntry{"Pitch of the body (20–1000 Hz). Low = kick, mid = tom/snare, high = clave. 1 V/oct through the PIT input.", "The body is a sinusoid with a pitch envelope — on the strike the frequency leaps and falls back to TONE (the 808's 'pow').", ""};
    t["DRUM"]["bend"] = LearnEntry{"Depth of the pitch envelope. 0 = tonal (the frequency stays at TONE); 1 = a kick sweep (it leaps 6× and comes down).", "It is the classic pitch-sweep of the kick voice — what gives the transient its weight.", ""};
    t["DRUM"]["decay"] = LearnEntry{"Overall decay time (~20 ms to ~2 s). Short = a click/laser; long = a sustaining sub.", "", ""};
    t["DRUM"]["snap"] = LearnEntry{"Dose of the attack noise burst — the snare's 'crack', the hi-hat's hiss, the kick's click.", "White noise through a high-pass whose cutoff rises with MAP (a dull 808 → a bright acoustic), with a very short envelope of its own.", ""};
    t["DRUM"]["map"] = LearnEntry{"Character 808 → 909 → acoustic. As it rises: the body gains a click (tanh), the noise gets higher, a little drive comes in.", "", ""};
    t["DRUM"]["drive"] = LearnEntry{"Output saturation (tanh + makeup) — the 909's crunch.", "", ""};
    t["DRUM"]["roll"] = LearnEntry{"Internal self-triggering. 0 = the external gate only; above that the voice retriggers itself at ~2–40 Hz — a roll, a buzz, and the mode that plays on its own.", "", ""};
    t["DRUM"]["drift"] = LearnEntry{"Humanisation: each strike varies slightly in pitch/decay/level. From an xorshift seeded and advanced ON the trigger — the same gates → the same audio. 0 = identical strikes.", "", ""};
    t["DRUM"]["in:gate"] = LearnEntry{"Trigger — one pulse, one strike.", "", ""};
    t["DRUM"]["in:accent"] = LearnEntry{"Accent CV: it scales the level (and the brightness) of the strike. Patch TRIGSEQ.accent here.", "", ""};
    t["DRUM"]["in:tone"] = LearnEntry{"1 V/oct CV added on top of the TONE knob (tuned toms from a SEQUENCE).", "", ""};
    t["DRUM"]["out:out"] = LearnEntry{"The voice — body + crack, saturated by DRIVE.", "", ""};
    t["SIGNAL-IN"]["gain"] = LearnEntry{"Gain applied to the live audio input.", "", ""};
    t["SIGNAL-IN"]["bend"] = LearnEntry{"Range of the MIDI pitch-bend, in semitones (0–24). It affects the 1V/O output.", "", ""};
    t["SIGNAL-IN"]["cc_num"] = LearnEntry{"Which MIDI Control Change the CC output follows (1 = mod wheel).", "", ""};
    t["SIGNAL-IN"]["listen"] = LearnEntry{"Turns on the outside input: the system audio (microphone, instrument) and MIDI. It starts off — the app only opens the microphone and MIDI with it on and an output patched.", "", ""};
    t["SIGNAL-IN"]["out:out"] = LearnEntry{"Audio from the system input, left channel — with nothing capturing, silence (it never blocks, it never reads rubbish).", "The receiving side of an SPSC ring fed by an external capture thread (`AlsaSource`); the `rasgo_modular_core` core does not know what ALSA is.", "Run another instrument and patch L into a FILTER — the Rasgo starts processing audio from outside."};
    t["SIGNAL-IN"]["out:r"] = LearnEntry{"Audio from the input, right channel.", "", ""};
    t["SIGNAL-IN"]["out:pitch"] = LearnEntry{"Pitch of the MIDI note played, as 1 V/oct CV (note 60 = 0 V), with the pitch-bend added (× BEND).", "A MONOPHONIC voice with a note stack (last-note priority): release the top note and the lower one sounds again. It is the input counterpart of NOTE-OUT.", ""};
    t["SIGNAL-IN"]["out:gate"] = LearnEntry{"High while some key is pressed (a 1 ms anti-click ramp).", "", ""};
    t["SIGNAL-IN"]["out:vel"] = LearnEntry{"Velocity of the last note (0–1), held.", "", ""};
    t["SIGNAL-IN"]["out:cc"] = LearnEntry{"The value of CC no. CC# (0–1), held.", "", ""};
    t["SIGNAL-IN"]["clk_div"] = LearnEntry{"The MIDI clock division on the CLK output: quarter note, eighth note (the default, which matches the CLOCK's MULT 2), sixteenth note or the raw 24 pulses per quarter note.", "", ""};
    t["SIGNAL-IN"]["out:clk"] = LearnEntry{"Pulses at the tempo of the incoming MIDI clock (from a DAW, another program or a machine), at the DIV division. Patch it into the CLOCK's EXT: the patch follows the outside tempo.", "The pulses come out clean, without the jitter of the audio blocks: a time filter (a DLL, like JACK's) places each one, with a small, constant delay.", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, En
inline void lote030() {
    LearnTable& t = learnTableEnMutable();
    t["SIGNAL-IN"]["out:run"] = LearnEntry{"High while the DAW plays (START or CONTINUE until STOP). A source that sends only clock, with no transport, also counts as playing.", "", ""};
    t["SIGNAL-IN"]["out:rst"] = LearnEntry{"A pulse on the first beat after START. Patch it into the CLOCK's RST: the patch's “one” lands on the DAW's “one”.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Fr
inline void lote031() {
    LearnTable& t = learnTableFrMutable();
    t["OSC"]["freq"] = LearnEntry{"Fréquence de base de l’oscillateur.", "1 V/oct : f = freq · 2^(fine/1200) · 2^(pitch) · 2^(drift).", "Branchez SEQUENCE.pitch sur 1V/O et écoutez la mélodie quantifiée jouer l’OSC."};
    t["OSC"]["fine"] = LearnEntry{"Accord fin en cents (±100).", "", "Désaccordez deux OSC de ±5 cents et additionnez les sorties — un battement de chœur."};
    t["OSC"]["pw"] = LearnEntry{"Largeur d’impulsion — n’affecte que la sortie PLS.", "À 0,5 l’impulsion est une onde carrée ; aux extrêmes elle devient un train de pointes fines.", "Modulez PWM avec un LFO lent et écoutez l’impulsion « respirer »."};
    t["OSC"]["fm_amount"] = LearnEntry{"Quantité de FM linéaire through-zero par l’entrée FM.", "dp peut devenir négatif — la phase recule, de la vraie FM (pas la FM de phase, qui « casse » en audio).", "Montez FM avec un autre OSC sur l’entrée FM : en fréquence audio cela devient un timbre métallique."};
    t["OSC"]["drift"] = LearnEntry{"Marche lente et corrélée dans l’accord (±un demi-ton au maximum).", "", "drift=0 est déterministe ; montez-le peu à peu pour un vibrato naturel très lent."};
    t["OSC"]["pd"] = LearnEntry{"Distorsion de phase, sortie SIN seulement : la phase est pliée avant le sinus, qui gagne en brillance jusqu’à une forme proche d’une dent de scie — sans filtre. Une enveloppe ici balaie le timbre.", "", ""};
    t["OSC"]["unison"] = LearnEntry{"Unisson, sortie SAW seulement : sept dents de scie désaccordées autour de la note (comme le supersaw). Le volume ne monte pas. 0 = une seule dent de scie.", "", ""};
    t["OSC"]["sub_div"] = LearnEntry{"La subdivision du SUB : la note divisée par 2 à 16 — la série sous-harmonique sous la note. 2 = une octave en dessous, 4 = deux, 3 = une octave et une quinte en dessous.", "", ""};
    t["OSC"]["in:sub_cv"] = LearnEntry{"CV sur le diviseur du SUB : +1/15 V monte d’un diviseur (1 V = toute la plage). Un TURING ou un SEQUENCE ici fait marcher la basse dans la série sous-harmonique. Le changement tombe sur le cycle de l’oscillateur, sans clic.", "", ""};
    t["OSC"]["sub_2"] = LearnEntry{"Sous-oscillateur une octave (éteint) ou deux (allumé) en dessous.", "", ""};
    t["OSC"]["sync_enable"] = LearnEntry{"Active la réponse au jack SYNC (hard sync).", "Un front montant sur SYNC redémarre la phase de l’oscillateur principal (et du SUB, qui suit).", "Envoyez un OSC2 lent dans SYNC avec SYNC_ENABLE activé : l’accord de l’OSC principal se « verrouille » sur celui de l’OSC2."};
    t["OSC"]["prox"] = LearnEntry{"Mélange une version étouffée de lui-même — de la « profondeur » sans avoir besoin d’un autre module.", "prox=0 c’est exactement la sortie brute ; en montant, cela mélange par-dessus un passe-bas à 1 pôle très doux.", "Montez PROX lentement sur une sortie SAW riche en harmoniques : le son s’assombrit sans FILTER."};
    t["OSC"]["in:pitch"] = LearnEntry{"CV 1 V/oct — s’ajoute à FREQ.", "", ""};
    t["OSC"]["in:fm"] = LearnEntry{"Entrée de FM through-zero.", "", ""};
    t["OSC"]["in:pwm"] = LearnEntry{"CV qui s’ajoute à PW.", "", ""};
    t["OSC"]["in:sync"] = LearnEntry{"Trigger de hard sync (nécessite SYNC_ENABLE).", "", ""};
    t["OSC"]["out:sine"] = LearnEntry{"Sortie sinusoïdale.", "", ""};
    t["OSC"]["out:tri"] = LearnEntry{"Sortie triangulaire.", "", ""};
    t["OSC"]["out:saw"] = LearnEntry{"Sortie dent de scie (antialiasing PolyBLEP).", "", ""};
    t["OSC"]["out:pulse"] = LearnEntry{"Sortie d’impulsion (largeur = PW).", "", ""};
    t["OSC"]["out:sub"] = LearnEntry{"Sous-oscillateur (une ou deux octaves en dessous).", "", ""};
    t["WAVETABLE"]["freq"] = LearnEntry{"Fréquence de base. 1 V/oct par l’entrée 1V/O.", "", ""};
    t["WAVETABLE"]["fine"] = LearnEntry{"Accord fin en cents (±100).", "", ""};
    t["WAVETABLE"]["pos"] = LearnEntry{"Position sur l’axe de FORME : 0 = scie, ⅓ = carrée, ⅔ = formant (une voyelle), 1 = sinus. S’ajoute à la CV de POS et au DRIFT.", "Les 16 tables sont générées par une recette spectrale fixe dans prepare() — sans fichier de données ; à bande limitée en 10 mip-maps pour ne pas aliaser dans l’aigu.", "Branchez ENVELOPE.env → POS : la forme s’ouvre avec la note."};
    t["WAVETABLE"]["warp"] = LearnEntry{"Distorsion de phase (Casio CZ / le WAVE CUT du WAVE-6) : elle comprime la première moitié du cycle dans une fenêtre qui se resserre — de l’identité (0) à une quasi-impulsion brillante (1).", "Elle ne change pas la table, seulement la façon dont la phase la parcourt — elle crée des harmoniques aiguës gratuitement.", ""};
    t["WAVETABLE"]["fm_amount"] = LearnEntry{"Profondeur de la FM linéaire de l’entrée FM.", "", ""};
    t["WAVETABLE"]["drift"] = LearnEntry{"Balayage lent autonome de POS — la wavetable respire. 0 = déterministe.", "", ""};
    t["WAVETABLE"]["in:pitch"] = LearnEntry{"CV 1 V/oct.", "", ""};
    t["WAVETABLE"]["in:pos"] = LearnEntry{"CV ajoutée à POS (un LFO, une enveloppe, DRIFT…).", "", ""};
    t["WAVETABLE"]["in:fm"] = LearnEntry{"Audio pour la FM linéaire (× FM_AMOUNT).", "", ""};
    t["WAVETABLE"]["in:capture"] = LearnEntry{"Audio à capturer comme table — depuis un AUDIO-IN, un OSC, n’importe quelle sortie audio du graphe.", "Sans câble ici, GRAB ne fait rien et POS=1 c’est le sinus procédural.", ""};
    t["WAVETABLE"]["in:grab"] = LearnEntry{"Trigger : au front montant, il prend 1024 échantillons de CAPTURE (DC retirée + normalisée) — cela devient l’image au sommet de POS (un crossfade de ~0,9 à 1,0). Sans détection de hauteur : accordez la source à l’oreille.", "Branchez CLOCK → GRAB : la table se renouvelle à chaque mesure.", ""};
    t["WAVETABLE"]["out:out"] = LearnEntry{"La forme d’onde balayée.", "", ""};
    t["ADDITIVE"]["freq"] = LearnEntry{"Fréquence de base. 1 V/oct par l’entrée 1V/O.", "", ""};
    t["ADDITIVE"]["fine"] = LearnEntry{"Accord fin en cents (±100).", "", ""};
    t["ADDITIVE"]["tilt"] = LearnEntry{"Brillance — l’inclinaison du spectre. 0 = sombre (les harmoniques chutent vite, ~k^-2,6) ; 1 = presque plat (les 64 partiels tous forts).", "C’est l’inverse d’un filtre : au lieu de couper l’aigu, on choisit combien d’énergie chaque partiel reçoit à la construction.", "Branchez ENVELOPE.env → TILT : le timbre ouvre sa brillance avec la note."};
    t["ADDITIVE"]["comb"] = LearnEntry{"Peigne spectral : il creuse des vallées dans le spectre. 0 = plat ; 1 = 12 dents, vallées profondes — un formant grossier ou un effet de filtre en peigne, sans rien filtrer.", "g_k = (1−comb) + comb·(0,5 + 0,5·cos(2π·dents·k/64)), dents = 1 + 11·comb.", ""};
    t["ADDITIVE"]["odd"] = LearnEntry{"Balance impair/pair des partiels. 0 = la série complète ; +1 = impairs seulement (carrée, clarinette, creux et brillant) ; −1 = pairs seulement (une octave au-dessus, un son nasal).", "", ""};
    t["ADDITIVE"]["stretch"] = LearnEntry{"Inharmonicité — elle étire ou comprime les partiels. 0 = harmonique (rapport k) ; +1 = étiré (cloche, métal, aigu du piano) ; −1 = comprimé (partiels serrés, battement dense).", "rapport_k = k + stretch·0,004·k·(k−1) — l’effet est quadratique : presque rien sur les premiers partiels, fort sur ceux du haut.", "Modulez STRCH avec un LFO lent : le son se métallise puis revient."};
    t["ADDITIVE"]["tension"] = LearnEntry{"FIBRE : la tension sur le faisceau de partiels. Chaque partiel porte une charge proportionnelle à sa force ; au-delà de son seuil il SE DÉCHIRE — crépite et se tait — et sa charge passe à ses voisins (avalanches). Le fondamental ne se déchire jamais. 0 = l’ADDITIVE habituel.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Fr
inline void lote032() {
    LearnTable& t = learnTableFrMutable();
    t["ADDITIVE"]["in:tension"] = LearnEntry{"CV ajoutée à TENS — une enveloppe ou un LFO lent ici, c’est une pression qui s’accumule.", "", ""};
    t["ADDITIVE"]["in:reset"] = LearnEntry{"Tisse un faisceau neuf : toutes les fibres entières, d’autres seuils.", "", ""};
    t["ADDITIVE"]["out:tear"] = LearnEntry{"Une impulsion à chaque fibre qui se déchire (une avalanche donne une impulsion).", "", ""};
    t["ADDITIVE"]["out:intact"] = LearnEntry{"La fraction du faisceau encore entière (1 = aucune cicatrice ; près de 0 = seulement le fondamental).", "", ""};
    t["BLEFE"]["truthfulness"] = LearnEntry{"Le taux de vérité : la chance que chaque signal soit vrai (confirmé après la fenêtre) et non un bluff.", "", ""};
    t["BLEFE"]["window"] = LearnEntry{"La fenêtre d’attente : combien de temps après le signal la vérité se confirme (0,05–4 s).", "", ""};
    t["BLEFE"]["memory"] = LearnEntry{"La vitesse à laquelle la confiance bouge à chaque résolution (moyenne mobile) : haut = oublie vite.", "", ""};
    t["BLEFE"]["threshold"] = LearnEntry{"Où la confiance doit tomber, une fois construite, pour que ce soit une trahison.", "", ""};
    t["BLEFE"]["seed"] = LearnEntry{"Graine du jeu : la même graine, les mêmes vérités et mensonges.", "", ""};
    t["BLEFE"]["in:in"] = LearnEntry{"Chaque déclenchement est un signal (un CLOCK, un ARP, une note).", "", ""};
    t["BLEFE"]["in:reset"] = LearnEntry{"Le pardon : la confiance revient au neutre et le refus cesse.", "", ""};
    t["BLEFE"]["out:signal"] = LearnEntry{"Le signal — toujours la même impulsion, vérité ou bluff : personne ne distingue au son.", "", ""};
    t["BLEFE"]["out:truth"] = LearnEntry{"La vérité cachée, à l’instant du signal — pour qui veut tricher.", "", ""};
    t["BLEFE"]["out:confirm"] = LearnEntry{"La confirmation : une impulsion quand la fenêtre se ferme et que le signal était vrai.", "", ""};
    t["BLEFE"]["out:trust"] = LearnEntry{"La confiance (0–1) : monte avec les vérités, baisse avec les bluffs.", "", ""};
    t["BLEFE"]["out:response"] = LearnEntry{"La réponse : une impulsion à chaque résolution, de hauteur = confiance. Après la trahison, elle se tait — la voix refuse.", "", ""};
    t["BLEFE"]["out:betrayal"] = LearnEntry{"Une impulsion à l’instant de la trahison (seulement après que la confiance a dépassé 0,65).", "", ""};
    t["APOCRIFO"]["mode"] = LearnEntry{"0 CORRODÉ : le passé revient à l’envers et rongé, le présent s’abaisse. 1 COUPE : le passé revient net, raccords au zéro (coupe de montage). 2 PARENTHÈSE : le présent bégaie pendant que le patch continue.", "", ""};
    t["APOCRIFO"]["min_age"] = LearnEntry{"De combien loin, au minimum, vient la citation (5–55 s ; jusqu’à 60 s de mémoire).", "", ""};
    t["APOCRIFO"]["length"] = LearnEntry{"La durée de la citation (0,1–3 s). En PARENTHÈSE, le passage qui bégaie fait ¼ de cela.", "", ""};
    t["APOCRIFO"]["chance"] = LearnEntry{"Citations toutes seules : 0 = seulement par déclenchement ; 1 = une toutes les ~10 s en moyenne.", "", ""};
    t["APOCRIFO"]["depth"] = LearnEntry{"De combien le présent s’abaisse sous la citation (CORRODÉ, PARENTHÈSE).", "", ""};
    t["APOCRIFO"]["seed"] = LearnEntry{"Graine : d’où viennent les citations et quand elles tombent (avec PROB).", "", ""};
    t["APOCRIFO"]["in:in"] = LearnEntry{"L’audio que l’APOCRIFO écoute et retient (la mémoire garde l’entrée, jamais sa propre sortie).", "", ""};
    t["APOCRIFO"]["in:trigger"] = LearnEntry{"Cite maintenant (s’il y a déjà assez de passé).", "", ""};
    t["APOCRIFO"]["out:out"] = LearnEntry{"L’audio, avec les citations.", "", ""};
    t["APOCRIFO"]["out:active"] = LearnEntry{"Haut pendant qu’une citation joue.", "", ""};
    t["APOCRIFO"]["out:age"] = LearnEntry{"De combien loin est venue la dernière citation (âge/60 s).", "", ""};
    t["ADDITIVE"]["drift"] = LearnEntry{"Scintillement — chaque partiel reçoit un micro-désaccord et une respiration d’amplitude venue de sinusoïdes lentes. 0 = déterministe.", "Sans RNG : c’est la somme de sinusoïdes incommensurables, donc le parcours ne se répète pas mais le rendu est reproductible.", ""};
    t["ADDITIVE"]["fm_amount"] = LearnEntry{"Profondeur de la FM linéaire de l’entrée FM.", "", ""};
    t["ADDITIVE"]["in:pitch"] = LearnEntry{"CV 1 V/oct.", "", ""};
    t["ADDITIVE"]["in:tilt"] = LearnEntry{"CV ajoutée à TILT.", "", ""};
    t["ADDITIVE"]["in:stretch"] = LearnEntry{"CV ajoutée à STRCH.", "", ""};
    t["ADDITIVE"]["in:fm"] = LearnEntry{"Audio pour la FM linéaire (× FM_AMOUNT).", "", ""};
    t["ADDITIVE"]["out:out"] = LearnEntry{"La somme des 64 partiels, avec un suiveur de gain + tanh pour éviter la saturation.", "", ""};
    t["OPERATOR"]["freq"] = LearnEntry{"Fréquence de l’opérateur A. 1 V/oct par l’entrée 1V/O.", "", ""};
    t["OPERATOR"]["fine"] = LearnEntry{"Accord fin en cents (±100).", "", ""};
    t["OPERATOR"]["algo"] = LearnEntry{"Quel opérateur module lequel — 8 algorithmes, de 0 (A→B→C→D, le plus « FM ») à 7 (A,B,C,D en parallèle, additif/orgue).", "L’ordre est toujours A→B→C→D et seul A a de la rétroaction, donc il n’y a pas de boucle entre opérateurs — le calcul se fait en une passe.", "Commencez à 0 avec un INDEX moyen et tournez ALGO lentement : le spectre se réorganise à chaque pas."};
    t["OPERATOR"]["index"] = LearnEntry{"Profondeur de modulation globale. 0 = les 4 opérateurs sont des sinusoïdes pures ; 1 ≈ 6 cycles d’écart de phase (très brillant).", "En FM, l’indice contrôle combien de bandes latérales apparaissent et avec quelle force (les fonctions de Bessel de Chowning).", "Branchez ENVELOPE.env → IDX : l’attaque brillante qui s’assombrit dans la queue — le « son DX »."};
    t["OPERATOR"]["feedback"] = LearnEntry{"L’opérateur A module sa propre phase (la moyenne des 2 derniers échantillons, à la DX7).", "À lui seul il mène déjà la sinusoïde d’A vers une dent de scie — une source d’harmoniques sans avoir besoin d’un autre opérateur.", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Fr
inline void lote033() {
    LearnTable& t = learnTableFrMutable();
    t["OPERATOR"]["ratio_b"] = LearnEntry{"Rapport de fréquence de l’opérateur B par rapport à A, QUANTIFIÉ : 0,5 / 1 / 1,5 / 2 / 2,5 / 3 / 4 / 5 / 7 / 9.", "Un nombre entier = harmonique (timbre musical) ; une fraction (2,5) = inharmonique (cloche, métal). C’est le QUANTIZER de la hauteur, mais pour le timbre.", ""};
    t["OPERATOR"]["ratio_c"] = LearnEntry{"Rapport de l’opérateur C (la même table).", "", ""};
    t["OPERATOR"]["ratio_d"] = LearnEntry{"Rapport de l’opérateur D (la même table).", "", ""};
    t["OPERATOR"]["drift"] = LearnEntry{"Micro-désaccord lent et indépendant par opérateur. Déterministe (somme de sinus, sans RNG). 0 = aucun désaccord.", "", ""};
    t["OPERATOR"]["in:pitch"] = LearnEntry{"CV 1 V/oct.", "", ""};
    t["OPERATOR"]["in:index"] = LearnEntry{"CV ajoutée à INDEX.", "", ""};
    t["OPERATOR"]["out:out"] = LearnEntry{"La somme des porteuses de l’algorithme, ÷ le nombre de porteuses + softclip.", "", ""};
    t["PULSAR"]["freq"] = LearnEntry{"Taux de répétition des pulsarets = la HAUTEUR (20–2000 Hz, +CV 1 V/oct). Chaque déclenchement lance un grain ; le silence entre eux est ce qui définit la note.", "Synthèse pulsar (Curtis Roads) : un train de pulsarets — grain court + silence, période totale p. freq = 1/p.", "SEQUENCE.pitch → PIT : une mélodie. Descendez vers ~30 Hz et chaque pulsaret devient un événement séparé (rythme)."};
    t["PULSAR"]["formant"] = LearnEntry{"Fréquence interne du pulsaret = le TIMBRE, INDÉPENDANT de la hauteur (0,1–8×, +CV). Basse = creux/formantique ; haute = brillant/nasal. Elle ne désaccorde PAS.", "C’est la seconde fréquence de la synthèse pulsar : formant = 1/d (d = durée du pulsaret). Le peigne harmonique reste sur les multiples de freq ; le formant ne déplace que l’ENVELOPPE spectrale.", "LFO → FQM : un « wah » sans filtre. À formant≈1 le pulsaret remplit toute la période (duty 100 %)."};
    t["PULSAR"]["shape"] = LearnEntry{"Forme du pulsaret : 0 = 1 cycle de sinus ; jusqu’à 1 = 2–3 cycles + une harmonique aiguë (impulsion plus étroite et plus riche).", "", ""};
    t["PULSAR"]["window"] = LearnEntry{"Enveloppe du grain : 0 ≈ rectangulaire (transitoires dures, brillant), 0,4 = Hann (propre), 1 = expodec (attaque rapide + queue — percussif).", "La fenêtre de grain granulaire. La rectangulaire fuit en large bande aux bords ; Hann/expodec adoucissent.", ""};
    t["PULSAR"]["jitter"] = LearnEntry{"Écart Rasgo SEMÉ dans la période et l’amplitude de chaque pulsaret — du train rigide au nuage irrégulier. Déterministe (il se reproduit avec la graine).", "", ""};
    t["PULSAR"]["mask"] = LearnEntry{"Probabilité de SAUTER un pulsaret (Roads) : 0 = train plein, 1 = presque tout en silence. Cela raréfie la texture sans changer la hauteur.", "Le masking de la synthèse pulsar — il crée des motifs rythmiques burlesques par soustraction.", ""};
    t["PULSAR"]["spread"] = LearnEntry{"Pulsarets alternés envoyés à G/D (± spread) — largeur stéréo par granulation. 0 = mono.", "", ""};
    t["PULSAR"]["level"] = LearnEntry{"Sortie, avec un softclip (tanh) avant.", "", ""};
    t["PULSAR"]["in:pitch"] = LearnEntry{"CV 1 V/oct ajoutée à FREQ.", "", ""};
    t["PULSAR"]["in:formant_mod"] = LearnEntry{"CV (en octaves) ajoutée à FORMANT — elle déplace le timbre sans toucher à la hauteur.", "", ""};
    t["PULSAR"]["out:out"] = LearnEntry{"Canal gauche (mono si SPREAD=0).", "", ""};
    t["PULSAR"]["out:r"] = LearnEntry{"Canal droit.", "", ""};
    t["SPECTRA"]["voices"] = LearnEntry{"Combien de sinusoïdes le banc de resynthèse utilise (2–24). Peu = une caricature du spectre ; beaucoup = une resynthèse fidèle. Chaque voix hérite d’un des partiels les plus forts trouvés par l’analyse.", "Resynthèse spectrale (Panharmonium / vocodeur de phase) : le module ÉCOUTE `in`, trouve les pics du spectre à court terme et ré-oscille. L’`ADDITIVE` construit à partir de rien ; ici le matériau est le son qui entre.", "Un VOICE faible + STRETCH = une ombre inharmonique du son. OSC/ADDITIVE → IN, un VOICE élevé = presque un clone."};
    t["SPECTRA"]["blur"] = LearnEntry{"À quelle VITESSE chaque voix poursuit le partiel qu’elle a hérité : 0 = elle se verrouille sur le son (les transitoires passent), 1 = elle traîne ~0,6 s (cela floute, chœur fantôme, le son « fond »).", "C’est la constante de temps du glissement fréq/amp des voix — sans zipper à aucune position.", ""};
    t["SPECTRA"]["shift"] = LearnEntry{"Transpose la RESYNTHÈSE (±2 octaves, +CV 1 V/oct sur PIT) sans toucher à l’analyse — un pitch-shift du spectre, formant compris.", "", "LFO → PIT : le spectre entier monte et descend."};
    t["SPECTRA"]["stretch"] = LearnEntry{"Écarte/rapproche les partiels de la resynthèse autour du milieu → inharmonique (cloche, métal) sans changer la hauteur perçue.", "", ""};
    t["SPECTRA"]["tone"] = LearnEntry{"Inclinaison spectrale de la sortie : <0 elle atténue l’aigu des voix, >0 elle le relève. 0 = fidèle à l’analyse.", "", ""};
    t["SPECTRA"]["jitter"] = LearnEntry{"Wobble lent et SEMÉ dans la fréquence de chaque voix (±3 %·jitter) — la resynthèse « respire », jamais identique. Déterministe. 0 = statique.", "", ""};
    t["SPECTRA"]["freeze"] = LearnEntry{"Gèle les cibles des voix : l’analyse s’arrête, le banc continue d’osciller sur le dernier spectre. Un pad infini à partir de n’importe quel son.", "C’est le *spectral freeze* classique. Retirez l’entrée après le gel et la note reste.", "FRZ ← un gate du CLOCK : des fenêtres de spectre fixe alternant avec le son vivant."};
    t["SPECTRA"]["mix"] = LearnEntry{"Sec (ce qui entre dans IN) ↔ resynthétisé. 0 = bypass. Sans IN, seul le mouillé compte.", "", ""};
    t["SPECTRA"]["in:in"] = LearnEntry{"Le son à ANALYSER — n’importe quelle voix, un DRUM, un enregistrement. Laissée libre → un bruit interne de −30 dB avec deux partiels qui dérivent lentement (semés) alimente l’analyse : SPECTRA seul est un drone tonal qui évolue.", "", ""};
    t["SPECTRA"]["in:pitch"] = LearnEntry{"CV 1 V/oct ajoutée à SHIFT.", "", ""};
    t["SPECTRA"]["in:freeze"] = LearnEntry{"Gate : tant qu’il est haut, il gèle (= l’interrupteur FRZ).", "", ""};
    t["SPECTRA"]["out:out"] = LearnEntry{"Canal gauche du banc resynthétisé + MIX.", "", ""};
    t["SPECTRA"]["out:r"] = LearnEntry{"Canal droit — voix impaires/paires panoramisées.", "", ""};
    t["PLL"]["freq"] = LearnEntry{"Fréquence libre — utilisée quand REF n’est pas branchée, et comme point de départ quand elle l’est.", "", ""};
    t["PLL"]["fine"] = LearnEntry{"Accord fin en cents.", "", ""};
    t["PLL"]["shape"] = LearnEntry{"Morphing continu : sinus → triangle → scie → carrée.", "", ""};
    t["PLL"]["ratio"] = LearnEntry{"Multiplie la phase de la référence avant de comparer — le PLL se verrouille sur des sous/sur-harmoniques de REF, pas seulement sur la même note.", "Un RATIO faible se verrouille sur un sous-multiple très lent de la référence — presque un diviseur d’horloge par boucle de phase.", "Branchez REF sur un OSC.saw grave et balayez RATIO : le PLL saute entre le verrouillage à l’octave, à la quinte, à des diviseurs très profonds."};
    t["PLL"]["lock_gain"] = LearnEntry{"La force avec laquelle le PLL poursuit la référence — basse, il ne s’accroche qu’aux notes proches ; haute, il atteint les lointaines (mais moins stable si le rapport n’est pas exact).", "", ""};
    t["PLL"]["fm_amount"] = LearnEntry{"Quantité de FM linéaire par l’entrée FM.", "", ""};
    t["PLL"]["feedback_amount"] = LearnEntry{"Quelle part du réseau de rétroaction (FTYP) entre dans la phase lue.", "Le réseau module la PHASE, pas la fréquence, et seulement sur la LECTURE de la forme — il n’écrit jamais dans l’accumulateur de phase (c’est pourquoi il ne désaccorde pas le PLL, il ne crée que de la texture).", ""};
    t["PLL"]["feedback_type"] = LearnEntry{"Type de rétroaction : direct / redressé / capacitif (mémoire lente) / impulsion / « transistor » (tanh asymétrique) / reflux.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Fr
inline void lote034() {
    LearnTable& t = learnTableFrMutable();
    t["PLL"]["in:pitch"] = LearnEntry{"CV 1 V/oct — multiplie FREQ.", "", ""};
    t["PLL"]["in:fm"] = LearnEntry{"Entrée de FM linéaire.", "", ""};
    t["PLL"]["in:ref"] = LearnEntry{"Référence externe (une scie bipolaire, par ex. OSC.saw) — présente, le PLL poursuit sa phase au lieu de tourner librement.", "", ""};
    t["PLL"]["out:out"] = LearnEntry{"La forme d’onde (SHAPE), à la fréquence corrigée par la poursuite de phase.", "", ""};
    t["PLL"]["out:ring"] = LearnEntry{"out × ref — le même hétérodyne classique entre deux oscillateurs.", "", ""};
    t["PLL"]["out:lock"] = LearnEntry{"0..1 — à quel point le détecteur de phase est proche de zéro (1 = verrouillé).", "", "Branchez LOCK sur un VCA : le volume monte tout seul quand le PLL se verrouille sur la référence, et tombe quand il « chasse »."};
    t["CHORD"]["freq"] = LearnEntry{"Fréquence de base — la fondamentale de l’accord.", "", ""};
    t["CHORD"]["chord"] = LearnEntry{"Choisit la forme de l’accord parmi 10 tables (unisson, octaves, quinte, majeur, mineur, sus4, maj7, min7, dim, add9).", "", ""};
    t["CHORD"]["voices"] = LearnEntry{"Combien de voix sonnent (2-4) — moins de voix, un accord plus simple même avec CHORD élevé.", "", ""};
    t["CHORD"]["inversion"] = LearnEntry{"Monte les voix les plus graves d’une octave — une inversion de l’accord.", "", ""};
    t["CHORD"]["detune"] = LearnEntry{"Désaccorde légèrement les voix entre elles — un chœur.", "", ""};
    t["CHORD"]["wave"] = LearnEntry{"Fait un morphing de la forme de chaque voix : scie → impulsion → triangle.", "", ""};
    t["CHORD"]["drift"] = LearnEntry{"Marche lente et indépendante par voix.", "", ""};
    t["CHORD"]["voicing"] = LearnEntry{"Active la conduite des voix : au changement d’accord, chaque voix glisse vers le ton le PLUS PROCHE de celui qu’elle jouait, au lieu de sauter directement.", "Sans VLEAD tout changement est parallèle (toutes les voix sautent ensemble) ; avec VLEAD le mouvement est minimal — une affectation gloutonne par distance, avec glide.", "Comparez CHORD en variation avec VLEAD activé/désactivé : désactivé cela sonne « en bloc », activé cela sonne comme un chœur qui conduit ses voix."};
    t["CHORD"]["in:pitch"] = LearnEntry{"CV 1 V/oct — s’ajoute à la base FREQ.", "", ""};
    t["CHORD"]["in:chord_cv"] = LearnEntry{"CV qui s’ajoute au potentiomètre CHORD — modulez-la avec HARMONY.root pour des progressions qui changent toutes seules.", "", ""};
    t["CHORD"]["in:fm"] = LearnEntry{"FM linéaire simple sur toutes les voix.", "", ""};
    t["CHORD"]["out:out"] = LearnEntry{"Somme normalisée (1/√voix) des voix actives.", "", ""};
    t["NOISE"]["rate"] = LearnEntry{"Rythme de l’horloge interne du S&H/smooth (ignoré si TRIG est branchée).", "", ""};
    t["NOISE"]["slew"] = LearnEntry{"Temps de glissement de la sortie SMTH — 0 c’est instantané (un palier, cela devient presque un S&H), 1 c’est ~2 s de glisse.", "", ""};
    t["NOISE"]["spread"] = LearnEntry{"Tire le tirage de l’uniforme vers la cloche (la moyenne de 4 uniformes) — cela affecte SH et SMTH.", "spread=0 est uniforme (il tombe pareil sur n’importe quelle valeur) ; spread=1 concentre près de 0.", ""};
    t["NOISE"]["poisson"] = LearnEntry{"Remplace l’horloge interne périodique par un processus de Poisson LIBRE — SH/SMTH se mettent à jour à des instants aléatoires, non asservis à une horloge. RATE devient le taux moyen.", "L’intervalle est un mélange entre la période régulière et un tirage exponentiel (t = −ln(U)/λ) ; poisson=1 c’est du Poisson pur. Ignoré si TRIG est branchée.", "C’est le « compteur Geiger » — le pendant de la sortie GEIG du BOXCAR (#51). Semé : deux rendus identiques."};
    t["NOISE"]["in:trigger"] = LearnEntry{"Trigger externe pour le S&H/SMTH — présent, il remplace l’horloge interne (RATE).", "", ""};
    t["NOISE"]["in:in"] = LearnEntry{"Source que le S&H échantillonne — sans câble, le S&H utilise le tirage interne au lieu de l’entrée.", "", ""};
    t["NOISE"]["out:white"] = LearnEntry{"Bruit blanc — énergie égale à toute fréquence.", "", ""};
    t["NOISE"]["out:pink"] = LearnEntry{"Bruit rose — chute de ~3 dB/octave (filtre Kellet à 7 pôles). Plus naturel pour le vent/la mer que le blanc.", "", ""};
    t["NOISE"]["out:brown"] = LearnEntry{"Bruit brun — chute de ~6 dB/octave (marche aléatoire filtrée). Grave, sourd.", "", ""};
    t["NOISE"]["out:sh"] = LearnEntry{"Sample & hold — il maintient une nouvelle valeur à chaque impulsion (RATE ou TRIG), par paliers.", "", ""};
    t["NOISE"]["out:smooth"] = LearnEntry{"Une tension qui glisse vers une nouvelle cible à chaque impulsion, au lieu de sauter — le « smooth random » du Buchla 266.", "", "Comparez SH et SMTH au même RATE : SH saute, SMTH glisse."};
    t["NOISE"]["out:blue"] = LearnEntry{"Bruit bleu — monte de ~3 dB/octave (blanc différencié). Plus aigu/rugueux que le blanc.", "", ""};
    t["NOISE"]["out:violet"] = LearnEntry{"Bruit violet — monte de ~6 dB/octave (différencié 2×). Encore plus aigu que le bleu — presque uniquement du souffle.", "", ""};
    t["NOISE"]["out:bit"] = LearnEntry{"1 bit bipolaire (+1/−1) directement du générateur, qui change à chaque échantillon — une texture numérique dure, différente du palier du S&H (qui ne change qu’à l’impulsion).", "", ""};
    t["MATTER"]["freq"] = LearnEntry{"Fréquence fondamentale du banc de modes.", "", ""};
    t["MATTER"]["structure"] = LearnEntry{"Corde (0, modes harmoniques) → cloche/métal (1, modes étirés/inharmoniques).", "", ""};
    t["MATTER"]["brightness"] = LearnEntry{"Combien de modes aigus sonnent — la décroissance d’amplitude par mode.", "", ""};
    t["MATTER"]["damping"] = LearnEntry{"Combien de temps les modes continuent de sonner après avoir été excités.", "", ""};
    t["MATTER"]["position"] = LearnEntry{"Où l’objet est excité — cela décide QUELS modes reçoivent de l’énergie (frapper sur le nœud d’une harmonique ne l’excite pas).", "", "Balayez POS lentement avec une frappe constante : certains modes disparaissent, d’autres apparaissent — c’est la physique réelle du jeu en un point différent."};
    t["MATTER"]["exciter"] = LearnEntry{"Quelle quantité de bruit entre dans la rafale de la frappe interne.", "", ""};
    t["MATTER"]["mix"] = LearnEntry{"Sec (excitation brute) ↔ mouillé (résonance des modes).", "", ""};
    t["MATTER"]["in:in"] = LearnEntry{"Entrée audio pour exciter les modes (un clic, du bruit, une voix).", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Fr
inline void lote035() {
    LearnTable& t = learnTableFrMutable();
    t["MATTER"]["in:strike"] = LearnEntry{"Trigger — déclenche une frappe interne (une courte rafale de bruit).", "", ""};
    t["MATTER"]["in:freq_mod"] = LearnEntry{"CV 1 V/oct qui multiplie FREQ.", "", ""};
    t["MATTER"]["in:struct_mod"] = LearnEntry{"CV qui s’ajoute à STRC.", "", ""};
    t["MATTER"]["out:out"] = LearnEntry{"Mélange entre l’excitation brute et la résonance des 24 modes.", "", ""};
    t["STRING"]["freq"] = LearnEntry{"Fréquence de la corde — la longueur de la boucle de retard.", "", ""};
    t["STRING"]["decay"] = LearnEntry{"Sustain — combien de temps la corde continue de sonner.", "", ""};
    t["STRING"]["damping"] = LearnEntry{"Brillance — élevé, cela laisse la corde plus sombre, en éteignant les harmoniques plus vite.", "", ""};
    t["STRING"]["position"] = LearnEntry{"Où la corde est pincée — un filtre en peigne sur l’excitation, dont le nœud en POS n’est pas excité.", "", "Balayez POS : en certains points, des harmoniques disparaissent — c’est la physique réelle du pincement d’une corde en des endroits différents."};
    t["STRING"]["exciter"] = LearnEntry{"Quelle quantité de bruit entre dans la frappe (PLK).", "", ""};
    t["STRING"]["drive"] = LearnEntry{"Un amplificateur après la corde : il relève le corps, aplatit l’attaque et allonge la note. Le volume monte avec lui.", "", ""};
    t["STRING"]["mix"] = LearnEntry{"Sec ↔ résonance de la corde.", "", ""};
    t["STRING"]["in:in"] = LearnEntry{"Entrée continue — elle excite la corde comme un archet, au lieu d’une frappe unique.", "Le tanh dans la boucle garantit la stabilité — l’archet mène à un cycle limite, non à la divergence (le même principe que le FILTER en auto-oscillation).", ""};
    t["STRING"]["in:pluck"] = LearnEntry{"Trigger — pince la corde (une rafale de bruit filtrée par la position).", "", ""};
    t["STRING"]["in:freq_mod"] = LearnEntry{"CV 1 V/oct qui multiplie FREQ.", "", ""};
    t["STRING"]["in:damp_mod"] = LearnEntry{"CV qui s’ajoute à DAMP.", "", ""};
    t["STRING"]["out:out"] = LearnEntry{"Sec + résonance de la corde, mélangés par MIX.", "", ""};
    t["DRUM"]["tone"] = LearnEntry{"Hauteur du corps (20–1000 Hz). Grave = grosse caisse, médium = tom/caisse claire, aigu = clave. 1 V/oct par l’entrée PIT.", "Le corps est une sinusoïde avec une enveloppe de hauteur — à la frappe la fréquence bondit puis retombe sur TONE (le « pow » de la 808).", ""};
    t["DRUM"]["bend"] = LearnEntry{"Profondeur de l’enveloppe de hauteur. 0 = tonal (la fréquence reste sur TONE) ; 1 = un balayage de grosse caisse (elle bondit ×6 puis descend).", "C’est le pitch-sweep classique de la voix de grosse caisse — ce qui donne du poids au transitoire.", ""};
    t["DRUM"]["decay"] = LearnEntry{"Temps de décroissance général (~20 ms à ~2 s). Court = un clic/laser ; long = un sub qui se soutient.", "", ""};
    t["DRUM"]["snap"] = LearnEntry{"Dose de la rafale de bruit d’attaque — le « crack » de la caisse claire, le souffle du charleston, le clic de la grosse caisse.", "Du bruit blanc à travers un passe-haut dont la coupure monte avec MAP (808 sourde → acoustique brillante), avec une enveloppe propre très courte.", ""};
    t["DRUM"]["map"] = LearnEntry{"Caractère 808 → 909 → acoustique. En montant : le corps gagne un clic (tanh), le bruit devient plus aigu, un peu de drive entre.", "", ""};
    t["DRUM"]["drive"] = LearnEntry{"Saturation de sortie (tanh + makeup) — le crunch de la 909.", "", ""};
    t["DRUM"]["roll"] = LearnEntry{"Auto-déclenchement interne. 0 = seulement le gate externe ; au-delà, la voix se redéclenche à ~2–40 Hz — roulement, buzz, et le mode qui joue tout seul.", "", ""};
    t["DRUM"]["drift"] = LearnEntry{"Humanisation : chaque frappe varie légèrement en hauteur/décroissance/niveau. D’un xorshift semé et avancé SUR le déclenchement — les mêmes gates → le même audio. 0 = frappes identiques.", "", ""};
    t["DRUM"]["in:gate"] = LearnEntry{"Trigger — une impulsion, une frappe.", "", ""};
    t["DRUM"]["in:accent"] = LearnEntry{"CV d’accent : elle met à l’échelle le niveau (et la brillance) de la frappe. Branchez TRIGSEQ.accent ici.", "", ""};
    t["DRUM"]["in:tone"] = LearnEntry{"CV 1 V/oct ajoutée par-dessus le potentiomètre TONE (des toms accordés depuis un SEQUENCE).", "", ""};
    t["DRUM"]["out:out"] = LearnEntry{"La voix — corps + crack, saturée par DRIVE.", "", ""};
    t["SIGNAL-IN"]["gain"] = LearnEntry{"Gain appliqué à l’entrée audio en direct.", "", ""};
    t["SIGNAL-IN"]["bend"] = LearnEntry{"Plage du pitch-bend MIDI, en demi-tons (0–24). Elle affecte la sortie 1V/O.", "", ""};
    t["SIGNAL-IN"]["cc_num"] = LearnEntry{"Quel Control Change MIDI la sortie CC suit (1 = molette de modulation).", "", ""};
    t["SIGNAL-IN"]["listen"] = LearnEntry{"Active l’entrée extérieure : l’audio du système (micro, instrument) et le MIDI. Elle démarre éteinte — l’application n’ouvre le micro et le MIDI que si elle est allumée et qu’une sortie est câblée.", "", ""};
    t["SIGNAL-IN"]["out:out"] = LearnEntry{"Audio de l’entrée du système, canal gauche — sans rien qui capture, du silence (il ne se bloque jamais, il ne lit jamais de déchets).", "Le côté récepteur d’un anneau SPSC alimenté par un thread de capture externe (`AlsaSource`) ; le cœur `rasgo_modular_core` ne sait pas ce qu’est ALSA.", "Lancez un autre instrument et branchez L sur un FILTER — le Rasgo se met à traiter de l’audio venu de l’extérieur."};
    t["SIGNAL-IN"]["out:r"] = LearnEntry{"Audio de l’entrée, canal droit.", "", ""};
    t["SIGNAL-IN"]["out:pitch"] = LearnEntry{"Hauteur de la note MIDI jouée, en CV 1 V/oct (note 60 = 0 V), avec le pitch-bend ajouté (× BEND).", "Une voix MONOPHONIQUE avec pile de notes (last-note priority) : relâchez la note du haut et celle du bas resonne à nouveau. C’est le pendant en entrée du NOTE-OUT.", ""};
    t["SIGNAL-IN"]["out:gate"] = LearnEntry{"Haut tant qu’une touche est enfoncée (une rampe anti-clic de 1 ms).", "", ""};
    t["SIGNAL-IN"]["out:vel"] = LearnEntry{"Vélocité de la dernière note (0–1), maintenue.", "", ""};
    t["SIGNAL-IN"]["out:cc"] = LearnEntry{"La valeur du CC nº CC# (0–1), maintenue.", "", ""};
    t["SIGNAL-IN"]["clk_div"] = LearnEntry{"La division de l’horloge MIDI sur la sortie CLK : noire, croche (par défaut, accordée au MULT 2 du CLOCK), double croche ou les 24 impulsions par noire.", "", ""};
    t["SIGNAL-IN"]["out:clk"] = LearnEntry{"Des impulsions au tempo de l’horloge MIDI qui arrive (d’une DAW, d’un autre logiciel ou d’une machine), à la division DIV. Branchez-la sur l’EXT du CLOCK : le patch suit le tempo extérieur.", "Les impulsions sortent propres, sans le tremblement des blocs audio : un filtre de temps (une DLL, comme celle de JACK) place chacune, avec un petit retard constant.", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Fr
inline void lote036() {
    LearnTable& t = learnTableFrMutable();
    t["SIGNAL-IN"]["out:run"] = LearnEntry{"Haute tant que la DAW joue (START ou CONTINUE jusqu’au STOP). Une source qui n’envoie que l’horloge, sans transport, compte aussi comme en lecture.", "", ""};
    t["SIGNAL-IN"]["out:rst"] = LearnEntry{"Une impulsion sur le premier temps après START. Branchez-la sur le RST du CLOCK : le « un » du patch tombe sur le « un » de la DAW.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Es
inline void lote037() {
    LearnTable& t = learnTableEsMutable();
    t["OSC"]["freq"] = LearnEntry{"Frecuencia base del oscilador.", "1 V/oct: f = freq · 2^(fine/1200) · 2^(pitch) · 2^(drift).", "Conecte SEQUENCE.pitch en 1V/O y oiga la melodía cuantizada tocar el OSC."};
    t["OSC"]["fine"] = LearnEntry{"Afinación fina en cents (±100).", "", "Desafine dos OSC en ±5 cents y sume las salidas — batido de coro."};
    t["OSC"]["pw"] = LearnEntry{"Anchura de pulso — sólo afecta a la salida PLS.", "En 0,5 el pulso es onda cuadrada; en los extremos se vuelve un tren de picos finos.", "Module PWM con un LFO lento y oiga el pulso \"respirar\"."};
    t["OSC"]["fm_amount"] = LearnEntry{"Cantidad de FM lineal through-zero por la entrada FM.", "dp puede volverse negativo — la fase anda hacia atrás, FM de verdad (no la FM de fase, que \"se rompe\" en tasa de audio).", "Suba FM con otro OSC en la entrada FM: en tasa de audio se vuelve timbre metálico."};
    t["OSC"]["drift"] = LearnEntry{"Paseo lento y correlacionado en la afinación (±medio semitono como máximo).", "", "drift=0 es determinista; súbalo poco a poco para un vibrato natural muy lento."};
    t["OSC"]["pd"] = LearnEntry{"Distorsión de fase, solo en la salida SIN: la fase se dobla antes del seno y gana brillo, hasta una forma parecida a una sierra — sin filtro. Una envolvente aquí barre el timbre.", "", ""};
    t["OSC"]["unison"] = LearnEntry{"Unísono, solo en la salida SAW: siete sierras desafinadas alrededor de la nota (como el supersaw). El volumen no sube. 0 = una sola sierra.", "", ""};
    t["OSC"]["sub_div"] = LearnEntry{"La subdivisión del SUB: la nota dividida por 2 a 16 — la serie subarmónica debajo de la nota. 2 = una octava abajo, 4 = dos, 3 = una octava y una quinta abajo.", "", ""};
    t["OSC"]["in:sub_cv"] = LearnEntry{"CV en el divisor del SUB: +1/15 V sube un divisor (1 V = todo el rango). Un TURING o SEQUENCE aquí hace caminar el bajo por la serie subarmónica. El cambio entra en el ciclo del oscilador, sin clic.", "", ""};
    t["OSC"]["sub_2"] = LearnEntry{"Suboscilador una octava (apagado) o dos (encendido) por debajo.", "", ""};
    t["OSC"]["sync_enable"] = LearnEntry{"Activa la respuesta al jack SYNC (hard sync).", "Un flanco de subida en SYNC reinicia la fase del oscilador principal (y del SUB, que lo acompaña).", "Toque un OSC2 lento en SYNC con SYNC_ENABLE activado: la afinación del OSC principal se \"traba\" en la del OSC2."};
    t["OSC"]["prox"] = LearnEntry{"Mezcla una versión apagada de sí mismo — \"profundidad\" sin necesitar otro módulo.", "prox=0 es exactamente la salida cruda; al subir, mezcla encima un paso bajo de 1 polo muy suave.", "Suba PROX despacio en una salida SAW rica en armónicos: el sonido se oscurece sin necesitar un FILTER."};
    t["OSC"]["in:pitch"] = LearnEntry{"CV 1 V/oct — se suma a FREQ.", "", ""};
    t["OSC"]["in:fm"] = LearnEntry{"Entrada de FM through-zero.", "", ""};
    t["OSC"]["in:pwm"] = LearnEntry{"CV que se suma a PW.", "", ""};
    t["OSC"]["in:sync"] = LearnEntry{"Trigger de hard sync (necesita SYNC_ENABLE).", "", ""};
    t["OSC"]["out:sine"] = LearnEntry{"Salida senoidal.", "", ""};
    t["OSC"]["out:tri"] = LearnEntry{"Salida triangular.", "", ""};
    t["OSC"]["out:saw"] = LearnEntry{"Salida diente de sierra (antialias PolyBLEP).", "", ""};
    t["OSC"]["out:pulse"] = LearnEntry{"Salida de pulso (anchura = PW).", "", ""};
    t["OSC"]["out:sub"] = LearnEntry{"Suboscilador (una o dos octavas por debajo).", "", ""};
    t["WAVETABLE"]["freq"] = LearnEntry{"Frecuencia base. 1 V/oct por la entrada 1V/O.", "", ""};
    t["WAVETABLE"]["fine"] = LearnEntry{"Afinación fina en cents (±100).", "", ""};
    t["WAVETABLE"]["pos"] = LearnEntry{"Posición en el eje de FORMA: 0 = sierra, ⅓ = cuadrada, ⅔ = formante (una vocal), 1 = seno. Se suma a la CV de POS y al DRIFT.", "Las 16 tablas se generan por una receta espectral fija en prepare() — sin archivo de datos; de banda limitada en 10 mip-maps para no aliasar en afinación alta.", "Cablee ENVELOPE.env → POS: la forma se abre junto con la nota."};
    t["WAVETABLE"]["warp"] = LearnEntry{"Distorsión de fase (Casio CZ / el WAVE CUT del WAVE-6): comprime la primera mitad del ciclo en una ventana que se encoge — de la identidad (0) a un casi pulso brillante (1).", "No cambia la tabla, sólo cómo la fase la recorre — crea armónicos agudos de regalo.", ""};
    t["WAVETABLE"]["fm_amount"] = LearnEntry{"Profundidad de la FM lineal de la entrada FM.", "", ""};
    t["WAVETABLE"]["drift"] = LearnEntry{"Barrido lento autónomo de POS — la wavetable respira. 0 = determinista.", "", ""};
    t["WAVETABLE"]["in:pitch"] = LearnEntry{"CV 1 V/oct.", "", ""};
    t["WAVETABLE"]["in:pos"] = LearnEntry{"CV sumada a POS (un LFO, una envolvente, DRIFT…).", "", ""};
    t["WAVETABLE"]["in:fm"] = LearnEntry{"Audio para FM lineal (× FM_AMOUNT).", "", ""};
    t["WAVETABLE"]["in:capture"] = LearnEntry{"Audio a capturar como tabla — de un AUDIO-IN, un OSC, cualquier salida de audio del grafo.", "Sin cable aquí, GRAB no hace nada y POS=1 es el seno procedural.", ""};
    t["WAVETABLE"]["in:grab"] = LearnEntry{"Trigger: en el flanco de subida, toma 1024 muestras de CAPTURE (DC quitada + normalizada) — se vuelve el cuadro en la cima de POS (crossfade de ~0,9 a 1,0). Sin detección de altura: afine la fuente de oído.", "Cablee CLOCK → GRAB: la tabla se renueva en cada compás.", ""};
    t["WAVETABLE"]["out:out"] = LearnEntry{"La forma de onda barrida.", "", ""};
    t["ADDITIVE"]["freq"] = LearnEntry{"Frecuencia base. 1 V/oct por la entrada 1V/O.", "", ""};
    t["ADDITIVE"]["fine"] = LearnEntry{"Afinación fina en cents (±100).", "", ""};
    t["ADDITIVE"]["tilt"] = LearnEntry{"Brillo — la inclinación del espectro. 0 = oscuro (los armónicos caen rápido, ~k^-2,6); 1 = casi plano (los 64 parciales fuertes).", "Es lo contrario de un filtro: en vez de cortar el agudo, se elige cuánta energía recibe cada parcial al construirse.", "Cablee ENVELOPE.env → TILT: el timbre abre el brillo junto con la nota."};
    t["ADDITIVE"]["comb"] = LearnEntry{"Peine espectral: cava valles en el espectro. 0 = plano; 1 = 12 dientes, valles profundos — un formante grosero o un efecto de filtro de peine, sin filtrar nada.", "g_k = (1−comb) + comb·(0,5 + 0,5·cos(2π·dientes·k/64)), dientes = 1 + 11·comb.", ""};
    t["ADDITIVE"]["odd"] = LearnEntry{"Balance impar/par de los parciales. 0 = la serie completa; +1 = sólo impares (cuadrada, clarinete, hueco y brillante); −1 = sólo pares (una octava arriba, sonido nasal).", "", ""};
    t["ADDITIVE"]["stretch"] = LearnEntry{"Inarmonicidad — estira o comprime los parciales. 0 = armónico (razón k); +1 = estirado (campana, metal, agudo del piano); −1 = comprimido (parciales juntos, batido denso).", "razón_k = k + stretch·0,004·k·(k−1) — el efecto es cuadrático: casi nada en los primeros parciales, fuerte en los de arriba.", "Module STRCH con un LFO lento: el sonido se metaliza y vuelve."};
    t["ADDITIVE"]["tension"] = LearnEntry{"FIBRA: la tensión sobre el haz de parciales. Cada parcial carga en proporción a cuánto suena; pasado su umbral SE RASGA — cruje y calla — y su carga pasa a las vecinas (avalanchas). El fundamental nunca se rasga. 0 = el ADDITIVE de siempre.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Es
inline void lote038() {
    LearnTable& t = learnTableEsMutable();
    t["ADDITIVE"]["in:tension"] = LearnEntry{"CV sumada a TENS — una envolvente o un LFO lento aquí es presión que se acumula.", "", ""};
    t["ADDITIVE"]["in:reset"] = LearnEntry{"Teje un haz nuevo: todas las fibras enteras, otros umbrales.", "", ""};
    t["ADDITIVE"]["out:tear"] = LearnEntry{"Un pulso por cada fibra que se rasga (una avalancha da un pulso).", "", ""};
    t["ADDITIVE"]["out:intact"] = LearnEntry{"La fracción del haz aún entera (1 = ninguna cicatriz; cerca de 0 = solo el fundamental).", "", ""};
    t["BLEFE"]["truthfulness"] = LearnEntry{"La tasa de verdad: la probabilidad de que cada señal sea verdad (confirmada tras la ventana) y no farol.", "", ""};
    t["BLEFE"]["window"] = LearnEntry{"La ventana de expectativa: cuánto tiempo después de la señal se confirma la verdad (0,05–4 s).", "", ""};
    t["BLEFE"]["memory"] = LearnEntry{"Qué tan rápido se mueve la confianza en cada resolución (media móvil): alto = olvida rápido.", "", ""};
    t["BLEFE"]["threshold"] = LearnEntry{"Dónde tiene que caer la confianza, una vez construida, para que sea traición.", "", ""};
    t["BLEFE"]["seed"] = LearnEntry{"Semilla del juego: la misma semilla, las mismas verdades y mentiras.", "", ""};
    t["BLEFE"]["in:in"] = LearnEntry{"Cada disparo es una señal (un CLOCK, un ARP, una nota).", "", ""};
    t["BLEFE"]["in:reset"] = LearnEntry{"El perdón: la confianza vuelve al neutro y la negativa termina.", "", ""};
    t["BLEFE"]["out:signal"] = LearnEntry{"La señal — siempre el mismo pulso, verdad o farol: nadie distingue por el sonido.", "", ""};
    t["BLEFE"]["out:truth"] = LearnEntry{"La verdad oculta, en el instante de la señal — para quien quiera hacer trampa.", "", ""};
    t["BLEFE"]["out:confirm"] = LearnEntry{"La confirmación: un pulso cuando la ventana se cierra y la señal era verdad.", "", ""};
    t["BLEFE"]["out:trust"] = LearnEntry{"La confianza (0–1): sube con verdades, baja con faroles.", "", ""};
    t["BLEFE"]["out:response"] = LearnEntry{"La respuesta: un pulso en cada resolución con altura = confianza. Tras la traición, calla — la voz se niega.", "", ""};
    t["BLEFE"]["out:betrayal"] = LearnEntry{"Un pulso en el instante de la traición (solo después de que la confianza pasó de 0,65).", "", ""};
    t["APOCRIFO"]["mode"] = LearnEntry{"0 CORROÍDO: el pasado vuelve al revés y carcomido, el presente baja. 1 CORTE: el pasado vuelve limpio, empalmes en el cero (corte de montaje). 2 PARÉNTESIS: el ahora tartamudea mientras el patch sigue.", "", ""};
    t["APOCRIFO"]["min_age"] = LearnEntry{"De cuán lejos, como mínimo, viene la cita (5–55 s; hasta 60 s de memoria).", "", ""};
    t["APOCRIFO"]["length"] = LearnEntry{"Cuánto dura la cita (0,1–3 s). En PARÉNTESIS, el pasaje que tartamudea es ¼ de esto.", "", ""};
    t["APOCRIFO"]["chance"] = LearnEntry{"Citas solas: 0 = solo por disparo; 1 = una cada ~10 s en promedio.", "", ""};
    t["APOCRIFO"]["depth"] = LearnEntry{"Cuánto baja el presente bajo la cita (CORROÍDO, PARÉNTESIS).", "", ""};
    t["APOCRIFO"]["seed"] = LearnEntry{"Semilla: de dónde vienen las citas y cuándo caen (con PROB).", "", ""};
    t["APOCRIFO"]["in:in"] = LearnEntry{"El audio que el APOCRIFO escucha y recuerda (la memoria guarda la entrada, nunca su propia salida).", "", ""};
    t["APOCRIFO"]["in:trigger"] = LearnEntry{"Cita ahora (si ya hay pasado suficiente).", "", ""};
    t["APOCRIFO"]["out:out"] = LearnEntry{"El audio, con las citas.", "", ""};
    t["APOCRIFO"]["out:active"] = LearnEntry{"Alto mientras suena una cita.", "", ""};
    t["APOCRIFO"]["out:age"] = LearnEntry{"De cuán lejos vino la última cita (edad/60 s).", "", ""};
    t["ADDITIVE"]["drift"] = LearnEntry{"Centelleo — cada parcial recibe un microdesafine y una respiración de amplitud de senoides lentas. 0 = determinista.", "Sin RNG: es la suma de senoides inconmensurables, así que el recorrido no se repite pero el render es reproducible.", ""};
    t["ADDITIVE"]["fm_amount"] = LearnEntry{"Profundidad de la FM lineal de la entrada FM.", "", ""};
    t["ADDITIVE"]["in:pitch"] = LearnEntry{"CV 1 V/oct.", "", ""};
    t["ADDITIVE"]["in:tilt"] = LearnEntry{"CV sumada a TILT.", "", ""};
    t["ADDITIVE"]["in:stretch"] = LearnEntry{"CV sumada a STRCH.", "", ""};
    t["ADDITIVE"]["in:fm"] = LearnEntry{"Audio para FM lineal (× FM_AMOUNT).", "", ""};
    t["ADDITIVE"]["out:out"] = LearnEntry{"La suma de los 64 parciales, con seguidor de ganancia + tanh para no reventar.", "", ""};
    t["OPERATOR"]["freq"] = LearnEntry{"Frecuencia del operador A. 1 V/oct por la entrada 1V/O.", "", ""};
    t["OPERATOR"]["fine"] = LearnEntry{"Afinación fina en cents (±100).", "", ""};
    t["OPERATOR"]["algo"] = LearnEntry{"Qué operador modula a cuál — 8 algoritmos, de 0 (A→B→C→D, el más 'FM') a 7 (A,B,C,D en paralelo, aditivo/órgano).", "El orden siempre es A→B→C→D y sólo A tiene realimentación, así que no hay lazo entre operadores — el cálculo es una pasada.", "Empiece en 0 con un INDEX medio y gire ALGO despacio: el espectro se reorganiza en cada paso."};
    t["OPERATOR"]["index"] = LearnEntry{"Profundidad de modulación global. 0 = los 4 operadores son senoides puras; 1 ≈ 6 ciclos de desvío de fase (muy brillante).", "En FM, el índice controla cuántas bandas laterales aparecen y con qué fuerza (las funciones de Bessel de Chowning).", "Cablee ENVELOPE.env → IDX: el ataque brillante que se oscurece en la cola — el 'sonido DX'."};
    t["OPERATOR"]["feedback"] = LearnEntry{"El operador A modula su propia fase (el promedio de las 2 últimas muestras, al estilo DX7).", "Por sí solo ya lleva la senoide de A a un diente de sierra — una fuente de armónicos sin necesitar otro operador.", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Es
inline void lote039() {
    LearnTable& t = learnTableEsMutable();
    t["OPERATOR"]["ratio_b"] = LearnEntry{"Razón de frecuencia del operador B respecto a A, CUANTIZADA: 0,5 / 1 / 1,5 / 2 / 2,5 / 3 / 4 / 5 / 7 / 9.", "Un entero = armónico (timbre musical); una fracción (2,5) = inarmónico (campana, metal). Es el QUANTIZER de la altura, pero para el timbre.", ""};
    t["OPERATOR"]["ratio_c"] = LearnEntry{"Razón del operador C (la misma tabla).", "", ""};
    t["OPERATOR"]["ratio_d"] = LearnEntry{"Razón del operador D (la misma tabla).", "", ""};
    t["OPERATOR"]["drift"] = LearnEntry{"Microdesafine lento e independiente por operador. Determinista (suma de senos, sin RNG). 0 = sin desafine.", "", ""};
    t["OPERATOR"]["in:pitch"] = LearnEntry{"CV 1 V/oct.", "", ""};
    t["OPERATOR"]["in:index"] = LearnEntry{"CV sumada a INDEX.", "", ""};
    t["OPERATOR"]["out:out"] = LearnEntry{"La suma de las portadoras del algoritmo, ÷ el nº de portadoras + softclip.", "", ""};
    t["PULSAR"]["freq"] = LearnEntry{"Tasa de repetición de los pulsarets = la ALTURA (20–2000 Hz, +CV 1 V/oct). Cada disparo lanza un grano; el silencio entre ellos es lo que define la nota.", "Síntesis pulsar (Curtis Roads): un tren de pulsarets — grano corto + silencio, período total p. freq = 1/p.", "SEQUENCE.pitch → PIT: una melodía. Baje hasta ~30 Hz y cada pulsaret se vuelve un evento separado (ritmo)."};
    t["PULSAR"]["formant"] = LearnEntry{"Frecuencia interna del pulsaret = el TIMBRE, INDEPENDIENTE de la altura (0,1–8×, +CV). Baja = hueco/formántico; alta = brillante/nasal. NO desafina.", "Es la segunda frecuencia de la síntesis pulsar: formant = 1/d (d = duración del pulsaret). El peine armónico queda en múltiplos de freq; formant sólo mueve la ENVOLVENTE espectral.", "LFO → FQM: un 'wah' sin filtro. En formante≈1 el pulsaret llena todo el período (duty 100 %)."};
    t["PULSAR"]["shape"] = LearnEntry{"Forma del pulsaret: 0 = 1 ciclo de seno; hasta 1 = 2–3 ciclos + un armónico agudo (pulso más estrecho y rico).", "", ""};
    t["PULSAR"]["window"] = LearnEntry{"Envolvente del grano: 0 ≈ rectangular (transitorios duros, brillante), 0,4 = Hann (limpio), 1 = expodec (ataque rápido + cola — percusivo).", "La ventana del grano granular. La rectangular fuga banda ancha en los bordes; Hann/expodec suavizan.", ""};
    t["PULSAR"]["jitter"] = LearnEntry{"Desvío Rasgo SEMBRADO en el período y la amplitud de cada pulsaret — de tren rígido a nube irregular. Determinista (se reproduce con la semilla).", "", ""};
    t["PULSAR"]["mask"] = LearnEntry{"Probabilidad de SALTARSE un pulsaret (Roads): 0 = tren lleno, 1 = casi todo silencio. Ralea la textura sin cambiar la altura.", "El masking de la síntesis pulsar — crea patrones rítmicos burlescos por sustracción.", ""};
    t["PULSAR"]["spread"] = LearnEntry{"Pulsarets alternados lanzados a L/R (± spread) — anchura estéreo por granulación. 0 = mono.", "", ""};
    t["PULSAR"]["level"] = LearnEntry{"Salida, con un softclip (tanh) antes.", "", ""};
    t["PULSAR"]["in:pitch"] = LearnEntry{"CV 1 V/oct sumada a FREQ.", "", ""};
    t["PULSAR"]["in:formant_mod"] = LearnEntry{"CV (en octavas) sumada a FORMANT — mueve el timbre sin tocar la altura.", "", ""};
    t["PULSAR"]["out:out"] = LearnEntry{"Canal izquierdo (mono si SPREAD=0).", "", ""};
    t["PULSAR"]["out:r"] = LearnEntry{"Canal derecho.", "", ""};
    t["SPECTRA"]["voices"] = LearnEntry{"Cuántas senoides usa el banco de resíntesis (2–24). Pocas = caricatura del espectro; muchas = resíntesis fiel. Cada voz hereda uno de los parciales más fuertes que halló el análisis.", "Resíntesis espectral (Panharmonium / phase vocoder): el módulo ESCUCHA `in`, halla los picos del espectro de corto plazo y reoscila. El `ADDITIVE` construye de cero; aquí el material es el sonido que entra.", "Un VOICE bajo + STRETCH = una sombra inarmónica del sonido. OSC/ADDITIVE → IN, un VOICE alto = casi un clon."};
    t["SPECTRA"]["blur"] = LearnEntry{"Con qué RAPIDEZ persigue cada voz el parcial que heredó: 0 = se traba en el sonido (los transitorios pasan), 1 = arrastra ~0,6 s (difumina, coro fantasma, el sonido se 'derrite').", "Es la constante de tiempo del deslizamiento freq/amp de las voces — sin zíper en ninguna posición.", ""};
    t["SPECTRA"]["shift"] = LearnEntry{"Transpone la RESÍNTESIS (±2 octavas, +CV 1 V/oct en PIT) sin tocar el análisis — pitch-shift de espectro, formante incluido.", "", "LFO → PIT: el espectro entero sube y baja."};
    t["SPECTRA"]["stretch"] = LearnEntry{"Separa/junta los parciales de la resíntesis alrededor del medio → inarmónico (campana, metal) sin cambiar la altura percibida.", "", ""};
    t["SPECTRA"]["tone"] = LearnEntry{"Inclinación espectral de la salida: <0 apaga el agudo de las voces, >0 lo realza. 0 = fiel al análisis.", "", ""};
    t["SPECTRA"]["jitter"] = LearnEntry{"Bamboleo lento y SEMBRADO en la frecuencia de cada voz (±3 %·jitter) — la resíntesis 'respira', nunca idéntica. Determinista. 0 = estático.", "", ""};
    t["SPECTRA"]["freeze"] = LearnEntry{"Congela los objetivos de las voces: el análisis para, el banco sigue oscilando en el último espectro. Un pad infinito a partir de cualquier sonido.", "Es el *spectral freeze* clásico. Quite la entrada después de congelar y la nota se queda.", "FRZ ← un gate del CLOCK: ventanas de espectro fijo alternando con el sonido vivo."};
    t["SPECTRA"]["mix"] = LearnEntry{"Seco (lo que entra en IN) ↔ resintetizado. 0 = bypass. Sin IN, sólo importa el mojado.", "", ""};
    t["SPECTRA"]["in:in"] = LearnEntry{"El sonido a ANALIZAR — cualquier voz, un DRUM, una grabación. Libre → un ruido interno de −30 dB con dos parciales que derivan despacio (sembrados) alimenta el análisis: SPECTRA solo es un drone tonal que evoluciona.", "", ""};
    t["SPECTRA"]["in:pitch"] = LearnEntry{"CV 1 V/oct sumada a SHIFT.", "", ""};
    t["SPECTRA"]["in:freeze"] = LearnEntry{"Gate: mientras está alto, congela (= el interruptor FRZ).", "", ""};
    t["SPECTRA"]["out:out"] = LearnEntry{"Canal izquierdo del banco resintetizado + MIX.", "", ""};
    t["SPECTRA"]["out:r"] = LearnEntry{"Canal derecho — voces impares/pares panoramizadas.", "", ""};
    t["PLL"]["freq"] = LearnEntry{"Frecuencia libre — usada cuando REF no está conectada, y como punto de partida cuando lo está.", "", ""};
    t["PLL"]["fine"] = LearnEntry{"Afinación fina en cents.", "", ""};
    t["PLL"]["shape"] = LearnEntry{"Morfismo continuo: seno → triángulo → sierra → cuadrada.", "", ""};
    t["PLL"]["ratio"] = LearnEntry{"Multiplica la fase de la referencia antes de comparar — el PLL se traba en sub/superarmónicos de REF, no sólo en la misma nota.", "Un RATIO bajo se traba en un submúltiplo muy lento de la referencia — casi un divisor de reloj vía lazo de fase.", "Conecte REF a un OSC.saw grave y barra RATIO: el PLL salta entre trabarse en la octava, en la quinta, en divisores muy profundos."};
    t["PLL"]["lock_gain"] = LearnEntry{"La fuerza con que el PLL persigue la referencia — baja, solo se engancha a notas cercanas; alta, alcanza las lejanas (pero menos estable si la razón no es exacta).", "", ""};
    t["PLL"]["fm_amount"] = LearnEntry{"Cantidad de FM lineal por la entrada FM.", "", ""};
    t["PLL"]["feedback_amount"] = LearnEntry{"Cuánto de la red de realimentación (FTYP) entra en la fase leída.", "La red modula la FASE, no la frecuencia, y sólo en la LECTURA de la forma — nunca escribe de vuelta en el acumulador de fase (por eso no desafina el PLL, sólo crea textura).", ""};
    t["PLL"]["feedback_type"] = LearnEntry{"Tipo de realimentación: directo / rectificado / capacitivo (memoria lenta) / pulso / \"transistor\" (tanh asimétrico) / reflujo.", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Es
inline void lote040() {
    LearnTable& t = learnTableEsMutable();
    t["PLL"]["in:pitch"] = LearnEntry{"CV 1 V/oct — multiplica FREQ.", "", ""};
    t["PLL"]["in:fm"] = LearnEntry{"Entrada de FM lineal.", "", ""};
    t["PLL"]["in:ref"] = LearnEntry{"Referencia externa (una sierra bipolar, p. ej. OSC.saw) — si está presente, el PLL persigue su fase en vez de correr libre.", "", ""};
    t["PLL"]["out:out"] = LearnEntry{"La forma de onda (SHAPE), en la frecuencia corregida por la persecución de fase.", "", ""};
    t["PLL"]["out:ring"] = LearnEntry{"out × ref — el mismo heterodino clásico entre dos osciladores.", "", ""};
    t["PLL"]["out:lock"] = LearnEntry{"0..1 — cuán cerca de cero está el detector de fase (1 = trabado).", "", "Conecte LOCK a un VCA: el volumen sube solo cuando el PLL se traba en la referencia, y cae cuando está \"cazando\"."};
    t["CHORD"]["freq"] = LearnEntry{"Frecuencia base — la fundamental del acorde.", "", ""};
    t["CHORD"]["chord"] = LearnEntry{"Elige la forma del acorde entre 10 tablas (unísono, octavas, quinta, mayor, menor, sus4, maj7, min7, dim, add9).", "", ""};
    t["CHORD"]["voices"] = LearnEntry{"Cuántas voces suenan (2-4) — menos voces es un acorde más simple aun con CHORD alto.", "", ""};
    t["CHORD"]["inversion"] = LearnEntry{"Sube las voces más graves una octava — inversión del acorde.", "", ""};
    t["CHORD"]["detune"] = LearnEntry{"Desafina ligeramente las voces entre sí — coro.", "", ""};
    t["CHORD"]["wave"] = LearnEntry{"Morfa la forma de cada voz: sierra → pulso → triángulo.", "", ""};
    t["CHORD"]["drift"] = LearnEntry{"Paseo lento e independiente por voz.", "", ""};
    t["CHORD"]["voicing"] = LearnEntry{"Activa la conducción de voces: al cambiar de acorde, cada voz desliza al tono más CERCANO del que ya tocaba, en vez de saltar directo.", "Sin VLEAD todo cambio es paralelo (todas las voces saltan juntas); con VLEAD el movimiento queda mínimo — asignación codiciosa por distancia, con glide.", "Compare CHORD variando con VLEAD activado/desactivado: desactivado suena \"en bloque\", activado suena como un coro conduciendo voces."};
    t["CHORD"]["in:pitch"] = LearnEntry{"CV 1 V/oct — se suma a la base FREQ.", "", ""};
    t["CHORD"]["in:chord_cv"] = LearnEntry{"CV que se suma al mando CHORD — modúlela con HARMONY.root para progresiones que cambian solas.", "", ""};
    t["CHORD"]["in:fm"] = LearnEntry{"FM lineal simple sobre todas las voces.", "", ""};
    t["CHORD"]["out:out"] = LearnEntry{"Suma normalizada (1/√voces) de las voces activas.", "", ""};
    t["NOISE"]["rate"] = LearnEntry{"Ritmo del reloj interno del S&H/smooth (ignorado si TRIG está conectada).", "", ""};
    t["NOISE"]["slew"] = LearnEntry{"Tiempo de deslizamiento de la salida SMTH — 0 es instantáneo (escalón, se vuelve casi un S&H), 1 es ~2 s de deslice.", "", ""};
    t["NOISE"]["spread"] = LearnEntry{"Tira el sorteo de uniforme hacia campana (el promedio de 4 uniformes) — afecta a SH y SMTH.", "spread=0 es uniforme (cae igual en cualquier valor); spread=1 concentra cerca de 0.", ""};
    t["NOISE"]["poisson"] = LearnEntry{"Cambia el reloj interno periódico por un proceso de Poisson LIBRE — SH/SMTH se actualizan en tiempos aleatorios, no atados a un reloj. RATE pasa a ser la tasa media.", "El intervalo es una mezcla entre el período regular y un sorteo exponencial (t = −ln(U)/λ); poisson=1 es Poisson puro. Ignorado si TRIG está conectada.", "Es el \"contador Geiger\" — la pareja de la salida GEIG del BOXCAR (#51). Sembrado: dos renders idénticos."};
    t["NOISE"]["in:trigger"] = LearnEntry{"Trigger externo para el S&H/SMTH — si está presente, sustituye al reloj interno (RATE).", "", ""};
    t["NOISE"]["in:in"] = LearnEntry{"Fuente para que el S&H muestree — sin cable, el S&H usa el sorteo interno en vez de la entrada.", "", ""};
    t["NOISE"]["out:white"] = LearnEntry{"Ruido blanco — energía igual en toda frecuencia.", "", ""};
    t["NOISE"]["out:pink"] = LearnEntry{"Ruido rosa — cae ~3 dB/octava (filtro Kellet de 7 polos). Más natural para viento/mar que el blanco.", "", ""};
    t["NOISE"]["out:brown"] = LearnEntry{"Ruido marrón — cae ~6 dB/octava (paseo aleatorio filtrado). Grave, sordo.", "", ""};
    t["NOISE"]["out:sh"] = LearnEntry{"Sample & hold — sostiene un valor nuevo en cada pulso (RATE o TRIG), a escalones.", "", ""};
    t["NOISE"]["out:smooth"] = LearnEntry{"Una tensión que desliza hasta un objetivo nuevo en cada pulso, en vez de saltar — el \"smooth random\" del Buchla 266.", "", "Compare SH y SMTH con el mismo RATE: SH salta, SMTH desliza."};
    t["NOISE"]["out:blue"] = LearnEntry{"Ruido azul — sube ~3 dB/octava (blanco diferenciado). Más agudo/áspero que el blanco.", "", ""};
    t["NOISE"]["out:violet"] = LearnEntry{"Ruido violeta — sube ~6 dB/octava (diferenciado 2×). Aún más agudo que el azul — casi sólo siseo.", "", ""};
    t["NOISE"]["out:bit"] = LearnEntry{"1 bit bipolar (+1/−1) directo del generador, cambiando en cada muestra — textura digital dura, distinta del escalón del S&H (que sólo cambia en el pulso).", "", ""};
    t["MATTER"]["freq"] = LearnEntry{"Frecuencia fundamental del banco de modos.", "", ""};
    t["MATTER"]["structure"] = LearnEntry{"Cuerda (0, modos armónicos) → campana/metal (1, modos estirados/inarmónicos).", "", ""};
    t["MATTER"]["brightness"] = LearnEntry{"Cuántos modos agudos suenan — el rolloff de amplitud por modo.", "", ""};
    t["MATTER"]["damping"] = LearnEntry{"Cuánto tiempo siguen sonando los modos después de excitados.", "", ""};
    t["MATTER"]["position"] = LearnEntry{"Dónde se excita el objeto — decide CUÁLES modos reciben energía (tocar en el nodo de un armónico no lo excita).", "", "Barra POS despacio con un golpe constante: algunos modos desaparecen, otros aparecen — es la física real de tocar en un punto distinto."};
    t["MATTER"]["exciter"] = LearnEntry{"Cuánto ruido entra en la ráfaga del golpe interno.", "", ""};
    t["MATTER"]["mix"] = LearnEntry{"Seco (excitación cruda) ↔ mojado (resonancia de los modos).", "", ""};
    t["MATTER"]["in:in"] = LearnEntry{"Entrada de audio para excitar los modos (un clic, ruido, una voz).", "", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Es
inline void lote041() {
    LearnTable& t = learnTableEsMutable();
    t["MATTER"]["in:strike"] = LearnEntry{"Trigger — dispara un golpe interno (una ráfaga corta de ruido).", "", ""};
    t["MATTER"]["in:freq_mod"] = LearnEntry{"CV 1 V/oct que multiplica FREQ.", "", ""};
    t["MATTER"]["in:struct_mod"] = LearnEntry{"CV que se suma a STRC.", "", ""};
    t["MATTER"]["out:out"] = LearnEntry{"Mezcla entre la excitación cruda y la resonancia de los 24 modos.", "", ""};
    t["STRING"]["freq"] = LearnEntry{"Frecuencia de la cuerda — la longitud del lazo de retardo.", "", ""};
    t["STRING"]["decay"] = LearnEntry{"Sustain — cuánto tiempo sigue sonando la cuerda.", "", ""};
    t["STRING"]["damping"] = LearnEntry{"Brillo — alto deja la cuerda más oscura, apagando los armónicos más rápido.", "", ""};
    t["STRING"]["position"] = LearnEntry{"Dónde se pulsa la cuerda — un filtro de peine en la excitación, cuyo nodo en POS no se excita.", "", "Barra POS: en ciertos puntos algunos armónicos desaparecen — es la física real de pulsar una cuerda en lugares distintos."};
    t["STRING"]["exciter"] = LearnEntry{"Cuánto ruido entra en el golpe (PLK).", "", ""};
    t["STRING"]["drive"] = LearnEntry{"Un amplificador después de la cuerda: levanta el cuerpo, aplana el golpe y alarga la nota. El volumen sube con él.", "", ""};
    t["STRING"]["mix"] = LearnEntry{"Seco ↔ resonancia de la cuerda.", "", ""};
    t["STRING"]["in:in"] = LearnEntry{"Entrada continua — excita la cuerda como un arco, en vez de un golpe único.", "El tanh en el lazo garantiza la estabilidad — el arco lleva a un ciclo límite, no a la divergencia (el mismo principio del FILTER autooscilante).", ""};
    t["STRING"]["in:pluck"] = LearnEntry{"Trigger — pulsa la cuerda (una ráfaga de ruido filtrada por la posición).", "", ""};
    t["STRING"]["in:freq_mod"] = LearnEntry{"CV 1 V/oct que multiplica FREQ.", "", ""};
    t["STRING"]["in:damp_mod"] = LearnEntry{"CV que se suma a DAMP.", "", ""};
    t["STRING"]["out:out"] = LearnEntry{"Seco + resonancia de la cuerda, mezclados por MIX.", "", ""};
    t["DRUM"]["tone"] = LearnEntry{"Altura del cuerpo (20–1000 Hz). Grave = bombo, medio = tom/caja, agudo = clave. 1 V/oct por la entrada PIT.", "El cuerpo es una senoide con envolvente de altura — en el golpe la frecuencia salta y cae de vuelta a TONE (el 'pow' de la 808).", ""};
    t["DRUM"]["bend"] = LearnEntry{"Profundidad de la envolvente de altura. 0 = tonal (la frecuencia se queda en TONE); 1 = barrido de bombo (salta 6× y baja).", "Es el pitch-sweep clásico de la voz de bombo — lo que da peso al transitorio.", ""};
    t["DRUM"]["decay"] = LearnEntry{"Tiempo de caída general (~20 ms a ~2 s). Corto = click/láser; largo = un sub que sostiene.", "", ""};
    t["DRUM"]["snap"] = LearnEntry{"Dosis de la ráfaga de ruido de ataque — el 'crack' de la caja, el siseo del charles, el click del bombo.", "Ruido blanco por un paso alto cuyo corte sube con MAP (808 sordo → acústico brillante), con envolvente propia muy corta.", ""};
    t["DRUM"]["map"] = LearnEntry{"Carácter 808 → 909 → acústico. Al subir: el cuerpo gana un click (tanh), el ruido se vuelve más agudo, entra un poco de drive.", "", ""};
    t["DRUM"]["drive"] = LearnEntry{"Saturación de salida (tanh + makeup) — el crunch de la 909.", "", ""};
    t["DRUM"]["roll"] = LearnEntry{"Autodisparo interno. 0 = sólo el gate externo; por encima, la voz se redispara a ~2–40 Hz — redoble, buzz, y el modo que toca solo.", "", ""};
    t["DRUM"]["drift"] = LearnEntry{"Humanización: cada golpe varía ligeramente en altura/caída/nivel. De un xorshift sembrado y avanzado EN el disparo — los mismos gates → el mismo audio. 0 = golpes idénticos.", "", ""};
    t["DRUM"]["in:gate"] = LearnEntry{"Trigger — un pulso, un golpe.", "", ""};
    t["DRUM"]["in:accent"] = LearnEntry{"CV de acento: escala el nivel (y el brillo) del golpe. Cablee TRIGSEQ.accent aquí.", "", ""};
    t["DRUM"]["in:tone"] = LearnEntry{"CV 1 V/oct sumada sobre el mando TONE (toms afinados desde un SEQUENCE).", "", ""};
    t["DRUM"]["out:out"] = LearnEntry{"La voz — cuerpo + crack, saturada por DRIVE.", "", ""};
    t["SIGNAL-IN"]["gain"] = LearnEntry{"Ganancia aplicada a la entrada de audio en vivo.", "", ""};
    t["SIGNAL-IN"]["bend"] = LearnEntry{"Alcance del pitch-bend del MIDI, en semitonos (0–24). Afecta a la salida 1V/O.", "", ""};
    t["SIGNAL-IN"]["cc_num"] = LearnEntry{"Qué Control Change del MIDI sigue la salida CC (1 = rueda de modulación).", "", ""};
    t["SIGNAL-IN"]["listen"] = LearnEntry{"Activa la entrada de fuera: el audio del sistema (micrófono, instrumento) y el MIDI. Empieza apagada — la aplicación solo abre el micrófono y el MIDI con ella encendida y alguna salida conectada.", "", ""};
    t["SIGNAL-IN"]["out:out"] = LearnEntry{"Audio de la entrada del sistema, canal izquierdo — sin nada capturando, silencio (nunca se bloquea, nunca lee basura).", "El lado receptor de un anillo SPSC alimentado por un hilo de captura externo (`AlsaSource`); el núcleo `rasgo_modular_core` no sabe qué es ALSA.", "Ejecute otro instrumento y conecte L a un FILTER — el Rasgo pasa a procesar audio de fuera."};
    t["SIGNAL-IN"]["out:r"] = LearnEntry{"Audio de la entrada, canal derecho.", "", ""};
    t["SIGNAL-IN"]["out:pitch"] = LearnEntry{"Altura de la nota MIDI tocada, como CV 1 V/oct (nota 60 = 0 V), con el pitch-bend sumado (× BEND).", "Voz MONOFÓNICA con pila de notas (last-note priority): suelte la nota de arriba y la de abajo vuelve a sonar. Es la contraparte de entrada del NOTE-OUT.", ""};
    t["SIGNAL-IN"]["out:gate"] = LearnEntry{"Alto mientras alguna tecla está pulsada (rampa de 1 ms anticlic).", "", ""};
    t["SIGNAL-IN"]["out:vel"] = LearnEntry{"Velocity de la última nota (0–1), sostenida.", "", ""};
    t["SIGNAL-IN"]["out:cc"] = LearnEntry{"El valor del CC nº CC# (0–1), sostenido.", "", ""};
    t["SIGNAL-IN"]["clk_div"] = LearnEntry{"La división del reloj MIDI en la salida CLK: negra, corchea (por defecto, que casa con el MULT 2 del CLOCK), semicorchea o los 24 pulsos por negra.", "", ""};
    t["SIGNAL-IN"]["out:clk"] = LearnEntry{"Pulsos al tempo del reloj MIDI que llega (de una DAW, de otro programa o de una máquina), en la división DIV. Conéctela al EXT del CLOCK: el patch sigue el tempo de fuera.", "Los pulsos salen limpios, sin el temblor de los bloques de audio: un filtro de tiempo (un DLL, como el de JACK) coloca cada uno, con un retardo pequeño y constante.", ""};
}

// // ---- familia SOURCE (165 verbetes) ----, Es
inline void lote042() {
    LearnTable& t = learnTableEsMutable();
    t["SIGNAL-IN"]["out:run"] = LearnEntry{"Alto mientras la DAW toca (START o CONTINUE hasta STOP). Una fuente que solo manda reloj, sin transporte, también cuenta como tocando.", "", ""};
    t["SIGNAL-IN"]["out:rst"] = LearnEntry{"Un pulso en el primer tiempo después del START. Conéctela al RST del CLOCK: el «uno» del patch cae en el «uno» de la DAW.", "", ""};
}

// // ---- familia SPACE (89 verbetes) ----, En
inline void lote043() {
    LearnTable& t = learnTableEnMutable();
    t["SPACE"]["time"] = LearnEntry{"Base delay time.", "", ""};
    t["SPACE"]["taps"] = LearnEntry{"How many taps sum into the wet output — more taps is denser.", "", ""};
    t["SPACE"]["spread"] = LearnEntry{"Spreads the tap times apart — 0 all together (a simple echo), 1 well distributed (a rhythmic texture).", "", ""};
    t["SPACE"]["feedback"] = LearnEntry{"How much of the output comes back into the delay input — more repetitions, a longer tail.", "", ""};
    t["SPACE"]["diffusion"] = LearnEntry{"Mixes the raw wet output with the same output passed through a chain of all-passes — from a discrete echo to a spread-out reverb tail.", "", ""};
    t["SPACE"]["tone"] = LearnEntry{"Brightness of the feedback — low darkens the tail at each repetition (more natural), high keeps the brightness.", "", ""};
    t["SPACE"]["mod"] = LearnEntry{"Depth of a slow LFO on the read time — chorus/ensemble on the echoes.", "", ""};
    t["SPACE"]["mix"] = LearnEntry{"Dry ↔ wet.", "", ""};
    t["SPACE"]["in:in"] = LearnEntry{"Audio input.", "", ""};
    t["SPACE"]["in:time_mod"] = LearnEntry{"CV that adds to TIME.", "", ""};
    t["SPACE"]["in:feedback_mod"] = LearnEntry{"CV that adds to FBK.", "", ""};
    t["SPACE"]["out:out"] = LearnEntry{"Dry + wet, mixed by MIX.", "", ""};
    t["SPACE"]["out:wet"] = LearnEntry{"Only the wet part (taps + diffusion), without the dry — useful for routing the space separately from the direct signal.", "", ""};
    t["HALL"]["size"] = LearnEntry{"Size of the space — it scales the 8 line lengths from ~8 ms (a room) to ~88 ms (a hall).", "It is a feedback delay network (FDN): 8 lines + a Householder matrix (lossless) recombines them at every round. SPACE is comb+allpass; this is the network.", "Patch a slow LFO into SIZE: the room 'breathes' and detunes the tail (a tape effect)."};
    t["HALL"]["decay"] = LearnEntry{"Tail time (RT60): 0.2 s to 15 s. Close to maximum the tail hardly decays at all.", "The gain of each line comes from RT60: g = 10^(−3·time/RT60). Householder is orthogonal, so g < 1 always decays, it never blows up.", ""};
    t["HALL"]["damp"] = LearnEntry{"A low-pass inside each line's loop — the treble decays before the bass, as in a real room. 0 = bright, 1 = dark.", "", ""};
    t["HALL"]["mod"] = LearnEntry{"Depth of the modulation of each line's read point (slow LFOs, distinct phases) — chorus on the tail, it breaks the metallic 'whistle'. Deterministic, no RNG.", "", ""};
    t["HALL"]["pre"] = LearnEntry{"Pre-delay: 0 to ~120 ms before the network. It separates the direct sound from the reverberation — what defines the perceived size.", "", ""};
    t["HALL"]["mix"] = LearnEntry{"Dry ↔ wet. 0 = straight through.", "", ""};
    t["HALL"]["in:in"] = LearnEntry{"Audio to reverberate (summed to mono).", "", ""};
    t["HALL"]["in:size"] = LearnEntry{"CV added to SIZE.", "", ""};
    t["HALL"]["in:decay"] = LearnEntry{"CV added to DECAY.", "", ""};
    t["HALL"]["in:freeze"] = LearnEntry{"Gate: while high, the tail becomes infinite (g = 1, the network preserves energy) and new input stops coming in — like the LOOPER's HOLD, but for the space.", "", ""};
    t["HALL"]["out:l"] = LearnEntry{"Left channel (a combination of the even lines).", "", ""};
    t["HALL"]["out:r"] = LearnEntry{"Right channel (odd lines) — decorrelated from L so the image comes out wide.", "", ""};
    t["LOOPER"]["time"] = LearnEntry{"Length of the delay — from a short echo to a 2 s loop.", "It is the distance between the write head and the read head in the circular buffer; changes are smoothed so it does not click.", "With FBK high, turn TIME slowly: the loop 'stretches' and 'shrinks' like tape pulled by hand."};
    t["LOOPER"]["feedback"] = LearnEntry{"How much of the output comes back into the loop — above 1 it self-oscillates.", "The fed-back signal passes through the AGE filter and through a tanh that holds the level before summing back in.", "Set it to ~1.05 with no input: the loop sustains itself and AGE becomes the timbre of the tail."};
    t["LOOPER"]["age"] = LearnEntry{"Tape/BBD character: loss of treble in the loop, wow & flutter, saturation and hiss.", "A low-pass inside the feedback darkens it at each round; two slow LFOs (~0.9 and ~6.5 Hz) modulate the read; seeded noise sums into the loop.", "Hold with HOLD and raise AGE: each repetition becomes a little darker and more tremulous, like a copy of a copy."};
    t["LOOPER"]["mix"] = LearnEntry{"Dry ↔ wet on the OUT output.", "", ""};
    t["LOOPER"]["heads"] = LearnEntry{"1 head = a simple echo. 2–4 = a MULTI-HEAD tape echo (Space Echo): the extra heads read fractions of TIME (0.75 / 0.5 / 0.25×) and sum — a dense, rhythmic echo.", "Like the playback heads of the Roland RE-201 before the erase head; the feedback regenerates them all.", "FBK close to 1 + a long TIME + several heads = dense Frippertronics."};
    t["LOOPER"]["hold"] = LearnEntry{"Freezes the loop: it stops writing and repeats the current window forever.", "On the rising edge it anchors the window at the current write position; the read then circulates only in that stretch, with no new feedback.", "Play a phrase, switch HOLD on at the end of it and improvise over the top — the stretch becomes a bed."};
    t["LOOPER"]["reverse"] = LearnEntry{"Reads the loop backwards, with no click.", "Two Hann-windowed reads, half a round out of phase, cross over (a crossfade), so the turn at the end of the buffer does not pop.", "Combine REV + HOLD: a fixed stretch playing backwards in a loop."};
    t["LOOPER"]["in:in"] = LearnEntry{"Audio input.", "", ""};
    t["LOOPER"]["in:time"] = LearnEntry{"CV that adds to TIME (in seconds).", "", ""};
    t["LOOPER"]["in:freeze"] = LearnEntry{"Gate: while high, it is the same as HOLD on.", "", ""};
    t["LOOPER"]["in:rev"] = LearnEntry{"Gate: while high, it is the same as REV on.", "", ""};
    t["LOOPER"]["out:out"] = LearnEntry{"Dry + wet, mixed by MIX.", "", ""};
    t["LOOPER"]["out:wet"] = LearnEntry{"Only the loop, without the dry.", "", ""};
    t["SWIRL"]["type"] = LearnEntry{"0 CHORUS (2 voices, it fattens) · 1 FLANGER (1 short delay + feedback, jet/comb) · 2 ENSEMBLE (3 voices, Juno/Solina) · 3 PHASER (a cascade of all-passes, a moving notch).", "The first three are modulated SHORT delays; the phaser swaps the delay line for 6 first-order all-passes — a hollower, less metallic timbre.", "Compare FLANGER and PHASER at the same RATE/DEPTH: the comb sweeps metallic, the notch sweeps hollow."};
    t["SWIRL"]["rate"] = LearnEntry{"Speed of the (triangular) LFO that sweeps the modulation. 0.02 Hz = almost still; 8 Hz = vibrato.", "", ""};
}

// // ---- familia SPACE (89 verbetes) ----, En
inline void lote044() {
    LearnTable& t = learnTableEnMutable();
    t["SWIRL"]["depth"] = LearnEntry{"Depth of the sweep — how far the delay (or the all-passes' cutoff) moves. 0 = static colouration.", "", ""};
    t["SWIRL"]["feedback"] = LearnEntry{"Feedback (−1..1). In FLANGER/PHASER it creates the resonance (positive = a sharp comb/notch, negative = inverted). In CHORUS/ENSEMBLE a touch gives vibrato.", "A tanh in the loop holds the level; close to ±1 it self-oscillates (the autonomous mode, starting from the AGE noise floor).", ""};
    t["SWIRL"]["tone"] = LearnEntry{"A 1-pole filter ON the wet: <0 low-pass (the 'velvety' BBD sound), >0 high-pass (it thins out, removes the bass), 0 neutral.", "", ""};
    t["SWIRL"]["spread"] = LearnEntry{"Stereo width: the R channel's LFO is offset by spread·¼ of a cycle from the L; on the multiple voices it also spreads the detune. 0 = mono.", "", ""};
    t["SWIRL"]["age"] = LearnEntry{"BBD (bucket-brigade) character: companding (it compresses before the line, expands after), a thread of seeded noise and a touch of aliasing. 0 = clean.", "Deterministic — two renders with the same AGE are byte-identical.", ""};
    t["SWIRL"]["mix"] = LearnEntry{"Dry ↔ wet. 0 = straight through (an exact bypass).", "", ""};
    t["SWIRL"]["in:in"] = LearnEntry{"Audio to process.", "", ""};
    t["SWIRL"]["in:rate_mod"] = LearnEntry{"CV added to RATE (a sweep off the beat).", "", ""};
    t["SWIRL"]["in:mix_mod"] = LearnEntry{"CV added to MIX (the effect comes in on the attack/tail, via an ENVELOPE).", "", ""};
    t["SWIRL"]["out:l"] = LearnEntry{"Left channel (dry + wet by MIX).", "", ""};
    t["SWIRL"]["out:r"] = LearnEntry{"Right channel — the LFO offset by SPREAD makes the image open up.", "", ""};
    t["MEMORY"]["grain"] = LearnEntry{"Duration of each grain.", "", ""};
    t["MEMORY"]["density"] = LearnEntry{"How many new grains are born per second.", "", ""};
    t["MEMORY"]["position"] = LearnEntry{"Where in the buffer (0=most recent, up to 3 s ago; 1=oldest) the grains start reading.", "", ""};
    t["MEMORY"]["spray"] = LearnEntry{"Spreads each grain's starting position — from an exact read to a cloud blurred in time.", "", ""};
    t["MEMORY"]["pitch"] = LearnEntry{"Transposition of the grains' read, in semitones (±24).", "", ""};
    t["MEMORY"]["feedback"] = LearnEntry{"Feeds the output back into the buffer before recording — the material accumulates/degenerates.", "", ""};
    t["MEMORY"]["blend"] = LearnEntry{"Dry (raw input) ↔ wet (the cloud of grains).", "", ""};
    t["MEMORY"]["freeze"] = LearnEntry{"Stops the recording — the buffer becomes a fixed texture, only the grains keep re-reading.", "", "Switch FREEZE on in the middle of a phrase: the captured material becomes a static granular loop, with no gate to hold at all."};
    t["MEMORY"]["in:in"] = LearnEntry{"Audio input, recorded continuously into the buffer (except with FREEZE).", "", ""};
    t["MEMORY"]["in:position_mod"] = LearnEntry{"CV that adds to POS.", "", ""};
    t["MEMORY"]["in:pitch_mod"] = LearnEntry{"1 V/oct CV that adds to PITCH (in octaves).", "", ""};
    t["MEMORY"]["in:freeze_gate"] = LearnEntry{"Gate — a high level freezes the buffer, the same as the HOLD toggle.", "", ""};
    t["MEMORY"]["out:out"] = LearnEntry{"Mix between the raw input and the cloud of grains.", "", ""};
    t["SAMPLER"]["start"] = LearnEntry{"Starting point of playback, inside the selected slice (0 = beginning, 1 = end).", "", ""};
    t["SAMPLER"]["speed"] = LearnEntry{"Bipolar varispeed: sign·2^(|speed|·2) → ±0.25× to ±4×. Negative = play backwards.", "Without REPIT, speed and pitch move together (like a tape machine). 2× faster = one octave up.", "Patch SEQUENCE → PIT and play the same slice at several pitches."};
    t["SAMPLER"]["slices"] = LearnEntry{"Divides the recorded buffer into N equal slices (1–16). The POS CV chooses which one to fire.", "It is the MPC 'chop' — record a bar, cut it into 8, fire the slices out of order from a TRIGSEQ.", ""};
    t["SAMPLER"]["repitch"] = LearnEntry{"0 = the transposition (PIT) changes the speed (varispeed). 1 = the speed is left free and the pitch comes from a pitch-shifter (the slice's duration is preserved).", "The pitch-shifter is the one from G09.pitchshift.pd in Pure Data, ported from Navalha 2 (credit: Glerm Soares / Lúcio Araújo).", ""};
    t["SAMPLER"]["wear"] = LearnEntry{"Wear per trigger: jitter at the starting point, sample-rate reduction and bit-crush that grow with the knob. Each trigger sounds a little different.", "Deterministic — an xorshift seeded ON the trigger, so the same sequence of triggers gives the same audio.", ""};
    t["SAMPLER"]["loop"] = LearnEntry{"One-shot (off) ↔ loop of the slice (on). The loop point has no crossfade yet — it may click on a very short slice.", "", ""};
    t["SAMPLER"]["in:trig"] = LearnEntry{"Fires the current slice.", "", ""};
    t["SAMPLER"]["in:in"] = LearnEntry{"Audio to record (while REC is high).", "", ""};
    t["SAMPLER"]["in:rec"] = LearnEntry{"Gate: while high, it records IN into the buffer (up to ~8 s). On the falling edge, it freezes the recorded length.", "With nothing recorded and no file loaded from the panel, the SAMPLER stays silent.", ""};
    t["SAMPLER"]["in:pos"] = LearnEntry{"CV (0–1) that chooses the slice.", "", ""};
    t["SAMPLER"]["in:pitch"] = LearnEntry{"1 V/oct CV — transposition (via speed or the pitch-shifter, according to REPIT).", "", ""};
    t["SAMPLER"]["out:out"] = LearnEntry{"The slice as played, with adaptive de-click at the edges.", "", ""};
    t["TURNTABLE"]["speed"] = LearnEntry{"Target speed of the platter: sign·2^|speed| → ±0.5× to ±2× (33⅓ ↔ 45 ↔ slow). Negative = the record spinning backwards.", "It is only the TARGET — the platter has mass and takes time to get there (see TORQ).", "Negative + BRK: the record decelerates from −2× to a standstill, 'rising' in pitch on the way."};
    t["TURNTABLE"]["torque"] = LearnEntry{"Strength of the motor: how fast the platter REACHES the speed. Low = a long start-up 'wow' (~1 s); high = almost instant.", "The time constant of a 1st-order system: motorCoef = 0.00002 + torque²·0.0022.", "TORQ at minimum: the motor barely pulls — the platter only moves if the hand (SCR) pushes it. A 'vinyl without a motor' mode."};
    t["TURNTABLE"]["friction"] = LearnEntry{"Friction: how fast the platter stops on BRK (a short or long coast) and how much it 'comes back' on its own after a scratch.", "", ""};
    t["TURNTABLE"]["grab"] = LearnEntry{"Firmness of the hand: how much the SCR CV throws the platter. A small SCR = pitch-bend (a little push for beatmatching); a large, oscillating SCR = a real scratch.", "grip = clamp01(|scratch|·5)·grab; the hand pulls the speed towards scratch·4 with a coupling of ·0.3.", "The hand acts even with the motor stopped — LFO → SCR makes the record scratch in time with no trigger at all."};
}

// // ---- familia SPACE (89 verbetes) ----, En
inline void lote045() {
    LearnTable& t = learnTableEnMutable();
    t["TURNTABLE"]["start"] = LearnEntry{"Where the needle drops (the position on the record) on the rising edge of TRIG.", "", ""};
    t["TURNTABLE"]["wear"] = LearnEntry{"Vinyl wear: growing crackle/clicks + a slight instability of rotation + a minimal drop in level.", "Deterministic — a seeded xorshift; wear=0 zeroes the term. Two renders with the same parameters are byte-identical.", ""};
    t["TURNTABLE"]["loop"] = LearnEntry{"One-shot (the record 'ends' and locks on the last sample) ↔ a locked groove (the read goes round the buffer).", "", ""};
    t["TURNTABLE"]["in:trig"] = LearnEntry{"Drops the needle: readPos = START·length, a ramp of ~5 ms (no click) and it TURNS the motor on. After the 1st trig the motor stays on.", "", ""};
    t["TURNTABLE"]["in:in"] = LearnEntry{"Audio to record (while REC is high).", "", ""};
    t["TURNTABLE"]["in:rec"] = LearnEntry{"Gate: while high, it records IN into the buffer (up to ~8 s). On the falling edge, it freezes the length — you cannot play and record at the same time.", "With nothing recorded and no file loaded from the panel, the TURNTABLE stays silent.", ""};
    t["TURNTABLE"]["in:scratch"] = LearnEntry{"The hand, as bipolar CV. An LFO and a DJ's hand are interchangeable here.", "handTgt = scratch·4 (±4× the speed); the firmness comes from GRAB.", "SEQUENCE → SCR: a rhythmic scratch phrase. ENVELOPE → BRK: a tape-stop on the turnaround."};
    t["TURNTABLE"]["in:brake"] = LearnEntry{"Gate: while high, the motor lets go and the platter stops (a coast governed by FRIC). Release the gate and the motor pulls it back.", "", ""};
    t["TURNTABLE"]["out:out"] = LearnEntry{"The recorded material as read by the platter, with AC coupling (no DC step when the platter stops).", "", ""};
}

// // ---- familia SPACE (89 verbetes) ----, Fr
inline void lote046() {
    LearnTable& t = learnTableFrMutable();
    t["SPACE"]["time"] = LearnEntry{"Temps de base du retard.", "", ""};
    t["SPACE"]["taps"] = LearnEntry{"Combien de prises s’additionnent à la sortie mouillée — plus de prises, plus dense.", "", ""};
    t["SPACE"]["spread"] = LearnEntry{"Écarte les temps des prises entre eux — 0 toutes ensemble (écho simple), 1 bien réparties (texture rythmique).", "", ""};
    t["SPACE"]["feedback"] = LearnEntry{"Quelle part de la sortie revient à l’entrée du retard — plus de répétitions, une queue plus longue.", "", ""};
    t["SPACE"]["diffusion"] = LearnEntry{"Mélange la sortie mouillée brute avec la même sortie passée par une chaîne de all-pass — de l’écho discret à la queue de réverbération étalée.", "", ""};
    t["SPACE"]["tone"] = LearnEntry{"Brillance de la rétroaction — basse, elle assombrit la queue à chaque répétition (plus naturel) ; haute, elle garde la brillance.", "", ""};
    t["SPACE"]["mod"] = LearnEntry{"Profondeur d’un LFO lent sur le temps de lecture — chorus/ensemble sur les échos.", "", ""};
    t["SPACE"]["mix"] = LearnEntry{"Sec ↔ mouillé.", "", ""};
    t["SPACE"]["in:in"] = LearnEntry{"Entrée audio.", "", ""};
    t["SPACE"]["in:time_mod"] = LearnEntry{"CV qui s’ajoute à TIME.", "", ""};
    t["SPACE"]["in:feedback_mod"] = LearnEntry{"CV qui s’ajoute à FBK.", "", ""};
    t["SPACE"]["out:out"] = LearnEntry{"Sec + mouillé, mélangés par MIX.", "", ""};
    t["SPACE"]["out:wet"] = LearnEntry{"Seulement la partie mouillée (prises + diffusion), sans le sec — utile pour router l’espace séparément du signal direct.", "", ""};
    t["HALL"]["size"] = LearnEntry{"Taille de l’espace — elle met à l’échelle les 8 longueurs de ligne, de ~8 ms (une pièce) à ~88 ms (un hall).", "C’est un réseau de retards rebouclés (FDN) : 8 lignes + une matrice de Householder (sans perte) les recombine à chaque tour. SPACE c’est comb+allpass ; ceci, c’est le réseau.", "Branchez un LFO lent sur SIZE : la salle « respire » et désaccorde la queue (effet de bande)."};
    t["HALL"]["decay"] = LearnEntry{"Temps de queue (RT60) : 0,2 s à 15 s. Près du maximum la queue ne décroît presque plus.", "Le gain de chaque ligne découle du RT60 : g = 10^(−3·temps/RT60). Householder est orthogonale, donc g < 1 décroît toujours, cela n’explose jamais.", ""};
    t["HALL"]["damp"] = LearnEntry{"Un passe-bas à l’intérieur de la boucle de chaque ligne — l’aigu décroît avant le grave, comme dans une vraie salle. 0 = brillant, 1 = sombre.", "", ""};
    t["HALL"]["mod"] = LearnEntry{"Profondeur de la modulation du point de lecture de chaque ligne (LFOs lents, phases distinctes) — chorus sur la queue, cela casse le « sifflement » métallique. Déterministe, sans RNG.", "", ""};
    t["HALL"]["pre"] = LearnEntry{"Pré-retard : 0 à ~120 ms avant le réseau. Il sépare le son direct de la réverbération — ce qui définit la taille perçue.", "", ""};
    t["HALL"]["mix"] = LearnEntry{"Sec ↔ mouillé. 0 = passage direct.", "", ""};
    t["HALL"]["in:in"] = LearnEntry{"Audio à réverbérer (sommé en mono).", "", ""};
    t["HALL"]["in:size"] = LearnEntry{"CV ajoutée à SIZE.", "", ""};
    t["HALL"]["in:decay"] = LearnEntry{"CV ajoutée à DECAY.", "", ""};
    t["HALL"]["in:freeze"] = LearnEntry{"Gate : tant qu’il est haut, la queue devient infinie (g = 1, le réseau conserve l’énergie) et la nouvelle entrée cesse d’entrer — comme le HOLD du LOOPER, mais pour l’espace.", "", ""};
    t["HALL"]["out:l"] = LearnEntry{"Canal gauche (combinaison des lignes paires).", "", ""};
    t["HALL"]["out:r"] = LearnEntry{"Canal droit (lignes impaires) — décorrélé du L pour que l’image soit large.", "", ""};
    t["LOOPER"]["time"] = LearnEntry{"Longueur du retard — de l’écho court à la boucle de 2 s.", "C’est la distance entre la tête d’écriture et la tête de lecture dans le tampon circulaire ; les changements sont lissés pour éviter les clics.", "Avec FBK élevé, tournez TIME lentement : la boucle « s’étire » et « se resserre » comme une bande tirée à la main."};
    t["LOOPER"]["feedback"] = LearnEntry{"Quelle part de la sortie revient dans la boucle — au-delà de 1 elle auto-oscille.", "Le signal rebouclé passe par le filtre d’AGE et par un tanh qui retient le niveau avant de le réadditionner.", "Mettez-la à ~1,05 sans entrée : la boucle se soutient et l’AGE devient le timbre de la queue."};
    t["LOOPER"]["age"] = LearnEntry{"Caractère bande/BBD : perte d’aigu dans la boucle, wow & flutter, saturation et souffle.", "Un passe-bas à l’intérieur de la rétroaction l’assombrit à chaque tour ; deux LFOs lents (~0,9 et ~6,5 Hz) modulent la lecture ; un bruit semé s’additionne dans la boucle.", "Figez avec HOLD et montez l’AGE : chaque répétition devient un peu plus sombre et tremblante, comme une copie de copie."};
    t["LOOPER"]["mix"] = LearnEntry{"Sec ↔ mouillé sur la sortie OUT.", "", ""};
    t["LOOPER"]["heads"] = LearnEntry{"1 tête = un écho simple. 2–4 = un écho à bande MULTI-TÊTES (Space Echo) : les têtes supplémentaires lisent des fractions de TIME (0,75 / 0,5 / 0,25×) et s’additionnent — un écho dense et rythmique.", "Comme les têtes de lecture du Roland RE-201 avant la tête d’effacement ; la rétroaction les régénère toutes.", "FBK près de 1 + un TIME long + plusieurs têtes = du Frippertronics dense."};
    t["LOOPER"]["hold"] = LearnEntry{"Gèle la boucle : elle cesse d’écrire et répète la fenêtre actuelle indéfiniment.", "Sur le front montant elle ancre la fenêtre à la position d’écriture actuelle ; la lecture ne circule plus que dans ce passage, sans nouvelle rétroaction.", "Jouez une phrase, activez HOLD à sa fin et improvisez par-dessus — le passage devient un fond."};
    t["LOOPER"]["reverse"] = LearnEntry{"Lit la boucle à l’envers, sans clic.", "Deux lectures en fenêtre de Hann, déphasées d’un demi-tour, se croisent (crossfade), donc le retournement en fin de tampon ne claque pas.", "Combinez REV + HOLD : un passage fixe joué à l’envers en boucle."};
    t["LOOPER"]["in:in"] = LearnEntry{"Entrée audio.", "", ""};
    t["LOOPER"]["in:time"] = LearnEntry{"CV qui s’ajoute à TIME (en secondes).", "", ""};
    t["LOOPER"]["in:freeze"] = LearnEntry{"Gate : tant qu’il est haut, cela équivaut à HOLD activé.", "", ""};
    t["LOOPER"]["in:rev"] = LearnEntry{"Gate : tant qu’il est haut, cela équivaut à REV activé.", "", ""};
    t["LOOPER"]["out:out"] = LearnEntry{"Sec + mouillé, mélangés par MIX.", "", ""};
    t["LOOPER"]["out:wet"] = LearnEntry{"Seulement la boucle, sans le sec.", "", ""};
    t["SWIRL"]["type"] = LearnEntry{"0 CHORUS (2 voix, ça étoffe) · 1 FLANGER (1 retard court + rétroaction, jet/peigne) · 2 ENSEMBLE (3 voix, Juno/Solina) · 3 PHASER (cascade de all-pass, notch mobile).", "Les trois premiers sont des retards COURTS modulés ; le phaser remplace la ligne à retard par 6 all-pass du 1er ordre — timbre plus creux, moins métallique.", "Comparez FLANGER et PHASER au même RATE/DEPTH : le peigne balaie métallique, le notch balaie creux."};
    t["SWIRL"]["rate"] = LearnEntry{"Vitesse du LFO (triangulaire) qui balaie la modulation. 0,02 Hz = presque immobile ; 8 Hz = vibrato.", "", ""};
}

// // ---- familia SPACE (89 verbetes) ----, Fr
inline void lote047() {
    LearnTable& t = learnTableFrMutable();
    t["SWIRL"]["depth"] = LearnEntry{"Profondeur du balayage — de combien le retard (ou la coupure des all-pass) se déplace. 0 = coloration statique.", "", ""};
    t["SWIRL"]["feedback"] = LearnEntry{"Rétroaction (−1..1). En FLANGER/PHASER elle crée la résonance (positive = peigne/notch aigu, négative = inversé). En CHORUS/ENSEMBLE un filet donne du vibrato.", "Un tanh dans la boucle retient le niveau ; près de ±1 elle auto-oscille (le mode autonome, à partir du plancher de bruit de l’AGE).", ""};
    t["SWIRL"]["tone"] = LearnEntry{"Un filtre à 1 pôle SUR le mouillé : <0 passe-bas (le « velouté » du BBD), >0 passe-haut (cela affine, retire le grave), 0 neutre.", "", ""};
    t["SWIRL"]["spread"] = LearnEntry{"Largeur stéréo : le LFO du canal R est décalé de spread·¼ de cycle par rapport au L ; sur les voix multiples il étale aussi le désaccord. 0 = mono.", "", ""};
    t["SWIRL"]["age"] = LearnEntry{"Caractère BBD (bucket-brigade) : compansion (il comprime avant la ligne, étend après), un filet de bruit semé et une pointe d’aliasing. 0 = propre.", "Déterministe — deux rendus au même AGE sont identiques à l’octet.", ""};
    t["SWIRL"]["mix"] = LearnEntry{"Sec ↔ mouillé. 0 = passage direct (un bypass exact).", "", ""};
    t["SWIRL"]["in:in"] = LearnEntry{"Audio à traiter.", "", ""};
    t["SWIRL"]["in:rate_mod"] = LearnEntry{"CV ajoutée à RATE (un balayage hors mesure).", "", ""};
    t["SWIRL"]["in:mix_mod"] = LearnEntry{"CV ajoutée à MIX (l’effet entre sur l’attaque/la queue, via une ENVELOPE).", "", ""};
    t["SWIRL"]["out:l"] = LearnEntry{"Canal gauche (sec + mouillé par MIX).", "", ""};
    t["SWIRL"]["out:r"] = LearnEntry{"Canal droit — le LFO décalé par SPREAD fait s’ouvrir l’image.", "", ""};
    t["MEMORY"]["grain"] = LearnEntry{"Durée de chaque grain.", "", ""};
    t["MEMORY"]["density"] = LearnEntry{"Combien de nouveaux grains naissent par seconde.", "", ""};
    t["MEMORY"]["position"] = LearnEntry{"Où dans le tampon (0=le plus récent, jusqu’à 3 s en arrière ; 1=le plus ancien) les grains commencent à lire.", "", ""};
    t["MEMORY"]["spray"] = LearnEntry{"Étale la position de départ de chaque grain — de la lecture exacte au nuage flouté dans le temps.", "", ""};
    t["MEMORY"]["pitch"] = LearnEntry{"Transposition de la lecture des grains, en demi-tons (±24).", "", ""};
    t["MEMORY"]["feedback"] = LearnEntry{"Réinjecte la sortie dans le tampon avant l’enregistrement — le matériau s’accumule/dégénère.", "", ""};
    t["MEMORY"]["blend"] = LearnEntry{"Sec (entrée brute) ↔ mouillé (le nuage de grains).", "", ""};
    t["MEMORY"]["freeze"] = LearnEntry{"Arrête l’enregistrement — le tampon devient une texture fixe, seuls les grains continuent de relire.", "", "Activez FREEZE au milieu d’une phrase : le matériau capturé devient une boucle granulaire statique, sans aucun gate à tenir."};
    t["MEMORY"]["in:in"] = LearnEntry{"Entrée audio, enregistrée en continu dans le tampon (sauf avec FREEZE).", "", ""};
    t["MEMORY"]["in:position_mod"] = LearnEntry{"CV qui s’ajoute à POS.", "", ""};
    t["MEMORY"]["in:pitch_mod"] = LearnEntry{"CV 1 V/oct qui s’ajoute à PITCH (en octaves).", "", ""};
    t["MEMORY"]["in:freeze_gate"] = LearnEntry{"Gate — un niveau haut gèle le tampon, comme l’interrupteur HOLD.", "", ""};
    t["MEMORY"]["out:out"] = LearnEntry{"Mélange entre l’entrée brute et le nuage de grains.", "", ""};
    t["SAMPLER"]["start"] = LearnEntry{"Point de départ de la lecture, à l’intérieur de la tranche sélectionnée (0 = début, 1 = fin).", "", ""};
    t["SAMPLER"]["speed"] = LearnEntry{"Varispeed bipolaire : signe·2^(|speed|·2) → ±0,25× à ±4×. Négatif = lecture à l’envers.", "Sans REPIT, la vitesse et la hauteur avancent ensemble (comme un magnétophone). 2× plus vite = une octave au-dessus.", "Branchez SEQUENCE → PIT et jouez la même tranche à plusieurs hauteurs."};
    t["SAMPLER"]["slices"] = LearnEntry{"Divise le tampon enregistré en N tranches égales (1–16). La CV de POS choisit laquelle déclencher.", "C’est le « chop » du MPC — enregistrez une mesure, coupez-la en 8, déclenchez les tranches dans le désordre depuis un TRIGSEQ.", ""};
    t["SAMPLER"]["repitch"] = LearnEntry{"0 = la transposition (PIT) change la vitesse (varispeed). 1 = la vitesse est laissée libre et la hauteur vient d’un pitch-shifter (la durée de la tranche est préservée).", "Le pitch-shifter est celui du G09.pitchshift.pd de Pure Data, porté depuis Navalha 2 (crédit : Glerm Soares / Lúcio Araújo).", ""};
    t["SAMPLER"]["wear"] = LearnEntry{"Usure par déclenchement : jitter au point de départ, réduction du taux d’échantillonnage et bit-crush qui croissent avec le potentiomètre. Chaque déclenchement sonne un peu différemment.", "Déterministe — un xorshift semé SUR le déclenchement, donc la même suite de triggers donne le même audio.", ""};
    t["SAMPLER"]["loop"] = LearnEntry{"One-shot (éteint) ↔ boucle de la tranche (allumé). Le point de boucle n’a pas encore de crossfade — il peut claquer sur une tranche très courte.", "", ""};
    t["SAMPLER"]["in:trig"] = LearnEntry{"Déclenche la tranche actuelle.", "", ""};
    t["SAMPLER"]["in:in"] = LearnEntry{"Audio à enregistrer (tant que REC est haut).", "", ""};
    t["SAMPLER"]["in:rec"] = LearnEntry{"Gate : tant qu’il est haut, il enregistre IN dans le tampon (jusqu’à ~8 s). Au front descendant, il gèle la longueur enregistrée.", "Sans enregistrement et sans fichier chargé depuis le panneau, le SAMPLER reste silencieux.", ""};
    t["SAMPLER"]["in:pos"] = LearnEntry{"CV (0–1) qui choisit la tranche.", "", ""};
    t["SAMPLER"]["in:pitch"] = LearnEntry{"CV 1 V/oct — transposition (par la vitesse ou le pitch-shifter, selon REPIT).", "", ""};
    t["SAMPLER"]["out:out"] = LearnEntry{"La tranche jouée, avec un de-click adaptatif aux bords.", "", ""};
    t["TURNTABLE"]["speed"] = LearnEntry{"Vitesse cible du plateau : signe·2^|speed| → ±0,5× à ±2× (33⅓ ↔ 45 ↔ lent). Négatif = le disque tourne à l’envers.", "Ce n’est que la CIBLE — le plateau a une masse et met du temps à y arriver (voir TORQ).", "Négatif + BRK : le disque décélère de −2× jusqu’à l’arrêt, en « montant » en hauteur au passage."};
    t["TURNTABLE"]["torque"] = LearnEntry{"Force du moteur : à quelle vitesse le plateau ATTEINT la vitesse. Faible = un long « wow » de démarrage (~1 s) ; élevée = presque instantané.", "La constante de temps d’un système du 1er ordre : motorCoef = 0,00002 + torque²·0,0022.", "TORQ au minimum : le moteur tire à peine — le plateau ne bouge que si la main (SCR) le pousse. Un mode « vinyle sans moteur »."};
    t["TURNTABLE"]["friction"] = LearnEntry{"Frottement : à quelle vitesse le plateau s’arrête sur BRK (roue libre courte ou longue) et à quel point il « revient » tout seul après un scratch.", "", ""};
    t["TURNTABLE"]["grab"] = LearnEntry{"Fermeté de la main : à quel point la CV SCR lance le plateau. Un SCR petit = pitch-bend (une poussée pour le beatmatch) ; un SCR grand et oscillant = un vrai scratch.", "grip = clamp01(|scratch|·5)·grab ; la main tire la vitesse vers scratch·4 avec un couplage de ·0,3.", "La main agit même moteur arrêté — LFO → SCR fait scratcher le disque en mesure sans aucun trigger."};
}

// // ---- familia SPACE (89 verbetes) ----, Fr
inline void lote048() {
    LearnTable& t = learnTableFrMutable();
    t["TURNTABLE"]["start"] = LearnEntry{"Où l’aiguille se pose (la position sur le disque) au front montant de TRIG.", "", ""};
    t["TURNTABLE"]["wear"] = LearnEntry{"Usure du vinyle : craquements/clics croissants + une légère instabilité de rotation + une chute minimale de niveau.", "Déterministe — un xorshift semé ; wear=0 annule le terme. Deux rendus aux mêmes paramètres sont identiques à l’octet.", ""};
    t["TURNTABLE"]["loop"] = LearnEntry{"One-shot (le disque « finit » et se bloque sur le dernier échantillon) ↔ un sillon fermé (la lecture fait le tour du tampon).", "", ""};
    t["TURNTABLE"]["in:trig"] = LearnEntry{"Pose l’aiguille : readPos = START·longueur, une rampe de ~5 ms (sans clic) et cela ALLUME le moteur. Après le 1er trig le moteur reste allumé.", "", ""};
    t["TURNTABLE"]["in:in"] = LearnEntry{"Audio à enregistrer (tant que REC est haut).", "", ""};
    t["TURNTABLE"]["in:rec"] = LearnEntry{"Gate : tant qu’il est haut, il enregistre IN dans le tampon (jusqu’à ~8 s). Au front descendant, il gèle la longueur — impossible de jouer et d’enregistrer en même temps.", "Sans enregistrement et sans fichier chargé depuis le panneau, le TURNTABLE reste silencieux.", ""};
    t["TURNTABLE"]["in:scratch"] = LearnEntry{"La main, en CV bipolaire. Un LFO et la main d’un DJ sont interchangeables ici.", "handTgt = scratch·4 (±4× la vitesse) ; la fermeté vient de GRAB.", "SEQUENCE → SCR : une phrase de scratch rythmique. ENVELOPE → BRK : un tape-stop sur la relance."};
    t["TURNTABLE"]["in:brake"] = LearnEntry{"Gate : tant qu’il est haut, le moteur lâche et le plateau s’arrête (une roue libre gouvernée par FRIC). Relâchez le gate et le moteur le ramène.", "", ""};
    t["TURNTABLE"]["out:out"] = LearnEntry{"Le matériau enregistré tel que lu par le plateau, avec couplage AC (pas de marche de DC quand le plateau s’arrête).", "", ""};
}

// // ---- familia SPACE (89 verbetes) ----, Es
inline void lote049() {
    LearnTable& t = learnTableEsMutable();
    t["SPACE"]["time"] = LearnEntry{"Tiempo base del retardo.", "", ""};
    t["SPACE"]["taps"] = LearnEntry{"Cuántas tomas suman en la salida mojada — más tomas es más denso.", "", ""};
    t["SPACE"]["spread"] = LearnEntry{"Separa los tiempos de las tomas entre sí — 0 todas juntas (eco simple), 1 bien distribuidas (textura rítmica).", "", ""};
    t["SPACE"]["feedback"] = LearnEntry{"Cuánto de la salida vuelve a la entrada del retardo — más repeticiones, cola más larga.", "", ""};
    t["SPACE"]["diffusion"] = LearnEntry{"Mezcla la salida mojada cruda con la misma salida pasada por una cadena de all-pass — de eco discreto a cola de reverb esparcida.", "", ""};
    t["SPACE"]["tone"] = LearnEntry{"Brillo de la realimentación — bajo oscurece la cola en cada repetición (más natural), alto mantiene el brillo.", "", ""};
    t["SPACE"]["mod"] = LearnEntry{"Profundidad de un LFO lento en el tiempo de lectura — chorus/ensemble en los ecos.", "", ""};
    t["SPACE"]["mix"] = LearnEntry{"Seco ↔ mojado.", "", ""};
    t["SPACE"]["in:in"] = LearnEntry{"Entrada de audio.", "", ""};
    t["SPACE"]["in:time_mod"] = LearnEntry{"CV que se suma a TIME.", "", ""};
    t["SPACE"]["in:feedback_mod"] = LearnEntry{"CV que se suma a FBK.", "", ""};
    t["SPACE"]["out:out"] = LearnEntry{"Seco + mojado, mezclados por MIX.", "", ""};
    t["SPACE"]["out:wet"] = LearnEntry{"Sólo la parte mojada (tomas + difusión), sin el seco — útil para enrutar el espacio aparte de la señal directa.", "", ""};
    t["HALL"]["size"] = LearnEntry{"Tamaño del espacio — escala las 8 longitudes de línea de ~8 ms (una sala) a ~88 ms (un hall).", "Es una red de retardos realimentada (FDN): 8 líneas + una matriz de Householder (sin pérdida) las recombina en cada vuelta. SPACE es comb+allpass; esto es la red.", "Cablee un LFO lento en SIZE: la sala 'respira' y desafina la cola (efecto de cinta)."};
    t["HALL"]["decay"] = LearnEntry{"Tiempo de cola (RT60): 0,2 s a 15 s. Cerca del máximo la cola casi no decae.", "La ganancia de cada línea sale del RT60: g = 10^(−3·tiempo/RT60). Householder es ortogonal, así que g < 1 siempre decae, nunca explota.", ""};
    t["HALL"]["damp"] = LearnEntry{"Un paso bajo dentro del lazo de cada línea — el agudo decae antes que el grave, como en una sala real. 0 = brillante, 1 = oscuro.", "", ""};
    t["HALL"]["mod"] = LearnEntry{"Profundidad de la modulación del punto de lectura de cada línea (LFOs lentos, fases distintas) — chorus en la cola, rompe el 'pitido' metálico. Determinista, sin RNG.", "", ""};
    t["HALL"]["pre"] = LearnEntry{"Pre-retardo: 0 a ~120 ms antes de la red. Separa el sonido directo de la reverberación — lo que define el tamaño percibido.", "", ""};
    t["HALL"]["mix"] = LearnEntry{"Seco ↔ mojado. 0 = paso directo.", "", ""};
    t["HALL"]["in:in"] = LearnEntry{"Audio a reverberar (sumado a mono).", "", ""};
    t["HALL"]["in:size"] = LearnEntry{"CV sumada a SIZE.", "", ""};
    t["HALL"]["in:decay"] = LearnEntry{"CV sumada a DECAY.", "", ""};
    t["HALL"]["in:freeze"] = LearnEntry{"Gate: mientras está alto, la cola se vuelve infinita (g = 1, la red conserva la energía) y la entrada nueva deja de entrar — como el HOLD del LOOPER, pero para el espacio.", "", ""};
    t["HALL"]["out:l"] = LearnEntry{"Canal izquierdo (combinación de las líneas pares).", "", ""};
    t["HALL"]["out:r"] = LearnEntry{"Canal derecho (líneas impares) — descorrelacionado del L para que la imagen quede ancha.", "", ""};
    t["LOOPER"]["time"] = LearnEntry{"Longitud del retardo — de eco corto a lazo de 2 s.", "Es la distancia entre el cabezal de escritura y el de lectura en el búfer circular; los cambios se suavizan para que no chasquee.", "Con FBK alto, gire TIME despacio: el lazo se 'estira' y se 'encoge' como cinta tirada a mano."};
    t["LOOPER"]["feedback"] = LearnEntry{"Cuánto de la salida vuelve al lazo — por encima de 1 autooscila.", "La señal realimentada pasa por el filtro de AGE y por un tanh que retiene el nivel antes de volver a sumarse.", "Póngala en ~1,05 sin entrada: el lazo se sostiene y el AGE se vuelve el timbre de la cola."};
    t["LOOPER"]["age"] = LearnEntry{"Carácter de cinta/BBD: pérdida de agudo en el lazo, wow & flutter, saturación y siseo.", "Un paso bajo dentro de la realimentación oscurece en cada vuelta; dos LFO lentos (~0,9 y ~6,5 Hz) modulan la lectura; un ruido sembrado se suma al lazo.", "Sostenga con HOLD y suba el AGE: cada repetición queda un poco más oscura y trémula, como copia de copia."};
    t["LOOPER"]["mix"] = LearnEntry{"Seco ↔ mojado en la salida OUT.", "", ""};
    t["LOOPER"]["heads"] = LearnEntry{"1 cabezal = eco simple. 2–4 = eco de cinta MULTICABEZAL (Space Echo): los cabezales extra leen fracciones de TIME (0,75 / 0,5 / 0,25×) y suman — eco denso y rítmico.", "Como los cabezales de reproducción del Roland RE-201 antes del cabezal de borrado; la realimentación los regenera todos.", "FBK cerca de 1 + TIME largo + varios cabezales = Frippertronics denso."};
    t["LOOPER"]["hold"] = LearnEntry{"Congela el lazo: deja de escribir y repite la ventana actual para siempre.", "En el flanco de subida ancla la ventana en la posición de escritura actual; la lectura pasa a circular sólo en ese tramo, sin realimentación nueva.", "Toque una frase, active HOLD al final de ella e improvise encima — el tramo se vuelve base."};
    t["LOOPER"]["reverse"] = LearnEntry{"Lee el lazo al revés, sin clic.", "Dos lecturas en ventana de Hann desfasadas media vuelta se cruzan (crossfade), así que el giro al final del búfer no chasquea.", "Combine REV + HOLD: un tramo fijo sonando al revés en bucle."};
    t["LOOPER"]["in:in"] = LearnEntry{"Entrada de audio.", "", ""};
    t["LOOPER"]["in:time"] = LearnEntry{"CV que se suma a TIME (en segundos).", "", ""};
    t["LOOPER"]["in:freeze"] = LearnEntry{"Gate: mientras está alto, equivale a HOLD activado.", "", ""};
    t["LOOPER"]["in:rev"] = LearnEntry{"Gate: mientras está alto, equivale a REV activado.", "", ""};
    t["LOOPER"]["out:out"] = LearnEntry{"Seco + mojado, mezclados por MIX.", "", ""};
    t["LOOPER"]["out:wet"] = LearnEntry{"Sólo el lazo, sin el seco.", "", ""};
    t["SWIRL"]["type"] = LearnEntry{"0 CHORUS (2 voces, engorda) · 1 FLANGER (1 retardo corto + realimentación, chorro/peine) · 2 ENSEMBLE (3 voces, Juno/Solina) · 3 PHASER (cascada de all-pass, notch móvil).", "Los tres primeros son retardos CORTOS modulados; el phaser cambia la línea de retardo por 6 all-pass de 1.er orden — timbre más hueco, menos metálico.", "Compare FLANGER y PHASER con el mismo RATE/DEPTH: el peine barre metálico, el notch barre hueco."};
    t["SWIRL"]["rate"] = LearnEntry{"Velocidad del LFO (triangular) que barre la modulación. 0,02 Hz = casi quieto; 8 Hz = vibrato.", "", ""};
}

// // ---- familia SPACE (89 verbetes) ----, Es
inline void lote050() {
    LearnTable& t = learnTableEsMutable();
    t["SWIRL"]["depth"] = LearnEntry{"Profundidad del barrido — cuánto se mueve el retardo (o el corte de los all-pass). 0 = coloración estática.", "", ""};
    t["SWIRL"]["feedback"] = LearnEntry{"Realimentación (−1..1). En FLANGER/PHASER crea la resonancia (positiva = peine/notch agudo, negativa = invertido). En CHORUS/ENSEMBLE un hilo da vibrato.", "Un tanh en el lazo retiene el nivel; cerca de ±1 autooscila (el modo autónomo, a partir del suelo de ruido del AGE).", ""};
    t["SWIRL"]["tone"] = LearnEntry{"Un filtro de 1 polo EN el mojado: <0 paso bajo (lo 'aterciopelado' del BBD), >0 paso alto (afina, quita el grave), 0 neutro.", "", ""};
    t["SWIRL"]["spread"] = LearnEntry{"Anchura estéreo: el LFO del canal R se desfasa spread·¼ de ciclo respecto al L; en las voces múltiples también esparce el desafine. 0 = mono.", "", ""};
    t["SWIRL"]["age"] = LearnEntry{"Carácter BBD (bucket-brigade): compansión (comprime antes de la línea, expande después), un hilo de ruido sembrado y una pizca de aliasing. 0 = limpio.", "Determinista — dos renders con el mismo AGE son idénticos byte a byte.", ""};
    t["SWIRL"]["mix"] = LearnEntry{"Seco ↔ mojado. 0 = paso directo (bypass exacto).", "", ""};
    t["SWIRL"]["in:in"] = LearnEntry{"Audio a procesar.", "", ""};
    t["SWIRL"]["in:rate_mod"] = LearnEntry{"CV sumada a RATE (barrido fuera del compás).", "", ""};
    t["SWIRL"]["in:mix_mod"] = LearnEntry{"CV sumada a MIX (el efecto entra en el ataque/la cola, vía un ENVELOPE).", "", ""};
    t["SWIRL"]["out:l"] = LearnEntry{"Canal izquierdo (seco + mojado por MIX).", "", ""};
    t["SWIRL"]["out:r"] = LearnEntry{"Canal derecho — el LFO desfasado por SPREAD hace que la imagen se abra.", "", ""};
    t["MEMORY"]["grain"] = LearnEntry{"Duración de cada grano.", "", ""};
    t["MEMORY"]["density"] = LearnEntry{"Cuántos granos nuevos nacen por segundo.", "", ""};
    t["MEMORY"]["position"] = LearnEntry{"Dónde en el búfer (0=más reciente, hasta 3 s atrás; 1=más antiguo) empiezan a leer los granos.", "", ""};
    t["MEMORY"]["spray"] = LearnEntry{"Esparce la posición de inicio de cada grano — de lectura exacta a nube difuminada en el tiempo.", "", ""};
    t["MEMORY"]["pitch"] = LearnEntry{"Transposición de la lectura de los granos, en semitonos (±24).", "", ""};
    t["MEMORY"]["feedback"] = LearnEntry{"Realimenta la salida de vuelta al búfer antes de grabar — el material se acumula/degenera.", "", ""};
    t["MEMORY"]["blend"] = LearnEntry{"Seco (entrada cruda) ↔ mojado (la nube de granos).", "", ""};
    t["MEMORY"]["freeze"] = LearnEntry{"Detiene la grabación — el búfer se vuelve una textura fija, sólo los granos siguen releyendo.", "", "Active FREEZE en medio de una frase: el material capturado se vuelve un bucle granular estático, sin tener que sostener ningún gate."};
    t["MEMORY"]["in:in"] = LearnEntry{"Entrada de audio, grabada continuamente en el búfer (excepto con FREEZE).", "", ""};
    t["MEMORY"]["in:position_mod"] = LearnEntry{"CV que se suma a POS.", "", ""};
    t["MEMORY"]["in:pitch_mod"] = LearnEntry{"CV 1 V/oct que se suma a PITCH (en octavas).", "", ""};
    t["MEMORY"]["in:freeze_gate"] = LearnEntry{"Gate — un nivel alto congela el búfer, igual que el interruptor HOLD.", "", ""};
    t["MEMORY"]["out:out"] = LearnEntry{"Mezcla entre la entrada cruda y la nube de granos.", "", ""};
    t["SAMPLER"]["start"] = LearnEntry{"Punto de partida de la reproducción, dentro de la rodaja seleccionada (0 = principio, 1 = final).", "", ""};
    t["SAMPLER"]["speed"] = LearnEntry{"Varispeed bipolar: signo·2^(|speed|·2) → ±0,25× a ±4×. Negativo = tocar al revés.", "Sin REPIT, la velocidad y la altura van juntas (como un magnetófono). 2× más rápido = una octava arriba.", "Cablee SEQUENCE → PIT y toque la misma rodaja en varias alturas."};
    t["SAMPLER"]["slices"] = LearnEntry{"Divide el búfer grabado en N rodajas iguales (1–16). La CV de POS elige cuál disparar.", "Es el 'chop' del MPC — grabe un compás, córtelo en 8, dispare las rodajas desordenadas desde un TRIGSEQ.", ""};
    t["SAMPLER"]["repitch"] = LearnEntry{"0 = la transposición (PIT) cambia la velocidad (varispeed). 1 = la velocidad queda libre y la altura viene de un pitch-shifter (se preserva la duración de la rodaja).", "El pitch-shifter es el de G09.pitchshift.pd de Pure Data, portado desde Navalha 2 (crédito: Glerm Soares / Lúcio Araújo).", ""};
    t["SAMPLER"]["wear"] = LearnEntry{"Desgaste por disparo: jitter en el punto de inicio, reducción de la tasa de muestreo y bit-crush que crecen con el mando. Cada disparo suena un poco distinto.", "Determinista — un xorshift sembrado EN el disparo, así que la misma secuencia de triggers da el mismo audio.", ""};
    t["SAMPLER"]["loop"] = LearnEntry{"One-shot (apagado) ↔ bucle de la rodaja (encendido). El punto de bucle aún no tiene crossfade — puede chasquear en una rodaja muy corta.", "", ""};
    t["SAMPLER"]["in:trig"] = LearnEntry{"Dispara la rodaja actual.", "", ""};
    t["SAMPLER"]["in:in"] = LearnEntry{"Audio a grabar (mientras REC esté alto).", "", ""};
    t["SAMPLER"]["in:rec"] = LearnEntry{"Gate: mientras está alto, graba IN en el búfer (hasta ~8 s). En el flanco de bajada, congela la longitud grabada.", "Sin grabar y sin archivo cargado desde el panel, el SAMPLER queda en silencio.", ""};
    t["SAMPLER"]["in:pos"] = LearnEntry{"CV (0–1) que elige la rodaja.", "", ""};
    t["SAMPLER"]["in:pitch"] = LearnEntry{"CV 1 V/oct — transposición (vía velocidad o pitch-shifter, según REPIT).", "", ""};
    t["SAMPLER"]["out:out"] = LearnEntry{"La rodaja tocada, con de-click adaptativo en los bordes.", "", ""};
    t["TURNTABLE"]["speed"] = LearnEntry{"Velocidad objetivo del plato: signo·2^|speed| → ±0,5× a ±2× (33⅓ ↔ 45 ↔ lento). Negativo = el disco girando al revés.", "Es sólo el OBJETIVO — el plato tiene masa y tarda en llegar allí (ver TORQ).", "Negativo + BRK: el disco desacelera de −2× hasta parar, 'subiendo' de afinación por el camino."};
    t["TURNTABLE"]["torque"] = LearnEntry{"Fuerza del motor: con qué rapidez el plato ALCANZA la velocidad. Baja = un 'wow' largo de arranque (~1 s); alta = casi instantáneo.", "Constante de tiempo de un sistema de 1.er orden: motorCoef = 0,00002 + torque²·0,0022.", "TORQ al mínimo: el motor apenas tira — el plato sólo anda si la mano (SCR) lo empuja. Modo 'vinilo sin motor'."};
    t["TURNTABLE"]["friction"] = LearnEntry{"Roce: con qué rapidez el plato para en BRK (deriva corta o larga) y cuánto 'vuelve' solo después de un scratch.", "", ""};
    t["TURNTABLE"]["grab"] = LearnEntry{"Firmeza de la mano: cuánto lanza la CV SCR al plato. Un SCR pequeño = pitch-bend (un empujoncito para el beatmatch); un SCR grande y oscilante = un scratch de verdad.", "grip = clamp01(|scratch|·5)·grab; la mano tira la velocidad hacia scratch·4 con un acoplamiento de ·0,3.", "La mano actúa incluso con el motor parado — LFO → SCR hace que el disco rasque en compás sin ningún trigger."};
}

// // ---- familia SPACE (89 verbetes) ----, Es
inline void lote051() {
    LearnTable& t = learnTableEsMutable();
    t["TURNTABLE"]["start"] = LearnEntry{"Dónde cae la aguja (la posición en el disco) en el flanco de subida de TRIG.", "", ""};
    t["TURNTABLE"]["wear"] = LearnEntry{"Desgaste del vinilo: chasquidos/clics que crecen + leve inestabilidad de rotación + caída mínima de nivel.", "Determinista — xorshift sembrado; wear=0 anula el término. Dos renders con los mismos parámetros son idénticos byte a byte.", ""};
    t["TURNTABLE"]["loop"] = LearnEntry{"One-shot (el disco 'acaba' y se traba en la última muestra) ↔ surco cerrado (la lectura da la vuelta al búfer).", "", ""};
    t["TURNTABLE"]["in:trig"] = LearnEntry{"Pone la aguja: readPos = START·longitud, rampa de ~5 ms (sin clic) y ENCIENDE el motor. Después del 1.er trig el motor queda encendido.", "", ""};
    t["TURNTABLE"]["in:in"] = LearnEntry{"Audio a grabar (mientras REC esté alto).", "", ""};
    t["TURNTABLE"]["in:rec"] = LearnEntry{"Gate: mientras está alto, graba IN en el búfer (hasta ~8 s). En el flanco de bajada, congela la longitud — no se puede tocar y grabar a la vez.", "Sin grabar y sin archivo cargado desde el panel, el TURNTABLE queda en silencio.", ""};
    t["TURNTABLE"]["in:scratch"] = LearnEntry{"La mano, como CV bipolar. Un LFO y la mano de un DJ son intercambiables aquí.", "handTgt = scratch·4 (±4× la velocidad); la firmeza viene de GRAB.", "SEQUENCE → SCR: una frase de scratch rítmica. ENVELOPE → BRK: un tape-stop en el remate."};
    t["TURNTABLE"]["in:brake"] = LearnEntry{"Gate: mientras está alto, el motor suelta y el plato para (una deriva gobernada por FRIC). Suelte el gate y el motor lo trae de vuelta.", "", ""};
    t["TURNTABLE"]["out:out"] = LearnEntry{"El material grabado leído por el plato, con acoplamiento AC (sin escalón de DC cuando el plato para).", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, En
inline void lote052() {
    LearnTable& t = learnTableEnMutable();
    t["CLOCK"]["bpm"] = LearnEntry{"Tempo in beats per minute.", "", ""};
    t["CLOCK"]["mult"] = LearnEntry{"Multiplier of steps per beat (0.25–8) — how many CLOCK steps fit in one beat.", "", ""};
    t["CLOCK"]["length"] = LearnEntry{"Number of steps of the euclidean grid (for EUC/ACC).", "", ""};
    t["CLOCK"]["fill"] = LearnEntry{"How many of the LENGTH steps trigger in EUC.", "Spread as evenly as possible (Bresenham, the cyclic equivalent of Bjorklund).", "A low FILL (e.g. 3 of 16) sounds sparse; close to LENGTH it sounds almost continuous."};
    t["CLOCK"]["rotate"] = LearnEntry{"Rotates the euclidean pattern — same density, different phase.", "", ""};
    t["CLOCK"]["swing"] = LearnEntry{"Delays the ODD steps within their own slice of time.", "", ""};
    t["CLOCK"]["drift"] = LearnEntry{"Slow walk in the effective tempo (±~12%).", "drift=0 → deterministic.", ""};
    t["CLOCK"]["gate_len"] = LearnEntry{"Fraction of each step in which CLOCK stays high.", "", ""};
    t["CLOCK"]["accent_a"] = LearnEntry{"1st accent divisor — ACC triggers when the step is a multiple of ACC-A (and/or of ACC-B, see AND).", "", ""};
    t["CLOCK"]["accent_b"] = LearnEntry{"2nd accent divisor.", "", ""};
    t["CLOCK"]["accent_mode"] = LearnEntry{"AND: the accent needs a multiple of A AND of B. Off: a multiple of A OR of B.", "", "Compare AND on/off with ACC-A=3, ACC-B=4 — polyrhythm \"for free\"."};
    t["CLOCK"]["feel"] = LearnEntry{"Step grouping: straight / triplet / quintuplet / septuplet / nonuplet / 11-tuplet / glitch.", "Multiplies MULT by 1/3/5/7/9/11 (quantised and named, no need to hit the number by ear); glitch draws a time factor per step (~0.7–1.4×) instead of multiplying by a fixed number — the clock stops being regular.", "Compare FEEL=straight and FEEL=triplet at the same MULT: the triplet sounds 3× faster, grouped in threes."};
    t["CLOCK"]["in:ext_clock"] = LearnEntry{"External clock — when connected, CLOCK follows its rising edges instead of the internal BPM.", "", ""};
    t["CLOCK"]["in:reset"] = LearnEntry{"Zeroes the position of the euclidean step.", "", ""};
    t["CLOCK"]["in:bpm_mod"] = LearnEntry{"CV that adds to the BPM.", "", ""};
    t["CLOCK"]["out:clock"] = LearnEntry{"Steady step pulse at bpm·mult.", "", ""};
    t["CLOCK"]["out:euclid"] = LearnEntry{"Euclidean gate (FILL of LENGTH steps).", "", ""};
    t["CLOCK"]["out:accent"] = LearnEntry{"Accent — AND/OR of ACC-A and ACC-B.", "", ""};
    t["LOGIC"]["rate"] = LearnEntry{"Internal clock, used only when CLK is free — LOGIC on its own becomes a rhythm generator.", "", ""};
    t["LOGIC"]["divide"] = LearnEntry{"Modulo-N counter over the edges of CLK — DIV pulses once every N.", "", ""};
    t["LOGIC"]["multiply"] = LearnEntry{"Measures the period between CLK edges and schedules sub-ticks inside it — multiplies the density without needing a faster clock from outside.", "It extrapolates the previous period a little ahead (Pamela's style) — the first cycle after switching on has no measured period yet.", ""};
    t["LOGIC"]["gate_len"] = LearnEntry{"Duty of the DIV pulse.", "", ""};
    t["LOGIC"]["delay"] = LearnEntry{"Delay of the DIV pulse (0-200 ms), in a sample ring.", "", ""};
    t["LOGIC"]["in:clock"] = LearnEntry{"External clock — when connected, it replaces the internal clock.", "", ""};
    t["LOGIC"]["in:a"] = LearnEntry{"Input A of the AND/OR/XOR logic and of the flip-flop.", "", ""};
    t["LOGIC"]["in:b"] = LearnEntry{"Input B of the AND/OR/XOR logic.", "", ""};
    t["LOGIC"]["in:reset"] = LearnEntry{"Zeroes the division counter and the flip-flop.", "", ""};
    t["LOGIC"]["out:and"] = LearnEntry{"A AND B, level by level.", "", ""};
    t["LOGIC"]["out:or"] = LearnEntry{"A OR B.", "", ""};
    t["LOGIC"]["out:xor"] = LearnEntry{"A XOR B.", "", ""};
    t["LOGIC"]["out:div"] = LearnEntry{"Pulse of the divider/multiplier, with DELAY and GATE applied.", "", ""};
    t["LOGIC"]["out:flip"] = LearnEntry{"T-type flip-flop — toggles state on every rising edge of A.", "", ""};
    t["TURING"]["rate"] = LearnEntry{"Internal clock, used only if CLK is free.", "", ""};
    t["TURING"]["length"] = LearnEntry{"Number of stages of the shift register — the size of the loop that can get locked.", "", ""};
    t["TURING"]["lock"] = LearnEntry{"Probability of the loop being PRESERVED instead of changing at each step — 0 is pure chance, 1 is a locked loop (repeats forever).", "", ""};
    t["TURING"]["mutate"] = LearnEntry{"When the loop changes, how much: near 0 it is a small mutation (noise over the old value), 1 is a completely new draw.", "", ""};
    t["TURING"]["range"] = LearnEntry{"Span of the CV output, around OFST.", "", ""};
    t["TURING"]["steps"] = LearnEntry{"Quantises CV into STEPS levels — 1 is continuous.", "", ""};
    t["TURING"]["offset"] = LearnEntry{"Centre of the CV output.", "", ""};
    t["TURING"]["in:clock"] = LearnEntry{"Advances the register one step on the rising edge — present, it replaces RATE.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, En
inline void lote053() {
    LearnTable& t = learnTableEnMutable();
    t["TURING"]["in:lock_mod"] = LearnEntry{"CV that adds to LOCK.", "", ""};
    t["TURING"]["out:cv"] = LearnEntry{"The front of the register, bipolar, scaled by RANGE/OFST and quantised by STEPS.", "", ""};
    t["TURING"]["out:cv2"] = LearnEntry{"Weighted sum of 4 stages of the register — a second CV correlated with CV, but different (the original Turing Machine's \"Volts expander\").", "", ""};
    t["TURING"]["out:pulse"] = LearnEntry{"The front stage as a bit (0 or 1) — a gate derived from the same chance/memory (the \"Pulses expander\").", "", ""};
    t["SEQUENCE"]["p1"] = LearnEntry{"Pitch of step 1 (−1..1, scaled by RANGE).", "", ""};
    t["SEQUENCE"]["g1"] = LearnEntry{"Turns the gate of step 1 on/off — off, the step plays the pitch but stays mute.", "", ""};
    t["SEQUENCE"]["p2"] = LearnEntry{"Pitch of step 2.", "", ""};
    t["SEQUENCE"]["g2"] = LearnEntry{"Turns the gate of step 2 on/off.", "", ""};
    t["SEQUENCE"]["p3"] = LearnEntry{"Pitch of step 3.", "", ""};
    t["SEQUENCE"]["g3"] = LearnEntry{"Turns the gate of step 3 on/off.", "", ""};
    t["SEQUENCE"]["p4"] = LearnEntry{"Pitch of step 4.", "", ""};
    t["SEQUENCE"]["g4"] = LearnEntry{"Turns the gate of step 4 on/off.", "", ""};
    t["SEQUENCE"]["p5"] = LearnEntry{"Pitch of step 5.", "", ""};
    t["SEQUENCE"]["g5"] = LearnEntry{"Turns the gate of step 5 on/off.", "", ""};
    t["SEQUENCE"]["p6"] = LearnEntry{"Pitch of step 6.", "", ""};
    t["SEQUENCE"]["g6"] = LearnEntry{"Turns the gate of step 6 on/off.", "", ""};
    t["SEQUENCE"]["p7"] = LearnEntry{"Pitch of step 7.", "", ""};
    t["SEQUENCE"]["g7"] = LearnEntry{"Turns the gate of step 7 on/off.", "", ""};
    t["SEQUENCE"]["p8"] = LearnEntry{"Pitch of step 8.", "", ""};
    t["SEQUENCE"]["g8"] = LearnEntry{"Turns the gate of step 8 on/off.", "", ""};
    t["SEQUENCE"]["length"] = LearnEntry{"How many of the 8 steps enter the pattern.", "", ""};
    t["SEQUENCE"]["mode"] = LearnEntry{"Reading direction: forward / backward / ping-pong / random / brownian.", "", ""};
    t["SEQUENCE"]["rate"] = LearnEntry{"Internal clock, used only if CLK is free.", "", ""};
    t["SEQUENCE"]["gate_len"] = LearnEntry{"Duty of each step's gate (internal clock) or the gate window (external clock).", "", ""};
    t["SEQUENCE"]["glide"] = LearnEntry{"Portamento between the pitch of one step and the next.", "", ""};
    t["SEQUENCE"]["range"] = LearnEntry{"How many octaves the P1-8 values cover.", "", ""};
    t["SEQUENCE"]["in:clock"] = LearnEntry{"Advances one step on the rising edge — present, it replaces RATE.", "", ""};
    t["SEQUENCE"]["in:reset"] = LearnEntry{"Back to step 0 and restarts the direction (ping-pong/etc).", "", ""};
    t["SEQUENCE"]["out:pitch"] = LearnEntry{"Pitch of the current step, with GLIDE applied.", "", ""};
    t["SEQUENCE"]["out:gate"] = LearnEntry{"Gate of the current step (if its G_N is on).", "", ""};
    t["SEQUENCE"]["out:eos"] = LearnEntry{"Short pulse every time the sequence comes back to step 0 (end of cycle).", "", ""};
    t["TRIGSEQ"]["length"] = LearnEntry{"How many of the 16 steps enter the cycle.", "", ""};
    t["TRIGSEQ"]["rate"] = LearnEntry{"Internal clock, used only if CLK is free.", "", ""};
    t["TRIGSEQ"]["map"] = LearnEntry{"Morphs between 4 rhythmic characters: straight (rock/house) / broken (breakbeat) / swung (hip-hop) / sparse (minimal/dub).", "", "Sweep MAP slowly with CLK running: the groove changes personality in real time, without swapping patterns by brute force."};
    t["TRIGSEQ"]["swing"] = LearnEntry{"Delays the odd steps.", "", ""};
    t["TRIGSEQ"]["density1"] = LearnEntry{"Trigger threshold of line 1 (kick) — the higher it is, the more steps trigger.", "", ""};
    t["TRIGSEQ"]["density2"] = LearnEntry{"Threshold of line 2 (snare).", "", ""};
    t["TRIGSEQ"]["density3"] = LearnEntry{"Threshold of line 3 (hi-hat).", "", ""};
    t["TRIGSEQ"]["density4"] = LearnEntry{"Threshold of line 4 (perc).", "", ""};
    t["TRIGSEQ"]["chaos"] = LearnEntry{"Probability of ghost notes appearing or expected triggers failing — it humanises, it is not a raw flip.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, En
inline void lote054() {
    LearnTable& t = learnTableEnMutable();
    t["TRIGSEQ"]["ratchet"] = LearnEntry{"Probability of a trigger turning into a burst of fast repetitions.", "", ""};
    t["TRIGSEQ"]["fill_amt"] = LearnEntry{"How much FILL pushes the densities up, temporarily.", "", ""};
    t["TRIGSEQ"]["drift"] = LearnEntry{"Slow, bounded walk in MAP and in the densities — the groove evolves on its own, little by little.", "", ""};
    t["TRIGSEQ"]["in:clock"] = LearnEntry{"Advances one step on the rising edge — present, it replaces RATE.", "", ""};
    t["TRIGSEQ"]["in:reset"] = LearnEntry{"Back to step 0.", "", ""};
    t["TRIGSEQ"]["in:fill"] = LearnEntry{"Gate — a high level pushes the densities up (FILL_AMT), for a turnaround.", "", ""};
    t["TRIGSEQ"]["in:map_cv"] = LearnEntry{"CV that adds to MAP.", "", ""};
    t["TRIGSEQ"]["out:t1"] = LearnEntry{"Gate of line 1 (kick).", "", ""};
    t["TRIGSEQ"]["out:t2"] = LearnEntry{"Gate of line 2 (snare).", "", ""};
    t["TRIGSEQ"]["out:t3"] = LearnEntry{"Gate of line 3 (hi-hat).", "", ""};
    t["TRIGSEQ"]["out:t4"] = LearnEntry{"Gate of line 4 (perc).", "", ""};
    t["TRIGSEQ"]["out:accent"] = LearnEntry{"Triggers when 2 or more lines coincide on the same step.", "", ""};
    t["TRIGSEQ"]["out:any"] = LearnEntry{"OR of the 4 lines — triggers if any of them plays.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, Fr
inline void lote055() {
    LearnTable& t = learnTableFrMutable();
    t["CLOCK"]["bpm"] = LearnEntry{"Tempo en battements par minute.", "", ""};
    t["CLOCK"]["mult"] = LearnEntry{"Multiplicateur de pas par temps (0,25–8) — combien de pas de CLOCK tiennent dans un temps.", "", ""};
    t["CLOCK"]["length"] = LearnEntry{"Nombre de pas de la grille euclidienne (pour EUC/ACC).", "", ""};
    t["CLOCK"]["fill"] = LearnEntry{"Combien des LENGTH pas déclenchent dans EUC.", "Répartis le plus uniformément possible (Bresenham, équivalent cyclique de Bjorklund).", "Un FILL faible (par ex. 3 sur 16) sonne épars ; près de LENGTH il sonne presque continu."};
    t["CLOCK"]["rotate"] = LearnEntry{"Fait tourner le motif euclidien — même densité, phase différente.", "", ""};
    t["CLOCK"]["swing"] = LearnEntry{"Retarde les pas IMPAIRS à l’intérieur de leur propre tranche de temps.", "", ""};
    t["CLOCK"]["drift"] = LearnEntry{"Marche lente dans le tempo effectif (±~12 %).", "drift=0 → déterministe.", ""};
    t["CLOCK"]["gate_len"] = LearnEntry{"Fraction de chaque pas pendant laquelle CLOCK reste haut.", "", ""};
    t["CLOCK"]["accent_a"] = LearnEntry{"1ᵉʳ diviseur de l’accent — ACC déclenche quand le pas est multiple d’ACC-A (et/ou d’ACC-B, voir AND).", "", ""};
    t["CLOCK"]["accent_b"] = LearnEntry{"2ᵉ diviseur de l’accent.", "", ""};
    t["CLOCK"]["accent_mode"] = LearnEntry{"AND : l’accent exige un multiple d’A ET de B. Éteint : un multiple d’A OU de B.", "", "Comparez AND allumé/éteint avec ACC-A=3, ACC-B=4 — de la polyrythmie « gratuite »."};
    t["CLOCK"]["feel"] = LearnEntry{"Groupement du pas : droit / triolet / quintolet / septolet / nonolet / onzolet / glitch.", "Multiplie MULT par 1/3/5/7/9/11 (quantifié et nommé, pas besoin de trouver le nombre à l’oreille) ; glitch tire un facteur de temps par pas (~0,7–1,4×) au lieu de multiplier par un nombre fixe — l’horloge cesse d’être régulière.", "Comparez FEEL=droit et FEEL=triolet au même MULT : le triolet sonne 3× plus vite, groupé par trois."};
    t["CLOCK"]["in:ext_clock"] = LearnEntry{"Horloge externe — si elle est branchée, CLOCK suit ses fronts montants au lieu du BPM interne.", "", ""};
    t["CLOCK"]["in:reset"] = LearnEntry{"Remet à zéro la position du pas euclidien.", "", ""};
    t["CLOCK"]["in:bpm_mod"] = LearnEntry{"CV qui s’ajoute au BPM.", "", ""};
    t["CLOCK"]["out:clock"] = LearnEntry{"Impulsion de pas stable à bpm·mult.", "", ""};
    t["CLOCK"]["out:euclid"] = LearnEntry{"Gate euclidien (FILL de LENGTH pas).", "", ""};
    t["CLOCK"]["out:accent"] = LearnEntry{"Accent — AND/OR d’ACC-A et ACC-B.", "", ""};
    t["LOGIC"]["rate"] = LearnEntry{"Horloge interne, utilisée seulement quand CLK est libre — LOGIC seul devient un générateur de rythme.", "", ""};
    t["LOGIC"]["divide"] = LearnEntry{"Compteur modulo-N sur les fronts de CLK — DIV pulse une fois sur N.", "", ""};
    t["LOGIC"]["multiply"] = LearnEntry{"Mesure la période entre les fronts de CLK et planifie des sous-tics à l’intérieur — multiplie la densité sans avoir besoin d’une horloge plus rapide venue de l’extérieur.", "Elle extrapole un peu la période précédente vers l’avant (à la manière du Pamela’s) — le premier cycle après l’allumage n’a pas encore de période mesurée.", ""};
    t["LOGIC"]["gate_len"] = LearnEntry{"Rapport cyclique de l’impulsion DIV.", "", ""};
    t["LOGIC"]["delay"] = LearnEntry{"Retard de l’impulsion DIV (0-200 ms), dans un anneau d’échantillons.", "", ""};
    t["LOGIC"]["in:clock"] = LearnEntry{"Horloge externe — si elle est branchée, elle remplace l’horloge interne.", "", ""};
    t["LOGIC"]["in:a"] = LearnEntry{"Entrée A de la logique AND/OR/XOR et de la bascule.", "", ""};
    t["LOGIC"]["in:b"] = LearnEntry{"Entrée B de la logique AND/OR/XOR.", "", ""};
    t["LOGIC"]["in:reset"] = LearnEntry{"Remet à zéro le compteur de division et la bascule.", "", ""};
    t["LOGIC"]["out:and"] = LearnEntry{"A AND B, niveau par niveau.", "", ""};
    t["LOGIC"]["out:or"] = LearnEntry{"A OR B.", "", ""};
    t["LOGIC"]["out:xor"] = LearnEntry{"A XOR B.", "", ""};
    t["LOGIC"]["out:div"] = LearnEntry{"Impulsion du diviseur/multiplicateur, avec DELAY et GATE appliqués.", "", ""};
    t["LOGIC"]["out:flip"] = LearnEntry{"Bascule de type T — change d’état à chaque front montant d’A.", "", ""};
    t["TURING"]["rate"] = LearnEntry{"Horloge interne, utilisée seulement si CLK est libre.", "", ""};
    t["TURING"]["length"] = LearnEntry{"Nombre d’étages du registre à décalage — la taille de la boucle qui peut se verrouiller.", "", ""};
    t["TURING"]["lock"] = LearnEntry{"Probabilité que la boucle soit PRÉSERVÉE au lieu de changer à chaque pas — 0 c’est le hasard pur, 1 c’est une boucle verrouillée (elle se répète à l’infini).", "", ""};
    t["TURING"]["mutate"] = LearnEntry{"Quand la boucle change, de combien : près de 0 c’est une petite mutation (du bruit sur l’ancienne valeur), 1 c’est un tirage entièrement nouveau.", "", ""};
    t["TURING"]["range"] = LearnEntry{"Amplitude de la sortie CV, autour d’OFST.", "", ""};
    t["TURING"]["steps"] = LearnEntry{"Quantifie la CV en STEPS paliers — 1 c’est continu.", "", ""};
    t["TURING"]["offset"] = LearnEntry{"Centre de la sortie CV.", "", ""};
    t["TURING"]["in:clock"] = LearnEntry{"Avance le registre d’un pas sur le front montant — présente, elle remplace RATE.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, Fr
inline void lote056() {
    LearnTable& t = learnTableFrMutable();
    t["TURING"]["in:lock_mod"] = LearnEntry{"CV qui s’ajoute à LOCK.", "", ""};
    t["TURING"]["out:cv"] = LearnEntry{"La tête du registre, bipolaire, mise à l’échelle par RANGE/OFST et quantifiée par STEPS.", "", ""};
    t["TURING"]["out:cv2"] = LearnEntry{"Somme pondérée de 4 étages du registre — une deuxième CV corrélée à CV, mais différente (l’« expandeur Volts » du Turing Machine original).", "", ""};
    t["TURING"]["out:pulse"] = LearnEntry{"L’étage de tête en bit (0 ou 1) — un gate issu du même hasard/mémoire (l’« expandeur Pulses »).", "", ""};
    t["SEQUENCE"]["p1"] = LearnEntry{"Hauteur du pas 1 (−1..1, mise à l’échelle par RANGE).", "", ""};
    t["SEQUENCE"]["g1"] = LearnEntry{"Active/désactive le gate du pas 1 — désactivé, le pas joue la hauteur mais reste muet.", "", ""};
    t["SEQUENCE"]["p2"] = LearnEntry{"Hauteur du pas 2.", "", ""};
    t["SEQUENCE"]["g2"] = LearnEntry{"Active/désactive le gate du pas 2.", "", ""};
    t["SEQUENCE"]["p3"] = LearnEntry{"Hauteur du pas 3.", "", ""};
    t["SEQUENCE"]["g3"] = LearnEntry{"Active/désactive le gate du pas 3.", "", ""};
    t["SEQUENCE"]["p4"] = LearnEntry{"Hauteur du pas 4.", "", ""};
    t["SEQUENCE"]["g4"] = LearnEntry{"Active/désactive le gate du pas 4.", "", ""};
    t["SEQUENCE"]["p5"] = LearnEntry{"Hauteur du pas 5.", "", ""};
    t["SEQUENCE"]["g5"] = LearnEntry{"Active/désactive le gate du pas 5.", "", ""};
    t["SEQUENCE"]["p6"] = LearnEntry{"Hauteur du pas 6.", "", ""};
    t["SEQUENCE"]["g6"] = LearnEntry{"Active/désactive le gate du pas 6.", "", ""};
    t["SEQUENCE"]["p7"] = LearnEntry{"Hauteur du pas 7.", "", ""};
    t["SEQUENCE"]["g7"] = LearnEntry{"Active/désactive le gate du pas 7.", "", ""};
    t["SEQUENCE"]["p8"] = LearnEntry{"Hauteur du pas 8.", "", ""};
    t["SEQUENCE"]["g8"] = LearnEntry{"Active/désactive le gate du pas 8.", "", ""};
    t["SEQUENCE"]["length"] = LearnEntry{"Combien des 8 pas entrent dans le motif.", "", ""};
    t["SEQUENCE"]["mode"] = LearnEntry{"Sens de lecture : avant / arrière / ping-pong / aléatoire / brownien.", "", ""};
    t["SEQUENCE"]["rate"] = LearnEntry{"Horloge interne, utilisée seulement si CLK est libre.", "", ""};
    t["SEQUENCE"]["gate_len"] = LearnEntry{"Rapport cyclique du gate de chaque pas (horloge interne) ou fenêtre du gate (horloge externe).", "", ""};
    t["SEQUENCE"]["glide"] = LearnEntry{"Portamento entre la hauteur d’un pas et la suivante.", "", ""};
    t["SEQUENCE"]["range"] = LearnEntry{"Combien d’octaves couvrent les valeurs P1-8.", "", ""};
    t["SEQUENCE"]["in:clock"] = LearnEntry{"Avance d’un pas sur le front montant — présente, elle remplace RATE.", "", ""};
    t["SEQUENCE"]["in:reset"] = LearnEntry{"Retour au pas 0 et redémarre le sens (ping-pong/etc).", "", ""};
    t["SEQUENCE"]["out:pitch"] = LearnEntry{"Hauteur du pas actuel, avec GLIDE appliqué.", "", ""};
    t["SEQUENCE"]["out:gate"] = LearnEntry{"Gate du pas actuel (si son G_N est activé).", "", ""};
    t["SEQUENCE"]["out:eos"] = LearnEntry{"Brève impulsion chaque fois que la séquence revient au pas 0 (fin de cycle).", "", ""};
    t["TRIGSEQ"]["length"] = LearnEntry{"Combien des 16 pas entrent dans le cycle.", "", ""};
    t["TRIGSEQ"]["rate"] = LearnEntry{"Horloge interne, utilisée seulement si CLK est libre.", "", ""};
    t["TRIGSEQ"]["map"] = LearnEntry{"Fait un morphing entre 4 caractères rythmiques : droit (rock/house) / cassé (breakbeat) / swingué (hip-hop) / épars (minimal/dub).", "", "Balayez MAP lentement avec CLK en marche : le groove change de personnalité en temps réel, sans changer de motif de force."};
    t["TRIGSEQ"]["swing"] = LearnEntry{"Retarde les pas impairs.", "", ""};
    t["TRIGSEQ"]["density1"] = LearnEntry{"Seuil de déclenchement de la ligne 1 (grosse caisse) — plus il est haut, plus de pas déclenchent.", "", ""};
    t["TRIGSEQ"]["density2"] = LearnEntry{"Seuil de la ligne 2 (caisse claire).", "", ""};
    t["TRIGSEQ"]["density3"] = LearnEntry{"Seuil de la ligne 3 (charleston).", "", ""};
    t["TRIGSEQ"]["density4"] = LearnEntry{"Seuil de la ligne 4 (perc).", "", ""};
    t["TRIGSEQ"]["chaos"] = LearnEntry{"Probabilité que des notes fantômes apparaissent ou que des déclenchements prévus manquent — cela humanise, ce n’est pas un flip brut.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, Fr
inline void lote057() {
    LearnTable& t = learnTableFrMutable();
    t["TRIGSEQ"]["ratchet"] = LearnEntry{"Probabilité qu’un déclenchement devienne une rafale de répétitions rapides.", "", ""};
    t["TRIGSEQ"]["fill_amt"] = LearnEntry{"De combien FILL pousse les densités vers le haut, temporairement.", "", ""};
    t["TRIGSEQ"]["drift"] = LearnEntry{"Marche lente et bornée dans MAP et dans les densités — le groove évolue tout seul, peu à peu.", "", ""};
    t["TRIGSEQ"]["in:clock"] = LearnEntry{"Avance d’un pas sur le front montant — présente, elle remplace RATE.", "", ""};
    t["TRIGSEQ"]["in:reset"] = LearnEntry{"Retour au pas 0.", "", ""};
    t["TRIGSEQ"]["in:fill"] = LearnEntry{"Gate — un niveau haut pousse les densités vers le haut (FILL_AMT), pour une relance.", "", ""};
    t["TRIGSEQ"]["in:map_cv"] = LearnEntry{"CV qui s’ajoute à MAP.", "", ""};
    t["TRIGSEQ"]["out:t1"] = LearnEntry{"Gate de la ligne 1 (grosse caisse).", "", ""};
    t["TRIGSEQ"]["out:t2"] = LearnEntry{"Gate de la ligne 2 (caisse claire).", "", ""};
    t["TRIGSEQ"]["out:t3"] = LearnEntry{"Gate de la ligne 3 (charleston).", "", ""};
    t["TRIGSEQ"]["out:t4"] = LearnEntry{"Gate de la ligne 4 (perc).", "", ""};
    t["TRIGSEQ"]["out:accent"] = LearnEntry{"Déclenche quand 2 lignes ou plus coïncident sur le même pas.", "", ""};
    t["TRIGSEQ"]["out:any"] = LearnEntry{"OR des 4 lignes — déclenche si n’importe laquelle joue.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, Es
inline void lote058() {
    LearnTable& t = learnTableEsMutable();
    t["CLOCK"]["bpm"] = LearnEntry{"Tempo en pulsaciones por minuto.", "", ""};
    t["CLOCK"]["mult"] = LearnEntry{"Multiplicador de pasos por tiempo (0,25–8) — cuántos pasos de CLOCK caben en un pulso.", "", ""};
    t["CLOCK"]["length"] = LearnEntry{"Nº de pasos de la rejilla euclidiana (para EUC/ACC).", "", ""};
    t["CLOCK"]["fill"] = LearnEntry{"Cuántos de los LENGTH pasos disparan en EUC.", "Distribuidos lo más uniformemente posible (Bresenham, equivalente cíclico de Bjorklund).", "Un FILL bajo (p. ej. 3 de 16) suena disperso; cerca de LENGTH suena casi continuo."};
    t["CLOCK"]["rotate"] = LearnEntry{"Gira el patrón euclidiano — misma densidad, fase distinta.", "", ""};
    t["CLOCK"]["swing"] = LearnEntry{"Retrasa los pasos IMPARES dentro de su propia rodaja de tiempo.", "", ""};
    t["CLOCK"]["drift"] = LearnEntry{"Paseo lento en el tempo efectivo (±~12%).", "drift=0 → determinista.", ""};
    t["CLOCK"]["gate_len"] = LearnEntry{"Fracción de cada paso en que CLOCK se mantiene alto.", "", ""};
    t["CLOCK"]["accent_a"] = LearnEntry{"1.er divisor del acento — ACC dispara cuando el paso es múltiplo de ACC-A (y/o de ACC-B, ver AND).", "", ""};
    t["CLOCK"]["accent_b"] = LearnEntry{"2.º divisor del acento.", "", ""};
    t["CLOCK"]["accent_mode"] = LearnEntry{"AND: el acento exige múltiplo de A Y de B. Apagado: múltiplo de A O de B.", "", "Compare AND encendido/apagado con ACC-A=3, ACC-B=4 — polirritmia \"de regalo\"."};
    t["CLOCK"]["feel"] = LearnEntry{"Agrupamiento del paso: recto / tresillo / quintillo / septillo / nonillo / oncillo / glitch.", "Multiplica MULT por 1/3/5/7/9/11 (cuantizado y nombrado, no hace falta acertar el número de oído); glitch sortea un factor de tiempo por paso (~0,7–1,4×) en vez de multiplicar por un número fijo — el reloj deja de ser regular.", "Compare FEEL=recto y FEEL=tresillo con el mismo MULT: el tresillo suena 3× más rápido, agrupado de tres en tres."};
    t["CLOCK"]["in:ext_clock"] = LearnEntry{"Reloj externo — si está conectado, CLOCK sigue sus flancos de subida en vez del BPM interno.", "", ""};
    t["CLOCK"]["in:reset"] = LearnEntry{"Pone a cero la posición del paso euclidiano.", "", ""};
    t["CLOCK"]["in:bpm_mod"] = LearnEntry{"CV que se suma al BPM.", "", ""};
    t["CLOCK"]["out:clock"] = LearnEntry{"Pulso de paso estable en bpm·mult.", "", ""};
    t["CLOCK"]["out:euclid"] = LearnEntry{"Gate euclidiano (FILL de LENGTH pasos).", "", ""};
    t["CLOCK"]["out:accent"] = LearnEntry{"Acento — AND/OR de ACC-A y ACC-B.", "", ""};
    t["LOGIC"]["rate"] = LearnEntry{"Reloj interno, usado sólo cuando CLK está libre — LOGIC por sí solo se vuelve un generador de ritmo.", "", ""};
    t["LOGIC"]["divide"] = LearnEntry{"Contador módulo-N sobre los flancos de CLK — DIV pulsa 1 vez cada N.", "", ""};
    t["LOGIC"]["multiply"] = LearnEntry{"Mide el período entre flancos de CLK y agenda subtics dentro de él — multiplica la densidad sin necesitar un reloj más rápido de fuera.", "Extrapola el período anterior un poco hacia adelante (estilo Pamela's) — el primer ciclo tras encender aún no tiene período medido.", ""};
    t["LOGIC"]["gate_len"] = LearnEntry{"Duty del pulso DIV.", "", ""};
    t["LOGIC"]["delay"] = LearnEntry{"Retardo del pulso DIV (0-200 ms), en un anillo de muestras.", "", ""};
    t["LOGIC"]["in:clock"] = LearnEntry{"Reloj externo — si está conectado, sustituye al reloj interno.", "", ""};
    t["LOGIC"]["in:a"] = LearnEntry{"Entrada A de la lógica AND/OR/XOR y del biestable.", "", ""};
    t["LOGIC"]["in:b"] = LearnEntry{"Entrada B de la lógica AND/OR/XOR.", "", ""};
    t["LOGIC"]["in:reset"] = LearnEntry{"Pone a cero el contador de división y el biestable.", "", ""};
    t["LOGIC"]["out:and"] = LearnEntry{"A AND B, nivel a nivel.", "", ""};
    t["LOGIC"]["out:or"] = LearnEntry{"A OR B.", "", ""};
    t["LOGIC"]["out:xor"] = LearnEntry{"A XOR B.", "", ""};
    t["LOGIC"]["out:div"] = LearnEntry{"Pulso del divisor/multiplicador, con DELAY y GATE aplicados.", "", ""};
    t["LOGIC"]["out:flip"] = LearnEntry{"Biestable tipo T — alterna estado en cada flanco de subida de A.", "", ""};
    t["TURING"]["rate"] = LearnEntry{"Reloj interno, usado sólo si CLK está libre.", "", ""};
    t["TURING"]["length"] = LearnEntry{"Nº de etapas del registro de desplazamiento — el tamaño del lazo que puede quedar trabado.", "", ""};
    t["TURING"]["lock"] = LearnEntry{"Probabilidad de que el lazo se PRESERVE en vez de cambiar en cada paso — 0 es azar puro, 1 es lazo trabado (se repite para siempre).", "", ""};
    t["TURING"]["mutate"] = LearnEntry{"Cuando el lazo cambia, cuánto: cerca de 0 es una mutación pequeña (ruido sobre el valor antiguo), 1 es un sorteo totalmente nuevo.", "", ""};
    t["TURING"]["range"] = LearnEntry{"Alcance de la salida CV, alrededor de OFST.", "", ""};
    t["TURING"]["steps"] = LearnEntry{"Cuantiza la CV en STEPS escalones — 1 es continuo.", "", ""};
    t["TURING"]["offset"] = LearnEntry{"Centro de la salida CV.", "", ""};
    t["TURING"]["in:clock"] = LearnEntry{"Avanza un paso del registro en el flanco de subida — si está presente, sustituye a RATE.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, Es
inline void lote059() {
    LearnTable& t = learnTableEsMutable();
    t["TURING"]["in:lock_mod"] = LearnEntry{"CV que se suma a LOCK.", "", ""};
    t["TURING"]["out:cv"] = LearnEntry{"El frente del registro, bipolar, escalado por RANGE/OFST y cuantizado por STEPS.", "", ""};
    t["TURING"]["out:cv2"] = LearnEntry{"Suma ponderada de 4 etapas del registro — una segunda CV correlacionada con CV, pero distinta (el \"expansor Volts\" del Turing Machine original).", "", ""};
    t["TURING"]["out:pulse"] = LearnEntry{"La etapa del frente como bit (0 o 1) — un gate derivado del mismo azar/memoria (el \"expansor Pulses\").", "", ""};
    t["SEQUENCE"]["p1"] = LearnEntry{"Altura del paso 1 (−1..1, escalada por RANGE).", "", ""};
    t["SEQUENCE"]["g1"] = LearnEntry{"Activa/desactiva el gate del paso 1 — desactivado, el paso toca la altura pero queda mudo.", "", ""};
    t["SEQUENCE"]["p2"] = LearnEntry{"Altura del paso 2.", "", ""};
    t["SEQUENCE"]["g2"] = LearnEntry{"Activa/desactiva el gate del paso 2.", "", ""};
    t["SEQUENCE"]["p3"] = LearnEntry{"Altura del paso 3.", "", ""};
    t["SEQUENCE"]["g3"] = LearnEntry{"Activa/desactiva el gate del paso 3.", "", ""};
    t["SEQUENCE"]["p4"] = LearnEntry{"Altura del paso 4.", "", ""};
    t["SEQUENCE"]["g4"] = LearnEntry{"Activa/desactiva el gate del paso 4.", "", ""};
    t["SEQUENCE"]["p5"] = LearnEntry{"Altura del paso 5.", "", ""};
    t["SEQUENCE"]["g5"] = LearnEntry{"Activa/desactiva el gate del paso 5.", "", ""};
    t["SEQUENCE"]["p6"] = LearnEntry{"Altura del paso 6.", "", ""};
    t["SEQUENCE"]["g6"] = LearnEntry{"Activa/desactiva el gate del paso 6.", "", ""};
    t["SEQUENCE"]["p7"] = LearnEntry{"Altura del paso 7.", "", ""};
    t["SEQUENCE"]["g7"] = LearnEntry{"Activa/desactiva el gate del paso 7.", "", ""};
    t["SEQUENCE"]["p8"] = LearnEntry{"Altura del paso 8.", "", ""};
    t["SEQUENCE"]["g8"] = LearnEntry{"Activa/desactiva el gate del paso 8.", "", ""};
    t["SEQUENCE"]["length"] = LearnEntry{"Cuántos de los 8 pasos entran en el patrón.", "", ""};
    t["SEQUENCE"]["mode"] = LearnEntry{"Dirección de lectura: adelante / atrás / ping-pong / aleatorio / browniano.", "", ""};
    t["SEQUENCE"]["rate"] = LearnEntry{"Reloj interno, usado sólo si CLK está libre.", "", ""};
    t["SEQUENCE"]["gate_len"] = LearnEntry{"Duty del gate de cada paso (reloj interno) o ventana del gate (reloj externo).", "", ""};
    t["SEQUENCE"]["glide"] = LearnEntry{"Portamento entre la altura de un paso y la siguiente.", "", ""};
    t["SEQUENCE"]["range"] = LearnEntry{"Cuántas octavas cubren los valores P1-8.", "", ""};
    t["SEQUENCE"]["in:clock"] = LearnEntry{"Avanza un paso en el flanco de subida — si está presente, sustituye a RATE.", "", ""};
    t["SEQUENCE"]["in:reset"] = LearnEntry{"Vuelve al paso 0 y reinicia la dirección (ping-pong/etc).", "", ""};
    t["SEQUENCE"]["out:pitch"] = LearnEntry{"Altura del paso actual, con GLIDE aplicado.", "", ""};
    t["SEQUENCE"]["out:gate"] = LearnEntry{"Gate del paso actual (si su G_N está activado).", "", ""};
    t["SEQUENCE"]["out:eos"] = LearnEntry{"Pulso corto cada vez que la secuencia vuelve al paso 0 (fin de ciclo).", "", ""};
    t["TRIGSEQ"]["length"] = LearnEntry{"Cuántos de los 16 pasos entran en el ciclo.", "", ""};
    t["TRIGSEQ"]["rate"] = LearnEntry{"Reloj interno, usado sólo si CLK está libre.", "", ""};
    t["TRIGSEQ"]["map"] = LearnEntry{"Morfa entre 4 caracteres rítmicos: recto (rock/house) / quebrado (breakbeat) / con swing (hip-hop) / disperso (minimal/dub).", "", "Barra MAP despacio con CLK corriendo: el groove cambia de personalidad en tiempo real, sin cambiar de patrón a la fuerza."};
    t["TRIGSEQ"]["swing"] = LearnEntry{"Retrasa los pasos impares.", "", ""};
    t["TRIGSEQ"]["density1"] = LearnEntry{"Umbral de disparo de la línea 1 (bombo) — cuanto más alto, más pasos disparan.", "", ""};
    t["TRIGSEQ"]["density2"] = LearnEntry{"Umbral de la línea 2 (caja).", "", ""};
    t["TRIGSEQ"]["density3"] = LearnEntry{"Umbral de la línea 3 (charles).", "", ""};
    t["TRIGSEQ"]["density4"] = LearnEntry{"Umbral de la línea 4 (perc).", "", ""};
    t["TRIGSEQ"]["chaos"] = LearnEntry{"Probabilidad de que aparezcan notas fantasma o fallen disparos previstos — humaniza, no es un flip crudo.", "", ""};
}

// // ---- familia TIME (93 verbetes) ----, Es
inline void lote060() {
    LearnTable& t = learnTableEsMutable();
    t["TRIGSEQ"]["ratchet"] = LearnEntry{"Probabilidad de que un disparo se vuelva una ráfaga de repeticiones rápidas.", "", ""};
    t["TRIGSEQ"]["fill_amt"] = LearnEntry{"Cuánto empuja FILL las densidades hacia arriba, temporalmente.", "", ""};
    t["TRIGSEQ"]["drift"] = LearnEntry{"Paseo lento y acotado en MAP y en las densidades — el groove evoluciona solo, poco a poco.", "", ""};
    t["TRIGSEQ"]["in:clock"] = LearnEntry{"Avanza un paso en el flanco de subida — si está presente, sustituye a RATE.", "", ""};
    t["TRIGSEQ"]["in:reset"] = LearnEntry{"Vuelve al paso 0.", "", ""};
    t["TRIGSEQ"]["in:fill"] = LearnEntry{"Gate — un nivel alto empuja las densidades hacia arriba (FILL_AMT), para un remate.", "", ""};
    t["TRIGSEQ"]["in:map_cv"] = LearnEntry{"CV que se suma a MAP.", "", ""};
    t["TRIGSEQ"]["out:t1"] = LearnEntry{"Gate de la línea 1 (bombo).", "", ""};
    t["TRIGSEQ"]["out:t2"] = LearnEntry{"Gate de la línea 2 (caja).", "", ""};
    t["TRIGSEQ"]["out:t3"] = LearnEntry{"Gate de la línea 3 (charles).", "", ""};
    t["TRIGSEQ"]["out:t4"] = LearnEntry{"Gate de la línea 4 (perc).", "", ""};
    t["TRIGSEQ"]["out:accent"] = LearnEntry{"Dispara cuando 2 o más líneas coinciden en el mismo paso.", "", ""};
    t["TRIGSEQ"]["out:any"] = LearnEntry{"OR de las 4 líneas — dispara si toca cualquiera.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote061() {
    LearnTable& t = learnTableEnMutable();
    t["FILTER"]["cutoff"] = LearnEntry{"Cutoff frequency — above it, the sound is attenuated.", "A subtractive filter takes energy away above (or near) the cutoff; below it the signal passes almost unchanged.", "Turn it slowly and hear the timbre darken. Then connect ENVELOPE.env to FC — the cutoff opens on its own at every note."};
    t["FILTER"]["resonance"] = LearnEntry{"Lifts the frequencies near the cutoff.", "High resonance pushes the filter close to self-oscillation — it starts to sound almost like an oscillator.", "Raise RESO close to maximum with CUT on a low note: the filter starts singing on its own, even with no input."};
    t["FILTER"]["spread"] = LearnEntry{"Spreads the 3 outputs (low/center/high) across different frequencies.", "They are 3 \"sibling\" filters on the same base, moved apart by SPRD — it gives a multimode body without needing 3 modules.", "Compare the ALL output with SPRD=0 (a single filter) and SPRD=1 (three well separated)."};
    t["FILTER"]["drive"] = LearnEntry{"Input gain — it pushes the signal into gentle saturation.", "It saturates BEFORE the filter: bass that comes in saturated changes what is left to filter.", "Raise DRIVE with a low CUT: the bass fattens before it is cut."};
    t["FILTER"]["in:in"] = LearnEntry{"Audio input to filter.", "", ""};
    t["FILTER"]["in:cutoff_mod"] = LearnEntry{"CV (1 V/oct) that ADDS to the CUT knob.", "The cable modulates the cutoff on top of the knob's value — turning CUT still works with the cable plugged in (an additive engine).", ""};
    t["FILTER"]["in:res_mod"] = LearnEntry{"CV that adds to RESO.", "", ""};
    t["FILTER"]["in:spread_mod"] = LearnEntry{"CV that adds to SPRD.", "", ""};
    t["FILTER"]["out:low"] = LearnEntry{"Isolated bass output (low-pass).", "", ""};
    t["FILTER"]["out:center"] = LearnEntry{"Central resonant output (band-pass).", "", ""};
    t["FILTER"]["out:high"] = LearnEntry{"Isolated treble output (high-pass).", "", ""};
    t["FILTER"]["out:all"] = LearnEntry{"The sum of the 3 outputs — the one most used to leave the filter.", "", ""};
    t["FORMANT"]["vowel"] = LearnEntry{"Position in the vowel sequence A → E → I → O → U. Each vowel is a set of 5 formants (spectral peaks); the knob interpolates between the neighbours.", "Source-filter theory (Fant): the voice is a source × the vocal tract's filter; the vowel is where the 5 formants are. Phonetic data from a bass voice.", "Patch SEQUENCE → VOW: a melody of vowels over a drone."};
    t["FORMANT"]["shift"] = LearnEntry{"Scales ALL the formant frequencies (2^(shift·1.5), ≈ 0.35× to 2.8×) — the length of the vocal tract: down = a big/low voice, up = a small/high voice.", "It is the formant shift — it changes the voice's timbre without changing the source's pitch.", ""};
    t["FORMANT"]["res"] = LearnEntry{"Narrows the 5 bands (width ÷ (1 + res·8)). 0 = a subtle colouration; 1 = bands that sing/whistle.", "Q = frequency ÷ bandwidth. With res high and noise at the input, each vowel becomes 5 sine tones.", "ENVELOPE → RES: the voice 'tightens' on the attack and relaxes."};
    t["FORMANT"]["mix"] = LearnEntry{"Dry ↔ resonated. 0 = straight through.", "", ""};
    t["FORMANT"]["drift"] = LearnEntry{"Each formant gets a slow, independent wobble (±drift·3 %) — the voice breathes. Deterministic (sines, no RNG). 0 = static.", "", ""};
    t["FORMANT"]["vocoder"] = LearnEntry{"Blends towards VOCODER mode: the GAINS of the 5 bands start following the energy of the MODULATOR (the MOD jack) at each formant frequency, instead of the vowel table. 0 = classic FORMANT; 1 = a 5-band vocoder.", "Homer Dudley's vocoder (1938): (modulator → a bank of per-band envelope followers) × (carrier → a filter bank). Here the 5 formant bands are the vocoder's bands — coarse but vocalic. With no MOD patched, it has no effect.", "Speech into MOD, a rich OSC/PAD into IN, VOCODER=1: the pad 'speaks'. VOWEL chooses WHICH 5 frequencies get vocoded."};
    t["FORMANT"]["in:in"] = LearnEntry{"The CARRIER — what is going to be shaped (a saw OSC, a pad, NOISE). In vocoder mode it is the 'synthetic' voice that speaks.", "", ""};
    t["FORMANT"]["in:vowel"] = LearnEntry{"CV added to VOWEL (an LFO, a SEQUENCE, an envelope…).", "", ""};
    t["FORMANT"]["in:shift"] = LearnEntry{"CV added to SHIFT.", "", ""};
    t["FORMANT"]["in:mod"] = LearnEntry{"The vocoder's MODULATOR — the sound whose spectral envelope will control the 5 bands (a voice, a DRUM, a recording). It only has an effect with VOCODER > 0.", "", ""};
    t["FORMANT"]["out:out"] = LearnEntry{"Dry + the 5 bands, mixed by MIX, with a gentle limiter.", "", ""};
    t["VOCODER"]["bands"] = LearnEntry{"How many frequency bands (4–20). Few = a coarse 'robot'; many (16–20) = intelligible speech.", "Homer Dudley's vocoder (1938): the MODULATOR's per-band energy controls the gain of the same band on the CARRIER. `FORMANT` does the same with 5 vowel bands; this is the dedicated, wide-band vocoder.", "A voice into MOD, a pad/saw into CAR, BANDS=16: the pad speaks. BANDS=6 = the vocoder of the 70s."};
    t["VOCODER"]["shift"] = LearnEntry{"Shifts the SYNTHESIS frequencies relative to the analysis (2^(shift·1.2)) — a formant shift: up = a small voice, down = a big voice, without changing the speech.", "", "LFO → nothing (it is not an input); move it by hand for a voice that 'grows' across the phrase."};
    t["VOCODER"]["sibilance"] = LearnEntry{"How much of the modulator's TREBLE (> ~3.5 kHz) passes STRAIGHT through — the fricatives (s, f, sh) that band analysis does not catch. 0 = a lisp; high = crisp speech.", "", ""};
    t["VOCODER"]["attack"] = LearnEntry{"Attack of the envelope followers (1–60 ms). Short = the consonants cut dry; long = everything softens.", "", ""};
    t["VOCODER"]["release"] = LearnEntry{"Release (20–600 ms). Short = staccato/intelligible; long = the syllables blur into one another (a spoken pad).", "", ""};
    t["VOCODER"]["mix"] = LearnEntry{"Dry carrier ↔ vocoded. 0 = bypass.", "", ""};
    t["VOCODER"]["freeze"] = LearnEntry{"Freezes the bands' envelopes — the carrier stays 'speaking the last syllable' forever. Remove the MOD after freezing and the pad holds.", "", ""};
    t["VOCODER"]["in:carrier"] = LearnEntry{"The CARRIER — what is going to 'speak' (a rich saw, a pad, a chord, noise). Left free → an internal saw tunable by PIT.", "", ""};
    t["VOCODER"]["in:mod"] = LearnEntry{"The MODULATOR — the voice/speech (or a DRUM, or any rhythmic sound) whose spectral envelope shapes the carrier.", "", ""};
    t["VOCODER"]["in:pitch"] = LearnEntry{"1 V/oct CV for the internal saw (only when CAR is free).", "", ""};
    t["VOCODER"]["out:out"] = LearnEntry{"The carrier shaped by the modulator's bands + sibilance, with softclip.", "", ""};
    t["RESONATOR"]["freq"] = LearnEntry{"Fundamental of the mode bank (20–5000 Hz, +1 V/oct CV). The partials are multiples of it (stretched by STRC).", "", ""};
    t["RESONATOR"]["structure"] = LearnEntry{"The partials' ratios: 0 exactly harmonic (1, 2, 3…), up to 1 stretched/inharmonic (k·√(1+B·k²) — the stiffness of a bar/bell/thick string).", "The same stretching formula as ADDITIVE.stretch.", ""};
    t["RESONATOR"]["partials"] = LearnEntry{"How many modes in the bank (1–24). 1 = almost a very resonant BP FILTER.", "", ""};
    t["RESONATOR"]["decay"] = LearnEntry{"Ring time (the resonators' Q): short = a pluck, long = a bow/drone. It never self-oscillates (poles < 1).", "", ""};
    t["RESONATOR"]["damp"] = LearnEntry{"Damping of the TREBLE in the ring — the high partials decay before the low ones (a real string: bright attack, dark tail).", "", ""};
    t["RESONATOR"]["tilt"] = LearnEntry{"Spectral tilt of the amplitudes: <0 strong bass (the LOW output dominates), >0 strong treble (HIGH dominates), 0 flat. **Sweeping TILT crosses LOW↔HIGH** — the relation between the outputs is the process (Three Sisters).", "", "RESONATOR.low → MIXER and .high → SWIRL; sweep TILT and hear the energy migrate between the destinations."};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote062() {
    LearnTable& t = learnTableEnMutable();
    t["RESONATOR"]["position"] = LearnEntry{"Where the excitation 'hits' — a comb over the input that zeroes some partials (the pluck point of a string; 0.5 = no even harmonics).", "", ""};
    t["RESONATOR"]["mix"] = LearnEntry{"Dry (the raw excitation) ↔ resonated. 0 = exact bypass.", "", ""};
    t["RESONATOR"]["in:in"] = LearnEntry{"The EXCITATION — hit it with whatever you like (a DRUM, NOISE, a voice); the sound's attack becomes a mallet. Left free → an internal noise of −36 dB bows the bank (an autonomous mode — the singing of a glass).", "", ""};
    t["RESONATOR"]["in:strike"] = LearnEntry{"Built-in exciter: each rising edge injects a burst of noise of ~3 ms (a mallet). TRIGSEQ → STRK = the bank plays a rhythm.", "", ""};
    t["RESONATOR"]["in:freq_mod"] = LearnEntry{"1 V/oct CV added to FREQ.", "", ""};
    t["RESONATOR"]["out:low"] = LearnEntry{"Sum of the lowest 1/3 of the partials (with MIX).", "", ""};
    t["RESONATOR"]["out:mid"] = LearnEntry{"The middle 1/3.", "", ""};
    t["RESONATOR"]["out:high"] = LearnEntry{"The top 1/3 — it crosses with LOW when you sweep TILT.", "", ""};
    t["WASP"]["cutoff"] = LearnEntry{"Cutoff frequency.", "", ""};
    t["WASP"]["resonance"] = LearnEntry{"Resonance — near 1 the filter self-oscillates, more \"reedy\" than the ordinary FILTER.", "", ""};
    t["WASP"]["mode"] = LearnEntry{"LP ↔ BP ↔ HP.", "", ""};
    t["WASP"]["drive"] = LearnEntry{"Input gain — it pushes the signal into the clipper BEFORE the filter.", "", ""};
    t["WASP"]["grit"] = LearnEntry{"Knee of the clipper in the loop — the more GRIT, the earlier and harder it clips.", "Studied from the EDP Wasp (1978): a CMOS 4069 inverter used as gain inside a non-linear Sallen-Key.", ""};
    t["WASP"]["bias"] = LearnEntry{"Asymmetric ceiling — it adds even harmonics (more \"buzz\") and blocks DC.", "", ""};
    t["WASP"]["drift"] = LearnEntry{"Slow, correlated walk in the cutoff/resonance.", "", ""};
    t["WASP"]["in:in"] = LearnEntry{"Audio input.", "", ""};
    t["WASP"]["in:cutoff_mod"] = LearnEntry{"CV that adds to CUT.", "", ""};
    t["WASP"]["in:res_mod"] = LearnEntry{"CV that adds to RESO.", "", ""};
    t["WASP"]["out:out"] = LearnEntry{"Filtered/clipped output.", "", ""};
    t["LPG"]["mode"] = LearnEntry{"Filter↔VCA crossfade — 0 filter only, 1 VCA only, 0.5 both fully active (the classic LPG, it closes completely when the envelope falls to 0).", "", ""};
    t["LPG"]["response"] = LearnEntry{"Time of the post-strike tail (~30 ms to 2.5 s) — the \"memory\" of the simulated LDR.", "It rises fast (~2 ms) always; it falls slowly and brakes near 0 — an asymmetric vactrol response, not an ordinary symmetric envelope.", ""};
    t["LPG"]["offset"] = LearnEntry{"Resting opening — how far the LPG stays open even with no strike.", "", ""};
    t["LPG"]["resonance"] = LearnEntry{"Resonance of the 2-pole filter.", "", ""};
    t["LPG"]["bounce"] = LearnEntry{"Post-strike overshoot — a damped sinusoid adds to the envelope right after the STRIKE, simulating the vactrol's \"bounce\".", "", ""};
    t["LPG"]["drift"] = LearnEntry{"Slow, correlated walk in the response tail.", "", ""};
    t["LPG"]["in:in"] = LearnEntry{"Audio input to strike.", "", ""};
    t["LPG"]["in:strike"] = LearnEntry{"Trigger — it opens the envelope on the rising edge, the \"strike\".", "", ""};
    t["LPG"]["in:cv"] = LearnEntry{"CV that adds to STRIKE — it opens the LPG from outside, with no trigger.", "", ""};
    t["LPG"]["out:out"] = LearnEntry{"Audio × the vactrol envelope — the plucky west-coast timbre.", "", ""};
    t["VCA"]["level1"] = LearnEntry{"Manual gain of channel 1.", "gain = LVL1 + CV1_AMOUNT · cv1 — the knob stays alive with CV connected (a sum by PORT, not by connectToParameter).", ""};
    t["VCA"]["cv1_amount"] = LearnEntry{"Attenuverter of the CV1 input (−1..1) — it adds to LVL1.", "", ""};
    t["VCA"]["response1"] = LearnEntry{"0 = linear (good for summing CV), 1 = exponential (\"dB-linear\", good for audio volume).", "final_gain = gain^(1+3·resp).", ""};
    t["VCA"]["in:in1"] = LearnEntry{"Audio or CV input of channel 1.", "", ""};
    t["VCA"]["in:cv1"] = LearnEntry{"CV controlling the gain of channel 1.", "", ""};
    t["VCA"]["out:out1"] = LearnEntry{"Output of channel 1.", "", ""};
    t["VCA"]["level2"] = LearnEntry{"Manual gain of channel 2 (the same as channel 1).", "", ""};
    t["VCA"]["cv2_amount"] = LearnEntry{"Attenuverter of the CV2 input (−1..1) — it adds to LVL2.", "", ""};
    t["VCA"]["response2"] = LearnEntry{"The same as RSP1, for channel 2.", "", ""};
    t["VCA"]["in:in2"] = LearnEntry{"Audio or CV input of channel 2.", "", ""};
    t["VCA"]["in:cv2"] = LearnEntry{"CV controlling the gain of channel 2.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote063() {
    LearnTable& t = learnTableEnMutable();
    t["VCA"]["out:out2"] = LearnEntry{"Output of channel 2.", "", ""};
    t["VCA"]["saturation"] = LearnEntry{"The colour of the differential pair (OTA): saturates the INPUT before the gain, so the character does not depend on the volume. 0 = the usual clean VCA; 1 = well saturated (antialiased).", "", ""};
    t["VCA"]["drift"] = LearnEntry{"Slow, correlated oscillation in both gains (±~3% at most) — \"the VCA breathes\".", "", ""};
    t["VCA"]["out:sum"] = LearnEntry{"out1 + out2, with a soft ceiling — a free 2-channel mini-mixer.", "", ""};
    t["VCA4"]["level1"] = LearnEntry{"Manual gain of channel 1 (the knob that CV1 adds to — modulation by PORT, the knob stays alive).", "A bank of 4 VCAs + a mixer — Mutable Veils / Intellijel Quad VCA. The `VCA` (#20) is dual; this is the bank for a big patch.", ""};
    t["VCA4"]["cv1_amt"] = LearnEntry{"Attenuverter of CV1 (−1..1) — it adds to LVL1. Negative INVERTS the CV's action.", "", ""};
    t["VCA4"]["in:in1"] = LearnEntry{"Audio (or CV) of channel 1.", "", ""};
    t["VCA4"]["in:cv1"] = LearnEntry{"CV of the gain of channel 1.", "", ""};
    t["VCA4"]["out:out1"] = LearnEntry{"Output of channel 1.", "", ""};
    t["VCA4"]["level2"] = LearnEntry{"Manual gain of channel 2.", "", ""};
    t["VCA4"]["cv2_amt"] = LearnEntry{"Attenuverter of CV2.", "", ""};
    t["VCA4"]["in:in2"] = LearnEntry{"Audio of channel 2.", "", ""};
    t["VCA4"]["in:cv2"] = LearnEntry{"CV of the gain of channel 2.", "", ""};
    t["VCA4"]["out:out2"] = LearnEntry{"Output of channel 2.", "", ""};
    t["VCA4"]["level3"] = LearnEntry{"Manual gain of channel 3.", "", ""};
    t["VCA4"]["cv3_amt"] = LearnEntry{"Attenuverter of CV3.", "", ""};
    t["VCA4"]["in:in3"] = LearnEntry{"Audio of channel 3.", "", ""};
    t["VCA4"]["in:cv3"] = LearnEntry{"CV of the gain of channel 3.", "", ""};
    t["VCA4"]["out:out3"] = LearnEntry{"Output of channel 3.", "", ""};
    t["VCA4"]["level4"] = LearnEntry{"Manual gain of channel 4.", "", ""};
    t["VCA4"]["cv4_amt"] = LearnEntry{"Attenuverter of CV4.", "", ""};
    t["VCA4"]["in:in4"] = LearnEntry{"Audio of channel 4.", "", ""};
    t["VCA4"]["in:cv4"] = LearnEntry{"CV of the gain of channel 4.", "", ""};
    t["VCA4"]["out:out4"] = LearnEntry{"Output of channel 4.", "", ""};
    t["VCA4"]["curve"] = LearnEntry{"SHARED: 0 = linear (good for summing CV), 1 = exponential (dB-linear, good for perceived audio volume). `gain^(1+3·curve)`.", "", ""};
    t["VCA4"]["mix_gain"] = LearnEntry{"Gain of the MIX output (0–2×) — the sum of the 4 channels with a soft ceiling. A free 4-channel mixer.", "", ""};
    t["VCA4"]["drift"] = LearnEntry{"Slow, SEEDED oscillation in the 4 gains (±~3 %) — the bank breathes. Deterministic. 0 = static.", "", ""};
    t["VCA4"]["out:mix"] = LearnEntry{"Sum of the 4 channels × MIXG, with a soft ceiling.", "", ""};
    t["VCA4"]["in:chain"] = LearnEntry{"CHAIN: audio added to the mix before MIXG.", "Chains two VCA4s: the MIX of one into the CHAIN of the other gives 8 channels on one output.", ""};
    t["VCA4"]["in:mixcv"] = LearnEntry{"MXCV: CV of the mix gain — when patched, MIXG is multiplied by the CV (0..1).", "An ENVELOPE or LFO here fades all 4 channels at once.", ""};
    t["DYNAMICS"]["thresh"] = LearnEntry{"Threshold: above it (compressor) the sound is turned down; below it (gate) the sound is shut. −48 to 0 dB; the THR CV adds ±24 dB.", "The detector compares the level it hears with the threshold, in dB — the compressor's static curve (Giannoulis, Massberg and Reiss, 2012).", ""};
    t["DYNAMICS"]["ratio"] = LearnEntry{"How much it turns down: 4 = every 4 dB above the threshold become 1. At maximum (20) it becomes a limiter: nothing passes the threshold. In GATE, how much it shuts below it.", "", ""};
    t["DYNAMICS"]["attack"] = LearnEntry{"How fast it starts turning down once the sound passes the threshold (0.1–200 ms). Fast cuts the hit; slow lets the attack through and compresses the body.", "", "Attack ~20 ms on a DRUM: the hit gets through and the tail is held — more 'punch'."};
    t["DYNAMICS"]["release"] = LearnEntry{"How fast it lets go afterwards (5 ms–2 s). Too short makes the sound 'pump'; long holds the reduction between notes.", "", ""};
    t["DYNAMICS"]["knee"] = LearnEntry{"Knee: 0 = compression starts all at once at the threshold; up to 12 dB = it starts gradually before it, more transparent.", "", ""};
    t["DYNAMICS"]["makeup"] = LearnEntry{"Make-up gain after compression (0–24 dB): gives back the level it took.", "", ""};
    t["DYNAMICS"]["side_mix"] = LearnEntry{"What the detector HEARS: 0 = the input itself; 1 = SIDE (any cable). In between, a mix. With no SIDE patched it always hears the input.", "This is how one sound ducks another: the kick in SIDE, the pad in IN.", "DRUM → SIDE, a CHORD → IN, SIDE = 1: the chord breathes with the kick."};
    t["DYNAMICS"]["detect"] = LearnEntry{"RMS on: the detector hears the average energy (~10 ms) — it reacts to the body of the sound, more musical. Off: the peak — it reacts to every hit.", "", ""};
    t["DYNAMICS"]["mode"] = LearnEntry{"GATE on: it becomes a noise gate (downward expander) — it shuts what stays below the threshold. Off: compressor.", "", ""};
    t["DYNAMICS"]["breath"] = LearnEntry{"Rasgo deviation: the release follows the interval between the hits it hears — the compression breathes with the tempo of the music. 0 = fixed release.", "It measures the time from one hit to the next and moves the release towards ~60 % of that interval, in proportion to BRTH.", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote064() {
    LearnTable& t = learnTableEnMutable();
    t["DYNAMICS"]["drift"] = LearnEntry{"Rasgo deviation: at each hit, attack and release vary a little (up to an octave of time) by SEEDED chance — the pumping is never mechanical. 0 = fixed. Deterministic.", "", ""};
    t["DYNAMICS"]["in:in"] = LearnEntry{"The sound to compress (mono or stereo — the channels are detected together). With no cable the module stays silent, like the VCA.", "", ""};
    t["DYNAMICS"]["in:side"] = LearnEntry{"Sidechain: any signal the detector should hear (with SIDE near 1). With no IN and a SIDE, the ENV and GR outputs keep moving — the module becomes a modulation generator.", "", ""};
    t["DYNAMICS"]["in:thr"] = LearnEntry{"CV added to the threshold: −1..+1 = −24..+24 dB.", "", ""};
    t["DYNAMICS"]["out:out"] = LearnEntry{"The input, compressed (or shut by the gate), with GAIN.", "", ""};
    t["DYNAMICS"]["out:env"] = LearnEntry{"The level the detector hears, as a 0–1 control signal (−60..0 dB), with the same ATK/REL ballistics. An envelope follower.", "", "ENV → CUT of a FILTER: the filter opens with the strength of what the detector hears."};
    t["DYNAMICS"]["out:gr"] = LearnEntry{"How much it is turning down right now, as a 0–1 signal (0..24 dB of reduction). Rasgo deviation: the compression becomes modulation.", "", "GR → an inverted VCA on another sound: one rises when the other is compressed."};
    t["ARP"]["chord"] = LearnEntry{"The chord to arpeggiate — CHORD's 10 shapes: unison, octaves, fifth, major, minor, sus4, maj7, min7, dim, add9. The CHD CV adds.", "", ""};
    t["ARP"]["inversion"] = LearnEntry{"Inversion (0–3): the lowest notes go up an octave — the same chord with another note at the bottom.", "", ""};
    t["ARP"]["octaves"] = LearnEntry{"How many octaves the arpeggio spans (1–4).", "", ""};
    t["ARP"]["mode"] = LearnEntry{"The path through the notes: 0 up, 1 down, 2 up-down, 3 up-down repeating the ends, 4 random, 5 shuffle (each cycle a permutation), 6 diverge (from the centre outwards), 7 converge (from the outside in).", "Random and shuffle are SEEDED: the same patch plays the same sequence. Diverge/converge is a Rasgo deviation.", ""};
    t["ARP"]["skip"] = LearnEntry{"Rasgo deviation: chance of a rest on each step (0–1) — the arpeggio breathes. Seeded: deterministic.", "", "SKIP ~0.3 with shuffle mode: a line that sounds improvised."};
    t["ARP"]["rate"] = LearnEntry{"Speed of the internal clock (0.01–40 Hz), used when CLK is free — the ARP plays on load.", "", ""};
    t["ARP"]["gate_len"] = LearnEntry{"Length of each note, as a fraction of the step (5–95 %).", "", ""};
    t["ARP"]["in:clock"] = LearnEntry{"External clock: one note per pulse. Free → the internal clock (RATE).", "", "CLOCK.euclid → CLK: the arpeggio in a Euclidean rhythm."};
    t["ARP"]["in:reset"] = LearnEntry{"Goes back to the start of the cycle on the next step.", "", ""};
    t["ARP"]["in:root"] = LearnEntry{"The root in 1 V/oct. It takes HARMONY's ROOT output directly: the arpeggio follows the progression (Rasgo deviation).", "", "HARMONY.root → ROOT, HARMONY.advance ← a slow CLOCK: an arpeggiated progression."};
    t["ARP"]["in:chord_cv"] = LearnEntry{"CV added to CHORD: every 1/9 changes shape.", "", ""};
    t["ARP"]["out:pitch"] = LearnEntry{"The current note in 1 V/oct. Patch it into the PITCH of an OSC, WAVETABLE, STRING…", "", ""};
    t["ARP"]["out:gate"] = LearnEntry{"Each note's gate (nothing on steps skipped by SKIP). Patch it into an ENVELOPE or a voice's TRIG.", "", ""};
    t["ARP"]["out:eos"] = LearnEntry{"A pulse at the start of each arpeggio cycle.", "", "EOS → HARMONY's ADVANCE: the chord changes at every turn of the arpeggio."};
    t["MOUSSE"]["stiff"] = LearnEntry{"The foam's stiffness: soft (sinks a lot) ↔ hard (sinks little).", "", ""};
    t["MOUSSE"]["visc"] = LearnEntry{"Viscosity: the time of the slow part (0.05–8 s) — how long the fluid takes to flow.", "", ""};
    t["MOUSSE"]["slow"] = LearnEntry{"How much of the deformation is slow (fluid) and how much instant (spring): 0 = rubber, 1 = memory foam.", "", ""};
    t["MOUSSE"]["recover"] = LearnEntry{"How many times slower it returns than it sinks (1–8).", "", ""};
    t["MOUSSE"]["force"] = LearnEntry{"The force of each hit (HIT or the autonomous taps).", "", ""};
    t["MOUSSE"]["fatigue"] = LearnEntry{"Rasgo deviation: each hit softens the foam a little, which hardens again in ~6 s — repeated hits sink deeper and deeper.", "", ""};
    t["MOUSSE"]["rate"] = LearnEntry{"With HIT free, the foam is tapped by itself at this rate (0.05–4 Hz), with the force varying by seeded chance.", "", ""};
    t["MOUSSE"]["in:hit"] = LearnEntry{"Each trigger is a push that decays in ~80 ms.", "", ""};
    t["MOUSSE"]["in:press"] = LearnEntry{"Continuous pressure (0–1): a finger resting on the foam.", "", ""};
    t["MOUSSE"]["out:depth"] = LearnEntry{"How far the foam is pressed in (0–1): a soft envelope.", "", ""};
    t["MOUSSE"]["out:speed"] = LearnEntry{"The speed of the deformation (0–1): high at the hit, low on the slow return.", "", ""};
    t["MOUSSE"]["out:rest"] = LearnEntry{"Gate on while the foam is at rest.", "", ""};
    t["PENDULUM"]["energy"] = LearnEntry{"The launch energy: from a gentle swing (regular) to upside down (chaos, the lower arm loops over).", "", ""};
    t["PENDULUM"]["ratio"] = LearnEntry{"The length of the lower arm relative to the upper (0.3–2).", "", ""};
    t["PENDULUM"]["mass"] = LearnEntry{"The lower mass relative to the upper (0.2–3).", "", ""};
    t["PENDULUM"]["speed"] = LearnEntry{"The time scale: 1 = a 1 m pendulum on Earth (~2 s per swing).", "", ""};
    t["PENDULUM"]["damp"] = LearnEntry{"Friction: drains the energy little by little.", "", ""};
    t["PENDULUM"]["auto"] = LearnEntry{"Rasgo deviation: when the energy falls to a fifth, a seeded push brings the motion back — the pendulum never stops.", "", ""};
    t["PENDULUM"]["in:kick"] = LearnEntry{"Each trigger pushes the lower arm: more energy, more chaos.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote065() {
    LearnTable& t = learnTableEnMutable();
    t["PENDULUM"]["in:speed_cv"] = LearnEntry{"CV on speed: each +1 doubles it.", "", ""};
    t["PENDULUM"]["out:x1"] = LearnEntry{"Horizontal position of the upper tip (−1..1).", "", ""};
    t["PENDULUM"]["out:y1"] = LearnEntry{"Vertical position of the upper tip (−1..1).", "", ""};
    t["PENDULUM"]["out:x2"] = LearnEntry{"Horizontal position of the lower tip (−1..1) — the most chaotic.", "", ""};
    t["PENDULUM"]["out:y2"] = LearnEntry{"Vertical position of the lower tip (−1..1).", "", ""};
    t["PENDULUM"]["out:cross"] = LearnEntry{"A pulse when the lower tip passes the middle: the rhythm of the swing.", "", ""};
    t["PENDULUM"]["out:flip"] = LearnEntry{"A pulse when the lower arm loops over the top: the sign of chaos.", "", ""};
    t["PRISM"]["disp"] = LearnEntry{"Dispersion: how much the slowest colour is delayed (0–400 ms).", "", ""};
    t["PRISM"]["curve"] = LearnEntry{"Which colour travels slowest: +1 the highs (like glass), −1 the lows (anomalous dispersion, Rasgo deviation), 0 all equal.", "", ""};
    t["PRISM"]["spread"] = LearnEntry{"The stereo fan: lows to the left, highs to the right — the rainbow in space.", "", ""};
    t["PRISM"]["feedback"] = LearnEntry{"Rasgo deviation: each colour goes back into the prism — echoes that split into colours at every turn.", "", ""};
    t["PRISM"]["mix"] = LearnEntry{"Dry (0) ↔ wet (1) at the OUT output.", "", ""};
    t["PRISM"]["in:in"] = LearnEntry{"The sound to split (mono or stereo, summed).", "", ""};
    t["PRISM"]["in:disp_cv"] = LearnEntry{"CV on dispersion (±200 ms per volt).", "", ""};
    t["PRISM"]["out:out"] = LearnEntry{"The dry/wet mix (MIX), with the stereo fan.", "", ""};
    t["PRISM"]["out:wet"] = LearnEntry{"Only the colours, without the dry signal.", "", ""};
    t["CELL"]["rule"] = LearnEntry{"The automaton rule (0–255, Wolfram): how each cell is born from its neighbourhood. 30 and 110 are chaotic; 90 draws triangles; 184 moves like traffic.", "", ""};
    t["CELL"]["cells"] = LearnEntry{"How many cells the row has (8–24). The row is circular: the last is a neighbour of the first.", "", ""};
    t["CELL"]["head"] = LearnEntry{"Where the head reads the row: the cell under it gives the gate; the next three choose the note.", "", ""};
    t["CELL"]["rate"] = LearnEntry{"Speed of the internal clock (0.05–30 Hz), used when CLK is free — one generation per pulse. CELL plays on load.", "", ""};
    t["CELL"]["mutate"] = LearnEntry{"Rasgo deviation: chance, at each generation, of flipping one cell (seeded). The rule never fully freezes.", "", ""};
    t["CELL"]["range"] = LearnEntry{"Extra octaves (0–2): each comes in when the next cell is alive. 0 = only the pentatonic's 8 degrees.", "", ""};
    t["CELL"]["gate_len"] = LearnEntry{"Length of each gate, as a fraction of the step (5–95 %).", "", ""};
    t["CELL"]["in:clock"] = LearnEntry{"External clock: one generation per pulse. Free → the internal clock (RATE).", "", ""};
    t["CELL"]["in:reset"] = LearnEntry{"Draws a new row (seeded) and starts again.", "", ""};
    t["CELL"]["in:rule_cv"] = LearnEntry{"CV added to the rule: 0–1 sweeps the 256 rules.", "", ""};
    t["CELL"]["out:pitch"] = LearnEntry{"The note in 1 V/oct: the three cells after the head, read as a binary number, choose a degree of the major pentatonic.", "", ""};
    t["CELL"]["out:gate"] = LearnEntry{"Gate when the cell under the head is alive.", "", ""};
    t["CELL"]["out:density"] = LearnEntry{"The fraction of live cells (0–1): a CV that follows the life of the row.", "", ""};
    t["CELL"]["out:eos"] = LearnEntry{"A pulse when the row dies or stops and is reborn by itself.", "", ""};
    t["MARKOV"]["temp"] = LearnEntry{"Rasgo deviation: the temperature of the draw. 0 = always the most likely transition (repeats what it learned); 1 = the learned probabilities; 2 = nearly uniform (invents).", "", ""};
    t["MARKOV"]["memory"] = LearnEntry{"How much it remembers: 1 = never forgets; near 0 = old transitions fade and the chain follows what is playing now.", "", ""};
    t["MARKOV"]["octave"] = LearnEntry{"Transposes the output by octaves (−2..+2).", "", ""};
    t["MARKOV"]["rate"] = LearnEntry{"Speed of the internal clock (0.05–30 Hz), when CLK is free. MARKOV plays on load, on a pentatonic walk.", "", ""};
    t["MARKOV"]["gate_len"] = LearnEntry{"Length of each note, as a fraction of the step (5–95 %).", "", ""};
    t["MARKOV"]["learn"] = LearnEntry{"On: learns what arrives at LRN.P/LRN.G. Off: freezes what it learned and only improvises.", "", ""};
    t["MARKOV"]["in:clock"] = LearnEntry{"External clock: one note per pulse. Free → the internal clock (RATE).", "", ""};
    t["MARKOV"]["in:learn_pitch"] = LearnEntry{"The pitch to learn, in 1 V/oct (only the pitch class counts: 12 notes).", "", ""};
    t["MARKOV"]["in:learn_gate"] = LearnEntry{"Each gate here reads LRN.P and counts a transition from the previous note to this one.", "", ""};
    t["MARKOV"]["in:reset"] = LearnEntry{"Forgets everything and goes back to the pentatonic walk.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote066() {
    LearnTable& t = learnTableEnMutable();
    t["MARKOV"]["out:pitch"] = LearnEntry{"The improvised note in 1 V/oct, in the octave of the last learned note.", "", ""};
    t["MARKOV"]["out:gate"] = LearnEntry{"The gate of each improvised note.", "", ""};
    t["MARKOV"]["out:surprise"] = LearnEntry{"Rasgo deviation: how unlikely the played note was (0 = the expected one, 1 = the rarest). A CV to move the rest of the patch.", "", ""};
    t["COHERENCE"]["window"] = LearnEntry{"How many notes COHERENCE remembers to measure the order (4–32).", "", ""};
    t["COHERENCE"]["threshold"] = LearnEntry{"From what order the line counts as too predictable (0–1). Above it, pressure rises.", "", ""};
    t["COHERENCE"]["patience"] = LearnEntry{"How many predictable notes in a row before it breaks (1–16). Pressure rises 1/PAC per note; an unpredictable note halves it.", "", ""};
    t["COHERENCE"]["scar"] = LearnEntry{"The scar: for how many notes after a break the pressure does not rise (0–16).", "", ""};
    t["COHERENCE"]["in:pitch"] = LearnEntry{"The line to listen to, in 1 V/oct (only the pitch class counts: 12 notes).", "", ""};
    t["COHERENCE"]["in:gate"] = LearnEntry{"Each gate here is a note. Unpatched, a note is counted when the pitch class changes.", "", ""};
    t["COHERENCE"]["in:reset"] = LearnEntry{"Forgets the window and clears the pressure.", "", ""};
    t["COHERENCE"]["out:order"] = LearnEntry{"The order of the line (0–1): 1 = always the same note; 0 = all 12 equally. It is 1 minus the Shannon entropy of the window.", "", ""};
    t["COHERENCE"]["out:pressure"] = LearnEntry{"The accumulated pressure (0–1): it rises with sustained order and becomes the COLLAPSE pulse when it breaks.", "", ""};
    t["COHERENCE"]["out:collapse"] = LearnEntry{"A pulse when the order breaks — to reset a sequencer, kick a pendulum, open a filter.", "", ""};
    t["COHERENCE"]["out:surprise"] = LearnEntry{"How rare the note that just sounded was, in the window before it (0 = the most common, 1 = never heard).", "", ""};
    t["LADDER"]["cutoff"] = LearnEntry{"The cutoff frequency (20 Hz–20 kHz). The resonance peak sits exactly here, at any DIODE.", "", ""};
    t["LADDER"]["resonance"] = LearnEntry{"The ladder's feedback: the peak at the cutoff grows and, near 1, the ladder self-oscillates into a sine tuned to CUT. RESO 1 is the threshold computed for each DIODE.", "", ""};
    t["LADDER"]["drive"] = LearnEntry{"Pushes the input against the loop's saturation (up to ≈ +18 dB): the sound compresses and fattens; the output level is compensated.", "", ""};
    t["LADDER"]["comp"] = LearnEntry{"Bass compensation: when the resonance rises, the ladder loses its bass. At 1 the bass gain returns to 1 at any RESO; at 0 the bass sinks as in the original ladder.", "", ""};
    t["LADDER"]["diode"] = LearnEntry{"The coupling between the rungs: 0 = transistor (isolated rungs, round); 1 = diode (each rung loads its neighbour, acid); in between, ladders that do not exist as circuits.", "", ""};
    t["LADDER"]["in:in"] = LearnEntry{"The audio to filter.", "", ""};
    t["LADDER"]["in:cutoff_mod"] = LearnEntry{"CV on the cutoff, 1 V/oct: an envelope here makes the subtractive bass; a note here tunes the self-oscillation.", "", ""};
    t["LADDER"]["in:res_mod"] = LearnEntry{"CV added to RESO.", "", ""};
    t["LADDER"]["out:lp4"] = LearnEntry{"24 dB/oct low-pass (all four rungs).", "", ""};
    t["LADDER"]["out:lp2"] = LearnEntry{"12 dB/oct low-pass (the 2nd-rung tap, with the same feedback): brighter, same resonance.", "", ""};
    t["ACCENT"]["metric"] = LearnEntry{"Weight of the METRIC cause: the 1st beat of each CYCLE of notes is strong; the others weigh by hierarchy (in a cycle of 8: the 5th ½, the 3rd and 7th ¼).", "", ""};
    t["ACCENT"]["leap"] = LearnEntry{"Weight of the LEAP: the bigger the interval from the previous note, the more accent (an octave or more = full).", "", ""};
    t["ACCENT"]["apex"] = LearnEntry{"Weight of the APEX: the highest note of the last 8 is accented — the high point of the phrase.", "", ""};
    t["ACCENT"]["external"] = LearnEntry{"Weight of the EXTERNAL accent (ACC input): CLOCK, TRIGSEQ, PHRASE and BOUNCE work.", "", ""};
    t["ACCENT"]["agogic"] = LearnEntry{"Weight of the AGOGIC accent: when the previous note lasted much longer than average, this one is accented (the module only knows a duration when the note ends).", "", ""};
    t["ACCENT"]["synco"] = LearnEntry{"Weight of SYNCOPATION: an external accent landing on a weak beat of the cycle weighs more.", "", ""};
    t["ACCENT"]["cycle"] = LearnEntry{"The size of the metric cycle, in notes (2–16).", "", ""};
    t["ACCENT"]["rotate"] = LearnEntry{"Rotation: the strong beat moves one position every so many cycles (0 = still; 1 = every cycle). The metre stays, the phase moves.", "", ""};
    t["ACCENT"]["inherit"] = LearnEntry{"Inheritance: part of the accent passes to the next note and halves at each note — a tail, not another accent.", "", ""};
    t["ACCENT"]["suppress"] = LearnEntry{"Suppression: after a strong accent the next one costs more — keeps everything from being accented.", "", ""};
    t["ACCENT"]["depth"] = LearnEntry{"Depth of the VCA, FC and DEC outputs.", "", ""};
    t["ACCENT"]["in:gate"] = LearnEntry{"Each rising edge is a note.", "", ""};
    t["ACCENT"]["in:pitch"] = LearnEntry{"The note's pitch (1 V/oct), for LEAP and APEX.", "", ""};
    t["ACCENT"]["in:accent"] = LearnEntry{"External accent (0–1, continuous or gate).", "", ""};
    t["ACCENT"]["in:reset"] = LearnEntry{"Back to the 1st beat; clears the tail and the memory.", "", ""};
    t["ACCENT"]["out:emphasis"] = LearnEntry{"The note's emphasis (0–1), held until the next one.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote067() {
    LearnTable& t = learnTableEnMutable();
    t["ACCENT"]["out:vca"] = LearnEntry{"Gain for a VCA: 1 on the accent, down to 0.6 without (at DEPTH 1).", "", ""};
    t["ACCENT"]["out:cutoff"] = LearnEntry{"Brightness in V/oct (up to +2 octaves): patch it into the FC of a LADDER or FILTER.", "", ""};
    t["ACCENT"]["out:decay"] = LearnEntry{"Articulation in negative V/oct: patch it into an ENVELOPE's TIME — the accent shortens the note, as on the 303.", "", ""};
    t["ACCENT"]["out:sweep"] = LearnEntry{"The 303 stacking: each note raises a charge by its emphasis and it leaks slowly — accents in a row climb, a lone one does not. Patch it into FC.", "", ""};
    t["ACCENT"]["out:gate"] = LearnEntry{"The gate, only on accented notes (emphasis ≥ 0.5): to trigger a second sound on the accents.", "", ""};
    t["ACCENT"]["out:level"] = LearnEntry{"The emphasis in steps: 0, weak, medium, strong (0, ⅓, ⅔, 1).", "", ""};
    t["TAP"]["beats"] = LearnEntry{"The bar: every how many beats the ONE comes back (1–16).", "", ""};
    t["TAP"]["spread"] = LearnEntry{"How irregular the count may be (the largest deviation from the median). Beyond this, TAP does not invent a tempo.", "", ""};
    t["TAP"]["in:tap"] = LearnEntry{"Each trigger is a beat. Three or more in a row set the tempo; the first one is the “one”.", "", ""};
    t["TAP"]["in:reset"] = LearnEntry{"Forgets the tempo and the count.", "", ""};
    t["TAP"]["out:clock"] = LearnEntry{"A pulse on every beat, at the tapped tempo — patch it into the CLOCK's EXT.", "", ""};
    t["TAP"]["out:one"] = LearnEntry{"A pulse on the downbeat (the “one”), every BAR beats.", "", ""};
    t["TAP"]["out:bpm"] = LearnEntry{"The tempo as CV (bpm/300).", "", ""};
    t["TAP"]["out:locked"] = LearnEntry{"High when there is a tempo.", "", ""};
    t["FRONTEIRA"]["threshold"] = LearnEntry{"The minimum strength for a boundary (0.05–0.9): low = short, many cells.", "", ""};
    t["FRONTEIRA"]["memory"] = LearnEntry{"Over how many notes the reference (the recent maxima) fades.", "", ""};
    t["FRONTEIRA"]["min_notes"] = LearnEntry{"The minimum length of a cell, in notes.", "", ""};
    t["FRONTEIRA"]["silence"] = LearnEntry{"Silence that closes the phrase at once (0.3–4 s): a pulse at END.", "", ""};
    t["FRONTEIRA"]["in:pitch"] = LearnEntry{"The player's pitch (1 V/oct): SCOPE.PIT works.", "", ""};
    t["FRONTEIRA"]["in:gate"] = LearnEntry{"Each note (SCOPE.ONS works); the end of the gate measures the rest.", "", ""};
    t["FRONTEIRA"]["out:boundary"] = LearnEntry{"A pulse when a new cell starts — one note later (to know whether a note is a boundary the next one has to be heard).", "", ""};
    t["FRONTEIRA"]["out:strength"] = LearnEntry{"The boundary strength of the last note (0–1).", "", ""};
    t["FRONTEIRA"]["out:notes"] = LearnEntry{"The length of the last closed cell (notes/16).", "", ""};
    t["FRONTEIRA"]["out:end"] = LearnEntry{"A pulse when silence closes the phrase.", "", ""};
    t["VERSUS"]["pol_a"] = LearnEntry{"How much of A goes into MIX, with zero in the centre: right adds, left goes in inverted.", "", ""};
    t["VERSUS"]["pol_b"] = LearnEntry{"How much of B goes into MIX, with zero in the centre (default: inverted — MIX is the difference A − B).", "", ""};
    t["VERSUS"]["offset"] = LearnEntry{"An offset added to MIX.", "", ""};
    t["VERSUS"]["threshold"] = LearnEntry{"The COMP threshold: the gate is high while MIX is above it.", "", ""};
    t["VERSUS"]["hysteresis"] = LearnEntry{"Hysteresis: COMP rises above THR + HYST/2 and falls below THR − HYST/2 — it does not flicker with noise.", "", ""};
    t["VERSUS"]["in:a"] = LearnEntry{"Signal A (audio or CV).", "", ""};
    t["VERSUS"]["in:b"] = LearnEntry{"Signal B (audio or CV).", "", ""};
    t["VERSUS"]["in:threshold_cv"] = LearnEntry{"CV added to the threshold: the threshold can move.", "", ""};
    t["VERSUS"]["out:mix"] = LearnEntry{"A·A + B·B + OFS: add, oppose or cancel.", "", ""};
    t["VERSUS"]["out:inv"] = LearnEntry{"MIX inverted.", "", ""};
    t["VERSUS"]["out:comp"] = LearnEntry{"The decision: high while MIX is above the threshold.", "", ""};
    t["VERSUS"]["out:cross"] = LearnEntry{"A pulse at each COMP change (rise and fall).", "", ""};
    t["CLOCK"]["phasing"] = LearnEntry{"How far the PHASE output runs ahead of CLK (0 to 3 %): Steve Reich's phasing. At 0, they move together.", "", ""};
    t["CLOCK"]["out:phased"] = LearnEntry{"A second clock slightly faster than CLK: they start together, drift apart and meet again.", "", ""};
    t["CLOCK"]["out:metric"] = LearnEntry{"The metric strength of the step (CV): 1 on the downbeat, ½ in the middle of the cycle, ¼ on the quarters…", "", ""};
    t["SHAPE"]["tear"] = LearnEntry{"The tearing fold: the reflection point changes on every cycle of the wave (at the zero crossing, so no click). 0 = the usual fold.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote068() {
    LearnTable& t = learnTableEnMutable();
    t["EPICYCLE"]["rate"] = LearnEntry{"The speed of the first circle (0.01 Hz to 2 kHz): slow is gesture and rhythm; at audio rate the figure becomes timbre.", "", ""};
    t["EPICYCLE"]["circles"] = LearnEntry{"How many circles (1–8), each spinning on the rim of the previous one.", "", ""};
    t["EPICYCLE"]["mode"] = LearnEntry{"Speeds and radii: SQUARE (odd, 1/k) · SAW (1, 2, 3…, 1/k) · FIB-RADIUS (radii 1/Fₙ) · FIB-SPEED (speeds Fₙ). Different choices, named.", "", ""};
    t["EPICYCLE"]["detune"] = LearnEntry{"Detunes the speeds by irrational amounts: with DETUNE > 0 the figure never closes.", "", ""};
    t["EPICYCLE"]["phase"] = LearnEntry{"The starting phase of all circles.", "", ""};
    t["EPICYCLE"]["in:pitch"] = LearnEntry{"1 V/oct on the speed: to play the figure as a note.", "", ""};
    t["EPICYCLE"]["in:reset"] = LearnEntry{"Returns all circles to the start.", "", ""};
    t["EPICYCLE"]["out:x"] = LearnEntry{"The figure's X coordinate (−1..1).", "", ""};
    t["EPICYCLE"]["out:y"] = LearnEntry{"The figure's Y coordinate (−1..1).", "", ""};
    t["EPICYCLE"]["out:radius"] = LearnEntry{"The distance from the centre (0..1): it pulses as the circles add up and cancel.", "", ""};
    t["EPICYCLE"]["out:angle"] = LearnEntry{"The figure's angle (0..1).", "", ""};
    t["EPICYCLE"]["out:gate"] = LearnEntry{"A pulse each time Y crosses zero going up: the rhythm of the drawing.", "", ""};
    t["POLYGON"]["n1"] = LearnEntry{"The vertices of polygon 1 (0 = off, up to 16): N evenly spaced pulses per cycle.", "", ""};
    t["POLYGON"]["phi1"] = LearnEntry{"Rotates polygon 1 (up to one side): the same vertices, shifted.", "", ""};
    t["POLYGON"]["out:g1"] = LearnEntry{"Polygon 1's vertices.", "", ""};
    t["POLYGON"]["n2"] = LearnEntry{"The vertices of polygon 2 (0 = off, up to 16): N evenly spaced pulses per cycle.", "", ""};
    t["POLYGON"]["phi2"] = LearnEntry{"Rotates polygon 2 (up to one side): the same vertices, shifted.", "", ""};
    t["POLYGON"]["out:g2"] = LearnEntry{"Polygon 2's vertices.", "", ""};
    t["POLYGON"]["n3"] = LearnEntry{"The vertices of polygon 3 (0 = off, up to 16): N evenly spaced pulses per cycle.", "", ""};
    t["POLYGON"]["phi3"] = LearnEntry{"Rotates polygon 3 (up to one side): the same vertices, shifted.", "", ""};
    t["POLYGON"]["out:g3"] = LearnEntry{"Polygon 3's vertices.", "", ""};
    t["POLYGON"]["n4"] = LearnEntry{"The vertices of polygon 4 (0 = off, up to 16): N evenly spaced pulses per cycle.", "", ""};
    t["POLYGON"]["phi4"] = LearnEntry{"Rotates polygon 4 (up to one side): the same vertices, shifted.", "", ""};
    t["POLYGON"]["out:g4"] = LearnEntry{"Polygon 4's vertices.", "", ""};
    t["POLYGON"]["cycle"] = LearnEntry{"The length of the common cycle, in seconds (with no cable in CLK).", "", ""};
    t["POLYGON"]["steps"] = LearnEntry{"With a cable in CLK: the cycle lasts STEPS clock pulses.", "", ""};
    t["POLYGON"]["in:clock"] = LearnEntry{"The clock: the cycle then lasts STEPS pulses.", "", ""};
    t["POLYGON"]["in:reset"] = LearnEntry{"Back to the start of the cycle.", "", ""};
    t["POLYGON"]["out:coinc"] = LearnEntry{"A pulse when two or more vertices land together.", "", ""};
    t["POLYGON"]["out:eos"] = LearnEntry{"A pulse at the end of each cycle, when all realign.", "", ""};
    t["POLYGON"]["out:phase"] = LearnEntry{"The position in the cycle (0..1).", "", ""};
    t["VIA"]["res"] = LearnEntry{"RES gate: the signal passes (the resistor).", "", ""};
    t["VIA"]["diode"] = LearnEntry{"DIODE gate: the rectified signal (|x|·2 − 1) — the frequency doubles.", "", ""};
    t["VIA"]["capacitor"] = LearnEntry{"CAP gate: the capacitor's state — the path remembers and lets go slowly (MEM).", "", ""};
    t["VIA"]["pulse"] = LearnEntry{"PULSE gate: only the edge — the signal turned into a threshold.", "", ""};
    t["VIA"]["transistor"] = LearnEntry{"TRANS gate: an asymmetric tanh with the capacitor (the transistor).", "", ""};
    t["VIA"]["reflux"] = LearnEntry{"REFLUX gate: the signal minus the capacitor's memory — a current that returns altered.", "", ""};
    t["VIA"]["speaker"] = LearnEntry{"SPEAKER gate: a body resonating at BODY that saturates — the cone hitting its limit.", "", ""};
    t["VIA"]["memory"] = LearnEntry{"The capacitor's charge time (1 ms – 2 s).", "", ""};
    t["VIA"]["body"] = LearnEntry{"The SPEAKER body's frequency (40–400 Hz).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote069() {
    LearnTable& t = learnTableEnMutable();
    t["VIA"]["level"] = LearnEntry{"The output level.", "", ""};
    t["VIA"]["in:in"] = LearnEntry{"What goes through VIA (any cable: audio or CV).", "", ""};
    t["VIA"]["in:memory_cv"] = LearnEntry{"CV on the capacitor's time (+1 = 16× slower).", "", ""};
    t["VIA"]["out:out"] = LearnEntry{"The average of the open gates (the composite return).", "", ""};
    t["VIA"]["out:cap"] = LearnEntry{"The capacitor's state, as CV.", "", ""};
    t["RELATE"]["verb"] = LearnEntry{"The act between the two voices: SHADOW · HOCKET · CONTAGION · FRICTION · RING.", "", ""};
    t["RELATE"]["intensity"] = LearnEntry{"How strongly the relation acts.", "", ""};
    t["RELATE"]["time"] = LearnEntry{"The relation's time: SHADOW's delay, CONTAGION's slowness, FRICTION's repair.", "", ""};
    t["RELATE"]["in:a"] = LearnEntry{"Voice A.", "", ""};
    t["RELATE"]["in:b"] = LearnEntry{"Voice B.", "", ""};
    t["RELATE"]["out:out_a"] = LearnEntry{"Voice A, transformed by the relation.", "", ""};
    t["RELATE"]["out:out_b"] = LearnEntry{"Voice B, transformed by the relation.", "", ""};
    t["RELATE"]["out:mix"] = LearnEntry{"Both together, plus the friction or the ring.", "", ""};
    t["RELATE"]["out:meeting"] = LearnEntry{"The meeting: how much both sound at the same time (0–1).", "", ""};
    t["CUTUP"]["chance"] = LearnEntry{"Gestures on their own: the chance, at each clock pulse, of a random gesture.", "", ""};
    t["CUTUP"]["micro_n"] = LearnEntry{"How many times MICRO repeats the start of the beat (2–8).", "", ""};
    t["CUTUP"]["mix"] = LearnEntry{"How much the gesture replaces the present.", "", ""};
    t["CUTUP"]["seed"] = LearnEntry{"Seed: the BURST order and the gestures on their own.", "", ""};
    t["CUTUP"]["in:in"] = LearnEntry{"The sound CUT-UP cuts (the last 4 s).", "", ""};
    t["CUTUP"]["in:clock"] = LearnEntry{"The clock: it sets the beat length (without a cable, 120 BPM).", "", ""};
    t["CUTUP"]["in:stutter"] = LearnEntry{"STUT: the last beat, 4 times (14–160 ms).", "", ""};
    t["CUTUP"]["in:burst"] = LearnEntry{"BURST: slices of the last 8 beats, shuffled like a bag (18–72 ms).", "", ""};
    t["CUTUP"]["in:micro"] = LearnEntry{"MICRO: the start of the last beat, repeated MICRO times.", "", ""};
    t["CUTUP"]["in:gap"] = LearnEntry{"GAP: one beat of silence, with 3 ms edges.", "", ""};
    t["CUTUP"]["out:out"] = LearnEntry{"The sound, with the cuts.", "", ""};
    t["CUTUP"]["out:active"] = LearnEntry{"High while a gesture plays.", "", ""};
    t["BUDGET"]["in:g1"] = LearnEntry{"Voice 1's gates.", "", ""};
    t["BUDGET"]["out:o1"] = LearnEntry{"Voice 1's gates that fit the budget.", "", ""};
    t["BUDGET"]["in:g2"] = LearnEntry{"Voice 2's gates.", "", ""};
    t["BUDGET"]["out:o2"] = LearnEntry{"Voice 2's gates that fit the budget.", "", ""};
    t["BUDGET"]["in:g3"] = LearnEntry{"Voice 3's gates.", "", ""};
    t["BUDGET"]["out:o3"] = LearnEntry{"Voice 3's gates that fit the budget.", "", ""};
    t["BUDGET"]["in:g4"] = LearnEntry{"Voice 4's gates.", "", ""};
    t["BUDGET"]["out:o4"] = LearnEntry{"Voice 4's gates that fit the budget.", "", ""};
    t["BUDGET"]["ceiling"] = LearnEntry{"How many events per cycle, for all voices together (1–32).", "", ""};
    t["BUDGET"]["mode"] = LearnEntry{"Off = COMPETE (first come takes it); on = COOPERATE (each voice has its share; the one that spoke a lot yields).", "", ""};
    t["BUDGET"]["cycle"] = LearnEntry{"The cycle length with no cable in CLK, in seconds.", "", ""};
    t["BUDGET"]["in:clock"] = LearnEntry{"Each pulse opens a new cycle (the budget renews).", "", ""};
    t["BUDGET"]["out:balance"] = LearnEntry{"What is left of the budget (0–1).", "", ""};
    t["BUDGET"]["out:spent"] = LearnEntry{"A pulse when the budget runs out.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote070() {
    LearnTable& t = learnTableEnMutable();
    t["INTERPRET"]["expression"] = LearnEntry{"How much the interpreter acts (0 = the raw note).", "", ""};
    t["INTERPRET"]["glide"] = LearnEntry{"The base glide (longer on leaps and with SOFTNESS).", "", ""};
    t["INTERPRET"]["vibrato"] = LearnEntry{"Vibrato on long notes: it starts after 0.25 s and grows.", "", ""};
    t["INTERPRET"]["energy"] = LearnEntry{"CHARACTER axis ENERGY: more marcato, wider vibrato, bigger overshoot.", "", ""};
    t["INTERPRET"]["softness"] = LearnEntry{"SOFTNESS axis: long glides, more legato, softer attacks.", "", ""};
    t["INTERPRET"]["brightness"] = LearnEntry{"BRIGHTNESS axis: adds to BRT.", "", ""};
    t["INTERPRET"]["drift"] = LearnEntry{"How much the three axes drift on their own, slowly (a mood lasting several phrases).", "", ""};
    t["INTERPRET"]["in:pitch"] = LearnEntry{"The incoming notes (1 V/oct), from any sequencer.", "", ""};
    t["INTERPRET"]["in:gate"] = LearnEntry{"The notes' gates.", "", ""};
    t["INTERPRET"]["in:character"] = LearnEntry{"CV added to ENERGY.", "", ""};
    t["INTERPRET"]["out:pitch"] = LearnEntry{"The played pitch: glide, overshoot on leaps, progressive vibrato.", "", ""};
    t["INTERPRET"]["out:amp"] = LearnEntry{"Articulation (legato, staccato, marcato, tenuto, from context) and breath.", "", ""};
    t["INTERPRET"]["out:bright"] = LearnEntry{"Brightness: register, apex and the BRIGHTNESS axis.", "", ""};
    t["INTERPRET"]["out:phrase"] = LearnEntry{"The phrase state: calm 0 · rising ⅓ · climax ⅔ · release 1.", "", ""};
    t["INTERPRET"]["out:gate"] = LearnEntry{"The articulated gate (staccato shortens it).", "", ""};
    t["CHAOS"]["model"] = LearnEntry{"The attractor: WELL (the usual) · RÖSSLER (DRIVE walks the period-doubling route to chaos) · AIZAWA.", "", ""};
    t["CHAOS"]["out:y"] = LearnEntry{"The attractor's second dimension (in WELL, the velocity).", "", ""};
    t["CHAOS"]["out:z"] = LearnEntry{"The attractor's third dimension (in WELL, 0).", "", ""};
    t["WAVETABLE"]["deform"] = LearnEntry{"How much the table is deformed (0 = the usual).", "", ""};
    t["WAVETABLE"]["deform_mode"] = LearnEntry{"FOLD (the shape folded onto itself) or TEAR (each cycle, the reading jumps to another point of the table, click-free).", "", ""};
    t["MATRIX"]["history"] = LearnEntry{"Routes with history: a used path widens (up to 1.2×), an abandoned one narrows (down to 0.3×); the matrix forgets after ~1 minute unused.", "", ""};
    t["DRIFT"]["residue"] = LearnEntry{"The return to the landmark is never identical: it shifts the field and flips a bit, by this much.", "", ""};
    t["DRIFT"]["elastic"] = LearnEntry{"How the field returns to rest: SPRING (the usual) · RUBBER (free in the centre, strong at the edges) · PLASTIC (no return: the rest point moves).", "", ""};
    t["DRIFT"]["in:capture"] = LearnEntry{"Stores the landmark NOW: the landscape the drift returns to (with ANCHR).", "", ""};
    t["PLL"]["near_hz"] = LearnEntry{"The beat rate below which the frequencies count as met (Hz).", "", ""};
    t["PLL"]["out:meet"] = LearnEntry{"A pulse when the frequencies meet (the beat slows) — even without LOCK.", "", ""};
    t["PLL"]["out:part"] = LearnEntry{"A pulse when they move apart again.", "", ""};
    t["PLL"]["out:beat"] = LearnEntry{"The beat as CV: 1 = together, 0 = 10 Hz or more.", "", ""};
    t["SWITCH"]["ghost"] = LearnEntry{"The ghost scanner: mixes into OA what was at the previous address.", "", ""};
    t["SWITCH"]["ghost_lag"] = LearnEntry{"How many steps back the ghost reads (1–3).", "", ""};
    t["SWITCH"]["out:ghost_out"] = LearnEntry{"The input at the address from LAG steps before: the scanner's trail.", "", ""};
    t["SEQUENCE"]["inertia"] = LearnEntry{"CURSOR: how much the cursor's speed carries from one pulse to the next.", "", ""};
    t["SEQUENCE"]["attract"] = LearnEntry{"CURSOR: near TARGET, positive brakes (the cursor lingers), negative speeds up (skips over).", "", ""};
    t["SEQUENCE"]["target"] = LearnEntry{"CURSOR: the step that attracts or repels.", "", ""};
    t["SEQUENCE"]["fatigue"] = LearnEntry{"Per-step fatigue: a step that plays gets tired and, too tired, stays silent that time. 0 = the usual.", "", ""};
    t["SUPPLY"]["energy"] = LearnEntry{"The supply voltage (0–1): low, the patch sags and drifts apart; high, it gives presence back.", "", ""};
    t["SUPPLY"]["sag"] = LearnEntry{"How much the LOAD makes the rail sag (the battery under strain).", "", ""};
    t["SUPPLY"]["time"] = LearnEntry{"How long the rail takes to sag and recover (0.05–5 s).", "", ""};
    t["SUPPLY"]["wander"] = LearnEntry{"How much the D1–D4 drifts pull the voices apart when the rail is low.", "", ""};
    t["SUPPLY"]["in:load"] = LearnEntry{"The load: the sound that draws on the supply (the MIXER's L+R works).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote071() {
    LearnTable& t = learnTableEnMutable();
    t["SUPPLY"]["in:energy_cv"] = LearnEntry{"CV added to ENERGY.", "", ""};
    t["SUPPLY"]["out:rail"] = LearnEntry{"The remaining voltage (0–1): patch it into a VCA level, a filter cutoff, the BPM (with cable gain).", "", ""};
    t["SUPPLY"]["out:d1"] = LearnEntry{"Drift 1 (V/oct, up to ±60 cents) — only with a low rail; patch it into a voice's tuning.", "", ""};
    t["SUPPLY"]["out:d2"] = LearnEntry{"Drift 2 (another voice).", "", ""};
    t["SUPPLY"]["out:d3"] = LearnEntry{"Drift 3.", "", ""};
    t["SUPPLY"]["out:d4"] = LearnEntry{"Drift 4.", "", ""};
    t["SUPPLY"]["out:fail"] = LearnEntry{"A pulse at the brownout (rail below 0.25) and another on recovery (above 0.35).", "", ""};
    t["PRESSURE"]["particles"] = LearnEntry{"How many particles are in the box (1–24): few give a sparse, irregular rhythm; many, a hiss of collisions.", "", ""};
    t["PRESSURE"]["temp"] = LearnEntry{"Temperature: the particles' mean speed. Hotter means more collisions and more pressure.", "", ""};
    t["PRESSURE"]["volume"] = LearnEntry{"The box volume: the right wall is a piston. Compressing raises the pressure and heats the gas.", "", ""};
    t["PRESSURE"]["attract"] = LearnEntry{"Positive, the particles attract (a real gas) and, if strong, condense into a droplet; negative, they repel.", "", ""};
    t["PRESSURE"]["gate_len"] = LearnEntry{"The length of the gate for each hit on the wall.", "", ""};
    t["PRESSURE"]["in:heat"] = LearnEntry{"A trigger that gives energy to all the particles at once: a burst of heat.", "", ""};
    t["PRESSURE"]["in:volume_cv"] = LearnEntry{"CV on the volume: moves the piston.", "", ""};
    t["PRESSURE"]["in:temp_cv"] = LearnEntry{"CV on the temperature.", "", ""};
    t["PRESSURE"]["out:hit"] = LearnEntry{"A gate for each particle hit on the piston.", "", ""};
    t["PRESSURE"]["out:pressure"] = LearnEntry{"The pressure on the walls (0–1): it rises with heat and compression.", "", ""};
    t["PRESSURE"]["out:temperature"] = LearnEntry{"The measured gas temperature (0–1).", "", ""};
    t["PRESSURE"]["out:x"] = LearnEntry{"The X position of one particle (−1..1): a CV that moves in straight lines and bounces.", "", ""};
    t["PRESSURE"]["out:y"] = LearnEntry{"The Y position of the same particle.", "", ""};
    t["ELASTIC"]["masses"] = LearnEntry{"How many masses the chain has (4–16): more masses, more modes and a denser timbre.", "", ""};
    t["ELASTIC"]["tune"] = LearnEntry{"The spring's tuning (30–1500 Hz): the lowest mode sits below it; the others crowd closer and closer at the top.", "", ""};
    t["ELASTIC"]["damping"] = LearnEntry{"The loss: little, the chain rings long like a gong; a lot, a short, dry touch.", "", ""};
    t["ELASTIC"]["stretch"] = LearnEntry{"Stiffens the spring the more it stretches: with a strong signal, the modes rise and the sound bends.", "", ""};
    t["ELASTIC"]["pickup"] = LearnEntry{"Where the chain is heard: near the end, brighter; in the middle, darker. L and R listen at mirrored points.", "", ""};
    t["ELASTIC"]["mix"] = LearnEntry{"The mix between the incoming sound and the chain.", "", ""};
    t["ELASTIC"]["in:in"] = LearnEntry{"The sound that makes the chain vibrate (it enters as a force near one end).", "", ""};
    t["ELASTIC"]["in:pluck"] = LearnEntry{"A trigger that pulls and releases the chain: the module sounds on its own, like a plucked rubber band.", "", ""};
    t["ELASTIC"]["in:tune_cv"] = LearnEntry{"V/oct CV on the tuning: the band's tension moves.", "", ""};
    t["ELASTIC"]["out:l"] = LearnEntry{"The chain heard at the PICK point.", "", ""};
    t["ELASTIC"]["out:r"] = LearnEntry{"The chain heard at the mirrored point (the stereo of the material).", "", ""};
    t["REFRACT"]["n1"] = LearnEntry{"The index of the 1st layer, where the light starts (1.0 air, 1.33 water, 1.5 glass, 2.4 diamond).", "", ""};
    t["REFRACT"]["n2"] = LearnEntry{"The index of the 2nd layer.", "", ""};
    t["REFRACT"]["n3"] = LearnEntry{"The index of the 3rd layer.", "", ""};
    t["REFRACT"]["n4"] = LearnEntry{"The index of the 4th layer; after it, the ray exits into air.", "", ""};
    t["REFRACT"]["rate"] = LearnEntry{"The speed of the starting-angle sweep (with no cable in ANG).", "", ""};
    t["REFRACT"]["range"] = LearnEntry{"How far the angle sweeps (0–89°): past the critical angle, total reflection appears.", "", ""};
    t["REFRACT"]["shimmer"] = LearnEntry{"The mirage: the indices shimmer, like hot air over asphalt; near the critical angle, TIR becomes an irregular rhythm.", "", ""};
    t["REFRACT"]["in:angle_cv"] = LearnEntry{"The starting angle by CV (−1..1 = ±RANGE); replaces the sweep.", "", ""};
    t["REFRACT"]["in:index_cv"] = LearnEntry{"CV added to all the indices at once (the glass heats up).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote072() {
    LearnTable& t = learnTableEnMutable();
    t["REFRACT"]["out:a1"] = LearnEntry{"The ray's angle in the 1st layer (−1..1 = ±90°).", "", ""};
    t["REFRACT"]["out:a2"] = LearnEntry{"The angle in the 2nd layer.", "", ""};
    t["REFRACT"]["out:a3"] = LearnEntry{"The angle in the 3rd layer.", "", ""};
    t["REFRACT"]["out:a4"] = LearnEntry{"The angle in the 4th layer.", "", ""};
    t["REFRACT"]["out:tir"] = LearnEntry{"A pulse when the ray starts to reflect entirely (total reflection) instead of passing through.", "", ""};
    t["REFRACT"]["out:exit"] = LearnEntry{"The ray's sideways shift as it crosses the layers (−1..1).", "", ""};
    t["INTERFERENCE"]["speed"] = LearnEntry{"How many bright fringes per second (0.05–2000): slow, it is rhythm; at audio rate, INT becomes timbre.", "", ""};
    t["INTERFERENCE"]["ratio"] = LearnEntry{"The third source's path difference, as a multiple of the first: near 1, the fringes group into a moiré.", "", ""};
    t["INTERFERENCE"]["third"] = LearnEntry{"The third source's amplitude: 0, two sources and regular fringes; 1, the strongest moiré.", "", ""};
    t["INTERFERENCE"]["threshold"] = LearnEntry{"The bright-fringe threshold (the dark one uses the mirror, 1 − THR): high, only the brightest peaks give a pulse.", "", ""};
    t["INTERFERENCE"]["coherence"] = LearnEntry{"Coherence: 1, laser light (sharp fringes); 0, lamp light (the phase wanders and the pattern turns to haze).", "", ""};
    t["INTERFERENCE"]["in:speed_cv"] = LearnEntry{"V/oct CV on the speed.", "", ""};
    t["INTERFERENCE"]["in:ratio_cv"] = LearnEntry{"CV added to RATIO.", "", ""};
    t["INTERFERENCE"]["in:reset"] = LearnEntry{"Returns the observation point to the centre of the screen (a bright fringe).", "", ""};
    t["INTERFERENCE"]["out:int"] = LearnEntry{"The light intensity at the point (0–1); with a high SPEED, a sound.", "", ""};
    t["INTERFERENCE"]["out:fringe"] = LearnEntry{"A pulse at each bright fringe.", "", ""};
    t["INTERFERENCE"]["out:dark"] = LearnEntry{"A pulse at each dark fringe.", "", ""};
    t["INTERFERENCE"]["out:moire"] = LearnEntry{"The slow envelope of the fringes (the moiré), 0–1.", "", ""};
    t["LENS"]["focus"] = LearnEntry{"The frequency in focus (60–8000 Hz): its band stays sharp.", "", ""};
    t["LENS"]["blur"] = LearnEntry{"How much what is out of focus blurs in time (the attack spreads).", "", ""};
    t["LENS"]["depth"] = LearnEntry{"The depth of field, in octaves (the aperture): around 1.5 octaves, only the focus stays sharp; smaller, even it blurs; larger, the blur lessens.", "", ""};
    t["LENS"]["mix"] = LearnEntry{"How much of the blur comes in (0 = the untouched input).", "", ""};
    t["LENS"]["in:in"] = LearnEntry{"The sound that passes through the lens.", "", ""};
    t["LENS"]["in:focus_cv"] = LearnEntry{"V/oct CV on the focus: the lens hunts.", "", ""};
    t["LENS"]["in:blur_cv"] = LearnEntry{"CV added to BLUR.", "", ""};
    t["LENS"]["out:l"] = LearnEntry{"The left output: what is out of focus widens in the stereo field.", "", ""};
    t["LENS"]["out:r"] = LearnEntry{"The right output.", "", ""};
    t["TAPE"]["drive"] = LearnEntry{"Magnetic saturation: it rounds the peaks instead of clipping them; more DRIVE, more colour and more harmonics.", "", ""};
    t["TAPE"]["speed"] = LearnEntry{"The tape speed: 0 = 7.5, 1 = 15, 2 = 30 inches per second. Slower is darker and wobblier.", "", ""};
    t["TAPE"]["wow"] = LearnEntry{"The slow wobble of the motor (0.3–1.2 Hz): the pitch sways.", "", ""};
    t["TAPE"]["flutter"] = LearnEntry{"The fast tremor of the capstan (6–11 Hz): a roughness in the pitch.", "", ""};
    t["TAPE"]["hiss"] = LearnEntry{"The oxide hiss, underneath everything.", "", ""};
    t["TAPE"]["wear"] = LearnEntry{"Worn tape: dropouts (the level suddenly falls, more muffled) and bursts of flutter when it crinkles. 0 = new tape.", "", ""};
    t["TAPE"]["in:in"] = LearnEntry{"The sound that goes onto the tape.", "", ""};
    t["TAPE"]["in:wear_cv"] = LearnEntry{"CV added to WEAR.", "", ""};
    t["TAPE"]["in:drive_cv"] = LearnEntry{"CV added to DRIVE.", "", ""};
    t["TAPE"]["out:out"] = LearnEntry{"The sound that comes back from the tape.", "", ""};
    t["TAPE"]["out:dropout"] = LearnEntry{"A pulse at each dropout (for other modules to react to the failure).", "", ""};
    t["PREDATOR"]["period"] = LearnEntry{"The length of one population cycle (4–300 s).", "", ""};
    t["PREDATOR"]["size"] = LearnEntry{"The size of the orbit: small, the populations swing a little around the balance; large, booms and crashes.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote073() {
    LearnTable& t = learnTableEnMutable();
    t["PREDATOR"]["hunt"] = LearnEntry{"The hunt: with the predators high, captures now and then (each one removes prey and feeds predators).", "", ""};
    t["PREDATOR"]["wild"] = LearnEntry{"The noise of the environment: it pushes the populations, and the orbit wanders between wide and narrow cycles.", "", ""};
    t["PREDATOR"]["delay"] = LearnEntry{"The canon's maximum delay (0.2–5 s), when the predator is far away.", "", ""};
    t["PREDATOR"]["in:catch"] = LearnEntry{"A trigger is a capture: the patch hunts.", "", ""};
    t["PREDATOR"]["in:rate_cv"] = LearnEntry{"V/oct CV on the cycle's speed.", "", ""};
    t["PREDATOR"]["out:prey"] = LearnEntry{"The prey population (0–1).", "", ""};
    t["PREDATOR"]["out:pred"] = LearnEntry{"The predator population (0–1), a quarter cycle behind the prey.", "", ""};
    t["PREDATOR"]["out:catch"] = LearnEntry{"A pulse at each capture.", "", ""};
    t["PREDATOR"]["out:flee"] = LearnEntry{"A pulse at the peak of the prey: the flight.", "", ""};
    t["PREDATOR"]["out:canon"] = LearnEntry{"The prey line repeated with a delay that shrinks as the predator grows: the canon that closes into stretto.", "", ""};
    t["SWARM"]["rate"] = LearnEntry{"The school's average tempo (0.2–16 Hz).", "", ""};
    t["SWARM"]["spread"] = LearnEntry{"How far each fish's natural tempo strays from the average.", "", ""};
    t["SWARM"]["cohesion"] = LearnEntry{"From loose (0: each in its own time, heterophony) to tight (1: all on the same pulse, homorhythm).", "", ""};
    t["SWARM"]["gate_len"] = LearnEntry{"The gate length, as a fraction of the pulse.", "", ""};
    t["SWARM"]["in:scare"] = LearnEntry{"The scare: it scatters the phases at random, and the school regroups as fast as COHES allows.", "", ""};
    t["SWARM"]["in:lead"] = LearnEntry{"An external clock is the leader: with COHES high and a tempo close to RATE, the whole school is pulled by it.", "", ""};
    t["SWARM"]["in:cohesion_cv"] = LearnEntry{"CV added to COHES.", "", ""};
    t["SWARM"]["out:g1"] = LearnEntry{"The pulse of fish 1.", "", ""};
    t["SWARM"]["out:g2"] = LearnEntry{"The pulse of fish 2.", "", ""};
    t["SWARM"]["out:g3"] = LearnEntry{"The pulse of fish 3.", "", ""};
    t["SWARM"]["out:g4"] = LearnEntry{"The pulse of fish 4.", "", ""};
    t["SWARM"]["out:all"] = LearnEntry{"The pulse of the whole school (the mean phase), when there is a school.", "", ""};
    t["SWARM"]["out:sync"] = LearnEntry{"How together they are (0–1): Kuramoto's order parameter.", "", ""};
    t["ECLIPSE"]["speed"] = LearnEntry{"How many days per second (with no cable in CLK).", "", ""};
    t["ECLIPSE"]["limit"] = LearnEntry{"The eclipse limit: how far the Moon can be from the node (a fraction of the draconic month; 0.051 is Earth's).", "", ""};
    t["ECLIPSE"]["synodic"] = LearnEntry{"The month of phases (29.53 days on Earth): from new moon to new moon.", "", ""};
    t["ECLIPSE"]["draconic"] = LearnEntry{"The month of nodes (27.21 days on Earth): the Moon's return to where its orbit crosses Earth's plane.", "", ""};
    t["ECLIPSE"]["gate_len"] = LearnEntry{"The gate length (a total eclipse lasts twice as long).", "", ""};
    t["ECLIPSE"]["in:clock"] = LearnEntry{"Each pulse is one day.", "", ""};
    t["ECLIPSE"]["in:reset"] = LearnEntry{"Returns to day 0.", "", ""};
    t["ECLIPSE"]["out:sun"] = LearnEntry{"A gate at each solar eclipse (a new moon near the node).", "", ""};
    t["ECLIPSE"]["out:moon"] = LearnEntry{"A gate at each lunar eclipse (a full moon near the node).", "", ""};
    t["ECLIPSE"]["out:new"] = LearnEntry{"A pulse at each new moon.", "", ""};
    t["ECLIPSE"]["out:node"] = LearnEntry{"A pulse each time the Moon passes a node.", "", ""};
    t["ECLIPSE"]["out:align"] = LearnEntry{"How close this lunation's new moon is to the node (0–1): it rises as the eclipse season arrives.", "", ""};
    t["ECLIPSE"]["out:phase"] = LearnEntry{"The phase of the Moon (0 = new, 0.5 = full): a month-long LFO.", "", ""};
    t["SEASON"]["day"] = LearnEntry{"The length of one day, in seconds (5–600).", "", ""};
    t["SEASON"]["year"] = LearnEntry{"How many days the year has (4–64).", "", ""};
    t["SEASON"]["latitude"] = LearnEntry{"The latitude of the place: at the equator, 12 h of daylight all year; far from it, long summer days and short winter ones; above 66.6°, the midnight sun.", "", ""};
    t["SEASON"]["hemisphere"] = LearnEntry{"The hemisphere: in the south, the seasons are reversed (Christmas falls in summer).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote074() {
    LearnTable& t = learnTableEnMutable();
    t["SEASON"]["in:reset"] = LearnEntry{"Returns to the dawn of the March equinox.", "", ""};
    t["SEASON"]["in:speed_cv"] = LearnEntry{"V/oct CV on the speed of time.", "", ""};
    t["SEASON"]["out:sun"] = LearnEntry{"The height of the Sun (0 at night, 1 at the zenith).", "", ""};
    t["SEASON"]["out:light"] = LearnEntry{"A gate while it is day.", "", ""};
    t["SEASON"]["out:dawn"] = LearnEntry{"A pulse at sunrise.", "", ""};
    t["SEASON"]["out:dusk"] = LearnEntry{"A pulse at sunset.", "", ""};
    t["SEASON"]["out:year"] = LearnEntry{"The phase of the year (0 = March equinox).", "", ""};
    t["SEASON"]["out:scale"] = LearnEntry{"The mode of the season, in the QUANTIZER format (patch into SCL): spring Lydian, summer Major, autumn Dorian, winter Aeolian.", "", ""};
    t["SEASON"]["out:tempo"] = LearnEntry{"A tempo (0–1): fastest at summer noon, slowest on a winter night.", "", ""};
    t["GENDYN"]["points"] = LearnEntry{"How many points the wave's polygon has (3–16): few, a clearer buzz; many, a grainier sound.", "", ""};
    t["GENDYN"]["freq"] = LearnEntry{"The central pitch (20–2000 Hz).", "", ""};
    t["GENDYN"]["band"] = LearnEntry{"How far the pitch may wander: 0, a tuned note that breathes; 1, the period wanders freely, up to noise.", "", ""};
    t["GENDYN"]["amp_step"] = LearnEntry{"The step of the amplitudes' random walk: 0, a still shape; high, the wave stirs.", "", ""};
    t["GENDYN"]["dur_step"] = LearnEntry{"The step of the durations' random walk between the points.", "", ""};
    t["GENDYN"]["dist"] = LearnEntry{"The distribution of the steps: 0 uniform, 1 Gaussian, 2 Cauchy (rare, large jumps, Xenakis's favourite), 3 logistic.", "", ""};
    t["GENDYN"]["level"] = LearnEntry{"The output level.", "", ""};
    t["GENDYN"]["in:pitch"] = LearnEntry{"The pitch in V/oct, added to FREQ.", "", ""};
    t["GENDYN"]["in:freeze"] = LearnEntry{"With the gate high, the walk stops and the wave repeats: the frozen portrait of an instant.", "", ""};
    t["GENDYN"]["in:amp_cv"] = LearnEntry{"CV added to the amplitudes' step.", "", ""};
    t["GENDYN"]["out:out"] = LearnEntry{"The sound.", "", ""};
    t["RUNGLER"]["freq_a"] = LearnEntry{"The frequency of oscillator A (0.1–4000 Hz): it is the register's clock.", "", ""};
    t["RUNGLER"]["freq_b"] = LearnEntry{"The frequency of oscillator B: its square wave is the bit that comes in.", "", ""};
    t["RUNGLER"]["mod_a"] = LearnEntry{"How much the rungler modulates A's frequency.", "", ""};
    t["RUNGLER"]["mod_b"] = LearnEntry{"How much the rungler modulates B's frequency (in the opposite direction).", "", ""};
    t["RUNGLER"]["loop"] = LearnEntry{"Hordijk's switch: at maximum, the 8-step pattern repeats forever; in between, a new bit comes in now and then; at 0, always B's bit.", "", ""};
    t["RUNGLER"]["level"] = LearnEntry{"The level of the audio outputs.", "", ""};
    t["RUNGLER"]["in:pitch_a"] = LearnEntry{"V/oct into oscillator A.", "", ""};
    t["RUNGLER"]["in:pitch_b"] = LearnEntry{"V/oct into oscillator B.", "", ""};
    t["RUNGLER"]["in:loop_cv"] = LearnEntry{"CV added to LOOP.", "", ""};
    t["RUNGLER"]["out:tri_a"] = LearnEntry{"A's triangle (audio).", "", ""};
    t["RUNGLER"]["out:tri_b"] = LearnEntry{"B's triangle (audio).", "", ""};
    t["RUNGLER"]["out:pwm"] = LearnEntry{"The A > B comparator: the Benjolin's raspy sound.", "", ""};
    t["RUNGLER"]["out:rung"] = LearnEntry{"The rungler's 8 steps (0–1): a sequencer that thinks for itself.", "", ""};
    t["POLY-IN"]["voices"] = LearnEntry{"How many voices receive notes, from 1 to 4. With 1, it is a monophonic keyboard that steals the previous note.", "", ""};
    t["POLY-IN"]["mode"] = LearnEntry{"How the notes are shared out: ROTA (0) moves each note to the next free voice; MESMA (1) gives a repeated note back to the voice it played on; ALTURA (2) puts the voices in pitch order: voice 1 is always the lowest note. With no free voice, the note steals the oldest.", "", ""};
    t["POLY-IN"]["bend"] = LearnEntry{"Pitch bend range in semitones (0–24), on every voice.", "", ""};
    t["POLY-IN"]["listen"] = LearnEntry{"Turns the MIDI input on. It starts off: the app only opens MIDI with it on and an output patched. POLY-IN never asks for the microphone.", "", ""};
    t["POLY-IN"]["out:p1"] = LearnEntry{"Pitch of voice 1 in 1 V/oct (note 60 = 0 V), with bend. Patch it into an OSC's 1V/O.", "", ""};
    t["POLY-IN"]["out:g1"] = LearnEntry{"Gate of voice 1: open while the key (or the pedal) holds the note; it closes for 2 ms before a new note on the same voice, so the envelope fires again.", "", ""};
    t["POLY-IN"]["out:v1"] = LearnEntry{"Velocity of voice 1's note (0–1).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote075() {
    LearnTable& t = learnTableEnMutable();
    t["POLY-IN"]["out:p2"] = LearnEntry{"Pitch of voice 2 in 1 V/oct (note 60 = 0 V), with bend. Patch it into an OSC's 1V/O.", "", ""};
    t["POLY-IN"]["out:g2"] = LearnEntry{"Gate of voice 2: open while the key (or the pedal) holds the note; it closes for 2 ms before a new note on the same voice, so the envelope fires again.", "", ""};
    t["POLY-IN"]["out:v2"] = LearnEntry{"Velocity of voice 2's note (0–1).", "", ""};
    t["POLY-IN"]["out:p3"] = LearnEntry{"Pitch of voice 3 in 1 V/oct (note 60 = 0 V), with bend. Patch it into an OSC's 1V/O.", "", ""};
    t["POLY-IN"]["out:g3"] = LearnEntry{"Gate of voice 3: open while the key (or the pedal) holds the note; it closes for 2 ms before a new note on the same voice, so the envelope fires again.", "", ""};
    t["POLY-IN"]["out:v3"] = LearnEntry{"Velocity of voice 3's note (0–1).", "", ""};
    t["POLY-IN"]["out:p4"] = LearnEntry{"Pitch of voice 4 in 1 V/oct (note 60 = 0 V), with bend. Patch it into an OSC's 1V/O.", "", ""};
    t["POLY-IN"]["out:g4"] = LearnEntry{"Gate of voice 4: open while the key (or the pedal) holds the note; it closes for 2 ms before a new note on the same voice, so the envelope fires again.", "", ""};
    t["POLY-IN"]["out:v4"] = LearnEntry{"Velocity of voice 4's note (0–1).", "", ""};
    t["SUM"]["amt1"] = LearnEntry{"How much of input 1 goes into the sum: from −2 (inverted and doubled) to +2; 0 leaves it out.", "", ""};
    t["SUM"]["in:in1"] = LearnEntry{"Input 1: any signal, CV or audio.", "", ""};
    t["SUM"]["amt2"] = LearnEntry{"How much of input 2 goes into the sum: from −2 (inverted and doubled) to +2; 0 leaves it out.", "", ""};
    t["SUM"]["in:in2"] = LearnEntry{"Input 2: any signal, CV or audio.", "", ""};
    t["SUM"]["amt3"] = LearnEntry{"How much of input 3 goes into the sum: from −2 (inverted and doubled) to +2; 0 leaves it out.", "", ""};
    t["SUM"]["in:in3"] = LearnEntry{"Input 3: any signal, CV or audio.", "", ""};
    t["SUM"]["amt4"] = LearnEntry{"How much of input 4 goes into the sum: from −2 (inverted and doubled) to +2; 0 leaves it out.", "", ""};
    t["SUM"]["in:in4"] = LearnEntry{"Input 4: any signal, CV or audio.", "", ""};
    t["SUM"]["offset"] = LearnEntry{"A fixed value added to the result (−1 to +1).", "", ""};
    t["SUM"]["soft"] = LearnEntry{"On, the sum goes through a soft saturation that never exceeds ±1 — for summing audio without clipping. Off, the ceiling is ±8.", "", ""};
    t["SUM"]["out:sum"] = LearnEntry{"The sum: each input × its attenuverter, plus OFFSET.", "", ""};
    t["SUM"]["out:inv"] = LearnEntry{"The inverted sum (−SUM).", "", ""};
    t["SUM"]["out:avg"] = LearnEntry{"The average of the connected inputs (× the attenuverters), plus OFFSET.", "", ""};
    t["VCA4"]["saturation"] = LearnEntry{"SAT: the OTA differential-pair saturation at each channel's input, the same as the VCA's — it rounds and thickens the sound at high gain. At 0, VCA4 is clean.", "", ""};
    t["FORM"]["grammar"] = LearnEntry{"The shape of the piece: 0 ARC (rises to the climax and falls), 1 WAVES, 2 GROWTH (successive rises), 3 LULL (calm between two agitations), 4 KISHŌ (the turn is a hard cut).", "", ""};
    t["FORM"]["length"] = LearnEntry{"The approximate length of the piece, from 1 to 20 minutes. The real length comes from the walk through the sections.", "", ""};
    t["FORM"]["depth"] = LearnEntry{"The contrast in dB between valley and climax (3 to 24 dB; 11 is the value measured in Studio). The gain never goes above 0 dB.", "", ""};
    t["FORM"]["gesture"] = LearnEntry{"The chance of the gestures: the breath (a short silence just before the climax) and, in KISHŌ, the subito at the turn.", "", ""};
    t["FORM"]["follow1"] = LearnEntry{"How much layer 1 follows the arc: 0 stays constant, 1 follows it all. Layer 1 is the essential one (drops less in the valleys); layer 4 is the ornament (drops more).", "", ""};
    t["FORM"]["in:in1"] = LearnEntry{"Layer 1: the sound that comes in and leaves at O1 with the shape's dynamics.", "", ""};
    t["FORM"]["out:out1"] = LearnEntry{"Layer 1 with the crescendo, diminuendo, breath and morendo.", "", ""};
    t["FORM"]["follow2"] = LearnEntry{"How much layer 2 follows the arc: 0 stays constant, 1 follows it all. Layer 1 is the essential one (drops less in the valleys); layer 4 is the ornament (drops more).", "", ""};
    t["FORM"]["in:in2"] = LearnEntry{"Layer 2: the sound that comes in and leaves at O2 with the shape's dynamics.", "", ""};
    t["FORM"]["out:out2"] = LearnEntry{"Layer 2 with the crescendo, diminuendo, breath and morendo.", "", ""};
    t["FORM"]["follow3"] = LearnEntry{"How much layer 3 follows the arc: 0 stays constant, 1 follows it all. Layer 1 is the essential one (drops less in the valleys); layer 4 is the ornament (drops more).", "", ""};
    t["FORM"]["in:in3"] = LearnEntry{"Layer 3: the sound that comes in and leaves at O3 with the shape's dynamics.", "", ""};
    t["FORM"]["out:out3"] = LearnEntry{"Layer 3 with the crescendo, diminuendo, breath and morendo.", "", ""};
    t["FORM"]["follow4"] = LearnEntry{"How much layer 4 follows the arc: 0 stays constant, 1 follows it all. Layer 1 is the essential one (drops less in the valleys); layer 4 is the ornament (drops more).", "", ""};
    t["FORM"]["in:in4"] = LearnEntry{"Layer 4: the sound that comes in and leaves at O4 with the shape's dynamics.", "", ""};
    t["FORM"]["out:out4"] = LearnEntry{"Layer 4 with the crescendo, diminuendo, breath and morendo.", "", ""};
    t["FORM"]["mode"] = LearnEntry{"Where the tension comes from: 0 IMPOSE (the arc), 1 FOLLOW (the energy at ENV), 2 OPPOSE (the inverted arc).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote076() {
    LearnTable& t = learnTableEnMutable();
    t["FORM"]["loop"] = LearnEntry{"On, after the coda the piece starts again (a new piece) in 2 seconds. Off, it ends in silence.", "", ""};
    t["FORM"]["seed"] = LearnEntry{"The seed of the walk: the same SEED gives the same shape.", "", ""};
    t["FORM"]["in:clock"] = LearnEntry{"Optional: with a clock, section changes land on the beat.", "", ""};
    t["FORM"]["in:next"] = LearnEntry{"A pulse here moves to the next section.", "", ""};
    t["FORM"]["in:reset"] = LearnEntry{"A pulse here starts the piece again.", "", ""};
    t["FORM"]["in:env"] = LearnEntry{"The energy to follow in FOLLOW mode (0–1), e.g. from LISTEN or DYNAMICS ENV.", "", ""};
    t["FORM"]["out:mix"] = LearnEntry{"The four layers summed.", "", ""};
    t["FORM"]["out:tension"] = LearnEntry{"The shape's tension, 0–1: patch it into a cutoff, a FILL or TEMPO's TENS so everything follows the shape.", "", ""};
    t["FORM"]["out:section"] = LearnEntry{"A pulse at each section change.", "", ""};
    t["FORM"]["out:role"] = LearnEntry{"The section's role in steps: intro 0, rise ¼, climax ½, fall ¾, coda 1.", "", ""};
    t["FORM"]["out:climax"] = LearnEntry{"A pulse on reaching the climax.", "", ""};
    t["FORM"]["out:breath"] = LearnEntry{"High during the breath before the climax.", "", ""};
    t["FORM"]["out:end"] = LearnEntry{"High when the coda ends — patch it into TEMPO's CODA for the final ritardando.", "", ""};
    t["TEMPO"]["accel"] = LearnEntry{"How much the tempo speeds up with tension (0 to 30 %): the accelerando toward the climax.", "", ""};
    t["TEMPO"]["final"] = LearnEntry{"The arrival tempo of the final ritardando, as a fraction of the tempo (0.6 = 60 %).", "", ""};
    t["TEMPO"]["shape"] = LearnEntry{"The ritardando's curve (the stopping-runner model): 1 slows evenly, 4 holds and brakes at the end.", "", ""};
    t["TEMPO"]["ritard"] = LearnEntry{"How long the final ritardando lasts, in seconds.", "", ""};
    t["TEMPO"]["phrase"] = LearnEntry{"The phrase length in beats: the arch and the rubato close at each phrase.", "", ""};
    t["TEMPO"]["arch_depth"] = LearnEntry{"The phrase arch: faster in the middle, slower at the ends (Todd); the phrase lasts the same.", "", ""};
    t["TEMPO"]["rubato"] = LearnEntry{"The rubato: borrowed time is given back within the phrase (ELASTIC mode only).", "", ""};
    t["TEMPO"]["spring"] = LearnEntry{"The spring linking tempo changes: low is lazy, high follows quickly. There is never a step.", "", ""};
    t["TEMPO"]["fermata_len"] = LearnEntry{"How many beats the fermata holds the clock.", "", ""};
    t["TEMPO"]["mode"] = LearnEntry{"0 STRICT (only the shape and the ritardando), 1 ARCH (plus the phrase arch), 2 ELASTIC (plus the rubato).", "", ""};
    t["TEMPO"]["seed"] = LearnEntry{"The seed of the tempo jumps and the rubato phases.", "", ""};
    t["TEMPO"]["in:tension"] = LearnEntry{"The tension (0–1), e.g. FORM's TENS: speeds up toward the climax.", "", ""};
    t["TEMPO"]["in:section"] = LearnEntry{"A section-change pulse (FORM's SECT): the tempo jumps a little and waits.", "", ""};
    t["TEMPO"]["in:coda"] = LearnEntry{"Coda gate (FORM's END): starts the final ritardando.", "", ""};
    t["TEMPO"]["in:fermata"] = LearnEntry{"A pulse here makes a fermata: the clock holds and comes back.", "", ""};
    t["TEMPO"]["in:clock"] = LearnEntry{"The clock that counts the phrase's beats (e.g. CLOCK's CLK).", "", ""};
    t["TEMPO"]["out:rate"] = LearnEntry{"The tempo as a ratio in volts per octave: patch it into CLOCK's RATE (0 V = the knob's tempo, 1 V = double).", "", ""};
    t["TEMPO"]["out:arch"] = LearnEntry{"The phrase arch (0–1), so dynamics follow the tempo — patch it into a VCA or FORM's ENV.", "", ""};
    t["TEMPO"]["out:beat"] = LearnEntry{"The beat with the tempo already shaped, for modules that do not go through CLOCK.", "", ""};
    t["TEMPO"]["out:end"] = LearnEntry{"High when the final ritardando arrives.", "", ""};
    t["VOLTA"]["rate"] = LearnEntry{"The internal clock rate (without CLK).", "", ""};
    t["VOLTA"]["length"] = LearnEntry{"How many steps the loop has (2 to 16).", "", ""};
    t["VOLTA"]["mutate"] = LearnEntry{"How many steps switch to their alternative value, always in the same order. Turning the knob back returns the exact loop.", "", ""};
    t["VOLTA"]["erode"] = LearnEntry{"How many steps go silent (the pulse drops, the CV holds), also in a fixed order.", "", ""};
    t["VOLTA"]["protect"] = LearnEntry{"The memory: protected steps neither change nor go silent.", "", ""};
    t["VOLTA"]["range"] = LearnEntry{"The CV's amplitude.", "", ""};
    t["VOLTA"]["steps"] = LearnEntry{"How many steps the CV is quantized to (1 = continuous).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote077() {
    LearnTable& t = learnTableEnMutable();
    t["VOLTA"]["offset"] = LearnEntry{"An offset added to the CV.", "", ""};
    t["VOLTA"]["seed"] = LearnEntry{"The seed of the base loop and of the transformation order.", "", ""};
    t["VOLTA"]["in:clock"] = LearnEntry{"External clock: each pulse advances one step.", "", ""};
    t["VOLTA"]["in:reset"] = LearnEntry{"Back to the first step.", "", ""};
    t["VOLTA"]["in:new"] = LearnEntry{"A pulse here replaces the base loop with a new one — the only way the base changes.", "", ""};
    t["VOLTA"]["in:mut_cv"] = LearnEntry{"CV added to MUT.", "", ""};
    t["VOLTA"]["in:ero_cv"] = LearnEntry{"CV added to ERODE.", "", ""};
    t["VOLTA"]["out:cv"] = LearnEntry{"The step's value, as in TURING.", "", ""};
    t["VOLTA"]["out:cv2"] = LearnEntry{"The step blended with the next two.", "", ""};
    t["VOLTA"]["out:pulse"] = LearnEntry{"A gate on the high steps that were not silenced.", "", ""};
    t["VOLTA"]["out:pos"] = LearnEntry{"The position in the loop (0–1).", "", ""};
    t["CLOCK"]["in:rate"] = LearnEntry{"RATE: the tempo multiplied — 1 V doubles, −1 V halves, 0 V is the knob's. Patch TEMPO's RATE here.", "", ""};
    t["QUANTIZER"]["scale_b"] = LearnEntry{"Scale B, where scale A (SCALE) moves to as MRPH rises.", "", ""};
    t["QUANTIZER"]["morph"] = LearnEntry{"The scale machine: A's degrees glide to B's, passing through pitches between the two; degrees only in B join from the middle. 0 = A, 1 = B.", "", ""};
    t["QUANTIZER"]["in:morph_cv"] = LearnEntry{"CV added to MRPH (0–1).", "", ""};
    t["MAGNET"]["temp"] = LearnEntry{"Temperature (0.1–6): low, the magnets align in large domains; high, noise wins; near 2.27 (critical), domains of every size — the edge of chaos.", "", ""};
    t["MAGNET"]["coupling"] = LearnEntry{"Coupling: positive, each magnet wants to copy its neighbours (ferromagnet); negative, to oppose them (a chessboard).", "", ""};
    t["MAGNET"]["field"] = LearnEntry{"An external magnet pushing the whole grid up or down.", "", ""};
    t["MAGNET"]["sweep"] = LearnEntry{"How many flip attempts per pulse (fraction of the grid).", "", ""};
    t["MAGNET"]["rate"] = LearnEntry{"The internal clock (with no cable in CLK).", "", ""};
    t["MAGNET"]["gate_len"] = LearnEntry{"The gate length, as a fraction of the pulse.", "", ""};
    t["MAGNET"]["in:clock"] = LearnEntry{"Each pulse: the grid stirs and the head moves one cell.", "", ""};
    t["MAGNET"]["in:quench"] = LearnEntry{"Heats everything at once: the grid turns to noise and organises again.", "", ""};
    t["MAGNET"]["in:temp_cv"] = LearnEntry{"CV on the temperature.", "", ""};
    t["MAGNET"]["in:field_cv"] = LearnEntry{"CV on the external field.", "", ""};
    t["MAGNET"]["out:gate"] = LearnEntry{"Gate when the magnet under the head points up.", "", ""};
    t["MAGNET"]["out:mag"] = LearnEntry{"Magnetisation (−1..1): where the whole grid points.", "", ""};
    t["MAGNET"]["out:energy"] = LearnEntry{"Energy per magnet (0 = minimum … 1 = maximum).", "", ""};
    t["MAGNET"]["out:flips"] = LearnEntry{"How much of the grid flipped this pulse (0–1).", "", ""};
    t["ORBIT"]["planets"] = LearnEntry{"How many planets (2 or 3).", "", ""};
    t["ORBIT"]["ratio"] = LearnEntry{"Spacing between orbits: by Kepler's 3rd law, an orbit RATIO times wider takes RATIO^1.5 times longer.", "", ""};
    t["ORBIT"]["ecc"] = LearnEntry{"How flattened the ellipses are (0 = circles). With ECC the orbit shrinks and the period drops (Kepler).", "", ""};
    t["ORBIT"]["mass"] = LearnEntry{"How much the planets pull each other: high, the orbits dissolve into chaos.", "", ""};
    t["ORBIT"]["speed"] = LearnEntry{"The speed of the sky (SPEED 1: planet 1 goes round in ~2 s on a circular orbit).", "", ""};
    t["ORBIT"]["light"] = LearnEntry{"Light-time: the conjunction arrives delayed by the distance between the planets (0 = at once; 1 = up to ~1 s).", "", ""};
    t["ORBIT"]["in:nudge"] = LearnEntry{"A push on planet 1: the orbit changes shape.", "", ""};
    t["ORBIT"]["in:speed_cv"] = LearnEntry{"CV on the speed (+1 = double).", "", ""};
    t["ORBIT"]["out:x1"] = LearnEntry{"Planet 1's X position (−1..1).", "", ""};
    t["ORBIT"]["out:y1"] = LearnEntry{"Planet 1's Y position.", "", ""};
    t["ORBIT"]["out:x2"] = LearnEntry{"Planet 2's X position.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote078() {
    LearnTable& t = learnTableEnMutable();
    t["ORBIT"]["out:y2"] = LearnEntry{"Planet 2's Y position.", "", ""};
    t["ORBIT"]["out:dist"] = LearnEntry{"The distance between planets 1 and 2 (0–1).", "", ""};
    t["ORBIT"]["out:conj"] = LearnEntry{"A pulse at conjunction: planets 1 and 2 aligned with the sun (with light-time).", "", ""};
    t["ORBIT"]["out:peri"] = LearnEntry{"A pulse when planet 1 passes the point nearest the sun.", "", ""};
    t["KEY"]["memory"] = LearnEntry{"How long KEY remembers (2–60 s): short follows modulations quickly; long stays firm in the key.", "", ""};
    t["KEY"]["stability"] = LearnEntry{"How many notes in a row a new key must win to count (1–16): avoids flickering between neighbouring keys.", "", ""};
    t["KEY"]["in:pitch"] = LearnEntry{"The line of whoever plays, in 1 V/oct (only the pitch class counts). SIGNAL-IN → SCOPE.PIT works.", "", ""};
    t["KEY"]["in:gate"] = LearnEntry{"Each gate here is a note (SCOPE.ONS works). Unpatched, a note is counted when the pitch class changes.", "", ""};
    t["KEY"]["in:reset"] = LearnEntry{"Forgets what it heard and goes back to having no key.", "", ""};
    t["KEY"]["out:root"] = LearnEntry{"The tonic, in the QUANTIZER format: patch it into ROOT. It is also the tonic in 1 V/oct.", "", ""};
    t["KEY"]["out:scale"] = LearnEntry{"Major or minor, in the QUANTIZER format: patch it into SCL (Major or natural minor).", "", ""};
    t["KEY"]["out:certainty"] = LearnEntry{"How clear the key is (0–1): the margin to the second most likely key. Real ambiguity (relative keys, chromaticism) gives low certainty.", "", ""};
    t["KEY"]["out:changed"] = LearnEntry{"A pulse when the key changes.", "", ""};
    t["BOUNCE"]["balls"] = LearnEntry{"How many balls bounce (1–3), each dropped from its own height.", "", ""};
    t["BOUNCE"]["gravity"] = LearnEntry{"Gravity, in heights per s² (1–40): more gravity, faster bounces. 9.8 → the first fall lasts ~0.45 s.", "", ""};
    t["BOUNCE"]["elastic"] = LearnEntry{"How much the ball gives back at each bounce (0.3–0.95). Each interval shrinks by this factor: the ball's natural accelerando.", "", ""};
    t["BOUNCE"]["spread"] = LearnEntry{"How far apart the drop heights are: 0 = all together; 1 = very different (the balls do not bounce together).", "", ""};
    t["BOUNCE"]["wind"] = LearnEntry{"Rasgo deviation: at each bounce, the restitution varies by seeded chance — the rhythm is never that of ideal physics.", "", ""};
    t["BOUNCE"]["auto"] = LearnEntry{"On: when the balls stop, they are dropped again — BOUNCE plays by itself forever.", "", ""};
    t["BOUNCE"]["in:drop"] = LearnEntry{"Drops the balls again at once.", "", ""};
    t["BOUNCE"]["in:grav_cv"] = LearnEntry{"CV on gravity: each +0.5 doubles the gravity.", "", ""};
    t["BOUNCE"]["out:gate"] = LearnEntry{"A pulse at every bounce of any ball.", "", ""};
    t["BOUNCE"]["out:accent"] = LearnEntry{"The strength of the last bounce (0–1), held until the next: the accent that falls with the ball.", "", ""};
    t["BOUNCE"]["out:h1"] = LearnEntry{"The height of ball 1 (0–1), as a continuous CV.", "", ""};
    t["BOUNCE"]["out:h2"] = LearnEntry{"The height of ball 2 (0–1).", "", ""};
    t["BOUNCE"]["out:h3"] = LearnEntry{"The height of ball 3 (0–1).", "", ""};
    t["SPRING"]["decay"] = LearnEntry{"How long the spring sustains (loop feedback): higher, longer tail.", "", ""};
    t["SPRING"]["tension"] = LearnEntry{"The spring's tension: the time between repeats, from 25 to 75 ms, and the colour — short and bright or long and dark.", "", ""};
    t["SPRING"]["damp"] = LearnEntry{"The tone: a low-pass in the loop, from 6 kHz (bright) to ~1.2 kHz (dark).", "", ""};
    t["SPRING"]["drip"] = LearnEntry{"How much \"boing\": the allpass dispersion — the lows arrive after the highs, the typical spring chirp.", "", ""};
    t["SPRING"]["mix"] = LearnEntry{"Dry (0) ↔ wet (1) at the OUT output.", "", ""};
    t["SPRING"]["in:in"] = LearnEntry{"The sound to reverberate (mono or stereo, summed into the springs).", "", ""};
    t["SPRING"]["in:kick"] = LearnEntry{"Rasgo deviation: each trigger shakes the tank — a burst of noise goes straight into the springs, the \"crash\" of kicking an amp.", "", ""};
    t["SPRING"]["in:tension_cv"] = LearnEntry{"CV on tension (±0.5 per volt): the spring detunes and groans, without clicks.", "", ""};
    t["SPRING"]["out:out"] = LearnEntry{"The dry/wet mix (MIX). In stereo, one spring per channel.", "", ""};
    t["SPRING"]["out:wet"] = LearnEntry{"Only the spring, without the dry signal.", "", ""};
    t["SHAPE"]["ring"] = LearnEntry{"Mixes IN with IN×MOD (four-quadrant ring-mod).", "", ""};
    t["SHAPE"]["fold"] = LearnEntry{"Amount of folding — a waveshaper that reflects the signal instead of cutting it (a wavefolder).", "", ""};
    t["SHAPE"]["symmetry"] = LearnEntry{"Shifts the centre of the fold — it adds even harmonics (\"buzz\") instead of only odd ones.", "", ""};
    t["SHAPE"]["wrap"] = LearnEntry{"Mixes the triangular fold (it reflects) with dry wrap-around (it cuts and re-enters from the other side).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote079() {
    LearnTable& t = learnTableEnMutable();
    t["SHAPE"]["sat"] = LearnEntry{"Saturation (tanh) after the fold.", "", ""};
    t["SHAPE"]["level"] = LearnEntry{"Output gain (a built-in VCA).", "", ""};
    t["SHAPE"]["drift"] = LearnEntry{"Slow, correlated walk in the amount of folding.", "", ""};
    t["SHAPE"]["in:in"] = LearnEntry{"Audio input to shape.", "", ""};
    t["SHAPE"]["in:mod"] = LearnEntry{"Signal for the ring-mod (multiplied by IN, mixed in via RING).", "", ""};
    t["SHAPE"]["in:fold_mod"] = LearnEntry{"CV that adds to FOLD.", "", ""};
    t["SHAPE"]["out:out"] = LearnEntry{"Audio processed by the ring→fold→wrap→sat→level chain.", "", ""};
    t["SHIFTER"]["shift"] = LearnEntry{"Moves the WHOLE spectrum by so many HERTZ (−2000..2000, +CV on SFT: 1 unit = 1000 Hz). 0 = straight through. Because the shift is in Hz and not a ratio, the partials stop being harmonic → metallic, bell-like.", "Frequency shifter (SSB — single sideband): unlike SHAPE's ring-mod, which gives BOTH sidebands (sum and difference) symmetrically. Here `up` = spectrum + shift, `down` = spectrum − shift, each on its own output.", "A small Δf (5–20 Hz) = a 'phaser' that never closes (the two copies beat slowly). A large Δf = inharmonic clangour."};
    t["SHIFTER"]["feedback"] = LearnEntry{"Part of the `up` output goes back into the input and is shifted again on each pass (the loop is ~5 ms): it lengthens the tail, and with a large SHIFT each attack's trail climbs. A negative `feedback` pulls from `down`. `tanh` in the loop — it never blows up.", "", "SHIFT ~100 Hz + FEEDBACK ~0.9 = each attack leaves a trail that climbs."};
    t["SHIFTER"]["tone"] = LearnEntry{"Tilts the wet (1 pole): <0 it dulls the treble of the shifted signal, >0 it lifts it. 0 = neutral.", "", ""};
    t["SHIFTER"]["drift"] = LearnEntry{"Slow, SEEDED wobble in the Δf (±drift·50 %) — the shift 'breathes', never fixed. Deterministic. 0 = static.", "", ""};
    t["SHIFTER"]["mix"] = LearnEntry{"Dry (IN) ↔ shifted, on BOTH outputs. 0 = bypass.", "", ""};
    t["SHIFTER"]["in:in"] = LearnEntry{"The sound to shift — a voice, a chord, a pad.", "", ""};
    t["SHIFTER"]["in:shift_mod"] = LearnEntry{"CV added to SHIFT, in Hz (1 unit = 1000 Hz). An LFO → a spectrum vibrato.", "", ""};
    t["SHIFTER"]["out:up"] = LearnEntry{"Spectrum + SHIFT (the upper sideband).", "", ""};
    t["SHIFTER"]["out:down"] = LearnEntry{"Spectrum − SHIFT (the lower band). Patch the two into different destinations — the relation between them is the process.", "", ""};
    t["CRUSH"]["rate"] = LearnEntry{"Rate of the internal sample-and-hold (100 Hz–24 kHz, +CV). Low = a coarse staircase + strong aliasing (the 8-bit 'robot voice') — there is NO anti-alias filter, the aliasing IS the sound.", "", "LFO → RATE sweeps the rate: the 'tape-swallow in reverse'."};
    t["CRUSH"]["bits"] = LearnEntry{"Quantises the amplitude to 2^bits levels (round(x·L)/L). bits=1 ≈ a square wave; bits=16 ≈ transparent.", "", "ENVELOPE → BITS: the resolution drops in the tail of the note."};
    t["CRUSH"]["drive"] = LearnEntry{"Gain BEFORE the quantisation — it pushes the signal into overflow (see WRAP).", "", ""};
    t["CRUSH"]["wrap"] = LearnEntry{"How the signal that goes past ±1 behaves: 0 CLIPS (it limits), 1 WRAPS (mod(x+1,2)−1 — integer overflow, a brutal sawtooth), between the two a blend.", "With a high DRIVE + WRAP=1 the signal wraps several times → harmonics up to Nyquist, it aliases (accepted — it is the effect).", ""};
    t["CRUSH"]["glitch"] = LearnEntry{"Probability, per hold-sample, of a FAULT: a stuck sample (it stays at the previous value), a dropout (silence) or a spike (the previous one amplified). It simulates a bad digital connection / a scratched CD.", "Seeded (xorshift) — the same patch sounds the same twice. REPRODUCIBLE damage, unlike a bug.", ""};
    t["CRUSH"]["jitter"] = LearnEntry{"Instability of the S&H's rate — the clock trembles → pitch instability (the digital 'wow'). Seeded.", "", ""};
    t["CRUSH"]["tone"] = LearnEntry{"A 1-pole filter on the output (the reconstruction filter, or the lack of it): <0 low-pass (docile), >0 high-pass (only the high-frequency rubbish), 0 neutral.", "", ""};
    t["CRUSH"]["mix"] = LearnEntry{"Dry ↔ destroyed. 0 = straight through (an exact bypass).", "", ""};
    t["CRUSH"]["in:in"] = LearnEntry{"Audio to destroy. Disconnected + MIX>0 → the S&H samples its own white noise → a lo-fi/glitch noise source.", "", ""};
    t["CRUSH"]["in:rate_mod"] = LearnEntry{"CV added to RATE.", "", ""};
    t["CRUSH"]["in:mix_mod"] = LearnEntry{"CV added to MIX (the damage comes in by dose, via an ENVELOPE).", "", ""};
    t["CRUSH"]["out:out"] = LearnEntry{"The destroyed signal, mixed with the dry by MIX. Safety clamp at ±4.", "", ""};
    t["PARAMETRIC"]["type1"] = LearnEntry{"Type of stage 1: off / low cut / low shelf / peak / high shelf / high cut.", "", ""};
    t["PARAMETRIC"]["freq1"] = LearnEntry{"Centre frequency of stage 1.", "", ""};
    t["PARAMETRIC"]["gain1"] = LearnEntry{"Gain of stage 1 — it only affects shelves and peak, cuts have no gain.", "", ""};
    t["PARAMETRIC"]["q1"] = LearnEntry{"Q of stage 1 — it controls the width on the peak, reinterpreted as \"slope S\" on the shelves (the RBJ formula).", "", ""};
    t["PARAMETRIC"]["slope1"] = LearnEntry{"Slope of stage 1's cut: 12/24/48 dB/octave (1/2/4 cascaded biquads; it only affects the cut types).", "", ""};
    t["PARAMETRIC"]["type2"] = LearnEntry{"Type of stage 2 (the same options as TYPE1).", "", ""};
    t["PARAMETRIC"]["freq2"] = LearnEntry{"Centre frequency of stage 2.", "", ""};
    t["PARAMETRIC"]["gain2"] = LearnEntry{"Gain of stage 2.", "", ""};
    t["PARAMETRIC"]["q2"] = LearnEntry{"Q of stage 2.", "", ""};
    t["PARAMETRIC"]["slope2"] = LearnEntry{"Slope of stage 2's cut.", "", ""};
    t["PARAMETRIC"]["type3"] = LearnEntry{"Type of stage 3.", "", ""};
    t["PARAMETRIC"]["freq3"] = LearnEntry{"Centre frequency of stage 3.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote080() {
    LearnTable& t = learnTableEnMutable();
    t["PARAMETRIC"]["gain3"] = LearnEntry{"Gain of stage 3.", "", ""};
    t["PARAMETRIC"]["q3"] = LearnEntry{"Q of stage 3.", "", ""};
    t["PARAMETRIC"]["slope3"] = LearnEntry{"Slope of stage 3's cut.", "", ""};
    t["PARAMETRIC"]["type4"] = LearnEntry{"Type of stage 4.", "", ""};
    t["PARAMETRIC"]["freq4"] = LearnEntry{"Centre frequency of stage 4.", "", ""};
    t["PARAMETRIC"]["gain4"] = LearnEntry{"Gain of stage 4.", "", ""};
    t["PARAMETRIC"]["q4"] = LearnEntry{"Q of stage 4.", "", ""};
    t["PARAMETRIC"]["slope4"] = LearnEntry{"Slope of stage 4's cut.", "", ""};
    t["PARAMETRIC"]["output"] = LearnEntry{"Output gain, after the 4 stages.", "", ""};
    t["PARAMETRIC"]["drive"] = LearnEntry{"Saturates the output gently, before the safety soft-clip.", "", ""};
    t["PARAMETRIC"]["mix"] = LearnEntry{"Dry ↔ processed.", "", ""};
    t["PARAMETRIC"]["in:in"] = LearnEntry{"Audio input.", "", ""};
    t["PARAMETRIC"]["in:sweep"] = LearnEntry{"1 V/oct CV that shifts the 4 stages TOGETHER, as a group.", "The relation between the bands as process (not an isolated stage) — modulate SWEEP with a slow LFO and the whole EQ \"sweeps\" the spectrum keeping its shape.", ""};
    t["PARAMETRIC"]["in:amount"] = LearnEntry{"CV that scales the 4 gains at the same time.", "", ""};
    t["PARAMETRIC"]["out:out"] = LearnEntry{"Output of the 4 stages in series, with DRIVE/MIX/OUTPUT applied.", "", ""};
    t["GLIDE"]["time"] = LearnEntry{"Time of the glide on the WAY UP — for a change of 1.0 (one octave). 0 = a dry jump.", "It is the base; the fall comes from here multiplied by FALL.", ""};
    t["GLIDE"]["fall"] = LearnEntry{"Asymmetry: fall time = TIME·6^FALL. −1 = a fall 6× faster than the rise; +1 = 6× slower; 0 = symmetric.", "", ""};
    t["GLIDE"]["curve"] = LearnEntry{"Shape of the glide: 0 = linear (constant speed, it arrives at the exact time — MS-20/Minimoog); 1 = exponential (RC, it drags at the arrival).", "The same slope at the start; the exponential decelerates and only touches the target after ~3 TIME.", ""};
    t["GLIDE"]["mode"] = LearnEntry{"0 = it always glides (classic portamento); 1 = only while SLIDE is high (the TB-303's slide, each step decides); 2 = legato (it glides only if GATE stays high through the change; a new gate jumps).", "", ""};
    t["GLIDE"]["in:pitch"] = LearnEntry{"Note CV to lead (1 V/oct or anything). With no cable, the output freezes at the last value.", "", ""};
    t["GLIDE"]["in:slide"] = LearnEntry{"Gate that enables the glide in MODE 1 — bring it from a TRIGSEQ/TURING line for generative slide.", "", ""};
    t["GLIDE"]["in:gate"] = LearnEntry{"Note gate, for MODE 2 (legato): a rising edge = a detached attack (it jumps); sustained = it glides.", "", ""};
    t["GLIDE"]["out:out"] = LearnEntry{"The note CV, now led.", "", ""};
    t["GLIDE"]["out:moving"] = LearnEntry{"High while it is gliding.", "", ""};
    t["GLIDE"]["out:done"] = LearnEntry{"A ~2 ms pulse when it reaches the target — for an accent, a ratchet or a timbre change to react to \"arrived\".", "", ""};
    t["CONTROL"]["scale1"] = LearnEntry{"Attenuverter of channel 1 — gain from −2 to 2 (negative inverts).", "", ""};
    t["CONTROL"]["offset1"] = LearnEntry{"Constant added after SCALE — with SCALE=0 it becomes a manual voltage source.", "", ""};
    t["CONTROL"]["rectify1"] = LearnEntry{"Continuous rectification: 0 passes, 0.5 half-wave (= exactly max(x,0)), 1 full wave.", "", ""};
    t["CONTROL"]["slew1"] = LearnEntry{"Slew time of channel 1 (0-2 s).", "", ""};
    t["CONTROL"]["curve1"] = LearnEntry{"Shape of the slew: 0 linear (constant slope — portamento), 1 exponential (RC — an envelope follower).", "RECT + SLEW = the classic envelope follower (rectify, then low-pass).", ""};
    t["CONTROL"]["scale2"] = LearnEntry{"Attenuverter of channel 2.", "", ""};
    t["CONTROL"]["offset2"] = LearnEntry{"The same as OFFSET1, channel 2.", "", ""};
    t["CONTROL"]["rectify2"] = LearnEntry{"The same as RECT1, channel 2.", "", ""};
    t["CONTROL"]["slew2"] = LearnEntry{"Slew time of channel 2.", "", ""};
    t["CONTROL"]["curve2"] = LearnEntry{"The same as CRV1, channel 2.", "", ""};
    t["CONTROL"]["drift"] = LearnEntry{"Slow opt-in walk in both offsets — it \"humanises\" a standing voltage.", "", ""};
    t["CONTROL"]["sum_mode"] = LearnEntry{"SUM = the sum (with a ceiling) or the average of the two channels.", "", ""};
    t["CONTROL"]["in:in1"] = LearnEntry{"Input of channel 1.", "", ""};
    t["CONTROL"]["in:in2"] = LearnEntry{"Input of channel 2.", "", ""};
    t["CONTROL"]["out:out1"] = LearnEntry{"Processed output of channel 1.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, En
inline void lote081() {
    LearnTable& t = learnTableEnMutable();
    t["CONTROL"]["out:out2"] = LearnEntry{"Processed output of channel 2.", "", ""};
    t["CONTROL"]["out:sum"] = LearnEntry{"out1+out2, sum or average according to SUM.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote082() {
    LearnTable& t = learnTableFrMutable();
    t["FILTER"]["cutoff"] = LearnEntry{"Fréquence de coupure — au-dessus d’elle, le son est atténué.", "Un filtre soustractif retire de l’énergie au-dessus (ou près) de la coupure ; en dessous le signal passe presque inchangé.", "Tournez-le lentement et écoutez le timbre s’assombrir. Puis branchez ENVELOPE.env sur FC — la coupure s’ouvre toute seule à chaque note."};
    t["FILTER"]["resonance"] = LearnEntry{"Relève les fréquences près de la coupure.", "Une résonance élevée pousse le filtre près de l’auto-oscillation — il se met à sonner presque comme un oscillateur.", "Montez RESO près du maximum avec CUT sur une note grave : le filtre commence à chanter tout seul, même sans entrée."};
    t["FILTER"]["spread"] = LearnEntry{"Écarte les 3 sorties (low/center/high) sur des fréquences différentes.", "Ce sont 3 filtres « frères » sur la même base, écartés par SPRD — cela donne un corps multimode sans avoir besoin de 3 modules.", "Comparez la sortie ALL avec SPRD=0 (un seul filtre) et SPRD=1 (trois bien séparés)."};
    t["FILTER"]["drive"] = LearnEntry{"Gain d’entrée — il pousse le signal vers une saturation douce.", "Il sature AVANT le filtre : un grave qui entre saturé change ce qu’il reste à filtrer.", "Montez DRIVE avec un CUT bas : le grave s’étoffe avant d’être coupé."};
    t["FILTER"]["in:in"] = LearnEntry{"Entrée audio à filtrer.", "", ""};
    t["FILTER"]["in:cutoff_mod"] = LearnEntry{"CV (1 V/oct) qui S’AJOUTE au potentiomètre CUT.", "Le câble module la coupure par-dessus la valeur du potentiomètre — tourner CUT fonctionne toujours avec le câble branché (moteur additif).", ""};
    t["FILTER"]["in:res_mod"] = LearnEntry{"CV qui s’ajoute à RESO.", "", ""};
    t["FILTER"]["in:spread_mod"] = LearnEntry{"CV qui s’ajoute à SPRD.", "", ""};
    t["FILTER"]["out:low"] = LearnEntry{"Sortie grave isolée (passe-bas).", "", ""};
    t["FILTER"]["out:center"] = LearnEntry{"Sortie résonante centrale (passe-bande).", "", ""};
    t["FILTER"]["out:high"] = LearnEntry{"Sortie aiguë isolée (passe-haut).", "", ""};
    t["FILTER"]["out:all"] = LearnEntry{"La somme des 3 sorties — la plus utilisée pour sortir du filtre.", "", ""};
    t["FORMANT"]["vowel"] = LearnEntry{"Position dans la suite de voyelles A → E → I → O → U. Chaque voyelle est un ensemble de 5 formants (pics spectraux) ; le potentiomètre interpole entre les voisines.", "Théorie source-filtre (Fant) : la voix est une source × le filtre du conduit vocal ; la voyelle est l’endroit où se trouvent les 5 formants. Données phonétiques d’une voix de basse.", "Branchez SEQUENCE → VOW : une mélodie de voyelles sur un drone."};
    t["FORMANT"]["shift"] = LearnEntry{"Met à l’échelle TOUTES les fréquences de formant (2^(shift·1,5), ≈ 0,35× à 2,8×) — la longueur du conduit vocal : vers le bas = voix grande/grave, vers le haut = voix petite/aiguë.", "C’est le formant shift — il change le timbre de la voix sans changer la hauteur de la source.", ""};
    t["FORMANT"]["res"] = LearnEntry{"Resserre les 5 bandes (largeur ÷ (1 + res·8)). 0 = une coloration subtile ; 1 = des bandes qui chantent/sifflent.", "Q = fréquence ÷ largeur de bande. Avec res élevé et du bruit à l’entrée, chaque voyelle devient 5 sons sinusoïdaux.", "ENVELOPE → RES : la voix se « serre » à l’attaque puis se relâche."};
    t["FORMANT"]["mix"] = LearnEntry{"Sec ↔ résonné. 0 = passage direct.", "", ""};
    t["FORMANT"]["drift"] = LearnEntry{"Chaque formant reçoit un wobble lent et indépendant (±drift·3 %) — la voix respire. Déterministe (des sinus, sans RNG). 0 = statique.", "", ""};
    t["FORMANT"]["vocoder"] = LearnEntry{"Fait passer au mode VOCODER : les GAINS des 5 bandes se mettent à suivre l’énergie du MODULATEUR (le jack MOD) à chaque fréquence de formant, au lieu de la table de voyelle. 0 = FORMANT classique ; 1 = un vocodeur à 5 bandes.", "Vocodeur de Homer Dudley (1938) : (modulateur → un banc de suiveurs d’enveloppe par bande) × (porteuse → un banc de filtres). Ici les 5 bandes de formant sont les bandes du vocodeur — grossier mais vocalique. Sans MOD câblé, aucun effet.", "De la parole dans MOD, un OSC/PAD riche dans IN, VOCODER=1 : le pad « parle ». VOWEL choisit QUELLES 5 fréquences sont vocodées."};
    t["FORMANT"]["in:in"] = LearnEntry{"La PORTEUSE — ce qui va être façonné (un OSC scie, un pad, NOISE). En mode vocodeur c’est la voix « synthétique » qui parle.", "", ""};
    t["FORMANT"]["in:vowel"] = LearnEntry{"CV ajoutée à VOWEL (un LFO, un SEQUENCE, une enveloppe…).", "", ""};
    t["FORMANT"]["in:shift"] = LearnEntry{"CV ajoutée à SHIFT.", "", ""};
    t["FORMANT"]["in:mod"] = LearnEntry{"Le MODULATEUR du vocodeur — le son dont l’enveloppe spectrale va contrôler les 5 bandes (une voix, un DRUM, un enregistrement). Il n’a d’effet qu’avec VOCODER > 0.", "", ""};
    t["FORMANT"]["out:out"] = LearnEntry{"Sec + les 5 bandes, mélangés par MIX, avec un limiteur doux.", "", ""};
    t["VOCODER"]["bands"] = LearnEntry{"Combien de bandes de fréquence (4–20). Peu = un « robot » grossier ; beaucoup (16–20) = de la parole intelligible.", "Vocodeur de Homer Dudley (1938) : l’énergie par bande du MODULATEUR contrôle le gain de la même bande sur la PORTEUSE. Le `FORMANT` fait la même chose avec 5 bandes de voyelle ; celui-ci est le vocodeur dédié, à large bande.", "Une voix dans MOD, un pad/scie dans CAR, BANDS=16 : le pad parle. BANDS=6 = le vocodeur des années 70."};
    t["VOCODER"]["shift"] = LearnEntry{"Décale les fréquences de la SYNTHÈSE par rapport à l’analyse (2^(shift·1,2)) — formant shift : vers le haut = petite voix, vers le bas = grande voix, sans changer la parole.", "", "LFO → rien (ce n’est pas une entrée) ; bougez-le à la main pour une voix qui « grandit » au fil de la phrase."};
    t["VOCODER"]["sibilance"] = LearnEntry{"Quelle part de l’AIGU du modulateur (> ~3,5 kHz) passe DIRECTEMENT — les fricatives (s, f, ch) que l’analyse par bandes ne capte pas. 0 = un cheveu sur la langue ; élevé = parole nette.", "", ""};
    t["VOCODER"]["attack"] = LearnEntry{"Attaque des suiveurs d’enveloppe (1–60 ms). Courte = les consonnes coupent sec ; longue = tout s’adoucit.", "", ""};
    t["VOCODER"]["release"] = LearnEntry{"Relâchement (20–600 ms). Court = staccato/intelligible ; long = les syllabes se fondent l’une dans l’autre (un pad parlé).", "", ""};
    t["VOCODER"]["mix"] = LearnEntry{"Porteuse sèche ↔ vocodée. 0 = bypass.", "", ""};
    t["VOCODER"]["freeze"] = LearnEntry{"Gèle les enveloppes des bandes — la porteuse reste à « dire la dernière syllabe » indéfiniment. Retirez le MOD après le gel et le pad tient.", "", ""};
    t["VOCODER"]["in:carrier"] = LearnEntry{"La PORTEUSE — ce qui va « parler » (une scie riche, un pad, un accord, du bruit). Laissée libre → une scie interne accordable par PIT.", "", ""};
    t["VOCODER"]["in:mod"] = LearnEntry{"Le MODULATEUR — la voix/la parole (ou un DRUM, ou tout son rythmique) dont l’enveloppe spectrale façonne la porteuse.", "", ""};
    t["VOCODER"]["in:pitch"] = LearnEntry{"CV 1 V/oct pour la scie interne (seulement quand CAR est libre).", "", ""};
    t["VOCODER"]["out:out"] = LearnEntry{"La porteuse façonnée par les bandes du modulateur + sibilance, avec softclip.", "", ""};
    t["RESONATOR"]["freq"] = LearnEntry{"Fondamentale du banc de modes (20–5000 Hz, +CV 1 V/oct). Les partiels sont des multiples de celle-ci (étirés par STRC).", "", ""};
    t["RESONATOR"]["structure"] = LearnEntry{"Les rapports des partiels : 0 exactement harmonique (1, 2, 3…), jusqu’à 1 étiré/inharmonique (k·√(1+B·k²) — la rigidité d’une barre/cloche/corde épaisse).", "La même formule d’étirement qu’ADDITIVE.stretch.", ""};
    t["RESONATOR"]["partials"] = LearnEntry{"Combien de modes dans le banc (1–24). 1 = presque un FILTER BP très résonant.", "", ""};
    t["RESONATOR"]["decay"] = LearnEntry{"Temps de résonance (le Q des résonateurs) : court = un pluck, long = un archet/drone. Il n’auto-oscille jamais (pôles < 1).", "", ""};
    t["RESONATOR"]["damp"] = LearnEntry{"Amortissement des AIGUS dans la résonance — les partiels hauts décroissent avant les graves (une vraie corde : attaque brillante, queue sombre).", "", ""};
    t["RESONATOR"]["tilt"] = LearnEntry{"Inclinaison spectrale des amplitudes : <0 grave fort (la sortie LOW domine), >0 aigu fort (HIGH domine), 0 plat. **Balayer TILT croise LOW↔HIGH** — la relation entre les sorties est le processus (Three Sisters).", "", "RESONATOR.low → MIXER et .high → SWIRL ; balayez TILT et écoutez l’énergie migrer entre les destinations."};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote083() {
    LearnTable& t = learnTableFrMutable();
    t["RESONATOR"]["position"] = LearnEntry{"Où l’excitation « frappe » — un peigne sur l’entrée qui annule certains partiels (le point de pincement d’une corde ; 0,5 = pas d’harmoniques paires).", "", ""};
    t["RESONATOR"]["mix"] = LearnEntry{"Sec (l’excitation brute) ↔ résonné. 0 = bypass exact.", "", ""};
    t["RESONATOR"]["in:in"] = LearnEntry{"L’EXCITATION — frappez avec ce que vous voulez (un DRUM, NOISE, une voix) ; l’attaque du son devient une mailloche. Laissée libre → un bruit interne de −36 dB frotte le banc à l’archet (mode autonome — le chant d’un verre).", "", ""};
    t["RESONATOR"]["in:strike"] = LearnEntry{"Exciteur intégré : chaque front montant injecte une rafale de bruit de ~3 ms (une mailloche). TRIGSEQ → STRK = le banc joue un rythme.", "", ""};
    t["RESONATOR"]["in:freq_mod"] = LearnEntry{"CV 1 V/oct ajoutée à FREQ.", "", ""};
    t["RESONATOR"]["out:low"] = LearnEntry{"Somme du tiers grave des partiels (avec MIX).", "", ""};
    t["RESONATOR"]["out:mid"] = LearnEntry{"Le tiers du milieu.", "", ""};
    t["RESONATOR"]["out:high"] = LearnEntry{"Le tiers aigu — il croise LOW quand vous balayez TILT.", "", ""};
    t["WASP"]["cutoff"] = LearnEntry{"Fréquence de coupure.", "", ""};
    t["WASP"]["resonance"] = LearnEntry{"Résonance — près de 1 le filtre auto-oscille, plus « anché » que le FILTER ordinaire.", "", ""};
    t["WASP"]["mode"] = LearnEntry{"LP ↔ BP ↔ HP.", "", ""};
    t["WASP"]["drive"] = LearnEntry{"Gain d’entrée — il pousse le signal vers l’écrêteur AVANT le filtre.", "", ""};
    t["WASP"]["grit"] = LearnEntry{"Coude de l’écrêteur dans la boucle — plus de GRIT, plus tôt et plus dur il écrête.", "Étudié d’après l’EDP Wasp (1978) : un inverseur CMOS 4069 utilisé comme gain dans un Sallen-Key non linéaire.", ""};
    t["WASP"]["bias"] = LearnEntry{"Plafond asymétrique — il ajoute des harmoniques paires (plus de « buzz ») et bloque la DC.", "", ""};
    t["WASP"]["drift"] = LearnEntry{"Marche lente et corrélée dans la coupure/résonance.", "", ""};
    t["WASP"]["in:in"] = LearnEntry{"Entrée audio.", "", ""};
    t["WASP"]["in:cutoff_mod"] = LearnEntry{"CV qui s’ajoute à CUT.", "", ""};
    t["WASP"]["in:res_mod"] = LearnEntry{"CV qui s’ajoute à RESO.", "", ""};
    t["WASP"]["out:out"] = LearnEntry{"Sortie filtrée/écrêtée.", "", ""};
    t["LPG"]["mode"] = LearnEntry{"Crossfade filtre↔VCA — 0 filtre seul, 1 VCA seul, 0,5 les deux pleinement actifs (le LPG classique, il se ferme complètement quand l’enveloppe tombe à 0).", "", ""};
    t["LPG"]["response"] = LearnEntry{"Temps de la queue après la frappe (~30 ms à 2,5 s) — la « mémoire » de la LDR simulée.", "Elle monte vite (~2 ms) toujours ; elle descend lentement et freine près de 0 — une réponse de vactrol asymétrique, pas une enveloppe symétrique ordinaire.", ""};
    t["LPG"]["offset"] = LearnEntry{"Ouverture de repos — à quel point le LPG reste ouvert même sans frappe.", "", ""};
    t["LPG"]["resonance"] = LearnEntry{"Résonance du filtre à 2 pôles.", "", ""};
    t["LPG"]["bounce"] = LearnEntry{"Dépassement après la frappe — une sinusoïde amortie s’ajoute à l’enveloppe juste après le STRIKE, simulant le « rebond » du vactrol.", "", ""};
    t["LPG"]["drift"] = LearnEntry{"Marche lente et corrélée dans la queue de réponse.", "", ""};
    t["LPG"]["in:in"] = LearnEntry{"Entrée audio à frapper.", "", ""};
    t["LPG"]["in:strike"] = LearnEntry{"Trigger — il ouvre l’enveloppe au front montant, la « frappe ».", "", ""};
    t["LPG"]["in:cv"] = LearnEntry{"CV qui s’ajoute à STRIKE — elle ouvre le LPG de l’extérieur, sans trigger.", "", ""};
    t["LPG"]["out:out"] = LearnEntry{"Audio × l’enveloppe de vactrol — le timbre plucky de la côte ouest.", "", ""};
    t["VCA"]["level1"] = LearnEntry{"Gain manuel du canal 1.", "gain = LVL1 + CV1_AMOUNT · cv1 — le potentiomètre reste vivant avec une CV branchée (une somme par PORT, pas par connectToParameter).", ""};
    t["VCA"]["cv1_amount"] = LearnEntry{"Atténuverseur de l’entrée CV1 (−1..1) — il s’ajoute à LVL1.", "", ""};
    t["VCA"]["response1"] = LearnEntry{"0 = linéaire (bon pour additionner de la CV), 1 = exponentiel (« dB-linéaire », bon pour le volume audio).", "gain_final = gain^(1+3·resp).", ""};
    t["VCA"]["in:in1"] = LearnEntry{"Entrée audio ou CV du canal 1.", "", ""};
    t["VCA"]["in:cv1"] = LearnEntry{"CV de contrôle du gain du canal 1.", "", ""};
    t["VCA"]["out:out1"] = LearnEntry{"Sortie du canal 1.", "", ""};
    t["VCA"]["level2"] = LearnEntry{"Gain manuel du canal 2 (comme le canal 1).", "", ""};
    t["VCA"]["cv2_amount"] = LearnEntry{"Atténuverseur de l’entrée CV2 (−1..1) — il s’ajoute à LVL2.", "", ""};
    t["VCA"]["response2"] = LearnEntry{"Comme RSP1, pour le canal 2.", "", ""};
    t["VCA"]["in:in2"] = LearnEntry{"Entrée audio ou CV du canal 2.", "", ""};
    t["VCA"]["in:cv2"] = LearnEntry{"CV de contrôle du gain du canal 2.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote084() {
    LearnTable& t = learnTableFrMutable();
    t["VCA"]["out:out2"] = LearnEntry{"Sortie du canal 2.", "", ""};
    t["VCA"]["saturation"] = LearnEntry{"La couleur de la paire différentielle (OTA) : sature l’ENTRÉE avant le gain, donc le caractère ne dépend pas du volume. 0 = le VCA propre habituel ; 1 = bien saturé (avec anti-repliement).", "", ""};
    t["VCA"]["drift"] = LearnEntry{"Oscillation lente et corrélée dans les deux gains (±~3 % au maximum) — « le VCA respire ».", "", ""};
    t["VCA"]["out:sum"] = LearnEntry{"out1 + out2, avec un plafond doux — un mini-mixeur 2 canaux offert.", "", ""};
    t["VCA4"]["level1"] = LearnEntry{"Gain manuel du canal 1 (le potentiomètre auquel CV1 s’ajoute — modulation par PORT, le potentiomètre reste vivant).", "Un banc de 4 VCA + un mixeur — Mutable Veils / Intellijel Quad VCA. Le `VCA` (#20) est double ; celui-ci est le banc pour un gros patch.", ""};
    t["VCA4"]["cv1_amt"] = LearnEntry{"Atténuverseur de CV1 (−1..1) — il s’ajoute à LVL1. Négatif INVERSE l’action de la CV.", "", ""};
    t["VCA4"]["in:in1"] = LearnEntry{"Audio (ou CV) du canal 1.", "", ""};
    t["VCA4"]["in:cv1"] = LearnEntry{"CV du gain du canal 1.", "", ""};
    t["VCA4"]["out:out1"] = LearnEntry{"Sortie du canal 1.", "", ""};
    t["VCA4"]["level2"] = LearnEntry{"Gain manuel du canal 2.", "", ""};
    t["VCA4"]["cv2_amt"] = LearnEntry{"Atténuverseur de CV2.", "", ""};
    t["VCA4"]["in:in2"] = LearnEntry{"Audio du canal 2.", "", ""};
    t["VCA4"]["in:cv2"] = LearnEntry{"CV du gain du canal 2.", "", ""};
    t["VCA4"]["out:out2"] = LearnEntry{"Sortie du canal 2.", "", ""};
    t["VCA4"]["level3"] = LearnEntry{"Gain manuel du canal 3.", "", ""};
    t["VCA4"]["cv3_amt"] = LearnEntry{"Atténuverseur de CV3.", "", ""};
    t["VCA4"]["in:in3"] = LearnEntry{"Audio du canal 3.", "", ""};
    t["VCA4"]["in:cv3"] = LearnEntry{"CV du gain du canal 3.", "", ""};
    t["VCA4"]["out:out3"] = LearnEntry{"Sortie du canal 3.", "", ""};
    t["VCA4"]["level4"] = LearnEntry{"Gain manuel du canal 4.", "", ""};
    t["VCA4"]["cv4_amt"] = LearnEntry{"Atténuverseur de CV4.", "", ""};
    t["VCA4"]["in:in4"] = LearnEntry{"Audio du canal 4.", "", ""};
    t["VCA4"]["in:cv4"] = LearnEntry{"CV du gain du canal 4.", "", ""};
    t["VCA4"]["out:out4"] = LearnEntry{"Sortie du canal 4.", "", ""};
    t["VCA4"]["curve"] = LearnEntry{"PARTAGÉ : 0 = linéaire (bon pour additionner de la CV), 1 = exponentiel (dB-linéaire, bon pour le volume audio perçu). `gain^(1+3·curve)`.", "", ""};
    t["VCA4"]["mix_gain"] = LearnEntry{"Gain de la sortie MIX (0–2×) — la somme des 4 canaux avec un plafond doux. Un mixeur 4 canaux offert.", "", ""};
    t["VCA4"]["drift"] = LearnEntry{"Oscillation lente et SEMÉE dans les 4 gains (±~3 %) — le banc respire. Déterministe. 0 = statique.", "", ""};
    t["VCA4"]["out:mix"] = LearnEntry{"Somme des 4 canaux × MIXG, avec un plafond doux.", "", ""};
    t["VCA4"]["in:chain"] = LearnEntry{"CHAIN : audio ajouté au mix avant MIXG.", "Enchaîne deux VCA4 : le MIX de l’un dans le CHAIN de l’autre donne 8 canaux sur une sortie.", ""};
    t["VCA4"]["in:mixcv"] = LearnEntry{"MXCV : CV du gain du mix — branchée, MIXG est multiplié par la CV (0..1).", "Une ENVELOPPE ou un LFO ici fait le fondu des 4 canaux à la fois.", ""};
    t["DYNAMICS"]["thresh"] = LearnEntry{"Seuil : au-dessus (compresseur) le son est baissé ; en dessous (gate) le son est fermé. −48 à 0 dB ; la CV THR ajoute ±24 dB.", "Le détecteur compare le niveau qu’il entend au seuil, en dB — la courbe statique du compresseur (Giannoulis, Massberg et Reiss, 2012).", ""};
    t["DYNAMICS"]["ratio"] = LearnEntry{"De combien il baisse : 4 = chaque 4 dB au-dessus du seuil deviennent 1. Au maximum (20) il devient limiteur : rien ne passe le seuil. En GATE, de combien il ferme en dessous.", "", ""};
    t["DYNAMICS"]["attack"] = LearnEntry{"À quelle vitesse il commence à baisser quand le son passe le seuil (0,1–200 ms). Rapide coupe le coup ; lent laisse passer l’attaque et comprime le corps.", "", "Attaque ~20 ms sur un DRUM : le coup passe et la queue est tenue — plus de « punch »."};
    t["DYNAMICS"]["release"] = LearnEntry{"À quelle vitesse il relâche ensuite (5 ms–2 s). Trop court fait « pomper » le son ; long tient la réduction entre les notes.", "", ""};
    t["DYNAMICS"]["knee"] = LearnEntry{"Genou : 0 = la compression commence d’un coup au seuil ; jusqu’à 12 dB = elle commence peu à peu avant, plus transparente.", "", ""};
    t["DYNAMICS"]["makeup"] = LearnEntry{"Gain de compensation après la compression (0–24 dB) : rend le niveau qu’elle a pris.", "", ""};
    t["DYNAMICS"]["side_mix"] = LearnEntry{"Ce que le détecteur ENTEND : 0 = l’entrée elle-même ; 1 = SIDE (n’importe quel câble). Entre les deux, un mélange. Sans SIDE branché, il entend toujours l’entrée.", "C’est ainsi qu’un son en fait baisser un autre (ducking) : la grosse caisse dans SIDE, la nappe dans IN.", "DRUM → SIDE, un CHORD → IN, SIDE = 1 : l’accord respire au rythme de la grosse caisse."};
    t["DYNAMICS"]["detect"] = LearnEntry{"RMS allumé : le détecteur entend l’énergie moyenne (~10 ms) — il réagit au corps du son, plus musical. Éteint : la crête — il réagit à chaque coup.", "", ""};
    t["DYNAMICS"]["mode"] = LearnEntry{"GATE allumé : il devient un noise gate (expanseur vers le bas) — il ferme ce qui reste sous le seuil. Éteint : compresseur.", "", ""};
    t["DYNAMICS"]["breath"] = LearnEntry{"Écart Rasgo : le relâchement suit l’intervalle entre les coups qu’il entend — la compression respire au tempo de la musique. 0 = relâchement fixe.", "Il mesure le temps d’un coup au suivant et porte le relâchement vers ~60 % de cet intervalle, en proportion de BRTH.", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote085() {
    LearnTable& t = learnTableFrMutable();
    t["DYNAMICS"]["drift"] = LearnEntry{"Écart Rasgo : à chaque coup, attaque et relâchement varient un peu (jusqu’à une octave de temps) par un hasard SEMÉ — le pompage n’est jamais mécanique. 0 = fixe. Déterministe.", "", ""};
    t["DYNAMICS"]["in:in"] = LearnEntry{"Le son à compresser (mono ou stéréo — les canaux sont détectés ensemble). Sans câble, le module reste muet, comme le VCA.", "", ""};
    t["DYNAMICS"]["in:side"] = LearnEntry{"Sidechain : n’importe quel signal que le détecteur doit entendre (avec SIDE proche de 1). Sans IN et avec SIDE, les sorties ENV et GR continuent de bouger — le module devient générateur de modulation.", "", ""};
    t["DYNAMICS"]["in:thr"] = LearnEntry{"CV ajoutée au seuil : −1..+1 = −24..+24 dB.", "", ""};
    t["DYNAMICS"]["out:out"] = LearnEntry{"L’entrée, compressée (ou fermée par le gate), avec le GAIN.", "", ""};
    t["DYNAMICS"]["out:env"] = LearnEntry{"Le niveau que le détecteur entend, comme signal de contrôle 0–1 (−60..0 dB), avec la même balistique ATK/REL. Un suiveur d’enveloppe.", "", "ENV → CUT d’un FILTER : le filtre s’ouvre avec la force de ce que le détecteur entend."};
    t["DYNAMICS"]["out:gr"] = LearnEntry{"De combien il baisse en ce moment, comme signal 0–1 (0..24 dB de réduction). Écart Rasgo : la compression devient modulation.", "", "GR → un VCA inversé sur un autre son : l’un monte quand l’autre est compressé."};
    t["ARP"]["chord"] = LearnEntry{"L’accord à arpéger — les 10 formes du CHORD : unisson, octaves, quinte, majeur, mineur, sus4, maj7, min7, dim, add9. La CV CHD s’ajoute.", "", ""};
    t["ARP"]["inversion"] = LearnEntry{"Renversement (0–3) : les notes les plus graves montent d’une octave — le même accord avec une autre note en bas.", "", ""};
    t["ARP"]["octaves"] = LearnEntry{"Combien d’octaves l’arpège parcourt (1–4).", "", ""};
    t["ARP"]["mode"] = LearnEntry{"Le chemin à travers les notes : 0 monte, 1 descend, 2 aller-retour, 3 aller-retour en répétant les extrémités, 4 aléatoire, 5 mélangé (chaque cycle une permutation), 6 diverger (du centre vers l’extérieur), 7 converger (de l’extérieur vers le centre).", "Aléatoire et mélangé sont SEMÉS : le même patch joue la même séquence. Diverger/converger est un écart Rasgo.", ""};
    t["ARP"]["skip"] = LearnEntry{"Écart Rasgo : chance d’une pause à chaque pas (0–1) — l’arpège respire. Semé : déterministe.", "", "SKIP ~0,3 avec le mode mélangé : une ligne qui semble improvisée."};
    t["ARP"]["rate"] = LearnEntry{"Vitesse de l’horloge interne (0,01–40 Hz), utilisée quand CLK est libre — l’ARP sonne au chargement.", "", ""};
    t["ARP"]["gate_len"] = LearnEntry{"Durée de chaque note, en fraction du pas (5–95 %).", "", ""};
    t["ARP"]["in:clock"] = LearnEntry{"Horloge externe : une note par impulsion. Libre → l’horloge interne (RATE).", "", "CLOCK.euclid → CLK : l’arpège en rythme euclidien."};
    t["ARP"]["in:reset"] = LearnEntry{"Revient au début du cycle au pas suivant.", "", ""};
    t["ARP"]["in:root"] = LearnEntry{"La tonique en 1 V/oct. Elle accepte directement la sortie ROOT du HARMONY : l’arpège suit la progression (écart Rasgo).", "", "HARMONY.root → ROOT, HARMONY.advance ← une CLOCK lente : une progression arpégée."};
    t["ARP"]["in:chord_cv"] = LearnEntry{"CV ajoutée au CHORD : chaque 1/9 change de forme.", "", ""};
    t["ARP"]["out:pitch"] = LearnEntry{"La note courante en 1 V/oct. Branchez-la sur le PITCH d’un OSC, d’une WAVETABLE, d’une STRING…", "", ""};
    t["ARP"]["out:gate"] = LearnEntry{"Le gate de chaque note (rien sur les pas sautés par SKIP). Branchez-le sur un ENVELOPE ou le TRIG d’une voix.", "", ""};
    t["ARP"]["out:eos"] = LearnEntry{"Une impulsion au début de chaque cycle de l’arpège.", "", "EOS → ADVANCE du HARMONY : l’accord change à chaque tour de l’arpège."};
    t["MOUSSE"]["stiff"] = LearnEntry{"La rigidité de la mousse : molle (s’enfonce beaucoup) ↔ dure (s’enfonce peu).", "", ""};
    t["MOUSSE"]["visc"] = LearnEntry{"La viscosité : le temps de la partie lente (0,05–8 s) — combien le fluide met à s’écouler.", "", ""};
    t["MOUSSE"]["slow"] = LearnEntry{"Quelle part de la déformation est lente (fluide) et quelle part instantanée (ressort) : 0 = caoutchouc, 1 = mousse à mémoire.", "", ""};
    t["MOUSSE"]["recover"] = LearnEntry{"Combien de fois plus lentement elle revient qu’elle ne s’enfonce (1–8).", "", ""};
    t["MOUSSE"]["force"] = LearnEntry{"La force de chaque coup (HIT ou les touches autonomes).", "", ""};
    t["MOUSSE"]["fatigue"] = LearnEntry{"Écart Rasgo : chaque coup ramollit un peu la mousse, qui redurcit en ~6 s — des coups répétés s’enfoncent de plus en plus.", "", ""};
    t["MOUSSE"]["rate"] = LearnEntry{"Sans HIT branché, la mousse est touchée seule à cette vitesse (0,05–4 Hz), avec une force qui varie par hasard semé.", "", ""};
    t["MOUSSE"]["in:hit"] = LearnEntry{"Chaque déclenchement est une poussée qui décroît en ~80 ms.", "", ""};
    t["MOUSSE"]["in:press"] = LearnEntry{"Pression continue (0–1) : un doigt posé sur la mousse.", "", ""};
    t["MOUSSE"]["out:depth"] = LearnEntry{"À quel point la mousse est enfoncée (0–1) : une enveloppe molle.", "", ""};
    t["MOUSSE"]["out:speed"] = LearnEntry{"La vitesse de la déformation (0–1) : haute au coup, basse au retour lent.", "", ""};
    t["MOUSSE"]["out:rest"] = LearnEntry{"Gate actif tant que la mousse est au repos.", "", ""};
    t["PENDULUM"]["energy"] = LearnEntry{"L’énergie du lancer : d’un balancement doux (régulier) jusqu’à la tête en bas (chaos, le bras du bas fait des tours).", "", ""};
    t["PENDULUM"]["ratio"] = LearnEntry{"La longueur du bras du bas par rapport à celui du haut (0,3–2).", "", ""};
    t["PENDULUM"]["mass"] = LearnEntry{"La masse du bas par rapport à celle du haut (0,2–3).", "", ""};
    t["PENDULUM"]["speed"] = LearnEntry{"L’échelle de temps : 1 = un pendule d’1 m sur Terre (~2 s par oscillation).", "", ""};
    t["PENDULUM"]["damp"] = LearnEntry{"Le frottement : use l’énergie peu à peu.", "", ""};
    t["PENDULUM"]["auto"] = LearnEntry{"Écart Rasgo : quand l’énergie tombe à un cinquième, une poussée semée relance le mouvement — le pendule ne s’arrête jamais.", "", ""};
    t["PENDULUM"]["in:kick"] = LearnEntry{"Chaque déclenchement pousse le bras du bas : plus d’énergie, plus de chaos.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote086() {
    LearnTable& t = learnTableFrMutable();
    t["PENDULUM"]["in:speed_cv"] = LearnEntry{"CV sur la vitesse : chaque +1 la double.", "", ""};
    t["PENDULUM"]["out:x1"] = LearnEntry{"Position horizontale de l’extrémité du haut (−1..1).", "", ""};
    t["PENDULUM"]["out:y1"] = LearnEntry{"Position verticale de l’extrémité du haut (−1..1).", "", ""};
    t["PENDULUM"]["out:x2"] = LearnEntry{"Position horizontale de l’extrémité du bas (−1..1) — la plus chaotique.", "", ""};
    t["PENDULUM"]["out:y2"] = LearnEntry{"Position verticale de l’extrémité du bas (−1..1).", "", ""};
    t["PENDULUM"]["out:cross"] = LearnEntry{"Une impulsion quand l’extrémité du bas passe au milieu : le rythme du balancement.", "", ""};
    t["PENDULUM"]["out:flip"] = LearnEntry{"Une impulsion quand le bras du bas passe par-dessus : le signe du chaos.", "", ""};
    t["PRISM"]["disp"] = LearnEntry{"La dispersion : combien la couleur la plus lente est retardée (0–400 ms).", "", ""};
    t["PRISM"]["curve"] = LearnEntry{"Quelle couleur avance le plus lentement : +1 les aigus (comme le verre), −1 les graves (dispersion anormale, écart Rasgo), 0 toutes égales.", "", ""};
    t["PRISM"]["spread"] = LearnEntry{"L’éventail stéréo : graves à gauche, aigus à droite — l’arc-en-ciel dans l’espace.", "", ""};
    t["PRISM"]["feedback"] = LearnEntry{"Écart Rasgo : chaque couleur revient dans le prisme — des échos qui se séparent en couleurs à chaque tour.", "", ""};
    t["PRISM"]["mix"] = LearnEntry{"Sec (0) ↔ mouillé (1) sur la sortie OUT.", "", ""};
    t["PRISM"]["in:in"] = LearnEntry{"Le son à décomposer (mono ou stéréo, sommé).", "", ""};
    t["PRISM"]["in:disp_cv"] = LearnEntry{"CV sur la dispersion (±200 ms par volt).", "", ""};
    t["PRISM"]["out:out"] = LearnEntry{"Le mélange sec/mouillé (MIX), avec l’éventail stéréo.", "", ""};
    t["PRISM"]["out:wet"] = LearnEntry{"Seulement les couleurs, sans le signal sec.", "", ""};
    t["CELL"]["rule"] = LearnEntry{"La règle de l’automate (0–255, Wolfram) : comment chaque cellule naît de son voisinage. 30 et 110 sont chaotiques ; 90 dessine des triangles ; 184 avance comme un trafic.", "", ""};
    t["CELL"]["cells"] = LearnEntry{"Combien de cellules a la ligne (8–24). La ligne est circulaire : la dernière est voisine de la première.", "", ""};
    t["CELL"]["head"] = LearnEntry{"Où la tête lit la ligne : la cellule dessous donne le gate ; les trois suivantes choisissent la note.", "", ""};
    t["CELL"]["rate"] = LearnEntry{"Vitesse de l’horloge interne (0,05–30 Hz), utilisée quand CLK est libre — une génération par impulsion. CELL sonne au chargement.", "", ""};
    t["CELL"]["mutate"] = LearnEntry{"Écart Rasgo : chance, à chaque génération, d’inverser une cellule (semée). La règle ne se fige jamais tout à fait.", "", ""};
    t["CELL"]["range"] = LearnEntry{"Octaves supplémentaires (0–2) : chacune entre quand la cellule suivante est vivante. 0 = seulement les 8 degrés de la pentatonique.", "", ""};
    t["CELL"]["gate_len"] = LearnEntry{"Durée de chaque gate, en fraction du pas (5–95 %).", "", ""};
    t["CELL"]["in:clock"] = LearnEntry{"Horloge externe : une génération par impulsion. Libre → l’horloge interne (RATE).", "", ""};
    t["CELL"]["in:reset"] = LearnEntry{"Tire une nouvelle ligne (semée) et recommence.", "", ""};
    t["CELL"]["in:rule_cv"] = LearnEntry{"CV ajoutée à la règle : 0–1 parcourt les 256 règles.", "", ""};
    t["CELL"]["out:pitch"] = LearnEntry{"La note en 1 V/oct : les trois cellules après la tête, lues comme un nombre binaire, choisissent un degré de la pentatonique majeure.", "", ""};
    t["CELL"]["out:gate"] = LearnEntry{"Gate quand la cellule sous la tête est vivante.", "", ""};
    t["CELL"]["out:density"] = LearnEntry{"La fraction de cellules vivantes (0–1) : une CV qui suit la vie de la ligne.", "", ""};
    t["CELL"]["out:eos"] = LearnEntry{"Une impulsion quand la ligne meurt ou s’arrête et renaît d’elle-même.", "", ""};
    t["MARKOV"]["temp"] = LearnEntry{"Écart Rasgo : la température du tirage. 0 = toujours la transition la plus probable (répète ce qu’il a appris) ; 1 = les probabilités apprises ; 2 = presque uniforme (invente).", "", ""};
    t["MARKOV"]["memory"] = LearnEntry{"Combien il se souvient : 1 = n’oublie jamais ; près de 0 = les anciennes transitions s’effacent et la chaîne suit ce qui joue maintenant.", "", ""};
    t["MARKOV"]["octave"] = LearnEntry{"Transpose la sortie par octaves (−2..+2).", "", ""};
    t["MARKOV"]["rate"] = LearnEntry{"Vitesse de l’horloge interne (0,05–30 Hz), quand CLK est libre. MARKOV sonne au chargement, en marche pentatonique.", "", ""};
    t["MARKOV"]["gate_len"] = LearnEntry{"Durée de chaque note, en fraction du pas (5–95 %).", "", ""};
    t["MARKOV"]["learn"] = LearnEntry{"Activé : apprend ce qui arrive sur LRN.P/LRN.G. Désactivé : fige ce qu’il a appris et ne fait qu’improviser.", "", ""};
    t["MARKOV"]["in:clock"] = LearnEntry{"Horloge externe : une note par impulsion. Libre → l’horloge interne (RATE).", "", ""};
    t["MARKOV"]["in:learn_pitch"] = LearnEntry{"La hauteur à apprendre, en 1 V/oct (seule la classe de hauteur compte : 12 notes).", "", ""};
    t["MARKOV"]["in:learn_gate"] = LearnEntry{"Chaque gate ici lit LRN.P et compte une transition de la note précédente vers celle-ci.", "", ""};
    t["MARKOV"]["in:reset"] = LearnEntry{"Oublie tout et revient à la marche pentatonique.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote087() {
    LearnTable& t = learnTableFrMutable();
    t["MARKOV"]["out:pitch"] = LearnEntry{"La note improvisée en 1 V/oct, dans l’octave de la dernière note apprise.", "", ""};
    t["MARKOV"]["out:gate"] = LearnEntry{"Le gate de chaque note improvisée.", "", ""};
    t["MARKOV"]["out:surprise"] = LearnEntry{"Écart Rasgo : à quel point la note jouée était improbable (0 = l’attendue, 1 = la plus rare). Une CV pour faire bouger le reste du patch.", "", ""};
    t["COHERENCE"]["window"] = LearnEntry{"Combien de notes la COHÉRENCE retient pour mesurer l’ordre (4–32).", "", ""};
    t["COHERENCE"]["threshold"] = LearnEntry{"À partir de quel ordre la ligne compte comme trop prévisible (0–1). Au-dessus, la pression monte.", "", ""};
    t["COHERENCE"]["patience"] = LearnEntry{"Combien de notes prévisibles d’affilée avant la rupture (1–16). La pression monte de 1/PAC par note ; une note imprévisible la coupe de moitié.", "", ""};
    t["COHERENCE"]["scar"] = LearnEntry{"La cicatrice : pendant combien de notes après une rupture la pression ne monte pas (0–16).", "", ""};
    t["COHERENCE"]["in:pitch"] = LearnEntry{"La ligne à écouter, en 1 V/oct (seule la classe de hauteur compte : 12 notes).", "", ""};
    t["COHERENCE"]["in:gate"] = LearnEntry{"Chaque gate ici est une note. Sans câble, une note est comptée quand la classe de hauteur change.", "", ""};
    t["COHERENCE"]["in:reset"] = LearnEntry{"Oublie la fenêtre et remet la pression à zéro.", "", ""};
    t["COHERENCE"]["out:order"] = LearnEntry{"L’ordre de la ligne (0–1) : 1 = toujours la même note ; 0 = les 12 également. C’est 1 moins l’entropie de Shannon de la fenêtre.", "", ""};
    t["COHERENCE"]["out:pressure"] = LearnEntry{"La pression accumulée (0–1) : elle monte avec un ordre soutenu et devient l’impulsion COLLAPSE à la rupture.", "", ""};
    t["COHERENCE"]["out:collapse"] = LearnEntry{"Une impulsion quand l’ordre rompt — pour remettre à zéro un séquenceur, lancer un pendule, ouvrir un filtre.", "", ""};
    t["COHERENCE"]["out:surprise"] = LearnEntry{"À quel point la note qui vient de sonner était rare, dans la fenêtre avant elle (0 = la plus courante, 1 = jamais entendue).", "", ""};
    t["LADDER"]["cutoff"] = LearnEntry{"La fréquence de coupure (20 Hz–20 kHz). Le pic de résonance tombe exactement ici, quel que soit DIODE.", "", ""};
    t["LADDER"]["resonance"] = LearnEntry{"La rétroaction de l’échelle : le pic à la coupure grandit et, près de 1, l’échelle auto-oscille en une sinusoïde accordée sur CUT. RESO 1 est le seuil calculé pour chaque DIODE.", "", ""};
    t["LADDER"]["drive"] = LearnEntry{"Pousse l’entrée contre la saturation de la boucle (jusqu’à ≈ +18 dB) : le son se comprime et s’épaissit ; le niveau de sortie est compensé.", "", ""};
    t["LADDER"]["comp"] = LearnEntry{"Compensation du grave : quand la résonance monte, l’échelle perd son grave. À 1 le gain du grave revient à 1 quel que soit RESO ; à 0 le grave s’enfonce comme dans l’échelle d’origine.", "", ""};
    t["LADDER"]["diode"] = LearnEntry{"Le couplage entre les échelons : 0 = transistor (échelons isolés, rond) ; 1 = diode (chaque échelon charge son voisin, acide) ; entre les deux, des échelles qui n’existent pas en circuit.", "", ""};
    t["LADDER"]["in:in"] = LearnEntry{"L’audio à filtrer.", "", ""};
    t["LADDER"]["in:cutoff_mod"] = LearnEntry{"CV sur la coupure, 1 V/oct : une enveloppe ici fait la basse soustractive ; une note ici accorde l’auto-oscillation.", "", ""};
    t["LADDER"]["in:res_mod"] = LearnEntry{"CV ajoutée à RESO.", "", ""};
    t["LADDER"]["out:lp4"] = LearnEntry{"Passe-bas 24 dB/oct (les quatre échelons).", "", ""};
    t["LADDER"]["out:lp2"] = LearnEntry{"Passe-bas 12 dB/oct (la prise du 2e échelon, avec la même rétroaction) : plus brillant, même résonance.", "", ""};
    t["ACCENT"]["metric"] = LearnEntry{"Poids de la cause MÉTRIQUE : le 1er temps de chaque CYCLE de notes est fort ; les autres pèsent selon la hiérarchie (dans un cycle de 8 : le 5e ½, le 3e et le 7e ¼).", "", ""};
    t["ACCENT"]["leap"] = LearnEntry{"Poids du SAUT : plus l’intervalle depuis la note précédente est grand, plus il y a d’accent (une octave ou plus = entier).", "", ""};
    t["ACCENT"]["apex"] = LearnEntry{"Poids de l’APEX : la note la plus aiguë des 8 dernières est accentuée — le sommet de la phrase.", "", ""};
    t["ACCENT"]["external"] = LearnEntry{"Poids de l’accent EXTERNE (entrée ACC) : CLOCK, TRIGSEQ, PHRASE et BOUNCE conviennent.", "", ""};
    t["ACCENT"]["agogic"] = LearnEntry{"Poids de l’accent AGOGIQUE : quand la note précédente a duré bien plus que la moyenne, celle-ci est accentuée (le module ne connaît une durée qu’à la fin de la note).", "", ""};
    t["ACCENT"]["synco"] = LearnEntry{"Poids de la SYNCOPE : un accent externe qui tombe sur un temps faible du cycle pèse plus.", "", ""};
    t["ACCENT"]["cycle"] = LearnEntry{"La taille du cycle métrique, en notes (2–16).", "", ""};
    t["ACCENT"]["rotate"] = LearnEntry{"Rotation : le temps fort se déplace d’une position tous les tant de cycles (0 = immobile ; 1 = à chaque cycle). Le mètre reste, la phase avance.", "", ""};
    t["ACCENT"]["inherit"] = LearnEntry{"Héritage : une partie de l’accent passe à la note suivante et diminue de moitié à chaque note — une traîne, pas un autre accent.", "", ""};
    t["ACCENT"]["suppress"] = LearnEntry{"Suppression : après un accent fort, le suivant coûte plus — évite que tout soit accentué.", "", ""};
    t["ACCENT"]["depth"] = LearnEntry{"Profondeur des sorties VCA, FC et DEC.", "", ""};
    t["ACCENT"]["in:gate"] = LearnEntry{"Chaque front montant est une note.", "", ""};
    t["ACCENT"]["in:pitch"] = LearnEntry{"La hauteur de la note (1 V/oct), pour le SAUT et l’APEX.", "", ""};
    t["ACCENT"]["in:accent"] = LearnEntry{"Accent externe (0–1, continu ou gate).", "", ""};
    t["ACCENT"]["in:reset"] = LearnEntry{"Retour au 1er temps ; efface la traîne et la mémoire.", "", ""};
    t["ACCENT"]["out:emphasis"] = LearnEntry{"L’emphase de la note (0–1), tenue jusqu’à la suivante.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote088() {
    LearnTable& t = learnTableFrMutable();
    t["ACCENT"]["out:vca"] = LearnEntry{"Gain pour un VCA : 1 sur l’accent, jusqu’à 0,6 sans (avec PROF 1).", "", ""};
    t["ACCENT"]["out:cutoff"] = LearnEntry{"Brillance en V/oct (jusqu’à +2 octaves) : branchez-la sur le FC d’un LADDER ou d’un FILTER.", "", ""};
    t["ACCENT"]["out:decay"] = LearnEntry{"Articulation en V/oct négatif : branchez-la sur le TIME d’une ENVELOPE — l’accent raccourcit la note, comme sur la 303.", "", ""};
    t["ACCENT"]["out:sweep"] = LearnEntry{"L’empilement de la 303 : chaque note monte une charge selon son emphase et elle fuit lentement — des accents successifs montent, un accent seul non. Branchez sur FC.", "", ""};
    t["ACCENT"]["out:gate"] = LearnEntry{"Le gate, seulement sur les notes accentuées (emphase ≥ 0,5) : pour déclencher un second son sur les accents.", "", ""};
    t["ACCENT"]["out:level"] = LearnEntry{"L’emphase par paliers : 0, faible, moyen, fort (0, ⅓, ⅔, 1).", "", ""};
    t["TAP"]["beats"] = LearnEntry{"La mesure : tous les combien de temps revient le UN (1–16).", "", ""};
    t["TAP"]["spread"] = LearnEntry{"À quel point le comptage peut être irrégulier (le plus grand écart à la médiane). Au-delà, TAP n’invente pas de tempo.", "", ""};
    t["TAP"]["in:tap"] = LearnEntry{"Chaque déclenchement est un temps. Trois ou plus d’affilée fixent le tempo ; le premier est le « un ».", "", ""};
    t["TAP"]["in:reset"] = LearnEntry{"Oublie le tempo et le comptage.", "", ""};
    t["TAP"]["out:clock"] = LearnEntry{"Une impulsion à chaque temps, au tempo frappé — branchez-la sur l’EXT du CLOCK.", "", ""};
    t["TAP"]["out:one"] = LearnEntry{"Une impulsion sur le temps fort (le « un »), tous les COMP temps.", "", ""};
    t["TAP"]["out:bpm"] = LearnEntry{"Le tempo en CV (bpm/300).", "", ""};
    t["TAP"]["out:locked"] = LearnEntry{"Haut quand il y a un tempo.", "", ""};
    t["FRONTEIRA"]["threshold"] = LearnEntry{"La force minimale d’une frontière (0,05–0,9) : bas = cellules courtes et nombreuses.", "", ""};
    t["FRONTEIRA"]["memory"] = LearnEntry{"Sur combien de notes la référence (les maxima récents) s’estompe.", "", ""};
    t["FRONTEIRA"]["min_notes"] = LearnEntry{"La taille minimale d’une cellule, en notes.", "", ""};
    t["FRONTEIRA"]["silence"] = LearnEntry{"Silence qui ferme la phrase aussitôt (0,3–4 s) : une impulsion sur FIM.", "", ""};
    t["FRONTEIRA"]["in:pitch"] = LearnEntry{"La hauteur de qui joue (1 V/oct) : SCOPE.PIT convient.", "", ""};
    t["FRONTEIRA"]["in:gate"] = LearnEntry{"Chaque note (SCOPE.ONS convient) ; la fin du gate mesure le silence.", "", ""};
    t["FRONTEIRA"]["out:boundary"] = LearnEntry{"Une impulsion quand une nouvelle cellule commence — une note plus tard (pour savoir si une note est une frontière, il faut entendre la suivante).", "", ""};
    t["FRONTEIRA"]["out:strength"] = LearnEntry{"La force de frontière de la dernière note (0–1).", "", ""};
    t["FRONTEIRA"]["out:notes"] = LearnEntry{"La taille de la dernière cellule fermée (notes/16).", "", ""};
    t["FRONTEIRA"]["out:end"] = LearnEntry{"Une impulsion quand le silence ferme la phrase.", "", ""};
    t["VERSUS"]["pol_a"] = LearnEntry{"La part de A dans MIX, zéro au centre : à droite elle s’ajoute, à gauche elle entre inversée.", "", ""};
    t["VERSUS"]["pol_b"] = LearnEntry{"La part de B dans MIX, zéro au centre (par défaut : inversée — MIX est la différence A − B).", "", ""};
    t["VERSUS"]["offset"] = LearnEntry{"Un décalage ajouté à MIX.", "", ""};
    t["VERSUS"]["threshold"] = LearnEntry{"Le seuil de COMP : le gate est haut tant que MIX est au-dessus.", "", ""};
    t["VERSUS"]["hysteresis"] = LearnEntry{"L’hystérésis : COMP monte au-dessus de SEUIL + HYST/2 et descend sous SEUIL − HYST/2 — il ne tremble pas avec le bruit.", "", ""};
    t["VERSUS"]["in:a"] = LearnEntry{"Le signal A (audio ou CV).", "", ""};
    t["VERSUS"]["in:b"] = LearnEntry{"Le signal B (audio ou CV).", "", ""};
    t["VERSUS"]["in:threshold_cv"] = LearnEntry{"CV ajoutée au seuil : le seuil peut bouger.", "", ""};
    t["VERSUS"]["out:mix"] = LearnEntry{"A·A + B·B + OFS : additionner, opposer ou annuler.", "", ""};
    t["VERSUS"]["out:inv"] = LearnEntry{"MIX inversé.", "", ""};
    t["VERSUS"]["out:comp"] = LearnEntry{"La décision : haut tant que MIX est au-dessus du seuil.", "", ""};
    t["VERSUS"]["out:cross"] = LearnEntry{"Une impulsion à chaque changement de COMP (montée et descente).", "", ""};
    t["CLOCK"]["phasing"] = LearnEntry{"De combien la sortie PHASE devance CLK (0 à 3 %) : le déphasage de Steve Reich. À 0, elles vont ensemble.", "", ""};
    t["CLOCK"]["out:phased"] = LearnEntry{"Une seconde horloge un peu plus rapide que CLK : elles partent ensemble, s’écartent et se retrouvent.", "", ""};
    t["CLOCK"]["out:metric"] = LearnEntry{"La force métrique du pas (CV) : 1 sur le temps fort, ½ au milieu du cycle, ¼ aux quarts…", "", ""};
    t["SHAPE"]["tear"] = LearnEntry{"Le repli qui se déchire : le point de réflexion change à chaque cycle de l’onde (au passage par zéro, donc sans clic). 0 = le repli habituel.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote089() {
    LearnTable& t = learnTableFrMutable();
    t["EPICYCLE"]["rate"] = LearnEntry{"La vitesse du premier cercle (0,01 Hz à 2 kHz) : lent, c’est du geste et du rythme ; à vitesse audio, la figure devient timbre.", "", ""};
    t["EPICYCLE"]["circles"] = LearnEntry{"Combien de cercles (1–8), chacun tournant sur le bord du précédent.", "", ""};
    t["EPICYCLE"]["mode"] = LearnEntry{"Vitesses et rayons : CARRÉE (impairs, 1/k) · SCIE (1, 2, 3…, 1/k) · FIB-RAYON (rayons 1/Fₙ) · FIB-VITESSE (vitesses Fₙ). Des choix différents, nommés.", "", ""};
    t["EPICYCLE"]["detune"] = LearnEntry{"Désaccorde les vitesses par des valeurs irrationnelles : avec DESV > 0 la figure ne se referme jamais.", "", ""};
    t["EPICYCLE"]["phase"] = LearnEntry{"La phase de départ de tous les cercles.", "", ""};
    t["EPICYCLE"]["in:pitch"] = LearnEntry{"1 V/oct sur la vitesse : pour jouer la figure comme une note.", "", ""};
    t["EPICYCLE"]["in:reset"] = LearnEntry{"Ramène tous les cercles au début.", "", ""};
    t["EPICYCLE"]["out:x"] = LearnEntry{"La coordonnée X de la figure (−1..1).", "", ""};
    t["EPICYCLE"]["out:y"] = LearnEntry{"La coordonnée Y de la figure (−1..1).", "", ""};
    t["EPICYCLE"]["out:radius"] = LearnEntry{"La distance au centre (0..1) : elle pulse quand les cercles s’additionnent et s’annulent.", "", ""};
    t["EPICYCLE"]["out:angle"] = LearnEntry{"L’angle de la figure (0..1).", "", ""};
    t["EPICYCLE"]["out:gate"] = LearnEntry{"Une impulsion chaque fois que Y croise zéro en montant : le rythme du dessin.", "", ""};
    t["POLYGON"]["n1"] = LearnEntry{"Les sommets du polygone 1 (0 = éteint, jusqu’à 16) : N impulsions régulièrement espacées par cycle.", "", ""};
    t["POLYGON"]["phi1"] = LearnEntry{"Fait tourner le polygone 1 (jusqu’à un côté) : les mêmes sommets, décalés.", "", ""};
    t["POLYGON"]["out:g1"] = LearnEntry{"Les sommets du polygone 1.", "", ""};
    t["POLYGON"]["n2"] = LearnEntry{"Les sommets du polygone 2 (0 = éteint, jusqu’à 16) : N impulsions régulièrement espacées par cycle.", "", ""};
    t["POLYGON"]["phi2"] = LearnEntry{"Fait tourner le polygone 2 (jusqu’à un côté) : les mêmes sommets, décalés.", "", ""};
    t["POLYGON"]["out:g2"] = LearnEntry{"Les sommets du polygone 2.", "", ""};
    t["POLYGON"]["n3"] = LearnEntry{"Les sommets du polygone 3 (0 = éteint, jusqu’à 16) : N impulsions régulièrement espacées par cycle.", "", ""};
    t["POLYGON"]["phi3"] = LearnEntry{"Fait tourner le polygone 3 (jusqu’à un côté) : les mêmes sommets, décalés.", "", ""};
    t["POLYGON"]["out:g3"] = LearnEntry{"Les sommets du polygone 3.", "", ""};
    t["POLYGON"]["n4"] = LearnEntry{"Les sommets du polygone 4 (0 = éteint, jusqu’à 16) : N impulsions régulièrement espacées par cycle.", "", ""};
    t["POLYGON"]["phi4"] = LearnEntry{"Fait tourner le polygone 4 (jusqu’à un côté) : les mêmes sommets, décalés.", "", ""};
    t["POLYGON"]["out:g4"] = LearnEntry{"Les sommets du polygone 4.", "", ""};
    t["POLYGON"]["cycle"] = LearnEntry{"La durée du cycle commun, en secondes (sans câble sur CLK).", "", ""};
    t["POLYGON"]["steps"] = LearnEntry{"Avec un câble sur CLK : le cycle dure PAS impulsions d’horloge.", "", ""};
    t["POLYGON"]["in:clock"] = LearnEntry{"L’horloge : le cycle dure alors PAS impulsions.", "", ""};
    t["POLYGON"]["in:reset"] = LearnEntry{"Retour au début du cycle.", "", ""};
    t["POLYGON"]["out:coinc"] = LearnEntry{"Une impulsion quand deux sommets ou plus tombent ensemble.", "", ""};
    t["POLYGON"]["out:eos"] = LearnEntry{"Une impulsion à la fin de chaque cycle, quand tout se réaligne.", "", ""};
    t["POLYGON"]["out:phase"] = LearnEntry{"La position dans le cycle (0..1).", "", ""};
    t["VIA"]["res"] = LearnEntry{"Porte RES : le signal passe (la résistance).", "", ""};
    t["VIA"]["diode"] = LearnEntry{"Porte DIODE : le signal redressé (|x|·2 − 1) — la fréquence double.", "", ""};
    t["VIA"]["capacitor"] = LearnEntry{"Porte CAP : l’état du condensateur — le chemin se souvient et relâche lentement (MEM).", "", ""};
    t["VIA"]["pulse"] = LearnEntry{"Porte PULSE : seulement le front — le signal devenu seuil.", "", ""};
    t["VIA"]["transistor"] = LearnEntry{"Porte TRANS : une tanh asymétrique avec le condensateur (le transistor).", "", ""};
    t["VIA"]["reflux"] = LearnEntry{"Porte REFLUX : le signal moins la mémoire du condensateur — un courant qui revient altéré.", "", ""};
    t["VIA"]["speaker"] = LearnEntry{"Porte HAUT-PARLEUR : un corps qui résonne sur CORPS et sature — la membrane qui touche sa limite.", "", ""};
    t["VIA"]["memory"] = LearnEntry{"Le temps de charge du condensateur (1 ms – 2 s).", "", ""};
    t["VIA"]["body"] = LearnEntry{"La fréquence du corps du HAUT-PARLEUR (40–400 Hz).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote090() {
    LearnTable& t = learnTableFrMutable();
    t["VIA"]["level"] = LearnEntry{"Le niveau de sortie.", "", ""};
    t["VIA"]["in:in"] = LearnEntry{"Ce qui passe par VIA (n’importe quel câble : audio ou CV).", "", ""};
    t["VIA"]["in:memory_cv"] = LearnEntry{"CV sur le temps du condensateur (+1 = 16× plus lent).", "", ""};
    t["VIA"]["out:out"] = LearnEntry{"La moyenne des portes ouvertes (le retour composé).", "", ""};
    t["VIA"]["out:cap"] = LearnEntry{"L’état du condensateur, en CV.", "", ""};
    t["RELATE"]["verb"] = LearnEntry{"L’acte entre les deux voix : OMBRE · HOQUET · CONTAGION · FROTTEMENT · ANNEAU.", "", ""};
    t["RELATE"]["intensity"] = LearnEntry{"L’intensité de la relation.", "", ""};
    t["RELATE"]["time"] = LearnEntry{"Le temps de la relation : le retard de l’OMBRE, la lenteur de la CONTAGION, la réparation du FROTTEMENT.", "", ""};
    t["RELATE"]["in:a"] = LearnEntry{"La voix A.", "", ""};
    t["RELATE"]["in:b"] = LearnEntry{"La voix B.", "", ""};
    t["RELATE"]["out:out_a"] = LearnEntry{"La voix A, transformée par la relation.", "", ""};
    t["RELATE"]["out:out_b"] = LearnEntry{"La voix B, transformée par la relation.", "", ""};
    t["RELATE"]["out:mix"] = LearnEntry{"Les deux ensemble, plus le frottement ou l’anneau.", "", ""};
    t["RELATE"]["out:meeting"] = LearnEntry{"La rencontre : combien les deux sonnent en même temps (0–1).", "", ""};
    t["CUTUP"]["chance"] = LearnEntry{"Gestes tout seuls : la chance, à chaque impulsion d’horloge, d’un geste tiré au sort.", "", ""};
    t["CUTUP"]["micro_n"] = LearnEntry{"Combien de fois MICRO répète le début du temps (2–8).", "", ""};
    t["CUTUP"]["mix"] = LearnEntry{"À quel point le geste remplace le présent.", "", ""};
    t["CUTUP"]["seed"] = LearnEntry{"Graine : l’ordre du BURST et les gestes tout seuls.", "", ""};
    t["CUTUP"]["in:in"] = LearnEntry{"Le son que CUT-UP découpe (les 4 dernières s).", "", ""};
    t["CUTUP"]["in:clock"] = LearnEntry{"L’horloge : elle donne la durée du temps (sans câble, 120 BPM).", "", ""};
    t["CUTUP"]["in:stutter"] = LearnEntry{"STUT : le dernier temps, 4 fois (14–160 ms).", "", ""};
    t["CUTUP"]["in:burst"] = LearnEntry{"BURST : des tranches des 8 derniers temps, mélangées comme un sac (18–72 ms).", "", ""};
    t["CUTUP"]["in:micro"] = LearnEntry{"MICRO : le début du dernier temps, répété MICRO fois.", "", ""};
    t["CUTUP"]["in:gap"] = LearnEntry{"GAP : un temps de silence, avec des bords de 3 ms.", "", ""};
    t["CUTUP"]["out:out"] = LearnEntry{"Le son, avec les découpes.", "", ""};
    t["CUTUP"]["out:active"] = LearnEntry{"Haut pendant qu’un geste joue.", "", ""};
    t["BUDGET"]["in:g1"] = LearnEntry{"Les gates de la voix 1.", "", ""};
    t["BUDGET"]["out:o1"] = LearnEntry{"Les gates de la voix 1 qui sont entrés dans le budget.", "", ""};
    t["BUDGET"]["in:g2"] = LearnEntry{"Les gates de la voix 2.", "", ""};
    t["BUDGET"]["out:o2"] = LearnEntry{"Les gates de la voix 2 qui sont entrés dans le budget.", "", ""};
    t["BUDGET"]["in:g3"] = LearnEntry{"Les gates de la voix 3.", "", ""};
    t["BUDGET"]["out:o3"] = LearnEntry{"Les gates de la voix 3 qui sont entrés dans le budget.", "", ""};
    t["BUDGET"]["in:g4"] = LearnEntry{"Les gates de la voix 4.", "", ""};
    t["BUDGET"]["out:o4"] = LearnEntry{"Les gates de la voix 4 qui sont entrés dans le budget.", "", ""};
    t["BUDGET"]["ceiling"] = LearnEntry{"Combien d’événements par cycle, pour toutes les voix ensemble (1–32).", "", ""};
    t["BUDGET"]["mode"] = LearnEntry{"Éteint = RIVALISE (premier arrivé, premier servi) ; allumé = COOPÈRE (chaque voix a sa part ; qui a beaucoup parlé cède).", "", ""};
    t["BUDGET"]["cycle"] = LearnEntry{"La durée du cycle sans câble sur CLK, en secondes.", "", ""};
    t["BUDGET"]["in:clock"] = LearnEntry{"Chaque impulsion ouvre un nouveau cycle (le budget se renouvelle).", "", ""};
    t["BUDGET"]["out:balance"] = LearnEntry{"Ce qui reste du budget (0–1).", "", ""};
    t["BUDGET"]["out:spent"] = LearnEntry{"Une impulsion quand le budget s’épuise.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote091() {
    LearnTable& t = learnTableFrMutable();
    t["INTERPRET"]["expression"] = LearnEntry{"À quel point l’interprète agit (0 = la note brute).", "", ""};
    t["INTERPRET"]["glide"] = LearnEntry{"La base du glissando (plus long sur les sauts et avec la DOUCEUR).", "", ""};
    t["INTERPRET"]["vibrato"] = LearnEntry{"Le vibrato des notes longues : il commence après 0,25 s et grandit.", "", ""};
    t["INTERPRET"]["energy"] = LearnEntry{"Axe ÉNERGIE du caractère : plus de marcato, vibrato plus large, dépassement plus grand.", "", ""};
    t["INTERPRET"]["softness"] = LearnEntry{"Axe DOUCEUR : glissandos longs, plus de legato, attaques plus douces.", "", ""};
    t["INTERPRET"]["brightness"] = LearnEntry{"Axe BRILLANCE : s’ajoute à BRT.", "", ""};
    t["INTERPRET"]["drift"] = LearnEntry{"À quel point les trois axes dérivent seuls, lentement (une humeur qui dure plusieurs phrases).", "", ""};
    t["INTERPRET"]["in:pitch"] = LearnEntry{"Les notes qui arrivent (1 V/oct), de n’importe quel séquenceur.", "", ""};
    t["INTERPRET"]["in:gate"] = LearnEntry{"Les gates des notes.", "", ""};
    t["INTERPRET"]["in:character"] = LearnEntry{"CV ajoutée à l’ÉNERGIE.", "", ""};
    t["INTERPRET"]["out:pitch"] = LearnEntry{"La hauteur jouée : glissando, dépassement sur les sauts, vibrato progressif.", "", ""};
    t["INTERPRET"]["out:amp"] = LearnEntry{"L’articulation (legato, staccato, marcato, tenuto, selon le contexte) et le souffle.", "", ""};
    t["INTERPRET"]["out:bright"] = LearnEntry{"La brillance : registre, apex et l’axe BRILLANCE.", "", ""};
    t["INTERPRET"]["out:phrase"] = LearnEntry{"L’état de la phrase : calme 0 · montée ⅓ · climax ⅔ · repos 1.", "", ""};
    t["INTERPRET"]["out:gate"] = LearnEntry{"Le gate articulé (le staccato le raccourcit).", "", ""};
    t["CHAOS"]["model"] = LearnEntry{"L’attracteur : PUITS (l’habituel) · RÖSSLER (DRIVE parcourt le doublement de période jusqu’au chaos) · AIZAWA.", "", ""};
    t["CHAOS"]["out:y"] = LearnEntry{"La deuxième dimension de l’attracteur (en PUITS, la vitesse).", "", ""};
    t["CHAOS"]["out:z"] = LearnEntry{"La troisième dimension de l’attracteur (en PUITS, 0).", "", ""};
    t["WAVETABLE"]["deform"] = LearnEntry{"À quel point la table est déformée (0 = l’habituelle).", "", ""};
    t["WAVETABLE"]["deform_mode"] = LearnEntry{"PLI (la forme repliée sur elle-même) ou DÉCHIRURE (à chaque cycle, la lecture saute ailleurs dans la table, sans clic).", "", ""};
    t["MATRIX"]["history"] = LearnEntry{"Routes avec histoire : le chemin utilisé s’élargit (jusqu’à 1,2×), l’abandonné se rétrécit (jusqu’à 0,3×) ; la matrice oublie après ~1 minute sans usage.", "", ""};
    t["DRIFT"]["residue"] = LearnEntry{"Le retour au repère n’est jamais identique : il décale le champ et inverse un bit, dans cette mesure.", "", ""};
    t["DRIFT"]["elastic"] = LearnEntry{"Comment le champ revient au repos : RESSORT (l’habituel) · CAOUTCHOUC (libre au centre, fort aux bords) · PLASTIQUE (sans retour : le repos se déplace).", "", ""};
    t["DRIFT"]["in:capture"] = LearnEntry{"Mémorise le repère MAINTENANT : le paysage où la dérive revient (avec ANCHR).", "", ""};
    t["PLL"]["near_hz"] = LearnEntry{"Le battement sous lequel les fréquences comptent comme rencontrées (Hz).", "", ""};
    t["PLL"]["out:meet"] = LearnEntry{"Une impulsion quand les fréquences se rencontrent (le battement ralentit) — même sans LOCK.", "", ""};
    t["PLL"]["out:part"] = LearnEntry{"Une impulsion quand elles s’éloignent de nouveau.", "", ""};
    t["PLL"]["out:beat"] = LearnEntry{"Le battement en CV : 1 = ensemble, 0 = 10 Hz ou plus.", "", ""};
    t["SWITCH"]["ghost"] = LearnEntry{"Le scanner fantôme : mélange dans OA ce qui était à l’adresse précédente.", "", ""};
    t["SWITCH"]["ghost_lag"] = LearnEntry{"Combien de pas en arrière lit le fantôme (1–3).", "", ""};
    t["SWITCH"]["out:ghost_out"] = LearnEntry{"L’entrée à l’adresse d’il y a RETARD pas : la trace du scanner.", "", ""};
    t["SEQUENCE"]["inertia"] = LearnEntry{"CURSEUR : à quel point la vitesse du curseur se garde d’une impulsion à l’autre.", "", ""};
    t["SEQUENCE"]["attract"] = LearnEntry{"CURSEUR : près de la CIBLE, positif freine (le curseur s’attarde), négatif accélère (passe par-dessus).", "", ""};
    t["SEQUENCE"]["target"] = LearnEntry{"CURSEUR : le pas qui attire ou repousse.", "", ""};
    t["SEQUENCE"]["fatigue"] = LearnEntry{"Fatigue par pas : le pas qui joue se fatigue et, trop fatigué, se tait cette fois. 0 = l’habituel.", "", ""};
    t["SUPPLY"]["energy"] = LearnEntry{"La tension d’alimentation (0–1) : basse, le patch faiblit et se désaccorde ; haute, elle rend la présence.", "", ""};
    t["SUPPLY"]["sag"] = LearnEntry{"À quel point la CHARGE fait baisser le rail (la batterie sous l’effort).", "", ""};
    t["SUPPLY"]["time"] = LearnEntry{"Le temps que met le rail à baisser et à revenir (0,05–5 s).", "", ""};
    t["SUPPLY"]["wander"] = LearnEntry{"À quel point les dérives D1–D4 désaccordent les voix quand le rail est bas.", "", ""};
    t["SUPPLY"]["in:load"] = LearnEntry{"La charge : le son qui tire sur l’alimentation (le L+R du MIXER convient).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote092() {
    LearnTable& t = learnTableFrMutable();
    t["SUPPLY"]["in:energy_cv"] = LearnEntry{"CV ajoutée à l’ÉNERGIE.", "", ""};
    t["SUPPLY"]["out:rail"] = LearnEntry{"La tension qui reste (0–1) : branchez-la sur le niveau d’un VCA, la coupure d’un filtre, le BPM (avec du gain de câble).", "", ""};
    t["SUPPLY"]["out:d1"] = LearnEntry{"Dérive 1 (V/oct, jusqu’à ±60 cents) — seulement avec un rail bas ; branchez-la sur l’accord d’une voix.", "", ""};
    t["SUPPLY"]["out:d2"] = LearnEntry{"Dérive 2 (une autre voix).", "", ""};
    t["SUPPLY"]["out:d3"] = LearnEntry{"Dérive 3.", "", ""};
    t["SUPPLY"]["out:d4"] = LearnEntry{"Dérive 4.", "", ""};
    t["SUPPLY"]["out:fail"] = LearnEntry{"Une impulsion à la panne (rail sous 0,25) et une autre au retour (au-dessus de 0,35).", "", ""};
    t["PRESSURE"]["particles"] = LearnEntry{"Combien de particules il y a dans la boîte (1–24) : peu donnent un rythme clairsemé et irrégulier ; beaucoup, un grésillement de chocs.", "", ""};
    t["PRESSURE"]["temp"] = LearnEntry{"La température : la vitesse moyenne des particules. Plus chaud, plus de chocs et plus de pression.", "", ""};
    t["PRESSURE"]["volume"] = LearnEntry{"Le volume de la boîte : la paroi droite est un piston. Comprimer augmente la pression et chauffe le gaz.", "", ""};
    t["PRESSURE"]["attract"] = LearnEntry{"Positif, les particules s’attirent (gaz réel) et, fortes, se condensent en goutte ; négatif, elles se repoussent.", "", ""};
    t["PRESSURE"]["gate_len"] = LearnEntry{"La durée du gate de chaque choc sur la paroi.", "", ""};
    t["PRESSURE"]["in:heat"] = LearnEntry{"Un déclencheur qui donne de l’énergie à toutes les particules d’un coup : un éclat de chaleur.", "", ""};
    t["PRESSURE"]["in:volume_cv"] = LearnEntry{"CV sur le volume : déplace le piston.", "", ""};
    t["PRESSURE"]["in:temp_cv"] = LearnEntry{"CV sur la température.", "", ""};
    t["PRESSURE"]["out:hit"] = LearnEntry{"Un gate à chaque choc de particule sur le piston.", "", ""};
    t["PRESSURE"]["out:pressure"] = LearnEntry{"La pression sur les parois (0–1) : elle monte avec la chaleur et la compression.", "", ""};
    t["PRESSURE"]["out:temperature"] = LearnEntry{"La température mesurée du gaz (0–1).", "", ""};
    t["PRESSURE"]["out:x"] = LearnEntry{"La position X d’une particule (−1..1) : un CV qui avance en ligne droite et rebondit.", "", ""};
    t["PRESSURE"]["out:y"] = LearnEntry{"La position Y de la même particule.", "", ""};
    t["ELASTIC"]["masses"] = LearnEntry{"Combien de masses la chaîne a (4–16) : plus de masses, plus de modes et un timbre plus dense.", "", ""};
    t["ELASTIC"]["tune"] = LearnEntry{"L’accord du ressort (30–1500 Hz) : le mode le plus grave se place en dessous ; les autres se resserrent de plus en plus dans l’aigu.", "", ""};
    t["ELASTIC"]["damping"] = LearnEntry{"La perte : peu, la chaîne sonne longtemps comme un gong ; beaucoup, une touche courte et sèche.", "", ""};
    t["ELASTIC"]["stretch"] = LearnEntry{"Durcit le ressort à mesure qu’il s’étire : avec un signal fort, les modes montent et le son se tord.", "", ""};
    t["ELASTIC"]["pickup"] = LearnEntry{"Où l’on écoute la chaîne : près du bout, plus aigu ; au milieu, plus grave. L et R écoutent des points en miroir.", "", ""};
    t["ELASTIC"]["mix"] = LearnEntry{"Le mélange entre le son entrant et la chaîne.", "", ""};
    t["ELASTIC"]["in:in"] = LearnEntry{"Le son qui fait vibrer la chaîne (il entre comme une force près d’un bout).", "", ""};
    t["ELASTIC"]["in:pluck"] = LearnEntry{"Un déclencheur qui tire et relâche la chaîne : le module sonne seul, comme un élastique pincé.", "", ""};
    t["ELASTIC"]["in:tune_cv"] = LearnEntry{"CV en V/oct sur l’accord : la tension de l’élastique bouge.", "", ""};
    t["ELASTIC"]["out:l"] = LearnEntry{"La chaîne écoutée au point PICK.", "", ""};
    t["ELASTIC"]["out:r"] = LearnEntry{"La chaîne écoutée au point en miroir (la stéréo de la matière).", "", ""};
    t["REFRACT"]["n1"] = LearnEntry{"L’indice de la 1re couche, où naît la lumière (1,0 l’air, 1,33 l’eau, 1,5 le verre, 2,4 le diamant).", "", ""};
    t["REFRACT"]["n2"] = LearnEntry{"L’indice de la 2e couche.", "", ""};
    t["REFRACT"]["n3"] = LearnEntry{"L’indice de la 3e couche.", "", ""};
    t["REFRACT"]["n4"] = LearnEntry{"L’indice de la 4e couche ; après elle, le rayon sort dans l’air.", "", ""};
    t["REFRACT"]["rate"] = LearnEntry{"La vitesse du balayage de l’angle de départ (sans câble sur ANG).", "", ""};
    t["REFRACT"]["range"] = LearnEntry{"Jusqu’où l’angle balaie (0–89°) : au-delà de l’angle critique apparaît la réflexion totale.", "", ""};
    t["REFRACT"]["shimmer"] = LearnEntry{"Le mirage : les indices tremblent, comme l’air chaud sur l’asphalte ; près de l’angle critique, TIR devient un rythme irrégulier.", "", ""};
    t["REFRACT"]["in:angle_cv"] = LearnEntry{"L’angle de départ par CV (−1..1 = ±RANGE) ; remplace le balayage.", "", ""};
    t["REFRACT"]["in:index_cv"] = LearnEntry{"CV ajouté à tous les indices à la fois (le verre chauffe).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote093() {
    LearnTable& t = learnTableFrMutable();
    t["REFRACT"]["out:a1"] = LearnEntry{"L’angle du rayon dans la 1re couche (−1..1 = ±90°).", "", ""};
    t["REFRACT"]["out:a2"] = LearnEntry{"L’angle dans la 2e couche.", "", ""};
    t["REFRACT"]["out:a3"] = LearnEntry{"L’angle dans la 3e couche.", "", ""};
    t["REFRACT"]["out:a4"] = LearnEntry{"L’angle dans la 4e couche.", "", ""};
    t["REFRACT"]["out:tir"] = LearnEntry{"Une impulsion quand le rayon se met à se réfléchir entièrement (réflexion totale) au lieu de traverser.", "", ""};
    t["REFRACT"]["out:exit"] = LearnEntry{"Le déplacement latéral du rayon en traversant les couches (−1..1).", "", ""};
    t["INTERFERENCE"]["speed"] = LearnEntry{"Combien de franges claires par seconde (0,05–2000) : lent, c’est du rythme ; en audio, INT devient timbre.", "", ""};
    t["INTERFERENCE"]["ratio"] = LearnEntry{"La différence de chemin de la troisième source, en multiples de la première : près de 1, les franges se groupent en moiré.", "", ""};
    t["INTERFERENCE"]["third"] = LearnEntry{"L’amplitude de la troisième source : 0, deux sources et des franges régulières ; 1, le moiré le plus fort.", "", ""};
    t["INTERFERENCE"]["threshold"] = LearnEntry{"Le seuil de la frange claire (la sombre utilise le miroir, 1 − THR) : haut, seuls les pics les plus clairs donnent une impulsion.", "", ""};
    t["INTERFERENCE"]["coherence"] = LearnEntry{"La cohérence : 1, lumière laser (franges nettes) ; 0, lumière de lampe (la phase erre et le motif devient brume).", "", ""};
    t["INTERFERENCE"]["in:speed_cv"] = LearnEntry{"CV en V/oct sur la vitesse.", "", ""};
    t["INTERFERENCE"]["in:ratio_cv"] = LearnEntry{"CV ajouté à RATIO.", "", ""};
    t["INTERFERENCE"]["in:reset"] = LearnEntry{"Ramène le point d’observation au centre de l’écran (frange claire).", "", ""};
    t["INTERFERENCE"]["out:int"] = LearnEntry{"L’intensité lumineuse au point (0–1) ; avec SPEED haut, un son.", "", ""};
    t["INTERFERENCE"]["out:fringe"] = LearnEntry{"Une impulsion à chaque frange claire.", "", ""};
    t["INTERFERENCE"]["out:dark"] = LearnEntry{"Une impulsion à chaque frange sombre.", "", ""};
    t["INTERFERENCE"]["out:moire"] = LearnEntry{"L’enveloppe lente des franges (le moiré), 0–1.", "", ""};
    t["LENS"]["focus"] = LearnEntry{"La fréquence mise au point (60–8000 Hz) : sa bande reste nette.", "", ""};
    t["LENS"]["blur"] = LearnEntry{"Combien ce qui est hors mise au point se brouille dans le temps (l’attaque s’étale).", "", ""};
    t["LENS"]["depth"] = LearnEntry{"La profondeur de champ, en octaves (le diaphragme) : vers 1,5 octave, seule la mise au point reste nette ; plus petite, même elle se brouille ; plus grande, le flou diminue.", "", ""};
    t["LENS"]["mix"] = LearnEntry{"Combien du flou entre (0 = l’entrée intacte).", "", ""};
    t["LENS"]["in:in"] = LearnEntry{"Le son qui traverse l’objectif.", "", ""};
    t["LENS"]["in:focus_cv"] = LearnEntry{"CV en V/oct sur la mise au point : l’objectif cherche.", "", ""};
    t["LENS"]["in:blur_cv"] = LearnEntry{"CV ajouté à BLUR.", "", ""};
    t["LENS"]["out:l"] = LearnEntry{"La sortie gauche : ce qui est hors mise au point s’élargit dans la stéréo.", "", ""};
    t["LENS"]["out:r"] = LearnEntry{"La sortie droite.", "", ""};
    t["TAPE"]["drive"] = LearnEntry{"La saturation magnétique : elle arrondit les crêtes au lieu de les écrêter ; plus de DRIVE, plus de couleur et d’harmoniques.", "", ""};
    t["TAPE"]["speed"] = LearnEntry{"La vitesse de la bande : 0 = 7,5, 1 = 15, 2 = 30 pouces par seconde. Plus lente, plus sombre et avec plus de pleurage.", "", ""};
    t["TAPE"]["wow"] = LearnEntry{"Le pleurage lent du moteur (0,3–1,2 Hz) : la hauteur ondule.", "", ""};
    t["TAPE"]["flutter"] = LearnEntry{"Le scintillement rapide du cabestan (6–11 Hz) : une rugosité dans la hauteur.", "", ""};
    t["TAPE"]["hiss"] = LearnEntry{"Le souffle de l’oxyde, sous tout le reste.", "", ""};
    t["TAPE"]["wear"] = LearnEntry{"La bande usée : des pertes (le niveau chute soudain, plus étouffé) et des rafales de scintillement quand elle se froisse. 0 = bande neuve.", "", ""};
    t["TAPE"]["in:in"] = LearnEntry{"Le son qui va sur la bande.", "", ""};
    t["TAPE"]["in:wear_cv"] = LearnEntry{"CV ajouté à WEAR.", "", ""};
    t["TAPE"]["in:drive_cv"] = LearnEntry{"CV ajouté à DRIVE.", "", ""};
    t["TAPE"]["out:out"] = LearnEntry{"Le son qui revient de la bande.", "", ""};
    t["TAPE"]["out:dropout"] = LearnEntry{"Une impulsion à chaque perte (pour que d’autres modules réagissent à la panne).", "", ""};
    t["PREDATOR"]["period"] = LearnEntry{"La durée d’un cycle des populations (4–300 s).", "", ""};
    t["PREDATOR"]["size"] = LearnEntry{"La taille de l’orbite : petite, les populations oscillent peu autour de l’équilibre ; grande, des explosions et des effondrements.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote094() {
    LearnTable& t = learnTableFrMutable();
    t["PREDATOR"]["hunt"] = LearnEntry{"La chasse : avec les prédateurs en hausse, des captures de temps en temps (chacune retire des proies et nourrit les prédateurs).", "", ""};
    t["PREDATOR"]["wild"] = LearnEntry{"Le bruit de l’environnement : il pousse les populations, et l’orbite erre entre cycles larges et étroits.", "", ""};
    t["PREDATOR"]["delay"] = LearnEntry{"Le retard maximal du canon (0,2–5 s), quand le prédateur est loin.", "", ""};
    t["PREDATOR"]["in:catch"] = LearnEntry{"Un déclencheur est une capture : le patch chasse.", "", ""};
    t["PREDATOR"]["in:rate_cv"] = LearnEntry{"CV en V/oct sur la vitesse du cycle.", "", ""};
    t["PREDATOR"]["out:prey"] = LearnEntry{"La population de proies (0–1).", "", ""};
    t["PREDATOR"]["out:pred"] = LearnEntry{"La population de prédateurs (0–1), un quart de cycle derrière la proie.", "", ""};
    t["PREDATOR"]["out:catch"] = LearnEntry{"Une impulsion à chaque capture.", "", ""};
    t["PREDATOR"]["out:flee"] = LearnEntry{"Une impulsion au pic de la proie : la fuite.", "", ""};
    t["PREDATOR"]["out:canon"] = LearnEntry{"La ligne de la proie répétée avec un retard qui rétrécit quand le prédateur croît : le canon qui se resserre en strette.", "", ""};
    t["SWARM"]["rate"] = LearnEntry{"Le tempo moyen du banc (0,2–16 Hz).", "", ""};
    t["SWARM"]["spread"] = LearnEntry{"Combien le tempo naturel de chaque poisson s’écarte de la moyenne.", "", ""};
    t["SWARM"]["cohesion"] = LearnEntry{"Du dispersé (0 : chacun dans son temps, hétérophonie) au soudé (1 : tous sur la même pulsation, homorythmie).", "", ""};
    t["SWARM"]["gate_len"] = LearnEntry{"La durée du gate, en fraction de la pulsation.", "", ""};
    t["SWARM"]["in:scare"] = LearnEntry{"La frayeur : elle disperse les phases au hasard, et le banc se regroupe au rythme que COHES permet.", "", ""};
    t["SWARM"]["in:lead"] = LearnEntry{"Une horloge externe est le meneur : avec COHES haut et un tempo proche de RATE, tout le banc est tiré par elle.", "", ""};
    t["SWARM"]["in:cohesion_cv"] = LearnEntry{"CV ajouté à COHES.", "", ""};
    t["SWARM"]["out:g1"] = LearnEntry{"La pulsation du poisson 1.", "", ""};
    t["SWARM"]["out:g2"] = LearnEntry{"La pulsation du poisson 2.", "", ""};
    t["SWARM"]["out:g3"] = LearnEntry{"La pulsation du poisson 3.", "", ""};
    t["SWARM"]["out:g4"] = LearnEntry{"La pulsation du poisson 4.", "", ""};
    t["SWARM"]["out:all"] = LearnEntry{"La pulsation du banc entier (la phase moyenne), quand il y a un banc.", "", ""};
    t["SWARM"]["out:sync"] = LearnEntry{"À quel point ils sont ensemble (0–1) : le paramètre d’ordre de Kuramoto.", "", ""};
    t["ECLIPSE"]["speed"] = LearnEntry{"Combien de jours par seconde (sans câble sur CLK).", "", ""};
    t["ECLIPSE"]["limit"] = LearnEntry{"La limite d’éclipse : jusqu’où la Lune peut être éloignée du nœud (fraction du mois draconitique ; 0,051 est celle de la Terre).", "", ""};
    t["ECLIPSE"]["synodic"] = LearnEntry{"Le mois des phases (29,53 jours sur Terre) : de nouvelle lune à nouvelle lune.", "", ""};
    t["ECLIPSE"]["draconic"] = LearnEntry{"Le mois des nœuds (27,21 jours sur Terre) : le retour de la Lune au croisement avec le plan de la Terre.", "", ""};
    t["ECLIPSE"]["gate_len"] = LearnEntry{"La durée du gate (l’éclipse totale dure le double).", "", ""};
    t["ECLIPSE"]["in:clock"] = LearnEntry{"Chaque impulsion est un jour.", "", ""};
    t["ECLIPSE"]["in:reset"] = LearnEntry{"Revient au jour 0.", "", ""};
    t["ECLIPSE"]["out:sun"] = LearnEntry{"Un gate à chaque éclipse de Soleil (nouvelle lune près du nœud).", "", ""};
    t["ECLIPSE"]["out:moon"] = LearnEntry{"Un gate à chaque éclipse de Lune (pleine lune près du nœud).", "", ""};
    t["ECLIPSE"]["out:new"] = LearnEntry{"Une impulsion à chaque nouvelle lune.", "", ""};
    t["ECLIPSE"]["out:node"] = LearnEntry{"Une impulsion à chaque passage de la Lune par un nœud.", "", ""};
    t["ECLIPSE"]["out:align"] = LearnEntry{"À quel point la nouvelle lune de cette lunaison est proche du nœud (0–1) : monte à l’approche de la saison des éclipses.", "", ""};
    t["ECLIPSE"]["out:phase"] = LearnEntry{"La phase de la Lune (0 = nouvelle, 0,5 = pleine) : un LFO d’un mois.", "", ""};
    t["SEASON"]["day"] = LearnEntry{"La durée d’un jour, en secondes (5–600).", "", ""};
    t["SEASON"]["year"] = LearnEntry{"Combien de jours compte l’année (4–64).", "", ""};
    t["SEASON"]["latitude"] = LearnEntry{"La latitude du lieu : à l’équateur, 12 h de jour toute l’année ; loin de lui, de longs jours d’été et de courts jours d’hiver ; au-delà de 66,6°, le soleil de minuit.", "", ""};
    t["SEASON"]["hemisphere"] = LearnEntry{"L’hémisphère : au sud, les saisons s’inversent (Noël tombe en été).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote095() {
    LearnTable& t = learnTableFrMutable();
    t["SEASON"]["in:reset"] = LearnEntry{"Revient à l’aube de l’équinoxe de mars.", "", ""};
    t["SEASON"]["in:speed_cv"] = LearnEntry{"CV en V/oct sur la vitesse du temps.", "", ""};
    t["SEASON"]["out:sun"] = LearnEntry{"La hauteur du Soleil (0 la nuit, 1 au zénith).", "", ""};
    t["SEASON"]["out:light"] = LearnEntry{"Un gate tant qu’il fait jour.", "", ""};
    t["SEASON"]["out:dawn"] = LearnEntry{"Une impulsion au lever du Soleil.", "", ""};
    t["SEASON"]["out:dusk"] = LearnEntry{"Une impulsion au coucher du Soleil.", "", ""};
    t["SEASON"]["out:year"] = LearnEntry{"La phase de l’année (0 = équinoxe de mars).", "", ""};
    t["SEASON"]["out:scale"] = LearnEntry{"Le mode de la saison, au format du QUANTIZER (branchez sur SCL) : printemps lydien, été majeur, automne dorien, hiver éolien.", "", ""};
    t["SEASON"]["out:tempo"] = LearnEntry{"Un tempo (0–1) : plus rapide à midi en été, plus lent la nuit en hiver.", "", ""};
    t["GENDYN"]["points"] = LearnEntry{"Combien de points compte le polygone de l’onde (3–16) : peu, un bourdonnement plus clair ; beaucoup, un son plus granuleux.", "", ""};
    t["GENDYN"]["freq"] = LearnEntry{"La hauteur centrale (20–2000 Hz).", "", ""};
    t["GENDYN"]["band"] = LearnEntry{"Jusqu’où la hauteur peut s’échapper : 0, une note juste qui respire ; 1, la période erre librement, jusqu’au bruit.", "", ""};
    t["GENDYN"]["amp_step"] = LearnEntry{"Le pas de la marche des amplitudes : 0, la forme immobile ; haut, l’onde s’agite.", "", ""};
    t["GENDYN"]["dur_step"] = LearnEntry{"Le pas de la marche des durées entre les points.", "", ""};
    t["GENDYN"]["dist"] = LearnEntry{"La distribution des pas : 0 uniforme, 1 gaussienne, 2 Cauchy (des sauts rares et grands, la préférée de Xenakis), 3 logistique.", "", ""};
    t["GENDYN"]["level"] = LearnEntry{"Le niveau de sortie.", "", ""};
    t["GENDYN"]["in:pitch"] = LearnEntry{"La hauteur en V/oct, ajoutée à FREQ.", "", ""};
    t["GENDYN"]["in:freeze"] = LearnEntry{"Gate haut, la marche s’arrête et l’onde se répète : le portrait figé d’un instant.", "", ""};
    t["GENDYN"]["in:amp_cv"] = LearnEntry{"CV ajouté au pas des amplitudes.", "", ""};
    t["GENDYN"]["out:out"] = LearnEntry{"Le son.", "", ""};
    t["RUNGLER"]["freq_a"] = LearnEntry{"La fréquence de l’oscillateur A (0,1–4000 Hz) : c’est l’horloge du registre.", "", ""};
    t["RUNGLER"]["freq_b"] = LearnEntry{"La fréquence de l’oscillateur B : son carré est le bit qui entre.", "", ""};
    t["RUNGLER"]["mod_a"] = LearnEntry{"Combien le rungler module la fréquence de A.", "", ""};
    t["RUNGLER"]["mod_b"] = LearnEntry{"Combien le rungler module la fréquence de B (en sens inverse).", "", ""};
    t["RUNGLER"]["loop"] = LearnEntry{"L’interrupteur de Hordijk : au maximum, le motif de 8 pas se répète pour toujours ; entre les deux, un nouveau bit entre de temps en temps ; à 0, toujours le bit de B.", "", ""};
    t["RUNGLER"]["level"] = LearnEntry{"Le niveau des sorties audio.", "", ""};
    t["RUNGLER"]["in:pitch_a"] = LearnEntry{"V/oct sur l’oscillateur A.", "", ""};
    t["RUNGLER"]["in:pitch_b"] = LearnEntry{"V/oct sur l’oscillateur B.", "", ""};
    t["RUNGLER"]["in:loop_cv"] = LearnEntry{"CV ajouté à LOOP.", "", ""};
    t["RUNGLER"]["out:tri_a"] = LearnEntry{"Le triangle de A (audio).", "", ""};
    t["RUNGLER"]["out:tri_b"] = LearnEntry{"Le triangle de B (audio).", "", ""};
    t["RUNGLER"]["out:pwm"] = LearnEntry{"Le comparateur A > B : le son rauque du Benjolin.", "", ""};
    t["RUNGLER"]["out:rung"] = LearnEntry{"Les 8 marches du rungler (0–1) : un séquenceur qui pense tout seul.", "", ""};
    t["POLY-IN"]["voices"] = LearnEntry{"Combien de voix reçoivent des notes, de 1 à 4. Avec 1, c’est un clavier monophonique qui vole la note précédente.", "", ""};
    t["POLY-IN"]["mode"] = LearnEntry{"Comment les notes se répartissent : ROTA (0) passe chaque note à la voix libre suivante ; MESMA (1) rend la note répétée à la voix où elle a joué ; ALTURA (2) met les voix dans l’ordre des hauteurs : la voix 1 est toujours la note la plus grave. Sans voix libre, la note vole la plus ancienne.", "", ""};
    t["POLY-IN"]["bend"] = LearnEntry{"Portée du pitch bend en demi-tons (0–24), sur toutes les voix.", "", ""};
    t["POLY-IN"]["listen"] = LearnEntry{"Active l’entrée MIDI. Elle démarre éteinte : l’application n’ouvre le MIDI que si elle est allumée et qu’une sortie est câblée. POLY-IN ne demande jamais le micro.", "", ""};
    t["POLY-IN"]["out:p1"] = LearnEntry{"Hauteur de la voix 1 en 1 V/oct (note 60 = 0 V), avec le bend. Branchez-la sur le 1V/O d’un OSC.", "", ""};
    t["POLY-IN"]["out:g1"] = LearnEntry{"Gate de la voix 1 : ouvert tant que la touche (ou la pédale) tient la note ; il se ferme 2 ms avant une nouvelle note sur la même voix, pour que l’enveloppe redémarre.", "", ""};
    t["POLY-IN"]["out:v1"] = LearnEntry{"Vélocité de la note de la voix 1 (0–1).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote096() {
    LearnTable& t = learnTableFrMutable();
    t["POLY-IN"]["out:p2"] = LearnEntry{"Hauteur de la voix 2 en 1 V/oct (note 60 = 0 V), avec le bend. Branchez-la sur le 1V/O d’un OSC.", "", ""};
    t["POLY-IN"]["out:g2"] = LearnEntry{"Gate de la voix 2 : ouvert tant que la touche (ou la pédale) tient la note ; il se ferme 2 ms avant une nouvelle note sur la même voix, pour que l’enveloppe redémarre.", "", ""};
    t["POLY-IN"]["out:v2"] = LearnEntry{"Vélocité de la note de la voix 2 (0–1).", "", ""};
    t["POLY-IN"]["out:p3"] = LearnEntry{"Hauteur de la voix 3 en 1 V/oct (note 60 = 0 V), avec le bend. Branchez-la sur le 1V/O d’un OSC.", "", ""};
    t["POLY-IN"]["out:g3"] = LearnEntry{"Gate de la voix 3 : ouvert tant que la touche (ou la pédale) tient la note ; il se ferme 2 ms avant une nouvelle note sur la même voix, pour que l’enveloppe redémarre.", "", ""};
    t["POLY-IN"]["out:v3"] = LearnEntry{"Vélocité de la note de la voix 3 (0–1).", "", ""};
    t["POLY-IN"]["out:p4"] = LearnEntry{"Hauteur de la voix 4 en 1 V/oct (note 60 = 0 V), avec le bend. Branchez-la sur le 1V/O d’un OSC.", "", ""};
    t["POLY-IN"]["out:g4"] = LearnEntry{"Gate de la voix 4 : ouvert tant que la touche (ou la pédale) tient la note ; il se ferme 2 ms avant une nouvelle note sur la même voix, pour que l’enveloppe redémarre.", "", ""};
    t["POLY-IN"]["out:v4"] = LearnEntry{"Vélocité de la note de la voix 4 (0–1).", "", ""};
    t["SUM"]["amt1"] = LearnEntry{"Quelle part de l’entrée 1 entre dans la somme : de −2 (inversée et doublée) à +2 ; 0 la laisse de côté.", "", ""};
    t["SUM"]["in:in1"] = LearnEntry{"Entrée 1 : n’importe quel signal, CV ou audio.", "", ""};
    t["SUM"]["amt2"] = LearnEntry{"Quelle part de l’entrée 2 entre dans la somme : de −2 (inversée et doublée) à +2 ; 0 la laisse de côté.", "", ""};
    t["SUM"]["in:in2"] = LearnEntry{"Entrée 2 : n’importe quel signal, CV ou audio.", "", ""};
    t["SUM"]["amt3"] = LearnEntry{"Quelle part de l’entrée 3 entre dans la somme : de −2 (inversée et doublée) à +2 ; 0 la laisse de côté.", "", ""};
    t["SUM"]["in:in3"] = LearnEntry{"Entrée 3 : n’importe quel signal, CV ou audio.", "", ""};
    t["SUM"]["amt4"] = LearnEntry{"Quelle part de l’entrée 4 entre dans la somme : de −2 (inversée et doublée) à +2 ; 0 la laisse de côté.", "", ""};
    t["SUM"]["in:in4"] = LearnEntry{"Entrée 4 : n’importe quel signal, CV ou audio.", "", ""};
    t["SUM"]["offset"] = LearnEntry{"Une valeur fixe ajoutée au résultat (−1 à +1).", "", ""};
    t["SUM"]["soft"] = LearnEntry{"Allumé, la somme passe par une saturation douce qui ne dépasse jamais ±1 — pour sommer de l’audio sans écrêter. Éteint, le plafond est ±8.", "", ""};
    t["SUM"]["out:sum"] = LearnEntry{"La somme : chaque entrée × son atténuverteur, plus OFFSET.", "", ""};
    t["SUM"]["out:inv"] = LearnEntry{"La somme inversée (−SUM).", "", ""};
    t["SUM"]["out:avg"] = LearnEntry{"La moyenne des entrées branchées (× les atténuverteurs), plus OFFSET.", "", ""};
    t["VCA4"]["saturation"] = LearnEntry{"SAT : la saturation de la paire différentielle d’un OTA à l’entrée de chaque canal, la même que celle du VCA — elle arrondit et épaissit le son à fort gain. À 0, VCA4 est propre.", "", ""};
    t["FORM"]["grammar"] = LearnEntry{"La forme de la pièce : 0 ARC (monte au climax puis retombe), 1 VAGUES, 2 CROISSANCE (montées successives), 3 ACCALMIE (calme entre deux agitations), 4 KISHŌ (le tournant est une coupe franche).", "", ""};
    t["FORM"]["length"] = LearnEntry{"La durée approximative de la pièce, de 1 à 20 minutes. La durée réelle sort du parcours des sections.", "", ""};
    t["FORM"]["depth"] = LearnEntry{"Le contraste en dB entre le creux et le climax (3 à 24 dB ; 11 est la valeur mesurée dans Studio). Le gain ne dépasse jamais 0 dB.", "", ""};
    t["FORM"]["gesture"] = LearnEntry{"La probabilité des gestes : la respiration (un court silence juste avant le climax) et, dans KISHŌ, le subito au tournant.", "", ""};
    t["FORM"]["follow1"] = LearnEntry{"Combien la couche 1 suit l’arc : 0 reste constante, 1 suit tout. La couche 1 est l’essentielle (descend moins dans les creux) ; la 4 est l’ornement (descend plus).", "", ""};
    t["FORM"]["in:in1"] = LearnEntry{"Couche 1 : le son qui entre et sort en O1 avec la dynamique de la forme.", "", ""};
    t["FORM"]["out:out1"] = LearnEntry{"La couche 1 avec le crescendo, le diminuendo, la respiration et le morendo.", "", ""};
    t["FORM"]["follow2"] = LearnEntry{"Combien la couche 2 suit l’arc : 0 reste constante, 1 suit tout. La couche 1 est l’essentielle (descend moins dans les creux) ; la 4 est l’ornement (descend plus).", "", ""};
    t["FORM"]["in:in2"] = LearnEntry{"Couche 2 : le son qui entre et sort en O2 avec la dynamique de la forme.", "", ""};
    t["FORM"]["out:out2"] = LearnEntry{"La couche 2 avec le crescendo, le diminuendo, la respiration et le morendo.", "", ""};
    t["FORM"]["follow3"] = LearnEntry{"Combien la couche 3 suit l’arc : 0 reste constante, 1 suit tout. La couche 1 est l’essentielle (descend moins dans les creux) ; la 4 est l’ornement (descend plus).", "", ""};
    t["FORM"]["in:in3"] = LearnEntry{"Couche 3 : le son qui entre et sort en O3 avec la dynamique de la forme.", "", ""};
    t["FORM"]["out:out3"] = LearnEntry{"La couche 3 avec le crescendo, le diminuendo, la respiration et le morendo.", "", ""};
    t["FORM"]["follow4"] = LearnEntry{"Combien la couche 4 suit l’arc : 0 reste constante, 1 suit tout. La couche 1 est l’essentielle (descend moins dans les creux) ; la 4 est l’ornement (descend plus).", "", ""};
    t["FORM"]["in:in4"] = LearnEntry{"Couche 4 : le son qui entre et sort en O4 avec la dynamique de la forme.", "", ""};
    t["FORM"]["out:out4"] = LearnEntry{"La couche 4 avec le crescendo, le diminuendo, la respiration et le morendo.", "", ""};
    t["FORM"]["mode"] = LearnEntry{"D’où vient la tension : 0 IMPOSER (l’arc), 1 SUIVRE (l’énergie reçue en ENV), 2 CONTRER (l’arc inversé).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote097() {
    LearnTable& t = learnTableFrMutable();
    t["FORM"]["loop"] = LearnEntry{"Allumé, après la coda la pièce recommence (une nouvelle pièce) en 2 secondes. Éteint, elle finit en silence.", "", ""};
    t["FORM"]["seed"] = LearnEntry{"La graine du parcours : la même SEED donne la même forme.", "", ""};
    t["FORM"]["in:clock"] = LearnEntry{"Optionnel : avec une horloge, les changements de section tombent sur le temps.", "", ""};
    t["FORM"]["in:next"] = LearnEntry{"Une impulsion ici passe à la section suivante.", "", ""};
    t["FORM"]["in:reset"] = LearnEntry{"Une impulsion ici recommence la pièce.", "", ""};
    t["FORM"]["in:env"] = LearnEntry{"L’énergie à suivre en mode SUIVRE (0–1), par exemple depuis LISTEN ou l’ENV de DYNAMICS.", "", ""};
    t["FORM"]["out:mix"] = LearnEntry{"Les quatre couches additionnées.", "", ""};
    t["FORM"]["out:tension"] = LearnEntry{"La tension de la forme, 0–1 : branchez-la sur un cutoff, un FILL ou le TENS de TEMPO pour que tout suive la forme.", "", ""};
    t["FORM"]["out:section"] = LearnEntry{"Une impulsion à chaque changement de section.", "", ""};
    t["FORM"]["out:role"] = LearnEntry{"Le rôle de la section en paliers : introduction 0, montée ¼, climax ½, chute ¾, coda 1.", "", ""};
    t["FORM"]["out:climax"] = LearnEntry{"Une impulsion en arrivant au climax.", "", ""};
    t["FORM"]["out:breath"] = LearnEntry{"Haut pendant la respiration avant le climax.", "", ""};
    t["FORM"]["out:end"] = LearnEntry{"Haut quand la coda se termine — branchez-le sur le CODA de TEMPO pour le ritardando final.", "", ""};
    t["TEMPO"]["accel"] = LearnEntry{"De combien le tempo accélère avec la tension (0 à 30 %) : l’accelerando vers le climax.", "", ""};
    t["TEMPO"]["final"] = LearnEntry{"Le tempo d’arrivée du ritardando final, en fraction du tempo (0,6 = 60 %).", "", ""};
    t["TEMPO"]["shape"] = LearnEntry{"La courbe du ritardando (le modèle du coureur qui s’arrête) : 1 ralentit également, 4 tient puis freine à la fin.", "", ""};
    t["TEMPO"]["ritard"] = LearnEntry{"Combien de temps dure le ritardando final, en secondes.", "", ""};
    t["TEMPO"]["phrase"] = LearnEntry{"La longueur de la phrase en temps : l’arche et le rubato se referment à chaque phrase.", "", ""};
    t["TEMPO"]["arch_depth"] = LearnEntry{"L’arche de phrase : plus rapide au milieu, plus lente aux bords (Todd) ; la phrase dure autant.", "", ""};
    t["TEMPO"]["rubato"] = LearnEntry{"Le rubato : le temps emprunté est rendu dans la phrase (mode ÉLASTIQUE seulement).", "", ""};
    t["TEMPO"]["spring"] = LearnEntry{"Le ressort qui lie les changements de tempo : bas, il est paresseux ; haut, il suit vite. Jamais de saut.", "", ""};
    t["TEMPO"]["fermata_len"] = LearnEntry{"Combien de temps la fermata retient l’horloge.", "", ""};
    t["TEMPO"]["mode"] = LearnEntry{"0 STRICT (seulement la forme et le ritardando), 1 ARCHE (plus l’arche de phrase), 2 ÉLASTIQUE (plus le rubato).", "", ""};
    t["TEMPO"]["seed"] = LearnEntry{"La graine des sauts de tempo et des phases du rubato.", "", ""};
    t["TEMPO"]["in:tension"] = LearnEntry{"La tension (0–1), par exemple le TENS de FORM : accélère vers le climax.", "", ""};
    t["TEMPO"]["in:section"] = LearnEntry{"Une impulsion de changement de section (le SECT de FORM) : le tempo saute un peu et attend.", "", ""};
    t["TEMPO"]["in:coda"] = LearnEntry{"Gate de la coda (le END de FORM) : lance le ritardando final.", "", ""};
    t["TEMPO"]["in:fermata"] = LearnEntry{"Une impulsion ici fait une fermata : l’horloge s’arrête puis repart.", "", ""};
    t["TEMPO"]["in:clock"] = LearnEntry{"L’horloge qui compte les temps de la phrase (par exemple le CLK de CLOCK).", "", ""};
    t["TEMPO"]["out:rate"] = LearnEntry{"Le tempo comme rapport en volts par octave : branchez-le sur le RATE de CLOCK (0 V = le tempo du bouton, 1 V = le double).", "", ""};
    t["TEMPO"]["out:arch"] = LearnEntry{"L’arche de phrase (0–1), pour que la dynamique suive le tempo — branchez-la sur un VCA ou l’ENV de FORM.", "", ""};
    t["TEMPO"]["out:beat"] = LearnEntry{"Le temps déjà déformé, pour les modules qui ne passent pas par CLOCK.", "", ""};
    t["TEMPO"]["out:end"] = LearnEntry{"Haut quand le ritardando final arrive.", "", ""};
    t["VOLTA"]["rate"] = LearnEntry{"La vitesse de l’horloge interne (sans CLK).", "", ""};
    t["VOLTA"]["length"] = LearnEntry{"Combien de pas a la boucle (2 à 16).", "", ""};
    t["VOLTA"]["mutate"] = LearnEntry{"Combien de pas passent à leur valeur alternative, toujours dans le même ordre. Revenir sur le bouton rend la boucle exacte.", "", ""};
    t["VOLTA"]["erode"] = LearnEntry{"Combien de pas se taisent (l’impulsion disparaît, la CV tient), aussi dans un ordre fixe.", "", ""};
    t["VOLTA"]["protect"] = LearnEntry{"La mémoire : les pas protégés ne changent ni ne se taisent.", "", ""};
    t["VOLTA"]["range"] = LearnEntry{"L’amplitude de la CV.", "", ""};
    t["VOLTA"]["steps"] = LearnEntry{"En combien de paliers la CV est quantifiée (1 = continue).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote098() {
    LearnTable& t = learnTableFrMutable();
    t["VOLTA"]["offset"] = LearnEntry{"Un décalage ajouté à la CV.", "", ""};
    t["VOLTA"]["seed"] = LearnEntry{"La graine de la boucle de base et de l’ordre des transformations.", "", ""};
    t["VOLTA"]["in:clock"] = LearnEntry{"Horloge externe : chaque impulsion avance d’un pas.", "", ""};
    t["VOLTA"]["in:reset"] = LearnEntry{"Retour au premier pas.", "", ""};
    t["VOLTA"]["in:new"] = LearnEntry{"Une impulsion ici remplace la boucle de base par une nouvelle — le seul moyen de changer la base.", "", ""};
    t["VOLTA"]["in:mut_cv"] = LearnEntry{"CV ajoutée à MUT.", "", ""};
    t["VOLTA"]["in:ero_cv"] = LearnEntry{"CV ajoutée à ERODE.", "", ""};
    t["VOLTA"]["out:cv"] = LearnEntry{"La valeur du pas, comme dans TURING.", "", ""};
    t["VOLTA"]["out:cv2"] = LearnEntry{"Le pas mélangé aux deux suivants.", "", ""};
    t["VOLTA"]["out:pulse"] = LearnEntry{"Un gate sur les pas hauts qui n’ont pas été tus.", "", ""};
    t["VOLTA"]["out:pos"] = LearnEntry{"La position dans la boucle (0–1).", "", ""};
    t["CLOCK"]["in:rate"] = LearnEntry{"RATE : le tempo multiplié — 1 V double, −1 V divise par deux, 0 V est celui du bouton. Branchez ici le RATE de TEMPO.", "", ""};
    t["QUANTIZER"]["scale_b"] = LearnEntry{"La gamme B, vers laquelle la gamme A (SCALE) se déplace quand MRPH monte.", "", ""};
    t["QUANTIZER"]["morph"] = LearnEntry{"La machine à gammes : les degrés de A glissent vers ceux de B, en passant par des hauteurs entre les deux ; les degrés propres à B entrent à partir du milieu. 0 = A, 1 = B.", "", ""};
    t["QUANTIZER"]["in:morph_cv"] = LearnEntry{"CV ajoutée à MRPH (0–1).", "", ""};
    t["MAGNET"]["temp"] = LearnEntry{"La température (0,1–6) : basse, les aimants s’alignent en grands domaines ; haute, le bruit gagne ; près de 2,27 (critique), des domaines de toutes tailles — le bord du chaos.", "", ""};
    t["MAGNET"]["coupling"] = LearnEntry{"Le couplage : positif, chaque aimant veut imiter ses voisins (ferromagnétique) ; négatif, s’y opposer (un damier).", "", ""};
    t["MAGNET"]["field"] = LearnEntry{"Un aimant extérieur qui pousse toute la grille vers le haut ou le bas.", "", ""};
    t["MAGNET"]["sweep"] = LearnEntry{"Combien de tentatives de retournement par impulsion (fraction de la grille).", "", ""};
    t["MAGNET"]["rate"] = LearnEntry{"L’horloge interne (sans câble sur CLK).", "", ""};
    t["MAGNET"]["gate_len"] = LearnEntry{"La durée du gate, en fraction de l’impulsion.", "", ""};
    t["MAGNET"]["in:clock"] = LearnEntry{"Chaque impulsion : la grille s’agite et la tête avance d’une case.", "", ""};
    t["MAGNET"]["in:quench"] = LearnEntry{"Chauffe tout d’un coup : la grille devient bruit et se réorganise.", "", ""};
    t["MAGNET"]["in:temp_cv"] = LearnEntry{"CV sur la température.", "", ""};
    t["MAGNET"]["in:field_cv"] = LearnEntry{"CV sur le champ extérieur.", "", ""};
    t["MAGNET"]["out:gate"] = LearnEntry{"Gate quand l’aimant sous la tête pointe vers le haut.", "", ""};
    t["MAGNET"]["out:mag"] = LearnEntry{"L’aimantation (−1..1) : où pointe toute la grille.", "", ""};
    t["MAGNET"]["out:energy"] = LearnEntry{"L’énergie par aimant (0 = minimum … 1 = maximum).", "", ""};
    t["MAGNET"]["out:flips"] = LearnEntry{"Quelle part de la grille s’est retournée à cette impulsion (0–1).", "", ""};
    t["ORBIT"]["planets"] = LearnEntry{"Combien de planètes (2 ou 3).", "", ""};
    t["ORBIT"]["ratio"] = LearnEntry{"L’écart entre les orbites : selon la 3e loi de Kepler, une orbite RATIO fois plus grande dure RATIO^1,5 fois plus.", "", ""};
    t["ORBIT"]["ecc"] = LearnEntry{"L’aplatissement des ellipses (0 = cercles). Avec ECC, l’orbite rétrécit et la période baisse (Kepler).", "", ""};
    t["ORBIT"]["mass"] = LearnEntry{"À quel point les planètes s’attirent entre elles : haut, les orbites se défont en chaos.", "", ""};
    t["ORBIT"]["speed"] = LearnEntry{"La vitesse du ciel (SPEED 1 : la planète 1 fait un tour en ~2 s sur une orbite circulaire).", "", ""};
    t["ORBIT"]["light"] = LearnEntry{"Le temps-lumière : la conjonction arrive retardée par la distance entre les planètes (0 = tout de suite ; 1 = jusqu’à ~1 s).", "", ""};
    t["ORBIT"]["in:nudge"] = LearnEntry{"Une poussée sur la planète 1 : l’orbite change de forme.", "", ""};
    t["ORBIT"]["in:speed_cv"] = LearnEntry{"CV sur la vitesse (+1 = le double).", "", ""};
    t["ORBIT"]["out:x1"] = LearnEntry{"La position X de la planète 1 (−1..1).", "", ""};
    t["ORBIT"]["out:y1"] = LearnEntry{"La position Y de la planète 1.", "", ""};
    t["ORBIT"]["out:x2"] = LearnEntry{"La position X de la planète 2.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote099() {
    LearnTable& t = learnTableFrMutable();
    t["ORBIT"]["out:y2"] = LearnEntry{"La position Y de la planète 2.", "", ""};
    t["ORBIT"]["out:dist"] = LearnEntry{"La distance entre les planètes 1 et 2 (0–1).", "", ""};
    t["ORBIT"]["out:conj"] = LearnEntry{"Une impulsion à la conjonction : les planètes 1 et 2 alignées avec le soleil (avec le temps-lumière).", "", ""};
    t["ORBIT"]["out:peri"] = LearnEntry{"Une impulsion quand la planète 1 passe au point le plus proche du soleil.", "", ""};
    t["KEY"]["memory"] = LearnEntry{"Combien de temps KEY se souvient (2–60 s) : court suit vite les modulations ; long reste ferme dans la tonalité.", "", ""};
    t["KEY"]["stability"] = LearnEntry{"Pendant combien de notes d’affilée une nouvelle tonalité doit gagner pour valoir (1–16) : évite de trembler entre tonalités voisines.", "", ""};
    t["KEY"]["in:pitch"] = LearnEntry{"La ligne de qui joue, en 1 V/oct (seule la classe de hauteur compte). SIGNAL-IN → SCOPE.PIT convient.", "", ""};
    t["KEY"]["in:gate"] = LearnEntry{"Chaque gate ici est une note (SCOPE.ONS convient). Sans câble, une note est comptée quand la classe de hauteur change.", "", ""};
    t["KEY"]["in:reset"] = LearnEntry{"Oublie ce qu’il a entendu et revient à aucune tonalité.", "", ""};
    t["KEY"]["out:root"] = LearnEntry{"La tonique, au format du QUANTIZER : branchez-la sur ROOT. C’est aussi la tonique en 1 V/oct.", "", ""};
    t["KEY"]["out:scale"] = LearnEntry{"Majeur ou mineur, au format du QUANTIZER : branchez sur SCL (Majeur ou mineur naturel).", "", ""};
    t["KEY"]["out:certainty"] = LearnEntry{"À quel point la tonalité est claire (0–1) : la marge sur la deuxième tonalité la plus probable. Une vraie ambiguïté (relatives, chromatisme) donne une certitude basse.", "", ""};
    t["KEY"]["out:changed"] = LearnEntry{"Une impulsion quand la tonalité change.", "", ""};
    t["BOUNCE"]["balls"] = LearnEntry{"Combien de balles rebondissent (1–3), chacune lâchée de sa hauteur.", "", ""};
    t["BOUNCE"]["gravity"] = LearnEntry{"La gravité, en hauteurs par s² (1–40) : plus de gravité, des rebonds plus rapides. 9,8 → la première chute dure ~0,45 s.", "", ""};
    t["BOUNCE"]["elastic"] = LearnEntry{"Combien la balle rend à chaque rebond (0,3–0,95). Chaque intervalle rétrécit de ce facteur : l’accelerando naturel de la balle.", "", ""};
    t["BOUNCE"]["spread"] = LearnEntry{"À quel point les hauteurs de lâcher s’écartent : 0 = toutes ensemble ; 1 = très différentes (les balles ne rebondissent pas ensemble).", "", ""};
    t["BOUNCE"]["wind"] = LearnEntry{"Écart Rasgo : à chaque rebond, la restitution varie par un hasard semé — le rythme n’est jamais celui de la physique idéale.", "", ""};
    t["BOUNCE"]["auto"] = LearnEntry{"Activé : quand les balles s’arrêtent, elles sont relâchées — BOUNCE joue seul pour toujours.", "", ""};
    t["BOUNCE"]["in:drop"] = LearnEntry{"Relâche les balles tout de suite.", "", ""};
    t["BOUNCE"]["in:grav_cv"] = LearnEntry{"CV sur la gravité : chaque +0,5 double la gravité.", "", ""};
    t["BOUNCE"]["out:gate"] = LearnEntry{"Une impulsion à chaque rebond de n’importe quelle balle.", "", ""};
    t["BOUNCE"]["out:accent"] = LearnEntry{"La force du dernier rebond (0–1), maintenue jusqu’au suivant : l’accent qui tombe avec la balle.", "", ""};
    t["BOUNCE"]["out:h1"] = LearnEntry{"La hauteur de la balle 1 (0–1), en CV continue.", "", ""};
    t["BOUNCE"]["out:h2"] = LearnEntry{"La hauteur de la balle 2 (0–1).", "", ""};
    t["BOUNCE"]["out:h3"] = LearnEntry{"La hauteur de la balle 3 (0–1).", "", ""};
    t["SPRING"]["decay"] = LearnEntry{"Combien le ressort soutient (réinjection de la boucle) : plus haut, queue plus longue.", "", ""};
    t["SPRING"]["tension"] = LearnEntry{"La tension du ressort : l’intervalle entre les répétitions, de 25 à 75 ms, et la couleur — court et clair ou long et sombre.", "", ""};
    t["SPRING"]["damp"] = LearnEntry{"Le timbre : un passe-bas dans la boucle, de 6 kHz (brillant) à ~1,2 kHz (sombre).", "", ""};
    t["SPRING"]["drip"] = LearnEntry{"Combien de « boing » : la dispersion des passe-tout — les graves arrivent après les aigus, le chirp typique du ressort.", "", ""};
    t["SPRING"]["mix"] = LearnEntry{"Sec (0) ↔ mouillé (1) sur la sortie OUT.", "", ""};
    t["SPRING"]["in:in"] = LearnEntry{"Le son à réverbérer (mono ou stéréo, sommé dans les ressorts).", "", ""};
    t["SPRING"]["in:kick"] = LearnEntry{"Écart Rasgo : chaque déclenchement secoue la cuve — un éclat de bruit entre directement dans les ressorts, le « crash » de l’ampli qu’on frappe du pied.", "", ""};
    t["SPRING"]["in:tension_cv"] = LearnEntry{"CV sur la tension (±0,5 par volt) : le ressort se désaccorde et gémit, sans clic.", "", ""};
    t["SPRING"]["out:out"] = LearnEntry{"Le mélange sec/mouillé (MIX). En stéréo, un ressort par canal.", "", ""};
    t["SPRING"]["out:wet"] = LearnEntry{"Seulement le ressort, sans le signal sec.", "", ""};
    t["SHAPE"]["ring"] = LearnEntry{"Mélange IN avec IN×MOD (ring-mod quatre quadrants).", "", ""};
    t["SHAPE"]["fold"] = LearnEntry{"Quantité de repliement — un waveshaper qui réfléchit le signal au lieu de le couper (un wavefolder).", "", ""};
    t["SHAPE"]["symmetry"] = LearnEntry{"Décale le centre du repliement — il ajoute des harmoniques paires (« buzz ») au lieu des seules impaires.", "", ""};
    t["SHAPE"]["wrap"] = LearnEntry{"Mélange le repliement triangulaire (il réfléchit) avec le wrap-around sec (il coupe et rentre de l’autre côté).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote100() {
    LearnTable& t = learnTableFrMutable();
    t["SHAPE"]["sat"] = LearnEntry{"Saturation (tanh) après le repliement.", "", ""};
    t["SHAPE"]["level"] = LearnEntry{"Gain de sortie (un VCA intégré).", "", ""};
    t["SHAPE"]["drift"] = LearnEntry{"Marche lente et corrélée dans la quantité de repliement.", "", ""};
    t["SHAPE"]["in:in"] = LearnEntry{"Entrée audio à façonner.", "", ""};
    t["SHAPE"]["in:mod"] = LearnEntry{"Signal pour le ring-mod (multiplié par IN, mélangé via RING).", "", ""};
    t["SHAPE"]["in:fold_mod"] = LearnEntry{"CV qui s’ajoute à FOLD.", "", ""};
    t["SHAPE"]["out:out"] = LearnEntry{"Audio traité par la chaîne ring→fold→wrap→sat→level.", "", ""};
    t["SHIFTER"]["shift"] = LearnEntry{"Déplace le spectre ENTIER de tant de HERTZ (−2000..2000, +CV sur SFT : 1 unité = 1000 Hz). 0 = passage direct. Comme le décalage est en Hz et non en rapport, les partiels cessent d’être harmoniques → métallique, cloche.", "Décaleur de fréquence (SSB — bande latérale unique) : différent du ring-mod du SHAPE, qui donne les DEUX bandes (somme et différence) symétriques. Ici `up` = spectre + shift, `down` = spectre − shift, chacun sur sa sortie.", "Un Δf petit (5–20 Hz) = un « phaser » qui ne se referme jamais (les deux copies battent lentement). Un Δf grand = un fracas inharmonique."};
    t["SHIFTER"]["feedback"] = LearnEntry{"Une partie de la sortie `up` revient à l’entrée et elle est décalée de nouveau à chaque tour (la boucle fait ~5 ms) : elle allonge la traîne, et avec un grand SHIFT la trace de chaque attaque monte. Un `feedback` négatif tire depuis `down`. Un `tanh` dans la boucle — cela n’explose jamais.", "", "SHIFT ~100 Hz + FEEDBACK ~0,9 = chaque attaque laisse une trace qui monte."};
    t["SHIFTER"]["tone"] = LearnEntry{"Incline le mouillé (1 pôle) : <0 il atténue l’aigu du signal décalé, >0 il le relève. 0 = neutre.", "", ""};
    t["SHIFTER"]["drift"] = LearnEntry{"Wobble lent et SEMÉ dans le Δf (±drift·50 %) — le décalage « respire », jamais fixe. Déterministe. 0 = statique.", "", ""};
    t["SHIFTER"]["mix"] = LearnEntry{"Sec (IN) ↔ décalé, sur les DEUX sorties. 0 = bypass.", "", ""};
    t["SHIFTER"]["in:in"] = LearnEntry{"Le son à décaler — une voix, un accord, un pad.", "", ""};
    t["SHIFTER"]["in:shift_mod"] = LearnEntry{"CV ajoutée à SHIFT, en Hz (1 unité = 1000 Hz). Un LFO → un vibrato de spectre.", "", ""};
    t["SHIFTER"]["out:up"] = LearnEntry{"Spectre + SHIFT (la bande latérale supérieure).", "", ""};
    t["SHIFTER"]["out:down"] = LearnEntry{"Spectre − SHIFT (la bande inférieure). Branchez les deux vers des destinations différentes — la relation entre elles est le processus.", "", ""};
    t["CRUSH"]["rate"] = LearnEntry{"Taux du sample-and-hold interne (100 Hz–24 kHz, +CV). Bas = un escalier grossier + un aliasing fort (la « voix de robot » 8-bit) — il n’y a PAS de filtre anti-alias, l’aliasing EST le son.", "", "LFO → RATE balaie le taux : le « mange-bande à l’envers »."};
    t["CRUSH"]["bits"] = LearnEntry{"Quantifie l’amplitude à 2^bits niveaux (round(x·L)/L). bits=1 ≈ une onde carrée ; bits=16 ≈ transparent.", "", "ENVELOPE → BITS : la résolution chute dans la queue de la note."};
    t["CRUSH"]["drive"] = LearnEntry{"Gain AVANT la quantification — il pousse le signal vers le débordement (voir WRAP).", "", ""};
    t["CRUSH"]["wrap"] = LearnEntry{"Comment se comporte le signal qui dépasse ±1 : 0 ÉCRÊTE (il limite), 1 ENROULE (mod(x+1,2)−1 — le débordement d’entier, une dent de scie brutale), entre les deux un mélange.", "Avec un DRIVE élevé + WRAP=1 le signal s’enroule plusieurs fois → des harmoniques jusqu’à Nyquist, cela aliase (accepté — c’est l’effet).", ""};
    t["CRUSH"]["glitch"] = LearnEntry{"Probabilité, par échantillon de maintien, d’un DÉFAUT : un échantillon bloqué (il reste à la valeur précédente), un dropout (silence) ou un pic (le précédent amplifié). Cela simule une mauvaise connexion numérique / un CD rayé.", "Semé (xorshift) — le même patch sonne pareil deux fois. Des dégâts REPRODUCTIBLES, contrairement à un bug.", ""};
    t["CRUSH"]["jitter"] = LearnEntry{"Instabilité du taux du S&H — l’horloge tremble → instabilité de hauteur (le « wow » numérique). Semé.", "", ""};
    t["CRUSH"]["tone"] = LearnEntry{"Un filtre à 1 pôle en sortie (le filtre de reconstruction, ou son absence) : <0 passe-bas (docile), >0 passe-haut (seulement les déchets aigus), 0 neutre.", "", ""};
    t["CRUSH"]["mix"] = LearnEntry{"Sec ↔ détruit. 0 = passage direct (un bypass exact).", "", ""};
    t["CRUSH"]["in:in"] = LearnEntry{"Audio à détruire. Débranchée + MIX>0 → le S&H échantillonne son propre bruit blanc → une source de bruit lo-fi/glitch.", "", ""};
    t["CRUSH"]["in:rate_mod"] = LearnEntry{"CV ajoutée à RATE.", "", ""};
    t["CRUSH"]["in:mix_mod"] = LearnEntry{"CV ajoutée à MIX (les dégâts entrent par doses, via une ENVELOPE).", "", ""};
    t["CRUSH"]["out:out"] = LearnEntry{"Le signal détruit, mélangé au sec par MIX. Clamp de sécurité à ±4.", "", ""};
    t["PARAMETRIC"]["type1"] = LearnEntry{"Type de l’étage 1 : éteint / coupe-bas / shelf grave / cloche (peak) / shelf aigu / coupe-haut.", "", ""};
    t["PARAMETRIC"]["freq1"] = LearnEntry{"Fréquence centrale de l’étage 1.", "", ""};
    t["PARAMETRIC"]["gain1"] = LearnEntry{"Gain de l’étage 1 — il n’affecte que les shelfs et la cloche, les coupes n’ont pas de gain.", "", ""};
    t["PARAMETRIC"]["q1"] = LearnEntry{"Q de l’étage 1 — il contrôle la largeur sur la cloche, réinterprété comme « slope S » sur les shelfs (formule RBJ).", "", ""};
    t["PARAMETRIC"]["slope1"] = LearnEntry{"Pente de la coupe de l’étage 1 : 12/24/48 dB/octave (1/2/4 biquads en cascade ; n’affecte que les types de coupe).", "", ""};
    t["PARAMETRIC"]["type2"] = LearnEntry{"Type de l’étage 2 (les mêmes options que TYPE1).", "", ""};
    t["PARAMETRIC"]["freq2"] = LearnEntry{"Fréquence centrale de l’étage 2.", "", ""};
    t["PARAMETRIC"]["gain2"] = LearnEntry{"Gain de l’étage 2.", "", ""};
    t["PARAMETRIC"]["q2"] = LearnEntry{"Q de l’étage 2.", "", ""};
    t["PARAMETRIC"]["slope2"] = LearnEntry{"Pente de la coupe de l’étage 2.", "", ""};
    t["PARAMETRIC"]["type3"] = LearnEntry{"Type de l’étage 3.", "", ""};
    t["PARAMETRIC"]["freq3"] = LearnEntry{"Fréquence centrale de l’étage 3.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote101() {
    LearnTable& t = learnTableFrMutable();
    t["PARAMETRIC"]["gain3"] = LearnEntry{"Gain de l’étage 3.", "", ""};
    t["PARAMETRIC"]["q3"] = LearnEntry{"Q de l’étage 3.", "", ""};
    t["PARAMETRIC"]["slope3"] = LearnEntry{"Pente de la coupe de l’étage 3.", "", ""};
    t["PARAMETRIC"]["type4"] = LearnEntry{"Type de l’étage 4.", "", ""};
    t["PARAMETRIC"]["freq4"] = LearnEntry{"Fréquence centrale de l’étage 4.", "", ""};
    t["PARAMETRIC"]["gain4"] = LearnEntry{"Gain de l’étage 4.", "", ""};
    t["PARAMETRIC"]["q4"] = LearnEntry{"Q de l’étage 4.", "", ""};
    t["PARAMETRIC"]["slope4"] = LearnEntry{"Pente de la coupe de l’étage 4.", "", ""};
    t["PARAMETRIC"]["output"] = LearnEntry{"Gain de sortie, après les 4 étages.", "", ""};
    t["PARAMETRIC"]["drive"] = LearnEntry{"Sature doucement la sortie, avant le soft-clip de sécurité.", "", ""};
    t["PARAMETRIC"]["mix"] = LearnEntry{"Sec ↔ traité.", "", ""};
    t["PARAMETRIC"]["in:in"] = LearnEntry{"Entrée audio.", "", ""};
    t["PARAMETRIC"]["in:sweep"] = LearnEntry{"CV 1 V/oct qui déplace les 4 étages ENSEMBLE, en groupe.", "La relation entre les bandes comme processus (pas un étage isolé) — modulez SWEEP avec un LFO lent et tout l’EQ « balaie » le spectre en gardant sa forme.", ""};
    t["PARAMETRIC"]["in:amount"] = LearnEntry{"CV qui met à l’échelle les 4 gains en même temps.", "", ""};
    t["PARAMETRIC"]["out:out"] = LearnEntry{"Sortie des 4 étages en série, avec DRIVE/MIX/OUTPUT appliqués.", "", ""};
    t["GLIDE"]["time"] = LearnEntry{"Temps du glissement à la MONTÉE — pour un changement de 1,0 (une octave). 0 = un saut sec.", "C’est la base ; la descente en découle, multipliée par FALL.", ""};
    t["GLIDE"]["fall"] = LearnEntry{"Asymétrie : temps de descente = TIME·6^FALL. −1 = une descente 6× plus rapide que la montée ; +1 = 6× plus lente ; 0 = symétrique.", "", ""};
    t["GLIDE"]["curve"] = LearnEntry{"Forme du glissement : 0 = linéaire (vitesse constante, il arrive au temps exact — MS-20/Minimoog) ; 1 = exponentiel (RC, il traîne à l’arrivée).", "La même pente au départ ; l’exponentiel décélère et n’atteint la cible qu’après ~3 TIME.", ""};
    t["GLIDE"]["mode"] = LearnEntry{"0 = il glisse toujours (portamento classique) ; 1 = seulement tant que SLIDE est haut (le slide de la TB-303, chaque pas décide) ; 2 = legato (il glisse seulement si GATE reste haut au changement ; un nouveau gate saute).", "", ""};
    t["GLIDE"]["in:pitch"] = LearnEntry{"CV de note à conduire (1 V/oct ou autre). Sans câble, la sortie gèle à la dernière valeur.", "", ""};
    t["GLIDE"]["in:slide"] = LearnEntry{"Gate qui active le glissement en MODE 1 — amenez-le d’une ligne de TRIGSEQ/TURING pour un slide génératif.", "", ""};
    t["GLIDE"]["in:gate"] = LearnEntry{"Gate de la note, pour le MODE 2 (legato) : un front montant = une attaque détachée (il saute) ; soutenu = il glisse.", "", ""};
    t["GLIDE"]["out:out"] = LearnEntry{"La CV de note, maintenant conduite.", "", ""};
    t["GLIDE"]["out:moving"] = LearnEntry{"Haut pendant qu’il glisse.", "", ""};
    t["GLIDE"]["out:done"] = LearnEntry{"Une impulsion de ~2 ms à l’arrivée sur la cible — pour qu’un accent, un ratchet ou un changement de timbre réagisse à « arrivé ».", "", ""};
    t["CONTROL"]["scale1"] = LearnEntry{"Atténuverseur du canal 1 — gain de −2 à 2 (négatif inverse).", "", ""};
    t["CONTROL"]["offset1"] = LearnEntry{"Constante ajoutée après SCALE — avec SCALE=0 cela devient une source de tension manuelle.", "", ""};
    t["CONTROL"]["rectify1"] = LearnEntry{"Redressement continu : 0 passe, 0,5 demi-onde (= max(x,0) exact), 1 onde complète.", "", ""};
    t["CONTROL"]["slew1"] = LearnEntry{"Temps de slew du canal 1 (0-2 s).", "", ""};
    t["CONTROL"]["curve1"] = LearnEntry{"Forme du slew : 0 linéaire (pente constante — portamento), 1 exponentiel (RC — un suiveur d’enveloppe).", "RECT + SLEW = le suiveur d’enveloppe classique (redresser, puis passe-bas).", ""};
    t["CONTROL"]["scale2"] = LearnEntry{"Atténuverseur du canal 2.", "", ""};
    t["CONTROL"]["offset2"] = LearnEntry{"Comme OFFSET1, canal 2.", "", ""};
    t["CONTROL"]["rectify2"] = LearnEntry{"Comme RECT1, canal 2.", "", ""};
    t["CONTROL"]["slew2"] = LearnEntry{"Temps de slew du canal 2.", "", ""};
    t["CONTROL"]["curve2"] = LearnEntry{"Comme CRV1, canal 2.", "", ""};
    t["CONTROL"]["drift"] = LearnEntry{"Marche lente opt-in dans les deux offsets — elle « humanise » une tension immobile.", "", ""};
    t["CONTROL"]["sum_mode"] = LearnEntry{"SUM = la somme (avec plafond) ou la moyenne des deux canaux.", "", ""};
    t["CONTROL"]["in:in1"] = LearnEntry{"Entrée du canal 1.", "", ""};
    t["CONTROL"]["in:in2"] = LearnEntry{"Entrée du canal 2.", "", ""};
    t["CONTROL"]["out:out1"] = LearnEntry{"Sortie traitée du canal 1.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Fr
inline void lote102() {
    LearnTable& t = learnTableFrMutable();
    t["CONTROL"]["out:out2"] = LearnEntry{"Sortie traitée du canal 2.", "", ""};
    t["CONTROL"]["out:sum"] = LearnEntry{"out1+out2, somme ou moyenne selon SUM.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote103() {
    LearnTable& t = learnTableEsMutable();
    t["FILTER"]["cutoff"] = LearnEntry{"Frecuencia de corte — por encima de ella, el sonido se atenúa.", "Un filtro sustractivo quita energía por encima (o cerca) del corte; por debajo la señal pasa casi sin cambio.", "Gírelo despacio y oiga el timbre oscurecerse. Después conecte ENVELOPE.env en FC — el corte se abre solo en cada nota."};
    t["FILTER"]["resonance"] = LearnEntry{"Realza las frecuencias cerca del corte.", "Una resonancia alta empuja el filtro cerca de la autooscilación — pasa a sonar casi como un oscilador.", "Suba RESO cerca del máximo con CUT en una nota grave: el filtro empieza a cantar solo, incluso sin entrada."};
    t["FILTER"]["spread"] = LearnEntry{"Separa las 3 salidas (low/center/high) en frecuencias distintas.", "Son 3 filtros \"hermanos\" en la misma base, apartados por SPRD — da cuerpo de multimodo sin necesitar 3 módulos.", "Compare la salida ALL con SPRD=0 (un solo filtro) y SPRD=1 (tres bien separados)."};
    t["FILTER"]["drive"] = LearnEntry{"Ganancia de entrada — empuja la señal a una saturación suave.", "Satura ANTES del filtro: el grave que entra saturado cambia lo que queda por filtrar.", "Suba DRIVE con CUT bajo: el grave engorda antes de ser cortado."};
    t["FILTER"]["in:in"] = LearnEntry{"Entrada de audio a filtrar.", "", ""};
    t["FILTER"]["in:cutoff_mod"] = LearnEntry{"CV (1 V/oct) que SE SUMA al mando CUT.", "El cable modula el corte por encima del valor del mando — girar CUT sigue funcionando con el cable conectado (motor aditivo).", ""};
    t["FILTER"]["in:res_mod"] = LearnEntry{"CV que se suma a RESO.", "", ""};
    t["FILTER"]["in:spread_mod"] = LearnEntry{"CV que se suma a SPRD.", "", ""};
    t["FILTER"]["out:low"] = LearnEntry{"Salida grave aislada (paso bajo).", "", ""};
    t["FILTER"]["out:center"] = LearnEntry{"Salida resonante central (paso banda).", "", ""};
    t["FILTER"]["out:high"] = LearnEntry{"Salida aguda aislada (paso alto).", "", ""};
    t["FILTER"]["out:all"] = LearnEntry{"La suma de las 3 salidas — la más usada para salir del filtro.", "", ""};
    t["FORMANT"]["vowel"] = LearnEntry{"Posición en la secuencia de vocales A → E → I → O → U. Cada vocal es un conjunto de 5 formantes (picos espectrales); el mando interpola entre las vecinas.", "Teoría fuente-filtro (Fant): la voz es una fuente × el filtro del tracto vocal; la vocal es donde están los 5 formantes. Datos fonéticos de voz de bajo.", "Cablee SEQUENCE → VOW: una melodía de vocales sobre un drone."};
    t["FORMANT"]["shift"] = LearnEntry{"Escala TODAS las frecuencias de formante (2^(shift·1,5), ≈ 0,35× a 2,8×) — la longitud del tracto vocal: hacia abajo = voz grande/grave, hacia arriba = voz pequeña/aguda.", "Es el formant shift — cambia el timbre de la voz sin cambiar la altura de la fuente.", ""};
    t["FORMANT"]["res"] = LearnEntry{"Estrecha las 5 bandas (anchura ÷ (1 + res·8)). 0 = coloración sutil; 1 = bandas que cantan/pitan.", "Q = frecuencia ÷ ancho de banda. Con res alto y ruido en la entrada, cada vocal se vuelve 5 tonos senoidales.", "ENVELOPE → RES: la voz se 'aprieta' en el ataque y se relaja."};
    t["FORMANT"]["mix"] = LearnEntry{"Seco ↔ resonado. 0 = paso directo.", "", ""};
    t["FORMANT"]["drift"] = LearnEntry{"Cada formante recibe un bamboleo lento e independiente (±drift·3 %) — la voz respira. Determinista (senos, sin RNG). 0 = estático.", "", ""};
    t["FORMANT"]["vocoder"] = LearnEntry{"Mezcla hacia el modo VOCODER: las GANANCIAS de las 5 bandas pasan a seguir la energía del MODULADOR (el jack MOD) en cada frecuencia de formante, en vez de la tabla de vocal. 0 = FORMANT clásico; 1 = un vocoder de 5 bandas.", "Vocoder de Homer Dudley (1938): (modulador → un banco de seguidores de envolvente por banda) × (portadora → un banco de filtros). Aquí las 5 bandas de formante son las bandas del vocoder — grueso pero vocálico. Sin MOD cableado, no hace efecto.", "Habla en MOD, un OSC/PAD rico en IN, VOCODER=1: el pad 'habla'. VOWEL elige CUÁLES 5 frecuencias se vocodan."};
    t["FORMANT"]["in:in"] = LearnEntry{"La PORTADORA — lo que va a ser moldeado (un OSC sierra, un pad, NOISE). En modo vocoder es la voz 'sintética' que habla.", "", ""};
    t["FORMANT"]["in:vowel"] = LearnEntry{"CV sumada a VOWEL (un LFO, un SEQUENCE, una envolvente…).", "", ""};
    t["FORMANT"]["in:shift"] = LearnEntry{"CV sumada a SHIFT.", "", ""};
    t["FORMANT"]["in:mod"] = LearnEntry{"El MODULADOR del vocoder — el sonido cuya envolvente espectral controlará las 5 bandas (una voz, un DRUM, una grabación). Sólo hace efecto con VOCODER > 0.", "", ""};
    t["FORMANT"]["out:out"] = LearnEntry{"Seco + las 5 bandas, mezclados por MIX, con limitador suave.", "", ""};
    t["VOCODER"]["bands"] = LearnEntry{"Cuántas bandas de frecuencia (4–20). Pocas = 'robot' grueso; muchas (16–20) = habla inteligible.", "Vocoder de Homer Dudley (1938): la energía por banda del MODULADOR controla la ganancia de la misma banda en la PORTADORA. El `FORMANT` hace lo mismo con 5 bandas de vocal; este es el vocoder dedicado, de banda ancha.", "Una voz en MOD, un pad/sierra en CAR, BANDS=16: el pad habla. BANDS=6 = el vocoder de los años 70."};
    t["VOCODER"]["shift"] = LearnEntry{"Desplaza las frecuencias de la SÍNTESIS respecto al análisis (2^(shift·1,2)) — formant shift: hacia arriba = voz pequeña, hacia abajo = voz grande, sin cambiar el habla.", "", "LFO → nada (no es una entrada); muévalo a mano para una voz que 'crece' a lo largo de la frase."};
    t["VOCODER"]["sibilance"] = LearnEntry{"Cuánto del AGUDO del modulador (> ~3,5 kHz) pasa DIRECTO — las fricativas (s, f, ch) que el análisis de banda no capta. 0 = ceceo; alto = habla nítida.", "", ""};
    t["VOCODER"]["attack"] = LearnEntry{"Ataque de los seguidores de envolvente (1–60 ms). Corto = las consonantes cortan secas; largo = todo se ablanda.", "", ""};
    t["VOCODER"]["release"] = LearnEntry{"Release (20–600 ms). Corto = staccato/inteligible; largo = las sílabas se difuminan una en otra (pad hablado).", "", ""};
    t["VOCODER"]["mix"] = LearnEntry{"Portadora seca ↔ vocodada. 0 = bypass.", "", ""};
    t["VOCODER"]["freeze"] = LearnEntry{"Congela las envolventes de las bandas — la portadora queda 'diciendo la última sílaba' para siempre. Quite el MOD después de congelar y el pad se sostiene.", "", ""};
    t["VOCODER"]["in:carrier"] = LearnEntry{"La PORTADORA — lo que va a 'hablar' (una sierra rica, un pad, un acorde, ruido). Libre → una sierra interna afinable por PIT.", "", ""};
    t["VOCODER"]["in:mod"] = LearnEntry{"El MODULADOR — la voz/habla (o un DRUM, o cualquier sonido rítmico) cuya envolvente espectral moldea la portadora.", "", ""};
    t["VOCODER"]["in:pitch"] = LearnEntry{"CV 1 V/oct para la sierra interna (sólo cuando CAR está libre).", "", ""};
    t["VOCODER"]["out:out"] = LearnEntry{"La portadora moldeada por las bandas del modulador + sibilancia, con softclip.", "", ""};
    t["RESONATOR"]["freq"] = LearnEntry{"Fundamental del banco de modos (20–5000 Hz, +CV 1 V/oct). Los parciales son múltiplos de ella (estirados por STRC).", "", ""};
    t["RESONATOR"]["structure"] = LearnEntry{"Las razones de los parciales: 0 exactamente armónico (1, 2, 3…), hasta 1 estirado/inarmónico (k·√(1+B·k²) — la rigidez de una barra/campana/cuerda gruesa).", "La misma fórmula de estiramiento de ADDITIVE.stretch.", ""};
    t["RESONATOR"]["partials"] = LearnEntry{"Cuántos modos en el banco (1–24). 1 = casi un FILTER BP muy resonante.", "", ""};
    t["RESONATOR"]["decay"] = LearnEntry{"Tiempo de anillo (la Q de los resonadores): corto = pluck, largo = arco/drone. Nunca autooscila (polos < 1).", "", ""};
    t["RESONATOR"]["damp"] = LearnEntry{"Amortiguamiento de los AGUDOS en el anillo — los parciales altos decaen antes que los graves (una cuerda de verdad: ataque brillante, cola oscura).", "", ""};
    t["RESONATOR"]["tilt"] = LearnEntry{"Inclinación espectral de las amplitudes: <0 grave fuerte (la salida LOW domina), >0 agudo fuerte (HIGH domina), 0 plano. **Barrer TILT cruza LOW↔HIGH** — la relación entre las salidas es el proceso (Three Sisters).", "", "RESONATOR.low → MIXER y .high → SWIRL; barra TILT y oiga la energía migrar entre los destinos."};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote104() {
    LearnTable& t = learnTableEsMutable();
    t["RESONATOR"]["position"] = LearnEntry{"Dónde 'golpea' la excitación — un peine sobre la entrada que anula algunos parciales (el punto de pulsación de una cuerda; 0,5 = sin armónicos pares).", "", ""};
    t["RESONATOR"]["mix"] = LearnEntry{"Seco (la excitación cruda) ↔ resonado. 0 = bypass exacto.", "", ""};
    t["RESONATOR"]["in:in"] = LearnEntry{"La EXCITACIÓN — golpee con lo que quiera (un DRUM, NOISE, una voz); el ataque del sonido se vuelve una baqueta. Libre → un ruido interno de −36 dB arquea el banco (modo autónomo — canto de copa).", "", ""};
    t["RESONATOR"]["in:strike"] = LearnEntry{"Excitador incorporado: cada flanco de subida inyecta una ráfaga de ruido de ~3 ms (un mazo). TRIGSEQ → STRK = el banco toca un ritmo.", "", ""};
    t["RESONATOR"]["in:freq_mod"] = LearnEntry{"CV 1 V/oct sumada a FREQ.", "", ""};
    t["RESONATOR"]["out:low"] = LearnEntry{"Suma del 1/3 grave de los parciales (con MIX).", "", ""};
    t["RESONATOR"]["out:mid"] = LearnEntry{"El 1/3 del medio.", "", ""};
    t["RESONATOR"]["out:high"] = LearnEntry{"El 1/3 agudo — cruza con LOW cuando barre TILT.", "", ""};
    t["WASP"]["cutoff"] = LearnEntry{"Frecuencia de corte.", "", ""};
    t["WASP"]["resonance"] = LearnEntry{"Resonancia — cerca de 1 el filtro autooscila, más \"acañado\" que el FILTER común.", "", ""};
    t["WASP"]["mode"] = LearnEntry{"LP ↔ BP ↔ HP.", "", ""};
    t["WASP"]["drive"] = LearnEntry{"Ganancia de entrada — empuja la señal al recortador ANTES del filtro.", "", ""};
    t["WASP"]["grit"] = LearnEntry{"Rodilla del recortador en el lazo — cuanto más GRIT, más pronto y más duro recorta.", "Estudiado del EDP Wasp (1978): un inversor CMOS 4069 usado como ganancia dentro de un Sallen-Key no lineal.", ""};
    t["WASP"]["bias"] = LearnEntry{"Techo asimétrico — suma armónicos pares (más \"buzz\") y bloquea la DC.", "", ""};
    t["WASP"]["drift"] = LearnEntry{"Paseo lento y correlacionado en el corte/resonancia.", "", ""};
    t["WASP"]["in:in"] = LearnEntry{"Entrada de audio.", "", ""};
    t["WASP"]["in:cutoff_mod"] = LearnEntry{"CV que se suma a CUT.", "", ""};
    t["WASP"]["in:res_mod"] = LearnEntry{"CV que se suma a RESO.", "", ""};
    t["WASP"]["out:out"] = LearnEntry{"Salida filtrada/recortada.", "", ""};
    t["LPG"]["mode"] = LearnEntry{"Crossfade filtro↔VCA — 0 sólo filtro, 1 sólo VCA, 0,5 los dos totalmente activos (el LPG clásico, se cierra del todo cuando la envolvente cae a 0).", "", ""};
    t["LPG"]["response"] = LearnEntry{"Tiempo de la cola tras el golpe (~30 ms a 2,5 s) — la \"memoria\" del LDR simulado.", "Sube rápido (~2 ms) siempre; baja despacio y frena cerca de 0 — respuesta asimétrica de vactrol, no una envolvente simétrica común.", ""};
    t["LPG"]["offset"] = LearnEntry{"Apertura de reposo — cuánto queda abierto el LPG incluso sin golpe.", "", ""};
    t["LPG"]["resonance"] = LearnEntry{"Resonancia del filtro de 2 polos.", "", ""};
    t["LPG"]["bounce"] = LearnEntry{"Sobreoscilación tras el golpe — una senoide amortiguada se suma a la envolvente justo después del STRIKE, simulando el \"repique\" del vactrol.", "", ""};
    t["LPG"]["drift"] = LearnEntry{"Paseo lento y correlacionado en la cola de respuesta.", "", ""};
    t["LPG"]["in:in"] = LearnEntry{"Entrada de audio a golpear.", "", ""};
    t["LPG"]["in:strike"] = LearnEntry{"Trigger — abre la envolvente en el flanco de subida, el \"golpe\".", "", ""};
    t["LPG"]["in:cv"] = LearnEntry{"CV que se suma a STRIKE — abre el LPG desde fuera, sin trigger.", "", ""};
    t["LPG"]["out:out"] = LearnEntry{"Audio × la envolvente de vactrol — el timbre plucky de la costa oeste.", "", ""};
    t["VCA"]["level1"] = LearnEntry{"Ganancia manual del canal 1.", "ganancia = LVL1 + CV1_AMOUNT · cv1 — el mando sigue vivo con la CV conectada (suma por PUERTO, no por connectToParameter).", ""};
    t["VCA"]["cv1_amount"] = LearnEntry{"Atenuversor de la entrada CV1 (−1..1) — se suma a LVL1.", "", ""};
    t["VCA"]["response1"] = LearnEntry{"0 = lineal (bueno para sumar CV), 1 = exponencial (\"dB-lineal\", bueno para volumen de audio).", "ganancia_final = ganancia^(1+3·resp).", ""};
    t["VCA"]["in:in1"] = LearnEntry{"Entrada de audio o CV del canal 1.", "", ""};
    t["VCA"]["in:cv1"] = LearnEntry{"CV de control de la ganancia del canal 1.", "", ""};
    t["VCA"]["out:out1"] = LearnEntry{"Salida del canal 1.", "", ""};
    t["VCA"]["level2"] = LearnEntry{"Ganancia manual del canal 2 (igual que el canal 1).", "", ""};
    t["VCA"]["cv2_amount"] = LearnEntry{"Atenuversor de la entrada CV2 (−1..1) — se suma a LVL2.", "", ""};
    t["VCA"]["response2"] = LearnEntry{"Igual que RSP1, para el canal 2.", "", ""};
    t["VCA"]["in:in2"] = LearnEntry{"Entrada de audio o CV del canal 2.", "", ""};
    t["VCA"]["in:cv2"] = LearnEntry{"CV de control de la ganancia del canal 2.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote105() {
    LearnTable& t = learnTableEsMutable();
    t["VCA"]["out:out2"] = LearnEntry{"Salida del canal 2.", "", ""};
    t["VCA"]["saturation"] = LearnEntry{"El color del par diferencial (OTA): satura la ENTRADA antes de la ganancia, así el carácter no depende del volumen. 0 = el VCA limpio de siempre; 1 = bien saturado (con antialiasing).", "", ""};
    t["VCA"]["drift"] = LearnEntry{"Oscilación lenta y correlacionada en las dos ganancias (±~3% como máximo) — \"el VCA respira\".", "", ""};
    t["VCA"]["out:sum"] = LearnEntry{"out1 + out2, con techo suave — un minimezclador de 2 canales de regalo.", "", ""};
    t["VCA4"]["level1"] = LearnEntry{"Ganancia manual del canal 1 (el mando al que CV1 se suma — modulación por PUERTO, el mando sigue vivo).", "Un banco de 4 VCA + un mezclador — Mutable Veils / Intellijel Quad VCA. El `VCA` (#20) es doble; este es el banco para patch grande.", ""};
    t["VCA4"]["cv1_amt"] = LearnEntry{"Atenuversor de CV1 (−1..1) — se suma a LVL1. Negativo INVIERTE la acción de la CV.", "", ""};
    t["VCA4"]["in:in1"] = LearnEntry{"Audio (o CV) del canal 1.", "", ""};
    t["VCA4"]["in:cv1"] = LearnEntry{"CV de la ganancia del canal 1.", "", ""};
    t["VCA4"]["out:out1"] = LearnEntry{"Salida del canal 1.", "", ""};
    t["VCA4"]["level2"] = LearnEntry{"Ganancia manual del canal 2.", "", ""};
    t["VCA4"]["cv2_amt"] = LearnEntry{"Atenuversor de CV2.", "", ""};
    t["VCA4"]["in:in2"] = LearnEntry{"Audio del canal 2.", "", ""};
    t["VCA4"]["in:cv2"] = LearnEntry{"CV de la ganancia del canal 2.", "", ""};
    t["VCA4"]["out:out2"] = LearnEntry{"Salida del canal 2.", "", ""};
    t["VCA4"]["level3"] = LearnEntry{"Ganancia manual del canal 3.", "", ""};
    t["VCA4"]["cv3_amt"] = LearnEntry{"Atenuversor de CV3.", "", ""};
    t["VCA4"]["in:in3"] = LearnEntry{"Audio del canal 3.", "", ""};
    t["VCA4"]["in:cv3"] = LearnEntry{"CV de la ganancia del canal 3.", "", ""};
    t["VCA4"]["out:out3"] = LearnEntry{"Salida del canal 3.", "", ""};
    t["VCA4"]["level4"] = LearnEntry{"Ganancia manual del canal 4.", "", ""};
    t["VCA4"]["cv4_amt"] = LearnEntry{"Atenuversor de CV4.", "", ""};
    t["VCA4"]["in:in4"] = LearnEntry{"Audio del canal 4.", "", ""};
    t["VCA4"]["in:cv4"] = LearnEntry{"CV de la ganancia del canal 4.", "", ""};
    t["VCA4"]["out:out4"] = LearnEntry{"Salida del canal 4.", "", ""};
    t["VCA4"]["curve"] = LearnEntry{"COMPARTIDO: 0 = lineal (bueno para sumar CV), 1 = exponencial (dB-lineal, bueno para volumen percibido de audio). `ganancia^(1+3·curve)`.", "", ""};
    t["VCA4"]["mix_gain"] = LearnEntry{"Ganancia de la salida MIX (0–2×) — la suma de los 4 canales con techo suave. Un mezclador de 4 canales de regalo.", "", ""};
    t["VCA4"]["drift"] = LearnEntry{"Oscilación lenta y SEMBRADA en las 4 ganancias (±~3 %) — el banco respira. Determinista. 0 = estático.", "", ""};
    t["VCA4"]["out:mix"] = LearnEntry{"Suma de los 4 canales × MIXG, con techo suave.", "", ""};
    t["VCA4"]["in:chain"] = LearnEntry{"CHAIN: audio sumado a la mezcla antes de MIXG.", "Encadena dos VCA4: el MIX de uno en el CHAIN del otro da 8 canales en una salida.", ""};
    t["VCA4"]["in:mixcv"] = LearnEntry{"MXCV: CV de la ganancia de la mezcla — con cable, MIXG se multiplica por la CV (0..1).", "Una ENVOLVENTE o un LFO aquí hace el fundido de los 4 canales a la vez.", ""};
    t["DYNAMICS"]["thresh"] = LearnEntry{"Umbral: por encima (compresor) el sonido se baja; por debajo (gate) el sonido se cierra. −48 a 0 dB; la CV THR suma ±24 dB.", "El detector compara el nivel que oye con el umbral, en dB — la curva estática del compresor (Giannoulis, Massberg y Reiss, 2012).", ""};
    t["DYNAMICS"]["ratio"] = LearnEntry{"Cuánto baja: 4 = cada 4 dB por encima del umbral se vuelven 1. Al máximo (20) se vuelve limitador: nada pasa del umbral. En GATE, cuánto cierra por debajo.", "", ""};
    t["DYNAMICS"]["attack"] = LearnEntry{"Qué tan rápido empieza a bajar cuando el sonido pasa el umbral (0,1–200 ms). Rápido corta el golpe; lento deja pasar el ataque y comprime el cuerpo.", "", "Ataque ~20 ms en un DRUM: el golpe pasa y la cola se sostiene — más «pegada»."};
    t["DYNAMICS"]["release"] = LearnEntry{"Qué tan rápido suelta después (5 ms–2 s). Demasiado corto hace que el sonido «bombee»; largo sostiene la reducción entre notas.", "", ""};
    t["DYNAMICS"]["knee"] = LearnEntry{"Rodilla: 0 = la compresión empieza de golpe en el umbral; hasta 12 dB = empieza poco a poco antes, más transparente.", "", ""};
    t["DYNAMICS"]["makeup"] = LearnEntry{"Ganancia de compensación tras la compresión (0–24 dB): devuelve el nivel que quitó.", "", ""};
    t["DYNAMICS"]["side_mix"] = LearnEntry{"Lo que el detector OYE: 0 = la propia entrada; 1 = SIDE (cualquier cable). En medio, una mezcla. Sin SIDE conectado, oye siempre la entrada.", "Así un sonido hace bajar a otro (ducking): el bombo en SIDE, el pad en IN.", "DRUM → SIDE, un CHORD → IN, SIDE = 1: el acorde respira al ritmo del bombo."};
    t["DYNAMICS"]["detect"] = LearnEntry{"RMS encendido: el detector oye la energía media (~10 ms) — reacciona al cuerpo del sonido, más musical. Apagado: el pico — reacciona a cada golpe.", "", ""};
    t["DYNAMICS"]["mode"] = LearnEntry{"GATE encendido: se vuelve noise gate (expansor hacia abajo) — cierra lo que queda bajo el umbral. Apagado: compresor.", "", ""};
    t["DYNAMICS"]["breath"] = LearnEntry{"Desvío Rasgo: el release sigue el intervalo entre los golpes que oye — la compresión respira al tempo de la música. 0 = release fijo.", "Mide el tiempo de un golpe al siguiente y lleva el release hacia ~60 % de ese intervalo, en proporción a BRTH.", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote106() {
    LearnTable& t = learnTableEsMutable();
    t["DYNAMICS"]["drift"] = LearnEntry{"Desvío Rasgo: en cada golpe, ataque y release varían un poco (hasta una octava de tiempo) por un azar SEMBRADO — el bombeo nunca es mecánico. 0 = fijo. Determinista.", "", ""};
    t["DYNAMICS"]["in:in"] = LearnEntry{"El sonido a comprimir (mono o estéreo — los canales se detectan juntos). Sin cable, el módulo queda en silencio, como el VCA.", "", ""};
    t["DYNAMICS"]["in:side"] = LearnEntry{"Sidechain: cualquier señal que el detector deba oír (con SIDE cerca de 1). Sin IN y con SIDE, las salidas ENV y GR siguen moviéndose — el módulo se vuelve generador de modulación.", "", ""};
    t["DYNAMICS"]["in:thr"] = LearnEntry{"CV sumada al umbral: −1..+1 = −24..+24 dB.", "", ""};
    t["DYNAMICS"]["out:out"] = LearnEntry{"La entrada, comprimida (o cerrada por el gate), con el GAIN.", "", ""};
    t["DYNAMICS"]["out:env"] = LearnEntry{"El nivel que oye el detector, como señal de control 0–1 (−60..0 dB), con la misma balística ATK/REL. Un seguidor de envolvente.", "", "ENV → CUT de un FILTER: el filtro se abre con la fuerza de lo que oye el detector."};
    t["DYNAMICS"]["out:gr"] = LearnEntry{"Cuánto está bajando ahora, como señal 0–1 (0..24 dB de reducción). Desvío Rasgo: la compresión se vuelve modulación.", "", "GR → un VCA invertido en otro sonido: uno sube cuando el otro se comprime."};
    t["ARP"]["chord"] = LearnEntry{"El acorde a arpegiar — los 10 formatos del CHORD: unísono, octavas, quinta, mayor, menor, sus4, maj7, min7, dim, add9. La CV CHD se suma.", "", ""};
    t["ARP"]["inversion"] = LearnEntry{"Inversión (0–3): las notas más graves suben una octava — el mismo acorde con otra nota abajo.", "", ""};
    t["ARP"]["octaves"] = LearnEntry{"Cuántas octavas recorre el arpegio (1–4).", "", ""};
    t["ARP"]["mode"] = LearnEntry{"El camino por las notas: 0 sube, 1 baja, 2 ida y vuelta, 3 ida y vuelta repitiendo los extremos, 4 aleatorio, 5 barajado (cada ciclo una permutación), 6 divergir (del centro hacia afuera), 7 converger (de afuera hacia el centro).", "Aleatorio y barajado son SEMBRADOS: el mismo patch toca la misma secuencia. Divergir/converger es desvío Rasgo.", ""};
    t["ARP"]["skip"] = LearnEntry{"Desvío Rasgo: probabilidad de pausa en cada paso (0–1) — el arpegio respira. Sembrado: determinista.", "", "SKIP ~0,3 con el modo barajado: una línea que parece improvisada."};
    t["ARP"]["rate"] = LearnEntry{"Velocidad del reloj interno (0,01–40 Hz), usado cuando CLK está libre — el ARP suena al cargar.", "", ""};
    t["ARP"]["gate_len"] = LearnEntry{"Duración de cada nota, como fracción del paso (5–95 %).", "", ""};
    t["ARP"]["in:clock"] = LearnEntry{"Reloj externo: una nota por pulso. Libre → el reloj interno (RATE).", "", "CLOCK.euclid → CLK: el arpegio en ritmo euclidiano."};
    t["ARP"]["in:reset"] = LearnEntry{"Vuelve al comienzo del ciclo en el paso siguiente.", "", ""};
    t["ARP"]["in:root"] = LearnEntry{"La tónica en 1 V/oct. Acepta directamente la salida ROOT del HARMONY: el arpegio sigue la progresión (desvío Rasgo).", "", "HARMONY.root → ROOT, HARMONY.advance ← un CLOCK lento: una progresión arpegiada."};
    t["ARP"]["in:chord_cv"] = LearnEntry{"CV que se suma al CHORD: cada 1/9 cambia de formato.", "", ""};
    t["ARP"]["out:pitch"] = LearnEntry{"La nota actual en 1 V/oct. Conéctela al PITCH de un OSC, WAVETABLE, STRING…", "", ""};
    t["ARP"]["out:gate"] = LearnEntry{"El gate de cada nota (nada en los pasos saltados por SKIP). Conéctelo a un ENVELOPE o al TRIG de una voz.", "", ""};
    t["ARP"]["out:eos"] = LearnEntry{"Un pulso al comienzo de cada ciclo del arpegio.", "", "EOS → ADVANCE del HARMONY: el acorde cambia en cada vuelta del arpegio."};
    t["MOUSSE"]["stiff"] = LearnEntry{"La rigidez de la espuma: blanda (se hunde mucho) ↔ dura (se hunde poco).", "", ""};
    t["MOUSSE"]["visc"] = LearnEntry{"La viscosidad: el tiempo de la parte lenta (0,05–8 s) — cuánto tarda el fluido en escurrir.", "", ""};
    t["MOUSSE"]["slow"] = LearnEntry{"Cuánto de la deformación es lenta (fluido) y cuánto instantánea (muelle): 0 = goma, 1 = espuma viscoelástica.", "", ""};
    t["MOUSSE"]["recover"] = LearnEntry{"Cuántas veces más despacio vuelve de lo que se hunde (1–8).", "", ""};
    t["MOUSSE"]["force"] = LearnEntry{"La fuerza de cada golpe (HIT o los toques autónomos).", "", ""};
    t["MOUSSE"]["fatigue"] = LearnEntry{"Desvío Rasgo: cada golpe ablanda un poco la espuma, que se endurece de nuevo en ~6 s — golpes seguidos hunden cada vez más.", "", ""};
    t["MOUSSE"]["rate"] = LearnEntry{"Sin HIT conectado, la espuma se toca sola a esta velocidad (0,05–4 Hz), con fuerza que varía por azar sembrado.", "", ""};
    t["MOUSSE"]["in:hit"] = LearnEntry{"Cada disparo es un empujón que decae en ~80 ms.", "", ""};
    t["MOUSSE"]["in:press"] = LearnEntry{"Presión continua (0–1): un dedo apoyado en la espuma.", "", ""};
    t["MOUSSE"]["out:depth"] = LearnEntry{"Cuánto está hundida la espuma (0–1): una envolvente blanda.", "", ""};
    t["MOUSSE"]["out:speed"] = LearnEntry{"La velocidad de la deformación (0–1): alta en el golpe, baja en la vuelta lenta.", "", ""};
    t["MOUSSE"]["out:rest"] = LearnEntry{"Gate encendido mientras la espuma está en reposo.", "", ""};
    t["PENDULUM"]["energy"] = LearnEntry{"La energía del lanzamiento: de un balanceo suave (regular) a cabeza abajo (caos, el brazo de abajo da vueltas).", "", ""};
    t["PENDULUM"]["ratio"] = LearnEntry{"La longitud del brazo de abajo respecto al de arriba (0,3–2).", "", ""};
    t["PENDULUM"]["mass"] = LearnEntry{"La masa de abajo respecto a la de arriba (0,2–3).", "", ""};
    t["PENDULUM"]["speed"] = LearnEntry{"La escala de tiempo: 1 = un péndulo de 1 m en la Tierra (~2 s por vaivén).", "", ""};
    t["PENDULUM"]["damp"] = LearnEntry{"La fricción: gasta la energía poco a poco.", "", ""};
    t["PENDULUM"]["auto"] = LearnEntry{"Desvío Rasgo: cuando la energía cae a un quinto, un empujón sembrado devuelve el movimiento — el péndulo nunca se detiene.", "", ""};
    t["PENDULUM"]["in:kick"] = LearnEntry{"Cada disparo empuja el brazo de abajo: más energía, más caos.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote107() {
    LearnTable& t = learnTableEsMutable();
    t["PENDULUM"]["in:speed_cv"] = LearnEntry{"CV en la velocidad: cada +1 la duplica.", "", ""};
    t["PENDULUM"]["out:x1"] = LearnEntry{"Posición horizontal de la punta de arriba (−1..1).", "", ""};
    t["PENDULUM"]["out:y1"] = LearnEntry{"Posición vertical de la punta de arriba (−1..1).", "", ""};
    t["PENDULUM"]["out:x2"] = LearnEntry{"Posición horizontal de la punta de abajo (−1..1) — la más caótica.", "", ""};
    t["PENDULUM"]["out:y2"] = LearnEntry{"Posición vertical de la punta de abajo (−1..1).", "", ""};
    t["PENDULUM"]["out:cross"] = LearnEntry{"Un pulso cuando la punta de abajo pasa por el medio: el ritmo del vaivén.", "", ""};
    t["PENDULUM"]["out:flip"] = LearnEntry{"Un pulso cuando el brazo de abajo da la vuelta por arriba: la señal del caos.", "", ""};
    t["PRISM"]["disp"] = LearnEntry{"La dispersión: cuánto se retrasa el color más lento (0–400 ms).", "", ""};
    t["PRISM"]["curve"] = LearnEntry{"Qué color avanza más despacio: +1 los agudos (como el vidrio), −1 los graves (dispersión anómala, desvío Rasgo), 0 todos iguales.", "", ""};
    t["PRISM"]["spread"] = LearnEntry{"El abanico estéreo: graves a la izquierda, agudos a la derecha — el arco iris en el espacio.", "", ""};
    t["PRISM"]["feedback"] = LearnEntry{"Desvío Rasgo: cada color vuelve al prisma — ecos que se separan en colores en cada vuelta.", "", ""};
    t["PRISM"]["mix"] = LearnEntry{"Seco (0) ↔ húmedo (1) en la salida OUT.", "", ""};
    t["PRISM"]["in:in"] = LearnEntry{"El sonido a descomponer (mono o estéreo, sumado).", "", ""};
    t["PRISM"]["in:disp_cv"] = LearnEntry{"CV en la dispersión (±200 ms por voltio).", "", ""};
    t["PRISM"]["out:out"] = LearnEntry{"La mezcla seco/húmedo (MIX), con el abanico estéreo.", "", ""};
    t["PRISM"]["out:wet"] = LearnEntry{"Sólo los colores, sin la señal seca.", "", ""};
    t["CELL"]["rule"] = LearnEntry{"La regla del autómata (0–255, Wolfram): cómo nace cada célula de su vecindad. 30 y 110 son caóticas; 90 dibuja triángulos; 184 avanza como el tráfico.", "", ""};
    t["CELL"]["cells"] = LearnEntry{"Cuántas células tiene la fila (8–24). La fila es circular: la última es vecina de la primera.", "", ""};
    t["CELL"]["head"] = LearnEntry{"Dónde lee la cabeza la fila: la célula debajo da el gate; las tres siguientes eligen la nota.", "", ""};
    t["CELL"]["rate"] = LearnEntry{"Velocidad del reloj interno (0,05–30 Hz), usado cuando CLK está libre — una generación por pulso. CELL suena al cargar.", "", ""};
    t["CELL"]["mutate"] = LearnEntry{"Desvío Rasgo: probabilidad, en cada generación, de invertir una célula (sembrada). La regla nunca se congela del todo.", "", ""};
    t["CELL"]["range"] = LearnEntry{"Octavas extra (0–2): cada una entra cuando la célula siguiente está viva. 0 = sólo los 8 grados de la pentatónica.", "", ""};
    t["CELL"]["gate_len"] = LearnEntry{"Duración de cada gate, como fracción del paso (5–95 %).", "", ""};
    t["CELL"]["in:clock"] = LearnEntry{"Reloj externo: una generación por pulso. Libre → el reloj interno (RATE).", "", ""};
    t["CELL"]["in:reset"] = LearnEntry{"Sortea una fila nueva (sembrada) y vuelve a empezar.", "", ""};
    t["CELL"]["in:rule_cv"] = LearnEntry{"CV que se suma a la regla: 0–1 recorre las 256 reglas.", "", ""};
    t["CELL"]["out:pitch"] = LearnEntry{"La nota en 1 V/oct: las tres células tras la cabeza, leídas como número binario, eligen un grado de la pentatónica mayor.", "", ""};
    t["CELL"]["out:gate"] = LearnEntry{"Gate cuando la célula bajo la cabeza está viva.", "", ""};
    t["CELL"]["out:density"] = LearnEntry{"La fracción de células vivas (0–1): una CV que sigue la vida de la fila.", "", ""};
    t["CELL"]["out:eos"] = LearnEntry{"Un pulso cuando la fila muere o se detiene y renace sola.", "", ""};
    t["MARKOV"]["temp"] = LearnEntry{"Desvío Rasgo: la temperatura del sorteo. 0 = siempre la transición más probable (repite lo aprendido); 1 = las probabilidades aprendidas; 2 = casi uniforme (inventa).", "", ""};
    t["MARKOV"]["memory"] = LearnEntry{"Cuánto recuerda: 1 = nunca olvida; cerca de 0 = las transiciones antiguas se desvanecen y la cadena sigue lo que suena ahora.", "", ""};
    t["MARKOV"]["octave"] = LearnEntry{"Transpone la salida en octavas (−2..+2).", "", ""};
    t["MARKOV"]["rate"] = LearnEntry{"Velocidad del reloj interno (0,05–30 Hz), cuando CLK está libre. MARKOV suena al cargar, en un paseo pentatónico.", "", ""};
    t["MARKOV"]["gate_len"] = LearnEntry{"Duración de cada nota, como fracción del paso (5–95 %).", "", ""};
    t["MARKOV"]["learn"] = LearnEntry{"Encendido: aprende lo que llega a LRN.P/LRN.G. Apagado: congela lo aprendido y sólo improvisa.", "", ""};
    t["MARKOV"]["in:clock"] = LearnEntry{"Reloj externo: una nota por pulso. Libre → el reloj interno (RATE).", "", ""};
    t["MARKOV"]["in:learn_pitch"] = LearnEntry{"La altura a aprender, en 1 V/oct (sólo cuenta la clase de altura: 12 notas).", "", ""};
    t["MARKOV"]["in:learn_gate"] = LearnEntry{"Cada gate aquí lee LRN.P y cuenta una transición de la nota anterior a ésta.", "", ""};
    t["MARKOV"]["in:reset"] = LearnEntry{"Olvida todo y vuelve al paseo pentatónico.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote108() {
    LearnTable& t = learnTableEsMutable();
    t["MARKOV"]["out:pitch"] = LearnEntry{"La nota improvisada en 1 V/oct, en la octava de la última nota aprendida.", "", ""};
    t["MARKOV"]["out:gate"] = LearnEntry{"El gate de cada nota improvisada.", "", ""};
    t["MARKOV"]["out:surprise"] = LearnEntry{"Desvío Rasgo: cuán improbable fue la nota tocada (0 = la esperada, 1 = la más rara). Una CV para mover el resto del patch.", "", ""};
    t["COHERENCE"]["window"] = LearnEntry{"Cuántas notas recuerda la COHERENCIA para medir el orden (4–32).", "", ""};
    t["COHERENCE"]["threshold"] = LearnEntry{"A partir de qué orden la línea cuenta como demasiado previsible (0–1). Por encima, la presión sube.", "", ""};
    t["COHERENCE"]["patience"] = LearnEntry{"Cuántas notas previsibles seguidas antes de romperse (1–16). La presión sube 1/PAC por nota; una nota imprevisible la corta a la mitad.", "", ""};
    t["COHERENCE"]["scar"] = LearnEntry{"La cicatriz: durante cuántas notas tras una ruptura la presión no sube (0–16).", "", ""};
    t["COHERENCE"]["in:pitch"] = LearnEntry{"La línea a escuchar, en 1 V/oct (solo cuenta la clase de altura: 12 notas).", "", ""};
    t["COHERENCE"]["in:gate"] = LearnEntry{"Cada gate aquí es una nota. Sin cable, se cuenta una nota cuando cambia la clase de altura.", "", ""};
    t["COHERENCE"]["in:reset"] = LearnEntry{"Olvida la ventana y pone la presión a cero.", "", ""};
    t["COHERENCE"]["out:order"] = LearnEntry{"El orden de la línea (0–1): 1 = siempre la misma nota; 0 = las 12 por igual. Es 1 menos la entropía de Shannon de la ventana.", "", ""};
    t["COHERENCE"]["out:pressure"] = LearnEntry{"La presión acumulada (0–1): sube con orden sostenido y se vuelve el pulso COLLAPSE al romperse.", "", ""};
    t["COHERENCE"]["out:collapse"] = LearnEntry{"Un pulso cuando el orden se rompe — para reiniciar un secuenciador, empujar un péndulo, abrir un filtro.", "", ""};
    t["COHERENCE"]["out:surprise"] = LearnEntry{"Cuán rara era la nota que acaba de sonar, en la ventana antes de ella (0 = la más común, 1 = nunca oída).", "", ""};
    t["LADDER"]["cutoff"] = LearnEntry{"La frecuencia de corte (20 Hz–20 kHz). El pico de resonancia cae exactamente aquí, con cualquier DIODO.", "", ""};
    t["LADDER"]["resonance"] = LearnEntry{"La realimentación de la escalera: el pico en el corte crece y, cerca de 1, la escalera auto-oscila en una senoide afinada en CUT. RESO 1 es el umbral calculado para cada DIODO.", "", ""};
    t["LADDER"]["drive"] = LearnEntry{"Empuja la entrada contra la saturación del lazo (hasta ≈ +18 dB): el sonido se comprime y engorda; el nivel de salida se compensa.", "", ""};
    t["LADDER"]["comp"] = LearnEntry{"Compensación del grave: cuando la resonancia sube, la escalera pierde el grave. En 1 la ganancia del grave vuelve a 1 con cualquier RESO; en 0 el grave se hunde como en la escalera original.", "", ""};
    t["LADDER"]["diode"] = LearnEntry{"El acoplamiento entre los peldaños: 0 = transistor (peldaños aislados, redondo); 1 = diodo (cada peldaño carga al vecino, ácido); en medio, escaleras que no existen como circuito.", "", ""};
    t["LADDER"]["in:in"] = LearnEntry{"El audio a filtrar.", "", ""};
    t["LADDER"]["in:cutoff_mod"] = LearnEntry{"CV en el corte, 1 V/oct: una envolvente aquí hace el bajo sustractivo; una nota aquí afina la auto-oscilación.", "", ""};
    t["LADDER"]["in:res_mod"] = LearnEntry{"CV sumada a RESO.", "", ""};
    t["LADDER"]["out:lp4"] = LearnEntry{"Pasa-bajos de 24 dB/oct (los cuatro peldaños).", "", ""};
    t["LADDER"]["out:lp2"] = LearnEntry{"Pasa-bajos de 12 dB/oct (la toma del 2.º peldaño, con la misma realimentación): más brillo, la misma resonancia.", "", ""};
    t["ACCENT"]["metric"] = LearnEntry{"Peso de la causa MÉTRICA: el 1.er tiempo de cada CICLO de notas es fuerte; los otros pesan por jerarquía (en un ciclo de 8: el 5.º ½, el 3.º y el 7.º ¼).", "", ""};
    t["ACCENT"]["leap"] = LearnEntry{"Peso del SALTO: cuanto mayor el intervalo desde la nota anterior, más acento (una octava o más = entero).", "", ""};
    t["ACCENT"]["apex"] = LearnEntry{"Peso del ÁPICE: la nota más aguda de las últimas 8 se acentúa — el punto alto de la frase.", "", ""};
    t["ACCENT"]["external"] = LearnEntry{"Peso del acento EXTERNO (entrada ACC): CLOCK, TRIGSEQ, PHRASE y BOUNCE sirven.", "", ""};
    t["ACCENT"]["agogic"] = LearnEntry{"Peso del acento AGÓGICO: cuando la nota anterior duró mucho más que la media, esta se acentúa (el módulo solo conoce una duración cuando la nota termina).", "", ""};
    t["ACCENT"]["synco"] = LearnEntry{"Peso de la SÍNCOPA: un acento externo que cae en un tiempo débil del ciclo pesa más.", "", ""};
    t["ACCENT"]["cycle"] = LearnEntry{"El tamaño del ciclo métrico, en notas (2–16).", "", ""};
    t["ACCENT"]["rotate"] = LearnEntry{"Rotación: el tiempo fuerte se mueve una posición cada tantos ciclos (0 = quieto; 1 = cada ciclo). La métrica queda, la fase avanza.", "", ""};
    t["ACCENT"]["inherit"] = LearnEntry{"Herencia: parte del acento pasa a la nota siguiente y se reduce a la mitad en cada nota — una cola, no otro acento.", "", ""};
    t["ACCENT"]["suppress"] = LearnEntry{"Supresión: después de un acento fuerte, el siguiente cuesta más — evita que todo quede acentuado.", "", ""};
    t["ACCENT"]["depth"] = LearnEntry{"Profundidad de las salidas VCA, FC y DEC.", "", ""};
    t["ACCENT"]["in:gate"] = LearnEntry{"Cada flanco de subida es una nota.", "", ""};
    t["ACCENT"]["in:pitch"] = LearnEntry{"La altura de la nota (1 V/oct), para el SALTO y el ÁPICE.", "", ""};
    t["ACCENT"]["in:accent"] = LearnEntry{"Acento externo (0–1, continuo o gate).", "", ""};
    t["ACCENT"]["in:reset"] = LearnEntry{"Vuelve al 1.er tiempo; borra la cola y la memoria.", "", ""};
    t["ACCENT"]["out:emphasis"] = LearnEntry{"La énfasis de la nota (0–1), sostenida hasta la siguiente.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote109() {
    LearnTable& t = learnTableEsMutable();
    t["ACCENT"]["out:vca"] = LearnEntry{"Ganancia para un VCA: 1 en el acento, hasta 0,6 sin acento (con PROF 1).", "", ""};
    t["ACCENT"]["out:cutoff"] = LearnEntry{"Brillo en V/oct (hasta +2 octavas): conéctelo al FC de un LADDER o FILTER.", "", ""};
    t["ACCENT"]["out:decay"] = LearnEntry{"Articulación en V/oct negativo: conéctelo al TIME de un ENVELOPE — el acento acorta la nota, como en la 303.", "", ""};
    t["ACCENT"]["out:sweep"] = LearnEntry{"El apilamiento de la 303: cada nota sube una carga según su énfasis y se fuga despacio — acentos seguidos suben, uno solo no. Conéctelo al FC.", "", ""};
    t["ACCENT"]["out:gate"] = LearnEntry{"El gate, solo en las notas acentuadas (énfasis ≥ 0,5): para disparar un segundo sonido en los acentos.", "", ""};
    t["ACCENT"]["out:level"] = LearnEntry{"La énfasis en escalones: 0, débil, medio, fuerte (0, ⅓, ⅔, 1).", "", ""};
    t["TAP"]["beats"] = LearnEntry{"El compás: cada cuántos tiempos vuelve el UNO (1–16).", "", ""};
    t["TAP"]["spread"] = LearnEntry{"Cuán irregular puede ser la cuenta (la mayor desviación respecto de la mediana). Por encima, TAP no inventa un tempo.", "", ""};
    t["TAP"]["in:tap"] = LearnEntry{"Cada disparo es un golpe. Tres o más seguidos fijan el tempo; el primero es el «uno».", "", ""};
    t["TAP"]["in:reset"] = LearnEntry{"Olvida el tempo y la cuenta.", "", ""};
    t["TAP"]["out:clock"] = LearnEntry{"Un pulso en cada tiempo, al tempo golpeado — conéctelo al EXT del CLOCK.", "", ""};
    t["TAP"]["out:one"] = LearnEntry{"Un pulso en el tiempo fuerte (el «uno»), cada COMP tiempos.", "", ""};
    t["TAP"]["out:bpm"] = LearnEntry{"El tempo como CV (bpm/300).", "", ""};
    t["TAP"]["out:locked"] = LearnEntry{"Alto cuando hay tempo.", "", ""};
    t["FRONTEIRA"]["threshold"] = LearnEntry{"La fuerza mínima de una frontera (0,05–0,9): bajo = células cortas y muchas.", "", ""};
    t["FRONTEIRA"]["memory"] = LearnEntry{"En cuántas notas se desvanece la referencia (los máximos recientes).", "", ""};
    t["FRONTEIRA"]["min_notes"] = LearnEntry{"El tamaño mínimo de una célula, en notas.", "", ""};
    t["FRONTEIRA"]["silence"] = LearnEntry{"Silencio que cierra la frase en el acto (0,3–4 s): un pulso en FIM.", "", ""};
    t["FRONTEIRA"]["in:pitch"] = LearnEntry{"La altura de quien toca (1 V/oct): SCOPE.PIT sirve.", "", ""};
    t["FRONTEIRA"]["in:gate"] = LearnEntry{"Cada nota (SCOPE.ONS sirve); el final del gate mide la pausa.", "", ""};
    t["FRONTEIRA"]["out:boundary"] = LearnEntry{"Un pulso cuando empieza una célula nueva — una nota después (para saber si una nota es frontera hay que oír la siguiente).", "", ""};
    t["FRONTEIRA"]["out:strength"] = LearnEntry{"La fuerza de frontera de la última nota (0–1).", "", ""};
    t["FRONTEIRA"]["out:notes"] = LearnEntry{"El tamaño de la última célula cerrada (notas/16).", "", ""};
    t["FRONTEIRA"]["out:end"] = LearnEntry{"Un pulso cuando el silencio cierra la frase.", "", ""};
    t["VERSUS"]["pol_a"] = LearnEntry{"Cuánto de A entra en MIX, con el cero en el centro: a la derecha suma, a la izquierda entra invertido.", "", ""};
    t["VERSUS"]["pol_b"] = LearnEntry{"Cuánto de B entra en MIX, con el cero en el centro (por defecto: invertido — MIX es la diferencia A − B).", "", ""};
    t["VERSUS"]["offset"] = LearnEntry{"Un desplazamiento sumado a MIX.", "", ""};
    t["VERSUS"]["threshold"] = LearnEntry{"El umbral de COMP: el gate está alto mientras MIX está por encima.", "", ""};
    t["VERSUS"]["hysteresis"] = LearnEntry{"La histéresis: COMP sube por encima de UMB + HIST/2 y baja por debajo de UMB − HIST/2 — no tiembla con ruido.", "", ""};
    t["VERSUS"]["in:a"] = LearnEntry{"La señal A (audio o CV).", "", ""};
    t["VERSUS"]["in:b"] = LearnEntry{"La señal B (audio o CV).", "", ""};
    t["VERSUS"]["in:threshold_cv"] = LearnEntry{"CV sumada al umbral: el umbral puede moverse.", "", ""};
    t["VERSUS"]["out:mix"] = LearnEntry{"A·A + B·B + OFS: sumar, oponer o anular.", "", ""};
    t["VERSUS"]["out:inv"] = LearnEntry{"MIX invertido.", "", ""};
    t["VERSUS"]["out:comp"] = LearnEntry{"La decisión: alto mientras MIX está por encima del umbral.", "", ""};
    t["VERSUS"]["out:cross"] = LearnEntry{"Un pulso en cada cambio de COMP (subida y bajada).", "", ""};
    t["CLOCK"]["phasing"] = LearnEntry{"Cuánto se adelanta la salida FASE respecto de CLK (0 a 3 %): el desfase de Steve Reich. En 0, van juntas.", "", ""};
    t["CLOCK"]["out:phased"] = LearnEntry{"Un segundo reloj un poco más rápido que CLK: empiezan juntos, se separan y vuelven a coincidir.", "", ""};
    t["CLOCK"]["out:metric"] = LearnEntry{"La fuerza métrica del paso (CV): 1 en el tiempo fuerte, ½ en el medio del ciclo, ¼ en los cuartos…", "", ""};
    t["SHAPE"]["tear"] = LearnEntry{"El pliegue que se rasga: el punto de reflexión cambia en cada ciclo de la onda (en el paso por cero, así no hace clic). 0 = el pliegue de siempre.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote110() {
    LearnTable& t = learnTableEsMutable();
    t["EPICYCLE"]["rate"] = LearnEntry{"La velocidad del primer círculo (0,01 Hz a 2 kHz): lento es gesto y ritmo; a velocidad de audio, la figura se vuelve timbre.", "", ""};
    t["EPICYCLE"]["circles"] = LearnEntry{"Cuántos círculos (1–8), cada uno girando en el borde del anterior.", "", ""};
    t["EPICYCLE"]["mode"] = LearnEntry{"Velocidades y radios: CUADRADA (impares, 1/k) · SIERRA (1, 2, 3…, 1/k) · FIB-RADIO (radios 1/Fₙ) · FIB-VELOC (velocidades Fₙ). Elecciones distintas, nombradas.", "", ""};
    t["EPICYCLE"]["detune"] = LearnEntry{"Desafina las velocidades por valores irracionales: con DESV > 0 la figura nunca se cierra.", "", ""};
    t["EPICYCLE"]["phase"] = LearnEntry{"La fase de partida de todos los círculos.", "", ""};
    t["EPICYCLE"]["in:pitch"] = LearnEntry{"1 V/oct en la velocidad: para tocar la figura como una nota.", "", ""};
    t["EPICYCLE"]["in:reset"] = LearnEntry{"Vuelve todos los círculos al comienzo.", "", ""};
    t["EPICYCLE"]["out:x"] = LearnEntry{"La coordenada X de la figura (−1..1).", "", ""};
    t["EPICYCLE"]["out:y"] = LearnEntry{"La coordenada Y de la figura (−1..1).", "", ""};
    t["EPICYCLE"]["out:radius"] = LearnEntry{"La distancia al centro (0..1): pulsa cuando los círculos se suman y se anulan.", "", ""};
    t["EPICYCLE"]["out:angle"] = LearnEntry{"El ángulo de la figura (0..1).", "", ""};
    t["EPICYCLE"]["out:gate"] = LearnEntry{"Un pulso cada vez que Y cruza el cero subiendo: el ritmo del dibujo.", "", ""};
    t["POLYGON"]["n1"] = LearnEntry{"Los vértices del polígono 1 (0 = apagado, hasta 16): N pulsos igualmente espaciados por ciclo.", "", ""};
    t["POLYGON"]["phi1"] = LearnEntry{"Gira el polígono 1 (hasta un lado): los mismos vértices, desplazados.", "", ""};
    t["POLYGON"]["out:g1"] = LearnEntry{"Los vértices del polígono 1.", "", ""};
    t["POLYGON"]["n2"] = LearnEntry{"Los vértices del polígono 2 (0 = apagado, hasta 16): N pulsos igualmente espaciados por ciclo.", "", ""};
    t["POLYGON"]["phi2"] = LearnEntry{"Gira el polígono 2 (hasta un lado): los mismos vértices, desplazados.", "", ""};
    t["POLYGON"]["out:g2"] = LearnEntry{"Los vértices del polígono 2.", "", ""};
    t["POLYGON"]["n3"] = LearnEntry{"Los vértices del polígono 3 (0 = apagado, hasta 16): N pulsos igualmente espaciados por ciclo.", "", ""};
    t["POLYGON"]["phi3"] = LearnEntry{"Gira el polígono 3 (hasta un lado): los mismos vértices, desplazados.", "", ""};
    t["POLYGON"]["out:g3"] = LearnEntry{"Los vértices del polígono 3.", "", ""};
    t["POLYGON"]["n4"] = LearnEntry{"Los vértices del polígono 4 (0 = apagado, hasta 16): N pulsos igualmente espaciados por ciclo.", "", ""};
    t["POLYGON"]["phi4"] = LearnEntry{"Gira el polígono 4 (hasta un lado): los mismos vértices, desplazados.", "", ""};
    t["POLYGON"]["out:g4"] = LearnEntry{"Los vértices del polígono 4.", "", ""};
    t["POLYGON"]["cycle"] = LearnEntry{"La duración del ciclo común, en segundos (sin cable en CLK).", "", ""};
    t["POLYGON"]["steps"] = LearnEntry{"Con cable en CLK: el ciclo dura PASOS pulsos del reloj.", "", ""};
    t["POLYGON"]["in:clock"] = LearnEntry{"El reloj: el ciclo pasa a durar PASOS pulsos.", "", ""};
    t["POLYGON"]["in:reset"] = LearnEntry{"Vuelve al comienzo del ciclo.", "", ""};
    t["POLYGON"]["out:coinc"] = LearnEntry{"Un pulso cuando dos o más vértices caen juntos.", "", ""};
    t["POLYGON"]["out:eos"] = LearnEntry{"Un pulso al final de cada ciclo, cuando todos se realinean.", "", ""};
    t["POLYGON"]["out:phase"] = LearnEntry{"La posición en el ciclo (0..1).", "", ""};
    t["VIA"]["res"] = LearnEntry{"Puerta RES: la señal pasa (la resistencia).", "", ""};
    t["VIA"]["diode"] = LearnEntry{"Puerta DIODO: la señal rectificada (|x|·2 − 1) — la frecuencia se duplica.", "", ""};
    t["VIA"]["capacitor"] = LearnEntry{"Puerta CAP: el estado del condensador — el camino recuerda y suelta despacio (MEM).", "", ""};
    t["VIA"]["pulse"] = LearnEntry{"Puerta PULSO: solo el borde — la señal vuelta umbral.", "", ""};
    t["VIA"]["transistor"] = LearnEntry{"Puerta TRANS: una tanh asimétrica con el condensador (el transistor).", "", ""};
    t["VIA"]["reflux"] = LearnEntry{"Puerta REFLUJO: la señal menos la memoria del condensador — una corriente que vuelve alterada.", "", ""};
    t["VIA"]["speaker"] = LearnEntry{"Puerta ALTAVOZ: un cuerpo que resuena en CUERPO y satura — el cono que golpea su límite.", "", ""};
    t["VIA"]["memory"] = LearnEntry{"El tiempo de carga del condensador (1 ms – 2 s).", "", ""};
    t["VIA"]["body"] = LearnEntry{"La frecuencia del cuerpo del ALTAVOZ (40–400 Hz).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote111() {
    LearnTable& t = learnTableEsMutable();
    t["VIA"]["level"] = LearnEntry{"El nivel de salida.", "", ""};
    t["VIA"]["in:in"] = LearnEntry{"Lo que pasa por VIA (cualquier cable: audio o CV).", "", ""};
    t["VIA"]["in:memory_cv"] = LearnEntry{"CV en el tiempo del condensador (+1 = 16× más lento).", "", ""};
    t["VIA"]["out:out"] = LearnEntry{"La media de las puertas abiertas (el retorno compuesto).", "", ""};
    t["VIA"]["out:cap"] = LearnEntry{"El estado del condensador, como CV.", "", ""};
    t["RELATE"]["verb"] = LearnEntry{"El acto entre las dos voces: SOMBRA · HOQUETO · CONTAGIO · FRICCIÓN · ANILLO.", "", ""};
    t["RELATE"]["intensity"] = LearnEntry{"Cuánto actúa la relación.", "", ""};
    t["RELATE"]["time"] = LearnEntry{"El tiempo de la relación: el retardo de la SOMBRA, la lentitud del CONTAGIO, la reparación de la FRICCIÓN.", "", ""};
    t["RELATE"]["in:a"] = LearnEntry{"La voz A.", "", ""};
    t["RELATE"]["in:b"] = LearnEntry{"La voz B.", "", ""};
    t["RELATE"]["out:out_a"] = LearnEntry{"La voz A, transformada por la relación.", "", ""};
    t["RELATE"]["out:out_b"] = LearnEntry{"La voz B, transformada por la relación.", "", ""};
    t["RELATE"]["out:mix"] = LearnEntry{"Las dos juntas, más la fricción o el anillo.", "", ""};
    t["RELATE"]["out:meeting"] = LearnEntry{"El encuentro: cuánto suenan las dos a la vez (0–1).", "", ""};
    t["CUTUP"]["chance"] = LearnEntry{"Gestos solos: la probabilidad, en cada pulso del reloj, de un gesto sorteado.", "", ""};
    t["CUTUP"]["micro_n"] = LearnEntry{"Cuántas veces MICRO repite el comienzo del tiempo (2–8).", "", ""};
    t["CUTUP"]["mix"] = LearnEntry{"Cuánto reemplaza el gesto al presente.", "", ""};
    t["CUTUP"]["seed"] = LearnEntry{"Semilla: el orden del BURST y los gestos solos.", "", ""};
    t["CUTUP"]["in:in"] = LearnEntry{"El sonido que CUT-UP recorta (los últimos 4 s).", "", ""};
    t["CUTUP"]["in:clock"] = LearnEntry{"El reloj: da el tamaño del tiempo (sin cable, 120 BPM).", "", ""};
    t["CUTUP"]["in:stutter"] = LearnEntry{"STUT: el último tiempo, 4 veces (14–160 ms).", "", ""};
    t["CUTUP"]["in:burst"] = LearnEntry{"BURST: rodajas de los últimos 8 tiempos, barajadas como una bolsa (18–72 ms).", "", ""};
    t["CUTUP"]["in:micro"] = LearnEntry{"MICRO: el comienzo del último tiempo, repetido MICRO veces.", "", ""};
    t["CUTUP"]["in:gap"] = LearnEntry{"GAP: un tiempo de silencio, con bordes de 3 ms.", "", ""};
    t["CUTUP"]["out:out"] = LearnEntry{"El sonido, con los recortes.", "", ""};
    t["CUTUP"]["out:active"] = LearnEntry{"Alto mientras suena un gesto.", "", ""};
    t["BUDGET"]["in:g1"] = LearnEntry{"Los gates de la voz 1.", "", ""};
    t["BUDGET"]["out:o1"] = LearnEntry{"Los gates de la voz 1 que cupieron en el presupuesto.", "", ""};
    t["BUDGET"]["in:g2"] = LearnEntry{"Los gates de la voz 2.", "", ""};
    t["BUDGET"]["out:o2"] = LearnEntry{"Los gates de la voz 2 que cupieron en el presupuesto.", "", ""};
    t["BUDGET"]["in:g3"] = LearnEntry{"Los gates de la voz 3.", "", ""};
    t["BUDGET"]["out:o3"] = LearnEntry{"Los gates de la voz 3 que cupieron en el presupuesto.", "", ""};
    t["BUDGET"]["in:g4"] = LearnEntry{"Los gates de la voz 4.", "", ""};
    t["BUDGET"]["out:o4"] = LearnEntry{"Los gates de la voz 4 que cupieron en el presupuesto.", "", ""};
    t["BUDGET"]["ceiling"] = LearnEntry{"Cuántos eventos por ciclo, para todas las voces juntas (1–32).", "", ""};
    t["BUDGET"]["mode"] = LearnEntry{"Apagado = COMPITE (quien llega primero se lo lleva); encendido = COOPERA (cada voz tiene su parte; quien habló mucho cede).", "", ""};
    t["BUDGET"]["cycle"] = LearnEntry{"La duración del ciclo sin cable en CLK, en segundos.", "", ""};
    t["BUDGET"]["in:clock"] = LearnEntry{"Cada pulso abre un ciclo nuevo (el presupuesto se renueva).", "", ""};
    t["BUDGET"]["out:balance"] = LearnEntry{"Lo que queda del presupuesto (0–1).", "", ""};
    t["BUDGET"]["out:spent"] = LearnEntry{"Un pulso cuando se acaba el presupuesto.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote112() {
    LearnTable& t = learnTableEsMutable();
    t["INTERPRET"]["expression"] = LearnEntry{"Cuánto actúa el intérprete (0 = la nota cruda).", "", ""};
    t["INTERPRET"]["glide"] = LearnEntry{"La base del glide (más largo en los saltos y con SUAVIDAD).", "", ""};
    t["INTERPRET"]["vibrato"] = LearnEntry{"El vibrato de las notas largas: empieza después de 0,25 s y crece.", "", ""};
    t["INTERPRET"]["energy"] = LearnEntry{"Eje ENERGÍA del carácter: más marcato, vibrato mayor, overshoot mayor.", "", ""};
    t["INTERPRET"]["softness"] = LearnEntry{"Eje SUAVIDAD: glides largos, más legato, ataques más suaves.", "", ""};
    t["INTERPRET"]["brightness"] = LearnEntry{"Eje BRILLO: se suma a BRT.", "", ""};
    t["INTERPRET"]["drift"] = LearnEntry{"Cuánto derivan solos los tres ejes, despacio (un clima que dura varias frases).", "", ""};
    t["INTERPRET"]["in:pitch"] = LearnEntry{"Las notas que llegan (1 V/oct), de cualquier secuenciador.", "", ""};
    t["INTERPRET"]["in:gate"] = LearnEntry{"Los gates de las notas.", "", ""};
    t["INTERPRET"]["in:character"] = LearnEntry{"CV sumada a la ENERGÍA.", "", ""};
    t["INTERPRET"]["out:pitch"] = LearnEntry{"La altura tocada: glide, overshoot en los saltos, vibrato progresivo.", "", ""};
    t["INTERPRET"]["out:amp"] = LearnEntry{"La articulación (legato, staccato, marcato, tenuto, por el contexto) y el aliento.", "", ""};
    t["INTERPRET"]["out:bright"] = LearnEntry{"El brillo: registro, ápice y el eje BRILLO.", "", ""};
    t["INTERPRET"]["out:phrase"] = LearnEntry{"El estado de la frase: calma 0 · subida ⅓ · clímax ⅔ · reposo 1.", "", ""};
    t["INTERPRET"]["out:gate"] = LearnEntry{"El gate articulado (el staccato lo acorta).", "", ""};
    t["CHAOS"]["model"] = LearnEntry{"El atractor: POZO (el de siempre) · RÖSSLER (DRIVE recorre la duplicación de período hasta el caos) · AIZAWA.", "", ""};
    t["CHAOS"]["out:y"] = LearnEntry{"La segunda dimensión del atractor (en POZO, la velocidad).", "", ""};
    t["CHAOS"]["out:z"] = LearnEntry{"La tercera dimensión del atractor (en POZO, 0).", "", ""};
    t["WAVETABLE"]["deform"] = LearnEntry{"Cuánto se deforma la tabla (0 = la de siempre).", "", ""};
    t["WAVETABLE"]["deform_mode"] = LearnEntry{"PLIEGUE (la forma plegada sobre sí) o RASGÓN (en cada ciclo, la lectura salta a otro punto de la tabla, sin clic).", "", ""};
    t["MATRIX"]["history"] = LearnEntry{"Rutas con historia: el camino usado se ensancha (hasta 1,2×), el abandonado se estrecha (hasta 0,3×); la matriz olvida tras ~1 minuto sin uso.", "", ""};
    t["DRIFT"]["residue"] = LearnEntry{"La vuelta al hito nunca es idéntica: desplaza el campo y voltea un bit, en esta medida.", "", ""};
    t["DRIFT"]["elastic"] = LearnEntry{"Cómo vuelve el campo al reposo: RESORTE (el de siempre) · GOMA (libre en el centro, fuerte en los bordes) · PLÁSTICO (sin vuelta: el reposo se mueve).", "", ""};
    t["DRIFT"]["in:capture"] = LearnEntry{"Guarda AHORA el hito: el paisaje al que vuelve la deriva (con ANCHR).", "", ""};
    t["PLL"]["near_hz"] = LearnEntry{"El batimiento por debajo del cual las frecuencias cuentan como encontradas (Hz).", "", ""};
    t["PLL"]["out:meet"] = LearnEntry{"Un pulso cuando las frecuencias se encuentran (el batimiento se hace lento) — incluso sin LOCK.", "", ""};
    t["PLL"]["out:part"] = LearnEntry{"Un pulso cuando se separan de nuevo.", "", ""};
    t["PLL"]["out:beat"] = LearnEntry{"El batimiento como CV: 1 = juntas, 0 = 10 Hz o más.", "", ""};
    t["SWITCH"]["ghost"] = LearnEntry{"El escáner fantasma: mezcla en OA lo que estaba en la dirección anterior.", "", ""};
    t["SWITCH"]["ghost_lag"] = LearnEntry{"Cuántos pasos atrás lee el fantasma (1–3).", "", ""};
    t["SWITCH"]["out:ghost_out"] = LearnEntry{"La entrada de la dirección de hace ATRÁS pasos: el rastro del escáner.", "", ""};
    t["SEQUENCE"]["inertia"] = LearnEntry{"CURSOR: cuánto se guarda la velocidad del cursor de un pulso a otro.", "", ""};
    t["SEQUENCE"]["attract"] = LearnEntry{"CURSOR: cerca del OBJETIVO, positivo frena (el cursor se demora), negativo acelera (pasa por encima).", "", ""};
    t["SEQUENCE"]["target"] = LearnEntry{"CURSOR: el paso que atrae o repele.", "", ""};
    t["SEQUENCE"]["fatigue"] = LearnEntry{"Fatiga por paso: el paso que suena se cansa y, demasiado cansado, calla esa vez. 0 = lo de siempre.", "", ""};
    t["SUPPLY"]["energy"] = LearnEntry{"La tensión de alimentación (0–1): baja, el patch cede y se desencuentra; alta, devuelve presencia.", "", ""};
    t["SUPPLY"]["sag"] = LearnEntry{"Cuánto hace ceder la CARGA al riel (la batería bajo esfuerzo).", "", ""};
    t["SUPPLY"]["time"] = LearnEntry{"Cuánto tarda el riel en ceder y volver (0,05–5 s).", "", ""};
    t["SUPPLY"]["wander"] = LearnEntry{"Cuánto desencuentran las derivas D1–D4 a las voces cuando el riel está bajo.", "", ""};
    t["SUPPLY"]["in:load"] = LearnEntry{"La carga: el sonido que tira de la alimentación (el L+R del MIXER sirve).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote113() {
    LearnTable& t = learnTableEsMutable();
    t["SUPPLY"]["in:energy_cv"] = LearnEntry{"CV sumada a la ENERGÍA.", "", ""};
    t["SUPPLY"]["out:rail"] = LearnEntry{"La tensión que queda (0–1): conéctela al nivel de un VCA, al corte de un filtro, al BPM (con ganancia en el cable).", "", ""};
    t["SUPPLY"]["out:d1"] = LearnEntry{"Deriva 1 (V/oct, hasta ±60 cents) — solo con el riel bajo; conéctela a la afinación de una voz.", "", ""};
    t["SUPPLY"]["out:d2"] = LearnEntry{"Deriva 2 (otra voz).", "", ""};
    t["SUPPLY"]["out:d3"] = LearnEntry{"Deriva 3.", "", ""};
    t["SUPPLY"]["out:d4"] = LearnEntry{"Deriva 4.", "", ""};
    t["SUPPLY"]["out:fail"] = LearnEntry{"Un pulso en el apagón (riel bajo 0,25) y otro en la vuelta (sobre 0,35).", "", ""};
    t["PRESSURE"]["particles"] = LearnEntry{"Cuántas partículas hay en la caja (1–24): pocas dan un ritmo escaso e irregular; muchas, un chisporroteo de choques.", "", ""};
    t["PRESSURE"]["temp"] = LearnEntry{"La temperatura: la velocidad media de las partículas. Más caliente, más choques y más presión.", "", ""};
    t["PRESSURE"]["volume"] = LearnEntry{"El volumen de la caja: la pared derecha es un pistón. Comprimir aumenta la presión y calienta el gas.", "", ""};
    t["PRESSURE"]["attract"] = LearnEntry{"Positivo, las partículas se atraen (gas real) y, fuertes, se condensan en una gota; negativo, se repelen.", "", ""};
    t["PRESSURE"]["gate_len"] = LearnEntry{"La duración del gate de cada choque en la pared.", "", ""};
    t["PRESSURE"]["in:heat"] = LearnEntry{"Un disparo que da energía a todas las partículas de una vez: un golpe de calor.", "", ""};
    t["PRESSURE"]["in:volume_cv"] = LearnEntry{"CV en el volumen: mueve el pistón.", "", ""};
    t["PRESSURE"]["in:temp_cv"] = LearnEntry{"CV en la temperatura.", "", ""};
    t["PRESSURE"]["out:hit"] = LearnEntry{"Un gate en cada choque de partícula en el pistón.", "", ""};
    t["PRESSURE"]["out:pressure"] = LearnEntry{"La presión en las paredes (0–1): sube con el calor y la compresión.", "", ""};
    t["PRESSURE"]["out:temperature"] = LearnEntry{"La temperatura medida del gas (0–1).", "", ""};
    t["PRESSURE"]["out:x"] = LearnEntry{"La posición X de una partícula (−1..1): un CV que avanza en línea recta y rebota.", "", ""};
    t["PRESSURE"]["out:y"] = LearnEntry{"La posición Y de la misma partícula.", "", ""};
    t["ELASTIC"]["masses"] = LearnEntry{"Cuántas masas tiene la cadena (4–16): más masas, más modos y un timbre más denso.", "", ""};
    t["ELASTIC"]["tune"] = LearnEntry{"La afinación del resorte (30–1500 Hz): el modo más grave queda por debajo; los demás, cada vez más apretados en el agudo.", "", ""};
    t["ELASTIC"]["damping"] = LearnEntry{"La pérdida: poca, la cadena suena larga como un gong; mucha, un toque corto y seco.", "", ""};
    t["ELASTIC"]["stretch"] = LearnEntry{"Endurece el resorte cuanto más se estira: con señal fuerte, los modos suben y el sonido se tuerce.", "", ""};
    t["ELASTIC"]["pickup"] = LearnEntry{"Dónde se escucha la cadena: cerca del extremo, más agudo; en el medio, más grave. L y R escuchan puntos espejados.", "", ""};
    t["ELASTIC"]["mix"] = LearnEntry{"La mezcla entre el sonido que entra y la cadena.", "", ""};
    t["ELASTIC"]["in:in"] = LearnEntry{"El sonido que hace vibrar la cadena (entra como fuerza cerca de un extremo).", "", ""};
    t["ELASTIC"]["in:pluck"] = LearnEntry{"Un disparo que tira y suelta la cadena: el módulo suena solo, como un elástico pulsado.", "", ""};
    t["ELASTIC"]["in:tune_cv"] = LearnEntry{"CV en V/oct en la afinación: la tensión del elástico se mueve.", "", ""};
    t["ELASTIC"]["out:l"] = LearnEntry{"La cadena escuchada en el punto PICK.", "", ""};
    t["ELASTIC"]["out:r"] = LearnEntry{"La cadena escuchada en el punto espejado (el estéreo de la materia).", "", ""};
    t["REFRACT"]["n1"] = LearnEntry{"El índice de la 1.ª capa, donde nace la luz (1,0 el aire, 1,33 el agua, 1,5 el vidrio, 2,4 el diamante).", "", ""};
    t["REFRACT"]["n2"] = LearnEntry{"El índice de la 2.ª capa.", "", ""};
    t["REFRACT"]["n3"] = LearnEntry{"El índice de la 3.ª capa.", "", ""};
    t["REFRACT"]["n4"] = LearnEntry{"El índice de la 4.ª capa; después de ella, el rayo sale al aire.", "", ""};
    t["REFRACT"]["rate"] = LearnEntry{"La velocidad del barrido del ángulo de partida (sin cable en ANG).", "", ""};
    t["REFRACT"]["range"] = LearnEntry{"Hasta dónde barre el ángulo (0–89°): pasado el ángulo crítico, aparece la reflexión total.", "", ""};
    t["REFRACT"]["shimmer"] = LearnEntry{"El espejismo: los índices tiemblan, como el aire caliente sobre el asfalto; cerca del ángulo crítico, TIR se vuelve un ritmo irregular.", "", ""};
    t["REFRACT"]["in:angle_cv"] = LearnEntry{"El ángulo de partida por CV (−1..1 = ±RANGE); sustituye el barrido.", "", ""};
    t["REFRACT"]["in:index_cv"] = LearnEntry{"CV sumado a todos los índices a la vez (el vidrio se calienta).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote114() {
    LearnTable& t = learnTableEsMutable();
    t["REFRACT"]["out:a1"] = LearnEntry{"El ángulo del rayo en la 1.ª capa (−1..1 = ±90°).", "", ""};
    t["REFRACT"]["out:a2"] = LearnEntry{"El ángulo en la 2.ª capa.", "", ""};
    t["REFRACT"]["out:a3"] = LearnEntry{"El ángulo en la 3.ª capa.", "", ""};
    t["REFRACT"]["out:a4"] = LearnEntry{"El ángulo en la 4.ª capa.", "", ""};
    t["REFRACT"]["out:tir"] = LearnEntry{"Un pulso cuando el rayo pasa a reflejarse por completo (reflexión total) en lugar de atravesar.", "", ""};
    t["REFRACT"]["out:exit"] = LearnEntry{"El desvío lateral del rayo al atravesar las capas (−1..1).", "", ""};
    t["INTERFERENCE"]["speed"] = LearnEntry{"Cuántas franjas claras por segundo (0,05–2000): despacio es ritmo; en la banda de audio, INT se vuelve timbre.", "", ""};
    t["INTERFERENCE"]["ratio"] = LearnEntry{"La diferencia de camino de la tercera fuente, en múltiplos de la primera: cerca de 1, las franjas se agrupan en moiré.", "", ""};
    t["INTERFERENCE"]["third"] = LearnEntry{"La amplitud de la tercera fuente: 0, dos fuentes y franjas regulares; 1, el moiré más fuerte.", "", ""};
    t["INTERFERENCE"]["threshold"] = LearnEntry{"El umbral de la franja clara (la oscura usa el espejo, 1 − THR): alto, solo los picos más claros dan pulso.", "", ""};
    t["INTERFERENCE"]["coherence"] = LearnEntry{"La coherencia: 1, luz de láser (franjas nítidas); 0, luz de lámpara (la fase vaga y el patrón se vuelve niebla).", "", ""};
    t["INTERFERENCE"]["in:speed_cv"] = LearnEntry{"CV en V/oct en la velocidad.", "", ""};
    t["INTERFERENCE"]["in:ratio_cv"] = LearnEntry{"CV sumado a RATIO.", "", ""};
    t["INTERFERENCE"]["in:reset"] = LearnEntry{"Devuelve el punto de observación al centro de la pantalla (franja clara).", "", ""};
    t["INTERFERENCE"]["out:int"] = LearnEntry{"La intensidad de la luz en el punto (0–1); con SPEED alto, un sonido.", "", ""};
    t["INTERFERENCE"]["out:fringe"] = LearnEntry{"Un pulso en cada franja clara.", "", ""};
    t["INTERFERENCE"]["out:dark"] = LearnEntry{"Un pulso en cada franja oscura.", "", ""};
    t["INTERFERENCE"]["out:moire"] = LearnEntry{"La envolvente lenta de las franjas (el moiré), 0–1.", "", ""};
    t["LENS"]["focus"] = LearnEntry{"La frecuencia en foco (60–8000 Hz): su banda queda nítida.", "", ""};
    t["LENS"]["blur"] = LearnEntry{"Cuánto se desenfoca en el tiempo lo que está fuera de foco (el ataque se esparce).", "", ""};
    t["LENS"]["depth"] = LearnEntry{"La profundidad de campo, en octavas (el diafragma): cerca de 1,5 octavas, solo el foco queda nítido; más pequeña, hasta él se desenfoca; más grande, el desenfoque disminuye.", "", ""};
    t["LENS"]["mix"] = LearnEntry{"Cuánto del desenfoque entra (0 = la entrada intacta).", "", ""};
    t["LENS"]["in:in"] = LearnEntry{"El sonido que pasa por la lente.", "", ""};
    t["LENS"]["in:focus_cv"] = LearnEntry{"CV en V/oct en el foco: la lente busca.", "", ""};
    t["LENS"]["in:blur_cv"] = LearnEntry{"CV sumado a BLUR.", "", ""};
    t["LENS"]["out:l"] = LearnEntry{"La salida izquierda: lo que está fuera de foco se ensancha en el estéreo.", "", ""};
    t["LENS"]["out:r"] = LearnEntry{"La salida derecha.", "", ""};
    t["TAPE"]["drive"] = LearnEntry{"La saturación magnética: redondea los picos en lugar de cortarlos; más DRIVE, más color y más armónicos.", "", ""};
    t["TAPE"]["speed"] = LearnEntry{"La velocidad de la cinta: 0 = 7,5, 1 = 15, 2 = 30 pulgadas por segundo. Más lenta, más oscura y con más wow.", "", ""};
    t["TAPE"]["wow"] = LearnEntry{"La oscilación lenta del motor (0,3–1,2 Hz): la altura se balancea.", "", ""};
    t["TAPE"]["flutter"] = LearnEntry{"El temblor rápido del cabrestante (6–11 Hz): una aspereza en la altura.", "", ""};
    t["TAPE"]["hiss"] = LearnEntry{"El soplido del óxido, por debajo de todo.", "", ""};
    t["TAPE"]["wear"] = LearnEntry{"La cinta gastada: dropouts (el nivel cae de golpe, más apagado) y ráfagas de flutter cuando se arruga. 0 = cinta nueva.", "", ""};
    t["TAPE"]["in:in"] = LearnEntry{"El sonido que va a la cinta.", "", ""};
    t["TAPE"]["in:wear_cv"] = LearnEntry{"CV sumado a WEAR.", "", ""};
    t["TAPE"]["in:drive_cv"] = LearnEntry{"CV sumado a DRIVE.", "", ""};
    t["TAPE"]["out:out"] = LearnEntry{"El sonido que vuelve de la cinta.", "", ""};
    t["TAPE"]["out:dropout"] = LearnEntry{"Un pulso en cada dropout (para que otros módulos reaccionen a la falla).", "", ""};
    t["PREDATOR"]["period"] = LearnEntry{"La duración de un ciclo de las poblaciones (4–300 s).", "", ""};
    t["PREDATOR"]["size"] = LearnEntry{"El tamaño de la órbita: pequeño, las poblaciones oscilan poco alrededor del equilibrio; grande, auges y caídas.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote115() {
    LearnTable& t = learnTableEsMutable();
    t["PREDATOR"]["hunt"] = LearnEntry{"La caza: con el depredador en alza, capturas de vez en cuando (cada una quita presas y alimenta depredadores).", "", ""};
    t["PREDATOR"]["wild"] = LearnEntry{"El ruido del ambiente: empuja las poblaciones, y la órbita vaga entre ciclos anchos y estrechos.", "", ""};
    t["PREDATOR"]["delay"] = LearnEntry{"El retraso máximo del canon (0,2–5 s), cuando el depredador está lejos.", "", ""};
    t["PREDATOR"]["in:catch"] = LearnEntry{"Un disparo es una captura: el patch caza.", "", ""};
    t["PREDATOR"]["in:rate_cv"] = LearnEntry{"CV en V/oct en la velocidad del ciclo.", "", ""};
    t["PREDATOR"]["out:prey"] = LearnEntry{"La población de presas (0–1).", "", ""};
    t["PREDATOR"]["out:pred"] = LearnEntry{"La población de depredadores (0–1), un cuarto de ciclo detrás de la presa.", "", ""};
    t["PREDATOR"]["out:catch"] = LearnEntry{"Un pulso en cada captura.", "", ""};
    t["PREDATOR"]["out:flee"] = LearnEntry{"Un pulso en el pico de la presa: la huida.", "", ""};
    t["PREDATOR"]["out:canon"] = LearnEntry{"La línea de la presa repetida con un retraso que se encoge cuando crece el depredador: el canon que se cierra en stretto.", "", ""};
    t["SWARM"]["rate"] = LearnEntry{"El tempo medio del cardumen (0,2–16 Hz).", "", ""};
    t["SWARM"]["spread"] = LearnEntry{"Cuánto se aleja el tempo natural de cada pez del medio.", "", ""};
    t["SWARM"]["cohesion"] = LearnEntry{"De lo suelto (0: cada uno en su tiempo, heterofonía) a lo cohesionado (1: todos en el mismo pulso, homorritmia).", "", ""};
    t["SWARM"]["gate_len"] = LearnEntry{"La duración del gate, en fracción del pulso.", "", ""};
    t["SWARM"]["in:scare"] = LearnEntry{"El susto: dispersa las fases al azar, y el cardumen se reagrupa en el tiempo que COHES permite.", "", ""};
    t["SWARM"]["in:lead"] = LearnEntry{"Un reloj externo es el líder: con COHES alto y un tempo cercano a RATE, todo el cardumen es arrastrado por él.", "", ""};
    t["SWARM"]["in:cohesion_cv"] = LearnEntry{"CV sumado a COHES.", "", ""};
    t["SWARM"]["out:g1"] = LearnEntry{"El pulso del pez 1.", "", ""};
    t["SWARM"]["out:g2"] = LearnEntry{"El pulso del pez 2.", "", ""};
    t["SWARM"]["out:g3"] = LearnEntry{"El pulso del pez 3.", "", ""};
    t["SWARM"]["out:g4"] = LearnEntry{"El pulso del pez 4.", "", ""};
    t["SWARM"]["out:all"] = LearnEntry{"El pulso del cardumen entero (la fase media), cuando hay cardumen.", "", ""};
    t["SWARM"]["out:sync"] = LearnEntry{"Cuán juntos están (0–1): el parámetro de orden de Kuramoto.", "", ""};
    t["ECLIPSE"]["speed"] = LearnEntry{"Cuántos días por segundo (sin cable en CLK).", "", ""};
    t["ECLIPSE"]["limit"] = LearnEntry{"El límite de eclipse: cuánto puede alejarse la Luna del nodo (fracción del mes dracónico; 0,051 es el de la Tierra).", "", ""};
    t["ECLIPSE"]["synodic"] = LearnEntry{"El mes de las fases (29,53 días en la Tierra): de luna nueva a luna nueva.", "", ""};
    t["ECLIPSE"]["draconic"] = LearnEntry{"El mes de los nodos (27,21 días en la Tierra): el regreso de la Luna al cruce con el plano de la Tierra.", "", ""};
    t["ECLIPSE"]["gate_len"] = LearnEntry{"La duración del gate (el eclipse total dura el doble).", "", ""};
    t["ECLIPSE"]["in:clock"] = LearnEntry{"Cada pulso es un día.", "", ""};
    t["ECLIPSE"]["in:reset"] = LearnEntry{"Vuelve al día 0.", "", ""};
    t["ECLIPSE"]["out:sun"] = LearnEntry{"Un gate en cada eclipse de Sol (luna nueva cerca del nodo).", "", ""};
    t["ECLIPSE"]["out:moon"] = LearnEntry{"Un gate en cada eclipse de Luna (luna llena cerca del nodo).", "", ""};
    t["ECLIPSE"]["out:new"] = LearnEntry{"Un pulso en cada luna nueva.", "", ""};
    t["ECLIPSE"]["out:node"] = LearnEntry{"Un pulso en cada paso de la Luna por un nodo.", "", ""};
    t["ECLIPSE"]["out:align"] = LearnEntry{"Cuán cerca del nodo está la luna nueva de esta lunación (0–1): sube al llegar la temporada de eclipses.", "", ""};
    t["ECLIPSE"]["out:phase"] = LearnEntry{"La fase de la Luna (0 = nueva, 0,5 = llena): un LFO de un mes.", "", ""};
    t["SEASON"]["day"] = LearnEntry{"La duración de un día, en segundos (5–600).", "", ""};
    t["SEASON"]["year"] = LearnEntry{"Cuántos días tiene el año (4–64).", "", ""};
    t["SEASON"]["latitude"] = LearnEntry{"La latitud del lugar: en el ecuador, 12 h de día todo el año; lejos de él, días largos en verano y cortos en invierno; por encima de 66,6°, el sol de medianoche.", "", ""};
    t["SEASON"]["hemisphere"] = LearnEntry{"El hemisferio: en el sur, las estaciones se invierten (la Navidad cae en verano).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote116() {
    LearnTable& t = learnTableEsMutable();
    t["SEASON"]["in:reset"] = LearnEntry{"Vuelve al amanecer del equinoccio de marzo.", "", ""};
    t["SEASON"]["in:speed_cv"] = LearnEntry{"CV en V/oct en la velocidad del tiempo.", "", ""};
    t["SEASON"]["out:sun"] = LearnEntry{"La altura del Sol (0 de noche, 1 en el cenit).", "", ""};
    t["SEASON"]["out:light"] = LearnEntry{"Un gate mientras es de día.", "", ""};
    t["SEASON"]["out:dawn"] = LearnEntry{"Un pulso al salir el Sol.", "", ""};
    t["SEASON"]["out:dusk"] = LearnEntry{"Un pulso al ponerse el Sol.", "", ""};
    t["SEASON"]["out:year"] = LearnEntry{"La fase del año (0 = equinoccio de marzo).", "", ""};
    t["SEASON"]["out:scale"] = LearnEntry{"El modo de la estación, en el formato del QUANTIZER (conecte a SCL): primavera lidio, verano mayor, otoño dórico, invierno eólico.", "", ""};
    t["SEASON"]["out:tempo"] = LearnEntry{"Un tempo (0–1): más rápido al mediodía del verano, más lento en la noche del invierno.", "", ""};
    t["GENDYN"]["points"] = LearnEntry{"Cuántos puntos tiene el polígono de la onda (3–16): pocos, un zumbido más claro; muchos, un sonido más granulado.", "", ""};
    t["GENDYN"]["freq"] = LearnEntry{"La altura central (20–2000 Hz).", "", ""};
    t["GENDYN"]["band"] = LearnEntry{"Cuánto puede escaparse la altura: 0, una nota afinada que respira; 1, el período vaga libre, hasta el ruido.", "", ""};
    t["GENDYN"]["amp_step"] = LearnEntry{"El paso del paseo de las amplitudes: 0, la forma quieta; alto, la onda se agita.", "", ""};
    t["GENDYN"]["dur_step"] = LearnEntry{"El paso del paseo de las duraciones entre los puntos.", "", ""};
    t["GENDYN"]["dist"] = LearnEntry{"La distribución de los pasos: 0 uniforme, 1 gaussiana, 2 Cauchy (saltos raros y grandes, la preferida de Xenakis), 3 logística.", "", ""};
    t["GENDYN"]["level"] = LearnEntry{"El nivel de salida.", "", ""};
    t["GENDYN"]["in:pitch"] = LearnEntry{"La altura en V/oct, sumada a FREQ.", "", ""};
    t["GENDYN"]["in:freeze"] = LearnEntry{"Con el gate alto, el paseo se detiene y la onda se repite: el retrato congelado de un instante.", "", ""};
    t["GENDYN"]["in:amp_cv"] = LearnEntry{"CV sumado al paso de las amplitudes.", "", ""};
    t["GENDYN"]["out:out"] = LearnEntry{"El sonido.", "", ""};
    t["RUNGLER"]["freq_a"] = LearnEntry{"La frecuencia del oscilador A (0,1–4000 Hz): es el reloj del registro.", "", ""};
    t["RUNGLER"]["freq_b"] = LearnEntry{"La frecuencia del oscilador B: su cuadrada es el bit que entra.", "", ""};
    t["RUNGLER"]["mod_a"] = LearnEntry{"Cuánto modula el rungler la frecuencia de A.", "", ""};
    t["RUNGLER"]["mod_b"] = LearnEntry{"Cuánto modula el rungler la frecuencia de B (en sentido contrario).", "", ""};
    t["RUNGLER"]["loop"] = LearnEntry{"La llave de Hordijk: al máximo, el patrón de 8 pasos se repite para siempre; en el medio, de vez en cuando entra un bit nuevo; en 0, siempre el bit de B.", "", ""};
    t["RUNGLER"]["level"] = LearnEntry{"El nivel de las salidas de audio.", "", ""};
    t["RUNGLER"]["in:pitch_a"] = LearnEntry{"V/oct en el oscilador A.", "", ""};
    t["RUNGLER"]["in:pitch_b"] = LearnEntry{"V/oct en el oscilador B.", "", ""};
    t["RUNGLER"]["in:loop_cv"] = LearnEntry{"CV sumado a LOOP.", "", ""};
    t["RUNGLER"]["out:tri_a"] = LearnEntry{"El triángulo de A (audio).", "", ""};
    t["RUNGLER"]["out:tri_b"] = LearnEntry{"El triángulo de B (audio).", "", ""};
    t["RUNGLER"]["out:pwm"] = LearnEntry{"El comparador A > B: el sonido ronco del Benjolin.", "", ""};
    t["RUNGLER"]["out:rung"] = LearnEntry{"Los 8 escalones del rungler (0–1): un secuenciador que piensa solo.", "", ""};
    t["POLY-IN"]["voices"] = LearnEntry{"Cuántas voces reciben notas, de 1 a 4. Con 1, es un teclado monofónico que roba la nota anterior.", "", ""};
    t["POLY-IN"]["mode"] = LearnEntry{"Cómo se reparten las notas: ROTA (0) pasa cada nota a la siguiente voz libre; MESMA (1) devuelve la nota repetida a la voz donde sonó; ALTURA (2) ordena las voces por altura: la voz 1 es siempre la nota más grave. Sin voz libre, la nota roba la más antigua.", "", ""};
    t["POLY-IN"]["bend"] = LearnEntry{"Alcance del pitch bend en semitonos (0–24), en todas las voces.", "", ""};
    t["POLY-IN"]["listen"] = LearnEntry{"Enciende la entrada MIDI. Empieza apagada: la aplicación solo abre el MIDI con ella encendida y alguna salida conectada. POLY-IN nunca pide el micrófono.", "", ""};
    t["POLY-IN"]["out:p1"] = LearnEntry{"Altura de la voz 1 en 1 V/oct (nota 60 = 0 V), con el bend. Conéctela al 1V/O de un OSC.", "", ""};
    t["POLY-IN"]["out:g1"] = LearnEntry{"Gate de la voz 1: abierto mientras la tecla (o el pedal) sostiene la nota; se cierra 2 ms antes de una nota nueva en la misma voz, para que la envolvente vuelva a disparar.", "", ""};
    t["POLY-IN"]["out:v1"] = LearnEntry{"Velocidad de la nota de la voz 1 (0–1).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote117() {
    LearnTable& t = learnTableEsMutable();
    t["POLY-IN"]["out:p2"] = LearnEntry{"Altura de la voz 2 en 1 V/oct (nota 60 = 0 V), con el bend. Conéctela al 1V/O de un OSC.", "", ""};
    t["POLY-IN"]["out:g2"] = LearnEntry{"Gate de la voz 2: abierto mientras la tecla (o el pedal) sostiene la nota; se cierra 2 ms antes de una nota nueva en la misma voz, para que la envolvente vuelva a disparar.", "", ""};
    t["POLY-IN"]["out:v2"] = LearnEntry{"Velocidad de la nota de la voz 2 (0–1).", "", ""};
    t["POLY-IN"]["out:p3"] = LearnEntry{"Altura de la voz 3 en 1 V/oct (nota 60 = 0 V), con el bend. Conéctela al 1V/O de un OSC.", "", ""};
    t["POLY-IN"]["out:g3"] = LearnEntry{"Gate de la voz 3: abierto mientras la tecla (o el pedal) sostiene la nota; se cierra 2 ms antes de una nota nueva en la misma voz, para que la envolvente vuelva a disparar.", "", ""};
    t["POLY-IN"]["out:v3"] = LearnEntry{"Velocidad de la nota de la voz 3 (0–1).", "", ""};
    t["POLY-IN"]["out:p4"] = LearnEntry{"Altura de la voz 4 en 1 V/oct (nota 60 = 0 V), con el bend. Conéctela al 1V/O de un OSC.", "", ""};
    t["POLY-IN"]["out:g4"] = LearnEntry{"Gate de la voz 4: abierto mientras la tecla (o el pedal) sostiene la nota; se cierra 2 ms antes de una nota nueva en la misma voz, para que la envolvente vuelva a disparar.", "", ""};
    t["POLY-IN"]["out:v4"] = LearnEntry{"Velocidad de la nota de la voz 4 (0–1).", "", ""};
    t["SUM"]["amt1"] = LearnEntry{"Cuánto de la entrada 1 entra en la suma: de −2 (invertida y doblada) a +2; 0 la deja fuera.", "", ""};
    t["SUM"]["in:in1"] = LearnEntry{"Entrada 1: cualquier señal, CV o audio.", "", ""};
    t["SUM"]["amt2"] = LearnEntry{"Cuánto de la entrada 2 entra en la suma: de −2 (invertida y doblada) a +2; 0 la deja fuera.", "", ""};
    t["SUM"]["in:in2"] = LearnEntry{"Entrada 2: cualquier señal, CV o audio.", "", ""};
    t["SUM"]["amt3"] = LearnEntry{"Cuánto de la entrada 3 entra en la suma: de −2 (invertida y doblada) a +2; 0 la deja fuera.", "", ""};
    t["SUM"]["in:in3"] = LearnEntry{"Entrada 3: cualquier señal, CV o audio.", "", ""};
    t["SUM"]["amt4"] = LearnEntry{"Cuánto de la entrada 4 entra en la suma: de −2 (invertida y doblada) a +2; 0 la deja fuera.", "", ""};
    t["SUM"]["in:in4"] = LearnEntry{"Entrada 4: cualquier señal, CV o audio.", "", ""};
    t["SUM"]["offset"] = LearnEntry{"Un valor fijo sumado al resultado (−1 a +1).", "", ""};
    t["SUM"]["soft"] = LearnEntry{"Encendido, la suma pasa por una saturación suave que nunca pasa de ±1 — para sumar audio sin saturar. Apagado, el techo es ±8.", "", ""};
    t["SUM"]["out:sum"] = LearnEntry{"La suma: cada entrada × su atenuversor, más OFFSET.", "", ""};
    t["SUM"]["out:inv"] = LearnEntry{"La suma invertida (−SUM).", "", ""};
    t["SUM"]["out:avg"] = LearnEntry{"La media de las entradas conectadas (× los atenuversores), más OFFSET.", "", ""};
    t["VCA4"]["saturation"] = LearnEntry{"SAT: la saturación del par diferencial de un OTA en la entrada de cada canal, la misma del VCA — redondea y engorda el sonido con ganancia alta. En 0, VCA4 es limpio.", "", ""};
    t["FORM"]["grammar"] = LearnEntry{"La forma de la pieza: 0 ARCO (sube al clímax y cae), 1 OLAS, 2 CRECIMIENTO (subidas seguidas), 3 CALMA (calma entre dos agitaciones), 4 KISHŌ (el giro es un corte seco).", "", ""};
    t["FORM"]["length"] = LearnEntry{"La duración aproximada de la pieza, de 1 a 20 minutos. La duración real sale del recorrido por las secciones.", "", ""};
    t["FORM"]["depth"] = LearnEntry{"El contraste en dB entre el valle y el clímax (3 a 24 dB; 11 es el valor medido en Studio). La ganancia nunca pasa de 0 dB.", "", ""};
    t["FORM"]["gesture"] = LearnEntry{"La probabilidad de los gestos: la respiración (un silencio corto justo antes del clímax) y, en KISHŌ, el subito en el giro.", "", ""};
    t["FORM"]["follow1"] = LearnEntry{"Cuánto sigue el arco la capa 1: 0 queda constante, 1 lo sigue todo. La capa 1 es la esencial (baja menos en los valles); la 4 es el adorno (baja más).", "", ""};
    t["FORM"]["in:in1"] = LearnEntry{"Capa 1: el sonido que entra y sale por O1 con la dinámica de la forma.", "", ""};
    t["FORM"]["out:out1"] = LearnEntry{"La capa 1 con el crescendo, el diminuendo, la respiración y el morendo.", "", ""};
    t["FORM"]["follow2"] = LearnEntry{"Cuánto sigue el arco la capa 2: 0 queda constante, 1 lo sigue todo. La capa 1 es la esencial (baja menos en los valles); la 4 es el adorno (baja más).", "", ""};
    t["FORM"]["in:in2"] = LearnEntry{"Capa 2: el sonido que entra y sale por O2 con la dinámica de la forma.", "", ""};
    t["FORM"]["out:out2"] = LearnEntry{"La capa 2 con el crescendo, el diminuendo, la respiración y el morendo.", "", ""};
    t["FORM"]["follow3"] = LearnEntry{"Cuánto sigue el arco la capa 3: 0 queda constante, 1 lo sigue todo. La capa 1 es la esencial (baja menos en los valles); la 4 es el adorno (baja más).", "", ""};
    t["FORM"]["in:in3"] = LearnEntry{"Capa 3: el sonido que entra y sale por O3 con la dinámica de la forma.", "", ""};
    t["FORM"]["out:out3"] = LearnEntry{"La capa 3 con el crescendo, el diminuendo, la respiración y el morendo.", "", ""};
    t["FORM"]["follow4"] = LearnEntry{"Cuánto sigue el arco la capa 4: 0 queda constante, 1 lo sigue todo. La capa 1 es la esencial (baja menos en los valles); la 4 es el adorno (baja más).", "", ""};
    t["FORM"]["in:in4"] = LearnEntry{"Capa 4: el sonido que entra y sale por O4 con la dinámica de la forma.", "", ""};
    t["FORM"]["out:out4"] = LearnEntry{"La capa 4 con el crescendo, el diminuendo, la respiración y el morendo.", "", ""};
    t["FORM"]["mode"] = LearnEntry{"De dónde viene la tensión: 0 IMPONER (el arco), 1 SEGUIR (la energía que entra por ENV), 2 CONTRAPONER (el arco invertido).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote118() {
    LearnTable& t = learnTableEsMutable();
    t["FORM"]["loop"] = LearnEntry{"Encendido, después de la coda la pieza recomienza (una pieza nueva) en 2 segundos. Apagado, termina en silencio.", "", ""};
    t["FORM"]["seed"] = LearnEntry{"La semilla del recorrido: la misma SEED da la misma forma.", "", ""};
    t["FORM"]["in:clock"] = LearnEntry{"Opcional: con un reloj, los cambios de sección caen en el pulso.", "", ""};
    t["FORM"]["in:next"] = LearnEntry{"Un pulso aquí pasa a la siguiente sección.", "", ""};
    t["FORM"]["in:reset"] = LearnEntry{"Un pulso aquí empieza la pieza de nuevo.", "", ""};
    t["FORM"]["in:env"] = LearnEntry{"La energía a seguir en el modo SEGUIR (0–1), por ejemplo desde LISTEN o el ENV de DYNAMICS.", "", ""};
    t["FORM"]["out:mix"] = LearnEntry{"Las cuatro capas sumadas.", "", ""};
    t["FORM"]["out:tension"] = LearnEntry{"La tensión de la forma, 0–1: conéctela a un cutoff, un FILL o al TENS de TEMPO para que todo siga la forma.", "", ""};
    t["FORM"]["out:section"] = LearnEntry{"Un pulso en cada cambio de sección.", "", ""};
    t["FORM"]["out:role"] = LearnEntry{"El papel de la sección en escalones: introducción 0, subida ¼, clímax ½, caída ¾, coda 1.", "", ""};
    t["FORM"]["out:climax"] = LearnEntry{"Un pulso al llegar al clímax.", "", ""};
    t["FORM"]["out:breath"] = LearnEntry{"Alto durante la respiración antes del clímax.", "", ""};
    t["FORM"]["out:end"] = LearnEntry{"Alto cuando termina la coda — conéctelo al CODA de TEMPO para el ritardando final.", "", ""};
    t["TEMPO"]["accel"] = LearnEntry{"Cuánto acelera el tempo con la tensión (0 a 30 %): el accelerando hacia el clímax.", "", ""};
    t["TEMPO"]["final"] = LearnEntry{"El tempo de llegada del ritardando final, como fracción del tempo (0,6 = 60 %).", "", ""};
    t["TEMPO"]["shape"] = LearnEntry{"La curva del ritardando (el modelo del corredor que se detiene): 1 desacelera por igual, 4 sostiene y frena al final.", "", ""};
    t["TEMPO"]["ritard"] = LearnEntry{"Cuánto dura el ritardando final, en segundos.", "", ""};
    t["TEMPO"]["phrase"] = LearnEntry{"El tamaño de la frase en tiempos: el arco y el rubato se cierran en cada frase.", "", ""};
    t["TEMPO"]["arch_depth"] = LearnEntry{"El arco de frase: más rápido en el medio, más lento en los extremos (Todd); la frase dura lo mismo.", "", ""};
    t["TEMPO"]["rubato"] = LearnEntry{"El rubato: el tiempo prestado se devuelve dentro de la frase (solo en el modo ELÁSTICO).", "", ""};
    t["TEMPO"]["spring"] = LearnEntry{"El resorte que une los cambios de tempo: bajo es perezoso, alto sigue rápido. Nunca hay escalón.", "", ""};
    t["TEMPO"]["fermata_len"] = LearnEntry{"Cuántos tiempos la fermata sostiene el reloj.", "", ""};
    t["TEMPO"]["mode"] = LearnEntry{"0 ESTRICTO (solo la forma y el ritardando), 1 ARCO (más el arco de frase), 2 ELÁSTICO (más el rubato).", "", ""};
    t["TEMPO"]["seed"] = LearnEntry{"La semilla de los saltos de tempo y de las fases del rubato.", "", ""};
    t["TEMPO"]["in:tension"] = LearnEntry{"La tensión (0–1), por ejemplo el TENS de FORM: acelera hacia el clímax.", "", ""};
    t["TEMPO"]["in:section"] = LearnEntry{"Un pulso de cambio de sección (el SECT de FORM): el tempo salta un poco y espera.", "", ""};
    t["TEMPO"]["in:coda"] = LearnEntry{"Gate de la coda (el END de FORM): empieza el ritardando final.", "", ""};
    t["TEMPO"]["in:fermata"] = LearnEntry{"Un pulso aquí hace una fermata: el reloj se sostiene y vuelve.", "", ""};
    t["TEMPO"]["in:clock"] = LearnEntry{"El reloj que cuenta los tiempos de la frase (por ejemplo el CLK de CLOCK).", "", ""};
    t["TEMPO"]["out:rate"] = LearnEntry{"El tempo como razón en voltios por octava: conéctelo al RATE de CLOCK (0 V = el tempo del control, 1 V = el doble).", "", ""};
    t["TEMPO"]["out:arch"] = LearnEntry{"El arco de frase (0–1), para que la dinámica siga al tempo — conéctelo a un VCA o al ENV de FORM.", "", ""};
    t["TEMPO"]["out:beat"] = LearnEntry{"El pulso ya con el tempo deformado, para módulos que no pasan por el CLOCK.", "", ""};
    t["TEMPO"]["out:end"] = LearnEntry{"Alto cuando llega el ritardando final.", "", ""};
    t["VOLTA"]["rate"] = LearnEntry{"La velocidad del reloj interno (sin CLK).", "", ""};
    t["VOLTA"]["length"] = LearnEntry{"Cuántos pasos tiene el bucle (2 a 16).", "", ""};
    t["VOLTA"]["mutate"] = LearnEntry{"Cuántos pasos cambian a su valor alternativo, siempre en el mismo orden. Volver el control devuelve el bucle exacto.", "", ""};
    t["VOLTA"]["erode"] = LearnEntry{"Cuántos pasos callan (el pulso desaparece, la CV se sostiene), también en orden fijo.", "", ""};
    t["VOLTA"]["protect"] = LearnEntry{"La memoria: los pasos protegidos no cambian ni callan.", "", ""};
    t["VOLTA"]["range"] = LearnEntry{"La amplitud de la CV.", "", ""};
    t["VOLTA"]["steps"] = LearnEntry{"En cuántos escalones se cuantiza la CV (1 = continua).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote119() {
    LearnTable& t = learnTableEsMutable();
    t["VOLTA"]["offset"] = LearnEntry{"Un desplazamiento sumado a la CV.", "", ""};
    t["VOLTA"]["seed"] = LearnEntry{"La semilla del bucle base y del orden de las transformaciones.", "", ""};
    t["VOLTA"]["in:clock"] = LearnEntry{"Reloj externo: cada pulso avanza un paso.", "", ""};
    t["VOLTA"]["in:reset"] = LearnEntry{"Vuelve al primer paso.", "", ""};
    t["VOLTA"]["in:new"] = LearnEntry{"Un pulso aquí cambia el bucle base por uno nuevo — la única forma de que la base cambie.", "", ""};
    t["VOLTA"]["in:mut_cv"] = LearnEntry{"CV sumada a MUT.", "", ""};
    t["VOLTA"]["in:ero_cv"] = LearnEntry{"CV sumada a ERODE.", "", ""};
    t["VOLTA"]["out:cv"] = LearnEntry{"El valor del paso, como en TURING.", "", ""};
    t["VOLTA"]["out:cv2"] = LearnEntry{"El paso mezclado con los dos siguientes.", "", ""};
    t["VOLTA"]["out:pulse"] = LearnEntry{"Un gate en los pasos altos que no fueron callados.", "", ""};
    t["VOLTA"]["out:pos"] = LearnEntry{"La posición en el bucle (0–1).", "", ""};
    t["CLOCK"]["in:rate"] = LearnEntry{"RATE: el tempo multiplicado — 1 V duplica, −1 V divide por la mitad, 0 V es el del control. Conecte aquí el RATE de TEMPO.", "", ""};
    t["QUANTIZER"]["scale_b"] = LearnEntry{"La escala B, hacia donde camina la escala A (SCALE) cuando MRPH sube.", "", ""};
    t["QUANTIZER"]["morph"] = LearnEntry{"La máquina de escalas: los grados de A se deslizan hasta los de B, pasando por alturas entre las dos; los grados solo de B entran desde el medio. 0 = A, 1 = B.", "", ""};
    t["QUANTIZER"]["in:morph_cv"] = LearnEntry{"CV sumada a MRPH (0–1).", "", ""};
    t["MAGNET"]["temp"] = LearnEntry{"La temperatura (0,1–6): baja, los imanes se alinean en dominios grandes; alta, gana el ruido; cerca de 2,27 (la crítica), dominios de todos los tamaños — el borde del caos.", "", ""};
    t["MAGNET"]["coupling"] = LearnEntry{"El acoplamiento: positivo, cada imán quiere imitar a sus vecinos (ferromagneto); negativo, oponerse (un tablero de ajedrez).", "", ""};
    t["MAGNET"]["field"] = LearnEntry{"Un imán externo que empuja toda la rejilla hacia arriba o hacia abajo.", "", ""};
    t["MAGNET"]["sweep"] = LearnEntry{"Cuántos intentos de voltear un imán por pulso (fracción de la rejilla).", "", ""};
    t["MAGNET"]["rate"] = LearnEntry{"El reloj interno (sin cable en CLK).", "", ""};
    t["MAGNET"]["gate_len"] = LearnEntry{"La duración del gate, en fracción del pulso.", "", ""};
    t["MAGNET"]["in:clock"] = LearnEntry{"Cada pulso: la rejilla se agita y la cabeza avanza una casilla.", "", ""};
    t["MAGNET"]["in:quench"] = LearnEntry{"Calienta todo de una vez: la rejilla se vuelve ruido y se reorganiza.", "", ""};
    t["MAGNET"]["in:temp_cv"] = LearnEntry{"CV en la temperatura.", "", ""};
    t["MAGNET"]["in:field_cv"] = LearnEntry{"CV en el campo externo.", "", ""};
    t["MAGNET"]["out:gate"] = LearnEntry{"Gate cuando el imán bajo la cabeza apunta hacia arriba.", "", ""};
    t["MAGNET"]["out:mag"] = LearnEntry{"La magnetización (−1..1): hacia dónde apunta toda la rejilla.", "", ""};
    t["MAGNET"]["out:energy"] = LearnEntry{"La energía por imán (0 = mínima … 1 = máxima).", "", ""};
    t["MAGNET"]["out:flips"] = LearnEntry{"Cuánto de la rejilla volteó en este pulso (0–1).", "", ""};
    t["ORBIT"]["planets"] = LearnEntry{"Cuántos planetas (2 o 3).", "", ""};
    t["ORBIT"]["ratio"] = LearnEntry{"La separación entre órbitas: por la 3.ª ley de Kepler, la órbita RATIO veces mayor tarda RATIO^1,5 veces más.", "", ""};
    t["ORBIT"]["ecc"] = LearnEntry{"El achatamiento de las elipses (0 = círculos). Con ECC, la órbita se encoge y el período baja (Kepler).", "", ""};
    t["ORBIT"]["mass"] = LearnEntry{"Cuánto se atraen los planetas entre sí: alto, las órbitas se deshacen en caos.", "", ""};
    t["ORBIT"]["speed"] = LearnEntry{"La velocidad del cielo (SPEED 1: el planeta 1 da una vuelta en ~2 s en órbita circular).", "", ""};
    t["ORBIT"]["light"] = LearnEntry{"El tiempo-luz: la conjunción llega retrasada por la distancia entre los planetas (0 = en el acto; 1 = hasta ~1 s).", "", ""};
    t["ORBIT"]["in:nudge"] = LearnEntry{"Un empujón al planeta 1: la órbita cambia de forma.", "", ""};
    t["ORBIT"]["in:speed_cv"] = LearnEntry{"CV en la velocidad (+1 = el doble).", "", ""};
    t["ORBIT"]["out:x1"] = LearnEntry{"La posición X del planeta 1 (−1..1).", "", ""};
    t["ORBIT"]["out:y1"] = LearnEntry{"La posición Y del planeta 1.", "", ""};
    t["ORBIT"]["out:x2"] = LearnEntry{"La posición X del planeta 2.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote120() {
    LearnTable& t = learnTableEsMutable();
    t["ORBIT"]["out:y2"] = LearnEntry{"La posición Y del planeta 2.", "", ""};
    t["ORBIT"]["out:dist"] = LearnEntry{"La distancia entre los planetas 1 y 2 (0–1).", "", ""};
    t["ORBIT"]["out:conj"] = LearnEntry{"Un pulso en la conjunción: los planetas 1 y 2 alineados con el sol (con el tiempo-luz).", "", ""};
    t["ORBIT"]["out:peri"] = LearnEntry{"Un pulso cuando el planeta 1 pasa por el punto más cercano al sol.", "", ""};
    t["KEY"]["memory"] = LearnEntry{"Cuánto tiempo recuerda KEY (2–60 s): corto sigue las modulaciones rápido; largo se mantiene firme en la tonalidad.", "", ""};
    t["KEY"]["stability"] = LearnEntry{"Durante cuántas notas seguidas una tonalidad nueva debe ganar para valer (1–16): evita titubear entre tonalidades vecinas.", "", ""};
    t["KEY"]["in:pitch"] = LearnEntry{"La línea de quien toca, en 1 V/oct (solo cuenta la clase de altura). SIGNAL-IN → SCOPE.PIT sirve.", "", ""};
    t["KEY"]["in:gate"] = LearnEntry{"Cada gate aquí es una nota (SCOPE.ONS sirve). Sin cable, se cuenta una nota cuando cambia la clase de altura.", "", ""};
    t["KEY"]["in:reset"] = LearnEntry{"Olvida lo que oyó y vuelve a no tener tonalidad.", "", ""};
    t["KEY"]["out:root"] = LearnEntry{"La tónica, en el formato del QUANTIZER: conéctela a ROOT. Es también la tónica en 1 V/oct.", "", ""};
    t["KEY"]["out:scale"] = LearnEntry{"Mayor o menor, en el formato del QUANTIZER: conecte a SCL (Mayor o menor natural).", "", ""};
    t["KEY"]["out:certainty"] = LearnEntry{"Cuán clara es la tonalidad (0–1): el margen sobre la segunda más probable. La ambigüedad real (relativas, cromatismo) da certeza baja.", "", ""};
    t["KEY"]["out:changed"] = LearnEntry{"Un pulso cuando cambia la tonalidad.", "", ""};
    t["BOUNCE"]["balls"] = LearnEntry{"Cuántas pelotas rebotan (1–3), cada una soltada desde su altura.", "", ""};
    t["BOUNCE"]["gravity"] = LearnEntry{"La gravedad, en alturas por s² (1–40): más gravedad, rebotes más rápidos. 9,8 → la primera caída dura ~0,45 s.", "", ""};
    t["BOUNCE"]["elastic"] = LearnEntry{"Cuánto devuelve la pelota en cada rebote (0,3–0,95). Cada intervalo se encoge por este factor: el accelerando natural de la pelota.", "", ""};
    t["BOUNCE"]["spread"] = LearnEntry{"Cuánto se separan las alturas de lanzamiento: 0 = todas juntas; 1 = muy distintas (las pelotas no rebotan juntas).", "", ""};
    t["BOUNCE"]["wind"] = LearnEntry{"Desvío Rasgo: en cada rebote, la restitución varía por un azar sembrado — el ritmo nunca es el de la física ideal.", "", ""};
    t["BOUNCE"]["auto"] = LearnEntry{"Encendido: cuando las pelotas se detienen, se lanzan de nuevo — BOUNCE toca solo para siempre.", "", ""};
    t["BOUNCE"]["in:drop"] = LearnEntry{"Vuelve a lanzar las pelotas al instante.", "", ""};
    t["BOUNCE"]["in:grav_cv"] = LearnEntry{"CV en la gravedad: cada +0,5 duplica la gravedad.", "", ""};
    t["BOUNCE"]["out:gate"] = LearnEntry{"Un pulso en cada rebote de cualquier pelota.", "", ""};
    t["BOUNCE"]["out:accent"] = LearnEntry{"La fuerza del último rebote (0–1), mantenida hasta el siguiente: el acento que cae con la pelota.", "", ""};
    t["BOUNCE"]["out:h1"] = LearnEntry{"La altura de la pelota 1 (0–1), como CV continua.", "", ""};
    t["BOUNCE"]["out:h2"] = LearnEntry{"La altura de la pelota 2 (0–1).", "", ""};
    t["BOUNCE"]["out:h3"] = LearnEntry{"La altura de la pelota 3 (0–1).", "", ""};
    t["SPRING"]["decay"] = LearnEntry{"Cuánto sostiene el muelle (realimentación del lazo): más alto, cola más larga.", "", ""};
    t["SPRING"]["tension"] = LearnEntry{"La tensión del muelle: el intervalo entre repeticiones, de 25 a 75 ms, y el color — corto y claro o largo y oscuro.", "", ""};
    t["SPRING"]["damp"] = LearnEntry{"El tono: un pasa-bajos en el lazo, de 6 kHz (brillante) a ~1,2 kHz (oscuro).", "", ""};
    t["SPRING"]["drip"] = LearnEntry{"Cuánto «boing»: la dispersión de los pasa-todo — los graves llegan después de los agudos, el chirp típico del muelle.", "", ""};
    t["SPRING"]["mix"] = LearnEntry{"Seco (0) ↔ húmedo (1) en la salida OUT.", "", ""};
    t["SPRING"]["in:in"] = LearnEntry{"El sonido a reverberar (mono o estéreo, sumado en los muelles).", "", ""};
    t["SPRING"]["in:kick"] = LearnEntry{"Desvío Rasgo: cada disparo sacude el tanque — un estallido de ruido entra directo en los muelles, el «crash» de patear el amplificador.", "", ""};
    t["SPRING"]["in:tension_cv"] = LearnEntry{"CV en la tensión (±0,5 por voltio): el muelle se desafina y gime, sin clic.", "", ""};
    t["SPRING"]["out:out"] = LearnEntry{"La mezcla seco/húmedo (MIX). En estéreo, un muelle por canal.", "", ""};
    t["SPRING"]["out:wet"] = LearnEntry{"Sólo el muelle, sin la señal seca.", "", ""};
    t["SHAPE"]["ring"] = LearnEntry{"Mezcla IN con IN×MOD (ring-mod de cuatro cuadrantes).", "", ""};
    t["SHAPE"]["fold"] = LearnEntry{"Cantidad de doblez — un waveshaper que refleja la señal en vez de cortarla (un wavefolder).", "", ""};
    t["SHAPE"]["symmetry"] = LearnEntry{"Desplaza el centro del doblez — suma armónicos pares (\"buzz\") en vez de sólo impares.", "", ""};
    t["SHAPE"]["wrap"] = LearnEntry{"Mezcla el doblez triangular (refleja) con wrap-around seco (corta y reentra por el otro lado).", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote121() {
    LearnTable& t = learnTableEsMutable();
    t["SHAPE"]["sat"] = LearnEntry{"Saturación (tanh) después del doblez.", "", ""};
    t["SHAPE"]["level"] = LearnEntry{"Ganancia de salida (un VCA incorporado).", "", ""};
    t["SHAPE"]["drift"] = LearnEntry{"Paseo lento y correlacionado en la cantidad de doblez.", "", ""};
    t["SHAPE"]["in:in"] = LearnEntry{"Entrada de audio a moldear.", "", ""};
    t["SHAPE"]["in:mod"] = LearnEntry{"Señal para el ring-mod (multiplicada por IN, mezclada vía RING).", "", ""};
    t["SHAPE"]["in:fold_mod"] = LearnEntry{"CV que se suma a FOLD.", "", ""};
    t["SHAPE"]["out:out"] = LearnEntry{"Audio procesado por la cadena ring→fold→wrap→sat→level.", "", ""};
    t["SHIFTER"]["shift"] = LearnEntry{"Mueve el espectro ENTERO tantos HERCIOS (−2000..2000, +CV en SFT: 1 unidad = 1000 Hz). 0 = paso directo. Como el desplazamiento es en Hz y no en razón, los parciales dejan de ser armónicos → metálico, campanil.", "Desplazador de frecuencia (SSB — banda lateral única): distinto del ring-mod del SHAPE, que da las DOS bandas (suma y diferencia) simétricas. Aquí `up` = espectro + shift, `down` = espectro − shift, cada uno en su salida.", "Un Δf pequeño (5–20 Hz) = un 'phaser' que nunca cierra (las dos copias baten despacio). Un Δf grande = fragor inarmónico."};
    t["SHIFTER"]["feedback"] = LearnEntry{"Parte de la salida `up` vuelve a la entrada y se desplaza otra vez en cada vuelta (el lazo dura ~5 ms): alarga la cola, y con un SHIFT grande el rastro de cada ataque sube. Un `feedback` negativo tira de `down`. Un `tanh` en el lazo — nunca explota.", "", "SHIFT ~100 Hz + FEEDBACK ~0,9 = cada ataque deja un rastro que sube."};
    t["SHIFTER"]["tone"] = LearnEntry{"Inclina el mojado (1 polo): <0 apaga el agudo de la señal desplazada, >0 lo realza. 0 = neutro.", "", ""};
    t["SHIFTER"]["drift"] = LearnEntry{"Bamboleo lento y SEMBRADO en el Δf (±drift·50 %) — el desplazamiento 'respira', nunca fijo. Determinista. 0 = estático.", "", ""};
    t["SHIFTER"]["mix"] = LearnEntry{"Seco (IN) ↔ desplazado, en las DOS salidas. 0 = bypass.", "", ""};
    t["SHIFTER"]["in:in"] = LearnEntry{"El sonido a desplazar — una voz, un acorde, un pad.", "", ""};
    t["SHIFTER"]["in:shift_mod"] = LearnEntry{"CV sumada a SHIFT, en Hz (1 unidad = 1000 Hz). Un LFO → un vibrato de espectro.", "", ""};
    t["SHIFTER"]["out:up"] = LearnEntry{"Espectro + SHIFT (la banda lateral superior).", "", ""};
    t["SHIFTER"]["out:down"] = LearnEntry{"Espectro − SHIFT (la banda inferior). Cablee las dos a destinos distintos — la relación entre ellas es el proceso.", "", ""};
    t["CRUSH"]["rate"] = LearnEntry{"Tasa del sample-and-hold interno (100 Hz–24 kHz, +CV). Baja = escalera gruesa + aliasing fuerte (la 'voz de robot' de 8 bits) — NO hay filtro antialias, el aliasing ES el sonido.", "", "LFO → RATE barre la tasa: el 'traga-cinta al revés'."};
    t["CRUSH"]["bits"] = LearnEntry{"Cuantiza la amplitud a 2^bits niveles (round(x·L)/L). bits=1 ≈ onda cuadrada; bits=16 ≈ transparente.", "", "ENVELOPE → BITS: la resolución cae en la cola de la nota."};
    t["CRUSH"]["drive"] = LearnEntry{"Ganancia ANTES de la cuantización — empuja la señal al desbordamiento (ver WRAP).", "", ""};
    t["CRUSH"]["wrap"] = LearnEntry{"Cómo se comporta la señal que pasa de ±1: 0 RECORTA (limita), 1 ENVUELVE (mod(x+1,2)−1 — el desbordamiento de entero, diente de sierra brutal), entre los dos una mezcla.", "Con DRIVE alto + WRAP=1 la señal se envuelve varias veces → armónicos hasta Nyquist, aliasa (aceptado — es el efecto).", ""};
    t["CRUSH"]["glitch"] = LearnEntry{"Probabilidad, por muestra de retención, de un FALLO: muestra atascada (se queda en el valor anterior), dropout (silencio) o pico (el anterior amplificado). Simula una conexión digital mala / un CD rayado.", "Sembrado (xorshift) — el mismo patch suena igual dos veces. Daño REPRODUCIBLE, al contrario de un bug.", ""};
    t["CRUSH"]["jitter"] = LearnEntry{"Inestabilidad de la tasa del S&H — el reloj tiembla → inestabilidad de afinación (el 'wow' digital). Sembrado.", "", ""};
    t["CRUSH"]["tone"] = LearnEntry{"Un filtro de 1 polo en la salida (el filtro de reconstrucción, o su falta): <0 paso bajo (dócil), >0 paso alto (sólo la basura aguda), 0 neutro.", "", ""};
    t["CRUSH"]["mix"] = LearnEntry{"Seco ↔ destruido. 0 = paso directo (bypass exacto).", "", ""};
    t["CRUSH"]["in:in"] = LearnEntry{"Audio a destruir. Desconectada + MIX>0 → el S&H muestrea su propio ruido blanco → una fuente de ruido lo-fi/glitch.", "", ""};
    t["CRUSH"]["in:rate_mod"] = LearnEntry{"CV sumada a RATE.", "", ""};
    t["CRUSH"]["in:mix_mod"] = LearnEntry{"CV sumada a MIX (el daño entra por dosis, vía un ENVELOPE).", "", ""};
    t["CRUSH"]["out:out"] = LearnEntry{"La señal destruida, mezclada con el seco por MIX. Clamp de seguridad a ±4.", "", ""};
    t["PARAMETRIC"]["type1"] = LearnEntry{"Tipo de la etapa 1: apagado / corte grave / estante grave / realce (peak) / estante agudo / corte agudo.", "", ""};
    t["PARAMETRIC"]["freq1"] = LearnEntry{"Frecuencia central de la etapa 1.", "", ""};
    t["PARAMETRIC"]["gain1"] = LearnEntry{"Ganancia de la etapa 1 — sólo afecta a estantes y realce, los cortes no tienen ganancia.", "", ""};
    t["PARAMETRIC"]["q1"] = LearnEntry{"Q de la etapa 1 — controla la anchura en el realce, reinterpretado como \"slope S\" en los estantes (fórmula RBJ).", "", ""};
    t["PARAMETRIC"]["slope1"] = LearnEntry{"Inclinación del corte de la etapa 1: 12/24/48 dB/octava (1/2/4 biquads en cascada; sólo afecta a los tipos de corte).", "", ""};
    t["PARAMETRIC"]["type2"] = LearnEntry{"Tipo de la etapa 2 (las mismas opciones de TYPE1).", "", ""};
    t["PARAMETRIC"]["freq2"] = LearnEntry{"Frecuencia central de la etapa 2.", "", ""};
    t["PARAMETRIC"]["gain2"] = LearnEntry{"Ganancia de la etapa 2.", "", ""};
    t["PARAMETRIC"]["q2"] = LearnEntry{"Q de la etapa 2.", "", ""};
    t["PARAMETRIC"]["slope2"] = LearnEntry{"Inclinación del corte de la etapa 2.", "", ""};
    t["PARAMETRIC"]["type3"] = LearnEntry{"Tipo de la etapa 3.", "", ""};
    t["PARAMETRIC"]["freq3"] = LearnEntry{"Frecuencia central de la etapa 3.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote122() {
    LearnTable& t = learnTableEsMutable();
    t["PARAMETRIC"]["gain3"] = LearnEntry{"Ganancia de la etapa 3.", "", ""};
    t["PARAMETRIC"]["q3"] = LearnEntry{"Q de la etapa 3.", "", ""};
    t["PARAMETRIC"]["slope3"] = LearnEntry{"Inclinación del corte de la etapa 3.", "", ""};
    t["PARAMETRIC"]["type4"] = LearnEntry{"Tipo de la etapa 4.", "", ""};
    t["PARAMETRIC"]["freq4"] = LearnEntry{"Frecuencia central de la etapa 4.", "", ""};
    t["PARAMETRIC"]["gain4"] = LearnEntry{"Ganancia de la etapa 4.", "", ""};
    t["PARAMETRIC"]["q4"] = LearnEntry{"Q de la etapa 4.", "", ""};
    t["PARAMETRIC"]["slope4"] = LearnEntry{"Inclinación del corte de la etapa 4.", "", ""};
    t["PARAMETRIC"]["output"] = LearnEntry{"Ganancia de salida, después de las 4 etapas.", "", ""};
    t["PARAMETRIC"]["drive"] = LearnEntry{"Satura suavemente la salida, antes del soft-clip de seguridad.", "", ""};
    t["PARAMETRIC"]["mix"] = LearnEntry{"Seco ↔ procesado.", "", ""};
    t["PARAMETRIC"]["in:in"] = LearnEntry{"Entrada de audio.", "", ""};
    t["PARAMETRIC"]["in:sweep"] = LearnEntry{"CV 1 V/oct que desplaza las 4 etapas JUNTAS, como grupo.", "La relación entre las bandas como proceso (no una etapa aislada) — module SWEEP con un LFO lento y el EQ entero \"barre\" el espectro manteniendo su forma.", ""};
    t["PARAMETRIC"]["in:amount"] = LearnEntry{"CV que escala las 4 ganancias a la vez.", "", ""};
    t["PARAMETRIC"]["out:out"] = LearnEntry{"Salida de las 4 etapas en serie, con DRIVE/MIX/OUTPUT aplicados.", "", ""};
    t["GLIDE"]["time"] = LearnEntry{"Tiempo del deslizamiento en la SUBIDA — para un cambio de 1,0 (una octava). 0 = salto seco.", "Es la base; la bajada sale de aquí multiplicada por FALL.", ""};
    t["GLIDE"]["fall"] = LearnEntry{"Asimetría: tiempo de bajada = TIME·6^FALL. −1 = bajada 6× más rápida que la subida; +1 = 6× más lenta; 0 = simétrico.", "", ""};
    t["GLIDE"]["curve"] = LearnEntry{"Forma del deslizamiento: 0 = lineal (velocidad constante, llega en el tiempo exacto — MS-20/Minimoog); 1 = exponencial (RC, arrastra en la llegada).", "La misma inclinación al principio; la exponencial desacelera y sólo roza el objetivo después de ~3 TIME.", ""};
    t["GLIDE"]["mode"] = LearnEntry{"0 = siempre desliza (portamento clásico); 1 = sólo mientras SLIDE está alto (el slide del TB-303, cada paso decide); 2 = legato (desliza sólo si GATE sigue alto en el cambio; un gate nuevo salta).", "", ""};
    t["GLIDE"]["in:pitch"] = LearnEntry{"CV de nota a conducir (1 V/oct o cualquiera). Sin cable, la salida se congela en el último valor.", "", ""};
    t["GLIDE"]["in:slide"] = LearnEntry{"Gate que habilita el deslizamiento en MODE 1 — tráigalo de una línea de TRIGSEQ/TURING para un slide generativo.", "", ""};
    t["GLIDE"]["in:gate"] = LearnEntry{"Gate de la nota, para el MODE 2 (legato): un flanco de subida = ataque destacado (salta); sostenido = desliza.", "", ""};
    t["GLIDE"]["out:out"] = LearnEntry{"La CV de nota, ahora conducida.", "", ""};
    t["GLIDE"]["out:moving"] = LearnEntry{"Alto mientras está deslizando.", "", ""};
    t["GLIDE"]["out:done"] = LearnEntry{"Un pulso de ~2 ms al llegar al objetivo — para que un acento, un ratchet o un cambio de timbre reaccione a \"llegó\".", "", ""};
    t["CONTROL"]["scale1"] = LearnEntry{"Atenuversor del canal 1 — ganancia de −2 a 2 (negativo invierte).", "", ""};
    t["CONTROL"]["offset1"] = LearnEntry{"Constante sumada después de SCALE — con SCALE=0 se vuelve una fuente de tensión manual.", "", ""};
    t["CONTROL"]["rectify1"] = LearnEntry{"Rectificación continua: 0 pasa, 0,5 media onda (= max(x,0) exacto), 1 onda completa.", "", ""};
    t["CONTROL"]["slew1"] = LearnEntry{"Tiempo de deslizamiento del canal 1 (0-2 s).", "", ""};
    t["CONTROL"]["curve1"] = LearnEntry{"Forma del deslizamiento: 0 lineal (inclinación constante — portamento), 1 exponencial (RC — un seguidor de envolvente).", "RECT + SLEW = el seguidor de envolvente clásico (rectificar, luego paso bajo).", ""};
    t["CONTROL"]["scale2"] = LearnEntry{"Atenuversor del canal 2.", "", ""};
    t["CONTROL"]["offset2"] = LearnEntry{"Igual que OFFSET1, canal 2.", "", ""};
    t["CONTROL"]["rectify2"] = LearnEntry{"Igual que RECT1, canal 2.", "", ""};
    t["CONTROL"]["slew2"] = LearnEntry{"Tiempo de deslizamiento del canal 2.", "", ""};
    t["CONTROL"]["curve2"] = LearnEntry{"Igual que CRV1, canal 2.", "", ""};
    t["CONTROL"]["drift"] = LearnEntry{"Paseo lento opt-in en los dos offsets — \"humaniza\" una tensión quieta.", "", ""};
    t["CONTROL"]["sum_mode"] = LearnEntry{"SUM = la suma (con techo) o el promedio de los dos canales.", "", ""};
    t["CONTROL"]["in:in1"] = LearnEntry{"Entrada del canal 1.", "", ""};
    t["CONTROL"]["in:in2"] = LearnEntry{"Entrada del canal 2.", "", ""};
    t["CONTROL"]["out:out1"] = LearnEntry{"Salida procesada del canal 1.", "", ""};
}

// // ---- familia TRANSFORM (193 verbetes) ----, Es
inline void lote123() {
    LearnTable& t = learnTableEsMutable();
    t["CONTROL"]["out:out2"] = LearnEntry{"Salida procesada del canal 2.", "", ""};
    t["CONTROL"]["out:sum"] = LearnEntry{"out1+out2, suma o promedio según SUM.", "", ""};
}

inline void registrarLotesTraduzidos() {
    lote001();
    lote002();
    lote003();
    lote004();
    lote005();
    lote006();
    lote007();
    lote008();
    lote009();
    lote010();
    lote011();
    lote012();
    lote013();
    lote014();
    lote015();
    lote016();
    lote017();
    lote018();
    lote019();
    lote020();
    lote021();
    lote022();
    lote023();
    lote024();
    lote025();
    lote026();
    lote027();
    lote028();
    lote029();
    lote030();
    lote031();
    lote032();
    lote033();
    lote034();
    lote035();
    lote036();
    lote037();
    lote038();
    lote039();
    lote040();
    lote041();
    lote042();
    lote043();
    lote044();
    lote045();
    lote046();
    lote047();
    lote048();
    lote049();
    lote050();
    lote051();
    lote052();
    lote053();
    lote054();
    lote055();
    lote056();
    lote057();
    lote058();
    lote059();
    lote060();
    lote061();
    lote062();
    lote063();
    lote064();
    lote065();
    lote066();
    lote067();
    lote068();
    lote069();
    lote070();
    lote071();
    lote072();
    lote073();
    lote074();
    lote075();
    lote076();
    lote077();
    lote078();
    lote079();
    lote080();
    lote081();
    lote082();
    lote083();
    lote084();
    lote085();
    lote086();
    lote087();
    lote088();
    lote089();
    lote090();
    lote091();
    lote092();
    lote093();
    lote094();
    lote095();
    lote096();
    lote097();
    lote098();
    lote099();
    lote100();
    lote101();
    lote102();
    lote103();
    lote104();
    lote105();
    lote106();
    lote107();
    lote108();
    lote109();
    lote110();
    lote111();
    lote112();
    lote113();
    lote114();
    lote115();
    lote116();
    lote117();
    lote118();
    lote119();
    lote120();
    lote121();
    lote122();
    lote123();
}

}  // namespace rasgo::panel::detail
