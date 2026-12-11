# I-0149 T2's slots (the integrator's noise, bias, control and cost; DESIGN §7). The PT level at 1280x720 (H1 to H5; from H2I and H3 on
# 1920x1080 borderless, D-0337), the ASUS, the zones' saves,
# offline, restored by hash at every run (Run-R7aGi.ps1 through Run-ZoneWalk.ps1). Every arm with the cover's fills traced and out of
# the raster (rt-fill-traced, rt-cover-shadowed: rt-path.flag's condition), so that the arms differ by the integrator alone. Blocks:
#   H1   the noise: the 32-frame burst 1800 frames after the first world frame (I-0148's per-pixel standard deviation of Y), held still,
#        at the chair (m40chair) and the High Wall in the sun (m30); `path` (two paths a pixel, T1's default), `pathsingle` (one path,
#        H1's arm) and `pathhalf` (the positive control: the diffuse path kept with probability 1/2 and weighted 2, a known noisier
#        estimator), interleaved within each repeat so a drift over the slot does not line up with an arm.
#   H2S  the bias and the stencil bit: held still, GiMean's accumulation (rt-gi-mean) of the integrator's estimate; `pathmean` (the
#        integrator, the stencil bit mirrored), `pathref` (the reference: 8 vertices, no cache, no roulette) and `pathall` (every pixel
#        treated as marked: T1's coverage, the paired capture of the bit 0x08) at m40chair, m37hall and m30; `pathsinglemean` (one path a
#        pixel, H1's arm: its mean against the reference too, added after H1's slot).
#   H5   the control: held still, today's chain (`base`) against the integrator with DS3's own source terms (`pathds3`), two repeats
#        each (the repeats' spread is the noise), at m40chair, m37hall and m30; each run's lit HDR world pictures averaged.
#   H3   the cost: -Measure (no debug layer) with the GPU zones (rt-gpu-measure), `base`, `path`, `pathsingle` (their -gpu arms), two repeats, at
#        m40chair and m30. Only in a whole-PC slot.
# Labels i149-t2<block lower>r<repeat>-<arm>-<view>.
param([Parameter(Mandatory)][string]$Build,[string]$Blocks='H1,H2S,H5',[int]$Repeats=0,[string]$Views='',[int]$Seconds=0)
$ErrorActionPreference='Stop'
$repo=Split-Path -Parent (Split-Path -Parent $PSScriptRoot)   # the checkout this runner lives in (the final review's L5)
$runner="$repo/investigations/I-0126-rt-gi/Run-R7aGi.ps1"
$art='C:/Users/User/Desktop/DS3_evidences/I-0149/artifacts'
$log="$art/runs-t2.log"
$plain='test-no-ai,world-pictures,rt-scene,rt-fail-magenta,rt-pt,rt-fill-traced,rt-cover-shadowed'
# D-0337 (Thomas, 2026-12-05 01:52): the native runs in a borderless window from the blocks after H5 (H2I, H3: their `extra`).
# Since T2's sheet (build-t2r) one path a pixel and option b (the local lights' direct light as DS3's) are the integrator's defaults: the
# arms below name every choice, so that they keep the meaning their blocks ran with on old builds and new (an old build ignores
# rt-path-two and rt-path-physical-specular, a new one takes rt-path-single and rt-path-ds3-specular as its defaults); `pt` the
# integrator as it now stands. `pathds3spec` is option b as the build has it: CHAIR's (build-t2q) before its step review; from build-t2r
# the diffuse × (1 − F0 / 2) and the pick on DS3's specular, its diffuse gated on the BSDF's diffuse share (t2r), on N·L, N·V and the
# geometric normal after `422c08f4e`. The diag arms ran on their own temporary builds (DIAG's t2i, DIAG2's t2o), whose startup gave
# rt-path-one-colour and rt-path-half a diagnostic's meaning; on any other build they ask those bits' own meanings, not the diagnostics.
$pathA='rt-path,rt-path-two,rt-path-physical-specular'
$armFlags=@{base='';pt='rt-path,rt-path-single,rt-path-ds3-specular';path=$pathA;pathsingle='rt-path,rt-path-single,rt-path-physical-specular';pathhalf="$pathA,rt-path-half";pathds3='rt-path,rt-path-two,rt-path-ds3-lobes';pathds3spec='rt-path,rt-path-two,rt-path-ds3-specular'
    pathnosky="$pathA,rt-gi-no-sky";pathnoglossy="$pathA,rt-gi-no-glossy"
    diagnosun="$pathA,rt-path-one-colour";diagnolocal="$pathA,rt-path-half";diagfresnel="$pathA,rt-path-one-colour";diagnv="$pathA,rt-path-half"
    pathmean="$pathA,rt-gi-mean";pathsinglemean='rt-path,rt-path-single,rt-path-physical-specular,rt-gi-mean';pathref="$pathA,rt-pt-no-cache,rt-gi-mean";pathall="$pathA,rt-path-stencil-all,rt-gi-mean"
    basegpu='rt-gpu-measure';pathgpu="$pathA,rt-gpu-measure";pathsinglegpu='rt-path,rt-path-single,rt-path-physical-specular,rt-gpu-measure';ptgpu='rt-path,rt-path-single,rt-path-ds3-specular,rt-gpu-measure'}
# LIVE-RUN-NOTES « Screens and capture »: borderless.flag with the full-screen mode at the ASUS's own 1920x1080 (the picture at 1920x1080).
$borderlessLevels='ScreenMode=FULLSCREEN;Resolution-FullScreenWidth=1920;Resolution-FullScreenHeight=1080'
$blockDef=@{
    H1=@{arms='path,pathsingle,pathhalf';views='m40chair,m30';repeats=3;seconds=150;extra='world-burst,world-burst-after-1800';measure=$false}
    H2S=@{arms='pathmean,pathref,pathall,pathsinglemean';views='m40chair,m37hall,m30';repeats=1;seconds=150;extra='';measure=$false}
    H5=@{arms='base,pathds3';views='m40chair,m37hall,m30';repeats=2;seconds=120;extra='';measure=$false}
    H3=@{arms='basegpu,pathgpu,pathsinglegpu';views='m40chair,m30';repeats=2;seconds=120;extra='borderless';measure=$true;levels=$borderlessLevels}
    # H2I: H2 again at the interior views with build-t2f's restart reasons (native_rt_gi_mean_state), borderless.
    H2I=@{arms='pathref,pathmean,pathsinglemean,pathall';views='m40chair,m37hall';repeats=1;seconds=150;extra='borderless';measure=$false;levels=$borderlessLevels}
    # H2J: H2I's hall again, longer: H2I's journal showed the camera still moving until about world frame 3600 (the restarts' camera
    # count), the pictures' last; gbuffer-pictures raises their cap from 8 to 16 (to serial 4800), 300 s so the reference reaches it.
    H2J=@{arms='pathref,pathmean,pathsinglemean,pathall';views='m37hall';repeats=1;seconds=300;extra='borderless,gbuffer-pictures';measure=$false;levels=$borderlessLevels}
    # WALL: the chair's bright grazing sheen on the rock wall (T1's open point, the coordinator's note 2026-12-05 04:30): the integrator
    # with and without the sky on its rays (rt-gi-no-sky) and its first glossy bounce (rt-gi-no-glossy), DS3's lobes (the control), with
    # the G-buffer pictures (the wall's gloss, F0, normal).
    WALL=@{arms='path,pathnosky,pathnoglossy,pathds3';views='m40chair';repeats=1;seconds=120;extra='borderless,gbuffer-pictures';measure=$false;levels=$borderlessLevels}
    # WALL2: the sheen's source: every pixel's sun traced (rt-path-stencil-all): it goes if it is the set's light 0 seen without a ray off the bit 0x08.
    WALL2=@{arms='pathall';views='m40chair';repeats=1;seconds=120;extra='borderless,gbuffer-pictures';measure=$false;levels=$borderlessLevels}
    # WALL3: light 0's lobe capped by its Vec.w (build-t2h): the integrator at the chair and the High Wall (against WALL's and H3's).
    WALL3=@{arms='path';views='m40chair,m30';repeats=1;seconds=120;extra='borderless,gbuffer-pictures';measure=$false;levels=$borderlessLevels}
    # DIAG (build-t2i, a temporary diagnostic build, not on the branch): the pixel's direct specular split, light 0's off under
    # rt-path-one-colour (`diagnosun`), the local light's off under rt-path-half (`diagnolocal`; the half's noise, its mean kept).
    DIAG=@{arms='path,diagnosun,diagnolocal';views='m40chair';repeats=1;seconds=120;extra='borderless';measure=$false;levels=$borderlessLevels}
    # WALL4 (build-t2m): the split local lights' specular on the diffuse's falloff: the integrator at the chair, the hall and the High Wall, DS3's lobes beside.
    WALL4=@{arms='path,pathds3';views='m40chair,m37hall,m30';repeats=1;seconds=120;extra='borderless';measure=$false;levels=$borderlessLevels}
    # DIAG2 (build-t2o, a temporary diagnostic build off the branch, the RCA of the chair's sheen): the BSDF's Fresnel held at F0 under
    # rt-path-one-colour (`diagfresnel`), its N·V in G2 / 4 N·V floored at 0.2 under rt-path-half (`diagnv`); both bits' own uses off.
    DIAG2=@{arms='path,diagfresnel,diagnv';views='m40chair';repeats=1;seconds=120;extra='borderless,gbuffer-pictures';measure=$false;levels=$borderlessLevels}
    # WALL5 (build-t2p): Schlick's climb weighted by the gloss² (DS3's SpecularTerm), the flat specular falloff back: the chair, the hall, the High Wall.
    WALL5=@{arms='path,pathds3';views='m40chair,m37hall,m30';repeats=1;seconds=120;extra='borderless';measure=$false;levels=$borderlessLevels}
    # SHEET (build-t2p): Thomas's sheet, today's chain against the integrator with two paths and with one, the High Wall and the chair.
    SHEET=@{arms='base,path,pathsingle';views='m30,m40chair';repeats=1;seconds=120;extra='borderless';measure=$false;levels=$borderlessLevels}
    # CHAIR (build-t2q): the chair's sheen, today's chain (DS3) | the integrator (a, the physical lobe) | its local lights' specular through
    # DS3's lobe (b, rt-path-ds3-specular); the High Wall the control.
    CHAIR=@{arms='base,path,pathds3spec';views='m40chair,m30';repeats=1;seconds=120;extra='borderless';measure=$false;levels=$borderlessLevels}
    # VERIFY (build-t2r): the integrator as it now stands (`pt`: one path, option b with its first step review's fixes) against today's
    # chain at the chair and the High Wall; `pathds3spec` the revised b on two paths (not CHAIR's b: the fixes changed it).
    VERIFY=@{arms='base,pt,pathds3spec';views='m40chair,m30';repeats=1;seconds=120;extra='borderless';measure=$false;levels=$borderlessLevels}
    # VERIFY2 (build-t2s, the merged tree's): VERIFY again after b's diffuse gate moved to N·L, N·V and the geometric normal (the third
    # step review's M3).
    VERIFY2=@{arms='base,pt';views='m40chair,m30';repeats=1;seconds=120;extra='borderless';measure=$false;levels=$borderlessLevels}
    # H3PT (RESULT « Next » 1, the whole PC): the integrator's cost as it now stands (one path, option b) against today's, as H3.
    H3PT=@{arms='basegpu,ptgpu';views='m40chair,m30';repeats=2;seconds=120;extra='borderless';measure=$true;levels=$borderlessLevels}}
try{
    foreach($block in @($Blocks -split ',')){
        if(-not $blockDef.ContainsKey($block)){"$block skipped: no such block" | Add-Content $log;continue}
        $d=$blockDef[$block];$n=if($Repeats -gt 0){$Repeats}else{$d.repeats};$s=if($Seconds -gt 0){$Seconds}else{$d.seconds}
        $v=if($Views){$Views}else{$d.views}
        "BLOCK $block $(Get-Date -Format HH:mm:ss) repeats $n views $v" | Add-Content $log
        foreach($r in 1..$n){
            foreach($view in @($v -split ',')){
                foreach($arm in @($d.arms -split ',')){
                    $flags=$plain;if($d.extra){$flags="$flags,$($d.extra)"};if($armFlags[$arm]){$flags="$flags,$($armFlags[$arm])"}
                    "ARM $block r$r $view $arm $(Get-Date -Format HH:mm:ss) $flags" | Add-Content $log
                    $common=@{Prefix="i149-t2$($block.ToLower())r$r-$arm";BuildFolder=$Build;Zones=@($view);Sizes='1280x720';Modes='gi';Still=$true;Stay=20;Seconds=$s;Flags=$flags;Log=$log}
                    if($d.measure){$common.Measure=$true};if($d.levels){$common.GraphicsLevels=$d.levels}
                    & $runner @common}}}}
}catch{"ERROR $_" | Add-Content $log}
finally{"SLOT END T2 $(Get-Date -Format HH:mm:ss)" | Add-Content $log}
