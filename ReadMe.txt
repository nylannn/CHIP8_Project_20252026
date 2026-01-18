/*******************************************************************************
CHIP8_Project_20252026 - ÉMULATEUR CHIP8
/******************************************************************************/

AUTEURS : Leo NOUHOUANG
DATE    : 18/01/2026
VERSION : 1.0

/*******************************************************************************
1. ÉTAT DU PROJET
*******************************************************************************/

1.1. ROMs de test validées
----------------------
V 1-chip8-logo.ch8    : Logo CHIP-8 affiché correctement
V 2-ibm-logo.ch8      : Logo IBM affiché correctement
V 3-corax+.ch8        : Tests Corax+ réussis
V 4-flags.ch8         : Tests des flags (VF) réussis
VX 5-quirks.ch8        : Tests des quirks comportementaux partiellement réussis
VX 6-keypad.ch8        : Test du clavier partiellement réussi
V 7-beep.ch8          : Test du son (beep) réussi
X 8-scrolling.ch8     : NON VALIDÉ (nécessite extension SUPER-CHIP non implémentée)

Jeux testés :
V Tetris              : Fonctionnel
V Pong                : Fonctionnel
V Space Invaders      : Fonctionnel

1.2. Fonctionnalités bonus
----------------------
V Fermeture propre de la fenêtre (clic sur la croix)
V Menu de sélection de ROM interactif au démarrage
V Architecture modulaire avec emulator.c/emulator.h
V Documentation complète
X Réimplémentation de libprovided : NON (utilisation de la bibliothèque fournie)

/*******************************************************************************
2. ARCHITECTURE DU PROJET
*******************************************************************************/

2.1. Structure du code
----------------------
Le projet est organisé en modules indépendants et réutilisables :

src/
|--- main.c           : Point d'entrée, menu de sélection de ROM
|--- emulator.c       : Orchestration des composants (init, execution, destruction)
|--- cpu.c            : Implémentation du processeur CHIP8 (35 instructions opcode)
|--- ram.c            : Gestion de la mémoire

include/
|--- emulator.h       : Interface de l'émulateur
|--- cpu.h            : Structure CPU et déclarations
|--- ram.h            : Structure RAM et déclarations

libprovided_2025/include/
|--- display/display.h  : Affichage fourni
|--- keyboard/keyboard.h: Clavier fourni
|--- speaker/speaker.h  : Son fourni
|--- misc/error.h       : Gestion des erreurs
|--- misc/debug.h       : Utilitaires de débogage

2.2. Structures principales implémentées
----------------------
struct Emulator : Regroupe tous les composants (RAM, CPU, Display, Keyboard, Speaker)
struct Cpu      : Processeur (16 registres Vx, I, PC, SP, stack, timers DT/ST)
struct Ram      : Mémoire vive (4096 octets)

/*******************************************************************************
3. QUALITÉ DU CODE
*******************************************************************************/

3.1. Gestion des erreurs
----------------------
- Vérification systématique des pointeurs NULL (errcode = BADARG)
- Gestion des codes d'erreur via la variable globale 'errcode' (error.h)
- Vérification des débordements de pile (STACK)
- Vérification des opcodes invalides (OPCODE)
- Vérification des adresses mémoire (RANGE, SEGFAULT)
- Affichage des messages d'erreur explicites avec errorstr()

Exemples :
  if (!cpu || !ram) {
      errcode = BADARG;
      return 1;
  }
  
  if (cpu->SP >= 16) {
      errcode = STACK;
      return 1;
  }

3.2. Gestion mémoire
--------------------
- Allocation dynamique dans ram_init() avec malloc()
- Libération systématique dans ram_delete() avec free()
- Mise à NULL des pointeurs après free()
- Nettoyage en cascade en cas d'erreur lors de l'initialisation

Exemple de nettoyage en cascade (emulator_init) :
  if (Display_init(&emulator->display, 10)) {
      ram_delete(&emulator->ram);  // Libération de la RAM déjà allouée
      return 1;
  }

/*******************************************************************************
4. INSTRUCTIONS DE COMPILATION
/*******************************************************************************

4.1. Prérequis
--------------
- Compilateur GCC
- Bibliothèque SDL2 installée
- CodeLite

4.2. Compilation
----------------
Sur CodeLite :
  Ouvrir CHIP8_Project_20252026.workspace
  Build > Build Project
  Build > Run (Ctrl + F5)

Un menu s'affiche pour sélectionner la ROM à exécuter.

/*******************************************************************************
5. JEU D'INSTRUCTIONS CHIP8 IMPLÉMENTÉ
/*******************************************************************************

35 instructions opcodes CHIP8 originaux fonctionnels :

00E0 : CLS          - Effacer l'écran
00EE : RET          - Retour de sous-routine
1nnn : JP nnn       - Saut à nnn
2nnn : CALL nnn     - Appel de sous-routine
3xkk : SE Vx, kk    - Sauter si Vx == kk
4xkk : SNE Vx, kk   - Sauter si Vx != kk
5xy0 : SE Vx, Vy    - Sauter si Vx == Vy
6xkk : LD Vx, kk    - Charger kk dans Vx
7xkk : ADD Vx, kk   - Ajouter kk à Vx
8xy0 : LD Vx, Vy    - Copier Vy dans Vx
8xy1 : OR Vx, Vy    - OR binaire
8xy2 : AND Vx, Vy   - AND binaire
8xy3 : XOR Vx, Vy   - XOR binaire
8xy4 : ADD Vx, Vy   - Addition avec retenue (VF)
8xy5 : SUB Vx, Vy   - Soustraction avec emprunt (VF)
8xy6 : SHR Vx       - Décalage droit
8xy7 : SUBN Vx, Vy  - Soustraction inverse
8xyE : SHL Vx       - Décalage gauche
9xy0 : SNE Vx, Vy   - Sauter si Vx != Vy
Annn : LD I, nnn    - Charger nnn dans I
Bnnn : JP V0, nnn   - Saut à nnn + V0
Cxkk : RND Vx, kk   - Random & kk
Dxyn : DRW Vx, Vy, n- Afficher sprite
Ex9E : SKP Vx       - Sauter si touche pressée
ExA1 : SKNP Vx      - Sauter si touche non pressée
Fx07 : LD Vx, DT    - Lire delay timer
Fx0A : LD Vx, K     - Attendre appui touche
Fx15 : LD DT, Vx    - Charger delay timer
Fx18 : LD ST, Vx    - Charger sound timer
Fx1E : ADD I, Vx    - I += Vx
Fx29 : LD F, Vx     - I = adresse sprite chiffre
Fx33 : LD B, Vx     - Stocker BCD
Fx55 : LD [I], Vx   - Sauvegarder registres
Fx65 : LD Vx, [I]   - Charger registres

/*******************************************************************************
6. LIMITATIONS CONNUES
/*******************************************************************************

- Extension SUPER-CHIP non implémentée - scrolling, haute résolution
- ROM 8-scrolling.ch8 non compatible - utilise des opcodes SUPER-CHIP

/*******************************************************************************
7. TESTS EFFECTUÉS
/*******************************************************************************

ROM 1 - 1-chip8-logo.ch8 (Logo CHIP-8)
----------------
Ce test vérifie principalement l’affichage de base et le chargement correct d’un programme en mémoire. Le logo CHIP-8 s’affiche correctement et reste stable à l’écran, ce qui valide le bon fonctionnement des instructions display (Dxyn), du compteur de programme (PC) et de la gestion simple des sauts. Aucun comportement anormal n’a été observé sur ce test.

ROM 2 - 2-ibm-logo.ch8 (Logo IBM)
----------------
Cette ROM teste également l’affichage, mais avec un autre motif graphique (logo IBM). Le logo IBM est rendu correctement, ce qui confirme que la lecture en mémoire et que les opérations liées aux sprites fonctionnent comme prévu. Les opérations de nettoyage d’écran (CLS) et l’enchaînement des instructions graphiques sont aussi validés par ce test.

ROM 3 - 3-corax+.ch8 (Corax+)
----------------
La ROM Corax+ est un tests plus complet qui vérifie un plus grand nombre d’instructions CHIP8. La ROM s’exécute jusqu’au bout et indique la réussite des tests, ce qui montre que l’implémentation de la plupart des 35 opcodes de base est correcte, y compris la gestion du stack (pile) et des registres Vx.

ROM 4 - 4-flags.ch8 (Flags VF)
----------------
Ce test est conçu pour vérifier les opérations arithmétiques ainsi que les décalages de bits. Les indications visuelles de la ROM montrent que tous les flags sont correctement mis à 1 ou 0 selon les cas (carry/borrow et bits décalés), ce qui confirme le bon fonctionnement de la logique de gestion des flags dans le CPU.

ROM 5 - 5-quirks.ch8 (Quirks)
----------------
Cette ROM teste différents « quirks » d'implémentation du CHIP8, c'est‑à‑dire des variantes de comportement. L'implémentation réussit 3 tests sur 6 : VF RESET, CLIPPING et SHIFTING.
Cependant, 3 tests échouent :
- MEMORY :
- DISP_WAIT : Le test attend probablement une synchronisation spécifique entre 
  l'affichage et l'exécution.
- JUMPING.
Malgré ces deux échecs, l'émulateur reste fonctionnel pour la majorité des jeux CHIP8.

ROM 6 - 6-keypad.ch8 (Clavier)
----------------
Cette ROM vérifie la gestion du clavier hexadécimal avec trois tests :
- Ex9E (SKP) - Sauter si touche pressée
- ExA1 (SKNP) - Sauter si touche non pressée
- Fx0A (GETKEY) - Attendre appui de touche
Le test Fx0A affiche "NOT HALTING", ce qui indique que l'implémentation ne bloque pas correctement l'exécution du CPU en attendant qu'une touche soit pressée puis relâchée.
Malgré tout, le mapping des touches et les instructions SKP/SKNP fonctionnent correctement. Cette limitation ne gène pas les jeux utilisant le clavier de manière simple (sans Fx0A) qui restent jouables.

ROM 7 - 7-beep.ch8 (Son)
----------------
Ce test se concentre sur le timer sonore (ST) et l’activation du haut‑parleur. Lorsque la ROM déclenche un beep, le son est bien joué pendant la durée du timer sonore, puis s’arrête lorsque ST retombe à 0. Cela confirme la bonne interaction entre le CPU (gestion du registre ST), la boucle d’émulation (décrémentation à 60 Hz) et le module audio (Speaker), ainsi que la synchronisation temporelle globale de l’émulateur.

Tests de jeux (Tetris, Pong, Space Invaders)
----------------
Plusieurs jeux complets (Tetris, Pong, Space Invaders) ont été lancés pour valider le comportement de l’émulateur dans des scénarios d’utilisation réels. Les jeux se lancent, sont jouables et réagissent correctement aux entrées clavier, ce qui confirme la stabilité de l’implémentation de l'émulateur.

/*******************************************************************************
8. RÉFÉRENCES
/*******************************************************************************

- Spécification CHIP-8 : Cowgod's Technical Reference, Timedus ReadME, cours, videos YouTube
- ROMs de test : Timendus test suite
- Architecture : Documentation libprovided_2025

/*******************************************************************************
FIN DU README
/*******************************************************************************
