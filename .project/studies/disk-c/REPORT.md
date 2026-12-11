# Disque C: — cartographie et ce qu'on peut libérer (2026-12-08, 05:20 Paris)

Étude faite en lecture seule ; ce que Thomas a décidé ensuite, et ce qui a été supprimé, est plus bas (D-0345). Chaque ligne était une
décision de Thomas (D-0217, D-0260).

## La photo

- C: (NVMe 1 To) : 930,5 Go, **6,9 Go libres**. D: (SSD SATA 447 Go) : **397 Go libres**, presque vide
  (`D:\SteamLibrary` vide et non enregistrée dans Steam, `D:\DS3-save-backups-archive`).
- Où vont les 923 Go : `DS3_evidences` **592 Go**, Steam 100 Go (Elden Ring 66, DS3 25, DS Remastered 7), Windows 38,
  Program Files 29 + 14, AppData 63 (dont Temp 24, cache de shaders NVIDIA 14), `Tools\DS3-Decompilation` 36,
  fichiers racine 15 (hiberfil 12,8, pagefile 2,4), transcripts Claude 10, le dépôt et ses 24 worktrees ~3.
- **La cause** : dans `DS3_evidences`, **334 Go d'images brutes** (.rgba, .rgba16f, .r11g11b10, .rgba8, .rgba32f, .raw)
  écrites **du 4 au 8 décembre** (37 + 113 + 72 + 88 + 25 Go par jour), surtout I-0149 (lane B, 256 Go dans I-0066) et
  I-0144 (lane A, 80 Go). La rotation (`Clear-DiskCache`, D-0260) ne les prend qu'après 7 jours : aujourd'hui elle ne
  libérerait que 0,3 Go. Au rythme actuel (~80 Go d'images brutes par jour), 7 jours de rétention demandent ~500 Go.
  S'y ajoutent ~194 builds en 3 jours (46 Go), gardés 48 h.

## La liste, classée par gain

| # | Quoi (chemin) | Gain | Risque | Reconstructible ? | Qui |
|---|---|---|---|---|---|
| 1 | Images brutes de moins de 7 jours, `DS3_evidences` (hors liens, keep et dossiers protégés) : `Clear-DiskCache -Apply -RawDays 3` / `-RawDays 1` / `-RawDays 0` | **72 / 242 / 333 Go** (simulés, sans -Apply) | Moyen : les fils A et B lisent peut-être encore les images des derniers jours (I-0149 T7, lave I-0144). Les PNG, journaux et mesures restent. | Non, sauf en refaisant le run | Un fil, sur ton go (et après accord des fils A/B pour leurs dossiers en cours) |
| 2 | Compression NTFS (`compact /c /s`) des journaux texte des runs clos (`startup.jsonl`, .txt, .csv, .h : ~80 Go) | **~50-60 Go** (estimé : deflate 8,4x mesuré en mémoire sur 12 journaux ; NTFS LZNT1 plus faible, ~3-4x) | Faible : réversible, aucune perte, transparent pour les lecteurs (pas comme le gzip du 2026-11-17, qui renommait les fichiers et avait cassé les builds) ; lecture un peu plus lente ; I/O lourde, à faire hors runs, jamais sur un dossier de run en cours | Oui (`compact /u`) | Un fil, sur ton go |
| 3 | Elden Ring, `C:\Program Files (x86)\Steam\steamapps\common\ELDEN RING` → D: (Steam : ajouter `D:\SteamLibrary`, puis Propriétés > Fichiers installés > Déplacer) | **66 Go** | Faible : aucun script du dépôt ne vise ce chemin ; les miroirs Ghidra ER sont ailleurs | Oui (déplacement) | Toi (Steam) |
| 4 | Builds anciennes gardées parce que citées (rapport, lien, keep) : 77 builds de 7 à 30 jours (I-0135, I-0137, I-0139 tour/bisect, I-0140, I-0141, I-0147, études…), hors `t48\build-a` (ligne 5) | **~12 Go** (liens durs comptés une fois) | Moyen : relancer exactement ces binaires devient impossible, leurs crash dumps ne sont plus symbolisés | Oui, en rebuildant le commit (~7,5 min), pas à l'octet près | Un fil, sur ton go |
| 5 | `I-0140\t48\build-a` (captures PIX, 28/11) et `I-0140\t47\pix` | **15,2 + 8,7 Go** | Faible à moyen : I-0140 est clos ; les captures servent à rejouer une frame dans PIX | Non (il faudrait refaire la capture) | Un fil, sur ton go |
| 6 | `%TEMP%\DL*.tmp` : 1 564 fichiers de 10 Mo **remplis de zéros**, depuis le 30/11 | **15,3 Go** | Nul : contenu vide | Sans objet | Un fil, sur ton go ; et un correctif du lanceur de runs |
| 7 | Cache de shaders NVIDIA, `AppData\Local\NVIDIA\DXCache` | **14 Go** | Faible : le pilote recompile, premiers lancements plus saccadés (à éviter juste avant une mesure de timing) | Oui, automatiquement | Toi (Nettoyage de disque « Cache du nuanceur DirectX » ou panneau NVIDIA) |
| 8 | Veille prolongée, `C:\hiberfil.sys` : `powercfg /h off` (admin) ou `powercfg /h /type reduced` | **12,8 Go** (ou ~6 Go en réduit) | Faible : perd la veille prolongée (et le démarrage rapide si off) | Oui (`powercfg /h on`) | Toi (réglage Windows) |
| 9 | Builds des dernières 48 h (~194, I-0066/I-0144/I-0149 des 6-8 décembre) | **jusqu'à 46 Go**, dont ~20 Go libérés d'eux-mêmes par la rotation d'ici demain (builds du 6) s'ils ne sont pas cités | Moyen : les fils A et B tournent dessus | Oui (rebuild) | La rotation normale ; plus tôt seulement avec l'accord des fils |
| 10 | Données de jeu extraites, `Tools\DS3-Decompilation\game-unpacked` (22 Go), `gamedata-i0144` (5,2), `gamedata-i0110` (0,8) → D: avec jonction | **28 Go** | Moyen : des outils lisent ces chemins ; à faire sans fil actif | Oui, mais réextraire prend longtemps | Toi, ou un fil sur ton go |
| 11 | Dossiers de runs d'octobre-novembre de `I-0066\artifacts` → D: (archive, comme les sauvegardes de D-0260) | **~116 Go** (par date ; recoupe en partie la ligne 2) | Moyen : liens Markdown, rotation et règle de la jonction `evidence` à revoir ; décision de méthode | Oui (déplacement) | Ta décision, puis un fil |
| 12 | Dark Souls Remastered → D: ou désinstaller | **7 Go** | Faible | Oui | Toi (Steam) |
| 13 | Restes d'installation du Windows SDK, `%TEMP%\eryhkzxj` (20/11) | **3,7 Go** | Faible | Oui (re-téléchargement) | Un fil, sur ton go |
| 14 | Brouillons des sessions Claude terminées, `%TEMP%\claude\*` (4,9 Go en tout ; un worktree `tmp/d0314-gate-test` y vit) | **~3-4 Go** | Faible à moyen : ne pas toucher aux sessions vivantes | Non utile | Un fil, sur ton go |
| 15 | Mises à jour téléchargées de l'app NVIDIA, `ProgramData\NVIDIA Corporation\NVIDIA App\UpdateFramework` | **3,9 Go** | Faible | Oui | Toi |
| 16 | Transcripts des sessions Claude, `.claude\projects` (252 dossiers) | **jusqu'à 10 Go** | Faible, mais seulement via l'app (archiver/supprimer des sessions), jamais à la main | Non | Toi (app Claude) |
| 17 | Magasin de composants Windows (`WinSxS`, 13,7 Go) : `DISM /Online /Cleanup-Image /StartComponentCleanup` (admin) ; points de restauration (non lisibles sans admin : Protection du système) | **~1-3 Go** + inconnu | Faible | Non nécessaire | Toi (réglage Windows) |
| 18 | Petits : copies de Ghidra 12.1.3 et 12.1.4 dans `Downloads` (doublons de `Tools`, 1,7 Go), ancien `DS3 Timing Fixes\evidence` (1,6), worktrees fusionnés (~1), applis perso (Azahar 3,7, Ubisoft 2,8, Battle.net 2,2, Minecraft 1, Path of Building 1,1) | **~4 + 11 Go** | Faible | Variable | Toi (les worktrees : fils sur ton go) |

À garder : le jeu DS3 (25 Go, restauration vérifiée par hash), Visual Studio, Windows Kits, LLVM, le dépôt,
`.ds3-i0039-backups` (sauvegardes des témoins de zone, D-0174), le fichier d'échange (2,4 Go, déjà petit),
`D:\DS3-save-backups-archive`.

## Ce que Thomas a décidé (2026-12-08, 05:20 à 05:26 Paris, D-0345)

La rétention des images brutes passe à 2 jours, le lanceur retire son `DL*.tmp` et les dossiers de runs s'écrivent sur D: derrière une jonction (D-0345) ; Elden Ring reste sur C:.
Les journaux compressés (05:21). « J'approuve tout sauf pour ER » et « Oui tu peux supprimer » (05:22, 05:24) : la rotation à 2 jours et les lignes 4, 5, 7 et 13 faites ; environ 241 Go supprimés plus la compression menée en même temps ; C: 267,5 Go libres à 05:39 (6,9 avant). Les lignes marquées « Toi » restent les siennes.

## Ce que je recommandais (avant ses décisions)

1. Tout de suite, sans risque pour les preuves : **#6** (15 Go de zéros) et **#3** (66 Go, Elden Ring sur D:) → ~80 Go.
2. Puis **#1 à 3 jours** (72 Go) après un mot aux fils A et B ; **#2** (compression, ~50 Go) hors runs.
3. Le vrai correctif, sinon le disque se remplit encore en 3-4 jours : ramener la rétention des images brutes à 1-2 jours
   (amender D-0260) ou faire écrire aux runs moins d'images brutes, et faire supprimer le `DL*.tmp` par le lanceur de runs à
   la fermeture du jeu. Ce sont des décisions à toi, puis un fil.

## Notes de méthode

- Lus en direct et non gardés en table : l'espace libre de D: (397 Go), le partage I-0149 / I-0144 des images brutes, les comptes
  quotidiens des `DL*.tmp` (les fichiers sont supprimés depuis ; les dossiers de runs par jour se recomptent). Le total, 1 564 fichiers
  pour environ 1 706 dossiers de runs du 30/11 au 08/12, n'établit pas « un par run » chaque jour, le 30/11 étant un jour partiel.

- Tailles = somme des longueurs de fichiers (énumération .NET, jonctions sautées) ; les liens durs NVIDIA sont recomptés
  dans les tailles brutes, comptés une fois dans les lignes « builds ». Simulations de rotation : `Clear-DiskCache.ps1` sans
  `-Apply`.
- `DL*.tmp` : le nombre de fichiers par jour égale le nombre de dossiers de run par jour (233/233 le 1er, 319/319 le 5,
  39/39 le 8) ; `DarkSoulsIII.exe` importe `GetTempFileNameW`. Lecture plausible, non prouvée : le jeu crée ce fichier et
  il reste quand le lanceur tue le processus.
- Scripts, tables brutes et sorties : `C:/Users/User/Desktop/DS3_evidences/_studies/disk-c-20261208/`.

## Revues à la fusion (D-0345)

- Revue finale (main...0b583c892) : 0 haute ; moyennes : la sauvegarde ignorait les dossiers de runs sur D: (corrigé : paire D: sans
  images brutes, même disque par défaut, écrit), le repli sur C: silencieux et D: non surveillé (corrigé : avertissement,
  `run-folder.txt`, `run_folder` et `run_folder_fallback` dans `baseline.json`, D: dans Session-Start et la rotation), le disque des
  runs passé du NVMe au SATA (noté : une paire `-RunFolderOnC` avant toute comparaison de temps à travers ce changement ; pas mesuré,
  D-0227) ; basses corrigées (TEMP seul, affirmations sur le jeu nuancées, `.rg16f` et `.r8`, D: lu seulement pour le magasin
  canonique, comptage de compression par fichier, documents) ; la mise en garde « 2 jours » transmise aux voies A et B (un run dont une
  analyse relira les trames prend un `keep.txt`).
- Revue d'étape des corrections (0b583c892..1f5b1a4a3) et revue d'intégrité (main...1f5b1a4a3) : 0 haute ; moyennes : le compte du point
  4 (deux passages, le premier par une version non gardée ; 11,9 Go comptés par lien, ~8,3 Go liens durs comptés une fois ; dossiers hors
  rotation inclus), le compte de compression (au plus 9 480, 8 572 vérifiés), la sauvegarde sur le même disque, « 268 Go » attribués aux
  seules suppressions : tous corrigés dans EVIDENCE-RETENTION, le LOG et ce rapport ; basses corrigées (dossier de sauvegarde créé après
  la jonction, fichier disparu compté, repli distingué, garde de recouvrement de la sauvegarde, en-tête du script ponctuel) ; chiffres
  lus en direct signalés.
- Fusion dans main le 2026-12-08 (`13e16737e`, au feu vert du coordinateur après la voie A) ; start check passé (run
  `start-13e16737e`, le premier dossier de run créé sur D: derrière sa jonction ; `run_folder_fallback` faux ; un `DL*.tmp` supprimé à
  la fin). Rotation de la fusion non relancée : le dry run de 06 h 05 ne trouvait que 77 images brutes (0,1 Go) et un build de la voie A
  tournait.
