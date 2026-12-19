# Rework de la doc du 2026-12-12 : ce qui change de place ou de formulation

Le tableau promis à Thomas : aucune règle retirée ni affaiblie, chaque déplacement nommé. L'ancien index complet est gardé dans
[IN-FORCE.md](IN-FORCE.md) (ce dossier), tel qu'il était sur la branche de la voie A (avec D-0352 et D-0353), ses liens réécrits
pour pointer depuis l'archive.

## Nouveau

| Quoi | Où | Pourquoi |
|---|---|---|
| Les principes de Thomas, 17 lignes en français, ses phrases citées, chaque ligne sourcée ; un condensé, le LOG fait foi | [PRINCIPLES](../../PRINCIPLES.md) | La règle « pas obligé de recopier l'original » (D-0249, D-0333, D-0334, D-0353) se noyait au milieu de 160 lignes ; elle est désormais lue en tout premier |
| Une ligne de PRINCIPLES ne change qu'avec les mots de Thomas | PRINCIPLES, WORKFLOW « Canonical sources » | Comme WORKFLOW et le LOG (D-0309) |
| Ordre du kit de démarrage : PRINCIPLES, THREAD-RULES, STATE, la section ROADMAP, les thèmes d'IN-FORCE, les sujets de DEFAULTS que le travail touche | CLAUDE.md, THREAD-RULES, INDEX, WORKFLOW, skill `resume-thread`, hook de démarrage | Le hook affiche maintenant le principe en une ligne à chaque session |
| Un résumé des principes en quatre lignes | CLAUDE.md (le seul fichier chargé d'office dans chaque session) | Même un fil qui lirait mal le kit le voit |
| Tailles cibles : IN-FORCE 40 → 32 Ko, DEFAULTS 20 Ko, PRINCIPLES 7 Ko, THREAD-RULES 8 Ko | `Test-Project`, WORKFLOW « Canonical sources » | Chaque fichier garde de la marge ; une cible plus basse garde la page courte |
| WORKFLOW « Method rules » : la couverture d'origine (D-0328) nommée comme l'exception à « pas de triche » | WORKFLOW | La phrase datait d'avant D-0328 et le contredisait |
| WORKFLOW : les sections « Investigations » et « Coverage by families », deux renvois vers METHOD, en une seule | WORKFLOW | Même contenu, moins de place |

## Ce qui n'était que dans la mémoire de Claude, maintenant dans le dépôt

| Règle | Où |
|---|---|
| « Quand je dois donner une décision oui, autrement pas besoin » (Thomas, 2026-11-21) : l'avancement sur la checklist et au coordinateur ; un message à Thomas pour une décision, un vrai blocage, ou un avis qui le concerne (D-0224 garde) | THREAD-RULES et WORKFLOW « Communication with Thomas » |
| Une affirmation visuelle (plus sombre, plus clair) mesurée avant d'être dite : la leçon du pilote (I-0122, 2026-11-04), pas une phrase de Thomas | THREAD-RULES « Communication » |
| « il faut pas non plus sacrifier la qualité, c'est normal que ça soit lourd » (Thomas, 2026-12-06 05:54, I-0149 RESULT-05-T5) | PRINCIPLES 7 |
| « Je suis pas fan des adaptateurs franchement » (Thomas, 2026-11-12) | PRINCIPLES 9 (D-0251, D-0349 le disaient déjà en partie ; les flags de test et chemins de retour nommés restent) |
| S'inspirer des rendus des jeux récents (Thomas, 2026-12-04 07:05, d'après la mémoire de Claude) | PRINCIPLES 12 |

## IN-FORCE coupé en deux

IN-FORCE (41 Ko) devient les règles de travail (29,1 Ko avec la ligne de D-0354) et [DEFAULTS](../../../decisions/DEFAULTS.md)
(13,5 Ko), qui garde mot pour mot les réglages par défaut et les flags de test de l'image et du moteur. Vérifié par un script du
fil (non gardé) puis, indépendamment, par la revue d'intégrité : tous les numéros de décision de l'ancien index sont dans l'un ou
l'autre ; 132 lignes identiques aux liens près ; les autres sont les 8 lignes fusionnées et les 8 « à confirmer », qui ne gagnent
que leur marque. D-0352 (voie A, son code sur sa branche) entre dans DEFAULTS avec la fusion de cette branche.

**Lignes fusionnées** (mêmes clauses, une ligne par sujet ; seuls les rappels d'historique entre parenthèses sont tombés) :

| Nouvelle ligne | Décisions |
|---|---|
| Fil d'étude et source unique des règles | D-0214, D-0239 |
| Limite hebdomadaire | D-0248, D-0292 |
| Taille des fichiers de contrôle | D-0291, D-0322 |
| Communication avec Thomas | D-0224, D-0246, D-0277, D-0298 |
| Fable | D-0114, D-0159, D-0163, D-0281, D-0315 |
| Revues | D-0198, D-0283 |
| Exposition automatique (DEFAULTS) | D-0263, D-0264, D-0280, D-0294 |
| Cadence de présentation (DEFAULTS) | D-0212, D-0210 |

**Déplacées mot pour mot vers DEFAULTS** : le moteur natif (D-0158, D-0162, D-0168, D-0171, D-0201, D-0204, D-0222, D-0241) ;
présentation et upscaling (D-0219, D-0187, D-0165, D-0265, D-0278) ; lumière, soleil, ombres et occlusion (D-0253, D-0238, D-0247,
D-0293, D-0307, D-0308, D-0316, D-0318, D-0324, D-0325 à D-0327 et D-0329, D-0328, D-0330, D-0331, D-0338) ; brouillard (D-0320,
D-0333 à D-0336, D-0339, D-0348, D-0350, D-0323) ; exposition, étalonnage, post (D-0276, D-0285, D-0296, D-0297, D-0344,
D-0347) ; le PT (D-0342, D-0349, D-0256) ; les effets (D-0173, D-0341, D-0185, D-0186) ; les vues des menus (D-0301, D-0303,
D-0305, D-0306) ; la porte de chemin rejoué du contrôle complet (D-0206, D-0209, D-0213, D-0216 ; une méthode, pas un réglage).

**Restées dans IN-FORCE parce qu'elles portent une règle de travail** (pas seulement un réglage) : D-0160, D-0175, D-0203,
D-0223, D-0252 (architecture native : le magasin de pipelines unique, YEBIS pas une dépendance, les SDK NVIDIA hors du dépôt…),
D-0279 (interface : les copies locales des données d'Elden Ring, rien de distribué).

**Changées de thème dans IN-FORCE** : une section « L'image : ce qui se juge et comment » regroupe D-0353, D-0249, D-0235,
D-0237, D-0251, D-0262, D-0313, D-0250, D-0181, D-0268, D-0299, D-0321 ; D-0314 et D-0317 (marques VALIDATED, FIXED) passent dans
la gouvernance ; D-0312 dans la délégation ; D-0227, D-0228, D-0233, D-0255, D-0273, D-0274, D-0302, D-0304, D-0311 dans le plan ;
D-0178, D-0182, D-0267, D-0275, D-0300 dans l'interface et la publication.

**Les huit « À confirmer »** gardent leur marque *(to confirm)* là où leur ligne se trouve, et une section « To confirm » d'IN-FORCE
les liste : D-0185, D-0186, D-0206, D-0209, D-0213, D-0216 (DEFAULTS), D-0210 (dans la ligne de D-0212), D-0220 (le plan).

**En-tête d'IN-FORCE** : il nomme DEFAULTS et PRINCIPLES et l'archive de ce jour, et ajoute « plusieurs décisions sur un même sujet
partagent une ligne » ; « un fil lit les thèmes dont il a besoin, pas le LOG » reste.

## CLAUDE.md raccourci

Il garde les règles qui ne doivent jamais attendre (ne pas rendre la main, les skills, la vérité, les preuves, les runs annoncés,
les processus cachés, les pushes) et renvoie à THREAD-RULES pour le reste. Ne sont plus que dans THREAD-RULES : les modèles et la
délégation, clangd et l'analyse de cause après deux correctifs ratés, la limite à 50 %, les reviewers `step-reviewer` et
`final-reviewer` (THREAD-RULES « Roles »), le renvoi « rules: WORKFLOW ». THREAD-RULES gagne ce qu'il n'avait pas : « un résultat
incertain validé avant de construire dessus », « un message de Thomas n'est pas une demande d'arrêt », et l'arrêt du pilote des
écarts par le coordinateur à 50 %.

## Pas fait, et pourquoi

- Déplacer les plans historiques (FINISH-LINE, RT-PT-PLAN, TOOLS-STUDY, VIDEO-STUDY) : ils ne sont jamais lus au démarrage, et
  plus de 30 fichiers pointent vers eux ; aucun gain de contexte pour beaucoup de liens à réécrire.
- STATE et ROADMAP : les voies A et B les réécrivent à chaque point d'étape ; je n'y touche pas.

## Les revues avant la fusion

- **Revue finale** (`final-reviewer`, Opus xhigh, sur `main...14dc151af`) : 2 hautes, 10 moyennes, 5 basses. H1 (la ligne 6 de
  PRINCIPLES ignorait la couverture d'origine que D-0328 remet par défaut) et H2 (le rework sans la décision ni les mots de Thomas)
  corrigées : la ligne 6, WORKFLOW « Method rules » et CLAUDE.md nomment l'exception ; D-0354 au LOG après son « J'approuve ».
  Les moyennes M1 à M10 et les basses L1 à L4 corrigées (commit d4255c007) ; L5 (le partage des fichiers reste un peu lâche :
  quelques flags de test dans IN-FORCE, la méthode de la porte dans DEFAULTS ; le commentaire de tête du hook) laissée : sans
  effet sur une règle.
- **Revue d'intégrité** (`integrity-reviewer`, sur `main...d4255c007`) : aucune haute ; ses deux moyennes (D-0352 et D-0353 cités
  sans être dans le LOG de main, WORKFLOW touché avant les mots de Thomas) déjà corrigées à 387238c9a ; ses basses corrigées :
  deux lectures marquées comme telles dans PRINCIPLES (la couverture « jusqu'à de vraies sources », la planche avant un réglage par
  défaut), la source de la règle des messages, ce tableau (« tel quel », les tailles, la vérification).
