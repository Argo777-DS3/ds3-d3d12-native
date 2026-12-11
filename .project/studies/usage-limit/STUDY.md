# Étude : économiser la limite hebdo sans toucher à la qualité (2026-12-07)

Étude du fil d'étude, en lecture seule, demandée par Thomas le 2026-12-07 00:33 Paris (`cmsg_01WS3kM3ZoUH1zM6HanT1et6H3A5PGbRyGW1s1FzL4e6Yx`).
Copie dans le dépôt de la Claude Doc https://claude.ai/artifact/ALqfwBkpCVB3QHrGbFxzkG (D-0214). Thomas a approuvé les cinq points
qui demandaient son accord le même jour à 00:56 (`cmsg_01WS3kM3ZoUH1zM6HanT1et66jze7t65pvxuntAB7ALirj`) : D-0343.

## En bref

- Ce qui coûte vraiment, dans l'ordre : la taille de la conversation, relue à chaque action d'un fil ; la réflexion de l'IA (effort
  high ou xhigh) ; les sous-agents, revues comprises.
- Gain espéré : un quart à un tiers de limite en moins pour le même travail. Estimation à partir des mécanismes, pas une mesure ;
  `/usage` (touche w, 7 jours) la confirmera ou non.

## Comment la limite se consomme (documentation Anthropic, lue le 2026-12-07)

- Chaque action d'un fil renvoie toute la conversation. Ce qui y est déjà est relu en cache à 5 % du prix normal sur Opus 5.5, à
  chaque action.
- Un nouveau contenu (fichier lu, sortie d'une commande) est écrit une fois dans le cache à 2 fois le prix normal (cache d'une heure
  sur un abonnement), puis relu à chaque action jusqu'à la fin du fil.
- Ce que l'IA écrit, réflexion comprise, coûte 5 fois une lecture normale et 100 fois une relecture en cache.
- Après plus d'une heure sans activité, le cache du fil expire : l'action suivante réécrit toute la conversation. Les sous-agents
  n'ont que 5 minutes de cache.
- Chaque sous-agent repart de zéro et paie ses propres lectures et sa réflexion.
- Prix par million de tokens : Opus 5.5 4 $ en entrée, 20 $ en sortie, 0,20 $ en relecture ; Sonnet 5.5 la moitié ; Fable 5.2 le
  double d'Opus.
- Opus 5.5 a une fenêtre d'1 million de tokens ; Claude Code résume la conversation vers 367 000 tokens par défaut.
- Changer d'effort sur Opus 5.5 garde le cache ; changer de modèle le casse.
- Anthropic ne publie pas la formule de la limite hebdo ; il écrit que ce sont les mêmes requêtes que la facturation API qui la
  consomment. Que les proportions ci-dessus valent pour la limite est une déduction, pas un fait publié.

## Ce que l'étude a mesuré dans le dépôt (2026-12-07)

| Point | Taille |
|---|---|
| Lecture de démarrage (`resume-thread` : INDEX, STATE, ROADMAP, mandat, IN-FORCE, WORKFLOW, plus CLAUDE.md) | 139 Ko, environ 40 000 tokens |
| IN-FORCE, WORKFLOW, ROADMAP | 41 Ko, 38 Ko, 25 Ko |
| RESULT de I-0144 | 855 Ko, environ 230 000 tokens |
| RESULT et DESIGN de I-0149 | 175 Ko, 61 Ko |
| `Run-I144Fog.ps1`, `Run-I144Step10.ps1` | 148 Ko, 79 Ko |
| LEDGER, LOG | 442 Ko, 257 Ko (lus par morceaux) |

## Les économies classées

| # | Mesure | Gain estimé | Risque qualité | Accord de Thomas |
|---|---|---|---|---|
| 0 | Mesurer avec `/usage` (terminal Claude Code sur le PC, touche w) | Viser juste | Aucun | Non requis |
| 1 | Passer au fil suivant au plus tard au premier checkpoint propre après ~200 000 tokens | Fort | Neutre ou mieux | Approuvé (D-0343) |
| 2 | Kit de démarrage léger (THREAD-RULES, lignes de STATE, section du chantier, thèmes d'IN-FORCE) | Moyen à fort | Faible | Approuvé (D-0343) |
| 3 | Effort high pour conception et diagnostic, medium pour fusion, nettoyage, étude de documents | Fort | Faible | Approuvé (D-0343) |
| 4 | Sorties de scripts courtes, détail dans un fichier | Moyen | Aucun | Non requis |
| 5 | Ne pas réveiller un gros fil après plus d'une heure d'attente ; reprendre dans un fil frais | Moyen | Aucun | Non requis |
| 6 | Découper les RESULT au-delà de 200 Ko et les scripts au-delà de 60 Ko | Moyen | Aucun | Approuvé (D-0343) |
| 7 | Déléguer à Sonnet le long ou bavard ; les vérifications de 2 ou 3 commandes en direct | Faible à moyen | Aucun | Approuvé (D-0343) |
| 8 | Revues inchangées ; briefs sans fichiers de lignes de mesure ni images ; corrections d'une revue en un commit | Faible | Aucun | Non requis |
| 9 | Coordination groupée, sans accusés de réception ; fiche du coordinateur allégée | Faible | Aucun | Non requis |

Non recommandé : Sonnet comme pilote, Haiku, moins de revues, revue finale en high, un seuil d'arrêt plus bas.

## Sources

- https://code.claude.com/docs/en/costs.md
- https://code.claude.com/docs/en/prompt-caching.md
- https://code.claude.com/docs/en/model-config.md
- https://platform.claude.com/docs/en/about-claude/pricing.md
- https://claude.com/blog/maximizing-the-value-of-your-claude-code-sessions
- https://claude.com/blog/using-claude-code-session-management-and-1m-context
