[CmdletBinding(PositionalBinding = $false)]
param(
    # D-0314 (Thomas, 2026-11-27): code Thomas validated in play carries a mark above it,
    #   // VALIDATED(<investigation> <gap>, <yyyy-mm-dd>): <witness: a run command and the value it measured>
    #   //   <the witness continued on lines indented by two spaces or more after the //>
    # and a branch on which a block marked at its merge base is no longer found unchanged (the mark's line and the block's lines,
    # each line's surrounding whitespace aside, under the same key; wherever it moved) must name, in a line it adds to a RESULT,
    # that witness run again on the branch, VALIDATED-RERUN(<investigation> <gap>): <run, build, value>, or Thomas's word to drop it,
    # VALIDATED-DROPPED(<investigation> <gap>): <his words, the date and time>. Test-Project -MergeGate calls this script.
    # D-0317 (Thomas, 2026-11-27, « Trace obligatoire »): with -Kind FIXED the same guard runs on the marks of the E fixes not yet
    # validated in play, // FIXED(<key>, <date of the fix>): <where to see it in play, the witness measured>; a block
    # touched does not block the merge but must leave its trace: a line the branch adds to a RESULT,
    # FIXED-TOUCHED(<key>): <why the branch touches it; witness rerun or not>, and a row naming FIXED-TOUCHED(<key>) in RETEST.md's
    # section « Touched since the fix », the head of Thomas's final retest list.
    [Parameter(Position = 0)][string]$Base = 'main',
    [Parameter(Position = 1)][string]$Head = 'HEAD',
    # -List: every mark of $Head with its block's line range and witness (no gate), for the final review's brief beside the gate's output.
    [switch]$List,
    # VALIDATED (D-0314, the default) or FIXED (D-0317): which marks this run guards.
    [ValidateSet('VALIDATED', 'FIXED', IgnoreCase = $false)][string]$Kind = 'VALIDATED'
)

$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = [System.Text.UTF8Encoding]::new($false)   # git's bytes decoded the same way on every console
function Test-Same([string]$A, [string]$B) { return [string]::Equals($A, $B, [System.StringComparison]::Ordinal) }
$repoRoot = Split-Path -Parent $PSScriptRoot
$decision = if ($Kind -eq 'FIXED') { 'D-0317' } else { 'D-0314' }
$markPattern = '^\s*//\s*' + $Kind + '\((?<key>[^,()]+?),\s*(?<date>\d{4}-\d{2}-\d{2})\)\s*:\s*(?<witness>\S.*)$'

function Invoke-Git([string[]]$Arguments) {
    $output = & git -C $repoRoot -c core.quotePath=false @Arguments 2>&1
    if ($LASTEXITCODE -and -not ($LASTEXITCODE -eq 1 -and $Arguments -contains 'grep')) { throw "git $($Arguments -join ' ') failed: $($output -join "`n")" }
    return , @($output | ForEach-Object { "$_" })
}

# The marked block: from the mark's line to the brace that closes the first block opened after it (the function, or the block,
# the mark heads), found by a scan that skips comments, string and character literals (a ' between two digits or letters is a
# digit separator); or to its // VALIDATED-END(<key>) line (FIXED-END for the FIXED kind). A mark with neither covers its own line only, and is reported.
# For each line: whether it starts inside a /* */ comment or a literal-false region (#if 0, #if false, #if (0), #elif 0, nested
# #if counted, until its #else, #elif or #endif); and its preprocessor context, the enclosing #if, #ifdef and #ifndef lines with the
# branch it sits in (« #if X / #else »), so that a block put under a flag, or into a dead #else, reads as changed (the seventh
# step review's M1). String and character literals and // comments are skipped (a ' between a digit and a digit or letter is a
# digit separator, as in Get-MarkBlocks). The context is the directives' text, not their value: a define changed elsewhere
# is not seen, and a block moved into a header with an include guard reads as changed (safe: a rerun asked).
function Get-LineContext([string[]]$Lines) {
    $hidden = [bool[]]::new($Lines.Count); $cond = [string[]]::new($Lines.Count); $inComment = $false
    $stack = [System.Collections.Generic.List[object]]::new()
    for ($line = 0; $line -lt $Lines.Count; $line++) {
        $text = $Lines[$line]
        $hidden[$line] = $inComment -or @($stack | Where-Object { $_.Dead }).Count -gt 0
        $cond[$line] = (@($stack | ForEach-Object { $_.Text }) -join ' | ')
        if (-not $inComment -and $text -match '^\s*#\s*(?<word>ifdef|ifndef|if|elif|else|endif)\b') {
            $word = $Matches['word']; $directive = ($text -replace '\s*//.*$', '').Trim() -replace '\s+', ' '
            $false0 = $text -match '^\s*#\s*(el)?if\s*\(?\s*(0|false)\s*\)?\s*($|//|/\*)'
            switch ($word) {
                'endif' { if ($stack.Count) { $stack.RemoveAt($stack.Count - 1) } }
                { $_ -in 'else', 'elif' } { if ($stack.Count) { $top = $stack[$stack.Count - 1]; $top.Text += " / $directive"; $top.Dead = ($word -eq 'elif' -and $false0) } }
                default { $stack.Add([pscustomobject]@{ Text = $directive; Dead = ($word -eq 'if' -and $false0) }) }
            }
        }
        $i = 0
        while ($i -lt $text.Length) {
            $c = $text[$i]
            if ($inComment) { if ($c -eq '*' -and $i + 1 -lt $text.Length -and $text[$i + 1] -eq '/') { $inComment = $false; $i += 2 } else { $i++ }; continue }
            if ($c -eq '/' -and $i + 1 -lt $text.Length -and $text[$i + 1] -eq '/') { break }
            if ($c -eq '/' -and $i + 1 -lt $text.Length -and $text[$i + 1] -eq '*') { $inComment = $true; $i += 2; continue }
            $separator = $false
            if ($c -eq "'" -and $i -gt 0 -and [char]::IsLetterOrDigit($text[$i - 1]) -and $i + 1 -lt $text.Length -and [char]::IsLetterOrDigit($text[$i + 1])) {
                $k = $i - 1; while ($k -gt 0 -and ([char]::IsLetterOrDigit($text[$k - 1]) -or $text[$k - 1] -eq "'")) { $k-- }
                $separator = [char]::IsDigit($text[$k])
            }
            if ($c -eq '"' -or ($c -eq "'" -and -not $separator)) {
                $quote = $c; $i++
                while ($i -lt $text.Length -and $text[$i] -ne $quote) { if ($text[$i] -eq '\') { $i++ }; $i++ }
                $i++; continue
            }
            $i++
        }
    }
    return [pscustomobject]@{ Hidden = $hidden; Cond = $cond }
}
function Get-MarkBlocks([string[]]$Lines, [string]$Path) {
    $blocks = [System.Collections.Generic.List[object]]::new()
    $context = Get-LineContext $Lines
    for ($index = 0; $index -lt $Lines.Count; $index++) {
        $match = [regex]::Match($Lines[$index], $markPattern)
        if (-not $match.Success) { continue }
        $end = -1
        # A mark inside a long function bounds its lines with // <Kind>-END(<key>) (before the next mark), else the brace rule.
        $endPattern = '^\s*//\s*' + $Kind + '-END\(\s*' + [regex]::Escape($match.Groups['key'].Value.Trim()) + '\s*\)'
        for ($line = $index + 1; $line -lt $Lines.Count -and $end -lt 0; $line++) {
            if ($Lines[$line] -match $markPattern -and $Matches['key'].Trim() -eq $match.Groups['key'].Value.Trim()) { break }
            if ($Lines[$line] -match $endPattern) { $end = $line }
        }
        $depth = 0; $inBlockComment = $false; $broken = $false
        for ($line = $index; $line -lt $Lines.Count -and $end -lt 0 -and -not $broken; $line++) {
            $text = $Lines[$line]; $i = 0
            if ($line -eq $index) { $i = $text.Length }   # the mark's own line is a comment
            while ($i -lt $text.Length) {
                $c = $text[$i]
                if ($inBlockComment) { if ($c -eq '*' -and $i + 1 -lt $text.Length -and $text[$i + 1] -eq '/') { $inBlockComment = $false; $i += 2 } else { $i++ }; continue }
                if ($c -eq '/' -and $i + 1 -lt $text.Length -and $text[$i + 1] -eq '/') { break }
                if ($c -eq '/' -and $i + 1 -lt $text.Length -and $text[$i + 1] -eq '*') { $inBlockComment = $true; $i += 2; continue }
                $separator = $false
                if ($c -eq "'" -and $i -gt 0 -and [char]::IsLetterOrDigit($text[$i - 1]) -and $i + 1 -lt $text.Length -and [char]::IsLetterOrDigit($text[$i + 1])) {
                    $k = $i - 1; while ($k -gt 0 -and ([char]::IsLetterOrDigit($text[$k - 1]) -or $text[$k - 1] -eq "'")) { $k-- }
                    $separator = [char]::IsDigit($text[$k])   # 1'000, 0x1'0000; never case'a' or L'x'
                }
                if ($c -eq '"' -or ($c -eq "'" -and -not $separator)) {
                    $quote = $c; $i++
                    while ($i -lt $text.Length -and $text[$i] -ne $quote) { if ($text[$i] -eq '\') { $i++ }; $i++ }
                    $i++; continue
                }
                if ($c -eq '{') { $depth++ }
                elseif ($c -eq '}') { $depth--; if ($depth -eq 0) { $end = $line; break }; if ($depth -lt 0) { $broken = $true; break } }
                $i++
            }
        }
        $witness = $match.Groups['witness'].Value.Trim()
        for ($next = $index + 1; $next -lt $Lines.Count -and $Lines[$next] -match '^\s*//\s{2,}(\S.*)$'; $next++) { $witness += ' ' + $Matches[1].Trim() }
        $blocks.Add([pscustomobject]@{
            Key = $match.Groups['key'].Value.Trim(); Date = $match.Groups['date'].Value; Witness = $witness
            Path = $Path; Start = $index + 1; End = $(if ($end -ge 0) { $end + 1 } else { $index + 1 }); Closed = ($end -ge 0)
            Mark = $Lines[$index].Trim(); Cond = $context.Cond[$index]
            FirstCode = $(if ($end -ge 0) { @($Lines[($index + 1)..$end] | ForEach-Object { $_.Trim() } | Where-Object { $_ -and -not $_.StartsWith('//') } | Select-Object -First 1) } else { $null })
            Text = (@($Lines[$index..$(if ($end -ge 0) { $end } else { $index })] | ForEach-Object { $_.Trim() }) -join "`n")
        })
    }
    # A line that reads as a mark but does not parse, and an END no mark of its key ends, are problems: never silently ignored.
    # So is a mark or END on a line inside a block comment or a literal-false #if region (code commented out under its mark),
    # after /*, or after code on its line. A // line opening with the kind's word and « ( » in any case (« validated ( », « fixed ( ») reads as a malformed mark (a
    # misspelt mark must not pass); in a block comment or after code, only the word in capitals counts (VALIDATED(, FIXED().
    $problems = [System.Collections.Generic.List[string]]::new()
    for ($index = 0; $index -lt $Lines.Count; $index++) {
        if ($context.Hidden[$index] -and $Lines[$index] -cmatch ('^\s*(//+|/\*+|\*)?\s*' + $Kind + '(-END)?\s*\(')) { $problems.Add("${Path}:$($index + 1): a $Kind line hidden inside a block comment or an #if 0 region") }
        if (($Lines[$index] -imatch ('^\s*//+\s*' + $Kind + '\s*\(') -and $Lines[$index] -cnotmatch $markPattern) -or $Lines[$index] -cmatch ('/\*+\s*(//+\s*)?' + $Kind + '(-END)?\s*\(') -or $Lines[$index] -cmatch ('\S.*//+\s*' + $Kind + '(-END)?\s*\(')) { $problems.Add("${Path}:$($index + 1): a $Kind line that does not parse as a mark") }
        if ($Lines[$index] -imatch ('^\s*//+\s*' + $Kind + '-END\s*\(') -and -not @($blocks | Where-Object { $_.End -eq $index + 1 }).Count) { $problems.Add("${Path}:$($index + 1): a $Kind-END no mark of its key ends") }
    }
    $script:markProblems += @($problems)
    return , $blocks
}
$script:markProblems = @()

function Get-FileLines([string]$Revision, [string]$Path) {
    $text = & git -C $repoRoot -c color.ui=never show --no-color "${Revision}:$Path" 2>&1
    if ($LASTEXITCODE) { throw "git show ${Revision}:$Path failed: $($text -join "`n")" }
    return , @($text | ForEach-Object { "$_" })
}

function Get-RevisionMarks([string]$Revision) {
    $marks = [System.Collections.Generic.List[object]]::new()
    $found = Invoke-Git @('-c', 'color.ui=never', 'grep', '--no-color', '-l', '-i', '-E', ($Kind + '(-END)?[[:space:]]*\('), $Revision, '--', 'native')
    $files = $found | ForEach-Object { ($_ -split ':', 2)[1] } | Sort-Object -Unique
    foreach ($file in $files) { foreach ($block in (Get-MarkBlocks (Get-FileLines $Revision $file) $file)) { $marks.Add($block) } }
    return , $marks
}

if ($List) {
    $marks = Get-RevisionMarks $Head
    if ($marks.Count -eq 0) { Write-Output "No $Kind mark in native/ at $Head." }
    $script:markProblems | ForEach-Object { Write-Output "PROBLEM: $_" }
    foreach ($mark in $marks) {
        Write-Output "$($mark.Key) ($($mark.Date)) $($mark.Path):$($mark.Start)-$($mark.End)$(if (-not $mark.Closed) { ' (no block after the mark)' })"
        Write-Output "    witness: $($mark.Witness)"
    }
    exit 0
}

$mergeBase = (Invoke-Git @('merge-base', $Base, $Head))[0].Trim()
$baseMarks = Get-RevisionMarks $mergeBase
$script:markProblems = @()
$headMarks = Get-RevisionMarks $Head
if ($script:markProblems.Count) {
    $script:markProblems | ForEach-Object { Write-Output "${Kind}: $_" }
    Write-Output "FAIL: $($script:markProblems.Count) malformed, hidden or orphan $Kind line(s) at $Head ($decision)."
    exit 1
}
# A mark whose block is not found guards its own line only: refused, so no later branch inherits a wrong block.
$unclosed = @($headMarks | Where-Object { -not $_.Closed })
if ($unclosed.Count) {
    $unclosed | ForEach-Object { Write-Output "$Kind $($_.Key) at $($_.Path):$($_.Start): no block after the mark (a $Kind-END(<key>) line bounds one)" }
    Write-Output "FAIL: $($unclosed.Count) $Kind mark(s) without a block ($decision)."
    exit 1
}
# The gate by content, not by the diff's alignment (which git's settings move): each block of the merge base must be found at the
# head with the same key and the same text, one head block for each; a block changed, cut short (an END moved, a mark nested
# inside), unmarked or removed is touched. A mark the branch adds is a new validation and has no base block to match.
# Matched by ordinal comparison, at the same path first; a block found only in another file counts as moved only when its own
# file no longer holds an unmatched head block of its key (else an edited original beside an intact copy would pass). A copy
# whose original lost its mark reads as a move here; the first-code-line count below catches it while that line is intact.
$free = [System.Collections.Generic.List[object]]::new(); foreach ($mark in $headMarks) { $free.Add($mark) }
$left = [System.Collections.Generic.List[object]]::new()
foreach ($mark in $baseMarks) {
    $twin = $free | Where-Object { (Test-Same $_.Path $mark.Path) -and (Test-Same $_.Key $mark.Key) -and (Test-Same $_.Text $mark.Text) -and (Test-Same $_.Cond $mark.Cond) } | Select-Object -First 1
    if ($twin) { [void]$free.Remove($twin) } else { $left.Add($mark) }
}
$touched = [System.Collections.Generic.List[object]]::new(); $movedIn = [System.Collections.Generic.List[object]]::new()
$movedFrom = [System.Collections.Generic.List[object]]::new()
foreach ($mark in $left) {
    $stayed = $free | Where-Object { (Test-Same $_.Path $mark.Path) -and (Test-Same $_.Key $mark.Key) } | Select-Object -First 1
    $twin = if (-not $stayed) { $free | Where-Object { (Test-Same $_.Key $mark.Key) -and (Test-Same $_.Text $mark.Text) -and (Test-Same $_.Cond $mark.Cond) } | Select-Object -First 1 }
    if ($twin) { [void]$free.Remove($twin); $movedIn.Add($twin); $movedFrom.Add($mark) } else { $touched.Add($mark) }
}
# A file holding more marks of a key than at the merge base may hold an edited copy beside the intact block (a flag choosing
# between them): its blocks of that key count as touched (a new mark beside an old one of its key is answered like a touch).
foreach ($mark in $baseMarks) {
    if ($touched.Contains($mark)) { continue }
    $before = @($baseMarks | Where-Object { (Test-Same $_.Path $mark.Path) -and (Test-Same $_.Key $mark.Key) }).Count
    $after = @($headMarks | Where-Object { (Test-Same $_.Path $mark.Path) -and (Test-Same $_.Key $mark.Key) -and -not $movedIn.Contains($_) }).Count
    if ($after -gt $before) { $touched.Add($mark) }
}
# The same count in the file a block moved into (the seventh step review's M2): more marks of its key there than at the merge
# base, the moved block aside, touch the moved block.
for ($n = 0; $n -lt $movedIn.Count; $n++) {
    $twin = $movedIn[$n]; $mark = $movedFrom[$n]
    if ($touched.Contains($mark)) { continue }
    $before = @($baseMarks | Where-Object { (Test-Same $_.Path $twin.Path) -and (Test-Same $_.Key $twin.Key) }).Count
    $after = @($headMarks | Where-Object { (Test-Same $_.Path $twin.Path) -and (Test-Same $_.Key $twin.Key) -and -not $movedIn.Contains($_) }).Count
    if ($after -gt $before) { $touched.Add($mark) }
}

# A copy of a validated block, marked or not (an edited copy made the default beside the intact block kept under a flag or an
# #if 0, or the intact block kept beside an edited original): a block's first code line found more often in native/ at the head
# than at the merge base, as a whole line (its surrounding whitespace aside), counts as a touch. Lines under 12 characters are
# too common to count.
$firsts = @($baseMarks | Where-Object { -not $touched.Contains($_) -and $_.FirstCode -and $_.FirstCode.Length -ge 12 } | ForEach-Object { $_.FirstCode } | Sort-Object -Unique -CaseSensitive)
if ($firsts.Count) {
    $count = { param($Revision)
        $patterns = @(); foreach ($first in $firsts) { $patterns += @('-e', $first) }
        $found = Invoke-Git (@('-c', 'color.ui=never', 'grep', '--no-color', '-h', '-F') + $patterns + @($Revision, '--', 'native'))
        $table = [System.Collections.Generic.Dictionary[string,int]]::new([System.StringComparer]::Ordinal)
        foreach ($line in $found) { $text = $line.Trim(); if ($firsts -ccontains $text) { $table[$text] = 1 + $(if ($table.ContainsKey($text)) { $table[$text] } else { 0 }) } }
        return , $table }
    $atBase = & $count $mergeBase; $atHead = & $count $Head
    foreach ($mark in $baseMarks) {
        if ($touched.Contains($mark) -or -not $mark.FirstCode -or $mark.FirstCode.Length -lt 12) { continue }
        $before = if ($atBase.ContainsKey($mark.FirstCode)) { $atBase[$mark.FirstCode] } else { 0 }
        $after = if ($atHead.ContainsKey($mark.FirstCode)) { $atHead[$mark.FirstCode] } else { 0 }
        if ($after -gt $before) { $touched.Add($mark); Write-Output "$Kind $($mark.Key) at $($mark.Path):$($mark.Start): its first code line is in native/ $after times at $Head, $before at the merge base (a copy)" }
    }
}
# The scripted witnesses (scripts/Invoke-ValidatedWitness.ps1, the integrity review's M2): an entry of the merge base whose text
# changed or went (its run, its crop, its band) counts as a touch of its key's first block, so a rerun is not judged by a moved ruler.
$witnessFile = 'scripts/Invoke-ValidatedWitness.ps1'
$entriesOf = { param($Revision)
    $table = [System.Collections.Generic.Dictionary[string,string]]::new([System.StringComparer]::Ordinal)
    $text = & git -C $repoRoot -c color.ui=never show --no-color "${Revision}:$witnessFile" 2>$null
    if ($LASTEXITCODE) { $global:LASTEXITCODE = 0; return , $table }
    $key = $null; $body = [System.Collections.Generic.List[string]]::new()
    foreach ($line in @($text | ForEach-Object { "$_" })) {
        if ($line -cmatch "^    '(?<key>[^']+)' = @\{") { if ($key) { $table[$key] = $body -join "`n" }; $key = $Matches['key']; $body.Clear() }
        elseif ($key -and $line -cmatch '^}') { $table[$key] = $body -join "`n"; $key = $null }
        if ($key) { $body.Add($line.Trim()) }
    }
    return , $table }
# The FIXED marks have no scripted witness (their witnesses are Thomas's retest in play): this step is the VALIDATED kind's.
$entriesBase = & $entriesOf $mergeBase; $entriesHead = & $entriesOf $Head
if ($Kind -eq 'FIXED') { $entriesBase.Clear() }
foreach ($key in $entriesBase.Keys) {
    if ($entriesHead.ContainsKey($key) -and (Test-Same $entriesHead[$key] $entriesBase[$key])) { continue }
    $mark = $baseMarks | Where-Object { Test-Same $_.Key $key } | Select-Object -First 1
    if (-not $mark) { $mark = [pscustomobject]@{ Key = $key; Date = '-'; Witness = 'its scripted entry'; Path = $witnessFile; Start = 0; End = 0 } }
    if (-not $touched.Contains($mark)) { $touched.Add($mark) }
    Write-Output "VALIDATED $key`: its entry in $witnessFile changed or went since the merge base"
}
# The marks the branch adds, for the final review.
foreach ($mark in $free) {
    $edited = @($touched | Where-Object { (Test-Same $_.Path $mark.Path) -and (Test-Same $_.Key $mark.Key) }).Count
    for ($n = 0; $n -lt $movedIn.Count; $n++) { if ((Test-Same $movedIn[$n].Path $mark.Path) -and (Test-Same $mark.Key $movedIn[$n].Key) -and $touched.Contains($movedFrom[$n])) { $edited++ } }
    Write-Output "$Kind $(if ($edited) { 'edited or added beside a touched block' } else { 'new' }) on this branch: $($mark.Key) ($($mark.Date)) $($mark.Path):$($mark.Start)-$($mark.End)" }

if ($touched.Count -eq 0) {
    Write-Output "$Kind marks: the $($baseMarks.Count) marked blocks of $($mergeBase.Substring(0, 9)) are all found unchanged at $Head."
    exit 0
}

# The answers: lines the branch adds to any investigation's RESULT, its index or a part of a split one (D-0343: RESULT-<nn>-<tranche>.md),
# that no RESULT file holds at the merge base: a split moves old traces into new parts, and a moved or copied old line answers nothing
# new (the split branch's step and integrity reviews, 2026-12-07).
$resultPaths = @(':(glob)investigations/*/RESULT.md', ':(glob)investigations/*/RESULT-[0-9][0-9]-*.md')
$resultDiff = Invoke-Git (@('diff', '-U0', '--no-color', '--no-ext-diff', '--no-textconv', '--src-prefix=a/', '--dst-prefix=b/', $mergeBase, $Head, '--') + $resultPaths)
# An added line is an old trace when its text from the trace token to its end, spaces collapsed, case kept, lies anywhere in the
# merge base's RESULT files' text (its lines trimmed, joined, spaces collapsed): a move that re-indents, bullets or re-wraps an unquoted,
# unemphasised trace without adding words after the token on its line leaves that line a run of that text (a quoted one: below). The convention: a new answer names its own run, so its line is in no old text; a
# line short enough to be a piece of an old trace reads as old and is refused (fails closed: write the answer whole on its line).
function Get-TraceText([string]$Line) {
    $found = [regex]::Match($Line, '(?:VALIDATED-RERUN|VALIDATED-DROPPED|FIXED-TOUCHED)\(.*$')
    return ($(if ($found.Success) { $found.Value } else { $Line }) -replace '\s+', ' ').Trim() }
$baseLines = Invoke-Git (@('-c', 'color.ui=never', 'grep', '--no-color', '--no-line-number', '--no-column', '-h', '-I', '-E', '.', $mergeBase, '--') + $resultPaths)
# A quoted or emphasised trace moved by a split may lose its blockquote markers (« > », nested « > > » or « >> », after a list item's
# indentation), keep them, keep some, glue them to the words or change their nesting, may gain or lose emphasis (« ** », « _ », a
# backtick) or a markdown escape (a backslash): so a second comparison deletes every « > », « * », « _ », backtick, backslash and
# whitespace from both sides. An added line is old when either comparison holds it: the second holds every line the first holds (deleting
# characters keeps a substring a substring), so no line becomes an answer that the first alone did not let through; a new answer reads as old there only if the base holds its
# characters contiguous and in the same order, those signs and the spaces aside. Not covered: an old trace edited, or with words added
# after its token on its line, its own or the base's next lines' pulled up by a reflow (a list marker or a table's pipe between them is
# not deleted); a line holding two tokens is judged from its first (a new answer and an old trace reflowed onto one line: the old answers).
function Get-Plain([string]$Text) { return $Text -replace '[\\>*_`\s]+', '' }
$baseText = ' ' + ((($baseLines | ForEach-Object { $_.Trim() }) -join ' ') -replace '\s+', ' ') + ' '
$basePlain = Get-Plain ($baseLines -join ' ')
function Test-OldTrace([string]$Line) { $trace = Get-TraceText $Line; return $baseText.Contains($trace, [System.StringComparison]::Ordinal) -or $basePlain.Contains((Get-Plain $trace), [System.StringComparison]::Ordinal) }
# The added lines: every « + » line of the zero-context diff but its file headers (« +++ b/<path> », the prefixes set on the command
# whatever the configuration, quoted when git quotes the path; « +++ /dev/null »), so an answer written as a « + » list item counts.
$answers = @($resultDiff | Where-Object { $_ -match '^\+' -and $_ -notmatch '^\+\+\+ ("?b/|/dev/null)' -and -not (Test-OldTrace $_.Substring(1)) })
# For FIXED (D-0317), the trace also heads Thomas's retest list: a table row naming FIXED-TOUCHED(<key>), added by the branch
# (between the merge base and the head), in RETEST.md's section « Touched since the fix », which must be the file's first ## section
# (from its heading to the next ## heading); a row an earlier merge left, a comment, or a second such section further down does not count.
$touchedRows = @()
$retestReason = $null
if ($Kind -eq 'FIXED') {
    $retest = & git -C $repoRoot -c color.ui=never show --no-color "${Head}:.project/RETEST.md" 2>$null
    if ($LASTEXITCODE) { $global:LASTEXITCODE = 0; $retest = @(); $retestReason = "RETEST.md is absent at $Head" }
    # The head line numbers the branch adds: the + side of each hunk header of a zero-context diff (a whitespace-only change at a
    # line's end is no addition). A row counts only when the line at its position was added, not when identical text was added elsewhere.
    $retestDiff = Invoke-Git @('diff', '-U0', '--ignore-space-at-eol', '--no-color', '--no-ext-diff', '--no-textconv', $mergeBase, $Head, '--', '.project/RETEST.md')
    $addedAt = [System.Collections.Generic.HashSet[int]]::new()
    foreach ($line in $retestDiff) {
        if ($line -match '^@@ -\d+(?:,\d+)? \+(?<start>\d+)(?:,(?<count>\d+))? @@') {
            $count = if ($Matches.ContainsKey('count')) { [int]$Matches['count'] } else { 1 }
            for ($n = 0; $n -lt $count; $n++) { [void]$addedAt.Add([int]$Matches['start'] + $n) }
        }
    }
    $headings = 0; $inSection = $false; $inComment = $false; $inFence = $false; $firstHeading = $null; $number = 0
    foreach ($line in @($retest | ForEach-Object { "$_".TrimEnd() })) {
        $number++
        # Lines inside a multi-line HTML comment or a ``` fence are no heading and no row.
        if ($inFence) { if ($line -cmatch '^\s*```') { $inFence = $false }; continue }
        if ($inComment) { if ($line -match '-->') { $inComment = $false }; continue }
        if ($line -cmatch '^\s*```') { $inFence = $true; continue }
        if ($line -match '<!--(?!.*-->)') { $inComment = $true; continue }
        if ($line -cmatch '^##\s') {
            $headings++
            if ($headings -eq 1) { $firstHeading = ($line -replace '^##\s+', '').Trim() }
            $inSection = $headings -eq 1 -and $line -cmatch '^##\s+Touched since the fix$'; continue
        }
        if ($inSection -and $line -cmatch '^\|' -and $addedAt.Contains($number)) { $touchedRows += $line }
    }
    if (-not $retestReason) {
        if ($headings -eq 0) { $retestReason = "RETEST.md has no ## section at $Head" }
        elseif ($firstHeading -cne 'Touched since the fix') { $retestReason = "RETEST.md's first ## section is `"$firstHeading`", not `"Touched since the fix`"" }
    }
}
if ($retestReason) { Write-Output "${Kind}: $retestReason" }
$missing = 0
foreach ($mark in $touched) {
    $key = [regex]::Escape($mark.Key)
    $answerPattern = if ($Kind -eq 'FIXED') { "FIXED-TOUCHED\($key\)\s*:\s*\S.{8,}" } else { "VALIDATED-(RERUN|DROPPED)\($key\)\s*:\s*\S.{8,}" }
    $answer = $answers | Where-Object { $_ -cmatch $answerPattern } | Select-Object -First 1
    $row = if ($Kind -eq 'FIXED') { $touchedRows | Where-Object { $_ -cmatch "FIXED-TOUCHED\($key\)" } | Select-Object -First 1 }
    $where = 'a row the branch adds to RETEST.md « Touched since the fix »'
    $state = if ($Kind -ne 'FIXED') { if ($answer) { 'answered' } else { $missing++; 'MISSING' } } elseif ($answer -and $row) { 'answered' } elseif ($answer) { $missing++; "MISSING $where" } elseif ($row) { $missing++; 'MISSING its RESULT line (its RETEST row is there)' } else { $missing++; "MISSING its RESULT line and $where" }
    Write-Output "$Kind $($mark.Key) ($($mark.Date)) at $($mark.Path):$($mark.Start)-$($mark.End) of the merge base: not found unchanged at $Head; $state"
    Write-Output "    witness: $($mark.Witness)"
    if ($answer) { Write-Output "    RESULT: $($answer.Substring(1).Trim())" }
}
if ($missing) {
    if ($Kind -eq 'FIXED') { Write-Output "FAIL: $missing fixed block(s) touched without FIXED-TOUCHED(<key>): in a line the branch adds to a RESULT and a row naming it in RETEST.md « Touched since the fix » (D-0317)." }
    else { Write-Output "FAIL: $missing validated block(s) touched without VALIDATED-RERUN(<key>): or VALIDATED-DROPPED(<key>): in a line the branch adds to a RESULT (D-0314)." }
    exit 1
}
exit 0
