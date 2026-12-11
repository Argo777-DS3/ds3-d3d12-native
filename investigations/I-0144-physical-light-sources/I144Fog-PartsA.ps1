# D-0343 split: Run-I144Fog.ps1's the first parts' plans, dot-sourced in its scope (2026-12-07): its parameters, variables and state are the runner's; never run alone.
    if($Part -eq 'check'){
        foreach($place in 'firelink','road'){
            & $add $place 'nocontrast' 'Native' @('no-rt-fog','fog-no-contrast') $false
            & $add $place 'ident' 'Native' @('rt-fog-identity','rt-fog-albedo-free') $false
            & $add $place 'fog' 'Native' @() $false } }
    if($Part -eq 'rr'){
        & $add 'firelink' 'nocontrast-dlss' 'Native' @('no-rt-fog','fog-no-contrast','dlss-quality') $false
        & $add 'firelink' 'ident-dlss' 'Native' @('rt-fog-identity','rt-fog-albedo-free','dlss-quality') $false
        & $add 'firelink' 'fog-dlss' 'Native' @('dlss-quality') $false }
    if($Part -eq 'witness'){
        if(-not $MainBuild){ throw "-MainBuild (a build folder of main) is needed for the witness part" }
        if(-not $DryRun -and -not (Test-Path -LiteralPath (Join-Path $MainBuild 'game_bootstrap.dll'))){ throw "-MainBuild $MainBuild holds no game_bootstrap.dll" }
        foreach($place in 'firelink','road'){
            & $add $place 'main' 'Native' @() $false $MainBuild
            & $add $place 'nofog' 'Native' @('no-rt-fog') $false
            & $add $place 'fog' 'Native' @() $false } }
    if($Part -eq 'sheets'){
        # the back view (the open sky, the sun's side) at the two open places alone; the sun's view where shafts are expected
        foreach($place in 'road','irithyll','firelink','cathedral','farron'){
            foreach($back in $(if($place -in 'road','irithyll'){ $false,$true }else{ ,$false })){
                & $add $place 'orig' 'Reference' @() $back
                & $add $place 'nat' 'Native' @('no-rt-fog') $back
                & $add $place 'fog' 'Native' @() $back
                & $add $place 'fogu' 'Native' @('rt-fog-uniform') $back
                if(($place -eq 'irithyll' -and $back) -or $place -eq 'cathedral'){ & $add $place 'fogv3' 'Native' @('rt-fog-view-3') $back } } } }
    if($Part -eq 'd35d'){   # 12.1, Farron's doorway: d35's default arms alone (d36), for a build whose change leaves D-0320's arms (sky: no-rt-fog-place) as they were
        foreach($place in 'road','irithyll','firelink','cathedral','farron'){
            foreach($back in $(if($place -in 'road','irithyll'){ $false,$true }else{ ,$false })){ & $add $place 'd36' 'Native' @() $back } } }
    if($Part -eq 'd35'){   # 12.1 step 3 (the final review's M2): the sheets' places (5a's views, their originals i144-f5b-*-orig) under D-0335 and D-0336's default (d36) and D-0320's
        # reference (sky: no-rt-fog-place, no-rt-fog-local), the same build
        foreach($place in 'road','irithyll','firelink','cathedral','farron'){
            foreach($back in $(if($place -in 'road','irithyll'){ $false,$true }else{ ,$false })){
                & $add $place 'd36' 'Native' @() $back
                & $add $place 'sky' 'Native' @('no-rt-fog-place','no-rt-fog-local') $back } } }
    if($Part -eq 'level'){   # 12.1, the level-only arm: d35's seven views, the default (d36) and the place's reference setting the level alone (lvl: rt-fog-place-level), the same build
        foreach($place in 'road','irithyll','firelink','cathedral','farron'){
            foreach($back in $(if($place -in 'road','irithyll'){ $false,$true }else{ ,$false })){
                & $add $place 'd36' 'Native' @() $back
                & $add $place 'lvl' 'Native' @('rt-fog-place-level') $back } } }
    if($Part -eq 'pan'){   # 12.1 (Farron's final review's M4: the weighted place in motion): a pan of two 5 s holds of the camera key L from d35's views, filmed (keys.mp4, then a 10 s hold),
        # the original (orig), the default (d36) and the level-only arm (lvl), the same keys
        foreach($place in 'farron','cathedral','firelink'){
            & $add $place 'orig' 'Reference' @() $false '' 10 '' 'L5000,L5000'
            & $add $place 'd36' 'Native' @() $false '' 10 '' 'L5000,L5000'
            & $add $place 'lvl' 'Native' @('rt-fog-place-level') $false '' 10 '' 'L5000,L5000' } }
    if($Part -eq 'lavaviews'){   # 12.1's lava, its second try (i144-lv0: c0000_0006 black in both modes, INFERRED outside the loaded block): no teleport;
        # m38's three bonfires with lava near (the Old King's Antechamber, the Demon Ruins, the Old Demon King), natively, the camera turned
        # round in twelve steps of 120 (Pilot-Game turns in 20-unit chunks: 1440 units moved; a turn OBSERVED once by i144-br4's ring: six looks of 240 brought step 14 back to step 8's view), two seconds a step
        # (sweep-<i>-<s>.png): which view holds lava. A run whose look inputs failed (the window not in front) is refused (the fourth step review's M2).
        foreach($place in 'smouldering','demonruins','oldking'){ & $add $place 'views' 'Native' @() $false '' 10 '12,120,2' } }
    if($Part -eq 'noeclipse'){   # 12.1 step 4, the sky before the eclipse (D-0181's second state): Thomas's Argo save (2026-11-28, before Vordt, no
        # eclipse; Run-I144Step10's grassargo: Load Game's first row, the copy's notice closed by -TitleSteps c:648,455;k:69, Argo loaded in
        # Vordt's courtyard, the High Wall's open air), no teleport (the original died on grassargo's held one), the camera turned once round in
        # twelve steps (sweep-<i>-<s>.png), natively then in the original.
        foreach($m in @(@{tag='nat';mode='Native'},@{tag='orig';mode='Reference'})){
            $script:plan+=@{run="$Prefix-argo-highwall-$($m.tag)";place='argo';build='';args=@{BootstrapMode=$m.mode;EffectFlags='test-freeze-ai'
                SaveCopy="$backups\thomas-argo-testanim-20261128-1400\DS30000.sl2";SaveCopySha256='81C7AD500F7191E1BEBAAD0B9E6372C77C4F2CE38131DA3DDB4BCD6FB23B4FB9'
                TitleSteps='c:648,455;k:69';LookSweep='12,120,2';Casts=0;Seconds=300;HoldSeconds=10;HoldShotEvery=10;Borderless=$true}} } }
    if($Part -eq 'lava'){   # 12.1 step 3's left (ROADMAP: the emissive surfaces as sources, the lava; STUDY 2.6: a large emitter the GI's rays may already carry):
        # The first try (i144-lv0): no bonfire view holds the lava, and m38_00's player start c0000_0006 (171.431 -366.758 -827.012)
        # drew none either. Every arm: the player held 200 s at its point, then a turn in six steps of 250 units (about one turn), three shots
        # a step (after-<i>-<s>.png); the run loop checks the teleport row (placed at its point). The module journals no position while it
        # holds the player, so a death in the hold (i144-lv0: both modes) is not seen there: Make-I144LavaSheet (place 'demonruins', arm
        # 'lava7', 'lava14' or 'lavaroom') reads only runs a person marked as seen alive.
        # Third try (2026-12-05, the census of the game's files, tranche-6/census): the game's only lava surfaces are two planes of
        # m38_00 (M[FlowVertexOffset]_em, its MTD's description « Lava », GXFT_Emissive, an EmissiveMap slot; m38_00_magma_01_e), m001580
        # at 254.8 -353.6 -863.7 (31 m from the Demon Ruins' bonfire horizontally, 22 m below it) and m001581 (86 m from the Antechamber's). From the Demon
        # Ruins' save (its bonfire at 228.66 -331.16 -881.04), the player placed at one of the MSB's two invasion points beside m001580 (an
        # invasion point is a player's spawn on a floor): '7' (212.38 -346.22 -873.83, 7.4 m above the lava, 20 m west of its bounding box) and '14'
        # (239.71 -339.31 -838.21, 14.3 m above, 12 m north of that box), 23 and 45 m from the bonfire, inside the block it loads (c0000_0006,
        # 74 m from any lava, drew nothing). The arms on '7': the free lights cut, the hits' emission x4. -Only <prefix>-demonruins-lava7 first.
        $turn='6,250,3'
        foreach($pt in @(@{tag='lava7';at='212.380 -346.220 -873.830 200'},@{tag='lava14';at='239.710 -339.310 -838.210 200'})){
            & $add 'demonruins' $pt.tag 'Native' @('chr-positions') $false '' 10 '' '' $pt.at $turn
            & $add 'demonruins' "$($pt.tag)-orig" 'Reference' @('chr-positions') $false '' 10 '' '' $pt.at $turn }
        & $add 'demonruins' 'lava7-free' 'Native' @('rt-no-light-free','chr-positions') $false '' 10 '' '' '212.380 -346.220 -873.830 200' $turn
        & $add 'demonruins' 'lava7-emis4' 'Native' @('rt-emissive-x4','chr-positions') $false '' 10 '' '' '212.380 -346.220 -873.830 200' $turn
        # i144-lv2 (17:01): at '14' natively the floor's hollows glow cyan where the original's are dark: the traced reflections, then the water's, cut.
        & $add 'demonruins' 'lava14-noreflect' 'Native' @('no-rt-reflect','chr-positions') $false '' 10 '' '' '239.710 -339.310 -838.210 200' $turn
        & $add 'demonruins' 'lava14-nowater' 'Native' @('no-water-reflection','chr-positions') $false '' 10 '' '' '239.710 -339.310 -838.210 200' $turn
        # i144-lv2: neither invasion point looks onto the lava ('7' a root tunnel ending on an orange-lit arch, '14' a hall above it). 'room': a fire
        # demon's spot (c2110_0016, 251.95 -346.91 -857.00), 7.3 m from m001580's centre horizontally and 6.7 m above it (the MSB's walkways round the lava).
        foreach($m in @(@{tag='lavaroom';mode='Native'},@{tag='lavaroom-orig';mode='Reference'})){
            & $add 'demonruins' $m.tag $m.mode @('chr-positions') $false '' 10 '' '' '251.950 -346.910 -857.000 200' $turn } }
    if($Part -eq 'lava81'){   # 12.1 suite 11, the lava's fourth try: the plans' geometry and the views onto them from the game's files (evidence/I-0144/artifacts/s11-lava/, a Sonnet worker,
        # Find-LavaViews: the map pieces alone as occluders, the lava sampled every 2 m): m001580 (the Demon Ruins') is buried in its rocks, no floor within 40 m sees
        # more than 8 % of it; m001581 (x 84 to 117, z -870 to -828, y -367.27; 91 m from the Old King's Antechamber's bonfire) is seen from surfaces above it:
        # '81a' 112 -356.19 -856 (11.1 m above, 53 % of its samples), '81b' 108 -360.12 -840 (7.2 m above, 52 %); render meshes' tops with 2.2 m free above, not collision: a floor
        # not yet confirmed (a ledge's underside or a mesh without collision drops the player into the lava, unseen by the run's checks: a person marks the runs seen alive).
        # Reached by a teleport from the Antechamber's save (place 'smouldering'; i144-lv0's c0000_0006, 66 m from these and 54 m from m001581's box, drew nothing in
        # both modes: the original run at the first point tells a block not loaded from a native gap).
        # The turn of the lava part (six steps of 250, three shots a step), the hold 200 s. Arms at '81a': the original, the native, the hits' emission x4 (the
        # lava's light through the GI's rays), the free lights cut (the light DS3 placed round it); at '81b' the original and the native. -Only <prefix>-smouldering-81a-orig first.
        $turn='6,250,3';$a='112.000 -356.190 -856.000 200';$b='108.000 -360.120 -840.000 200'
        & $add 'smouldering' '81a-orig' 'Reference' @('chr-positions') $false '' 10 '' '' $a $turn
        & $add 'smouldering' '81a' 'Native' @('chr-positions') $false '' 10 '' '' $a $turn
        & $add 'smouldering' '81a-emis4' 'Native' @('rt-emissive-x4','chr-positions') $false '' 10 '' '' $a $turn
        & $add 'smouldering' '81a-free' 'Native' @('rt-no-light-free','chr-positions') $false '' 10 '' '' $a $turn
        & $add 'smouldering' '81b-orig' 'Reference' @('chr-positions') $false '' 10 '' '' $b $turn
        & $add 'smouldering' '81b' 'Native' @('chr-positions') $false '' 10 '' '' $b $turn }
    if($Part -eq 'lava82'){   # 12.1 suite 11, the lava's fifth try: lava81's points and turn with the camera looked down (-LookSweepAfter's fourth field, 200 units down on the
        # first turn, kept): i144-lv3 turned level and saw no lava at 81a (a stone corridor) or 81b (a rubble floor among roots), the original included; the plan 7 to 11 m below.
        # The original and the native at each point; -Only <prefix>-smouldering-82b-orig first (81b's floor among the roots, the likelier view).
        $turn='6,250,3,200';$a='112.000 -356.190 -856.000 200';$b='108.000 -360.120 -840.000 200'
        & $add 'smouldering' '82b-orig' 'Reference' @('chr-positions') $false '' 10 '' '' $b $turn
        & $add 'smouldering' '82b' 'Native' @('chr-positions') $false '' 10 '' '' $b $turn
        & $add 'smouldering' '82a-orig' 'Reference' @('chr-positions') $false '' 10 '' '' $a $turn
        & $add 'smouldering' '82a' 'Native' @('chr-positions') $false '' 10 '' '' $a $turn }
    if($Part -eq 'lava83'){   # 12.1 suite 12, the lava's look (RESULT-13's i144-lv4: natively darker, redder, black patches and ring bubbles): 82a's point, one
        # step of 250 then 200 units down (lv4's turn 1, the lava filling the lower view), held 60 s with a shot every 10 s. 'gb': world-pictures and
        # gbuffer-pictures (GB0 to GB5, the glow's S, the HDR and the presented picture every 300th world frame, 16 at most: the lava's terms apart);
        # 'free': the free lights cut; 'emis4': the hits' emission x4 (the lava itself has no ray material: its hits are misses, rt_reflect's RT_MET_UNREAD);
        # 'orig': the original, the same turn and hold. The fix's arm is part lava83fix (its own -Build).
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200'
        & $add 'smouldering' '83a-orig' 'Reference' @('chr-positions') $false '' 60 '' '' $a $turn
        & $add 'smouldering' '83a-gb' 'Native' @('chr-positions','world-pictures','gbuffer-pictures') $false '' 60 '' '' $a $turn
        & $add 'smouldering' '83a-free' 'Native' @('chr-positions','rt-no-light-free') $false '' 60 '' '' $a $turn
        & $add 'smouldering' '83a-emis4' 'Native' @('chr-positions','rt-emissive-x4') $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava83fix'){   # 12.1 suite 12, the lava's ray material (FlowmapVertexOffset_em, -Build the fix's build): lava83's 'gb' arm with rt-view
        # (its witness native_rt_flow_shape: the shape caught or why not, its parameters).
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200'
        & $add 'smouldering' '83a-fix' 'Native' @('chr-positions','world-pictures','gbuffer-pictures','rt-view') $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava84'){   # 12.1 suite 12 (RESULT-14, i144-lv5: the lava's ray material on the fix's build moved neither the lava's screen nor
        # the hair; the native lava is GB5 and little light on its albedo): which light its albedo misses, each arm with the G-buffer pictures,
        # -Build the fix's build. '84a': that build's default (the reference of the others, one build); 'x4': the local lights x4; 'nocover':
        # the cover's fills and GB4 out (no-rt-cover-light, D-0262's frame); 'nolocal': the five named families of local lights cut (sources,
        # windows, fills, at-emitter, free; the effects' own lights and the bank lights of no family stay); 'emis16': the hits' emission x16 (the lava's emission now
        # read: does its light reach the character). The original is lava83's.
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200';$pics=@('chr-positions','world-pictures','gbuffer-pictures')
        & $add 'smouldering' '84a' 'Native' $pics $false '' 60 '' '' $a $turn
        & $add 'smouldering' '84a-x4' 'Native' ($pics+@('rt-local-x4')) $false '' 60 '' '' $a $turn
        & $add 'smouldering' '84a-nocover' 'Native' ($pics+@('no-rt-cover-light')) $false '' 60 '' '' $a $turn
        & $add 'smouldering' '84a-nolocal' 'Native' ($pics+@('rt-no-light-source','rt-no-light-window','rt-no-light-fill','rt-no-light-at-emitter','rt-no-light-free')) $false '' 60 '' '' $a $turn
        & $add 'smouldering' '84a-emis16' 'Native' ($pics+@('rt-emissive-x16')) $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava85'){   # 12.1 suite 12 (RESULT-14, i144-lv6: no traced light the arms cut or raised lights the lava's albedo; the baked cubes and
        # the view's hemispheres dim): -Build the suite's build. '85a': its default; 'noall': no-rt-local-all (the local lights' casters back to the
        # original's, D-0318's comparison: do the surfaces D-0318 made casters hide the lava's lights?); 'orig': the original, the same turn and hold.
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200';$pics=@('chr-positions','world-pictures','gbuffer-pictures')
        & $add 'smouldering' '85a-orig' 'Reference' @('chr-positions') $false '' 60 '' '' $a $turn
        & $add 'smouldering' '85a' 'Native' $pics $false '' 60 '' '' $a $turn
        & $add 'smouldering' '85a-noall' 'Native' ($pics+@('no-rt-local-all')) $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava86'){   # 12.1 suite 12 (RESULT-14, i144-lv7: natively GB4 is 0 on the lava and the stone, red and faint on the character alone):
        # light-observe.flag on both sides at lava85's turn and hold: each model's light and fog keys and its key a's instance SH rows,
        # the original's banks' (reference_model_light_key) against the native's (native_model_light_key); the native with its G-buffer.
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200'
        & $add 'smouldering' '86a-orig' 'Reference' @('chr-positions','light-observe') $false '' 60 '' '' $a $turn
        & $add 'smouldering' '86a' 'Native' @('chr-positions','world-pictures','gbuffer-pictures','light-observe') $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava87'){   # 12.1 suite 12 (RESULT-14, i144-lv8: the key {area, -1}'s rows 0.25 in the original, 0 natively): -Build the fix's build.
        # '87a' the lava with its G-buffer and light-observe.flag (the rows, GB4, the picture); 'f-orig' and 'f' Firelink's start, light-observe.flag
        # on both sides: every {area, -1} key there (the Handmaid's chair's {m40, -1}, I-0113 gap 2) against the original's rows (D-0161).
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200'
        & $add 'smouldering' '87a' 'Native' @('chr-positions','world-pictures','gbuffer-pictures','light-observe') $false '' 60 '' '' $a $turn
        & $add 'firelink' '87f-orig' 'Reference' @('light-observe') $false '' 60
        & $add 'firelink' '87f' 'Native' @('world-pictures','gbuffer-pictures','light-observe') $false '' 60 }
    if($Part -eq 'lava88'){   # 12.1 suite 12 (RESULT-14, i144-lv9: the lava's instance rows 0 on both sides, its GB4 0, GB5 masked by TEXCOORD2):
        # the effects' share of the lava's look on each side: the original without its effect draws (reference-no-ffx-draw.flag), the
        # native without its own (no-ffx-draw.flag), at lava85's turn and hold.
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200'
        & $add 'smouldering' '88a-orig-noffx' 'Reference' @('chr-positions','reference-no-ffx-draw') $false '' 60 '' '' $a $turn
        & $add 'smouldering' '88a-noffx' 'Native' @('chr-positions','world-pictures','no-ffx-draw') $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava89'){   # 12.1 suite 12 (RESULT-14, i144-lv10: the original keeps its even orange without its effect draws, so the effects
        # are not the term; its lava is the albedo lit near full, natively unlit; no local light the arms cut moved the native lava, a
        # free bank light of reach 20 and strength 6 standing 29 m from the camera): the local lights unshadowed ('unshadowed',
        # rt-local-all-unshadowed: DS3's point lights cast no shadow) and x4 ('x4', rt-local-x4: lava84's arm stood elsewhere), at lava85's
        # turn and hold, with the G-buffer pictures.
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200';$pics=@('chr-positions','world-pictures','gbuffer-pictures')
        # The 'unshadowed' arm is gone: Run-StartupTrace refuses rt-local-all-unshadowed (retired 2026-11-29), i144-lv11 ran 'x4' alone.
        & $add 'smouldering' '89a-x4' 'Native' ($pics+@('rt-local-x4')) $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava90'){   # 12.1 suite 12 (RESULT-14, STATIC: the lava's GB3.w is 0, its set the key {138000000, -1}'s class defaults, a
        # white sun of strength 1 at 45 degrees, which no other set of the view has; DDirLightShadowed1 multiplies it by the mask's w, 0 at
        # the lava natively (the traced sun blocked): whether the original's sun casters (rt-sun-masked, the test tool giving back the
        # earlier default) leave that sun on the lava, against the default in the same build, at lava85's turn and hold.
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200';$pics=@('chr-positions','world-pictures','gbuffer-pictures')
        & $add 'smouldering' '90a' 'Native' $pics $false '' 60 '' '' $a $turn
        & $add 'smouldering' '90a-masked' 'Native' ($pics+@('rt-sun-masked')) $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava91'){   # 12.1 suite 12 (RESULT-14, i144-lv12): -Build the rule's build. The view whose own sun is off keeps the original's
        # sun casters (rt-sun-off-masked, a test tool until Thomas answers): '91a' the lava under it (expected 90a-masked's picture, its
        # native_sun_off_casters row true); '91f' and '91f-off' Firelink's start, a view with its sun (D-0161: the rule must not move it; the
        # row false, the pictures equal within the frame's noise).
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200';$pics=@('chr-positions','world-pictures','gbuffer-pictures')
        & $add 'smouldering' '91a' 'Native' ($pics+@('rt-sun-off-masked')) $false '' 60 '' '' $a $turn
        & $add 'firelink' '91f' 'Native' @('world-pictures') $false '' 60
        & $add 'firelink' '91f-off' 'Native' @('world-pictures','rt-sun-off-masked') $false '' 60 }
    if($Part -eq 'lava97'){   # 12.1 GB1.z (RESULT-15), the rule as the default: -Build the default's build. '97a' the lava by default (expected 95a's
        # lit crust), '97a-back' under no-rt-sun-builtin (the way back: expected 94a-def's dull lava); the chair's witness runs apart
        # through Run-I113Chair.ps1 (no flag: the rule by default, expected g1's 46.6).
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200';$pics=@('chr-positions','world-pictures','gbuffer-pictures','light-observe')
        & $add 'smouldering' '97a' 'Native' $pics $false '' 60 '' '' $a $turn
        & $add 'smouldering' '97a-back' 'Native' ($pics+@('no-rt-sun-builtin')) $false '' 60 '' '' $a $turn }
    if($Part -eq 'lava97cost'){   # 12.1 GB1.z: the built-in pixels' traversal cost (RESULT-14's L8, before any promotion), a measure (the PC
        # entirely free): the RtSun zone by default and under the way back, the lava's view, 70 s held.
        $turn='1,250,3,200';$a='112.000 -356.190 -856.000 200'
        & $add 'smouldering' '97m' 'Native' @('rt-gpu-measure') $false '' 70 '' '' $a $turn
        & $add 'smouldering' '97m-back' 'Native' @('rt-gpu-measure','no-rt-sun-builtin') $false '' 70 '' '' $a $turn
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    if($Part -eq 'haze98'){   # 12.1 (RESULT-16): the Road's start, the square of lit haze beside the bonfire (RESULT-15, run i144-g2's
        # step 10, both native arms, not the original): census96's ring of twelve steps of 120; the default, then without the local lights in
        # the medium (no-rt-fog-local) and without the mist (no-rt-fog-mist: the Road's banks); light-observe on the default (the bonfire's light row).
        $ring='12,120,2'
        & $add 'road' '98d' 'Native' @('light-observe') $false '' 40 $ring
        & $add 'road' '98nl' 'Native' @('no-rt-fog-local') $false '' 40 $ring
        & $add 'road' '98nm' 'Native' @('no-rt-fog-mist') $false '' 40 $ring }
    if($Part -eq 'haze99'){   # 12.1 (RESULT-16): the banks' roof rule with a soft edge (rt-fog-roof-soft, -Build a build that names it) at the Road's start, census96's ring;
        # the default and the soft edge alternated twice (the banks drift with the game's clock: a launch's pair is the noise's measure).
        $ring='12,120,2'
        foreach($k in 1,2){ & $add 'road' "99d$k" 'Native' @() $false '' 40 $ring
            & $add 'road' "99s$k" 'Native' @('rt-fog-roof-soft') $false '' 40 $ring } }
    if($Part -eq 'haze100'){   # 12.1 (RESULT-16's diagnosis, -Build a build that names rt-fog-roof-off): at the Road's start, census96's ring, the default, the banks without their roof rule
        # (rt-fog-roof-off: the square's box shape the rule's if the haze spreads under the canopy) and the fog's light volume's views 3 (the sun's mean x 4) and 4 (the ambient's mean).
        $ring='12,120,2'
        & $add 'road' '100d' 'Native' @() $false '' 40 $ring
        & $add 'road' '100o' 'Native' @('rt-fog-roof-off') $false '' 40 $ring
        & $add 'road' '100v3' 'Native' @('rt-fog-view-3') $false '' 40 $ring
        & $add 'road' '100v4' 'Native' @('rt-fog-view-4') $false '' 40 $ring }
    if($Part -eq 'haze101'){   # 12.1 (RESULT-16's diagnosis, -Build a build that names rt-fog-no-wisps): at the Road's start, census96's ring, the default and the banks' layer
        # without its wisps (rt-fog-no-wisps: the square the wisps' if it goes).
        $ring='12,120,2'
        & $add 'road' '101d' 'Native' @() $false '' 40 $ring
        & $add 'road' '101w' 'Native' @('rt-fog-no-wisps') $false '' 40 $ring }
    if($Part -eq 'haze102'){   # 12.1 (RESULT-16, -Build a build that names rt-fog-wisps-soft): at the Road's start, census96's ring, the default, the soft wisps and none (Thomas's sheet)
        $ring='12,120,2'
        & $add 'road' '102d' 'Native' @() $false '' 40 $ring
        & $add 'road' '102s' 'Native' @('rt-fog-wisps-soft') $false '' 40 $ring
        & $add 'road' '102w' 'Native' @('rt-fog-no-wisps') $false '' 40 $ring }
    if($Part -eq 'haze103'){   # 12.1 (RESULT-16's diagnosis, -Build a build that names rt-fog-sun-cards-opaque): at the Road's start, census96's ring, the default and the fog's sun
        # stopped by the alpha-tested cards (the leaves: the square the sun's through them if it breaks up)
        $ring='12,120,2'
        & $add 'road' '103d' 'Native' @() $false '' 40 $ring
        & $add 'road' '103c' 'Native' @('rt-fog-sun-cards-opaque') $false '' 40 $ring }
    if($Part -eq 'haze104'){   # 12.1 (RESULT-16, -Build a build that names rt-fog-sun-cards-opaque): Farron Keep's start, census96's ring, the original, the default and the
        # fog's sun stopped by the cards (the candidate's check beside the Road's, i144-h7)
        $ring='12,120,2'
        & $add 'farron' '104o' 'Reference' @() $false '' 40 $ring
        & $add 'farron' '104d' 'Native' @() $false '' 40 $ring
        & $add 'farron' '104c' 'Native' @('rt-fog-sun-cards-opaque') $false '' 40 $ring }
    if($Part -eq 'road105'){   # 12.1 (RESULT-17): the Road darker than the original (ROADMAP 12.1 step 4's -17, a surfaces' gap): at the Road's start, census96's ring,
        # the original, the default, the original's sun casters and GB1.z in play (rt-sun-masked: D-0316's rule's share), the sun through every card (rt-sun-skip-alpha:
        # the leaves' share) and without the sun (no-sun: what the rest of the light gives)
        $ring='12,120,2'
        & $add 'road' '105o' 'Reference' @() $false '' 40 $ring
        & $add 'road' '105d' 'Native' @() $false '' 40 $ring
        & $add 'road' '105m' 'Native' @('rt-sun-masked') $false '' 40 $ring
        & $add 'road' '105a' 'Native' @('rt-sun-skip-alpha') $false '' 40 $ring
        & $add 'road' '105s' 'Native' @('no-sun') $false '' 40 $ring }
    if($Part -eq 'road107'){   # 12.1 (RESULT-17, after i144-r1: rt-sun-masked gives the Road back): the models D-0316's rule adds to the sun's casters at the Road's
        # start (rt-sun-added-names: one native_sun_added_model row a model), census96's ring, the picture the default's
        & $add 'road' '107n' 'Native' @('rt-sun-added-names') $false '' 40 '12,120,2' }
    if($Part -eq 'road108'){   # 12.1 (RESULT-17, after i144-r2's names): which of the models D-0316's rule adds shades the Road, census96's ring; each arm a copy of
        # -Build (its sibling build-<x>-skip<k>, the same module) holding rt-sun-added-skip.txt, one model-name prefix: the high pieces (m33_00_00_00_9),
        # the trees (m33_00_00_00_331), the ground and cliffs (m33_00_00_00_003), the High Wall's side (m31_); rt-sun-added-names beside it (the skipped rows)
        $ring='12,120,2'
        foreach($k in 'skip9','skip331','skip003','skipm31'){ & $add 'road' "108$k" 'Native' @('rt-sun-added-names','rt-sun-added-skip') $false "$Build-$k" 40 $ring } }
    if($Part -eq 'roadpeak109'){   # 12.1 (RESULT-17): road105's 105a was void (rt_shadow.hlsl: the foliage pass, D-0318's default, answers before rt-sun-skip-alpha's
        # bit is read): the sun through every alpha-tested card with the foliage pass off (the trees' crowns against their trunks), at the Road; and the Peak
        # without the mist (no-rt-fog-mist: the veil the mist's or DS3's own fog), census96's ring
        $ring='12,120,2'
        & $add 'road' '109l' 'Native' @('rt-sun-skip-alpha','no-rt-sun-foliage') $false '' 40 $ring
        & $add 'peak' '109m' 'Native' @('no-rt-fog-mist') $false '' 40 $ring }
    if($Part -eq 'peak106'){   # 12.1 (RESULT-17): Archdragon Peak whiter than the original (RESULT-15's i144-g2): at the Peak's start, census96's ring, the original,
        # the default, the sun as authored (no-rt-sun-zones: D-0329's turn's share) and without the traced fog (no-rt-fog: the veil's share)
        $ring='12,120,2'
        & $add 'peak' '106o' 'Reference' @() $false '' 40 $ring
        & $add 'peak' '106d' 'Native' @() $false '' 40 $ring
        & $add 'peak' '106z' 'Native' @('no-rt-sun-zones') $false '' 40 $ring
        & $add 'peak' '106f' 'Native' @('no-rt-fog') $false '' 40 $ring }
    if($Part -eq 'haze104c'){   # haze104's third arm alone (i144-h8's refused at its start: the runner's flag pattern edited during the series)
        & $add 'farron' '104c' 'Native' @('rt-fog-sun-cards-opaque') $false '' 40 '12,120,2' }
    if($Part -eq 'haze99cost'){   # 12.1 (RESULT-16): the fog's zones (RtFog: fog_light, fog_sky, the roof pre-pass and fog_solve) by default on main's build (-MainBuild) and this one, and with the soft edge, a measure (the PC
        # entirely free), the Road's start held 70 s, no turn.
        if(-not $MainBuild){ throw "-MainBuild (main's build before RESULT-16) is needed for haze99cost: the default's cost on both builds (the step review's L4)" }
        & $add 'road' '99m-main' 'Native' @('rt-gpu-measure') $false $MainBuild 70
        & $add 'road' '99m' 'Native' @('rt-gpu-measure') $false '' 70
        & $add 'road' '99m-soft' 'Native' @('rt-gpu-measure','rt-fog-roof-soft') $false '' 70
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    if($Part -eq 'crystal92'){   # 12.1 suite 12, the crystals (RESULT-09's INFERRED « lit, lightmapped surfaces, no source », no witness yet): m51_00's
        # nearest crystal pieces (m020050_6000 to m020054_6000, 38 to 58 m from the bonfire o000100_9500, the census's emissive-census/
        # crystal-summary-by-piece.tsv) seen from the MSB's player start c0000_0006 beside that bonfire (the teleport frame, never a piece's
        # origin), the camera turned round in twelve steps of 120 after the placement; the original and the native, the same keys.
        $tele='-482.560 -114.620 -431.470 200';$ring='12,120,2'
        & $add 'ringed' '92c-orig' 'Reference' @() $false '' 40 '' '' $tele $ring
        & $add 'ringed' '92c' 'Native' @('world-pictures') $false '' 40 '' '' $tele $ring }
    if($Part -eq 'crystal93'){   # 12.1 suite 12 (i144-cr1: c0000_0006 stands inside the bonfire's hall, no crystal in any of its twelve views): the MSB's
        # invasion point 510003_0000 (a player's spawn, -508.48 -117.34 -444.63), 13 m from m020050_6000 and m020051_6000 outside the hall, the
        # same ring; test-freeze-ai holds the street's enemies (c6331, c6320) still.
        $tele='-508.480 -117.340 -444.630 200';$ring='12,120,2'
        & $add 'ringed' '93c-orig' 'Reference' @() $false '' 40 '' '' $tele $ring
        & $add 'ringed' '93c' 'Native' @('world-pictures') $false '' 40 '' '' $tele $ring }
    if($Part -eq 'loopab'){   # 12.1 suite 12 (the seventh step review's M1): RtMaterialAt's texel loop not unrolled against main's unrolled loop, away
        # from the lava (no flow record there: the two builds' hit shading differ by the loop's form alone), the cost and the picture; run once with
        # -Build main's launcher build and once with the suite's (-Prefix apart). Firelink's view (its bonfire, the shrine's emissive pieces), the PC
        # entirely free (a measure), rt-gpu-measure and the world pictures, 70 s held.
        & $add 'firelink' 'loop-gpu' 'Native' @('rt-gpu-measure','world-pictures') $false '' 70
        foreach($r in $plan){ $r.args.Measure=$true; $r.args.NoDebugLayer=$true; $r.args.HoldShotEvery=30 } }
    if($Part -eq 'pansteps'){   # 12.1 (pan's keys turned nothing, i144-pn1): a pan by the mouse in 16 steps of 250 units (about six steps a turn), two shots 1 s apart after each (sweep-<i>-<s>.png):
        # the place's smoothing (1 s) seen at each new view; Farron and the Cathedral, the original, d36 and lvl
        foreach($place in 'farron','cathedral'){
            & $add $place 'orig' 'Reference' @() $false '' 10 '16,250,2'
            & $add $place 'd36' 'Native' @() $false '' 10 '16,250,2'
            & $add $place 'lvl' 'Native' @('rt-fog-place-level') $false '' 10 '16,250,2' } }
    if($Part -eq 'firelinkc'){   # 12.1 (d3, 2026-12-06): Firelink's d35 view turned cyan (place_d 0.05/0.44/0.77 against 0.019/0.012/0.012): the default (d36) again, then without F7 (nc: no-rt-fog-contrast), the same build
        & $add 'firelink' 'd36' 'Native' @() $false
        & $add 'firelink' 'nc' 'Native' @('no-rt-fog-contrast') $false }
    if($Part -eq 'farron'){   # 12.1, Farron's doorway (the d35 departure): D-0335 + D-0336's default (d36) against M2 alone (m2: no-rt-fog-local), the same view and build
        & $add 'farron' 'd36' 'Native' @() $false
        & $add 'farron' 'm2' 'Native' @('no-rt-fog-local') $false }
    if($Part -eq 'knobs'){   # Thomas's questions of DESIGN §14 on the same views: the albedo bound free (16), the phase isotropic
        foreach($place in 'irithyll','road'){
            & $add $place 'fogfree' 'Native' @('rt-fog-albedo-free','no-rt-fog-place') $false   # the final review's M3: 5a's bound and open sky, not the default (the local lights in, D-0336)
            & $add $place 'fogg0' 'Native' @('rt-fog-g0') $false } }
    if($Part -eq 'measure'){
        foreach($place in 'firelink','road'){
            & $add $place 'nat-gpu' 'Native' @('no-rt-fog','rt-gpu-measure') $false
            & $add $place 'fog-gpu' 'Native' @('rt-gpu-measure') $false } }
    if($Part -eq 'local'){   # 5b.1: the local lights in the medium, unshadowed, against the default and the ambient's mean alone (view 4)
        foreach($place in 'firelink','farron','cathedral'){
            & $add $place 'fog' 'Native' @('no-rt-fog-local') $false   # D-0336 (the sixth step review's M3): the local lights on by default since, off here
            & $add $place 'fogl' 'Native' @('rt-fog-local') $false
            & $add $place 'fogl-u' 'Native' @('rt-fog-local','rt-fog-local-unshadowed') $false
            & $add $place 'fogl-v4' 'Native' @('rt-fog-local','rt-fog-view-4') $false
            & $add $place 'fog-v4' 'Native' @('rt-fog-view-4','no-rt-fog-local') $false
            & $add $place 'fogl-v7' 'Native' @('rt-fog-local','rt-fog-view-7') $false   # 5b.2: the shadow ratio of each pixel's cell (view 7)
            if($place -eq 'firelink'){ & $add $place 'fogl-dlss' 'Native' @('rt-fog-local','dlss-quality') $false } } }
    if($Part -eq 'states'){   # 5b.2's launch states (the RESULT's « Next »): Firelink, four rounds of fog-v1 (the default's in-scattering alone), fogl-v1 (the shadowed
        # variant's) and fogl (its picture), each with rt-view (the control view's pictures: what the rays meet); a launch's state read afterwards from its journal
        foreach($round in 1..4){
            & $add 'firelink' "fog-v1-r$round" 'Native' @('rt-fog-view-1','rt-view','no-rt-fog-local') $false
            & $add 'firelink' "fogl-v1-r$round" 'Native' @('rt-fog-local','rt-fog-view-1','rt-view') $false
            & $add 'firelink' "fogl-r$round" 'Native' @('rt-fog-local','rt-view') $false } }
    if($Part -eq 'dump'){   # 5b.2's launch states, the volume itself: Firelink, six shadowed launches with the volume's textures beside the control view's pictures (rt-fog-dump)
        foreach($round in 1..6){ & $add 'firelink' "fogl-d$round" 'Native' @('rt-fog-local','rt-fog-dump','rt-view') $false } }
    if($Part -eq 'flames'){   # 5b.2's launch states, the flames: Firelink, six launches of the default with the flames' witness (rt-flame-witness: the effect lights within 25 m, their place, reach and colour)
        foreach($round in 1..6){ & $add 'firelink' "fog-f$round" 'Native' @('rt-flame-witness') $false } }
    if($Part -eq 'density'){   # Thomas, 2026-11-30: the fog's density by small factors (a test flag, the default unchanged): the default, then x1.1, x1.5 and x2
        foreach($place in @('firelink','road','irithyll')){
            & $add $place 'fog' 'Native' @() ($place -ne 'firelink')
            foreach($k in @(110,150,200)){ & $add $place "fog-d$k" 'Native' @("rt-fog-density-$k") ($place -ne 'firelink') } } }
    if($Part -eq 'noflame'){   # the launch states' control: without the flame source no launch should show the altar's dark state (the RESULT's « launch states »)
        foreach($round in 1..4){ & $add 'firelink' "nofl-a$round" 'Native' @('no-rt-flame-source') $false; & $add 'firelink' "nofl-b$round" 'Native' @('no-rt-flame-source') $false; & $add 'firelink' "fog-c$round" 'Native' @() $false } }
    if($Part -eq 'densityfar'){   # the density's front views (the back views of the density part face close rocks: no distance for the fog)
        foreach($place in @('road','irithyll')){
            & $add $place 'fog' 'Native' @() $false
            foreach($k in @(110,150,200)){ & $add $place "fog-d$k" 'Native' @("rt-fog-density-$k") $false } } }
    if($Part -eq 'snowcheck'){   # 5m: the view checked before the series (Eta's kept save loads at Snowfield: no travel)
        & $add 'snowfield' 'check' 'Native' @() $false }
    if($Part -eq 'matter'){   # 5m (DESIGN-MATTER §5): the six variants at Snowfield, two views each, a hold of 30 s (three shots 10 s apart)
        foreach($look in @('','1,1000,3')){
            & $add 'snowfield' 'orig' 'Reference' @() $false '' 30 $look
            & $add 'snowfield' 'fog' 'Native' @() $false '' 30 $look
            & $add 'snowfield' 'fog-noise' 'Native' @('rt-fog-noise') $false '' 30 $look
            & $add 'snowfield' 'fog-ground' 'Native' @('rt-fog-ground') $false '' 30 $look
            & $add 'snowfield' 'fog-matter' 'Native' @('rt-fog-matter') $false '' 30 $look
            & $add 'snowfield' 'fog-noiseground' 'Native' @('rt-fog-noise','rt-fog-ground') $false '' 30 $look } }   # 2026-11-30 (the second series): the matter without the self-shadow, its control (view 8 dropped: it shows the surface's own cell, always near the ground)
    if($Part -eq 'matterzones'){   # 5m, Thomas's choice (2026-11-30 08:58): the matter at three more zones, with main's default beside this build's
        if(-not $MainBuild){ throw "-MainBuild (a build folder of main) is needed for the matterzones part" }
        if(-not $DryRun -and -not (Test-Path -LiteralPath (Join-Path $MainBuild 'game_bootstrap.dll'))){ throw "-MainBuild $MainBuild holds no game_bootstrap.dll" }
        foreach($place in @('firelink','road','irithyll')){
            & $add $place 'orig' 'Reference' @() $false '' 30
            & $add $place 'main' 'Native' @() $false $MainBuild 30
            & $add $place 'fog' 'Native' @() $false '' 30
            & $add $place 'fog-matter' 'Native' @('rt-fog-matter') $false '' 30
            & $add $place 'fog-noiseground' 'Native' @('rt-fog-noise','rt-fog-ground') $false '' 30
            & $add $place 'fog-ground-v8' 'Native' @('rt-fog-ground','rt-fog-view-8') $false '' 30 } }
    if($Part -eq 'groundview'){   # 5m: view 8 in primaries (the grey went through the exposure), the ground layer alone
        foreach($place in @('snowfield','firelink','road','irithyll')){ & $add $place 'fog-ground-v8' 'Native' @('rt-fog-ground','rt-fog-view-8') $false '' 10 } }
    if($Part -eq 'roadwalk'){   # D-0339 F3 v3, the mist by place (Thomas 2026-12-06: fm19's Road film « figé », a hold on a rock wall): the Road's bonfire, a walk down its path filmed (Z 5 s, then 10 s), the original,
        # the default (by place: the banks there, a build with the mist by place, checked below), rt-fog-mist (level 1) and rt-fog-mist-4 (the bold banks). The save loads facing down
        # the path (OBSERVED, i144-mc1-road-mist-gpu/hold-1.png, the same save, no turn); the films' motion read (YDIF) before any is shown.
        & $add 'road' 'orig' 'Reference' @() $false '' 10 '' 'Z5000'
        & $add 'road' 'place' 'Native' @() $false '' 10 '' 'Z5000'
        & $add 'road' 'mist1' 'Native' @('rt-fog-mist') $false '' 10 '' 'Z5000'
        & $add 'road' 'mist4' 'Native' @('rt-fog-mist-4') $false '' 10 '' 'Z5000' }
    if($Part -eq 'film'){   # 5m: the matter in motion at Snowfield, the default then the matter, the same keys
        & $add 'snowfield' 'fog' 'Native' @() $false '' 10 '' 'L2500,Z5000'
        & $add 'snowfield' 'fog-matter' 'Native' @('rt-fog-matter') $false '' 10 '' 'L2500,Z5000' }
    if($Part -eq 'strong'){   # 5m's strong trial: the denser fog alone against the denser fog with the stronger matter, the same walk; the floor rule's view 8
        & $add 'snowfield' 'fog-d150' 'Native' @('rt-fog-density-150') $false '' 10 '' 'L2500,Z5000'
        & $add 'snowfield' 'fog-matter-strong' 'Native' @('rt-fog-matter','rt-fog-noise-strong','rt-fog-density-150') $false '' 10 '' 'L2500,Z5000'
        foreach($place in @('snowfield','road')){ & $add $place 'fog-ground-v8' 'Native' @('rt-fog-ground','rt-fog-view-8') $false '' 10 } }
