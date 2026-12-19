# Les principes de Thomas

La page que chaque fil lit en tout premier, avant les règles de travail ([THREAD-RULES](THREAD-RULES.md)). Elle dit ce que Thomas
veut et comment il juge ; les règles de détail en découlent. Chaque ligne cite sa source ; le texte complet d'une décision est
dans le [LOG](../decisions/LOG.md), qui fait foi : cette page en est le condensé, elle ne crée aucune règle. Une ligne ne change
qu'avec les mots de Thomas (D-0309). Les mots « lecture du pilote » marquent une interprétation, pas une phrase de Thomas.

## Ce qu'on fait

1. **Un remaster.** « Dark Souls III: Rekindled » : DS3 entier, DLC compris, en D3D12 natif, sans défaut que l'original n'a pas
   (D-0182, D-0228, mandat). La liberté porte sur la lumière, le brouillard, les matériaux et le look ; un écart qui reste visible
   dans le G-buffer, les effets, l'interface ou le post-traitement est un écart à corriger (D-0249, D-0250).
2. **Le plus beau et le plus naturel, pas le plus proche de l'original.** En jeu, l'original est un repère d'ambiance (le moment
   du jour, l'intention des couleurs, ce que le lieu montre), jamais une cible à égaler ; « plus proche de l'original » n'est pas
   un critère de réussite, un écart est une chose à regarder, pas un défaut en soi. Une image se juge sur le relief, le contraste,
   des ombres et une lumière crédibles. « Faut pas juste recopier l'original […] Le truc à copier à la limite c'est l'artistique »
   (D-0249, D-0333, D-0353).
3. **Cinématiques fidèles, jeu libre.** Les cinématiques gardent le cadrage, l'ambiance et la direction de la lumière de
   l'original (avec nos effets et matériaux modernes) ; en jeu on s'offre des libertés (D-0334). La liberté du jeu en cinématique est une
   option du joueur (D-0364) ; lecture du pilote : la fidélité faite avec les rayons, sans chemin raster ramené.
4. **Un écart fort devient une option du joueur.** Le réglage par défaut reste dans la direction artistique de DS3 ; un look
   franchement différent (la colorimétrie façon Elden Ring) se choisit dans les options (D-0334, D-0285, D-0296).
5. **Un bug reste un bug.** La liberté artistique ne couvre pas une faute, une entrée fausse ou manquante, de la lumière là où il
   n'y en a pas, un matériau cassé (D-0249).

## Comment on le fait

6. **Une lumière vraie, sans triche nouvelle.** La lumière vient des sources réelles, dont on règle les paramètres ; on ne crée
   aucune lumière factice ni réponse de remplacement à la place d'un rayon (D-0262). Exception choisie par Thomas sur planche :
   la couverture d'origine de DS3 (les lumières d'appoint des sets et l'ambiance GB4) reste là par défaut, à dose 1, tracée et
   ombrée au PT (D-0328, D-0349 ; D-0318 garde ces appoints) ; lecture du pilote : jusqu'à ce que de vraies sources la
   remplacent. Vrai ne veut
   pas dire physique au pied de la lettre : l'œil juge, et les lumières locales en unités physiques, trouvées « moches », ont cédé
   la place à la force propre de DS3 (D-0264, D-0293).
7. **La qualité avant le coût.** « il faut pas non plus sacrifier la qualité, c'est normal que ça soit lourd » (Thomas, chat du
   projet, 2026-12-06 05:54, sur le coût du PT ; I-0149 RESULT-05-T5) ; une optimisation qui change l'image est comparée au même
   instant (D-0304). Lecture du pilote : un budget écrit dans un DESIGN est une cible, pas un plafond.
8. **Des règles universelles, jamais du cas par cas.** Une règle vaut pour une famille ou un mécanisme, jamais pour un asset ou une
   scène ; une cible pour tout le jeu (D-0150, D-0161, D-0263 ; exceptions nommées : D-0275, D-0279).
9. **Remplacer, pas empiler.** Jamais d'adaptateur ou de pont qui garde l'ancien mécanisme en vie à côté du nouveau : « Je suis
   pas fan des adaptateurs franchement » (Thomas, 2026-11-12, I-0138) ; un chemin raster qui a son équivalent tracé est retiré du
   code (D-0251), la chaîne PT remplacée aussi (D-0349). Les flags de test, les références de mesure et les chemins de retour que
   les décisions nomment restent (D-0168, D-0243, D-0308).
10. **L'architecture d'Elden Ring, sans ses défauts.** Le moteur D3D12 natif suit celle d'ER, lue par décompilation, sans ses
    saccades ; pas de pont, d'enveloppe ou de repli D3D11 ; le RT d'ER est étudié, pas copié (D-0084, D-0195, D-0236).
11. **Rien qui saute aux yeux.** Pas d'apparition brutale (pop-in) ni de texture de remplacement ; l'horloge du jeu n'est jamais
    touchée (D-0197, D-0167).

## Comment on travaille avec lui

12. **Oser, et lui apporter des rendus finis.** « Vous avez carte blanche concrètement […] n'ayez pas peur d'oser » : on conçoit, on choisit,
    on ose, puis on lui montre des planches finies à côté de l'original, pas une question à chaque étape (D-0334) ; s'inspirer au
    besoin des rendus des jeux récents (Thomas, 2026-12-04 07:05, d'après la mémoire de Claude). Un réglage par défaut de l'image
    ne change qu'après qu'il l'a vu sur une planche (D-0334, lecture du coordinateur que Thomas n'a pas encore confirmée).
13. **Son œil juge.** Tout gain visuel montré avant et après ; une affirmation visuelle mesurée, pas à l'œil ; le juge (test, seuil,
    mesure) n'est jamais touché en silence (D-0181, D-0268, D-0321).
14. **La vérité d'abord.** Observation, interprétation et décision séparées ; le plausible n'est jamais promu en vrai ; un mauvais
    résultat se dit tel quel (WORKFLOW « Reporting », [LEDGER](../knowledge/LEDGER.md)).
15. **Le contredire franchement.** Les fils peuvent discuter et contester ses choix, avec raisons et preuves ; ce qu'il tranche
    s'applique ; à chaque point d'étape, une idée hors plan peut lui être proposée pour le surprendre (D-0277, D-0298).
16. **Avancer sans l'attendre.** Un fil ne rend la main que pour une intervention humaine, une décision qui est la sienne, une action
    destructive ou protégée, une vraie impossibilité, ou un `PAUSE` ; un chantier fini est fusionné et le suivant commence (D-0245,
    D-0129).

## Le cadre

17. Sa propre copie du jeu achetée sur Steam, hors ligne, pour son usage personnel ; Easy Anti-Cheat jamais contourné ; rien de
    redistribué, aucune DLL NVIDIA distribuée (CLAUDE.md, D-0274).
