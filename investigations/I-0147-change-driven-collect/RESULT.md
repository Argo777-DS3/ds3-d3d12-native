# I-0147 result: the change-driven collect and rays' walk

## Conclusion

Tranches 1 to 3 kept (2026-11-27, OBSERVED, one run a side): the engine thread's collect −28 % at Firelink, −13 % in Rope
Bridge Cave and +3.3 % (noise) at the High Wall from tranche 1 (the scene and view blocks packed once, against `main`); then −31 % at the High Wall and −15.5 % in
the cave from tranches 2 and 3 together (against tranche 1; the streamed models recorded, the light lookups; tranche 3's share not
measured apart), what is drawn unchanged by design (the admitted models within 1 %, the hold pictures apart by what the scene
itself moves: « Pictures ») and the records' guard clean on the merged code (« Reviews at the merge »). Those measures ran on
`0ebcef3cb`, before `NativeClothMemo` (`90835ffae`), whose cost is not measured. Then (« Next », steps 1, 2 and 4, OBSERVED, one
run a side): a B build with the restream's slot 0 beside the shared meshes and the FaceGen records, carrying `NativeClothMemo`
and `main` since `0ebcef3cb` too, against tranche 2's B (the share of steps 1 and 2 not measured: the planned A runs dropped),
takes `ModelAdmission`'s self time at the High Wall from 3.69 to 2.18 ms a collect summed over the threads (−41 %; the collect
−7.8 %, within the place's spread) and leaves the cave's collect at +3.3 % (2.607 → 2.693 ms, S2 and `Passes` +31 %, INFERRED:
the measure laps' pool CPU); `facegen` 0 a collect; the guard clean on 324,642 revalidations on `build-n2` (before the first
restream empties the meshes' slot 0, `f6f353159`) and on 47,793 every-512th-collect revalidations of the fixed code. The rays'
lightmaps in shards (measured with the measure-only laps on both sides, the final code without them not measured) take the
cave's static chunks from 3.31 to 2.35 ms a walk summed over the threads (−29 %), and through the pool the walk shares with the
collect, the collect's S2 0.441 → 0.358 ms (−18.7 %) and the collect 2.64 → 2.50 ms (−5.2 %, at the cave's 5 % spread). Tranche 4a (« Tranche 4a », two runs a side in the cave, one elsewhere, the hold's rows): the rays' walk borrows the main walk's expansion, the walk's gather and expansion −27 % in the cave (lower in every hold row), the walk −6 % and the collect −5.1 %, both within their spread, the guard clean. H3, the static instances kept by candidate, refuted (« H3 after the pairing's fix »: exact, 0.5 to 1.1 ms of pool work less, the walk and the collect not shorter; its code on `claude/r-i147-h3s`, not merged); tranche 4b, the top level's update in place, not made (« Next »): I-0147 closed 2026-11-28.

## Tranche 1: the scene and view blocks

**Before** (OBSERVED, the A runs of `evidence/I-0147/artifacts/ab-harvest.md`; the CONTRACT's harvest read the same): the scene (b8) and view (b0) tables were carried only while the camera's 960
constant bytes and the view's 128 stayed the same, so never while the camera moves (`SceneTablesCarried` 0 in every row); each
collect packed 567 to 791 blocks at the three places, one per programme and stage met, after taking `tables_lock` for each programme.

**The change** (`637922c48`, the reviews' fixes `c8579f979`, `5e6b923fc`, `c9f97ca73`):

- `PackShaderConstant` is split into its checks (`CheckShaderConstant`: the same checks in the same order, from the declaration,
  the ranges' layout and the read words, never the ranges' bytes) and its output (`CopyShaderConstantRanges`: the declared size
  zeroed, the ranges copied in, clipped). Pack = check, then copy when Ready: one path. `CheckShaderRegisterPlan` is
  `PackShaderRegisterPlan` without the bytes, giving a Ready block's size.
- A scene or view table entry holds its programme, and either the block of a pack that is not Ready (`NativeRegisterOutcome`: one
  static block per status and requirement, bytes empty, as the pack gives) or the Ready block's size. The Ready blocks are packed
  once per scene and size (`NativeScenePack`, at first use, on the prepare's threads too: fixed slots published by an atomic count,
  an overflow list under a lock) from the ranges the admission checked against. Two Ready packs of one size from the same ranges
  are equal bytes, so every programme gets the block it got before.
- A status depends only on the programme and the ranges' layout, which is the camera's written words (`NativeShaderWordRanges`) and
  the whole view block: the tables are carried while the written words stay the same, made again every 600 collects so they keep
  no programme long after the scene stops meeting it, and reset where they were (`ResetNativeSelectedScene`). A programme already
  in the carried tables skips `tables_lock`.
- Offscreen (menu) scenes carry nothing, as before, and use the same packs.
- **Counter meaning (D-0268):** `SharedBlocksBuilt` counts, for the scene and view entries, the checks made (an entry made), no
  longer packs; the instance blocks are still packs. `SceneTablesCarried` keeps its meaning (a collect that took the tables).

**Equivalence:** `register_plan_test` compares, on 208,896 cases (the earlier interfaces, reads and range sets, plus 400 random
word-run sets with clipped ends, misaligned and overlapping ranges), the check-then-copy block built as the native builds it
against a verbatim copy of the pack before this tranche (`LegacyPackShaderConstant`): 0 failures (the final test, the carry's premise
included: `evidence/I-0147/build-final2/register_plan_test.txt`).

**Step review** (step-reviewer, `b1dcadfc5..637922c48`): High H1, the test did not compile (a newline lost in a shell edit; the
complete build stopped there): fixed `c8579f979`. Low L1 (a split-only mismatch printed the other path's values), L2 (the scene's
word ranges built a second time in the pack), L3 (a defensive branch no plan can reach, now a refusal): fixed `5e6b923fc`. Low L4
(`SharedBlocksBuilt`'s meaning): stated above. The fixes' review (`637922c48..5e6b923fc`): no High or Medium; Low L1 (the test's
split took `required` from the check where the native sets it): fixed `c9f97ca73`.

**Measure** (OBSERVED, one run per side and place, 2026-11-27 11 h 32 to 12 h 08, main's launcher build A against `build-t1c` B;
plan `evidence/I-0147/artifacts/ab-plan.md`, table `ab-harvest.md` from `Harvest-I147AB.py`, runs
`evidence/I-0066/artifacts/i147-ab-*`):

| place | collect (sections S0-S7) A → B | `MeshBlocks` self (summed over threads) | `SceneTablesCarried` |
|---|---|---|---|
| Firelink Shrine | 2.154 → 1.553 ms (−27.9 %) | 4.006 → 0.521 ms (−87 %) | 0 → 1 |
| High Wall | 3.546 → 3.665 ms (+3.3 %) | 4.587 → 1.528 ms (−67 %) | 0 → 1 |
| Rope Bridge Cave | 3.372 → 2.934 ms (−13.0 %) | 3.410 → 0.820 ms (−76 %) | 0 → 1 |

The admitted models and meshes, the records' outcomes and the rays' instances are the same on both sides (within 0.5 %). At the
High Wall the blocks' gain does not reach the collect: its engine-thread span is bound by the fresh re-admission of the streamed
models (24 `streams` outcomes a collect, `ModelAdmission` 2.2 to 2.7 ms), tranche 2's target; one run a side does not separate
its +3.3 % from the noise (INFERRED).

## Tranche 2: the streamed and cloth models' records

**Before** (OBSERVED, the tranche 1 harvest): a model drawn with a physical stream or a cloth set was never recorded and was
admitted afresh every collect (`streams` outcomes: 7 a collect at Firelink and in the cave, 24 at the High Wall).

**The change** (`06077f881`): slot 0's choice (the physical stream, the simulated cloth copy and its previous copy, or the
authored storage) is one function, `NativeMeshStreamOf`, called by the fresh admission and by a streamed record's reuse
(`RebindNativeRecordStreams`, after the textures' rebind). A record keeps whether it was streamed (a physical stream or a cloth
set) and its cloth set; a record whose streamed state or cloth set changes, or a mesh whose stream is gone or changes kind (the
cloth copy's `VC_isEnableCloth`), is admitted afresh; a mesh whose slot 0 moved gets a new binding (beside the set since « Next »
step 1). A FaceGen-streamed head is recorded too (its stream rebound the same way); a FaceGen texture lookup since « Next » step 2.
An unseen streamed record leaves at the next sweep after 120 collects (its stream versions not held 60 s). A main collect reads
each cloth copy once, at its first lookup (`NativeClothMemo`, since `90835ffae`), and a physical stream is one snapshot
(`selected.streams`): a record's check and a fresh admission of the same collect bind the same slot 0, and the revalidation
compares them whole.

**Counter meaning (D-0268):** `streams` now counts the streamed records found changed (no longer every streamed admission), among
the invalid records (`ModelRecordsInvalid`, no longer `ModelRecordsVolatile`); a new outcome `restreamed` counts the reuses that
rebound a slot 0 (outside the profile's counters, as `rebound`). `native_cloth_upload_age` (behind `cloth-velocity-observe.flag`)
counts the fresh admissions' bindings only, no longer every collect's cloth draws: its I-0134 readings are not comparable across.

**Step review** (step-reviewer, `6602960c3..06077f881`): no High. Medium M1 (`streams` still counted volatile): fixed
`fec8a6208`. Low L1 (stale comments), L3 (unseen streamed records holding stream versions), L4 (a false mismatch when a cloth copy
is uploaded between the check and the revalidation), L5 (the cloth ages counted on reuse), L7 (FaceGen's exclusion): fixed
`fec8a6208`; L6 (« stops being streamed » wider than the code): this text reworded. L2 (the textures rebound before a streams
refusal): the order was reversed in `fec8a6208`, then restored in `b20203fde` (the fixes' review L1: a refused holder must clear
its kept choice first); its cost stays, a rare texture rebind counted as `rebound` for a record then dropped by its streams.
The fixes' review (`6a246b1d1..fec8a6208`): Medium M1 (the version excuse covered physical streams too, where it would hide a
stale rebind): fixed `b20203fde` (cloth copies only, the fresh one newer); Low L1 (above), L2 (`restreamed` counted for a record
then dropped: gone with the order restored), L3 (a stale comment), L5 (the cloth ages' comment): fixed `b20203fde`. Its review
(`fec8a6208..b20203fde`): no High or Medium; Low L1 (the ages' comment narrower than the code: every fresh admission counts,
refused records and offscreen views included) and L2 (the `rebound` counted for a record then dropped, as `rechecked` already
is): comments, fixed `be444602a`.

**Measure** (OBSERVED, one run a side and place, 2026-11-27 12 h 55 to 13 h 15, A `build-t1c` (tranche 1) against B `build-t2d`
(`0ebcef3cb`, tranches 1 to 3); plan `evidence/I-0147/artifacts/ab-plan-t23.md`, table `ab-harvest-t23.md`, runs
`evidence/I-0066/artifacts/i147-t23-*`):

| place | collect (sections S0-S7) A → B | `streams` a collect | `restreamed` a collect | split sum (over threads) | mismatches |
|---|---|---|---|---|---|
| High Wall | 3.200 → 2.197 ms (−31.4 %) | 24.1 → 0.002 | 13.5 | 13.2 → 7.0 ms (−47 %) | 0 |
| Rope Bridge Cave | 3.086 → 2.607 ms (−15.5 %) | 7.3 → 0.001 | 3.7 | 12.9 → 9.9 ms (−23 %) | 0 |

The admitted models are the same on both sides (252 at the High Wall, 1,018 to 1,028 in the cave). `ModelAdmission`'s self time
rises at the High Wall (2.3 → 3.7 ms summed over the threads) while the mesh loop's parts fall: the reuse's record check and slot 0
rebind are counted there, a fresh admission's work in the mesh parts (INFERRED from the profile's sections). The guard run
(`i147-t23-guard-highwall-5`, `build-t2d`, `0ebcef3cb`, no `-Measure`, `record-revalidation.flag`, every 8th collect a record admitted afresh and compared): 208,702
revalidations, 0 `native_model_record_mismatch` rows, 89,008 `restreamed`, 17 `streams`; that build's comparison still excused
a newer cloth copy, so this run guards the physical streams whole, not the cloth restreams (the merged code's guard run: « Reviews
at the merge »).

## Tranche 3: the rays' static chunks

**Before** (OBSERVED, `i147-t3a-ropecave-1`, the `native_rt_static_split` rows of `135a74211` in the cave, 3,415 instances):
the four counted parts of the static chunks 4.7 to 5.8 ms a walk summed over the threads, 2.95 to 3.78 ms of it in the scroll and
ambient part.

**The change** (`6602960c3`): the instance light rows (`NativeInstanceLightRows`, called by the rays' static chunks and by
every model's admission through `NativeInstanceLighting`) read the gparam banks without `gparam_lock` while no publication followed
(the banks' publication count and a weak hold per thread); the light sets are found by hash (the first index of a key, as the
scan). Both give the same rows (read by the step review: the hash returns the scan's index for every key, the held banks never
outlive a publication); no unit test.

**Counter meaning:** `native_rt_static_split` has a fifth part since `fec8a6208`, `rest_ms` (a candidate refused or sent to the
skinned list, a wind instance's tail, the chunk's start and end), so the five parts sum to the chunks' time; the four others keep
their meaning (the `135a74211` rows are comparable with them, not with a five-part sum).

**Step review** (step-reviewer, `f2667c0ca..6602960c3`): no High. Medium M1 (the split's parts lost the time of the early
`continue`s and the wind tails): fixed `fec8a6208` (the fifth part) and `b20203fde` (the reserve, every walk). Medium M2 (the new
statics not reviewed in `thread-affinity-allow.json`, Test-Project would fail): fixed `fec8a6208`. Low L1 (a second publication
counter beside `native_gparam_publishes`): fixed `fec8a6208`. Low L2 (the thread-locals not recorded): stated here, private to
their threads. Low L3 (the gain not measured, no test of the hash): the measure below; the test left, the equivalence read.

**Measure** (OBSERVED, Rope Bridge Cave, one run each: `i147-t3a-ropecave-1` on `135a74211` before, `i147-t23-ropecave-b-3` on
`0ebcef3cb` after; rows after the first 2, means per walk summed over the threads):

| part | before | after |
|---|---|---|
| storage | 0.412 ms | 0.330 ms |
| materials | 0.576 ms | 0.437 ms |
| scroll and ambient | 2.068 ms | 1.765 ms (−15 %) |
| mask | 0.176 ms | 0.142 ms |
| sum of the four | 3.232 ms | 2.674 ms (−17 %) |
| static instances a walk | 2,180 | 2,154 |

Not a measure of tranche 3 alone: the after run includes tranche 2, which takes most fresh admissions off the admission pool the
static chunks share, and the rows average the 239 instances before the arrival with the 3,415 in the cave. In the cave's rows the
parts tranche 3 left alone fall more (storage −20 %, materials −25 %, mask −19 %) than the one it changed (ambient −14 %), and
before the arrival the ambient part is about 6 % slower after (final review M2): the gain of tranche 3 is not shown. Kept as
exact by construction (the same rows), its gain not measured apart; the ambient part stays the largest (0.8 µs an instance), which
« Next » step 4 found the lightmaps' lock to be most of.

## « Next », steps 1 to 4 (`claude/r-i147-t4`)

**Order.** `rays_wait_ms` stays 0 to 0.19 ms in the rows of tranches 1 to 3 (the final join): the restream copy and FaceGen came
first. That reading missed that the walk's static chunks run on the admission pool the collect's own steps share (the final review's
M1; step 4's measure below).

**Step 1, the restream's slot 0** (`fb6ab9990`, `199e45654`; final review L6): a streamed record's slot 0 bound again at a reuse
lives in a list beside the shared meshes (`NativeMeshSet::slot0`, read through `GeometryOf` and `ClothPreviousOf` by the draw, the
palette check and its key, the cloth velocity rows, the revalidation's comparison and the kept draws' inputs); the meshes are no
longer copied at each restream. The record's first restream copies its meshes once with their own slot 0 emptied (`f6f353159`, the step
review's M1), so the admission's stream versions are not held past it.

**Step 2, FaceGen records** (`f5143fbff`; final review L8): a model with a FaceGen slot is recorded (`NativeModelRecord::facegen`);
at each reuse every FaceGen binding must hold what the admission would bind now (`SameNativeRecordFaces`: the owner's composed face,
else SYSTEX_WHITE where the scene has its common images), otherwise the record is refused with `facegen`.

**Counter meaning** (D-0268): `native_model_records`' `facegen` outcome counted a model never recorded; since `f5143fbff` it
counts a recorded model refused because the face the admission would bind now differs (a first composition, an owner change, the
white fallback flipping; a recomposed or retired face is refused earlier as `withdrawn`), summed with the invalid outcomes.
`face-unbound-observe.flag`'s rows come from fresh admissions only, so their `count` counts admissions, not collects.
`native_rt_static_split` had a sixth field, `ambient_parts_ms`, from `9b0eaf728` to `f36742913` (step 3); its six laps also added
their clock reads to the ambient part, the sums and the walk's `static_ms_mean` of every `-Measure` run of that span (the `n` and
`l` series): those figures compare only within it.

**Step 3, the ambient part's parts** (`9b0eaf728`, measure only; removed `f36742913`, the final review's M4): the scroll and
ambient part of the static chunks split in six (0 the scroll row and the skin colour, 1 the light key and its set, 2 the
lightmaps, 3 the animation rows, 4 the lighting inputs, 5 the record's production and copies).

**Step review** (step-reviewer, `8b1713398..f5143fbff`): no High. Medium M1 (a reused streamed record kept its admission's stream
versions alive through its meshes' own slot 0, which nothing read any more: buffers the upload pool could not recycle): fixed
`f6f353159`. Low L1 (two diagnostics read `mesh.geometry.index_count` against the rule): fixed `f6f353159`. Low L2 (the null-scene branch of
`SameNativeRecordFaces` unreachable): its comment says defensive, `f6f353159`.

**Step review of the fixes** (step-reviewer, `f5143fbff..f6f353159`): no High or Medium. Low L1 (the RESULT's commits left as
placeholders): fixed here. Low L2 (the meshes' `geometry` and `cloth_previous` comments still « as admitted »): fixed `b5646d508`. Low L3
(a texture rebind and the first restream in one check copy the meshes twice): left, CPU only, once per record at most.

**Measure** (OBSERVED, one run a place on `build-n2` = `9b0eaf728` with `199e45654`'s rename (no behaviour), 2026-11-27 15:07 to 15:25, against tranche 2's B runs
`i147-t23-*-b-*` on `build-t2d` = `0ebcef3cb`; `evidence/I-0147/artifacts/ab-harvest-n.md`; the planned A runs on `build-final3`,
`i147-n-highwall-a-1` and `i147-n-firelink-a-5`, dropped for the slot's length): B carries steps 1 to 3, `NativeClothMemo` and
`main` since `0ebcef3cb` together. At the High Wall `ModelAdmission`'s self time 3.689 → 2.177 ms a collect summed over the
threads (−41 %), the collect's sections 2.197 → 2.025 ms (−7.8 %, within the place's 14.5 % spread), `facegen` 0.99 → 0 a
collect, `restreamed` unchanged (13.5); in the cave `ModelAdmission` unchanged (5.19 → 5.15), `facegen` 2.65 → 0, the collect
2.607 → 2.693 ms (+3.3 %), S2 and `Passes` +31 % (INFERRED: the laps' pool CPU, M1's path). The ambient part's six in the cave's rows past 1,000 instances (11
rows, 3,396 instances, 3.66 ms a walk summed over the threads, the laps' own cost in it): scroll 0.19, light key 0.31,
**lightmaps 2.27** (62 %), animation rows 0.35, lighting 0.17, production 0.15. The lightmaps' lookup (`NativeRtLightmapsOf`)
took one process-wide lock and map per instance on every pool worker of the walk.

**Guard runs** (`build-n2`, `record-revalidation.flag`, no `-Measure`): `i147-n-guard-highwall-6` and `i147-n-guard-firelink-7`:
6,600 and 7,200 collects, 209,654 and 114,988 revalidations, 0 `native_model_record_mismatch` rows in both; `facegen` 1 and 2 in
all (6,533 in the merged code's guard run, `i147-final-guard-highwall-6`: the FaceGen models now recorded and revalidated);
`restreamed` 89,060 and 7,048; the saves restored at their hashes. `build-n2` predates `f6f353159`; the `l` series' runs on
`build-n3` and `build-n4` (no guard flag, every 512th collect) count 23,889 and 23,904 revalidations, 0 mismatch: the fixed code's
only guard figure.

**Step 4, the lightmaps' shards** (`b5646d508`): `NativeRtLightmapsOf`'s entries (one lock and map for every pool worker of the
main walk; the menu walks read no lightmap) in 16 shards by descriptor, each with its lock; the same entries, kept, retried and dropped by the
same rules. Step review (step-reviewer, `f6f353159..b5646d508`): no High or Medium; Low L1 (the record said the menu walks
shared the lock): fixed here; Low L2 (the lock as the cost's cause not shown): the A/B below; the cause stays INFERRED in the comment (the laps' review, L1).

**Measure of step 4** (OBSERVED, Rope Bridge Cave, one run a side, 2026-11-27 15:51 to 16:00, `build-n3` = `f6f353159` against
`build-n4` = `b5646d508`, both with step 3's laps; `evidence/I-0147/artifacts/ab-harvest-l.md`; the walks' rows past 1,000
instances, 11 a run, 3,385 and 3,394 instances): the lightmaps part 2.18 → 0.52 ms a walk summed over the threads (−76 %), the
ambient part 3.53 → 1.88 ms, the four counted parts 5.18 → 3.68 ms; over the whole run the static chunks' split 3.31 → 2.35 ms
(−29 %); the walk's static part 1.874 → 1.745 ms (−6.9 %) and its time 3.409 → 3.233 ms (−5.2 %), means of those rows. On the
engine thread, through the pool the walk shares: S2 0.441 → 0.358 ms (−18.7 %), S4 −14.5 %, `Passes` −18.3 %, the collect
2.64 → 2.50 ms (−5.2 %, at the cave's 5 % spread). Kept (the lock as the cause INFERRED: one run a side).

**Witnesses (D-0314)** (OBSERVED, no `-Measure`, the saves restored at their hashes): the hero's FaceGen face in Vordt's cutscene
(30000030, 300 s), `i147-w-vordt-a-1` on `build-final3` (tranches 1 to 3) against `i147-w-vordt-b-2` on `build-n4` (2026-11-27 16:10
to 16:19): the face alike by eye in the three side by sides (`evidence/I-0147/artifacts/pictures/i147-w-vordt-AB-5.png`, `-10`,
`-20`), the whole captures' mean luma 99.8/99.7, 103.5/103.6, 111.0/110.0 (whole frames, the desktop included, not a masked
measure); 8 `native_face_stream` rows on both sides; 494 → 499 records, `facegen` 19,284 → 1 (its meaning changed, « Counter
meaning »: the FaceGen models now recorded), 0 mismatch on 1,520 and 1,567 revalidations. The cape's own motion (I-0134) at the High Wall, 300 s: `i147-w-highwall-b-3`
(`build-n4`, 200 s) and `i147-w-highwall-b-4` (`build-n5`, 2026-11-27 16:38 to 16:41) ran at the runner's default 1280x720 and
have no `native_cloth_velocity_set` or `_rows` line, as no run at that size was looked at before; `i147-w-highwall-b-5` on
`build-n6` (the tree with `main` merged, `dca0a81c6`, 17:00 to 17:03) at 1920x1080 windowed, as every earlier High Wall run:
the cloth Velo set made (2 rows) and 9,000 cloth velocity rows in 5,400 collects, the rate of `i147-n-highwall-b-2` (12,000 in
7,200), 0 mismatch. Why the smaller window leaves the cape's cloth programme unchosen was not looked into.

## H3's sizing (series h3, `claude/r-i147-h3`)

**The question.** What the rays' walk costs the engine thread's collect while its pool jobs share the admission pool: the collect
with the walk beside (A, the default) against the walk inline after the admission (B, `no-rays-aside.flag`), on main's code
(`build-n6` = `dca0a81c6`, the native tree of `5b603cb55`); the walk's cost on the collect = A − (B − the walk's own time in B).

**The runs** (OBSERVED, 2026-11-27 18:40 to 19:14, the ASUS, -Measure, 1920x1080 windowed, the PC quiet, the saves restored at
their hashes; `evidence/I-0147/artifacts/Run-SeriesH3.ps1`, `series-h3.log`, table `ab-harvest-h3.md`, runs
`evidence/I-0066/artifacts/i147-h3-*`): the cave two runs a side in turn (a-1, b-2, b-5, a-6), the High Wall one a side, Anor
Londo's hall (I-0126's runner, `gi` and `inline`, 150 s) one a side, its rows few (2 section rows a side).

| place | collect A → B (sections) | the walk in B | A − (B − walk) | the walk beside / inline | static, traversal beside / inline | join wait in A |
|---|---|---|---|---|---|---|
| Rope Bridge Cave | 2.698 → 3.543 ms; the hold's rows 3.671 → 4.660 | 1.340; the hold's 1.912 | +0.50 ms; **the hold's +0.92 ms** (+33 % of 2.75) | 2.19 / 1.34 ms; the hold's 3.54 / 1.91 | 1.34 / 0.75, 1.64 / 0.72 ms; the hold's 1.39 / 0.77, 1.66 / 0.74 | 0.08 |
| High Wall | 1.868 → 2.820 ms | 0.978 | +0.03 ms (none) | 1.08 / 0.98 ms | 0.22 / 0.19, 0.27 / 0.22 ms | 0.00 |
| Anor Londo's hall | 2.825 → 4.066 ms | 2.201 | +0.96 ms | 2.64 / 2.20 ms | 0.95 / 0.93, 1.24 / 1.07 ms | **1.15** |

The cave's first figures are whole-run means: 7 of each run's 18 section rows lie at the start place before the travel (about
1.1 ms), so they dilute the cave's by about 40 % (the final review of tranche 4a, M2); the hold's rows (`ab-harvest-h3-hold.md`,
`Harvest-I147AB.py --hold`) give the walk's cost +0.92 ms. The High Wall and the hall start in place (the High Wall's hold +0.09
ms). The cave's runs agree a side (A 2.79 and 2.60, B 3.62 and 3.46 ms; the hold's A 3.81 and 3.53, B 4.79 and 4.53). Where the walk is dense, its cost reaches the engine thread
two ways: in the cave through the shared pool (whole-run means: S1 +0.19, S2 +0.19, S4 +0.11 ms against B's sections without the
walk, its own time 64 % longer beside, its span 2.6 ms, the collect's whole length; the hold's rows: S1 +0.46, S2 +0.29, S4 +0.15,
85 % longer, a span of 3.56 ms), in the hall through the join (the walk the collect's longest
part; the S1 to S4 figures whole-run means). Keeping the walk beside stays right (B is slower everywhere). In both, the walk's gather and expansion (`traverse_ms_mean`,
WalkNativeLayers' whole) cost more than the static chunks (beside: 1.64 against 1.34 ms in the cave, 1.24 against 0.95 in the hall).

**The top level** (OBSERVED, `rt-gpu-measure.flag`, one run each, i147-h3-ropecave-g-7 and the hall's `rtgpu`): the `rt_scene`
GPU zone (the skinned structures' builds and refits and the top level's build together) 0.82 ms a frame in the cave and 0.27 to
0.29 ms in the hall, of GPU frames of 14.4 ms and 19.3 to 24.1 ms. The hall's GPU frame is over 16.7 ms (its reflection pass 14.6 to
18.9 ms): there the frame is bound by the GPU, which no CPU work of this investigation changes (workstream 15's fewer rays).

**Conclusion** (INFERRED from one to two runs a side): the walk's CPU is worth taking off where it is dense, about 0.9 ms of the
cave's collect (the hold's rows) and up to 1.15 ms of the hall's; the traversal first, then the static instances (H3); the top level's update in
place is worth at most a part of 0.3 to 0.8 ms of GPU and comes last.

## Tranche 4a: one expansion for both walks (`claude/r-i147-t4a`)

**The reading** (the counts OBSERVED, `i147-h3-ropecave-a-1`'s rows; the candidates' dependence INFERRED from the code's reading): the cave's main walk gathers 1,775 entities (one layer of two holds
1,774 of them, its traversal 0.56 ms on one thread: a layer is walked by one traverser), the rays' walk about 3,560 (its gates'
« admitted » 3,522); both expand every gathered entity on the pool (AdmitNativeSelectedObject, the main walk's `EntityFilter` 1.7
to 2.1 ms a collect summed over the threads). Once gathered, an entity's candidates depend on the entity alone (the expansion's
visitor: `expanding`, the inside word 1, so no frustum test; the same world mask; `rays_walk` and `native_rt_gates` change only
diagnostics and tallies), so the rays' expansion of the entities the main walk also gathered repeats its work.

**The change** (`6a9437e65`, `12_scene_collect.inc`, `NativeWalkLend`): the main walk's expansion copies each entity's candidates
into a share kept between collects and closes it after its join (on any way out of `WalkNativeLayers`, empty); the rays' walk,
after its own gather, waits for the close (at most 1 s, then expands everything itself), pairs its gathered list with the main
walk's in one ordered pass (the main walk's list is the same layers' traversal in the same order with entities left out), copies
the lent candidates and expands only the others. Its list is the serial walk's by construction (`record-revalidation.flag`'s guard
compares its candidates' seven fields that the code names, `NativeWalkLend`; the others, `code` among them, depend on the entity alone: INFERRED, the code read). `no-walk-lend.flag` turns it off (A/B; I-0126's runner gains the mode `nolend`, the other modes unchanged; the thread-affinity
allow list gains `lend_wait_sum`, the main view's collect's static, one walk at a time as `ms_sum`). `native_rt_walk` rows gain `lend_state`, `lent_entities`,
`lent_candidates`, `lent_offered` and `lend_wait_ms_mean`; its `gates` count the gather's gates for every entity and the expansion's
for the entities the rays expand themselves only; `traverse_ms_mean` leaves the wait out. Not shared: the gather itself (the rays'
traversal of the whole world, a forged culler, one traverser a layer).

**Step review** (fresh Opus, high, `08a501b1a..6a9437e65`): nothing high or medium. Answered: L1 the gates' meaning with lending
said in the code; L2 `traverse_ms_mean` included the wait for the lend (now without it); L3 the comment's claim on the guard
scoped to the fields it compares; L4 `lend_state` 0's cases and a throwing walk's counts documented. Left: L5, the main walk lends
when the rays' walk then returns before its traversal (an unreadable culler, a top level failing in between): copies only, on the pool.

**The runs** (OBSERVED, 2026-11-27 21:14 to 22:06, `build-t4a2` = `28855e918`, the ASUS, -Measure, 1920x1080 windowed, the PC quiet,
the saves restored at their hashes; `evidence/I-0147/artifacts/Run-SeriesT4a.ps1`, `series-t4a.log`, table `ab-harvest-t4a.md`, runs
`evidence/I-0066/artifacts/i147-t4a-*`): A lends (the default), B `no-walk-lend.flag`; the cave two runs a side in turn (a-1, b-2,
b-3, a-4; the first b-2 and b-3 refused at their start, the flag missing from `Run-StartupTrace.ps1`'s pattern, the game not
launched, run again), the High Wall and Anor Londo's hall one a side. The figures are the means of each place's hold rows
(`ab-harvest-t4a-hold.md`, `Harvest-I147AB.py --hold`: each event's rows from the first at 60 % of the run's largest, one more left
out; the final review's M1 and M2: the first table, `ab-harvest-t4a.md`, took the walk's columns from each run's last row, where
`i147-t4a-ropecave-b-2`'s gather rose to 1.58 then 1.80 ms, and its collect from whole runs whose first rows lie at the start place).

| place | lent / offered | collect A → B (sections) | the walk's gather and expansion A / B | static A / B | walk A / B | join wait A / B |
|---|---|---|---|---|---|---|
| Rope Bridge Cave | 1,096 / 1,096 a walk (1,773 / 1,773 at the hold) | 3.169 → 3.340 ms (A −5.1 %) | **0.81 / 1.11 ms** (A 0.82, 0.80; B 1.23, 0.98) | 1.68 / 1.62 | 3.00 / 3.19 ms | 0.03 / 0.07 |
| High Wall | 245 / 245 | 1.857 → 1.867 ms | 0.23 / 0.24 | 0.21 / 0.21 | 1.17 / 1.18 | 0.01 / 0.01 |
| Anor Londo's hall | 231 / 231 | 2.758 → 2.881 ms (2 rows a side) | 1.18 / 1.25 | 1.04 / 1.02 | 2.58 / 2.62 | 1.00 / 0.94 |

Every entity the main walk offered was paired (the ordered pass never lost its place); the wait for the lend 0.00 to 0.05 ms. The
lent / offered column is the whole runs' means (the hold's: 1,774, 267 and 230). The
guard (`i147-t4a-ropecave-g-5`, `record-revalidation.flag`): 128 checks of the rays' list against the serial walk, 0 mismatches
(3,567 candidates), the main walk's 128 clean too; in the hall's guard run the 4 logged checks are of walks before the hall (16 to 18
candidates), the hall's own (about 60) unlogged by design and clean (no mismatch row). The hall's runs do not see the same view:
the main view admits 313 models a collect in A against 376 in B at the hold (+20.1 %), so its comparisons carry that difference.

**Reading** (INFERRED from two runs a side in the cave, one elsewhere): in the cave the walk's gather and expansion fall by 27 %
(lower with lending in every hold row: A at most 0.84 ms, B at least 0.93; −17 to −34 % by pair of runs, −23 % without b-2's last two
rows, −24 % with the lend's wait counted), the static chunks move +4 %, the walk −6 % (A's and B's
runs overlap) and the collect −5.1 %, within the cave's run-to-run spread (B's two runs 3.52 and 3.16 ms): not shown.
The High Wall and the hall gain nothing: their main walk sees few of the rays' entities (245 and 231 of about 2,000 in the hall),
and the hall's join wait (1.0 ms, the walk the collect's longest part) stays. Kept: the walk's gather and expansion fall beyond their spread
where the view is dense, nothing traced changes (the guard), and the main walk's cost is unchanged within the noise; what weighs
now is the rays' static chunks and, in the hall, the rays' walk as a whole against the collect (H3).

## H3: the static instances kept by candidate (series h3b, `claude/r-i147-h3s`, not merged)

**The change** (`claude/r-i147-h3s`, measured at `59624c6c9`, `12_scene_collect.inc`, `NativeRtKeptStatic`): each static
instance of the rays' walk kept for the next walk with its candidate's identity, taken again while its receiver, storage, ready
structure (`RtModelBlas::StructureSerial`), programme channel, material set copy (its expiry, scene resets, withdrawn textures)
hold; the light set and lightmaps kept on their key bytes and generations; every per-walk input of [H3-INPUTS](H3-INPUTS.md) read
again (placement, scroll, skin colour, mask bytes, light key, animation rows, `NativeInstanceLighting`, `pass_row_scale`; the wind's
sets never kept). The walk before's entries are paired in order with this walk's candidates (8 ahead), through an index past a
miss. A revalidation turn every 512th walk (8th under `record-revalidation.flag`, then compared, `native_rt_kept_mismatch`);
`no-rt-kept.flag` keeps none; `native_rt_kept` rows.

**Step reviews** (step-reviewer): of `19b8d9fb8..d93d1e67a`, no High or Medium; Low L1 (the epoch read outside the table's
lock), L2 (untaken entries holding destroyed storages), L3 (the flag's side still doing part of the work), L4 (the identity made
twice), L6 (a generation copied, never compared): fixed (`59624c6c9`); L5 (a shadowed parameter, MSVC C4457) fixed before
(`d7dd81806`); L7 (the guard's bits 1 and 4 near-tautological): left, bits 2, 8 and 16 the real checks. Of the fixes
(`d7dd81806..59624c6c9`): no High or Medium; Low L-a (the generation compare true by construction), L-b (a stale comment), L-c
(the table held while the top level failed): fixed after the series (`b5f8a771e`, built and measured in « H3 after the pairing's fix »); L-d, L-e (leftover pairing work):
left.

**The runs** (OBSERVED, 2026-11-27 22:58 to 23:32, `build-h3c` = `59624c6c9`, its unit tests 194 PASS, the ASUS, -Measure,
1920x1080 windowed, the PC quiet, the saves restored at their hashes; `evidence/I-0147/artifacts/Run-SeriesH3b.ps1`,
`series-h3b.log`, tables `ab-harvest-h3b.md` and `ab-harvest-h3b-hold.md` (the hold's rows, used below), runs
`evidence/I-0066/artifacts/i147-h3b-*`, `i147-h3bhall-*`): A keeps (the default), B `no-rt-kept.flag`; the cave two runs a side in
turn, then a guard run; the High Wall and Anor Londo's hall one a side.

| place | hits / candidates a walk | collect A → B (sections) | static wall A / B | static parts summed A / B | pairing A | walk A / B | join wait A / B |
|---|---|---|---|---|---|---|---|
| Rope Bridge Cave | 2,942 / 3,567 | 3.387 → 3.537 ms (A −4.2 %) | **1.28 / 1.91 ms** | 2.89 / 3.70 ms | 0.44 ms | 3.25 / 3.37 ms | 0.06 / 0.04 |
| High Wall | 591 / 960 | 1.864 → 1.860 ms | 0.18 / 0.22 | 0.79 / 0.95 | 0.09 | 1.24 / 1.19 | 0.01 / 0.01 |
| Anor Londo's hall | 4,599 / 4,835 | 3.303 → 2.830 ms (A **+17 %**, 2 rows a side) | 0.85 / 1.03 | 3.38 / 4.65 | 0.48 | 3.13 / 2.60 | 1.57 / 0.92 |

In the summed parts the materials fall most (the cave 1.03 → 0.36 ms, the hall 1.11 → 0.33), then the ambient (1.57 → 1.23,
2.05 → 1.49); the storage part rises in the cave (0.66 → 0.88, the hold checks). The hall's main view admits 309 models a collect
in A against 369 in B, as in tranche 4a's hall runs. The index was built on 600 of 600 walks a row at
every place (`indexed_walks`). The guard: 2,510,413 comparisons in the cave (`i147-h3b-ropecave-g-5`), 1,040,157 in the hall
(`i147-h3bhall-m37hall-guard-1920x1080`), 0 mismatches.

**Reading**: the kept instances are exact (the guard) and cut the static chunks' wall time by 0.2 ms (the hall) to 0.6 ms (the
cave, −33 %), but the pairing, serial on the walk's thread, costs 0.41 to 0.48 ms a walk because its index is made at every walk
(OBSERVED); so the walk does not shorten, the cave's collect moves within its spread, and the hall's lengthens (+17 %, one run a
side, two rows: its size not established). That about 20 candidates a walk miss because their placement, part of the identity,
moves is INFERRED (the unpaired count, 3,567 − 3,545 at the cave's hold), not checked. Not kept as measured. The answer written after
the series (`b5f8a771e`): the placement out of the identity (nothing kept depends on it, it is read every walk) and the index made
only after 8 misses in a row; built and measured in « H3 after the pairing's fix » below.

## H3 after the pairing's fix (series h3c): refuted, not merged

After Thomas's pause of 2026-11-27 22:54 (workstream 12 alone once the optimisation ends), his « Termine ton travail »
(2026-11-28 15:13) let R finish I-0147: this series and the close, nothing more.

**The build** (`build-h3s1` = `f2abf4d90`, `b5f8a771e` with `main` merged in; 194 unit tests PASS, `evidence/I-0147/build-h3s1.log`).
Step review of `59624c6c9..b5f8a771e` (step-reviewer, 2026-11-28; its report not kept, this text its record): no High or Medium;
Low L1 (candidates missed before the index is made are not retried), L2 (one index slot per identity, the placement out of it), L3
(criterion 4 not measured), L4 (a long comment line): reuse or form only, left with the code on its branch. The judge-side changes
behind these runs, all on that branch only: Run-R7aGi's `nokept` mode (`no-rt-kept.flag`; its `guard` mode is `main`'s),
Run-StartupTrace's `no-rt-kept` token, and two thread-affinity entries (the mismatch rows' atomic budget, the `native_rt_kept`
row's sums).

**The runs** (OBSERVED, 2026-11-28 15:23 to 15:42, the ASUS, -Measure, 1920x1080 windowed, the PC quiet, the saves restored at
their hashes; `evidence/I-0147/artifacts/Run-SeriesH3c.ps1`, `series-h3c.log`, table `ab-harvest-h3c-hold.md` (the hold's rows),
runs `evidence/I-0066/artifacts/i147-h3c-*`, `i147-h3chall-*`): A keeps (the default), B `no-rt-kept.flag`, one run a side in the
cave and the hall, a guard run at each. The cave's figures are means of 10 rows a side (the walk's 11 and 10); the hall's of 2 rows a
side (the walk's 3). The runner's header (`Run-SeriesH3c.ps1`) still describes h3b's plan; its run list is the one above.

| place | pairing A | static parts summed A / B | static wall A / B | walk A / B | collect A / B | join wait A / B |
|---|---|---|---|---|---|---|
| Rope Bridge Cave | 0.083 ms (index made on 0 of 600 walks a row) | 2.62 / 3.11 ms (−16 %) | 1.55 / 1.68 ms | 3.07 / 2.99 ms | 3.20 / 3.17 ms | 0.04 / 0.02 |
| Anor Londo's hall | 0.090 ms (index 0) | 3.55 / 4.65 ms (−24 %) | 0.89 / 1.04 ms | 2.77 / 2.64 ms | 2.90 / 2.85 ms | 1.07 / 1.00 |

Every candidate paired (3,567 and 4,835 a walk), 2,942 and 4,599 hits. The guard: 2,556,865 comparisons in the cave
(`i147-h3c-ropecave-g-3`), 1,040,189 in the hall (`i147-h3chall-m37hall-guard-1920x1080`), 0 mismatches.

The walk's rows split (OBSERVED, `rt_walk rows`: the mean less its traversal, static and skinned parts): the remainder, the walk's
serial work outside those parts, is 0.367 ms with H3 against 0.179 without in the cave, 0.396 against 0.181 in the hall: longer by
0.19 and 0.22 ms, of which the pairing is 0.08 and 0.09 ms. h3b's rows show the same excess (0.13 ms in the cave, 0.21 in the hall,
0.02 at the High Wall), growing with the candidates.

**Reading** (one run a side): OBSERVED, the fix does what it was written for (the pairing from 0.44-0.48 to 0.08-0.09 ms, no
index made) and the kept instances stay exact; they take 0.5 to 1.1 ms of pool work off the static chunks, but the static wall gain
is 0.13 ms in the cave and 0.15 in the hall (h3b's cave −33 %, 1.28 / 1.91 ms, does not reproduce on this tree: 1.55 / 1.68, the
same 2,942 hits, the static chunks' code unchanged between `59624c6c9` and `b5f8a771e`; `main` merged in or the runs' spread,
not separated), and the walk's serial remainder grows by 0.19 to 0.22 ms. So the walk is 0.08 and 0.13 ms longer with H3 (within
one run's spread, h3b's two cave A runs 0.31 ms apart), the collect 1 to 2 % shorter (within the spread), the hall's join 1.00 →
1.07 ms, the direction the longer walk predicts. INFERRED: the excess beyond the pairing is a cost per candidate on the walk's
thread (the kept table's resize, swap and release), not timed. **Refuted as implemented at `b5f8a771e`** under the CONTRACT's rule:
no net gain, its serial per-walk work at least its static wall gain. The code stays on `claude/r-i147-h3s`, not merged;
[H3-INPUTS](H3-INPUTS.md), these runs and the remainder above (the lever of a later try) are its record (workstream 15, D-0304).

## Pictures

Each A/B pair's two hold pictures (OBSERVED, `evidence/I-0147/artifacts/pictures/compare.md`, side by sides there): the mean
absolute difference between A and B is 0.9 to 3.2 levels a channel, of the order of one run's own two holds 30 s apart (0.9 to
4.1 at the same places); the mean luma within 0.9 level. In the cave the A/B difference (2.4 to 2.7) is above its runs' own (1.2
to 1.8): its difference picture lies on the sky through the opening, the bonfire's glow on the character and the image's noise,
no surface or model (read from that one picture, `i147-t23-ropecave-AB-4.png`, not a masked measure); tranche 1's cave pair
(`main` against tranche 1) shows the same excess (2.4 to 2.7 against 1.3 to 1.8), a run-to-run difference of the travel's arrival.

## Reviews at the merge

**Final review** (final-reviewer, `main...27ff2bcab`): no High. Medium M1 (the revalidation excused a newer cloth copy, so a stale
cloth restream would never show): fixed `90835ffae` (a main collect reads each cloth copy once, `NativeClothMemo`; the comparison
whole again), its step review below. Medium M2 (tranche 3's gain not isolated, the after run including tranche 2): the RESULT
says so (« Tranche 3 »). Low L1 (`SharedBlocksBuilt`'s definition), L9 (the carry's premise untested), L10 (the guard's period in a
comment): fixed `90835ffae`; L2 (files listed though unchanged), L3 (`status.json`), L4 (STATE's figures read as one baseline), L5
(pictures): fixed in the records (`7f88e5e52`, « Pictures »); L6 (the mesh set copied at each restream), L8 (FaceGen): « Next »;
L7 (the split's branch when the profile is off): stated in « Uncertainty »; L10's unreachable fallback in `NativeScenePack` left
(the same ranges either way); L11 (no build of the merged head): `build-final2` (`90835ffae`, its tests passed).

**Step review of `90835ffae`** (step-reviewer, `27ff2bcab..90835ffae`): no High or Medium. Low L1 (the memo's lock held during a
first lookup's `cloth_stream_lock`: time only, no worse than before) and L2 (the memo held with the scene, the unbound copies'
versions a little longer): left, stated here. It notes the one latency change: an upload landing between a record's check and a
fresh admission of the same model in one collect (a revalidation or a streams refusal) is drawn a collect later.

**Integrity review** (integrity-reviewer, `main...7f88e5e52`): High H1 (« the guard clean » rested on a run whose comparison
excused cloth copies; the merged comparison never ran in game): the guard run on the merged code below. Medium M1 (the measured
binary predates `NativeClothMemo`) and M2 (the guard run's build and flags not named): stated (« Conclusion », « Tranche 2 »).
Low L1 (the High Wall's +3.3 % left out of the conclusion), L2 (the « before » claim's source), L3 (the test's build), L4 (figures
and a picture read by eye): fixed in this text.

**Guard run on the merged code** (`i147-final-guard-highwall-6`, 2026-11-27 14:24, `build-final2` = `90835ffae`'s code,
`record-revalidation.flag`, the High Wall, no `-Measure`): 6,600 collects, 208,706 revalidations, 0 `native_model_record_mismatch`
rows, 88,641 `restreamed`, 17 `streams`; the save restored at its hash. The tree with E's tranche 45 merged in (`1a9e38781`)
built with its unit tests passing (`build-final3`).

**After the merge** (`b61990f4c`): the launcher rebuilt with its tests; the start check (`start-b61990f4c`, 14:40) passed
(`evidence/I-0147/start-check-b61990f4c.log`: its evaluation rerun on the run's evidence, the hidden run's output lost; the
controller's exit 0x00000000). The disk rotation (`Clear-DiskCache.ps1 -Apply`): 14 build folders and 305 raw frame folders,
7.9 GB, 458.8 GB free.

**After the merge of « Next »** (`5b603cb55`): the launcher rebuilt with its tests (195 PASS); the start check (`start-5b603cb55`,
17:20) passed (`evidence/I-0147/start-check-5b603cb55.log`). The disk rotation: 3 build folders and 45 raw frame folders, 0.7 GB,
452.6 GB free.

**Final review of « Next »** (final-reviewer, `main...e014f1c24`): no High. Medium M1 (H3 and tranche 4 set aside on the premise
that the walk is off the critical path, while its static chunks share the collect's pool: step 4's S2 −18.7 %; closing step 2
without them changes D-0255's scope): the reading corrected, H3 and tranche 4 left open (« Next »), I-0147 and step 2 stay open.
Medium M2 (the −41 % credited to step 1 alone, the planned A runs not run): restated with what the B build carries, the dropped
runs named. Medium M3 (the last 600-walk window reported as the whole run): the means of the rows past the first two (the cave's then
still mixed the start place's: tranche 4a's final review M2, the hold's rows since). Medium M4
(the six laps in every `-Measure` run): removed (`f36742913`), the comparability break stated. Low L1 (`rays_wait_ms`'s ranges),
L2 (the counter's event name, `facegen`'s meaning, the face rows' count), L3 (the cause in the code and the RESULT), L4 (stale
text, « Evidence », « Artifacts »), L5 (STATE's figures, the closing records), L7 (the probes' cause): fixed in the records; L6 (two
places for slot 0): left, stated in « Uncertainty ».

**Step review of the laps' removal** (step-reviewer, `e014f1c24..f36742913`): no High or Medium. Low L1 (the shards' comment
quoted the removed split's figures as current and the lock as the proven cause): fixed (`ee1f84885`). `build-n5` = `f36742913`, its unit
tests passed; the head's code differs from it by that comment.

**Integrity review of « Next »** (integrity-reviewer, `main...b2cc92076` with this section): no High, nothing weakened (no test,
tolerance, gate or harvest script changed; the counters' changes stated; the guard compares both sets' slot 0 whole; no key to one
scene; the A and B runs' arguments identical). Medium 1 (the −41 % credited to steps 1 and 2 while B carries `NativeClothMemo` and
`main` too, the isolating A runs dropped): restated in the Conclusion, their share not measured. Low 2 (the cave's +3.3 % left out
of the Conclusion), 3 (the guard's 324,642 revalidations on `build-n2`, before `f6f353159`), 4 (step 4's figures with the laps on
both sides; STATE without the spread), 5 (the Vordt witness not recorded), 7 (`build-n2` holds `199e45654`'s rename): fixed in the
records. Low 6 (`build-n5`'s tests unfinished when cited): its log ends `exit 0`, 195 PASS. Then `main` merged again (`dca0a81c6`,
workstream 12's tranche 2 steps 4 and 5), built `build-n6` (195 PASS), the cape witness run on it (« Witnesses (D-0314) »).

**Final review of tranche 4a** (final-reviewer, `main...8a77f2c06`): no High, the code held (the lent list, its lifetime and
threads, the main walk unchanged, the flag's old path, the validated block untouched). Medium M1 (the walk's figures from each
run's last row, one B run's last rows outliers) and M2 (the cave's collect from whole runs mixing the start place's rows, H3's
sizing diluted): restated on the hold's rows (`Harvest-I147AB.py --hold`; « Tranche 4a », « H3's sizing », « H3 », « Next »,
the Conclusion, STATE). Low L1 (« traversal » for the gather and expansion), L4 (the guard's claim scoped), L5 (the hall's guard
checks), L6 (the hall's runs admit different counts), L7 (H3's table in one window), L8 (STATE's workstream row), L9 (« Evidence »,
« Artifacts », `status.json`, the lend states never run): fixed in the records; L3 (a stale comment): fixed; L2 (`lend_state` 2
for late valid lists): left, a row field only (« Uncertainty »). `build-t4m` = `8a77f2c06`, its unit tests 194 PASS; the head
differs from it by the records and that comment.

**Integrity review of tranche 4a** (integrity-reviewer, `main...d0fc0cf30`): nothing weakened (the guard's serial walk built
apart, no test, tolerance or gate changed, the A/B arguments identical but the flag, the `--hold` rule the same on both sides and
as described). High (under the contract's rule: two judge-side changes unstated, the allow list's `lend_wait_sum` and the runner's
`nolend`): stated in « Tranche 4a ». Medium M1 (STATE's −42 %): restated. Low L1 (whole-run columns labelled the hold's), L2 (the
−27 %'s dependence on one run), L3 (the wait's range), L4 (a code reading labelled OBSERVED), L5 (H3's sizing's pool figures):
fixed in this text; L6 (STATE written as merged before the merge): left, the merge's own checkpoint.

**After the merge of tranche 4a** (`ce300c394`): the launcher rebuilt with its tests (194 PASS,
`evidence/I-0147/launcher-ce300c394.log`); the start check (00:34) passed (`evidence/I-0147/start-check-ce300c394.log`, restored).
The disk rotation: nothing older than its limits (426.7 GB free).

**Final review of the close** (final-reviewer, `main...555b1f1f4`): every figure matched its evidence. High H1 (`status.json`'s
state `closed`, refused by Test-Project): `complete`, the index row with it. Medium M1 (the walk's serial remainder unnamed, h3b's
−33 % not reconciled), M2 (tranche 4b's DXR ordering claim), M3 (STATE dropping Thomas's pause), M4 (the probes' lead orphaned):
fixed in « H3 after the pairing's fix », « Next », STATE and ROADMAP workstream 7 step 4. Low L1 to L7 (stale h3b text, evidence
names and row counts, wording, timestamps, STATE's branch row, ROADMAP 15 and the survey's item 3, the judge-side changes): fixed
in the records. **Integrity review of the close** (integrity-reviewer, same range): nothing weakened, no figure more favourable than
its evidence; Low L1 (the step review's report not kept), L2 (as M2): fixed; L3 (« the PC quiet » a statement, not a measure,
as in every series here): left.

## Evidence

- `evidence/I-0147/journal-costs/` (the costs before any change), `evidence/I-0147/build-t1c/`, `build-t2d/`, `build-n2` to
  `build-n6`, `build-t4a2`, `build-h3c`, `build-h3s1` and `build-t4m` (the builds and their tests), `evidence/I-0147/artifacts/` (the plans `ab-plan*.md`, the harvest script and tables
  `ab-harvest*.md`, the witnesses' pictures), `evidence/I-0066/artifacts/i147-*` (the runs).

## Next

Closed 2026-11-28 (workstream 7 step 2). Left to later workstreams:
- H3's code (`claude/r-i147-h3s`, `b5f8a771e`) and tranche 4b go to workstream 15 (D-0304, the end's re-optimisation), where
  the walk's own length matters (an uncapped rate, frame generation). Tranche 4b was not made: the `rt_scene` GPU zone it would cut
  is 0.3 to 0.8 ms of 14 to 24 ms frames (OBSERVED) and holds the skinned structures' builds and refits too, so an update in place
  would save at most part of it (INFERRED). Its constraints (the source built to allow updates, the same flags and instance count,
  a count held by masked padding as arrivals and the skinned and wind lists change) were not checked against the DXR specification here.
- Anor Londo's hall is bound by its GPU (19 to 24 ms a frame, the reflection pass 14.6 to 18.9 ms, « H3's sizing »): workstream
  15's fewer rays.
- Outside this investigation's scope (a change of what is traced, R's): the traced probes start their rays where they leave the
  probe's box (`ProbeExit`, `rt_reflect.hlsl:1050`); 15 to 17 % of the probes' rays meet nothing at Firelink, mean direction
  y −0.71 to −0.73 (OBSERVED by workstream 12, `build-t2j`, the `native_rt_sky_witness_probes` rows of
  `i144-t2j-firelink-nat-skyw`): that a box reaching under the floor sends its downward rays from beneath the slab is INFERRED from
  the shader's reading. Leads: the origin inside the box at the point nearest the surfaces, or the start bounded by the object's
  box rather than its exit. Carried by ROADMAP workstream 7 step 4.

## Uncertainty / unresolved questions

- One run a side per place, and one build's runs at one place spread by up to 14.5 % (`build-t1c` at the High Wall: 3.665 ms in
  `i147-ab-highwall-b-3`, 3.200 ms in `i147-t23-highwall-a-1`; 5 % in the cave): tranche 1's High Wall result (+3.3 %) is noise,
  tranche 3's share unknown; the −31 % and −28 % stand beyond that spread. The FaceGen-streamed heads' records rest on the Vordt
  witness (« Witnesses (D-0314) »), one run a side, by eye and whole-capture luma only. The slot 0 has two places (a mesh's own fields until the
  record's first restream, the set's list after), read through `GeometryOf`: a new reader of `mesh.geometry` would compile and read
  an empty binding for a restreamed record (the final review's L6, left: filling the list at every admission costs every model). The three render sizes of a control run were not run (no draw or trace changes by design; the merge's start check
  launches the game).

- Tranche 4a's lend states 2 (closed without lists) and 3 (not valid) never ran in game (every row `lend_state` 1): their paths
  rest on the code's reading. A wait that times out just as the main walk closes may report 2 for lists that were valid but late
  (a row field only: the walk expands everything itself either way; the final review's L2, left).

## Artifacts produced or modified

- `native/content/shader_constants.h`, `native/frame/register_plan_test.cpp`, `native/frame/game_bootstrap/05_selected_scene.inc`,
  `08_model_programmes.inc`, `09_model_admission.inc`, `12_scene_collect.inc`, `13_model_frame_inputs.inc`, `13b_prepare_model_frame.inc`, `01_state.inc`,
  `07_scene_lighting.inc`, `native/frame/collect_profile.h`, `scripts/thread-affinity-allow.json`,
  `investigations/I-0066-independent-native-startup/Run-StartupTrace.ps1`, `investigations/I-0126-rt-gi/Run-R7aGi.ps1`,
  [H3-INPUTS](H3-INPUTS.md).
