[CmdletBinding()]
param([Parameter(Mandatory)][ValidatePattern('^[a-z0-9-]+$')][string]$RunName,[ValidateSet('Native','Reference')][string]$BootstrapMode='Native',
    [string]$EffectFlags='',[ValidateRange(120,900)][int]$Seconds=300,[ValidateRange(0,120)][int]$Casts=4,[ValidateRange(2,30)][int]$CastEvery=6,
    [int[]]$ShotsMs=@(400,900,1600),[ValidateRange(200,3000)][int]$PressMs=1200,[ValidateRange(0,800)][int]$HoldSeconds=0,[ValidateRange(0,120)][int]$HoldShotEvery=0,[string]$TestLanguage='',[int]$OfflineOkY=450,[switch]$TalkKeeper,[switch]$HitKeeper,[switch]$SwitchRight,[ValidateSet('left','right')][string]$Button='left',[switch]$NoDebugLayer,[string]$TravelPress='',[ValidateRange(10,180)][int]$ArriveSeconds=45,[ValidateRange(0,600)][int]$StaySeconds=0,[switch]$Measure,[switch]$NoKProfile,[ValidatePattern('^([A-Z][0-9]{2,4})?(,[A-Z][0-9]{2,4})*$')][string]$KeyPath='',[switch]$ResetCamera,[string]$Teleport='',[ValidateRange(1,30)][int]$TeleportWait=6,[int]$KeeperLook=70,[ValidateRange(0,3000)][int]$KeeperStepMs=700,[ValidateRange(500,5000)][int]$WalkMs=3000,[string]$SetFlag='',[string]$SetFlagAfterTravel='',[int[]]$FlagShots=@(10,30,60,120,240,420,480,540),[switch]$LockOn,[string]$AimAt='',[switch]$BonfirePages,[ValidateRange(0,3000)][int]$ApproachMs=0,[switch]$SweepBefore,[switch]$MenuTour,[switch]$OptionsTour,
    # Code cleanup (D-0191): a session's own build folder (Build-GameBootstrap -Out), passed to Run-StartupTrace, as Run-ZoneWalk.
    [string]$BuildFolder='',
    # I-0113 tranche 19 (Thomas, 2026-11-06 19:18: the OLED at 2560x1440 while it is on): Run-StartupTrace -GraphicsLevels, e.g.
    # « ScreenMode=WINDOW;Resolution-WindowScreenWidth=2560;Resolution-WindowScreenHeight=1440 » (restored by hash); Pilot-Game scales the clicks.
    [string]$GraphicsLevels='',
    # D-0337 (Thomas, 2026-12-05: every native run in a borderless window whatever the screen; the original, which has none, in its
    # window measured on its client area): -Borderless sets the screen mode itself from DS3_PILOT_SCREEN's own mode <w>x<h>: natively
    # borderless.flag with ScreenMode=FULLSCREEN at <w>x<h>, the window placed on that screen before the swap chain (display-screen.txt
    # beside the module, removed at the end) and closed by its close box's message; the original in a <w>x<h> window whose caption
    # and frame are taken off once placed (Pilot-Game -Action unframe, its client the screen; Thomas 2026-12-05 03:43: « Oui pour
    # l'original du coup m, chez nous pas besoin »), closed the same way. No ScreenMode or Resolution- level with it. Every run also keeps client.json (Pilot-Game
    # -Action client) for the crops.
    [switch]$Borderless,
    # D-0193 (Thomas, 2026-10-19: Alpha placed and saved in front of the Fire Keeper): another save copy than the m45 zone save.
    [string]$SaveCopy='',[string]$SaveCopySha256='',[switch]$Continue,[ValidatePattern('^([0-9]{1,2},-?[0-9]{1,4},[0-9]{1,2}(,-?[0-9]{1,4})?)?$')][string]$LookSweep='',[ValidatePattern('^([0-9]{1,2},-?[0-9]{1,4},[0-9]{1,2}(,-?[0-9]{1,4})?)?$')][string]$LookSweepAfter='',
    # I-0141 (the ceremony's smoke, a PIX burst at a sweep second): -SweepKeyAt "s,vk" taps the key vk (119 = F8, pix-capture.flag) right
    # after the shot of second s of -LookSweep's first turn (the arrival's sweep).
    [ValidatePattern('^([1-9][0-9]?,1[12][0-9])?$')][string]$SweepKeyAt='',
    # I-0097 tranche 5 (D-0213: a character travelled to a zone and saved there, in its own save copy): after the travel and the
    # stay, Quit Game (which saves) and the active save kept as a test save under this label (Pilot-QuitAndKeepSave.ps1).
    [ValidatePattern('^([a-z0-9-]+)?$')][string]$KeepSaveLabel='',
    # I-0139 (the tour's boss rows): -KeySteps "vk,ms;w10;..." after -KeyPath: a virtual key tapped (ms 0) or held ms (50 to 5000, Pilot-Game's range), or w<seconds> a
    # wait with a shot every 5 s; a shot after each step (step-<i>.png). F4 115, F6 117, E 69, AZERTY Z 90.
    [ValidatePattern('^((w[0-9]{1,3}|T[1-9]?|m-?[0-9]{1,4}|[0-9]{1,3},(0|[5-9][0-9]|[1-9][0-9]{2}|[1-4][0-9]{3}|5000))(;(w[0-9]{1,3}|T[1-9]?|m-?[0-9]{1,4}|[0-9]{1,3},(0|[5-9][0-9]|[1-9][0-9]{2}|[1-4][0-9]{3}|5000)))*)?$')][string]$KeySteps='',
    # T in -KeySteps: the player placed at -Teleport2 "x y z hold" (witness-teleport.txt), e.g. near a boss once its fog is crossed (Thomas, 2026-11-13).
    # I-0139 tranche 4 (the NPCs, one process for a place's several NPCs): -Teleport2 may hold up to nine points « x y z hold|x y z hold|... »;
    # T<k> in -KeySteps takes the k-th, T the first.
    # I-0144 tranche 6's rest (the bridge): m<dx> in -KeySteps turns the camera by a mouse look of dx (the ring after a chain of T hops).
    # I-0144 (D-0319's walking run, 2026-11-29): -KeyStepsAfterCasts runs -KeySteps after the last cast instead of before the first (an
    # item put in hand by the casts, then walked), inside -Video's film (its length grows by the steps').
    [switch]$KeyStepsAfterCasts,
    [ValidatePattern('^(-?[0-9.]+ -?[0-9.]+ -?[0-9.]+ ([1-9][0-9]?|[1-5][0-9]{2}|600)(\|-?[0-9.]+ -?[0-9.]+ -?[0-9.]+ ([1-9][0-9]?|[1-5][0-9]{2}|600)){0,8})?$')][string]$Teleport2='',   # the hold required (the final review's L3)
    # I-0139 tranche 3: -Cutscene "id [mode]" writes witness-cutscene.txt (the module plays that Remo cutscene, as EMEVD 2002[3]), after
    # the travel and the teleport, with a shot at each -CutsceneShots second (cutscene-<s>.png).
    [ValidatePattern('^((3[0-9]|4[0-9]|5[01])[0-9]{6}( (0|2|8|10))?)?$')][string]$Cutscene='',[int[]]$CutsceneShots=@(2,5,10,15,20,30,45,60),
    # I-0138 tranche 8g (D-0299): -CutsceneHolds "ms t1 t2 ..." (t a scene frame or p<percent> of the scene's length) writes
    # witness-cutscene-holds.txt before witness-cutscene.txt: the module holds the scene at each target for ms (the Remo cut's play
    # speed 0, its frame set to the target's) and the runner, reading the journal's witness_cutscene_hold rows, shoots each hold
    # -CutsceneHoldShotMs after its row (cutscene-hold-<index>.png) in place of -CutsceneShots' wall-clock shots, then drops
    # witness-cutscene-shot.txt: the module releases the hold on it (ms is only the hold's timeout). Each shot's start and end on the
    # runner's clock (.NET's TickCount64, QueryUnbiasedInterruptTime's, not the module's GetTickCount64: Make-I138HoldPairs.ps1's
    # header) go to cutscene-holds.tsv (step review H1: a shot proved inside its hold).
    [ValidatePattern('^([0-9]{3,5}( (p[0-9]{1,3}(\.[0-9]{1,2})?|[0-9]{1,6}(\.[0-9]{1,3})?)){1,32})?$')][string]$CutsceneHolds='',[ValidateRange(200,15000)][int]$CutsceneHoldShotMs=2500,
    # I-0141 tranche 26: -CutsceneHoldVariants "bits:ms bits:ms ..." (up to 16; bits the module's share variant: 1 the sets'
    # fill lights out of the pixels (natively every set's since I-0144 tranche 6, the cutscene sets' before; under rt-fill-witness out of the rays' hits too), 2 the glare family, 4, 8 and 16 the traced rays' sky misses, cache ambient and hits' local lights (the GI,
    # the specular rays on NRD's frames and the cache's update; the passes reading the cache through it), tranche 27's 32 the diffuse
    # ambient and 64 the specular ambient, tranche 28's 128 and 256 the fill lights and the sun out of the hits' light (natively; 128 a no-op since I-0144 tranche 6 but under rt-fill-witness), 512 the
    # original's instance SH census, tranche 29's 1024 the hits' sun times their instance's ShLightMask (a lightmapped slice whose lightmaps were read excepted), tranche 30's 4096 a lightmapped hit's sun times its t26.a, tranche 31's 8192 one sun census and 16384 one with the view's, sun's and local lights' surfaces as occluders (no picture changed); tranche 32's 32768 option 2 (every classed instance with a surface and a casting slice that the view's or local lights' rays meet a traced-sun caster, no GB1.z on the sun where the traced sun drew), tranche 34's 65536 the same file's ray bits (4 to 16, 128, 256, 1024, 4096) on the probes too (a change of them drops the probes' ambient: the baked rows until the next answers; give such a variant about 3000 ms); a native run takes 0 to 511, each alone or with 1024, 4096, 8192, 16384, 32768 and 65536, a Reference run combinations of 1, 2, 32, 64, 512 and tranche 30's 2048 (the stencil plane's copy, with reference-stencil.flag) alone: checked here
    # I-0144: 131072 to 4194304 natively (tranche 1's occlusion and round 2's tools), 16777216 natively (the baked-ambient witness), 33554432 natively (DS3's composite fog in the traced fog's place, tranche 6's rest), 8388608 in a Reference run (the lightmaps' baked ambient). by mode, as the module parses them, the step review's M1); 01_state.inc) shoots each
    # hold again once per entry after its first shot: witness-variant.txt written when the bits change, the module's witness_share_variant
    # row with those bits awaited, ms more, then cutscene-hold-<k>-v<bits>-<j>.png (the shot's ticks in cutscene-hold-variants.tsv);
    # back to 0 before the shot file releases the hold, which the holds' ms must leave room for. A return to 0 the module does not take
    # within 10 s stops the variants for the rest of the run, the file left for the module (the step review's M1: never a later hold's
    # base shot with a share still off); the comparator refuses a hold whose last variant row before it is not 0.
    [ValidatePattern('^([0-9]{1,8}:[0-9]{3,5}( [0-9]{1,8}:[0-9]{3,5}){0,15})?$')][string]$CutsceneHoldVariants='',
    # I-0105 (Thomas, 2026-10-28 22:55: Right arrow switches the right-hand catalyst, Up arrow the attuned spell): with n > 0, before
    # each cast after the first, Up arrow, and Right arrow instead every n casts (n spells tried per catalyst).
    [ValidateRange(0,12)][int]$SpellsPerCatalyst=0,[ValidateRange(0,6)][int]$SpellUpsFirst=0,[string]$SecondTravel='',[ValidatePattern('^(!.+)?$')][string]$SecondTravelNamed='',[ValidateRange(-1,30)][int]$SecondTravelNamedAfter=-1,
    # I-0105 (Thomas, 2026-10-29: frame by frame rather than screenshots at fixed times): -Video records the game's window with
    # ffmpeg (WORKFLOW Tools; gdigrab of the desktop over the window's rectangle, -VideoFps frames per second, hidden) from the first
    # cast to the last into casts.mp4, each cast's offset in the video printed ("cast k ... video_ms=").
    [switch]$Video,[ValidateRange(10,60)][int]$VideoFps=60,
    # I-0140 (gap 23, single frames judged): -VideoLossless records RGB without loss (libx264rgb, crf 0) in place of crf 16 4:2:0.
    [switch]$VideoLossless,
    # I-0113 tranche 15 (gap 21, the hair in a bonfire's warp): -VideoTravel records from the first -TravelPress to the arrival
    # into travel.mp4 (the warp's animation plays after the last press), as -Video records the casts.
    [switch]$VideoTravel,[switch]$VideoKeys,[switch]$VideoHold,
    # I-0144 12.1 (the veils' final review M1, the first frames of play after a cutscene's end): -VideoCutscene films -Cutscene's wall-clock
    # shots into cutscene.mp4, from the cutscene's request to -VideoCutsceneTail seconds after its last -CutsceneShots shot (not with
    # -CutsceneHolds or another film). The play after the scene is filmed only when the scene ends before the last shot plus the tail:
    # Read-I144CutFilm.py places the end from the journal and refuses a film without it (the runners' step review's M1).
    [switch]$VideoCutscene,[ValidateRange(0,120)][int]$VideoCutsceneTail=15,
    # I-0132 R12e: -VideoTitle records the title screen into title.mp4, from FromSoftware's logo before it (the intro plays before the start notices) to the
    # Load Game list's shot (the title covered), through -TitleSteps.
    [switch]$VideoTitle,
    # I-0132 (Thomas, 2026-11-12 18:18: the title filmed with its sound): -TitleHoldSeconds waits at the title (after the offline notices,
    # before -TitleSteps) inside -VideoTitle's film; -AudioRecorder, scripts/audio/loopback_record.cpp built, records Windows' default
    # output (WASAPI loopback) beside each film into <film>.wav, then muxes both into <film>-sound.mp4 (the film itself kept).
    [ValidateRange(0,180)][int]$TitleHoldSeconds=0,[string]$AudioRecorder='',
    # I-0113 tranche 15: -ApproachKeys "vk,ms;vk,ms" keys held in order before resting (a character loaded beside its bonfire but
    # not in reach: Thomas's copies at Firelink, Q (81) steps left).
    [ValidatePattern('^([0-9]{2,3},[0-9]{1,4}(;[0-9]{2,3},[0-9]{1,4})*)?$')][string]$ApproachKeys='',
    # I-0105 (the control spells, 2026-10-30): -SwitchRight presses Right arrow this many times (the right hand's catalysts in
    # order: pyromancy flame, sorcerer's staff, talisman: 2 reaches the talisman from the flame).
    [ValidateRange(1,4)][int]$SwitchRightTimes=1,
    # I-0113 gap 20 (the System menu's Quit Game portrait black in play): after the load (and again after -TravelPress's arrival),
    # Esc, System, its last tab (Quit Game, the 512x256 portrait view) with two shots (quit-<when>-<k>.png), then Esc twice.
    [switch]$QuitPortrait,
    # I-0140 tranche 30 (the menu views left after tranche 28, D-0301): -StatusView, after -QuitPortrait's load opening, the in-game
    # menu's Status page (the character's StatusBody 560x768 and StatusFace 512x256 views) shot at the page's own moment (below);
    # -StatusSwitchVk, the key pressed for the page's « Y :Switch » prompt (the body view; F by default, witnessed in both modes in tranche 30's second slot; 0 none).
    [switch]$StatusView,[ValidateScript({$_ -eq 0 -or ($_ -ge 65 -and $_ -le 90)})][int]$StatusSwitchVk=70,   # a letter key or 0
    # I-0140 tranche 32 (tranche 31's L7: the Player views' held and neutral frames under the frame graph's executor): -StatusViewTimes n
    # opens, leaves and reopens the Status page n times (the shots of opening k > 1 named status<k>-1.png and so on).
    [ValidateRange(1,8)][int]$StatusViewTimes=1,
    # I-0140 tranche 37 (tranche 36's next step: the Player views' hard and blurred self-shadow in one run): -StatusBlurToggle, with
    # the effect flag menu-shadow-blur-toggle, writes menu-shadow-hard.now in the build folder before each even-numbered opening and
    # removes it before each odd one (the module reads it every 250 ms: blurred on openings 1, 3, ..., hard on 2, 4, ...), and after
    # each opening's switch shot flips it and shoots <stem>-switchflip.png 16 s after the page's row (the other state on the same opening). The file
    # is removed after the last opening (the later steps blurred, as in play) and in the outer finally on any error. In Reference
    # mode the file does nothing: its lines name the file only.
    [switch]$StatusBlurToggle,
    # I-0113 tranche 26 (gap 20's closing picture: an opening that logs a 512x256 native_offscreen_view_partial): -QuitPortraitTimes n
    # opens the Quit Game tab n times after the load (quit-open<k>-<1|2>.png from the second), each its own menu view.
    [ValidateRange(1,20)][int]$QuitPortraitTimes=1,
    # I-0113 tranche 33 (the portrait's own inputs; tranche 31's final review H1: the named oracle's 24,000 draws a name were spent
    # on the world before the menu opened): -QuitPortraitNamed "!name" writes that line in the build folder's hide-texture.txt between
    # the last Quit Game opening's System click and its tab click (the module re-reads it every 2 s, so the oracle's count starts there) and
    # removes it after that opening; a hide-texture.txt already there is left alone and the witness skipped.
    [ValidatePattern('^(!.+)?$')][string]$QuitPortraitNamed='',
    # I-0140 tranche 27 (gap 3, a Load Game portrait missing after a quit from a zone): -QuitToLoadList, at the end, Quit Game from the
    # zone (Esc, System, its Quit Game tab, Quit Game, Yes: the clicks of Pilot-QuitAndKeepSave), the title's new 05_000_Title row
    # awaited (60 s at most; none: the rest skipped), its shot 8 s later (title-after-quit.png), PRESS ANY BUTTON and the start's two
    # offline notices pressed until closed (title-after-notices.png, taken either way),
    # Load Game pressed until a new 05_010_ProfileSelect row, its list shot twice (loadlist-after-quit-1.png, -2.png 4 s later), Esc.
    [switch]$QuitToLoadList,
    # I-0113 tranche 32 (gap 14, Lightning Arrow's bow drawn while the button is held): -CastHoldMs n holds the cast's button n ms
    # (Pilot-Game press, in a job, so the -ShotsMs pictures fall inside the hold; left button only). The shots are timed from the
    # job's start, about a second before the press lands (the child pwsh's start): keep the last shot under the hold.
    [ValidateRange(0,5000)][int]$CastHoldMs=0,
    # I-0113 tranche 11 (a test save with every spell): after the load, F7 (the module's give tool: test-tools.flag and test-give.txt
    # placed in the build folder by hand) and -GiveSeconds for the items' popups, 5 s, -GiveConfirms presses of E (the « item obtained » windows close with E, not Esc), then
    # -GiveSeconds and a shot (given.png); -KeepSaveLabel keeps the result.
    # I-0113 tranche 11 (gaps 13, 12): -CaptureAt "k,ms[,vk]" presses F8 (or the key vk: 120 = F9, the effect draw dump of ffx-record.flag) ms after
    # cast k (F8: the module's PIX capture of the next frame, pix-capture.flag); the key goes down about 0.5 to 1 s later (Pilot-Game's own start),
    # and the cast's shots of a smaller ms are taken after it, under their nominal names.
    # I-0113 tranche 12: a negative ms presses the key just before cast k's click instead (the module's burst delay, pix-f8.txt, then times it).
    [ValidatePattern('^([0-9]{1,2},-?[0-9]{1,5}(,1[12][0-9])?)?$')][string]$CaptureAt='',
    # I-0140 (the spells' audit, STUDY-ATTUNE): -AttuneEach presses F11 before each cast (the module's attune tool: test-tools.flag
    # and test-attune.txt in the build folder by hand): the next listed spell in slot 0, selected, the FP filled; a shot (attune-k.png).
    # Without it -Casts stays at 12 at most.
    [switch]$AttuneEach,
    # I-0140 tranche 14 (the 25 spells left: a catalyst or a hand changed, a held cast, inside one series): -CastPlan "k:item;..."   (I-0140 tranche 20: the key k4, VK_MBUTTON, is a middle click)
    # before cast k (after its F11): k<vk> taps that key (37 Left arrow: the left hand's next slot, 39 Right arrow: the right
    # hand's), 2 s, a shot (plan-<k>-<i>.png); h<ms> holds cast k's left button ms (500 to 5000) in place of -CastHoldMs;
    # a<vk> (tranche 15) taps that key after cast k's shots (after-<k>-<i>.png); m<vk> (tranche 16) holds that key around cast k's
    # click or press (Shift, 16: the strong attack and the weapon art); b1 / b0 (tranche 16) cast k with the right / left button;
    # s<ms> (tranche 17) cast k as a stance: the right button held (with m<vk>'s key), the left clicked ms (300 to 3000) after it;
    # u<vk> (tranche 17) cast k as a tap of that key instead of a click (R, 82: the game's use of the selected quick item).
    [ValidatePattern('^([0-9]{1,3}:([kamul][0-9]{1,3}|[hs][0-9]{3,4}|b[01])(;[0-9]{1,3}:([kamul][0-9]{1,3}|[hs][0-9]{3,4}|b[01]))*)?$')][string]$CastPlan='',
    # I-0149 T5b (the slot p1: a save loaded seated at its bonfire kept the bonfire menu over the give, the attunes and the casts):
    # -LeaveBonfire taps Esc once after the load, before the give (the menu's Close: the character stands), then a shot (left.png);
    # its step review's M1: an Esc that opened the in-game menu instead (a new 02_000_IngameTop row: the character was standing) is
    # logged and closed by one more Esc. Refused with -QuitPortrait and -StatusView, whose own Esc presses assume a standing character (L3),
    # and with what starts from the spot at the bonfire: -LookSweep without a travel or before one, -TalkKeeper, -HitKeeper without -KeyPath (T5b).
    # The slot p2: standing beside the bonfire, the give's E (the « item obtained » window's close) rested again: -LeaveBonfire then walks
    # forward 1.5 s (AZERTY Z: forward from where the camera faces), out of the bonfire's prompt, before its shot. Not checked (its
    # step review's M1): the trace's page rows are first advances only (03_000_ShopTop once a session), so a rest again leaves no row;
    # left.png and given.png show it. Tuned on Iota at Crucifixion Woods (slot p3: it worked); another save may face a wall or a ledge.
    [switch]$LeaveBonfire,
    [switch]$GiveItems,[ValidateRange(10,300)][int]$GiveSeconds=20,[ValidateRange(0,60)][int]$GiveConfirms=0,
    # I-0132 R12c: -OptionsSteps "c:x,y;k:vk;..." after -OptionsTour: a press at x,y (pilot units) or a key, a screenshot after each (options-step-<i>.png).
    # I-0141 tranche 11: w:x,y,n the mouse wheel over x,y, n notches, 1 to 20 (Pilot-Game's range; negative: toward the player, scrolling down).
    [ValidatePattern('^((c:[0-9]{2,4},[0-9]{2,4}|k:[0-9]{1,3}|w:[0-9]{2,4},[0-9]{2,4},-?([1-9]|1[0-9]|20))(;(c:[0-9]{2,4},[0-9]{2,4}|k:[0-9]{1,3}|w:[0-9]{2,4},[0-9]{2,4},-?([1-9]|1[0-9]|20)))*)?$')][string]$OptionsSteps='',
    # I-0132 R12f: -TitleSteps, the same grammar, at the title screen before the save is loaded (the pages opened from the title's
    # System), a screenshot after each (title-step-<i>.png); the steps must bring the title menu back.
    [ValidatePattern('^((c:[0-9]{2,4},[0-9]{2,4}|k:[0-9]{1,3})(;(c:[0-9]{2,4},[0-9]{2,4}|k:[0-9]{1,3}))*)?$')][string]$TitleSteps='')
# D-0343's step review (M1): the pilot's pieces, dot-sourced only once the game runs, are checked here before anything starts: each
# present and parsing (a piece is parsed when execution reaches it; one broken would cost a launched run).
foreach($d343Piece in 'AlphaCast-PilotA.ps1','AlphaCast-PilotB.ps1'){ $d343Path=Join-Path $PSScriptRoot $d343Piece;$d343T=$null;$d343E=$null
    if(-not (Test-Path -LiteralPath $d343Path)){ throw "D-0343 piece missing: $d343Path" }
    [void][System.Management.Automation.Language.Parser]::ParseFile($d343Path,[ref]$d343T,[ref]$d343E)
    if($d343E.Count){ throw "D-0343 piece does not parse: $d343Path line $($d343E[0].Extent.StartLineNumber): $($d343E[0].Message)" } }
# FFX-DRAW, spell families (Thomas, 2026-10-17 16:43: Alpha may be used for spells from a copy of the save only): one announced
# run, as one process (the trace job dies with the shell that started it): Run-StartupTrace.ps1 in a job on a copy of the Shebang
# save (the m45 zone save, which holds Alpha at Firelink Shrine with Fire Orb attuned), the title, the two offline notices at their
# measured OK positions (the same in both modes), Load Game, the list
# scrolled to its first row (Alpha), loaded, then -Casts left clicks (the right hand's pyromancy flame casts the attuned spell)
# every -CastEvery seconds with a screenshot -ShotsMs after each click (cast-<k>-<ms>.png), then the window closed and the job's
# restoration awaited (it restores every protected file by hash).
$ErrorActionPreference='Stop'
if($CastHoldMs -and $Button -ne 'left'){throw '-CastHoldMs holds the left button only'}
if($QuitToLoadList -and $KeepSaveLabel){throw '-QuitToLoadList and -KeepSaveLabel both quit: give one'}   # tranche 27's step review L4
if($StatusViewTimes -gt 1 -and -not $StatusView){throw '-StatusViewTimes needs -StatusView'}   # I-0140 tranche 32's step review L3
# I-0140 tranche 37's final review L5 (its fix's step review L1): a floor from the logs, about 110 s for the load and teardown (t31, t37)
# and 27 s an opening (t32, t34), 31 with the toggle (t37); an opening without its row takes longer (t37's eighth: 46 s).
if($StatusView){ $need=110+$StatusViewTimes*$(if($StatusBlurToggle){31}else{27}); if($Seconds -lt $need){throw "-StatusViewTimes $StatusViewTimes needs -Seconds of about $need or more (the load, then about $(if($StatusBlurToggle){31}else{27}) s an opening)"} }
if($StatusBlurToggle -and (-not $StatusView -or -not $StatusSwitchVk -or @($EffectFlags -split '[;,]') -notcontains 'menu-shadow-blur-toggle')){throw '-StatusBlurToggle needs -StatusView, a -StatusSwitchVk and the effect flag menu-shadow-blur-toggle'}
if($AudioRecorder -and -not (Test-Path -LiteralPath $AudioRecorder -PathType Leaf)){throw "-AudioRecorder: no file $AudioRecorder (build scripts/audio/loopback_record.cpp)"}   # checked before the game starts
if($VideoCutscene -and (-not $Cutscene -or $CutsceneHolds -or $Video -or $VideoKeys -or $VideoHold -or $VideoTravel -or $VideoTitle)){throw '-VideoCutscene needs -Cutscene without -CutsceneHolds, and films alone'}
if($VideoKeys -and ($Video -or $SecondTravel -or -not $KeyPath)){throw '-VideoKeys needs -KeyPath and records alone (not with -Video or -SecondTravel)'}   # I-0113 tranche 37's final review L3
if($VideoHold -and ($Video -or $VideoKeys -or $VideoTravel -or $SecondTravel -or $KeyPath -or $Casts -gt 0 -or -not $HoldSeconds)){throw '-VideoHold needs -HoldSeconds and -Casts 0, and records alone (not with -Video, -VideoKeys, -VideoTravel, -KeyPath or -SecondTravel)'}
$d=$PSScriptRoot;$repo=Split-Path -Parent (Split-Path -Parent $d)
$save='C:\Users\User\.ds3-i0039-backups\shebang-zones-epsilon-m45-20261013-045053\DS30000.sl2';$hash='8FA5E590599BC92D4CB9BD99E6949439531D1FE82396B53818252F98999A1D9C'
if($SaveCopy){$save=$SaveCopy;$hash=$SaveCopySha256}   # PowerShell names are case-blind: $Save would be $save
# D-0337: -Borderless (its parameter's comment); checked before the launch, the screen's mode read once. The levels and flags the
# run gets are $runLevels and $runFlags; -GraphicsLevels and -EffectFlags keep the values given (alphacast-args.json records them,
# baseline.json what the run got). The borderless flag only through -Borderless (its placement and its close come with it); the
# Quit Game pane's measure reads a fixed rectangle of the ASUS window's shot (title bar included): not with -Borderless.
$borderlessNative=$Borderless -and $BootstrapMode -eq 'Native'
$runLevels=$GraphicsLevels;$runFlags=$EffectFlags
if(@($EffectFlags -split '[;,]' | ForEach-Object { $_.Trim() }) -contains 'borderless'){ throw '-EffectFlags: borderless only through -Borderless (its window placed before the swap chain, its close by message)' }
if($Borderless -and $QuitPortrait){ throw '-QuitPortrait measures a fixed rectangle of the ASUS window''s shot: not with -Borderless' }
if($Borderless){ if(-not $env:DS3_PILOT_SCREEN){ throw '-Borderless needs DS3_PILOT_SCREEN (the screen the game opens on)' }
    if(@($GraphicsLevels -split '[;\s]+' | Where-Object { $_ -match '^(ScreenMode|Resolution-)' }).Count){ throw '-Borderless sets the screen mode and the resolution itself: no ScreenMode or Resolution- level with it' }
    $borderScreen=& "$repo/scripts/Get-Screens.ps1" -Key $env:DS3_PILOT_SCREEN
    if($borderScreen.key -notmatch '^([0-9]+)x([0-9]+)@'){ throw "screen $($borderScreen.device) reports no mode" }
    $bw=$Matches[1];$bh=$Matches[2]
    $modeLevels=if($borderlessNative){"ScreenMode=FULLSCREEN;Resolution-FullScreenWidth=$bw;Resolution-FullScreenHeight=$bh"}else{"ScreenMode=WINDOW;Resolution-WindowScreenWidth=$bw;Resolution-WindowScreenHeight=$bh"}
    $runLevels=(@($modeLevels)+@($GraphicsLevels -split '[;\s]+' | Where-Object { $_ })) -join ';'
    if($borderlessNative){ $runFlags=(@(@($EffectFlags -split '[;,]' | Where-Object { $_ })+'borderless') | Select-Object -Unique) -join ',' } }
# I-0144 12.1 suite 8 (i144-bd1-road-border-step: Run-StartupTrace.ps1 refused a flag at its parameters, inside the trace job, and the pilot
# waited for a game that never started): the run's flags checked here against its -EffectFlags pattern before anything starts.
if($runFlags){$stT=$null;$stE=$null;$stAst=[System.Management.Automation.Language.Parser]::ParseFile("$d/Run-StartupTrace.ps1",[ref]$stT,[ref]$stE)
    $stPattern=(($stAst.ParamBlock.Parameters | Where-Object { $_.Name.VariablePath.UserPath -eq 'EffectFlags' }).Attributes | Where-Object { $_.TypeName.Name -eq 'ValidatePattern' }).PositionalArguments | Select-Object -First 1 | ForEach-Object { $_.Value }
    if(-not $stPattern -or $runFlags -notmatch $stPattern){ throw "-EffectFlags: Run-StartupTrace.ps1 refuses '$runFlags'" } }
$extra=@();if($runFlags){$extra+='-EffectFlags',$runFlags};if($NoDebugLayer){$extra+='-NoDebugLayer'};if($Measure){$extra+='-Measure'};if($NoKProfile){$extra+='-NoKProfile'};   # native frame rate close to play (the camera turns per frame)
if($TestLanguage){$extra+='-TestLanguage',$TestLanguage};if($BuildFolder){$extra+='-BuildFolder',$BuildFolder};if($runLevels){$extra+='-GraphicsLevels',$runLevels}
# I-0140 tranche 13 (its step review's L1, L2): -AttuneEach's checks before the launch: -Casts above 12 needs it; it needs the tool
# armed (test-tools.flag and test-attune.txt beside the module); -SpellsPerCatalyst would move the selection off slot 0.
$buildDir=if($BuildFolder){$BuildFolder}else{Join-Path $repo 'evidence/I-0066/artifacts/game-bootstrap-build'}   # the build folder this run uses (its witness files)
if($Casts -gt 12 -and -not $AttuneEach){ throw '-Casts above 12 needs -AttuneEach' }
if($LeaveBonfire -and ($QuitPortrait -or $StatusView -or ($LookSweep -and (-not $TravelPress -or $SweepBefore)) -or $TalkKeeper -or ($HitKeeper -and -not $KeyPath))){ throw '-LeaveBonfire does not combine with -QuitPortrait, -StatusView, or what starts from the spot at the bonfire: -LookSweep without a travel or before one, -TalkKeeper, -HitKeeper without -KeyPath (T5b''s final review L5, its step review''s L1)' }
if($AttuneEach -and -not ((Test-Path -LiteralPath (Join-Path $buildDir 'test-tools.flag')) -and (Test-Path -LiteralPath (Join-Path $buildDir 'test-attune.txt')))){ throw '-AttuneEach needs test-tools.flag and test-attune.txt beside the module' }
if($AttuneEach -and $SpellsPerCatalyst){ throw '-AttuneEach and -SpellsPerCatalyst do not combine' }
$attuneCast=6+[int][math]::Ceiling((($ShotsMs | Measure-Object -Maximum).Maximum)/1000)+[int][math]::Ceiling($CastHoldMs/1000)+$CastEvery   # F11, shots, hold, spacing (its review's L3)
# I-0140 tranche 14: -CastPlan read before the launch: each k within -Casts, a hold only for the left button, at most one hold a
# cast, a key 1 to 254; its time (3 s a key, a hold's ms) added to the budget below.
$planKeys=@{};$planHold=@{};$planAfter=@{};$planMod=@{};$planButton=@{};$planStance=@{};$planUse=@{};$planLook=@{};$planSeconds=0
foreach($item in @($CastPlan -split ';' | Where-Object { $_ })){ $k=[int]($item -split ':')[0];$what=($item -split ':')[1]
    if($k -lt 1 -or $k -gt $Casts){ throw "-CastPlan: cast $k is not within -Casts $Casts" }
    if($what[0] -eq 'a'){ $vk=[int]$what.Substring(1); if($vk -lt 1 -or $vk -gt 254){ throw "-CastPlan: key $vk" }; if(-not $planAfter.ContainsKey($k)){ $planAfter[$k]=@() }; $planAfter[$k]+=$vk; $planSeconds+=3 }
    elseif($what[0] -eq 'l'){ $dx=[int]$what.Substring(1); if($dx -lt 1){ throw "-CastPlan: look $dx" }; if(-not $planLook.ContainsKey($k)){ $planLook[$k]=@() }; $planLook[$k]+=$dx; $planSeconds+=2 }   # I-0140 tranche 21: l<dx> a camera turn (Pilot-Game look, dx units, about 4,000 a turn (superseded: 1440 by i144-br4's ring, I-0144): LIVE-RUN-NOTES), after the cast's keys
    elseif($what[0] -eq 'm'){ $vk=[int]$what.Substring(1); if($vk -lt 1 -or $vk -gt 254){ throw "-CastPlan: key $vk" }; if($planMod.ContainsKey($k)){ throw "-CastPlan: two held keys for cast $k" }; $planMod[$k]=$vk }
    elseif($what[0] -eq 'u'){ $vk=[int]$what.Substring(1); if($vk -lt 1 -or $vk -gt 254){ throw "-CastPlan: key $vk" }; if($planUse.ContainsKey($k)){ throw "-CastPlan: two use keys for cast $k" }; $planUse[$k]=$vk }
    elseif($what[0] -eq 's'){ $ms=[int]$what.Substring(1); if($ms -lt 300 -or $ms -gt 3000){ throw "-CastPlan: stance $ms ms (300 to 3000)" }
        if($planStance.ContainsKey($k)){ throw "-CastPlan: two stances for cast $k" }; $planStance[$k]=$ms; $planSeconds+=[int][math]::Ceiling($ms/1000)+1 }
    elseif($what[0] -eq 'b'){ if($planButton.ContainsKey($k)){ throw "-CastPlan: two buttons for cast $k" }; $planButton[$k]=$(if($what -eq 'b1'){'right'}else{'left'}) }
    elseif($what[0] -eq 'k'){ $vk=[int]$what.Substring(1); if($vk -lt 1 -or $vk -gt 254){ throw "-CastPlan: key $vk" }; if(-not $planKeys.ContainsKey($k)){ $planKeys[$k]=@() }; $planKeys[$k]+=$vk; $planSeconds+=$(if($vk -eq 112){6}else{3}) }   # F1 may be pressed again (the final review's L3)
    else{ $ms=[int]$what.Substring(1); if($ms -lt 500 -or $ms -gt 5000){ throw "-CastPlan: hold $ms ms (500 to 5000)" }
        if($planHold.ContainsKey($k)){ throw "-CastPlan: two holds for cast $k" }; $planHold[$k]=$ms; $planSeconds+=[int][math]::Ceiling($ms/1000) } }
foreach($k in $planUse.Keys){ if($planStance.ContainsKey($k) -or $planHold.ContainsKey($k) -or $planButton.ContainsKey($k) -or $planMod.ContainsKey($k)){ throw "-CastPlan: cast $k is a key: no stance, hold, button or held key with it" } }   # tranche 17
foreach($k in $planStance.Keys){ if($planHold.ContainsKey($k) -or $planButton.ContainsKey($k)){ throw "-CastPlan: cast $k is a stance: no hold or button with it" } }   # tranche 17
if($planStance.Count -and ($CastHoldMs -or $Button -ne 'left')){ throw '-CastPlan: a stance takes neither -CastHoldMs nor -Button right' }   # its step review's L3
if($planUse.Count -and ($CastHoldMs -or $Button -ne 'left')){ throw '-CastPlan: a key cast takes neither -CastHoldMs nor -Button right' }   # its second step review's L5
foreach($k in $planHold.Keys){ $b=if($planButton.ContainsKey($k)){$planButton[$k]}else{$Button}; if($b -ne 'left'){ throw "-CastPlan: cast $k holds the left button only" } }
if($CastHoldMs -and @($planButton.Values | Where-Object { $_ -eq 'right' }).Count){ throw '-CastHoldMs holds the left button only: no b1 in -CastPlan with it' }   # tranche 16's step review L1
if($CastPlan -and -not $AttuneEach -and $Casts*($attuneCast-6)+$planSeconds+180 -gt $Seconds){ throw "-CastPlan: $Casts casts need about $($Casts*($attuneCast-6)+$planSeconds+180) s, more than -Seconds $Seconds" }   # its step review's L2 (tranche 14): without F11 too
if($AttuneEach -and $Casts*$attuneCast+$planSeconds+180 -gt $Seconds){ throw "-AttuneEach: $Casts casts need about $($Casts*$attuneCast+$planSeconds+180) s, more than -Seconds $Seconds" }   # its final review's L5 (about 15 s a cast at -CastEvery 6, i140-e76)
# A run already there stops here, before the trace job and any click (I-0141 tranche 23's reviews; Run-StartupTrace's own rule).
if(Test-Path -LiteralPath "$repo/evidence/I-0066/artifacts/$RunName"){ throw 'Run exists; never overwrite evidence' }
# I-0141 tranche 30 (the step review's M2, L2): bit 2048 needs reference-stencil in -EffectFlags; the planes an earlier run left beside the
# module are moved aside before this one (the module writes reference-stencil-<epoch>.pgm there; moved into the run's folder at its end).
# The second step review's L5: and reference-share-variant (the module refuses reference-stencil without it at Setup; a native run
# refuses 2048 below); L4: each earlier plane named (a failed move at an earlier run's end leaves them here).
if($CutsceneHoldVariants -and @(foreach($e in $CutsceneHoldVariants -split ' '){ [int](($e -split ':')[0]) -band 2048 }) -contains 2048 -and @(@('reference-stencil','reference-share-variant') | Where-Object { @($EffectFlags -split '[;,]') -notcontains $_ }).Count){ throw '-CutsceneHoldVariants: bit 2048 needs the effect flags reference-stencil and reference-share-variant' }
# The third step review: L1, the bits by mode checked here, once, before the game starts (the holds' $vlist relies on it);
# L7, an earlier run's planes kept, moved aside into stencil-leftovers-<time> beside the module, never deleted.
# The final review's L8: the masks once ($referenceBits, $nativeBits); reference-stencil beside
# cascade-observe or ffx-draw-observe refused here as well (the module refuses it at Setup, after the launch).
$referenceBits=8391267;$nativeBits=58717695   # Reference: 1, 2, 32, 64, 512, 2048 and I-0144 step 10's 8388608 (the lightmaps' baked ambient); native: 0 to 511 with 1024, 4096, 8192, 16384, 32768, 65536 and I-0144 tranche 1's 131072 (once the term is on, D-0308's default), 262144, 524288, 1048576 (rt-ao.flag's), 2097152 (rt-local-cast.flag's), 4194304 (rt-spec-horizon.flag's) and tranche 2's 16777216 (the baked-ambient witness), tranche 6's rest's 33554432 (DS3's composite fog in the traced fog's place)
if($CutsceneHoldVariants){ foreach($e in $CutsceneHoldVariants -split ' '){ $b=[int](($e -split ':')[0]); if($BootstrapMode -eq 'Reference'){ if(($b -band -bnot $referenceBits) -ne 0){ throw "-CutsceneHoldVariants: bits $b not a Reference run's (1, 2, 32, 64, 512, 2048, 8388608)" } } elseif(($b -band -bnot $nativeBits) -ne 0){ throw "-CutsceneHoldVariants: bits $b not a native run's (0 to 511, each alone or with 1024, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 16777216 and 33554432)" } } }
# The final review of I-0141 tranche 33 (L8): the holds' time budget checked before the launch, so a refused budget no longer leaves
# the game open until -Seconds ($vlist read by the holds below).
if($CutsceneHolds){ $hp=@($CutsceneHolds -split ' ');$hms=[int]$hp[0]
    if($hms -lt 500 -or $hms -gt 30000){throw "-CutsceneHolds: ms $hms outside 500..30000 (the module's bounds)"}
    if($CutsceneHoldShotMs+3000 -gt $hms){throw "-CutsceneHolds: ms $hms leaves no room for a shot at $CutsceneHoldShotMs ms (+3000 ms)"}
    if($CutsceneHoldVariants){ $vlist=@(foreach($e in $CutsceneHoldVariants -split ' '){ $b,$m=$e -split ':'; [pscustomobject]@{bits=[int]$b;ms=[int]$m} })   # the bits checked above (the step review's L1)
        $need=$CutsceneHoldShotMs+3000+(($vlist | Measure-Object ms -Sum).Sum)+1000*($vlist.Count+1)
        if($need -gt $hms){throw "-CutsceneHolds: ms $hms leaves no room for the variants (about $need ms)"} }
    foreach($t in $hp[1..($hp.Count-1)]){ if($t -like 'p*' -and [double]$t.Substring(1) -gt 100){throw "-CutsceneHolds: $t above p100"} } }
if($BootstrapMode -eq 'Reference' -and @($EffectFlags -split '[;,]') -contains 'reference-stencil' -and @(@('cascade-observe','ffx-draw-observe') | Where-Object { @($EffectFlags -split '[;,]') -contains $_ }).Count){ throw '-EffectFlags: reference-stencil refused beside cascade-observe or ffx-draw-observe (the same hooked entries)' }
$leftPlanes=@(Get-ChildItem -LiteralPath $buildDir -Filter 'reference-stencil-*.pgm' -ErrorAction SilentlyContinue)
if($leftPlanes.Count){ $aside=Join-Path $buildDir ('stencil-leftovers-'+(Get-Date -Format 'yyyyMMdd-HHmmss')); New-Item -ItemType Directory -Force -Path $aside | Out-Null
    foreach($left in $leftPlanes){ "an earlier run's stencil plane moved aside: $($left.Name) ($($left.LastWriteTime.ToString('s'))) to $aside"; Move-Item -LiteralPath $left.FullName -Destination $aside -Force } }
# D-0337: the borderless window placed on its screen before the swap chain (the native sizes it to the monitor it is on), as
# Invoke-StartCheck; another run's placement refused, this one's removed in the pilot's finally below.
$launchScreen=Join-Path $buildDir 'display-screen.txt'
if($borderlessNative){ if(Test-Path -LiteralPath $launchScreen){ throw "$launchScreen exists: another run's placement" }; Set-Content -LiteralPath $launchScreen -Value $env:DS3_PILOT_SCREEN -Encoding ascii }
$job=Start-Job -ScriptBlock { param($inv,$run,$s,$mode,$save,$hash,$extra)
    pwsh -NoProfile -File "$inv/Run-StartupTrace.ps1" -RunName $run -Seconds $s -SteamLaunch -BootstrapMode $mode -TestSave $save -TestSaveSha256 $hash @extra 2>&1 } -ArgumentList $d,$RunName,$Seconds,$BootstrapMode,$save,$hash,$extra
$o="$repo/evidence/I-0066/artifacts/$RunName";$trace="$o/startup.jsonl"
# D-0337's step review (M4): an input Pilot-Game refused or failed (no game window, another application in front) is said in the
# run's output, not dropped (Write-Host: P's callers do not take its output).
function P([string[]]$a){ $said=@(pwsh -NoProfile -File "$d/Pilot-Game.ps1" @a 2>&1); if($LASTEXITCODE){ Write-Host "input $($a -join ' ') failed (exit $LASTEXITCODE): $($said[-1])" } }
function Alive{ [bool](Get-Process DarkSoulsIII -ErrorAction SilentlyContinue) }
# -Video's recorder: 'q' on its input closes the file; killed after 20 s (the file then unreadable). Never throws: an error here
# once ended the script before Wait-Job, and the trace job, its restoration with it, died (i105-video-native-1).
$script:namedPath=''
$recorder=$null;$recorderReported=$false
function Stop-Recorder{ try{ if($script:recorder -and -not $script:recorder.HasExited){ try{ $script:recorder.StandardInput.Write('q');$script:recorder.StandardInput.Close() }catch{}
    if(-not $script:recorder.WaitForExit(20000)){ $script:recorder.Kill();[void]$script:recorder.WaitForExit(5000);'video killed: its file unreadable' }else{ "video stopped exit=$($script:recorder.ExitCode)" } }
    elseif($script:recorder -and -not $script:recorderReported){ "video had already ended exit=$($script:recorder.ExitCode)" }
    $script:recorderReported=$true }catch{ $script:recorderReported=$true;"video stop error: $_" }
    try{ if($script:audio){ $a=$script:audio;$script:audio=$null
        if(-not $a.HasExited){ try{ $a.StandardInput.WriteLine('q');$a.StandardInput.Close() }catch{} }
        $recorded=$false   # muxed only from a recorder that stopped by itself with exit 0 (a killed one leaves a header without its length)
        if(-not $a.WaitForExit(15000)){ $a.Kill();'audio killed: no muxed film' }else{ $recorded=$a.ExitCode -eq 0;"audio $($a.StandardOutput.ReadToEnd().Trim() -replace '\r?\n',' ') exit=$($a.ExitCode)" }
        $base=[IO.Path]::GetFileNameWithoutExtension($script:recFile);$ff=(Get-Command ffmpeg -ErrorAction SilentlyContinue).Source
        if($recorded -and $ff -and (Test-Path -LiteralPath "$o/$base.wav") -and (Test-Path -LiteralPath "$o/$script:recFile")){
            $m=[Diagnostics.Process]::Start([Diagnostics.ProcessStartInfo]@{FileName=$ff;Arguments="-hide_banner -loglevel error -y -i `"$o/$script:recFile`" -i `"$o/$base.wav`" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 192k `"$o/$base-sound.mp4`"";UseShellExecute=$false;CreateNoWindow=$true})
            [void]$m.WaitForExit(120000);"audio muxed exit=$($m.ExitCode) $base-sound.mp4" } } }catch{ "audio stop error: $_" } }
# The recorder (-Video's casts, -VideoTravel's warp): the game window's rectangle from a shot, ffmpeg's gdigrab into $file, bounded
# to $seconds; $v0 its start, from which the casts' video_ms count.
function Start-Recorder([string]$file,[int]$seconds){
    $info=pwsh -NoProfile -File "$d/Pilot-Game.ps1" -Action shot -Path "$o/video-start.png" | Select-Object -Last 1
    if("$info" -match 'rect=(-?\d+),(-?\d+),(-?\d+),(-?\d+)' -and [int]$Matches[3] -gt [int]$Matches[1]){ $L=[int]$Matches[1];$T=[int]$Matches[2];$W=([int]$Matches[3]-$L) -band -2;$H=([int]$Matches[4]-$T) -band -2
        # I-0113 tranche 26: a window as large as its screen (2560x1440 on the OLED) has its frame past the desktop, which gdigrab refuses: the rectangle kept inside the virtual desktop
        Add-Type -AssemblyName System.Windows.Forms;$vs=[System.Windows.Forms.SystemInformation]::VirtualScreen
        if($L -lt $vs.Left){$W-=$vs.Left-$L;$L=$vs.Left};if($T -lt $vs.Top){$H-=$vs.Top-$T;$T=$vs.Top};if($L+$W -gt $vs.Right){$W=$vs.Right-$L};if($T+$H -gt $vs.Bottom){$H=$vs.Bottom-$T};$W=$W -band -2;$H=$H -band -2
        $ff=(Get-Command ffmpeg -ErrorAction SilentlyContinue).Source
        if($W -le 0 -or $H -le 0){ "video: the window lies off the desktop ($L,$T)" }elseif(-not $ff){ 'video: no ffmpeg on the path' }else{
        $psi=[Diagnostics.ProcessStartInfo]::new($ff,"-hide_banner -loglevel error -y -f gdigrab -framerate $VideoFps -draw_mouse 0 -offset_x $L -offset_y $T -video_size ${W}x$H -i desktop -t $seconds $(if($VideoLossless){'-c:v libx264rgb -preset ultrafast -crf 0'}else{'-c:v libx264 -preset ultrafast -crf 16 -pix_fmt yuv420p'}) `"$o/$file`"")
        $psi.UseShellExecute=$false;$psi.CreateNoWindow=$true;$psi.RedirectStandardInput=$true   # D-0199: no window; 'q' on its input ends the file cleanly; -t bounds it if this script is killed (final review)
        # I-0140 tranche 24 (D-0299, the game's own clock): ffmpeg's report beside the film (<film>.ffmpeg.txt; its input line « start: »
        # is gdigrab's first frame in seconds since 1970, UTC) and the clock pair <film>.clock.json (the QPC in ms, which the module's
        # ffx_create rows carry, and UTC, read together), so Get-EffectFrames.py finds a module row's frame in the film.
        $psi.WorkingDirectory=$o;$psi.Environment['FFREPORT']="file=$([IO.Path]::GetFileNameWithoutExtension($file)).ffmpeg.txt:level=32"
        $script:recorder=[Diagnostics.Process]::Start($psi);$script:v0=Get-Date;$script:recFile=$file
        if($AudioRecorder){ $api=[Diagnostics.ProcessStartInfo]::new($AudioRecorder,"`"$o/$([IO.Path]::GetFileNameWithoutExtension($file)).wav`" $seconds")
            $api.UseShellExecute=$false;$api.CreateNoWindow=$true;$api.RedirectStandardInput=$true;$api.RedirectStandardOutput=$true
            $script:audio=[Diagnostics.Process]::Start($api) }
        # Its step review's L2 and L3: read after the audio starts, and never thrown (the recorder never throws, above).
        # tick_ms: GetTickCount64 beside the QPC, so a module row's tick goes on the film's clock (Read-I144CutFilm, the second step review's M2).
        try{ $tick=[Environment]::TickCount64;$qpc=1000.0*[Diagnostics.Stopwatch]::GetTimestamp()/[Diagnostics.Stopwatch]::Frequency;$utc=[DateTime]::UtcNow
            [ordered]@{qpc_ms=$qpc;tick_ms=$tick;utc=$utc.ToString('o');unix=($utc-[DateTime]::new(1970,1,1,0,0,0,[DateTimeKind]::Utc)).TotalSeconds;film=$file;offset_x=$L;offset_y=$T;width=$W;height=$H} | ConvertTo-Json | Set-Content -LiteralPath "$o/$([IO.Path]::GetFileNameWithoutExtension($file)).clock.json" -Encoding utf8 }catch{ "video clock: $_" }
        Start-Sleep 1;"video start $($script:v0.ToUniversalTime().ToString('o')) rect=$L,$T,${W}x$H $file" } }
    else{ "video: no window rectangle ($info)" } }
function Seen([string]$pattern){ (Test-Path -LiteralPath $trace) -and [bool](Select-String -LiteralPath $trace -Pattern $pattern -Quiet) }
try {
    . (Join-Path $PSScriptRoot 'AlphaCast-PilotA.ps1')   # D-0343 split: the pilot's first part (the title, the load, the menus, the casts, the views)
    . (Join-Path $PSScriptRoot 'AlphaCast-PilotB.ps1')   # D-0343 split: the pilot's second part (the walks, the keys, the teleports, the holds, the films, the close)
} catch { "pilot error: $_" } finally {   # review: a witness file left by an error would act in the next session
    Stop-Recorder
    if($borderlessNative){ try{ Remove-Item -LiteralPath $launchScreen -ErrorAction Stop }catch{ "display-screen.txt not removed: $launchScreen ($_)" } }
    # I-0113 tranche 18 step review (M1, L2, L3): the witness files are removed from the build folder the run used as well as the
    # default one, never throwing (the trace job's restoration below must still be awaited); hide-texture.txt only if this run wrote it.
    $folders=@(Join-Path $repo 'evidence/I-0066/artifacts/game-bootstrap-build');if($BuildFolder){$folders+=$BuildFolder}
    $lefts=@(foreach($folder in $folders){ [IO.Path]::Combine($folder,'witness-flag.txt'); [IO.Path]::Combine($folder,'witness-teleport.txt'); [IO.Path]::Combine($folder,'witness-cutscene.txt'); [IO.Path]::Combine($folder,'witness-cutscene-holds.txt'); [IO.Path]::Combine($folder,'witness-cutscene-shot.txt'); [IO.Path]::Combine($folder,'witness-variant.txt') });if($script:namedPath){$lefts+=$script:namedPath};if($StatusBlurToggle -and $script:hardPath){$lefts+=$script:hardPath}   # Combine: no drive check that could throw here
    foreach($left in $lefts){ try{ if(Test-Path -LiteralPath $left){ Remove-Item -LiteralPath $left -Force -ErrorAction Stop } }catch{ "witness file not removed: $left ($_)" } } }
Wait-Job $job -Timeout ($Seconds+240) | Out-Null
while($job.State -eq 'Running'){ 'trace job still running: waiting for its restoration'; Wait-Job $job -Timeout 60 | Out-Null }
Receive-Job $job | Select-Object -Last 6
# I-0141 tranche 30: the stencil planes the module wrote (reference-stencil.flag) into the run's folder; never throws.
try{ $planes=@(Get-ChildItem -LiteralPath $buildDir -Filter 'reference-stencil-*.pgm' -ErrorAction SilentlyContinue)
    if($planes.Count -and (Test-Path -LiteralPath $o)){ $to=Join-Path $o 'stencil';New-Item -ItemType Directory -Force -Path $to | Out-Null;$planes | Move-Item -Destination $to -Force;"stencil planes: $($planes.Count) moved to $to" } }catch{ "stencil planes not moved: $_" }
# D-0284 (the tour's runs as references): this run's parameters beside its journal, the defaults used included (`bound` lists those
# given), UTF-8 without a byte-order mark (pwsh 7); the module's hash is baseline.json's module_sha256 (Run-StartupTrace). Written
# at the end (the run folder is Run-StartupTrace's), so a run killed before it has none; never throws.
try{ if(Test-Path -LiteralPath $o){ $all=[ordered]@{bound=@($PSBoundParameters.Keys)}
    foreach($k in $MyInvocation.MyCommand.Parameters.Keys){ $v=Get-Variable -Name $k -ValueOnly -Scope Script -ErrorAction SilentlyContinue
        if($null -ne $v){ $all[$k]=$(if($v -is [System.Management.Automation.SwitchParameter]){[bool]$v}else{$v}) } }
    $all | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath "$o/alphacast-args.json" -Encoding utf8NoBOM } }catch{}
$restoration="$o/restoration.json"
if(Test-Path -LiteralPath $restoration){ "restoration ok: $((Get-Content -LiteralPath $restoration -Raw | ConvertFrom-Json).ok)" }else{ 'restoration.json missing: run Restore-StartupTrace.ps1 on the baseline' }
