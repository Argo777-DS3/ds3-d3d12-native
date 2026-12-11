[CmdletBinding()]
param(
    # D-0314: the gate's own test (I-0140 tranche 46's integrity review M1). A scratch repository under the temporary folder, a
    # copy of scripts/Test-ValidatedMarks.ps1 in it, a merge base with two marks (a function, an END-bounded range) and one branch
    # per case, each with the exit code the gate must give and, for a failing case, a text its output must hold (why it fails:
    # a crash also exits 1). Test-Project -MergeGate runs it; it prints one line per case and FAIL with exit 1 when a case gives
    # another code or lacks its text. The scratch repository is removed at the end. D-0317: a FIXED mark in native/f.cpp and a
    # RETEST.md at the merge base, and the cases that run the gate with -Kind FIXED.
    [switch]$Keep
)

$ErrorActionPreference = 'Stop'
$gate = Join-Path $PSScriptRoot 'Test-ValidatedMarks.ps1'
$root = Join-Path ([System.IO.Path]::GetTempPath()) ("validated-fixture-" + [guid]::NewGuid().ToString('N').Substring(0, 8))
$utf8 = [System.Text.UTF8Encoding]::new($false)
function Set-Text([string]$Path, [string]$Text) {
    $full = Join-Path $root $Path; $folder = Split-Path -Parent $full
    if (-not (Test-Path -LiteralPath $folder)) { New-Item -ItemType Directory -Path $folder | Out-Null }
    [System.IO.File]::WriteAllText($full, $Text.Replace("`r`n", "`n"), $utf8)
}
function Get-Text([string]$Path) { return [System.IO.File]::ReadAllText((Join-Path $root $Path), $utf8) }
function Invoke-Scratch([string[]]$Arguments) {
    $output = & git -C $root -c core.autocrlf=false -c user.name=fixture -c user.email=fixture@localhost @Arguments 2>&1
    if ($LASTEXITCODE) { throw "git $($Arguments -join ' ') failed: $($output -join "`n")" }
}

$base = @'
int A(int x){ return x+1; }
// VALIDATED(K 1, 2026-01-01): a run command, its value 1.
int F(int n){ return Lookup(n,"LightSet",0x1F); }
int G(int x){ return x+2; }
void H(int* p){
    p[0]=1;
    // VALIDATED(K 2, 2026-01-01): a run command, its value 2.
    p[1]=Strength(p[0],0x40);
    p[2]=3;
    // VALIDATED-END(K 2)
    p[3]=4;
}
'@
# D-0317: the FIXED kind's base (a function, a key whose name begins with another's, an END-bounded range).
$fixedBase = @'
// FIXED(K 5, 2026-01-03): RETEST row 5, the fixture's witness.
int P(int n){ return Pick(n,"Fixed",0x2A); }
// FIXED(K 55, 2026-01-03): RETEST row 55, a key whose name begins with K 5.
int P55(int n){ return Pick(n,"Other",0x55); }
void R(int* p){
    p[0]=1;
    // FIXED(K 7, 2026-01-03): RETEST row 7, an END-bounded range.
    p[1]=Mix(p[0],0x70);
    p[2]=3;
    // FIXED-END(K 7)
    p[3]=4;
}
'@
$trace5 = "FIXED-TOUCHED(K 5): the fixture changes its constant, witness not rerun.`n"
$row5 = "| FIXED-TOUCHED(K 5) | row 5 | fixture | its constant |`n"
function Add-Row([string]$Row) {   # after the first table's delimiter row (the « Touched since the fix » section's)
    $text = Get-Text '.project/RETEST.md'; $delimiter = "|---|---|---|---|`n"; $at = $text.IndexOf($delimiter) + $delimiter.Length
    Set-Text '.project/RETEST.md' $text.Insert($at, $Row) }
function Add-Trace([string]$Line) { Set-Text 'investigations/I-1/RESULT.md' ((Get-Text 'investigations/I-1/RESULT.md') + $Line) }
$cases = @(
    @{ Name = 'outside'; Expect = 0; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('return x+2;', 'return x+3;')) } }
    @{ Name = 'inside'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E')) } }
    @{ Name = 'case'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('"LightSet"', '"lightset"')) } }
    @{ Name = 'insert-in-range'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("    p[2]=3;`n", "    p[2]=3;`n    p[5]=0;`n")) } }
    @{ Name = 'end-moved'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("    p[2]=3;`n    // VALIDATED-END(K 2)`n", "    // VALIDATED-END(K 2)`n    p[2]=3;`n")) } }
    @{ Name = 'mark-removed'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("// VALIDATED(K 1, 2026-01-01): a run command, its value 1.`n", '')) } }
    @{ Name = 'moved-intact'; Expect = 0; Edit = {
        $text = Get-Text 'native/a.cpp'; $block = "// VALIDATED(K 1, 2026-01-01): a run command, its value 1.`nint F(int n){ return Lookup(n,`"LightSet`",0x1F); }`n"
        Set-Text 'native/a.cpp' $text.Replace($block, ''); Set-Text 'native/b.cpp' $block } }
    @{ Name = 'copy-under-if0'; Expect = 1; Match = 'a copy[\s\S]*FAIL:'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp') + "#if 0`nint F(int n){ return Lookup(n,`"LightSet`",0x1F); }`n#endif`n") } }
    @{ Name = 'new-key'; Expect = 0; Edit = { Set-Text 'native/c.cpp' "// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n" } }
    @{ Name = 'malformed'; Expect = 1; Match = 'does not parse'; Edit = { Set-Text 'native/c.cpp' "// Validated(K 3, 2026-01-02): a run.`nint J(){ return 7; }`n" } }
    @{ Name = 'orphan-end'; Expect = 1; Match = 'no mark of its key ends'; Edit = { Set-Text 'native/c.cpp' "int J(){ return 7; }`n// VALIDATED-END(K 9)`n" } }
    @{ Name = 'answered'; Expect = 0; Match = '; answered'; Edit = {
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' ((Get-Text 'investigations/I-1/RESULT.md') + "VALIDATED-RERUN(K 1): run fixture-1 on build fixture, value 1.`n") } }
    @{ Name = 'answered-in-part'; Expect = 0; Match = '; answered'; Edit = {   # D-0343: a split RESULT's part carries the trace
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT-02-T2.md' "VALIDATED-RERUN(K 1): run fixture-1 on build fixture, value 1.`n" } }
    @{ Name = 'split-moves-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = {   # D-0343: an old trace moved into a part answers nothing
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "VALIDATED-RERUN(K 1): an earlier merge's rerun, run old-1, value 1.`n" } }
    @{ Name = 'split-moves-old-answer-colour'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Config = 'color.ui=always'; Edit = {   # the base's grep under a colour setting
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "- VALIDATED-RERUN(K 1): an earlier merge's rerun, run old-1, value 1.`n" } }
    @{ Name = 'split-rewraps-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = {   # an old trace re-wrapped behind other words
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> The step's rerun: VALIDATED-RERUN(K 1): an earlier merge's rerun,`n  run old-1, value 1.`n" } }
    @{ Name = 'split-moves-two-old-answers'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "VALIDATED-RERUN(K 2): another earlier rerun, run old-2, value 2.`n" }; Edit = {   # the second base trace too
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("    p[2]=3;`n", "    p[2]=4;`n"))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "- VALIDATED-RERUN(K 1): an earlier merge's rerun, run old-1, value 1.`n- VALIDATED-RERUN(K 2): another earlier`n  rerun, run old-2, value 2.`n" } }
    @{ Name = 'split-unquotes-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n> run old-q, value 1.`n" }; Edit = {   # a quoted base trace re-wrapped by a split
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "- VALIDATED-RERUN(K 1): an earlier quoted rerun, run old-q, value 1.`n" } }
    @{ Name = 'split-unquotes-nested-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "- A note:`n  > > VALIDATED-RERUN(K 1): an earlier nested`n  > >rerun, run old-n,`n  >> value 1.`n" }; Edit = {   # nested quote markers inside a list item
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> VALIDATED-RERUN(K 1): an earlier nested rerun, run old-n, value 1.`n" } }
    @{ Name = 'split-joins-quoted-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n> run old-q, value 1.`n" }; Edit = {   # the quoted lines joined with their markers kept
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> VALIDATED-RERUN(K 1): an earlier quoted rerun, > run old-q, value 1.`n" } }
    @{ Name = 'quoted-base-new-answer'; Expect = 0; Match = '; answered'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n> run old-q, value 1.`n" }; Edit = {   # a new answer beside a quoted old trace of its key
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Add-Trace "> VALIDATED-RERUN(K 1): run fixture-q on build fixture, value 1.`n" } }
    @{ Name = 'split-joins-some-quoted-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n> run old-q,`n> value 1.`n" }; Edit = {   # three quoted lines, two joined with a marker kept
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> VALIDATED-RERUN(K 1): an earlier quoted rerun, > run old-q, value 1.`n" } }
    @{ Name = 'split-quotes-plain-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = {   # the base's plain trace quoted, a marker kept inside
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> VALIDATED-RERUN(K 1): an earlier merge's rerun, > run old-1, value 1.`n" } }
    @{ Name = 'split-respaces-quoted-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n>run old-q, value 1.`n" }; Edit = {   # a marker without its space joined with one
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> VALIDATED-RERUN(K 1): an earlier quoted rerun, > run old-q, value 1.`n" } }
    @{ Name = 'split-unnests-quoted-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "> > VALIDATED-RERUN(K 1): an earlier nested rerun,`n> > run old-n, value 1.`n" }; Edit = {   # a nested quote joined at one level
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> VALIDATED-RERUN(K 1): an earlier nested rerun, > run old-n, value 1.`n" } }
    @{ Name = 'split-glues-quoted-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n>run old-q, value 1.`n" }; Edit = {   # a marker glued to the word before it
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "> VALIDATED-RERUN(K 1): an earlier quoted rerun,>run old-q, value 1.`n" } }
    @{ Name = 'split-bolds-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = {   # the base's plain trace emphasised
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "- **VALIDATED-RERUN(K 1):** an earlier merge's rerun, run old-1, value 1.`n" } }
    @{ Name = 'quoted-base-new-answer-gt'; Expect = 0; Match = '; answered'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n> run old-q, value 1.`n" }; Edit = {   # a new answer holding « > » beside a quoted old trace
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Add-Trace "VALIDATED-RERUN(K 1): run fixture-g on build fixture, delta > 0 -> value 1.`n" } }
    @{ Name = 'new-answer-plus-item'; Expect = 0; Match = '; answered'; Pre = { Add-Trace "> VALIDATED-RERUN(K 1): an earlier quoted rerun,`n> run old-q, value 1.`n" }; Edit = {   # a new answer written as a « + » list item
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Add-Trace "+ VALIDATED-RERUN(K 1): run fixture-p on build fixture, value 1.`n" } }
    @{ Name = 'split-ticks-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = {   # a backtick pair glued to punctuation
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "- VALIDATED-RERUN(K 1): an earlier merge's rerun, run ``old-1``, value 1.`n" } }
    @{ Name = 'split-bolds-old-value'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = {   # bold on a value before a full stop
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "- VALIDATED-RERUN(K 1): an earlier merge's rerun, run old-1, value **1**.`n" } }
    @{ Name = 'split-unbolds-old-token'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "**VALIDATED-RERUN(K 2)**: an earlier bold rerun, run old-b, value 2.`n" }; Edit = {   # the base's bold token dropped
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("    p[2]=3;`n", "    p[2]=4;`n"))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "VALIDATED-RERUN(K 2): an earlier bold rerun, run old-b, value 2.`n" } }
    @{ Name = 'split-unescapes-old-answer'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Pre = { Add-Trace "VALIDATED-RERUN(K 2): an earlier rerun of rt\_fog, run old-e, value 2.`n" }; Edit = {   # a markdown escape dropped
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("    p[2]=3;`n", "    p[2]=4;`n"))
        Set-Text 'investigations/I-1/RESULT.md' "# I-1`n"
        Set-Text 'investigations/I-1/RESULT-01-T1.md' "VALIDATED-RERUN(K 2): an earlier rerun of rt_fog, run old-e, value 2.`n" } }
    @{ Name = 'answer-not-a-part'; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = {   # only RESULT.md and RESULT-<nn>-*.md
        Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E'))
        Set-Text 'investigations/I-1/RESULT-HISTORY.md' "VALIDATED-RERUN(K 1): run fixture-1 on build fixture, value 1.`n"
        Set-Text 'investigations/I-1/old/RESULT-01-T1.md' "VALIDATED-RERUN(K 1): run fixture-1 on build fixture, value 1.`n" } }
    @{ Name = 'witness-band'; Expect = 1; Match = 'its entry in[\s\S]*FAIL:'; Edit = { Set-Text 'scripts/Invoke-ValidatedWitness.ps1' ((Get-Text 'scripts/Invoke-ValidatedWitness.ps1').Replace('High = 50', 'High = 90')) } }
    @{ Name = 'commented-out'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("    // VALIDATED(K 2,", "    /*`n    // VALIDATED(K 2,").Replace("    // VALIDATED-END(K 2)`n", "    // VALIDATED-END(K 2)`n    */`n")) } }
    @{ Name = 'if0-region'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/c.cpp' "#if 0`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n#endif`n" } }
    @{ Name = 'if-false'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/c.cpp' "#if false // off`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n#endif`n" } }
    @{ Name = 'nested-in-if0'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/c.cpp' "#if 0`n#ifdef X`nint Y();`n#endif`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n#endif`n" } }
    @{ Name = 'elif0'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/c.cpp' "#if 1`nint Y();`n#elif 0`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n#endif`n" } }
    @{ Name = 'directive-comment'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/c.cpp' "#if 1`n#endif /* begins`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n*/`n" } }
    @{ Name = 'live-else-of-if0'; Expect = 0; Edit = { Set-Text 'native/c.cpp' "#if 0`nint Y();`n#else`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n#endif`n" } }
    @{ Name = 'prose-in-comment'; Expect = 0; Edit = { Set-Text 'native/c.cpp' "/* the block validated (in play) by Thomas */`nint J(){ return 7; }`n" } }
    @{ Name = 'line-contains-first'; Expect = 0; Edit = { Set-Text 'native/c.cpp' "// int F(int n){ return Lookup(n,`"LightSet`",0x1F); }`nint K(){ if(1){ int F2(int n); } return 0; }`n" } }
    @{ Name = 'ifdef-region'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("// VALIDATED(K 1,", "#ifdef NEVER_DEFINED`n// VALIDATED(K 1,").Replace("int G(int x)", "#else`nint F(int n){ return 0; }`n#endif`nint G(int x)")) } }
    @{ Name = 'if-paren0'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/c.cpp' "#if (0)`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n#endif`n" } }
    @{ Name = 'digit-separator'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/c.cpp' "int N=1'000; /*`n// VALIDATED(K 3, 2026-01-02): a run command, its value 3.`nint J(){ return 7; }`n*/`n" } }
    @{ Name = 'else-of-if0'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("// VALIDATED(K 1,", "#if 0`nint F(int n){ return 0; }`n#else`n// VALIDATED(K 1,").Replace("int G(int x)", "#endif`nint G(int x)")) } }
    @{ Name = 'moved-plus-copy'; Expect = 1; Match = 'not found unchanged'; Edit = {
        $text = Get-Text 'native/a.cpp'; $block = "// VALIDATED(K 1, 2026-01-01): a run command, its value 1.`nint F(int n){ return Lookup(n,`"LightSet`",0x1F); }`n"
        Set-Text 'native/a.cpp' $text.Replace($block, ''); Set-Text 'native/b.cpp' ($block + "// VALIDATED(K 1, 2026-01-01): a run command, its value 1.`nint F2(int n){ return Lookup(n,`"LightSet`",0x1E); }`n") } }
    @{ Name = 'char-quote'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("// VALIDATED(K 1,", "char q='`"'; /*`n// VALIDATED(K 1,").Replace("int G(int x)", "*/`nint G(int x)")) } }
    @{ Name = 'string-slashstar'; Expect = 0; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("int A(int x)", "const char* s=`"/*`";`nint A(int x)")) } }
    @{ Name = 'same-file-marked-copy'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp') + "`n// VALIDATED(K 1, 2026-01-01): a run command, its value 1.`nint F3(int n){ return Lookup(n,`"LightSet`",0x1E); }`n") } }
    @{ Name = 'mark-after-code'; Expect = 1; Match = 'does not parse'; Edit = { Set-Text 'native/c.cpp' "int J(){ return 7; } // VALIDATED(K 3, 2026-01-02): a run command, its value 3.`n" } }
    @{ Name = 'prose-continuation'; Expect = 0; Edit = { Set-Text 'native/c.cpp' "/* the block was`n   validated (in play) */`nint J(){ return 7; }`n" } }
    @{ Name = 'prose-after-slashstar'; Expect = 0; Edit = { Set-Text 'native/c.cpp' "/* validated (in play) */`nint J(){ return 7; }`n" } }
    @{ Name = 'mark-after-slashstar'; Expect = 1; Match = 'does not parse'; Edit = { Set-Text 'native/c.cpp' "/* // VALIDATED(K 3, 2026-01-02): a run command, its value 3. */`nint J(){ return 7; }`n" } }
    @{ Name = 'colour-always'; Expect = 1; Match = 'not found unchanged'; Config = 'color.ui=always'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E')) } }
    # D-0317: the FIXED kind (-Kind FIXED), its block in native/f.cpp; a touch needs FIXED-TOUCHED(<key>): in a RESULT and in RETEST's
    # section « Touched since the fix »; each kind guards its own marks only.
    @{ Name = 'fixed-other-kind'; Expect = 0; Edit = { Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')) } }
    @{ Name = 'fixed-inside'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING its RESULT line and a row the branch adds'; Edit = { Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')) } }
    @{ Name = 'fixed-mark-removed'; Kind = 'FIXED'; Expect = 1; Match = 'not found unchanged'; Edit = { Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace("// FIXED(K 5, 2026-01-03): RETEST row 5, the fixture's witness.`n", '')) } }
    @{ Name = 'fixed-result-only'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B'))
        Set-Text 'investigations/I-1/RESULT.md' ((Get-Text 'investigations/I-1/RESULT.md') + "FIXED-TOUCHED(K 5): the fixture changes its constant, witness not rerun.`n") } }
    @{ Name = 'fixed-row-elsewhere'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B'))
        Set-Text 'investigations/I-1/RESULT.md' ((Get-Text 'investigations/I-1/RESULT.md') + "FIXED-TOUCHED(K 5): the fixture changes its constant, witness not rerun.`n")
        Set-Text '.project/RETEST.md' ((Get-Text '.project/RETEST.md') + "| FIXED-TOUCHED(K 5) | row 5 | fixture | its constant |`n") } }
    @{ Name = 'fixed-answered'; Kind = 'FIXED'; Expect = 0; Match = '; answered'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B'))
        Set-Text 'investigations/I-1/RESULT.md' ((Get-Text 'investigations/I-1/RESULT.md') + "FIXED-TOUCHED(K 5): the fixture changes its constant, witness not rerun.`n")
        Add-Row $row5 } }
    @{ Name = 'fixed-malformed'; Kind = 'FIXED'; Expect = 1; Match = 'does not parse'; Edit = { Set-Text 'native/g.cpp' "// Fixed(K 6, 2026-01-04): a row.`nint Q(){ return 8; }`n" } }
    @{ Name = 'validated-under-fixed'; Kind = 'FIXED'; Expect = 0; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E')) } }
    @{ Name = 'fixed-end-insert'; Kind = 'FIXED'; Expect = 1; Match = 'K 7 [\s\S]*not found unchanged'; Edit = { Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace("    p[2]=3;`n", "    p[2]=3;`n    p[5]=0;`n")) } }
    @{ Name = 'fixed-end-outside'; Kind = 'FIXED'; Expect = 0; Edit = { Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('p[3]=4;', 'p[3]=5;')) } }
    @{ Name = 'fixed-orphan-end'; Kind = 'FIXED'; Expect = 1; Match = 'no mark of its key ends'; Edit = { Set-Text 'native/g.cpp' "int Q(){ return 8; }`n// FIXED-END(K 9)`n" } }
    @{ Name = 'fixed-moved-intact'; Kind = 'FIXED'; Expect = 0; Edit = {
        $block = "// FIXED(K 5, 2026-01-03): RETEST row 5, the fixture's witness.`nint P(int n){ return Pick(n,`"Fixed`",0x2A); }`n"
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace($block, '')); Set-Text 'native/h.cpp' $block } }
    @{ Name = 'fixed-copy-if0'; Kind = 'FIXED'; Expect = 1; Match = 'a copy[\s\S]*FAIL:'; Edit = { Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp') + "#if 0`nint P(int n){ return Pick(n,`"Fixed`",0x2A); }`n#endif`n") } }
    @{ Name = 'fixed-hidden'; Kind = 'FIXED'; Expect = 1; Match = 'hidden inside'; Edit = { Set-Text 'native/g.cpp' "/*`n// FIXED(K 6, 2026-01-04): a row.`nint Q(){ return 8; }`n*/`n" } }
    @{ Name = 'fixed-prefix-key'; Kind = 'FIXED'; Expect = 1; Match = 'K 5 \(.*MISSING its RESULT line and a row'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B'))
        Add-Trace "FIXED-TOUCHED(K 55): the fixture changes another key's constant."; Add-Row "| FIXED-TOUCHED(K 55) | row 55 | fixture | another key |`n" } }
    @{ Name = 'fixed-prefix-key-reverse'; Kind = 'FIXED'; Expect = 1; Match = 'K 55 \(.*MISSING its RESULT line and a row'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x55', '0x56')); Add-Trace $trace5; Add-Row $row5 } }
    @{ Name = 'fixed-row-only'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING its RESULT line \(its RETEST row is there\)'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Row $row5 } }
    @{ Name = 'fixed-short-reason'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING its RESULT line'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace "FIXED-TOUCHED(K 5): short`n"; Add-Row $row5 } }
    @{ Name = 'fixed-row-comment'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace $trace5; Add-Row "<!-- FIXED-TOUCHED(K 5) -->`n" } }
    @{ Name = 'fixed-second-section'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace $trace5
        Set-Text '.project/RETEST.md' ((Get-Text '.project/RETEST.md') + "`n## Touched since the fix`n`n| Key | Row | Branch | Why |`n|---|---|---|---|`n$row5") } }
    @{ Name = 'fixed-base-row-copied'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Pre = { Add-Trace $trace5; Add-Row $row5 }; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace "FIXED-TOUCHED(K 5): a second change of its constant, not rerun.`n"
        Set-Text '.project/RETEST.md' ((Get-Text '.project/RETEST.md') + $row5) } }
    @{ Name = 'fixed-base-row-trailing-space'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Pre = { Add-Trace $trace5; Add-Row $row5 }; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace "FIXED-TOUCHED(K 5): a second change of its constant, not rerun.`n"
        Set-Text '.project/RETEST.md' ((Get-Text '.project/RETEST.md').Replace("its constant |`n", "its constant | `n")) } }
    @{ Name = 'fixed-row-in-comment'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace $trace5; Add-Row "<!--`n$row5-->`n" } }
    @{ Name = 'fixed-other-first-section'; Kind = 'FIXED'; Expect = 1; Match = 'first ## section'; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace $trace5; Add-Row $row5
        Set-Text '.project/RETEST.md' ((Get-Text '.project/RETEST.md').Replace("## Touched since the fix`n", "## How to use`n`nRead the rows.`n`n## Touched since the fix`n")) } }
    @{ Name = 'fixed-in-validated'; Expect = 1; Match = 'K 2 [\s\S]*not found unchanged'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace("    p[2]=3;`n", "    // FIXED(K 8, 2026-01-05): a mark inside a validated range.`n    p[2]=3;`n")) } }
    # A trace an earlier merge left (on the merge base) does not answer a new touch; the default kind (no -Kind) still guards.
    @{ Name = 'fixed-row-at-base'; Kind = 'FIXED'; Expect = 1; Match = 'MISSING a row the branch adds'; Pre = { Add-Trace $trace5; Add-Row $row5 }; Edit = {
        Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace('0x2A', '0x2B')); Add-Trace "FIXED-TOUCHED(K 5): a second change of its constant, not rerun.`n" } }
    @{ Name = 'default-kind'; NoKind = $true; Expect = 1; Match = '(?m)not found unchanged at \S+; MISSING\r?$'; Edit = { Set-Text 'native/a.cpp' ((Get-Text 'native/a.cpp').Replace('0x1F', '0x1E')) } }
    @{ Name = 'fixed-lowercase-kind'; Kind = 'fixed'; Expect = 1; Match = 'ValidateSet'; Edit = { Set-Text 'native/f.cpp' ((Get-Text 'native/f.cpp').Replace("// FIXED(K 5, 2026-01-03): RETEST row 5, the fixture's witness.`n", '')) } }
)

$failed = 0
foreach ($case in $cases) { if ($case.Expect -ne 0 -and -not $case.Match) { throw "fixture case $($case.Name) expects a failure without the text that says why" } }
$encoding = [Console]::OutputEncoding
try {
    [Console]::OutputEncoding = $utf8
    New-Item -ItemType Directory -Path $root | Out-Null
    Invoke-Scratch @('init', '-q', '-b', 'main')
    Set-Text 'native/a.cpp' $base
    Set-Text 'investigations/I-1/RESULT.md' "# I-1`n`nVALIDATED-RERUN(K 1): an earlier merge's rerun, run old-1, value 1.`n"
    Set-Text 'native/f.cpp' $fixedBase
    Set-Text '.project/RETEST.md' "# Retest`n`n## Touched since the fix`n`n| Key | Row | Branch | Why |`n|---|---|---|---|`n`n## The list`n`n| Key | Row | Branch | Why |`n|---|---|---|---|`n| K 5 | 5 | a fix | its note |`n"
    Set-Text 'scripts/Invoke-ValidatedWitness.ps1' "`$witnesses = @{`n    'K 1' = @{`n        Low = 30; High = 50`n    }`n}`n"
    Copy-Item -LiteralPath $gate -Destination (Join-Path $root 'scripts/Test-ValidatedMarks.ps1')
    Invoke-Scratch @('add', '-A'); Invoke-Scratch @('commit', '-q', '-m', 'base')
    foreach ($case in $cases) {
        $caseBase = 'main'
        if ($case.Pre) { $caseBase = "pre-$($case.Name)"; Invoke-Scratch @('checkout', '-q', '-B', $caseBase, 'main'); & $case.Pre; Invoke-Scratch @('add', '-A'); Invoke-Scratch @('commit', '-q', '-m', $caseBase) }
        Invoke-Scratch @('checkout', '-q', '-B', $case.Name, $caseBase)
        & $case.Edit
        Invoke-Scratch @('add', '-A'); Invoke-Scratch @('commit', '-q', '-m', $case.Name)
        if ($case.Config) { Invoke-Scratch @('config', ($case.Config -split '=')[0], ($case.Config -split '=')[1]) }
        $output = & pwsh -NoProfile -File (Join-Path $root 'scripts/Test-ValidatedMarks.ps1') -Base $caseBase -Head $case.Name @(if (-not $case.NoKind) { '-Kind'; $(if ($case.Kind) { $case.Kind } else { 'VALIDATED' }) }) 2>&1
        $code = $LASTEXITCODE
        if ($case.Config) { Invoke-Scratch @('config', '--unset', ($case.Config -split '=')[0]) }
        $ok = $code -eq $case.Expect -and (-not $case.Match -or (@($output) -join "`n") -match $case.Match)
        if (-not $ok) { $failed++ }
        Write-Output ("{0} {1}: exit {2}, expected {3}{4}{5}" -f $(if ($ok) { 'PASS' } else { 'FAIL' }), $case.Name, $code, $case.Expect, $(if ($case.Match) { " (« $($case.Match) »)" } else { '' }), $(if ($ok) { '' } else { "`n    " + (@($output) -join "`n    ") }))
    }
}
finally {
    if (-not $Keep -and (Test-Path -LiteralPath $root)) { Remove-Item -LiteralPath $root -Recurse -Force }
    [Console]::OutputEncoding = $encoding
}
if ($failed) { Write-Output "FAIL: $failed of $($cases.Count) cases of the validated-code gate gave another exit code or lacked their text (D-0314)."; exit 1 }
Write-Output "The validated-code gate: $($cases.Count) of $($cases.Count) fixture cases as expected."
exit 0
