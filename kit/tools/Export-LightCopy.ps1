#Requires -Version 7
# The light copy's content (D-0274, D-0367), maintainers' side: the files of one commit of the private repository, minus
# the decompiled material, with the personal paths and the Steam id anonymised, staged in a new folder for Thomas's own push.
# The method of the earlier Codex copy (2026-10-25: decompiled/, *.tsv, timing/evidence (its static folders then, all of it since
# D-0366: the archived timing workstream's raw evidence, whose probes hold the game's bytes) and
# model_palette_indices.cpp (kept since D-0366 made it clean) and .claude/ left out, the user name -> « User », the Steam id masked), made stricter by D-0367: only
# the file types the repository tracks as text (and its images), every DS3-1152-F-* export wherever it lies, files carrying a key of the game, the fenced decompiled, disassembled or shader-disassembly
# excerpts of the Markdown pages and the fences paraphrasing the game's code replaced by a pointer to the kit, the instructions
# quoted in the copy (code spans and prose of the pages, comments of the sources and scripts, lines of text files) and the
# listing lines replaced by a placeholder, text files mostly made of such
# output left out; the kit's
# symbols kept (our names on the executable's addresses).
# NOT taken out: byte literals, short citations of Ghidra's names, and the pages and native sources dense with decompiler
# names: the report lists them. -Public (applied by itself with -Target: a repository can be made public later) fails a dense file and pasted
# code: four or more statement lines in a row, two lines of it with the decompiler's own names outside a « // » comment, a
# wrapped statement's lines, labels and comments carrying the row on, a block of « // » lines holding C read as code, a page's inline
# code spans, table cells and joined statements read as lines of their own (pasted code past « a few lines », the writing rule of D-0367; prose citing address names is kept), and,
# stages only with -Target (a dry run apart), checks the search's inputs before anything is written and, before the commit,
# runs scripts/Find-GameBytes.py
# (D-0366) on the staged tree: the game's keys, and byte runs found in the pinned executable or in the captured decrypted
# code (the evidence store's captures, and -Corpus), fail it. -Public also leaves investigations/ and timing/ out (2026-12-14,
# the coordinator's choice under Thomas's delegation, his to reverse) and fails on an instruction its detectors still find after
# the replacements, and on a suspect line (registers, bracket offsets, addresses, shader operands; C-like code's comments only)
# not on scripts/export-suspects-allowed.txt, the lines read once by hand.
# Reads the repository through git (no checkout, nothing in it changes; the scanner runs with -B, no bytecode written); writes only the new stage folder and its report (and, with -Public, the scanner's journal cache, -JournalCache); with
# -Target, makes that folder a worktree of the light copy's repository on a new orphan branch and commits there; never pushes.
[CmdletBinding()]
param(
    [string]$Commit = 'main',
    [string]$Stage = (Join-Path ([Environment]::GetFolderPath('UserProfile')) 'Tools/DS3-Decompilation/light-copy'),
    [string]$Target = '',     # the light copy's repository (ds3-d3d12-native); empty: stage only
    [string]$Owner = 'Argo777-DS3',   # the GitHub account the light copy's URLs must name
    [switch]$Public,          # stricter: images out, dense files and pasted decompiled code fail; needs -Target (or -DryRun); the game's bytes and keys looked for in the tree before its commit, a finding and a scanner refusal reported apart
    [string]$Game = '',       # with -Public: DarkSoulsIII.exe 1.15.2 (found through Steam when empty), for Find-GameBytes.py
    [string[]]$Corpus = @(),  # with -Public and -Target: more captures of the decrypted code for Find-GameBytes.py (--corpus), beyond the evidence store's
    [string]$JournalCache = (Join-Path ([Environment]::GetFolderPath('UserProfile')) 'Tools/DS3-Decompilation/game-bytes/find-gamebytes-journals.json'),   # with -Public: the scanner's cache of the journals' code reads (the decrypted code's hex), outside every repository and the play folder
    [switch]$NoSteamId,       # this PC has no Dark Souls III save folder: only the generic Steam id patterns apply
    [switch]$DryRun,          # the lists and counts only; nothing written but, with -Target, the scanner's journal cache
    [string]$Suspects = ''    # a TSV of the suspect lines not yet on the list (file, line, SHA-256, text) for the review by hand; written outside the copy
)
$ErrorActionPreference = 'Stop'
$gitExe = (Get-Command git -CommandType Application -ErrorAction Stop | Select-Object -First 1).Source   # never a git.exe of the current folder
# Git's output read as UTF-8 (file names with other letters compare right), the console's encoding restored at the end or on
# a refusal (not when the run is stopped with Ctrl+C).
$script:consoleEncoding = [Console]::OutputEncoding
[Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
# No Git environment variable but these (GIT_CEILING_DIRECTORIES only bounds a repository search, and every command names its
# repository's top folder with -C; the commands below open no editor, pager, prompt or network connection, so the next six
# change nothing; GIT_CONFIG_GLOBAL is read alike by every command and by the configuration check; GIT_INSTALL_ROOT
# is an installer's marker): the others can point git at other configuration, attributes, index or folders
# (GIT_CONFIG makes « git config » read one file while add and commit read the usual ones; a GIT_TRACE* file could land in the
# stage after its checks).
$gitEnvAllowed = 'GIT_CEILING_DIRECTORIES', 'GIT_EDITOR', 'GIT_PAGER', 'GIT_ASKPASS', 'GIT_TERMINAL_PROMPT', 'GIT_SSH', 'GIT_SSH_COMMAND', 'GIT_CONFIG_GLOBAL', 'GIT_INSTALL_ROOT'
$gitEnv = @(Get-ChildItem env: | Where-Object { $_.Name -like 'GIT_*' -and $_.Name -notin $gitEnvAllowed } | ForEach-Object Name)
if ($gitEnv.Count) { throw "Git environment variables set that the export does not allow: $($gitEnv -join ', '); unset them for this run (Remove-Item env:NAME)." }
$repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$sha = & $gitExe -C $repo rev-parse --short=9 "$Commit^{commit}"
if ($LASTEXITCODE -or -not $sha) { throw "Unknown commit $Commit" }
$sha = $sha.Trim()

# The personal values, read on this PC at run time (none is written in the repository): the Windows user name and the profile
# folder's name; each Steam account id the game's save folder names, as the folder (hexadecimal, padded or not, with or without
# 0x), as a decimal SteamID64 and as the account number; and, whatever the PC, any individual SteamID64 in decimal (17 digits,
# <STEAM_ID> to <STEAM_ID>) or in hexadecimal (01100001 and eight hex digits). Lookarounds against digits only,
# not word boundaries, so that an id glued to letters (« steamid0110… », « …DS3 ») or an underscore is caught too; glued to other
# digits it is ambiguous and left.
$users = @($env:USERNAME, (Split-Path -Leaf $env:USERPROFILE), $env:COMPUTERNAME) | Where-Object { $_ } | Sort-Object -Unique   # the computer's name too
if (-not $users.Count -or ($users | Where-Object { $_.Length -lt 3 })) { throw 'No usable user name to anonymise.' }
$userPattern = [regex]('(?i)' + (($users | ForEach-Object { [regex]::Escape($_) }) -join '|'))
$personal = [Collections.Generic.List[string]]::new()
$genericSteam = @('(?<!\d)7656(119\d{10}|120[0-2]\d{9})(?!\d)', '(?<!\d)(0x)?0?1100001[0-9a-f]{8}(?!\d)')
$genericPattern = [regex]('(?i)' + ($genericSteam -join '|'))
$personal.AddRange([string[]]$genericSteam)
$saves = Join-Path $env:APPDATA 'DarkSoulsIII'
$steamIds = @(if (Test-Path -LiteralPath $saves) { Get-ChildItem -LiteralPath $saves -Directory | Where-Object Name -match '^[0-9a-fA-F]{16}$' | ForEach-Object Name })
if (-not $steamIds.Count -and -not $NoSteamId) { throw "No Steam id folder under ${saves}: pass -NoSteamId to export with the generic Steam id patterns only." }
foreach ($h in $steamIds) {
    $id64 = [UInt64]::Parse($h, [Globalization.NumberStyles]::HexNumber)
    $account = $id64 % [uint64]4294967296   # the low 32 bits (0xFFFFFFFF would be an Int32 -1 in PowerShell)
    $forms = @($h.TrimStart('0'), "$id64", "$account")
    # Self-tests: the three forms distinct, and the generic patterns catching this PC's own id in both of its forms.
    if (($forms | Sort-Object -Unique).Count -ne 3 -or $account -ge $id64) { throw "The Steam id's forms are not distinct: $h" }
    if (-not $genericPattern.IsMatch($h) -or -not $genericPattern.IsMatch("$id64")) { throw 'The generic Steam id patterns miss this PC''s own id.' }
    $personal.Add('(?<!\d)(0x)?0*' + [regex]::Escape($forms[0]) + '(?!\d)'); $personal.Add("(?<!\d)$id64(?!\d)"); $personal.Add("(?<!\d)$account(?!\d)")
}
$steamPattern = [regex]('(?i)' + ($personal -join '|'))

# 1. The list: the commit's files, minus the excluded ones.
function Get-Exclusion([string]$path) {
    $leaf = Split-Path -Leaf $path
    if ($path -like 'decompiled/*' -or $path -like '*/decompiled/*') { return 'decompiled/' }
    if ($leaf -like 'DS3-1152-F-*') { return 'a decompiled export' }
    if ($path -like '*.tsv' -and $path -notlike 'kit/symbols/*') { return '*.tsv' }
    if ($path -like 'timing/evidence/*') { return 'timing/evidence/ (D-0366)' }
    # The investigations' notes transcribe the game too densely for a filter (eight reviews, 2026-12-14): out of the public copy,
    # the coordinator's choice under Thomas's delegation, his to reverse; the landmarks go through the kit's symbols.
    # (-Target always applies -Public, set later.)
    if (($Public -or $Target) -and ($path -like 'investigations/*' -or $path -like 'timing/*')) { return 'investigations/ and timing/ (-Public)' }
    # This PC's and this account's own studies (its disk and applications, its usage limit): nothing a maintainer needs.
    if (($Public -or $Target) -and ($path -like '.project/studies/disk-c/*' -or $path -like '.project/studies/usage-limit/*')) { return 'the PC''s and the account''s own studies (-Public)' }
    if ($leaf -match '\.(exe|dll|dcx|bnd|bdt|bhd|tpf|flver|sl2|dmp|pdb|bin)$') { return 'a binary of the game or a build' }
    if ($path -like '.claude/*' -or $path -eq '.mcp.json') { return '.claude/ and local settings' }
    if ($leaf -notmatch '\.(md|txt|ps1|py|c|cpp|h|hpp|inc|hlsl|hlsli|json|mjs|csv|java|cs|cmd|diff|png|tsv)$' -and
        $leaf -notin '.gitignore', '.gitattributes', 'LICENSE') { return 'a file type not on the allowlist' }
    return $null
}
# A key of the game written as a literal (the regulation's and the saves' AES keys in a few investigation scripts): the file is
# left out. The patterns describe the form of a key literal, never a key.
# A name holding « key » (SAVE_KEY, aesKey), an optional size and type (KEY[16], KEY: bytes), an optional « = » (a brace
# initialiser), an optional constructor (new byte[], [byte[]], @(), bytes(), bytearray()), then sixteen 0x bytes, each with an
# optional cast or suffix ((byte)0x12, 0x12u), in any bracket; or a key from a hex string (bytes.fromhex).
$keyByte = '(\(\w+\)\s*)?0x[0-9a-f]{2}u?'
$keyLiteral = [regex]('(?i)\.Key\s*=\s*\[Text\.Encoding\]::\w+\.GetBytes\(\s*''|(?i)key\w*(\s*\[\s*\d*\s*\])?(\s*:\s*[\w\[\]]+)?\s*=?\s*' +
    '(new\s+(unsigned\s+)?(byte|char|uint8_t)\s*\[\s*\d*\s*\]\s*)?(\[byte\[\]\]\s*)?(bytes\(|bytearray\(|@)?\s*[\[({]\s*(' + $keyByte + '\s*,\s*){15}' + $keyByte +
    '|(?i)key\w*\s*=\s*bytes\.fromhex\(\s*[''"][0-9a-f\s]{32,}')
# Byte literals, the game's instruction bytes among them, in any file: arrays of three or more 0x bytes in braces, brackets or
# parentheses, \x escapes, spaced hex (with ?? wildcards, as a byte signature) of four or more bytes in quotes or backticks, and
# unquoted runs of eight or more (some of them table numbers: entries to review, not proof of bytes).
# Also quoted contiguous hex of nine bytes or more (so never a 64-bit hash nor the hex alphabet; not a 128-, 160- or 256-bit
# hash either), and runs
# separated by one or two spaces,
# a tab, a dash or a colon.
$byteArray = [regex]'[\{\[(]\s*0x[0-9A-Fa-f]{2}(\s*,\s*0x[0-9A-Fa-f]{2}){2,}|(\\x[0-9A-Fa-f]{2}){3,}|["''`](?:(?:[0-9A-Fa-f]{2}|\?\??) ){3,}(?:[0-9A-Fa-f]{2}|\?\??)["''`]|(?<![0-9A-Za-z?])(?:[0-9A-Fa-f]{2}|\?\?)(?:(?: {1,2}|\t|-|:)(?:[0-9A-Fa-f]{2}|\?\?)){7,}(?![0-9A-Za-z?])|["''`](?!(?:[0-9A-Fa-f]{32}|[0-9A-Fa-f]{40}|[0-9A-Fa-f]{64})["''`])(?:[0-9A-Fa-f]{2}){9,}["''`]'
$all = @(& $gitExe -C $repo -c core.quotepath=false ls-tree -r --name-only $sha | Where-Object { $_ })
if ($LASTEXITCODE -or -not $all.Count) { throw "git ls-tree failed on $sha" }
$others = [Collections.Generic.List[string]]::new()
$excluded = [ordered]@{}; $kept = [Collections.Generic.List[string]]::new(); $failures = [Collections.Generic.List[string]]::new()
foreach ($p in $all) {
    if ($userPattern.IsMatch($p) -or $steamPattern.IsMatch($p)) { $failures.Add("a personal value in a file name: $p"); continue }
    $why = Get-Exclusion $p
    if ($why) { $excluded[$why] = 1 + [int]$excluded[$why]; if ($why -eq 'a file type not on the allowlist') { $others.Add($p) } } else { $kept.Add($p) }
}
if (-not ($all -contains '.gitignore')) { $kept.Add('.gitignore') }

# 2. The texts: anonymised; Markdown excerpts replaced; other text files mostly made of decompiler output dropped.
# Ghidra's names as its decompiler writes them: undefinedN, param_N, local_N and local_resN, xVarN, (_)DAT_, FUN_( , PTR_, LAB_,
# thunk_FUN_, (u)long-long, CONCATnn/SUBnn/ZEXTnn/SEXTnn, unaff_/extraout_/in_ registers, the stack's auStack_ and uStack_.
# The decompiler's own names (types, parameters, locals, temporaries, casts), its address names apart: an address named FUN_,
# DAT_, LAB_, PTR_ or thunk_ is a landmark (D-0367), the others are the decompiler's text; -Public judges density and pasted
# code by these alone.
$localToken = [regex]'\bundefined[1-8]\b|\bparam_\d+\b|\blocal_(res)?(?=[0-9a-fA-F]*\d)[0-9a-fA-F]+\b|\b[a-z]{1,4}Var\d+\b|\bu?long(?:long)\b|\b(CONCAT|SUB|ZEXT|SEXT|SCARRY|SBORROW)\d{1,4}\b|\b(unaff|extraout)_\w+|\bin_([A-Z]\w*|stack_\w+)|\._\d+_\d+_\b|\b(switchD|caseD)_\w+|\b\w*Stack_[0-9a-f]+\b'
# A line shaped as a C statement (ends with ; { or }, or opens with a keyword of control flow), prose citing names apart.
$codeShape = [regex]'^\s*(?:(?:if|else|while|for|do|return|switch|case|goto)\b|[{}])|[;{}]\s*(?://.*)?$'
# A line that carries a statement on (a wrapped argument or condition, a label, a comment alone): it continues the row, its
# names counting for the statement it belongs to; so does a line ending in a name or « ) » when the next one opens with an
# operator, a bracket, « , » (Ghidra's leading-comma wraps) or the « ; » Ghidra puts alone after a long call, or is indented
# deeper.
$codeCont = [regex]'^\s*(?:[,;(\[*&|+\-/=<>?:~!]|\.\.\.)'
$codeCarry = [regex]'(?:[,(&|+\-*/=<>?:^%]|&&|\|\|)\s*$|^\s*\w+:\s*$|^\s*(?:/\*.*\*/|//.*|/\*.*|\*.*\*/)\s*$'
$token = [regex]'\bundefined[1-8]\b|\bparam_\d+\b|\blocal_(res)?(?=[0-9a-fA-F]*\d)[0-9a-fA-F]+\b|\b[a-z]{1,4}Var\d+\b|(?<![A-Za-z0-9])_?DAT_1[0-9a-fA-F]{8}\b|\bFUN_1[0-9a-fA-F]{8}\s*\(|\b(PTR_\w+|thunk_FUN_\w+|LAB_1[0-9a-fA-F]{8})\b|\bu?long(?:long)\b|\b(CONCAT|SUB|ZEXT|SEXT|SCARRY|SBORROW)\d{1,4}\b|\b(unaff|extraout)_\w+|\bin_([A-Z]\w*|stack_\w+)|\._\d+_\d+_\b|\b(switchD|caseD)_\w+|\b\w*Stack_[0-9a-f]+\b'
# Disassembly, address first or bytes first (both forms of decompiled/'s .asm.txt), and cross-reference rows (« 14xxxxxxx DATA »).
# Mnemonics in either case, up to sixteen characters with digits and a dotted suffix (CVTSI2SS, VBROADCASTF128, MOVSB.REP),
# after optional prefixes (LOCK, REP…, segment, DATA16, BND, NOTRACK); the address of nine digits, or of sixteen with leading
# zeros. Operands: a register, « dword ptr », a memory bracket, or an AT&T operand (%reg, %riz, disp(%reg,…) with a %seg:
# prefix or not, %seg:disp, $imm before an AT&T operand or an absolute address). Bytes after an address are groups of hex pairs separated by spaces, one group at least holding a digit; bytes of
# letters only (« cc », but also the words « fade », « dead ») count only when a gap (two spaces or more, or a tab) follows them,
# as in a listing's columns. After an address that opens the row come bytes, or a mnemonic in capitals after a colon, a gap or
# a single space (Ghidra), or, after a colon, a gap or a tab, a whole instruction in small letters (Capstone's
# « 0x%x:\t%s\t%s », objdump without bytes, transcriptions), case-sensitive: a mnemonic out of `$asmStop`'s words with two or
# up to four operands (registers, memory, segment:address, AT&T operands, numbers; the first not a bare number), then the end
# of the row or a « ; » or « # » comment; a one-operand one (push, pop, inc, dec, neg, not, bswap, mul, div, imul, nop, the
# shifts and rotations, prefetch, ldmxcsr, stmxcsr, cmpxchg8b/16b, clflush, fxsave, xsave, rdrand, setcc, the string ones
# with or without a size letter, xlat, the x87 ones, jumps) before a register, st(i) or memory alone; a jump, call, push,
# return or int to an address, or to a number or an AT&T $imm after a tab or a column gap; an instruction without operand
# alone, WAIT after a tab; AT&T suffixes (l, q, w, b; s, t, ll on x87). « 140123456 loads RAX », « 140123456: copies rax » and
# « 0x140123456: stores rax, then returns » are prose. A row counts when:
# - address, optional bytes holding a digit, a mnemonic that is no common English word, then an operand, a 0x number before a
#   comma, a Ghidra label (LAB_…), or the mnemonic again (decompiled/'s mnemonic column); after letter-only bytes, only an
#   operand or the repeat;
# - address, optional bytes, AND, OR, IN or SETS (also English words) before an operand or themselves;
# - address, optional bytes, a jump, call, push, return, loop or int to a 0x address (far ones too), to a bare address of nine
#   or sixteen digits (dumpbin, objdump, with objdump's « <name> » after it); to a number (decimal, -0x…, an AT&T $imm,
#   dumpbin's « 29h »): after a single space only after bytes holding a digit or in capitals; after a tab or a column gap,
#   also in small letters without bytes (the gate above), or after letter-only bytes in dumpbin's shape (sixteen-digit
#   address, colon, bytes in capitals), objdump's (colon, tab, bytes in small letters, spaces or not, a tab) or llvm-objdump's
#   (colon, a space, bytes, spaces or not, a tab); in capitals, to a name with a capital, digit, _ or :: inside it (not « Sites »);
# - address, optional bytes, an instruction without operand (RET, INT3, CLI, the string and x87 ones, AT&T's CLTQ…), alone or
#   with a lone number, no comment after it; WAIT and INTO, English words, only in capitals or after bytes holding a digit,
#   WAIT also in small letters after a tab or after dumpbin's sixteen-digit address;
# - bytes, then the address, then the mnemonic repeated, a mnemonic with an operand (or a 0x number after bytes holding a
#   digit), AND/OR/IN/SETS before an operand, a jump to an address, or an instruction without operand; the mnemonic no common
#   English word but AND, OR, IN, SETS; bytes holding a digit in their first group, or bytes of letters only (Ghidra's
#   .asm.txt) in capitals and followed by a gap, the address by a gap, the mnemonic in capitals;
# - a continuation row: objdump's address, a colon, a tab and bytes in small letters (two pairs or more, or one holding a
#   digit), alone, or objdump's own shape for one letter-only pair (spaces, a bare address, a colon, a tab, the pair, its trailing space); dumpbin's sixteen-digit address in capitals, a colon and bytes in capitals holding a digit, alone;
# - an .xrefs row: the address and one of Ghidra's reference types.
# A « ; comment » may follow a jump's address or name; after a mnemonic and its first operand outside the small-letter gate,
# anything may follow (the other operands). Instructions without operand end the row.
$asmStop = '(?!(?:is|are|was|were|be|and|or|but|the|a|an|in|of|to|at|on|as|by|for|from|with|without|calls|called|reads|writes|holds|sets|gets|returns|has|have|then|which|that|this|its|it)\b)'
$asmReg = '(?:[re]?[a-d]x|[re]?[sd]i|[re]?[sb]p|[a-d][lh]|[sd]il|[sb]pl|r(?:[89]|1[0-5])[dwb]?|[xyz]mm\d{1,2}|k[0-7]|st\d?|[c-gs]s|[re]ip)\b'
$asmAddr = '(0x)?(?:0{7})?14[0-9a-f]{7}'
$asmPrefix = '((lock|rep|repe|repne|repz|repnz|cs|ds|es|ss|fs|gs|data16|bnd|notrack)\s+)*'
$asmMn = '[a-z][a-z0-9]{1,15}(\.[a-z]+)?'
$asmPtr = '(?:byte|word|dword|fword|qword|mmword|tword|tbyte|xword|oword|xmmword|ymmword|zmmword)\s+ptr\b'
$asmMem = '\[\s*(?:' + $asmReg + '|0x[0-9a-f]+\s*\])'
$asmAttR = '(?:' + $asmReg + '|[re]iz\b)'
$asmAttReg = '\*?%(?:st\(\d\)|' + $asmAttR + ')'
$asmAttMem = '\*?(?:%[c-gs]s:)?-?(?:0x[0-9a-f]+|\d+)?\((?=[^)\r\n]*%)(?:%' + $asmAttR + ')?(?:,%' + $asmAttR + ')?(?:,\d)?\)'
$asmAttSeg = '\*?%[c-gs]s:-?(?:0x[0-9a-f]+|\d+)\b(?!\()'
$asmAtt = '(?:' + $asmAttMem + '|' + $asmAttSeg + '|' + $asmAttReg + '|\$-?(?:0x)?[0-9a-f]+\s*,\s*(?=\*?%|[-0-9a-fx:%cdefgs]*\(|0x[0-9a-f]+\s*$))'   # AT&T operands
$asmStrong = $asmReg + '|' + $asmPtr + '|' + $asmMem + '|' + $asmAtt
$asmJump = '(?:call|jmp|callf|jmpf|je|jne|jz|jnz|ja|jae|jb|jbe|jg|jge|jl|jle|js|jns|jo|jno|jp|jnp|jc|jnc|jna|jnae|jnb|jnbe|jng|jnge|jnl|jnle|jpe|jpo|jcxz|jecxz|jrcxz|loop|loope|loopne|loopz|loopnz|push|ret|retn|retf|lret|int)'
$asmTarget = '(?:0x[0-9a-f]+(?::0x[0-9a-f]+)?|(?:0{7})?14[0-9a-f]{7}\b)(\s+<[^>\r\n]*>)?'
$asmZero = '(?:ret|retn|retf|lret|iret|iretd|iretq|nop|int3|int1|hlt|leave|cdq|cqo|cwd|cwde|cdqe|cbw|cltq|cltd|cqto|cwtl|cwtd|cbtw|cld|std|clc|stc|cmc|cli|sti|pause|ud2|lfence|mfence|sfence|rdtsc|rdtscp|cpuid|syscall|sysret|endbr64|endbr32|vzeroupper|vzeroall|pushfq|popfq|pushf|popf|lahf|sahf|xgetbv|fwait|emms|xlat|xlatb|(?:movs|stos|lods|scas|cmps|ins|outs)[bwdq]|f(?:ldz|ld1|ldpi|ldl2e|ldl2t|ldlg2|ldln2|chs|abs|sqrt|sin|cos|sincos|ptan|patan|scale|rndint|xtract|prem|prem1|tst|xam|nop|ninit|nclex|incstp|decstp|compp|ucompp|2xm1|yl2x|yl2xp1))'
$asmEnd = '(\s*;.*)?\s*$'
# The small-letter gate: whole instructions only.
$asmMemL = '(?:(?:' + $asmPtr + '\s*)?(?:[c-gs]s:)?\[[^\]\r\n]*\]|' + $asmPtr + '\s*[c-gs]s:0x[0-9a-f]+\b)'
$asmOpL = '(?:' + $asmReg + '|st\(\d\)|' + $asmMemL + '|[c-gs]s:0x[0-9a-f]+\b|' + $asmAttMem + '|' + $asmAttSeg + '|' + $asmAttReg + ')'
$asmNumL = '(?:\$-?(?:0x)?[0-9a-f]+|-?(?:0x)?[0-9a-f]+h?)\b'
$asmLowEnd = '\s*(?:[;#].*)?$'
$asmX87 = 'f(?:ld|st|stp|ild|ist|istp|isttp|iadd|isub|isubr|imul|idiv|idivr|icom|icomp|xch|add|addp|sub|subp|subr|subrp|mul|mulp|div|divp|divr|divrp|com|comp|comi|comip|ucom|ucomp|ucomi|ucomip|free|ldcw|nstcw|stcw|nstsw|stsw)'
$asmOne = '(?:(?:push|pop|inc|dec|neg|not|bswap|mul|div|idiv|imul|nop|sal|sar|shl|shr|rol|ror|rcl|rcr|prefetch[a-z0-9]{0,4}|ldmxcsr|stmxcsr|cmpxchg8b|cmpxchg16b|xlat|xlatb|rdrand|rdseed|rdpid|clflush|clflushopt|clwb|fxsave|fxsave64|fxrstor|fxrstor64|xsave|xsave64|xrstor|xrstor64|set(?:n?[abceglopsz]|n?[abgl]e|p[eo])|(?:stos|lods|scas|movs|cmps|ins|outs)[bwdq]?|' + $asmJump + ')[lqwb]?|' + $asmX87 + '(?:ll|[lqwst])?)'
$asmTwoL = '\s+(?:' + $asmOpL + '|\$-?(?:0x)?[0-9a-f]+\b)\s*,\s*(?:' + $asmOpL + '|' + $asmNumL + ')(?:\s*,\s*(?:' + $asmOpL + '|' + $asmNumL + ')){0,2}' + $asmLowEnd
$asmLow = '(?=(?-i:(?:(?:lock|rep|repe|repne|repz|repnz|cs|ds|es|ss|fs|gs|data16|bnd|notrack)\s+)*)(?:' + $asmStop + '(?-i:[a-z][a-z0-9]{1,15})' + $asmTwoL +
    '|(?-i:and|or|in|sets)' + $asmTwoL +
    '|(?-i:' + $asmOne + ')\s+' + $asmOpL + $asmLowEnd +
    '|(?-i:' + $asmJump + '[lqw]?)\s+' + $asmTarget + $asmLowEnd +
    '|(?-i:' + $asmJump + '[lqw]?)(?:\t\s*|\s{2,})(?:-?\d+|-0x[0-9a-f]+|\$-?(?:0x)?[0-9a-f]+|[0-9][0-9a-f]*h)\b' + $asmLowEnd +
    '|(?-i:' + $asmZero + '[lqw]?)\s*$|(?<=\t)(?-i:wait)\s*$))'   # small letters, case-sensitive
$asmDigitBytes = '(?:(?:[0-9a-f]{2})+\s+)*?(?=[0-9a-f]*\d)(?:[0-9a-f]{2})+\s+(?:(?:[0-9a-f]{2})+\s+)*'
$asmLetterBytes = '(?:[0-9a-f]{2})+(?: (?:[0-9a-f]{2})+)*(?:\s{2,}|\t)'
$asmCaps = '(?=(?-i:[A-Z][A-Z0-9]+(\.[A-Z]+)?(\s|$)))'                                      # a mnemonic in capitals next
$asmSep = '(?::\s*|\s{2,}|\t\s*|\s+(?=' + $asmDigitBytes + '|' + $asmLetterBytes + ')|\s' + $asmCaps + ')'   # colon, gap, bytes, or a mnemonic in capitals
$asmLowAfterGap = '(?<=:\s*|\s{2}|\t)' + $asmLow                                                    # after a colon, a gap or a tab
$asmHead = '^\s*' + $asmAddr + $asmSep + '(?:' + $asmDigitBytes + '|' + $asmCaps + '|' + $asmLowAfterGap + ')' + $asmPrefix   # bytes holding a digit, or a mnemonic as above
$asmHeadB = '^\s*' + $asmAddr + $asmSep + $asmDigitBytes + $asmPrefix                                  # bytes holding a digit
$asmHeadAny = '^\s*' + $asmAddr + $asmSep + '(?:' + $asmDigitBytes + '|' + $asmLetterBytes + '|' + $asmCaps + '|' + $asmLowAfterGap + ')' + $asmPrefix   # letter-only bytes too
$asmPairs = '(?:[0-9a-f]{2})+(?: (?:[0-9a-f]{2})+)*'
$asmGap = '(?:\s{2,}|\t\s*)'
$asmBytesFirstD = '^\s*(?=[0-9a-f]*\d)' + $asmPairs + '\s+' + $asmAddr + '\s+' + $asmPrefix        # bytes holding a digit
$asmBytesFirstL = '^\s*(?-i:(?:[0-9A-F]{2})+(?: (?:[0-9A-F]{2})+)*)' + $asmGap + $asmAddr + $asmGap + $asmPrefix + $asmCaps                         # letter-only bytes too, gaps
$asmBytesFirst = '(?:' + $asmBytesFirstD + '|' + $asmBytesFirstL + ')'
$xrefType = '(?:DATA|READ|WRITE|READ_WRITE|READ_IND|WRITE_IND|READ_WRITE_IND|INDIRECTION|PARAM|EXTERNAL_REF|FLOW|FALL_THROUGH|THUNK|(?:UN)?CONDITIONAL_(?:CALL|JUMP)|COMPUTED_(?:CALL|JUMP)(?:_TERMINATOR)?|CALL_TERMINATOR|JUMP_TERMINATOR|CONDITIONAL_(?:CALL|COMPUTED_CALL|COMPUTED_JUMP)_TERMINATOR|\w+_OVERRIDE_\w+)'
$asmLine = [regex]('(?i)' + $asmHead + $asmStop + '(?<m>' + $asmMn + ')\s+(' + $asmStrong +
    '|0x[0-9a-f]+\s*,|(?:LAB|FUN|DAT|SUB|PTR|thunk_FUN|switchD|caseD)_\w+|\k<m>\b)' +
    '|' + $asmHeadAny + $asmStop + '(?<a>' + $asmMn + ')\s+(' + $asmStrong + '|\k<a>\b)' +
    '|' + $asmHeadAny + '(?<n>and|or|in|sets)(\.[a-z]+)?\s+(' + $asmStrong + '|\k<n>\b)' +
    '|' + $asmHeadAny + $asmJump + '[lqw]?\s+' + $asmTarget + $asmEnd +
    '|' + $asmHeadB + $asmJump + '[lqw]?\s+(?:-?\d+|-0x[0-9a-f]+|\$-?(?:0x)?[0-9a-f]+|[0-9][0-9a-f]*h)\b' + $asmEnd +
    '|' + $asmHead + '(?-i:' + $asmJump + '[lqw]?)(?:\t\s*|\s{2,})(?:-?\d+|-0x[0-9a-f]+|\$-?(?:0x)?[0-9a-f]+|[0-9][0-9a-f]*h)\b' + $asmLowEnd +
    '|^\s*(?-i:0{7}14[0-9A-F]{7}):\s+(?-i:[0-9A-F]{2}(?: [0-9A-F]{2})*)\s{2,}(?-i:' + $asmJump + ')\s{2,}(?:-?\d+|-0x[0-9a-f]+|\$-?(?:0x)?[0-9a-f]+|[0-9][0-9a-f]*h)\b' + $asmLowEnd +
    '|^\s*' + $asmAddr + ':(?:\t| )(?-i:[0-9a-f]{2}(?: [0-9a-f]{2})*)\s*\t(?-i:' + $asmJump + '[lqw]?)\s+(?:-?\d+|-0x[0-9a-f]+|\$-?(?:0x)?[0-9a-f]+|[0-9][0-9a-f]*h)\b' + $asmLowEnd +
    '|' + $asmHead + '(?-i:' + $asmJump.ToUpperInvariant() + ')\s+(?-i:[A-Za-z_][a-z]*[A-Z0-9_:][\w:.<>~]*|(?:-?\d+|-0x[0-9a-f]+|\$-?(?:0x)?[0-9a-f]+|[0-9][0-9a-f]*h)\b)' + $asmEnd +
    '|' + $asmHeadAny + $asmZero + '[lqw]?(\s+-?\d+)?\s*$' +
    '|' + $asmHeadB + '(?:wait|into)\s*$|' + $asmHead + '(?-i:WAIT|INTO)\s*$|' + $asmHead + '(?<=\t)(?-i:wait)\s*$|^\s*(?-i:0{7}14[0-9A-F]{7}):\s+(?-i:wait)\s*$' +
    '|' + $asmBytesFirst + $asmStop + '(?<b>' + $asmMn + ')\s+\k<b>\b' +
    '|' + $asmBytesFirst + '(?<c>and|or|in|sets)(\.[a-z]+)?\s+\k<c>\b' +
    '|^\s*(?=[0-9a-f]*\d)' + $asmPairs + '\s+' + $asmAddr + '\s+' + $asmPrefix + $asmStop + $asmMn + '\s+0x[0-9a-f]+\b' +
    '|' + $asmBytesFirstD + $asmStop + $asmMn + '\s+(' + $asmStrong + ')' +
    '|' + $asmBytesFirstL + $asmStop + '(?-i:[A-Z][A-Z0-9]{1,15}(\.[A-Z]+)?)\s+(' + $asmStrong + ')' +
    '|' + $asmBytesFirst + '(?:and|or|in|sets)(\.[a-z]+)?\s+(' + $asmStrong + ')' +
    '|' + $asmBytesFirst + $asmJump + '\s+' + $asmTarget + $asmEnd +
    '|' + $asmBytesFirst + $asmZero + '\s*$' +
    '|^\s*' + $asmAddr + ':\t\s*(?-i:(?=[0-9a-f ]*\d)[0-9a-f]{2}(?: [0-9a-f]{2})*|[0-9a-f]{2}(?: [0-9a-f]{2})+)\s*$' +
    '|^ +(?-i:14[0-9a-f]{7}):\t(?-i:[0-9a-f]{2})[ \t]+\r?$' +
    '|^\s*(?-i:0{7}14[0-9A-F]{7}):\s+(?=[0-9A-F ]*\d)(?-i:[0-9A-F]{2}(?: [0-9A-F]{2})*)\s*$' +
    '|^\s*' + $asmAddr + '\s+(?-i:' + $xrefType + ')\s*$')
# The self-tests' Ghidra labels are written in two pieces, so that this file holds no decompiler name of its own.
$lab = 'LAB' + '_14012ab00'; $thunk = 'thunk' + '_FUN_14012ab00'; $switch = 'switch' + 'D_14012ab00::case' + 'D_3'
foreach ($t in '14012abcd  CVTSI2SS XMM0,EAX', '14012abcd  VBROADCASTSS YMM0,dword ptr [RAX]', '140f00101  PUSH     PUSH RDI',
    '14012abcd  MOV qword ptr [RSP + 0x8],RBX', '14012abcd  MOV R8,RAX', '  14012abcd: 48 8b c4   mov rax, rsp', '14012abcd  RET',
    '488bc4  14012abcd  MOV RAX,RSP', '14012abcd DATA', '14012abcd  AND EAX,0xff', '14012abcd  OR ECX,EDX', '140f00101  AND      AND EAX,0x1',
    '488bc4  14012abcd  AND EAX,ECX', '  14012abcd: 83 e0 0f   and eax, 0xf', '14012abcd  OR byte ptr [RAX],0x1', "14012abcd  JZ $lab",
    '14012abcd  CALL 0x140f00212', '14012abcd  MOVSB.REP RDI,RSI', '14012abcd  LOCK CMPXCHG dword ptr [RCX],EDX', '14012abcd  VBROADCASTF128 YMM0,xmmword ptr [RAX]',
    '14012abcd  RET 0x8', '14012abcd  CALL ParticleSort', "14012abcd  JMP $thunk", "14012abcd  JMP $switch", '14012abcd  JC ParticleSort',
    '14012abcd  LOOP LoopTop', '14012abcd  PUSH 0x8', '  14012abcd: c3   ret', '14012abcd  LEA RAX,[RIP + 0x10]', '  14012abcd: cc   int3',
    '14012abcd cc   INT3', 'CC  14012abcd  INT3', '  14012abcd: eb fe   jmp 0x14012abcd', '  14012abcd: fc   cld', '  14012abcd: c5 f8 77   vzeroupper',
    '  14012abcd: f3 0f 1e fa   endbr64', '  14012abcd: 0f 05   syscall', '14012abcd  MOV [RSP + 0x8],RBX', '14012abcd  JMP [0x140f00212]',
    '14012abcd UNCONDITIONAL_CALL', '14012abcd READ', '140f00323  RETF', '140f00434  CLI', '140f00545  IRETD', 'CC  140f00656  INT3     INT3',
    'EBFE  140f00656  JMP      JMP 0x140f00656', 'FFCB  140f00767  DEC      DEC EBX', 'AB  140f00878  STOSD    STOSD RDI', 'CF  140f00989  IRETD    IRETD',
    'B9FDFFFFFF  140f00a9a  MOV      MOV ECX,0xfffffffd', 'FFC9  140f00bab  DEC ECX', 'EB9C  140f00cbc  JMP 0x140f00dcd', 'F0800C2402  140f00ede  OR.LOCK byte ptr [RSP],0x2', '140f00fef  FFCD  DEC EBP', '83CBFF  140f01100  OR       OR EBX,0xffffffff',
    '2403  140f01211  AND      AND AL,0x3', '  140f01322  CALL 0x140f01433   ; a comment', '0000000140f01544  48 8b 42 18  mov rax, qword ptr [rdx + 0x18]',
    '  14012abcd: 6a 08   push 8', '  14012abcd: cd 03   int 3', '14012abcd  PUSH 8', "  14012abcd:`tcc`tint3", '140f01655  JMPF 0x1234:0x56789abc',
    '  14012abcd: 9b   wait', '14012abcd  WAIT', "CC`t140e00211`tINT3`tINT3", '140f01766 PUSH RBP', '140f01877 LEA RBP,[RSP + -0x1d8]',
    '  0000000140F01988: 77 2c              ja          0000000140F01A99', '  0000000140F01BAA: 83 FA 0C           cmp         edx,0Ch', '  0000000140F01CBB: 45', "0x140f01544:`tmov`trax, qword ptr [rdx + 0x18]", "   140f01544:`tmov    rax,QWORD PTR [rdx+0x18]",
    '140f01544  mov rax, qword ptr [rdx+0x18]', '0x140f01544  lea rcx, [rip+0x100]', "0x140f01544:`tret", "0x140f01544:`tcall`t0x140e00334",
    "   140f01544:`te8 2b 00 00 00 `tcall   140f01dcc <FUN>", "   140f01544:`teb fe`tjmp    140f01544", 'FF E0  14012abcd  JMP RAX',
    'EB FE  14012abcd  JMP 0x14012abcd', "   140f01edd:`t33 22 11 ", "   140f01544:`t48 8b 42 18 `tmov    0x8(%rcx),%rax", "   140f01544:`tmov    %rsp,%rbp",
    "   140f01544:`te8 2b 00 00 00 `tcallq  140f01dcc <FUN>", "   140f01544:`tc3 `tretq", "0x140f01544:`tcall`trax", "0x140f01544:`tjmp`tqword ptr [rip + 0x10]",
    "0x140f01544:`tnop`tdword ptr [rax + rax]", "0x140f01544:`tand`teax, 0xf", "0x140f01544:`tcdqe", "0x140f01544:`trep stosb`tbyte ptr [rdi], al",
    "0x140f01544:`tlock cmpxchg`tdword ptr [rcx], edx", "0x140f01544:`tpshufb`txmm0, xmm1", "0x140f01544:`tbswap`teax", "0x140f01544:`tvzeroupper",
    "0x140f01544:`tmovmskps`teax, xmm0", "0x140f01544:`tpush`t8", "0x140f01544:`tret`t8", "0x140f01544:`tint`t3", "0x140f01544:`tfld`tst(1)",
    "0x140f01544:`tfstp`tst(0)", "   140f01544:`tfld    st(1)", "   140f01544:`t6a 08 `tpushq  `$0x8", "   140f01544:`tretq   `$0x8", "   140f01544:`tint    `$0x29",
    "   140f01544:`t48 98 `tcltq", "   140f01544:`tcltd", "   140f01544:`tcs nopw 0x0(%rax,%rax,1)", "   140f01544:`tnotrack jmp *%rax",
    "   140f01544:`tmov    `$0x1,%eax", "   140f01544:`tlea    0x0(,%rax,8),%rcx", "0x140f01544:`timul`teax, ecx, 0x10", "  140f01fee:`tff ",
    "   140f01544:`trep stos %rax,%es:(%rdi)", "   140f01544:`trep movsq %ds:(%rsi),%es:(%rdi)", "   140f01544:`tmov    %gs:0x58,%rax",
    "   140f01544:`tnopw   %cs:0x0(%rax,%rax,1)", "   140f01544:`tdata16 nopw %cs:0x0(%rax,%rax,1)", "   140f01544:`tsar    %eax",
    "   140f01544:`tprefetcht0 (%rax)", "0x140f01544:`tprefetcht0`tbyte ptr [rax]", "0x140f01544:`tstmxcsr`tdword ptr [rsp + 8]",
    "0x140f01544:`tlock cmpxchg16b`txmmword ptr [r8]", "   140f01544:`tflds   (%rax)", "0x140f01544:`tvinsertps`txmm0, xmm0, xmm1, 0x10",
    "   140f01544:`tlea    0x0(%rsi,%riz,1),%esi", "   140f01544:`tc7 04 25 ee dd cc bb 01 `tmovl   `$0x1,0xbbccddee", "0x140f01544:`twait", "0x140f01544:`txlatb",
    "   140f01544:`tmovabs rax,ds:0x140123456", '  0000000140F01BAA: CC                 int         3', "   140f01544:`tcd ab `tint    `$0xab",
    '  0000000140F01BAA: CD 29              int         29h', '  0000000140F01BAA: 6A 0A              push        0Ah', "0x140f01544:`tpush`t-0x10", '  140001000:  movsd xmm1,mmword ptr [rax]',
    '  0000000140F01BAA: F2 41 0F 11 BF C7 A3 05 00  movsd       mmword ptr [r15+5A3C7h],xmm7', '  140001000:  rep stos    byte ptr [rdi]', '  140001000:  push        35h',
    '  140001000:  ret         10h', '  140001000:  int         29h', "   140f01544:`tcd ab                `tint    `$0xab",
    "   140f01544:`tca fe ff             `tretf   `$0xfffe", "  140f01544: cd ab                        `tint`t`$0xab", '  0000000140F020FF: wait',
    '  0000000140F02210: xlat        byte ptr [rbx]', "   140f01544:`tc2 10 00 `tlret   `$0x10", '  140001000: cd 29 int 29h', '140001000  PUSH 29h', "   140f01544:`tincb   0x10(%rax)", "   140f01544:`tlret", "0x140f01544:`tfld`txword ptr [rax]",
    "0x140f01544:`trdrand`teax", "0x140f01544:`tfiadd`tdword ptr [rax]") { if (-not $asmLine.IsMatch($t)) { throw "Self-test: the disassembly pattern misses « $t »" } }
foreach ($t in '0x140123456 is the frame''s entry.', '140123456 calls the sorter.', '0x140123456 called 3 times per frame',
    '14012abcd Data from the table', '0x140123456 and its caller', '0x140123456 in the menu', '0x140123456 and 0x140123460 are its two callers',
    '0x140123456 is [FrameUpdate](x.md)', '140123456 reads [rcx+0x10]', '0x140123456 to 0x140123500', '0x140123456 is 0x40 bytes long',
    '140123456 returns rax', '0x140123456 reports nothing', '0x140f02321 and 0x140F02432 and its callers', '0x140123456 calls [Foo](f.md)',
    '0x140123456 spans 0x40 bytes', '0x140123456 takes 0x20 bytes', '0x140123456 precedes 0x140123460', '0x140123456 be careful',
    '0x140123456 dead code', '0x140123456 ad hoc', 'Add 0x140123456 hooks here', '0x140123456 and [the table][ref]', '0x140123456 or [D-0283] says',
    '0x140123456 in [1] above', '0x140123456 touches [Foo](f.md)', '0x140123456 in [the menu](m.md)', '0x140123456 FrameUpdate',
    '0x140123456 crashes', '0x140123456 fails', '0x140123456 hangs', '0x140123456 TODO', '0x140123456 OK', '0x140123456 call sites',
    '0x140123456 NOTE', '140123456: fade cdq', '0x140123456 be nop', '0x140123456 push 2', '0x140123456 CALL Sites', '0x140123456 call 3', '0x140123456 loop 2', '0x140123456 PUSH Back',
    '140123456 INT Overflow', '0x140123456 wait', '0x140123456 wait 2', '0x140123456 Wait', '0x140123456 into 3', '0x140123456 pause; see below',
    '0x140123456 leave; the caller resumes', '0x140123456 ret; the caller', 'Add 0x140123456 into rax', 'Feed 0x140123456 into rax',
    'add 0x140123456 very very', 'bead 0x140123456 or ds', 'fade 0x140123456 call 0x140123500', 'Add  0x140123456  into rax',
    'ad  0x140123456  so rax', 'fade  140123456  is is', '  0x140123456 into rax, then calls the sorter', '  140123456 loads RAX from [RDI] (the vtable)',
    '  140123456 via rcx; the caller', '  140123456 when eax is zero', '  140123456 if rcx is null', '  140123456 not rax',
    ('  0x140123456 wraps ' + 'FUN' + '_140123500'), 'bead  0x140123456  or ds', 'fade  0x140123456  call 0x140123500', 'fade  140123456  in in',
    'fade  140123456  very very', 'bead  0x140123456  and rax', 'Feed  0x140123456  sets al', 'Feed  0x140123456  push 0x140123500',
    'Fade  0x140123456  pause', 'Abbe  0x140123456  loads loads', '140123456: copies rax into the slot', '0x140123456: loads rax from the table',
    '0x140123456  loads rax from [rdi]', "0x140123456`tloads rax from [rdi]", '0x140123456 be added 0x10, then', '140123456: 12', '0x140123456: 64', '0x140123456:  10 20', '0x140123456: copies rcx', '0x140123456  maps rax',
    '0x140123456  test the result', '0x140123456: call it twice', '0x140123456  ret; then', '0x140123456: Test rax, then branch on the result',
    '0x140123456: Add 0x10, then multiply', '0x140123456: Sub 0x20, as before', '0x140123456: Push rbx first', '140123456:  Pop rbp and return',
    '0x140123456  Mov rax into the slot', "0x140123456`tCmp eax against the count", '0x140123456: Setup 0x140123500, see below',
    '0x140123456: Jumps 0x140123500, then returns', '0x140123456: add 0x10, then', '0x140123456: copies rcx into the slot',
    '0x140123456: stores rax, then returns', '140123456: copies rcx, rdx and r8 into the frame', '0x140123456: loads [rdi] first',
    '0x140123456  moves [rcx+0x10] into the slot', '0x140123456: clears eax, then calls', '0x140123456  zeroes eax, ecx and edx',
    '0x140123456: uses qword ptr to the table', '0x140123456: nop dword ptr, as padding', '0x140123456: and rax, then the mask',
    '0x140123456: in rax, the result', '0x140123456: test rax, then branch on the result', '0x140123456: add rax, then multiply',
    ('0x140123456: costs ' + '$' + '5, roughly'), ('0x140123456: saves ' + '$' + '10, per frame'), '0x140123456: prints %llx values',
    '0x140123456: logs %ls strings', ('0x140123456 TODO ' + '$' + '5, later'), "0x140123456:`tbe", "0x140123456:`tad", '0x140123456  ad  push  2', '140123456 bead  loop  10', '0x140123456 fade  int  29h', '0x140123456:  ab  call  12h',
    "140123456`tdead`tcall`t3", '0x140123456: fade  push  2', "  140123456:`tad", "  140123456:`tbe", '0x140123456: loop 2',
    '0x140123456: call 3', '0x140123456: push 1', '0x140123456: int 3', '0x140123456: ret 0', '140123456:  loop 1', '0x140123456: push 2; see below',
    '0x140123456: fade  push 2', '0x140123456: wait') { if ($asmLine.IsMatch($t)) { throw "Self-test: the disassembly pattern takes prose « $t »" } }
# The game's shader programmes as fxc /dumpbin prints them: dcl_ lines and instructions on registers (r0.xyzw, o0.xy).
$shaderLine = [regex]'^\s*(\d+:\s*)?(dcl_\w+|(mov|mad|mul|add|dp[234]|rsq|sqrt|max|min|sample\w*|ld\w*|movc|lt|ge|and|ftoi|itof|div|exp|log|frc|round_\w+)(_sat)?\s+[ro]\d+\.[xyzw]{1,4}\b)'
$cbRef = [regex]'\bcb\d+\[\d+\]\.[xyzw]{1,4}\b'
function Test-Listing([string]$line) { $asmLine.IsMatch($line) -or $shaderLine.IsMatch($line) }
# A listing line replaced, its prefix (quotes, list marker, check box, comment mark) or its table cells kept.
function Convert-ListingLine([string]$line) {
    $eol = if ($line.EndsWith("`r")) { "`r" } else { '' }
    if ($line.IndexOf('|') -ge 0) { return ((@($line.TrimEnd("`r") -split '\|', -1 | ForEach-Object { if ($_.Trim() -and (Test-Listing $_.Trim())) { " $listingPlaceholder " } else { $_ } }) -join '|') + $eol) }
    $pre = [regex]::Match($line, '^(?:\s*(?:>|[-*+](?=\s)|\d+[.)](?=\s)|\[[ xX]\]|//+|#+))*\s*').Value
    return $pre + $listingPlaceholder + $eol
}
# A page's line behind a quote, a list marker, a table cell or a comment mark is judged without it.
function Test-ListingPrefixed([string]$line) {
    if (Test-Listing $line) { return $true }
    $bare = $line -replace '^(?:\s*(?:>|[-*+](?=\s)|\d+[.)](?=\s)|\[[ xX]\]|//+|#+))+\s*', ''
    if ($bare -ne $line -and (Test-Listing $bare)) { return $true }
    if ($line.IndexOf('|') -ge 0) { foreach ($cell in $line -split '\|') { if ($cell.Trim() -and (Test-Listing $cell.Trim())) { return $true } } }   # a table's cells
    return $false
}
$placeholder = '[decompiled or disassembled excerpt removed from the light copy (D-0367): rebuild the function with kit/Build-Reconstruction.ps1 and read its DS3-1152-F file]'
# Fences per CommonMark: three or more backticks or tildes, optionally inside block quotes; the closer is the same character, at
# least as long, alone on its line. A fence left open fails the page (the boundaries would be out of step).
$fenceOpen = [regex]'^(\s*(?:>\s?)*(?:(?:[-*+]|\d+[.)])\s+)?)\s{0,3}(`{3,}|~{3,})'
# An instruction quoted inline (a code span outside fences, a span wrapped over lines included), each « ; »-separated piece
# judged, a leading « ... » aside, and replaced by a placeholder (the prose around it and the lines' own prefixes kept):
# - a line of a listing (the disassembly pattern above: an address or bytes first);
# - a mnemonic with a register or a memory operand and a second operand, or with a lone memory operand (a size word with or
#   without « ptr », and inside the brackets a register not inside a word, a 0x number, an executable address or an « h »
#   number, or a bare number alone); type words (« float dx, dy ») are not mnemonics;
# - « and », « or », « in », « sets », « xor » on a register or a memory operand; « ret » with a count;
# - a jump, a call, a « lea », « mov » or « push » to an executable address or a FUN_/LAB_ name;
# - AT&T forms (« [instruction removed from the light copy (D-0367)] », « jmp *%rax »);
# - a shader instruction: a declaration (dcl_…), or an opcode with its suffixes before a register (r, o, v, x, u, g, t,
#   indexed, or named such as oDepth) and a comma or nothing; and the shader listing pattern above.
# A constant's name (« cb0[1].y ») stays.
$inlineReg = '(?<![\w%$])' + $asmReg
$inlineMem = '(?:(?:byte|word|dword|fword|qword|mmword|tword|tbyte|xword|oword|xmmword|ymmword|zmmword)(?:\s+ptr)?\s*)?(?:[c-gs]s:)?\[[^\]\r\n]*(?:' + $inlineReg + '|0x[0-9a-f]+|\b14[0-9a-f]{7}\b|\b[0-9a-f]+h\b)[^\]\r\n]*\]'
$inlineMemSpan = '(?:' + $inlineMem + '|(?:(?:byte|word|dword|qword)(?:\s+ptr)?\s*)?\[\s*-?\d[0-9a-f]*h?\s*\])'   # in a span, a bare number too (« [0] »)
$inlineAsm = [regex]('(?i)^\s*(?:(?:lock|rep|repe|repne|repz|repnz)\s+)?(?:' +
    $asmStop + '(?!(?:float|double|half|int|uint|bool|char|long|auto|const|unsigned|signed)\b)(?:' + $asmMn + ')\s+(?:(?:' + $inlineReg + '|' + $inlineMemSpan + ')\s*,\s*\S|' + $inlineMemSpan + '\s*$)' +
    '|(?:and|or|in|xor)\s+(?:' + $inlineReg + '\s*,|' + $inlineMem + ')|set[a-z]{1,3}\s+(?:' + $inlineReg + '|' + $inlineMem + ')\s*$' +
    '|ret[nf]?q?\s+(?:0x)?[0-9a-f]+h?\s*$' +
    '|(?:callq?|jmpq?|j[a-z]{1,4}|lea|mov|push)\s+(?:short\s+|near\s+)?(?:(?:0x)?(?:0{7})?14[0-9a-f]{7}\b|(?:FUN|LAB|thunk_FUN)_1[0-9a-f]{8}\b)' +
    '|(?:' + $asmStop + '[a-z]{2,10}|(?:and|or|xor|in)[bwlq]?)\s+(?:\$-?(?:0x)?[0-9a-f]+\s*,\s*[^,\s]*%|%' + $asmReg + '\s*(?:,|$)|\*%' + $asmReg + '|-?(?:0x)?[0-9a-f]*\(%' + $asmReg + '[^)]*\)\s*(?:,|$)))')
$inlineShader = [regex]'^\s*(?:(?-i:dcl_\w+)|(?-i:[a-z][a-z0-9_]*(?:\([^)]*\))*(?:_sat)?)\s+-?(?-i:(?:[rovxugt]\d+(?:\[[^\]]*\])?|o(?:Depth\w*|Mask)|v[A-Z]\w*))(?:\.[xyzw]{1,4}|\.\*|\.x\.\.w)?\s*(?:,|$))'
$inlinePlaceholder = '`[instruction removed from the light copy (D-0367)]`'
$inlineSpan = [regex]'(?<!`)`([^`]+)`(?!`)'
$inlineJump = [regex]('(?i)^\s*(?:call|jmp)q?\s+(?:(?:qword|dword)(?:\s+ptr)?\s*)?\[[^\r\n]*(?:\+\s*0x|\d|' + $inlineReg + ')[^\r\n]*\](?:\s*[-+]\s*(?:0x)?[0-9a-f]+)?\s*$')   # « JMP [[+0x38]]+0x18 »
$inlineAtt = [regex]('(?i)^\s*[a-z]{2,10}\s+(?:\*-?(?:0x)?[0-9a-f]*\(%' + $asmReg + '|\*%' + $asmReg + '|%[c-gs]s:)')   # « callq *0x10(%rax) », « mov %gs:0x58,%rax »
# Decompiled code paraphrased inline: two statements or more (split at « ; », « { », « } ») with the game's references.
function Test-InlinePseudo([string]$span) {
    if (-not ($gameRef.IsMatch($span) -or $span -match '\[\s*(?:0x)?14[0-9a-fA-F]{7}\s*\]')) { return $false }
    $c = @(($span -replace '\s*\r?\n[ \t>]*', ' ') -split '[;{}]' | Where-Object { $_.Trim() -and (Test-PseudoLine $_) }).Count
    return $c -ge 2
}
function Test-InlineInstruction([string]$span) {
    if (Test-InlinePseudo $span) { return $true }
    foreach ($piece in ($span -replace '\s*\r?\n[ \t>]*', ' ') -split ';') {
        $piece = $piece -replace '^\s*(?:\.\.\.|…)\s*', ''
        if ($asmLine.IsMatch($piece) -or $inlineAsm.IsMatch($piece) -or $inlineShader.IsMatch($piece) -or $shaderLine.IsMatch($piece) -or $inlineJump.IsMatch($piece) -or $inlineAtt.IsMatch($piece)) { return $true }
        # an address label first (« [instruction removed from the light copy (D-0367)] »)
        $bare = $piece -replace '^\s*(?:0x)?[0-9a-f]{6,16}:?\s+', ''
        if ($bare -ne $piece -and ($inlineAsm.IsMatch($bare) -or $inlineShader.IsMatch($bare))) { return $true }
    }
    return $false
}
# A paragraph's spans replaced (lines joined by their own breaks; a span crossing a break keeps the break and the next line's
# prefix, so the lines stay as many).
function Convert-InlineSpans([string]$para, [ref]$inline) {
    if (-not $para.Contains('`')) { return $para }
    $sb = [Text.StringBuilder]::new(); $at = 0
    foreach ($m in $inlineSpan.Matches($para)) {
        if (-not (Test-InlineInstruction $m.Groups[1].Value)) { continue }
        [void]$sb.Append($para, $at, $m.Index - $at); [void]$sb.Append($inlinePlaceholder)
        foreach ($b in [regex]::Matches($m.Value, '\r?\n[ \t>]*')) { [void]$sb.Append($b.Value) }
        $at = $m.Index + $m.Length; $inline.Value++
    }
    if (-not $at) { return $para }
    [void]$sb.Append($para, $at, $para.Length - $at); return $sb.ToString()
}
# An instruction written out of code spans, in prose or in a comment: a real x86 mnemonic, a register (one that reads as no
# word: rax, eax, r9d, xmm1, rip; an 8- or 16-bit one only before a register, memory or a number) or a memory operand holding
# one or an executable address, a comma and up to three more operands (a number starts with a digit); « and »/« or » in small
# letters only on memory or a 0x number; a lone sized memory operand holding a register or a number after inc, push, set…,
# fst… and their kind; a call or jump through a slot (to an address alone it stays); or a shader opcode, a register, a comma
# and every operand after it. An address label before it goes with it. The
# stretch is replaced, the rest of the line kept. Calls and jumps to an address stay (the call graph is a landmark).
$proseReg = '(?<![\w%$])(?:r[a-d]x|e[a-d]x|r[sd]i|e[sd]i|r[sb]p|e[sb]p|r(?:[89]|1[0-5])[dwb]?|[xyz]mm\d{1,2}|[re]ip)\b'
$proseMem = '(?:(?:byte|word|dword|qword|xmmword|ymmword)(?:\s+ptr)?\s*)?(?:\[[^\]\r\n]*(?:' + $proseReg + '|(?<![0-9a-f])(?:0x)?14[0-9a-f]{7}\b)[^\]\r\n]*\])'
$proseNum = '-?(?:0x[0-9a-f]+|\d[0-9a-f]*h?)\b'   # a number starts with a digit (« each », « dead » are no numbers)
$proseOp = '(?:' + $proseReg + '|' + $inlineMem + '|' + $inlineReg + '|' + $proseNum + ')'
$proseReg8 = '(?<![\w%$])(?:[a-d]l|[a-d]h|[a-d]x|sil|dil|spl|bpl|si|di|r(?:[89]|1[0-5])[bw])\b'   # 8 and 16 bits: only before a register, memory or a number
$proseMn = 'mov(?:lh|hl)ps|movmsk\w+|sh[lr]x|sarx|hadd\w+|dpp[sd]|mov(?:s[sdxbwq]?|ap[sd]|up[sd]|zx|sxd?|[dq]|dq[au]|h?l?p[sd]|abs|nt\w*|be)?|lea|adc|add(?:s[sd]|p[sd])?|sub(?:s[sd]|p[sd])?|sbb|i?mul(?:s[sd]|p[sd])?|i?div(?:s[sd]|p[sd])?|andn|andn?p[sd]|xor(?:p[sd])?|orp[sd]|cmp(?:xchg\w*|s[sd]|p[sd]|[a-z]{2,5}p[sd])?|mov(?:s[hl]|d)dup|pext|pdep|adcx|adox|test|u?comis[sd]|cvt\w+|sqrt[sp][sd]|rsqrt[sp]s|rcp[sp]s|max[sp][sd]|min[sp][sd]|sh[lr]d?|sa[rl]|ro[lr]|rc[lr]|bt[src]?|bs[fr]|cmov[a-z]{1,3}|xchg|xadd|shufp[sd]|unpck[hl]p[sd]|insertps|extractps|blendv?p[sd]|round[sp][sd]|lzcnt|tzcnt|popcnt|crc32|imul|v(?:mov|add|sub|mul|div|fn?m(?:add|sub)|xor|and|or|cmp|max|min|sqrt|rsqrt|rcp|round|hadd|dp|shuf|perm|broadcast|insert|extract|blend|cvt|unpck|u?comi|gather|test|p[a-z])\w*|p(?:add|sub|mul|madd|and|or|xor|shuf|unpck|cmp|max|min|s[lr][la]|ack|insr|extr|mov|blend|test|alignr)\w*'
$proseLabel = '(?:(?<![\w])(?:0x)?14[0-9a-f]{7}:?\s+)?(?<![\w.-])(?:lock\s+)?'
$proseAsm = [regex]('(?i)' + $proseLabel + '(?:(?:' + $proseMn + ')\s+(?:(?:' + $proseReg + '|' + $proseMem + ')\s*,\s*' + $proseOp + '(?:\s*,\s*' + $proseOp + '){0,2}|' +
    $proseReg8 + '\s*,\s*(?:' + $proseReg8 + '|' + $proseReg + '|' + $inlineMem + '|' + $proseNum + '))' +
    '|(?-i:AND|OR)\s+(?:' + $proseReg + '|' + $proseMem + '|' + $proseReg8 + ')\s*,\s*' + $proseOp +   # « and », « or » in capitals,
    '|(?:and|or)\s+(?:(?:' + $proseReg + '|' + $proseReg8 + ')\s*,\s*(?:' + $inlineMem + '|-?0x[0-9a-f]+\b)|' + $proseMem + '\s*,\s*' + $proseOp + ')' +   # in small letters on memory or a 0x number
    '|(?:inc|dec|push|pop|not|neg|mul|div|idiv|imul|set(?:n?[abceglopsz]|n?[abgl]e|p[eo])|nop[wl]?|fst\w*|fld\w*|fi?add|fi?mul)\s+(?:byte|word|dword|qword|tword|xmmword)(?:\s+ptr)?\s*\[[^\]\r\n]*(?:' + $proseReg + '|0x|\d)[^\]\r\n]*\]' +
    '|(?-i:(?=[A-Z][A-Z0-9]*\s))(?:' + $proseMn + ')\s+(?:by|from|into|to|with)\s+\[[^\]\r\n]*' + $proseReg + '[^\]\r\n]*\]' +   # « MULSS by [RSP+0x18] »
    '|(?:' + $proseMn + ')\s+\[[^\]\r\n]*' + $proseReg + '[^\]\r\n]*\](?!\s*(?:[=,(]|[-+*/|&^]=))' +   # « MULPS [RDI+0x48] »
    '|(?<![\w%])[a-z]{2,10}\s+(?:-?(?:0x)?[0-9a-f]*\(%' + $asmReg + '[^)]*\)|%' + $asmReg + '|\$-?(?:0x)?[0-9a-f]+)\s*,\s*(?:%' + $asmReg + '|-?(?:0x)?[0-9a-f]*\(%' + $asmReg + '[^)]*\))' +   # AT&T
    '|(?:call|jmp)\s+(?:(?:qword|dword)(?:\s+ptr)?\s*\[(?!\s*(?:0x)?14[0-9a-f]{7}\s*\])[^\]\r\n]*\]|\[[^\]\r\n]*' + $proseReg + '[^\]\r\n]*\]))')   # a lone sized memory operand; a call or jump through a slot (to an address alone it stays)
$shaderOp = '-?\|?(?:[rovxtsug]\d+(?:\[[^\]]*\])?(?:\.[xyzw]{1,4})?|v[A-Z]\w*(?:\.[xyzw]{1,4})?|o(?:Depth\w*|Mask)|cb\d+\[[^\]]*\](?:\.[xyzw]{1,4})?|icb\[[^\]]*\](?:\.[xyzw]{1,4})?|vicp(?:\[[^\]]*\])+(?:\.[xyzw]{1,4})?|l\([^)]*\)|null)\|?'
$proseShader = [regex]('(?-i)(?<![\w.-])(?:(?:mov|movc|mad|mul|add|div|dp[234]|max|min|xor|rsq|rcp|sqrt|exp|log|frc|round_\w+|ftoi|itof|ftou|utof|imul|imad|iadd|ishl|ushr|ishr|sincos|deriv_\w+|bfi|[iu]bfe|ineg|umad|bfrev|firstbit_\w+|imm_atomic_\w+|atomic_\w+|lod|swapc|eval_\w+|sample\w*|ld_\w+|store_\w+)(?:\([^)]*\))*(?:_sat)?\s+(?:[rovxug]\d+(?:\[[^\]]*\])?(?:\.[xyzw]{1,4})?|o(?:Depth\w*|Mask)|null)' +
    '|(?:lt|ge|ne|eq|and|or|ld|not|ilt|ige|ieq|ine|ult|uge|imax|imin|umax|umin|udiv|umul|countbits|f16tof32|f32tof16|resinfo\w*|gather4\w*)(?:\([^)]*\))*\s+[rovx]\d+\.[xyzw]{1,4})' +   # an English opcode needs a swizzle
    '\s*,\s*' + $shaderOp + '(?:\s*,\s*' + $shaderOp + ')*')
$prosePlaceholder = '[instruction removed from the light copy (D-0367)]'
$listingPlaceholder = '[listing line removed from the light copy (D-0367)]'   # still a listing line for the density judgement
# A text of one line or of several (a paragraph, a run of comment lines): the lines' own prefixes (« > », « // », « # ») are
# read as spaces, so an instruction wrapped over a break is seen; the breaks inside a replaced stretch are kept with the next
# lines' prefixes, so the lines stay as many.
function Convert-ProseInstructions([string]$line, [ref]$inline, [string]$prefix = '[ \t>]*') {
    if ($line.IndexOf(',') -lt 0 -and $line.IndexOf('[') -lt 0) { return $line }
    $brk = [regex]("\r?\n$prefix")
    foreach ($re in $proseAsm, $proseShader) {
        $probe = $line
        if ($line.IndexOf("`n") -ge 0) { $probe = $brk.Replace($line, { param($b) ' ' * $b.Length }) }
        $ms = $re.Matches($probe); if (-not $ms.Count) { continue }
        $sb = [Text.StringBuilder]::new(); $at = 0
        foreach ($m in $ms) {
            [void]$sb.Append($line, $at, $m.Index - $at); [void]$sb.Append($prosePlaceholder)
            foreach ($b in $brk.Matches($line.Substring($m.Index, $m.Length))) { [void]$sb.Append($b.Value) }
            $at = $m.Index + $m.Length; $inline.Value++
        }
        [void]$sb.Append($line, $at, $line.Length - $at); $line = $sb.ToString()
    }
    return $line
}
# In C-like sources the « // » comments, in PowerShell the « # » comment lines, judged the same way: their spans and their
# prose (the code itself is never touched: the copy must build).
# Where a C-like line's « // » comment starts, outside its strings and character literals (-1: none).
function Get-CommentStart([string]$line) {
    $at = $line.IndexOf('//'); if ($at -lt 0) { return -1 }
    $dq = $line.IndexOf('"'); $sq = $line.IndexOf("'")
    if (($dq -lt 0 -or $dq -gt $at) -and ($sq -lt 0 -or $sq -gt $at)) { return $at }   # no quote before it
    $q = [char]0
    for ($x = 0; $x -lt $line.Length - 1; $x++) {
        $ch = $line[$x]
        if ($q) { if ($ch -eq '\') { $x++ } elseif ($ch -eq $q) { $q = [char]0 } }
        elseif ($ch -eq '"' -or $ch -eq "'") { $q = $ch }
        elseif ($ch -eq '/' -and $line[$x + 1] -eq '/') { return $x }
    }
    return -1
}
function Convert-CommentSpans([string]$text, [ref]$inline, [string]$mark = '//') {
    $ls = $text -split "`n"; $m = [regex]::Escape($mark); $whole = [regex]("^\s*$m"); $here = $false
    for ($k = 0; $k -lt $ls.Count; $k++) {
        if ($mark -eq '#') {   # a PowerShell here-string's lines are data, not comments
            if ($here) { if ($ls[$k] -match "^['""]@") { $here = $false }; continue }
            if ($ls[$k] -match "@['""]\s*\r?$") { $here = $true; continue }
        }
        $at = if ($mark -eq '#') { if ($whole.IsMatch($ls[$k])) { $ls[$k].IndexOf('#') } else { -1 } } else { Get-CommentStart $ls[$k] }; if ($at -lt 0) { continue }
        # a run: this comment and the whole-line comments after it, read as one text (an instruction wrapped over them seen)
        $e = $k; while ($e + 1 -lt $ls.Count -and $whole.IsMatch($ls[$e + 1]) -and -not ($mark -eq '#' -and $ls[$e + 1] -match "@['""]\s*\r?$")) { $e++ }
        $run = @($ls[$k].Substring($at)) + @(if ($e -gt $k) { $ls[($k + 1)..$e] })
        $run = @($run | ForEach-Object { if ($_.IndexOf('`') -ge 0) { Convert-InlineSpans $_ $inline } else { $_ } })
        $conv = (Convert-ProseInstructions ($run -join "`n") $inline "[ \t]*$m[ \t]*") -split "`n"
        $ls[$k] = $ls[$k].Substring(0, $at) + $conv[0]; for ($x = 1; $x -lt $conv.Count; $x++) { $ls[$k + $x] = $conv[$x] }
        $k = $e
    }
    return ($ls -join "`n")
}
# A fence of paraphrased game code: the game's own references (an address name, an executable address, an offset « +0x.. »)
# in it or in the two lines above its opener, and three lines or more, half its lines or more, shaped as code with or without
# « ; » (an assignment or a declaration, a call with arguments, a return, a control line, else, a delete); a call whose
# parentheses hold plain words (« Update (frame update) ») is not counted (an outline; two « FUN_…( » fall under the excerpt rule).
$gameRef = [regex]'(?i)(?<![A-Za-z0-9])(?:thunk_|_)?(?:FUN|DAT|LAB|PTR)_1[0-9a-f]{8}\b|\b(?:0x)?14[0-9a-f]{7}\b|\+\s*0x[0-9a-f]+\b'
$pseudoLine = [regex]'^\s*(?:(?:if|elif|else\s+if|while|for|switch)\s*\(|(?:if|elif|while)\b.*:\s*(?://.*)?$|\}?\s*else\b\s*\S?|return\b|delete\b|(?:(?:const\s+)?[\w:<>]+\s*\**\s+\**)?[\w.\[\]+*&>-]+(?:\s*,\s*[\w.\[\]+*&>-]+)*\s*[-+*/|&^]?=(?!=)\s*\S|[{}]\s*$)'
$pseudoCall = [regex]'^\s*(?:(?:[\w:<>]+\s*\**\s+\**)?[\w.:>+-]+(?:\[[^\]]*\])?)\s*\((?<a>[^()]*(?:\([^()]*\)[^()]*)*)\)\s*;?\s*(?://.*)?$'
function Test-PseudoLine([string]$line) {
    $pieces = @($line -split '[;{}]' | Where-Object { $_.Trim() })
    if ($pieces.Count -gt 1) { foreach ($pc in $pieces) { if (Test-PseudoLine $pc) { return $true } } }
    if ($line -cmatch '^\s*(?:assert\s+\S|for\s+\w+(?:\s*,\s*\w+)*\s+in\s+[^:]+:\s*\S|with\s+[^:]*(?:\(|\bas\b)[^:]*:\s*\S)') { return $true }
    if ($line -cmatch '^\s*(?:if|elif|while)\b[^:]*:\s*(?:(?:return|raise|await|yield|del)\s+\S|[\w.\[\]>*-]+(?:\s*,\s*[\w.\[\]>*-]+)*\s*(?:[-+*/|&^]?=(?!=)|\()|(?:return|break|continue|pass)\s*$)') { return $true }   # a one-line « if cond:  stmt »
    if ($pseudoLine.IsMatch($line)) { return $true }
    $m = $pseudoCall.Match($line); if (-not $m.Success) { return $false }
    $a = $m.Groups['a'].Value.Trim(); return $a -notmatch "^[A-Za-z][A-Za-z '-]*$" -or $a -notmatch '\s'   # a call with arguments, not a call's prose (plain words)
}
function Test-Paraphrase([string[]]$body, [string[]]$before) {
    if (-not (@($body) + @($before) | Where-Object { $_ -and $gameRef.IsMatch($_) })) { return $false }
    $lines = @($body | Where-Object { $_.Trim() }); $c = @($lines | Where-Object { Test-PseudoLine $_ }).Count
    return $c -ge 3 -and 2 * $c -ge $lines.Count
}
# The self-tests of the inline rules (the Ghidra names written in two pieces, as above).
$fn = 'FUN' + '_140a00000'
foreach ($t in 'MOV byte [RDI+0x2C],5', 'MOV qword [RBX+0x38], 0x9', 'MOV byte ptr [140F02654], 0', 'mov [140F02765], al',
    'cmp byte [rsi],5 ; setne dl', 'xchg [rsp],rbx', '... jmp [rbx+slot]', 'cmpb $0x3,0x28(%rdx)', 'jmp *%rax', 'and $0xfffffff0,%rsp',
    'AND EAX,0xff', 'OR ECX,EDX', 'and byte ptr [rcx+0x10], 0xfe', 'sets byte ptr [rsp+0x20]', 'sets al', 'RET 0', 'RET 0x10',
    'JMP 140F02876', 'CALL 0x140F02987', 'jne short 0x140f02a98', ('call ' + $fn), 'lea 140F02BA9', '140f02543 MOVSS XMM1,[RAX+0x10]',
    '140F02CBA: MOVSS XMM3,[RDI+0x5c]', '140F02DCB CALL 140F02EDC', 'imul r3.y,r3.y,5', 'mov o6, r1.zzzw', 'dp4 o3.*, v2, cb0[9..12]',
    'dcl_output o3.xy', 'mov_sat o2.y', 'store_uav_typed u0.xyzw, r0', 'mov x0[1].x, r0.x', 'mov oDepth, r0.x', 'discard_nz r0.x',
    'ld_indexable(texture2d)(float,float,float,float) r0.xyzw, r1.xy, t0.xyzw', 'mov rbx,[rdi+0x30]; ret', 'in al, dx', 'mov [8], 0xBEEF', 'JMP [[+0x38]]+0x18', 'callq *0x18(%rbx)', 'mov %fs:0x28,%rdx',
    't = [this+0x110] - [140e01000]; [this+0x110] = t; if (t < 0.0) { Go(t); }', '[140e01010] += 1; if ([140e01010] > 3) { return; }',
    ('jz ' + 'LAB' + '_140a00010'), 'mov 0x140a00020', 'push 140a00030') {
    if (-not (Test-InlineInstruction $t)) { throw "Self-test: the inline rule misses « $t »" } }
foreach ($t in 'x = 1; y = 2', 'if (ok) { Run(); }', 'slot [obj+0x88] is the count', 'see [frame+0x40] below', 'cb0[1].y', 'costs $5, more', 'read [frames]', 'jmp [original]', 'CALL [reg+disp]', 'float dx, dy', 'Foo::Bar',
    'FrameUpdate', 'int n = 3', 'push the button', '140123456 calls the sorter', 'r0.x', 'see [the table](t.md)', 'and then', 'in rax') {
    if (Test-InlineInstruction $t) { throw "Self-test: the inline rule takes our own « $t »" } }
foreach ($t in 'the code does XOR R10D,R10D first', '12AB0: MOVSS XMM0,[job+0x8] reads it', '140F02FED: lea rdx,[rsi+0x18] then',
    'PUSH RBP, LEA RBP,[RSP-0x40], SUB RSP,0x80', 'then mov o6, r1.zzzw writes it', 'the shader: mad r5.y, r1.x, cb0[7].z, l(2.0)',
    'then lt r0.x, r1.y, l(0) tests it', 'the end: MOV DL,3 and XOR DL,DL', "it runs movss`n> xmm2,[rax+8] there",
    'MOV AL,byte ptr [RCX + 0x10] first', 'mov ax, word ptr [rcx] first', 'INC dword ptr [RDI + 0x3c] first', 'and rax, 0xf then', 'store MOV dword ptr [0x140e01234],EAX there', 'then MULPS [RDI+0x48] scales it', 'a MULSS by [RSP+0x18] there', 'loads movss 0x18(%rbx),%xmm2 there', 'inc dword [rdi+0x3c] once',
    'then mov r0.xyz, vThreadID.xyzx first', 'entered (call [rbx+0x38] on it)', 'jmp qword ptr [obj+0x10] then', "x: movss`n> xmm2,`n> [rax+8] y") {
    $q = 0; if ((Convert-ProseInstructions $t ([ref]$q)) -eq $t) { throw "Self-test: the prose rule misses « $t »" } }
foreach ($t in 'copies rax, rdx and r8 into the frame', 'zeroes eax, ecx and edx', 'the call 0x140123456, then the sort', 'loads rax, then',
    'Add a, b to the list', 'the ax, bx pair', 'or rax, the result', 'reads [rcx+0x10], the count', 'on or x2, x3, x4',
    'takes rcx and rdx, a pointer', 'in rcx and rdx, each a pointer', 'xmm0 and xmm1, each a float', 'and t9, t10 also',
    'saves rcx and rdx, r8 and r9 first', 'takes rcx and rdx, 2 pointers', 'as shown in [1] and [2], 3 tests confirm',
    'settle word [x] first', 'the call qword ptr [140e01234] stays',
    'the call qword ptr [0x140e01234] stays', 'array[0], 3 items') {
    $q = 0; if ((Convert-ProseInstructions $t ([ref]$q)) -ne $t) { throw "Self-test: the prose rule takes our own « $t »" } }
if (-not (Test-Paraphrase @('a = b + 1;', 'Run(a, 2);', 'return a;') @('At 0x140e01000:'))) { throw 'Self-test: the paraphrase rule misses a fence below the game address' }
if (Test-Paraphrase @('a = b + 1;', 'Run(a, 2);', 'return a;') @('Our own helper:')) { throw 'Self-test: the paraphrase rule takes our own fence' }
if (Test-Paraphrase @('At 0x140e01000 the frame', 'is drawn', 'x = 1;') @()) { throw 'Self-test: the paraphrase rule takes a fence of prose' }
if ((Get-CommentStart 'f("http://host"); // see') -ne 18 -or (Get-CommentStart 'x = 1; // y') -ne 7) { throw 'Self-test: a comment start inside a string' }
# the whole instruction goes, its last operands and the lines of a comment run kept as many
foreach ($t in 'x mad r0.xyz, -r1.xyzx, cb0[2].xxxx, r2.xyzx y', 'x ne r0.x, l(0.0), cb0[1].x y', 'x vinsertps xmm0, xmm0, xmm1, 0x10 y',
    'x sample_l(texture2d)(float,float,float,float) r0.xy, v1.xy, t0.xyzw, s0, l(0) y') {
    $q = 0; if ((Convert-ProseInstructions $t ([ref]$q)) -ne "x $prosePlaceholder y") { throw "Self-test: the prose rule leaves a part of « $t »" } }
$q = 0; $c = (Convert-CommentSpans "a = 1;  // it runs movss`r`n    // xmm2,[rax+8] there`r`nb = 2;" ([ref]$q)) -split "`n"
if ($c.Count -ne 3 -or $c[2] -ne 'b = 2;' -or -not $c[0].StartsWith("a = 1;  // it runs $prosePlaceholder") -or $c[1] -match 'xmm2|rax') { throw 'Self-test: a comment run lost its lines' }
foreach ($t in 'Update(obj + 0x10);', 'SetVisible(flags & 2);', 'int n = count + 1;', 'auto *p = GetFoo(x);', '} else {', 'Foo::Bar(a, b);',
    'Update(ctx+0x40, &S);  if (c) Run(x); }', 'if cond:  x = 1', 'delete p;', 'return 0;', 'if p: return Foo(x)', 'if c: a, b = f(x)',
    'if not ok: raise Err(x)') {
    if (-not (Test-PseudoLine $t)) { throw "Self-test: the paraphrase rule misses « $t »" } }
foreach ($t in 'Update (frame update)', 'the lights', 'See the table below.', 'If the frame drops: the sorter runs (see below)',
    'for each frame: the sorter runs', 'with the fix: 3 ms less') {
    if (Test-PseudoLine $t) { throw "Self-test: the paraphrase rule takes our own « $t »" } }
# The suspect lines (D-0367), broad on purpose, judged after every replacement: two registers, a register with a bracket
# offset, an executable address or an address name, an upper-case mnemonic before a register or a number, two shader
# operands, or two statements with the game's references. A line read once by hand and found ours goes on
# scripts/export-suspects-allowed.txt (the SHA-256 of the trimmed line, the file, the reason); -Public fails on any other.
$suspectReg = [regex]('(?-i:(?!R(?:[89]|1[0-5])B?(?!\w)))(?i)' + $proseReg)   # « R13 », « R8B »: the plan's steps
$suspectRef = [regex]'(?i)\[\s*\w+\s*[-+]\s*(?:0x)?[0-9a-f]+h?\s*\]|(?<![0-9a-f])(?:0x)?14[0-9a-f]{7}(?![0-9a-f])|(?:FUN|DAT|LAB|PTR)_1[0-9a-f]{8}|_14[0-9a-f]{7}(?![0-9a-f])'
$suspectMn = [regex]('\b(?=[A-Z][A-Z0-9]*\s)(?i:PUSH|POP|AND|OR|XOR|TEST|CMP|INC|DEC|NOT|NEG|SHL|SHR|SAR|ROL|ROR|' + $proseMn + ')\s+(?i:' + $proseReg + '|(?:byte|word|dword|qword)\b|0x[0-9a-f]+\b|-?\d)')   # the mnemonic in capitals
$suspectShader = [regex]'(?<![\w.])(?:[rvotcx]\d{1,3}|cb\d+\[[^\]\r\n]*\])\.[xyzw]{1,4}\b'
function Test-Suspect([string]$l) {
    if ($l.Length -lt 6) { return $false }
    $r = $suspectReg.Matches($l).Count
    if ($r -ge 2 -or ($r -ge 1 -and $suspectRef.IsMatch($l))) { return $true }
    if ($suspectMn.IsMatch($l) -or $suspectShader.Matches($l).Count -ge 2) { return $true }
    if ($l -match '[;{]' -and $suspectRef.IsMatch($l) -and @($l -split '[;{}]' | Where-Object { $_.Trim() -and (Test-PseudoLine $_) }).Count -ge 2) { return $true }
    return $false
}
function Get-LineHash([string]$l) { return [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData([Text.Encoding]::UTF8.GetBytes($l.Trim()))) }
foreach ($t in 'PUSH RBP first', 'R9D = R12D', '[RSP+0x18]=RSI', 'RCX = [140e01000]', 'ECX=[entry+0x10] at 0x140e01000', 'AND 0xFFFF0000 then',
    'mul r1.xy, r2.xyxx', 'x = c12.x * t0.y', 'slot = 0x18; if (a != 0) slot = [140e01000];') { if (-not (Test-Suspect $t)) { throw "Self-test: the suspect rule misses « $t »" } }
foreach ($t in 'the frame and the lights', 'Push the button', 'or the other one', 'see D-0367', 'R13 and R14 at 140e01000', 'I-0131 R10b (R10-PLAN)') { if (Test-Suspect $t) { throw "Self-test: the suspect rule takes « $t »" } }
$depth = { param($l) ([regex]::Match($l, '^\s*((?:>\s?)*)').Groups[1].Value -replace '\s', '').Length }
$block = '^\s*(?:>\s?)*\s*(?:\||[-*+]\s|\d+[.)]\s|#{1,6}\s)'
function Convert-Markdown([string]$text, [ref]$removed, [ref]$open, [ref]$inline, [ref]$listed) {
    $lines = $text -split "`n"; $out = [Collections.Generic.List[string]]::new(); $i = 0
    while ($i -lt $lines.Count) {
        $m = $fenceOpen.Match($lines[$i])
        if ($m.Success) {
            $ch = [regex]::Escape($m.Groups[2].Value[0]); $len = $m.Groups[2].Value.Length
            $closer = [regex]("^\s*(?:>\s?)*\s{0,3}$ch{$len,}\s*\r?$"); $j = $i + 1
            while ($j -lt $lines.Count -and -not $closer.IsMatch($lines[$j])) { $j++ }
            if ($j -ge $lines.Count) { $open.Value = $i + 1 }
            $last = [Math]::Min($j, $lines.Count) - 1
            $body = if ($last -ge $i + 1) { $lines[($i + 1)..$last] } else { @() }   # an empty block: no descending range
            $hits = ($body | ForEach-Object { $token.Matches($_).Count + $cbRef.Matches($_).Count } | Measure-Object -Sum).Sum
            $asm = @($body | Where-Object { Test-Listing $_ }).Count
            if ($j -gt $i + 1 -and ($hits -ge 2 -or $asm -ge 3 -or (Test-Paraphrase $body @($lines[[Math]::Max(0, $i - 2)..[Math]::Max(0, $i - 1)] | Select-Object -First ([Math]::Min(2, $i)))))) {
                $eol = if ($lines[$i].EndsWith("`r")) { "`r" } else { '' }
                $out.Add($lines[$i]); $out.Add($m.Groups[1].Value + $placeholder + $eol); if ($j -lt $lines.Count) { $out.Add($lines[$j]) }
                $removed.Value++
            } else {   # a kept fence: its listing lines counted, its prose judged line by line
                if ($body) { $listed.Value += @($body | Where-Object { Test-ListingPrefixed $_ }).Count }
                for ($k = $i; $k -le [Math]::Min($j, $lines.Count - 1); $k++) {
                    $l = $lines[$k]
                    if ($k -gt $i -and $k -lt $j) { if (Test-ListingPrefixed $l) { $l = Convert-ListingLine $l; $inline.Value++ } else { $l = Convert-ProseInstructions $l $inline } }
                    $out.Add($l)
                }
            }
            $i = $j + 1
        } elseif (-not $lines[$i].Trim()) { $out.Add($lines[$i]); $i++ }
        else {
            # A paragraph: consecutive non-blank lines up to a fence opener, a table row, a list item, a heading or a change of
            # block-quote depth (a span cannot cross into another block); a paragraph with an odd number of backticks is judged
            # line by line (a stray backtick would pair across lines).
            $d0 = & $depth $lines[$i]; $j = $i + 1
            if ($lines[$i] -notmatch $block) {
                while ($j -lt $lines.Count -and $lines[$j].Trim() -and -not $fenceOpen.IsMatch($lines[$j]) -and $lines[$j] -notmatch $block -and (& $depth $lines[$j]) -eq $d0) { $j++ }
            } else {   # a list item takes its own continuation lines (no new block, same depth)
                while ($j -lt $lines.Count -and $lines[$j].Trim() -and -not $fenceOpen.IsMatch($lines[$j]) -and $lines[$j] -notmatch $block -and $lines[$i] -notmatch '^\s*(?:>\s?)*\s*(?:\||#)' -and (& $depth $lines[$j]) -eq $d0) { $j++ }
            }
            $para = $lines[$i..($j - 1)] -join "`n"
            $ticks = ($para.ToCharArray() | Where-Object { $_ -eq '`' }).Count
            $rows = @($lines[$i..($j - 1)] | Where-Object { Test-ListingPrefixed $_ }).Count; $listed.Value += $rows   # before any replacement
            if ($rows) {   # the rows themselves replaced, their prefixes kept
                for ($k = $i; $k -lt $j; $k++) { if (Test-ListingPrefixed $lines[$k]) { $lines[$k] = (Convert-ListingLine $lines[$k]); $inline.Value++ } }
                $para = $lines[$i..($j - 1)] -join "`n"
            }
            $conv = if ($ticks % 2) { @($lines[$i..($j - 1)] | ForEach-Object { Convert-InlineSpans $_ $inline }) -join "`n" } else { Convert-InlineSpans $para $inline }
            foreach ($l in ((Convert-ProseInstructions $conv $inline) -split "`n")) { $out.Add($l) }
            $i = $j
        }
    }
    return ($out -join "`n")
}
# A comment's text read as C: shaped as a statement and assigning or calling (« x = …; », « f(…); »), a return, a brace, a
# control keyword before « ( », or a declaration (a type and a name); or, given the next comment line, the head of a wrapped
# assignment or call (« x = » or « f( » with no space before the bracket) whose next line continues it (opens with an operator
# or bracket, is indented deeper, or ends with « ; »); not prose that happens to start with « if » or end with « ; ».
function Test-CommentedC([string]$s, [string]$next = $null) {
    if ($null -ne $next -and $codeCarry.IsMatch($s) -and $s -match '^\s*(?:[\w*&().\[\]>-]+\s*[-+*/|&^]?=[^=]|[\w.>-]+\()' -and
        ($codeCont.IsMatch($next) -or $next -match ';\s*$' -or ($next.Length - $next.TrimStart().Length) -gt ($s.Length - $s.TrimStart().Length))) { return $true }
    return ($codeShape.IsMatch($s) -and $s -match '^\s*(?:[\w*&().\[\]>-]+\s*(?:[-+*/|&^]?=[^=]|\()|return\b[^;]*;|(?:if|while|for|switch)\s*\(|[{}]\s*$|\w+\s+\**\w+(?:\s*\[\w*\])?\s*;\s*$)')
}
# The units pasted code is judged in: a file's lines, commented-out C read as code when a block of consecutive « // » lines
# holds two lines of it or more (a single comment naming a parameter stays prose); in a page, a line's inline code spans (`...`, <code ...>...</code>)
# or table cells, split after « ; », « { » or « } » and at « ... », a piece commented out with « // » read as its C, the
# statement-shaped pieces kept alone when a line has some, and otherwise the first piece when it may carry a statement on (it
# ends in an operator, a name or a bracket, the next line deciding), the line ending the row else; so a note column or a quoted name beside them neither counts nor breaks.
function Get-CodeUnits([string]$text, [bool]$markdown) {
    $lines = @($text -split "`n" | ForEach-Object { $_.TrimEnd("`r") })
    # A block of consecutive « // » lines holding two lines of C or more is commented-out code: its lines read without « // ».
    $uncomment = [bool[]]::new($lines.Count); $i = 0
    while ($i -lt $lines.Count) {
        if ($lines[$i] -notmatch '^\s*//') { $i++; continue }
        $j = $i; $c = 0
        while ($j -lt $lines.Count -and $lines[$j] -match '^\s*//+\s?(.*)$') {
            $tx = $Matches[1]; $nx = if ($j + 1 -lt $lines.Count -and $lines[$j + 1] -match '^\s*//+\s?(.*)$') { $Matches[1] } else { $null }
            if (Test-CommentedC $tx $nx) { $c++ }; $j++
        }
        if ($c -ge 2) { for ($k = $i; $k -lt $j; $k++) { $uncomment[$k] = $true } }
        $i = $j
    }
    for ($i = 0; $i -lt $lines.Count; $i++) {
        $line = $lines[$i]
        if ($uncomment[$i]) { $line = $line -replace '^\s*//+\s?', '' }
        if (-not $markdown) { $line; continue }
        $line = $line -replace '^\s*(?:(?:[-*+>]|\d+\.)\s+)+', ''
        $parts = @([regex]::Matches($line, '`([^`]+)`|<code\b[^>]*>(.*?)</code>') | ForEach-Object { if ($_.Groups[1].Success) { $_.Groups[1].Value } else { $_.Groups[2].Value } })
        if (-not $parts.Count) { $parts = if ($line -match '^\s*\|') { @($line.Trim().Trim('|') -split '(?<![\\|])\|(?!\|)') } else { @($line) } }
        $pieces = @(foreach ($u in $parts) { foreach ($piece in [regex]::Split($u, '(?<=[;{}])\s*|\s*\.\.\.\s*')) {
            if ($piece -match '^\s*//+\s?(.*)$' -and (Test-CommentedC $Matches[1])) { $piece = $Matches[1] }
            if ($piece.Trim()) { $piece } } })
        $stmts = @($pieces | Where-Object { $codeShape.IsMatch($_) })
        if ($pieces.Count -le 1) { $pieces }
        elseif ($stmts.Count) { $stmts }
        elseif ($pieces[0] -match '(?:[\w)\]]|[,(&|+\-*/=<>?:^%])\s*$') { $pieces[0] }   # may carry: Get-PastedRun's look at the next line decides
        else { '§' }
    }
}
# The longest row of pasted decompiled code, in statement lines: four or more, two lines of it (statements or the lines that
# carry one on) with the decompiler's own names outside a « // » comment (our sources name a parameter in comments);
# carrying lines continue it, blank units are skipped, any other line ends it. 0 when none.
function Get-PastedRun([string[]]$units) {
    $run = 0; $named = 0; $longest = 0
    for ($i = 0; $i -lt $units.Count; $i++) {
        $line = $units[$i]; if (-not $line.Trim()) { continue }
        $code = ($line -split '//', 2)[0]
        $next = $null; for ($j = $i + 1; $j -lt $units.Count; $j++) { if ($units[$j].Trim()) { $next = $units[$j]; break } }
        if ($codeShape.IsMatch($line) -and $code.Trim()) {
            $run++; if ($localToken.IsMatch($code)) { $named++ }
            if ($run -ge 4 -and $named -ge 2 -and $run -gt $longest) { $longest = $run }
        } elseif ($codeCarry.IsMatch($line) -or ($null -ne $next -and $code.TrimEnd() -match '[\w)\]]$' -and ($codeCont.IsMatch($next) -or ($next.Length - $next.TrimStart().Length) -gt ($line.Length - $line.TrimStart().Length)))) {
            if ($localToken.IsMatch($code)) { $named++ }
        } else { $run = 0; $named = 0 }
    }
    return $longest
}
function Test-MostlyListing([string]$text, [regex]$names = $token) {   # a share of the lines, or a run of five consecutive lines
    $lines = $text -split "`n"; $bad = 0; $run = 0; $longest = 0
    foreach ($l in $lines) {
        if ($names.IsMatch($l) -or (Test-Listing $l) -or $l.Contains('[listing line removed from the light copy')) { $bad++; $run++; if ($run -gt $longest) { $longest = $run } } else { $run = 0 }
    }
    return (($bad -ge 3 -and $bad -ge 0.15 * $lines.Count) -or $longest -ge 5)
}
# Decoded text holds no control character but tab, line feed, carriage return, form feed and escape (a log's colours), and no
# U+FFFE or U+FFFF: else the file is not text.
function Test-Controls($e, [byte[]]$b, [int]$skip) {
    if ($e.enc.GetString($b, $skip, $b.Length - $skip) -match '[\u0000-\u0008\u000B\u000E-\u001A\u001C-\u001F\uFFFE\uFFFF]') { return $null }
    return $e
}
function Get-Encoding([byte[]]$b) {
    # UTF-16 with a BOM, decoded strictly (an invalid sequence makes the file not text).
    foreach ($be in $false, $true) {
        $bom = if ($be) { [byte[]](0xFE, 0xFF) } else { [byte[]](0xFF, 0xFE) }
        if ($b.Length -ge 2 -and $b[0] -eq $bom[0] -and $b[1] -eq $bom[1]) {
            $u = [Text.UnicodeEncoding]::new($be, $false, $true)
            try { [void]$u.GetCharCount($b, 2, $b.Length - 2) } catch { return $null }
            return (Test-Controls @{ enc = $u; bom = $bom } $b 2)
        }
    }
    if ([Array]::IndexOf($b, [byte]0) -lt 0) {   # no NUL in the whole file, and valid UTF-8 (a strict decoder), else not text
        $bom = $b.Length -ge 3 -and $b[0] -eq 0xEF -and $b[1] -eq 0xBB -and $b[2] -eq 0xBF
        $strict = [Text.UTF8Encoding]::new($false, $true)
        try { [void]$strict.GetCharCount($b) } catch { return $null }
        return (Test-Controls @{ enc = $strict; bom = $(if ($bom) { [Convert]::FromHexString('EFBBBF') } else { [byte[]]@() }) } $b $(if ($bom) { 3 } else { 0 }))
    }
    # UTF-16 LE without a BOM: nearly every odd byte of an ASCII-range text is zero, over the whole file, and it decodes strictly.
    $n = $b.Length
    if ($n -ge 4 -and $n % 2 -eq 0) {
        $zeros = 0; for ($k = 1; $k -lt $n; $k += 2) { if ($b[$k] -eq 0) { $zeros++ } }
        if ($zeros -ge 0.9 * ($n / 2)) {
            $u = [Text.UnicodeEncoding]::new($false, $false, $true)
            try { [void]$u.GetCharCount($b) } catch { return $null }
            return (Test-Controls @{ enc = $u; bom = [byte[]]@() } $b 0)
        }
    }
    return $null   # binary
}

# An image passes only as a PNG (its signature) rebuilt from an allowlist of chunks, compared case-sensitively: the image's own
# (IHDR, PLTE, IDAT, IEND) and its colour and size (tRNS, gAMA, cHRM, sRGB, pHYs, bKGD). Any other ancillary chunk (text, Exif,
# an ICC profile, a provenance manifest such as C2PA's caBX) is dropped and named in the report; an unknown critical chunk, a
# chunk past the file's end or bytes after IEND make it no image. Returns the rebuilt bytes and the dropped types, or $null.
$pngKeep = [Collections.Generic.HashSet[string]]::new([string[]]('IHDR', 'PLTE', 'IDAT', 'IEND', 'tRNS', 'gAMA', 'cHRM', 'sRGB', 'pHYs', 'bKGD'), [StringComparer]::Ordinal)
function Get-CleanPng([byte[]]$b) {
    $sig = [Convert]::FromHexString('89504E470D0A1A0A')
    if ($b.Length -lt 8) { return $null }
    for ($k = 0; $k -lt 8; $k++) { if ($b[$k] -ne $sig[$k]) { return $null } }
    $out = [IO.MemoryStream]::new(); $out.Write($sig, 0, 8); $drop = [Collections.Generic.List[string]]::new(); $pos = 8
    $seen = [Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)   # IHDR first; every kept chunk but IDAT once
    while ($pos + 12 -le $b.Length) {
        $len = ([int64]$b[$pos] -shl 24) -bor ([int64]$b[$pos + 1] -shl 16) -bor ([int64]$b[$pos + 2] -shl 8) -bor [int64]$b[$pos + 3]
        if ($pos + 12 + $len -gt $b.Length) { return $null }
        $type = [Text.Encoding]::ASCII.GetString($b, $pos + 4, 4)
        $fixed = @{ IHDR = 13; gAMA = 4; cHRM = 32; sRGB = 1; pHYs = 9 }
        if ($fixed.ContainsKey($type) -and $len -ne $fixed[$type]) { return $null }       # a kept chunk at its own size only
        if (($pos -eq 8) -ne ($type -ceq 'IHDR')) { return $null }
        if ($pngKeep.Contains($type) -and $type -cne 'IDAT' -and -not $seen.Add($type)) { return $null }
        if ($type -ceq 'PLTE' -and ($len % 3 -or $len -gt 768 -or -not $len)) { return $null }
        if (($type -ceq 'bKGD' -and $len -gt 6) -or ($type -ceq 'tRNS' -and $len -gt 256) -or ($type -ceq 'IEND' -and $len)) { return $null }
        if ($pngKeep.Contains($type)) { $out.Write($b, $pos, 12 + $len) }
        elseif ($b[$pos + 4] -band 0x20) { $drop.Add($type) }   # ancillary (lower-case first letter): dropped
        else { return $null }                                    # an unknown critical chunk
        $pos += 12 + $len
        if ($type -ceq 'IEND') { if ($pos -ne $b.Length) { return $null }; return @{ bytes = $out.ToArray(); dropped = $drop } }
    }
    return $null
}

# 3. One git process streams the blobs (binary-safe); nothing is checked out.
$psi = [Diagnostics.ProcessStartInfo]::new($gitExe, "-C `"$repo`" cat-file --batch")
$psi.RedirectStandardInput = $true; $psi.RedirectStandardOutput = $true; $psi.UseShellExecute = $false; $psi.CreateNoWindow = $true
$psi.StandardInputEncoding = [Text.UTF8Encoding]::new($false)
$git = [Diagnostics.Process]::Start($psi); $gin = $git.StandardInput; $gout = $git.StandardOutput.BaseStream
function Read-Blob([string]$path) {
    $gin.Write("${sha}:$path`n"); $gin.Flush()
    $header = [Text.StringBuilder]::new()
    while (($b = $gout.ReadByte()) -ne 10) { if ($b -lt 0) { throw 'git cat-file ended' }; [void]$header.Append([char]$b) }
    $h = $header.ToString() -split ' '
    if ($h[1] -eq 'missing' -and $path -eq '.gitignore') { return ,[byte[]]@() }
    if ($h[1] -ne 'blob') { throw "Not a blob: $path ($header)" }
    $size = [int64]$h[2]; $buf = [byte[]]::new($size); $read = 0
    while ($read -lt $size) { $n = $gout.Read($buf, $read, $size - $read); if ($n -le 0) { throw 'git cat-file ended' }; $read += $n }
    [void]$gout.ReadByte()   # the newline after the content
    return ,$buf
}

$Stage = [IO.Path]::GetFullPath($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Stage))   # full, ~ expanded, normalised
if ($Target) {
    $Target = [IO.Path]::GetFullPath($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Target))
    if ($Target -notmatch '^[A-Za-z0-9 _.:\\/()+-]+$') { throw "The target's path holds characters a pasted command could interpret: $Target" }
}
$dest = Join-Path $Stage $sha
# The stage's path is printed in commands to paste: plain characters only.
if ([IO.Path]::GetFullPath($dest) -notmatch '^[A-Za-z0-9 _.:\\/()+-]+$') { throw "The stage's path holds characters a pasted command could interpret: choose -Stage with plain characters." }
if ($Target) {   # also on a dry run, so that it reports what the real run would check
    # Every fetch and push URL of origin: one push URL only (the printed push names it), each the light copy's name.
    $pushUrls = @(& $gitExe -C $Target remote get-url --push --all origin | Where-Object { $_ } | ForEach-Object { $_.Trim() })
    if ($LASTEXITCODE -or $pushUrls.Count -ne 1) { throw "origin in $Target must have exactly one push URL ($($pushUrls.Count) found)." }
    $pushUrl = $pushUrls[0]
    if ($pushUrl -notmatch '^[A-Za-z0-9._:/@+-]+$') { throw "The push URL holds characters a pasted command would interpret: $pushUrl" }
    $urls = @(@(& $gitExe -C $Target remote get-url --all origin | Where-Object { $_ } | ForEach-Object { $_.Trim() }) + $pushUrl | Sort-Object -Unique)
    if ($LASTEXITCODE) { throw "No origin in $Target" }
    foreach ($u in $urls) { if ($u -notmatch '/ds3-d3d12-native(\.git)?$') { throw "Not the light copy's repository: $Target ($u)" } }
    # No filter driver the target's own git files could name: no attributes file in its common .git (a linked worktree reads
    # that one), no attr.tree and no configured hook (hook.<name>.command) in any scope, and no filter key in any configuration but Git for Windows' own system file itself
    # (which names Git LFS's, assigned by no attribute: the staged .gitattributes are checked in step 4, the system attributes
    # file is not read during the commit), included files followed; read in the target here and again in the stage once it
    # exists, where its own branch, its git folder and its copied per-worktree file can bring other includes, and again before
    # the add (GIT_ATTR_SOURCE, GIT_CONFIG and GIT_CONFIG_SYSTEM are refused with the other variables at the start).
    $commonDir = (& $gitExe -C $Target rev-parse --path-format=absolute --git-common-dir)
    if ($LASTEXITCODE -or -not $commonDir) { throw "Not a Git repository: $Target" }
    $commonDir = $commonDir.Trim()
    if (Test-Path -LiteralPath (Join-Path $commonDir 'info\grafts')) { throw "$commonDir\info\grafts exists: grafts can hide part of the history the export checks; remove them first." }
    if (Test-Path -LiteralPath (Join-Path $commonDir 'info\attributes')) { throw "$commonDir\info\attributes exists: the export runs no attributes of the target's own." }
    function Assert-NoFilterConfig([string]$dir) {
        $systemFile = @(& $gitExe config --system --no-includes --show-origin --list 2>$null | Select-Object -First 1 | ForEach-Object { ($_ -split "`t", 2)[0] })
        $found = @(& $gitExe -C $dir config --includes --show-scope --show-origin --get-regexp '^(filter\..*|attr\.tree|hook\..*|core\.fsmonitor)$' | Where-Object { $_ })
        if ($LASTEXITCODE -gt 1) { throw "The git configuration could not be read in $dir" }
        $foreign = @($found | Where-Object { $f = $_ -split "`t", 3; $f[0] -ne 'system' -or -not $systemFile -or $f[1] -ne $systemFile[0] -or $f[2] -match '^(attr\.tree|hook\.)' })
        if ($foreign.Count) { throw "The git configuration in $dir names filter drivers outside the system file, attr.tree or configured hooks ($($foreign.Count)): the export runs no filter driver and no configured hook." }
    }
    Assert-NoFilterConfig $Target
    # Every URL must be github.com/<owner>/ds3-d3d12-native's.
    foreach ($u in $urls) {
        if ($u -notmatch '^(https://|git@|ssh://git@)github\.com[:/]([^/]+)/([^/]+?)(\.git)?$' -or $Matches[2] -ne $Owner) { throw "Not github.com/$Owner/ds3-d3d12-native ($u)." }
    }
}
# A GitHub repository's visibility can change after the copy is staged: a commit on the target is always checked as public.
if ($Target -and -not $Public) { Write-Output 'With -Target the -Public checks apply (the target can be made public after this run).'; $Public = [switch]$true }
# -Public leaves the images out: an image can show the game's art, logo or notice (the title screen's mockup did), and none
# is needed to build or to read the copy; the private tree keeps them. One exception (I-0151): the precompile page's picture,
# Thomas's own (made with an image AI, not taken from the game's files; « Dans le dépôt normalement », 2026-12-16), which the copy's
# build places beside the module: kept only at its path and with its reviewed blob, then cleaned as every PNG below; any other
# blob there fails the export.
$publicImages = @{ 'native/frame/assets/rekindled-precompile-bg.png' = '00b93409cf87e2fef119f4ac43abeddebc3e4834' }
$imagesOut = [Collections.Generic.List[string]]::new()
if ($Public) {
    # The second step review's L4: a pinned picture absent from the tree fails (the copy's build stops without it); read before
    # the loop below, which removes a pinned picture of another blob.
    foreach ($img in $publicImages.Keys) { if (-not $kept.Contains($img)) { $failures.Add("the precompile page's picture is missing from the exported tree: $img") } }
    foreach ($img in @($kept | Where-Object { $_ -match '\.(png|jpe?g|gif|bmp|webp|ico|svg)$' })) {
        if ($publicImages.ContainsKey($img)) {   # the step review's L2: another blob there stops the export (the copy would not build)
            if ((& $gitExe -C $repo rev-parse "${sha}:$img" 2>$null) -eq $publicImages[$img]) { continue }
            $failures.Add("the precompile page's picture is not the reviewed one (its pin in Export-LightCopy.ps1): $img") }
        [void]$kept.Remove($img); $excluded['an image (-Public)'] = 1 + [int]$excluded['an image (-Public)']; $imagesOut.Add($img)
    }
}
# The game-bytes search's inputs, checked before anything is written (with -Public and -Target, a dry run too): the scanner,
# the pinned executable, the evidence store holding the captures of the decrypted code (the executable holds part of the code
# encrypted: without them a run copied from it would pass as « other »; the scanner reads them with --evidence and stops when
# the store gives it none, whatever -Corpus adds; a summary saying a part was not searched or not parsed stops the export too), and a python.exe 3.8 or later (the scanner is given the export's own git); then the scanner itself on the
# empty tree, which makes every check of its own (the executable's pin, the keys, the captures found).
$gameBytesSearch = 'not run'
if ($Public -and -not $Target -and -not $DryRun) { throw '-Public stages only with -Target (the game-bytes search runs on the tree before its commit); use -DryRun to see the other checks.' }
if ($Public -and $Target) {
    $scanner = Join-Path $repo 'scripts/Find-GameBytes.py'
    if (-not (Test-Path -LiteralPath $scanner)) { throw "-Public needs scripts/Find-GameBytes.py (D-0366) in $repo." }
    if (-not $Game) { $Game = & (Join-Path $repo 'tools/Find-DS3Game.ps1') }
    if (-not $Game -or -not (Test-Path -LiteralPath $Game -PathType Leaf)) { throw 'DarkSoulsIII.exe was not found: pass -Game.' }
    $evidence = Join-Path $repo 'evidence'
    if (-not (Test-Path -LiteralPath $evidence -PathType Container)) { throw "-Public needs the evidence store ($evidence, scripts/Connect-EvidenceStore.ps1): the captures of the decrypted code." }
    foreach ($c in $Corpus) {
        if (-not (Test-Path -LiteralPath $c -PathType Leaf)) { throw "-Corpus file not found: $c" }
        $len = (Get-Item -LiteralPath $c).Length
        if ($len -lt 65536) { throw "-Corpus file too small for captured code ($len bytes): $c" }
        $head = [byte[]]::new(4096); $fs = [IO.File]::OpenRead($c); try { $n = $fs.Read($head, 0, 4096) } finally { $fs.Dispose() }
        if (-not ($head[0..($n - 1)] | Where-Object { $_ -eq 0 -or $_ -ge 128 })) { throw "-Corpus file is text (a record, a hex dump), not the captured bytes: $c" }
        if (-not ($head[0..($n - 1)] | Where-Object { $_ -notin 9, 10, 13, 32 -and -not (($_ -ge 48 -and $_ -le 57) -or ($_ -ge 65 -and $_ -le 70) -or ($_ -ge 97 -and $_ -le 102)) })) { throw "-Corpus file is hex text, not the captured bytes: $c" }
    }
    $python = (Get-Command python -CommandType Application -ErrorAction Stop | Where-Object { $_.Extension -eq '.exe' -and $_.Source -notlike '*\WindowsApps\*' -and [IO.Path]::IsPathRooted($_.Source) } | Select-Object -First 1).Source
    if (-not $python) { throw 'No python.exe outside the Store alias: install Python 3.8 or later for the game-bytes search.' }
    if ((& $python -I -c 'import sys; print(int(sys.version_info >= (3, 8)))') -ne '1') { throw "Python 3.8 or later needed for the game-bytes search: $python" }
    $corpusArgs = @(foreach ($c in $Corpus) { '--corpus'; $c })
    $JournalCache = [IO.Path]::GetFullPath($JournalCache)
    for ($d = Split-Path -Parent $JournalCache; $d; $d = Split-Path -Parent $d) { if (Test-Path -LiteralPath (Join-Path $d '.git')) { throw "The journal cache holds the decrypted code's hex: keep it outside every Git work tree ($d)." } }   # the scanner refuses it inside the repository it scans; the first scan fills it (15 minutes)
    $pre = & $python -I -B $scanner --repo $repo --exe $Game --git $gitExe --evidence $evidence --journal-cache $JournalCache --rev 4b825dc642cb6eb9a060e54bf8d69288fbee4904 @corpusArgs 2>&1
    if ($LASTEXITCODE) { throw "The game-bytes search cannot start (nothing written): $(@($pre | Select-Object -Last 3) -join ' ')" }
    if (@($pre | Where-Object { "$_" -cmatch 'NOT searched|not parsed' }).Count) { throw "The game-bytes search would not search everything (nothing written): $(@($pre | Where-Object { "$_" -cmatch 'NOT searched|not parsed' }) -join ' ')" }
}
# No hook, file-system monitor or filter driver of the target runs in its git commands: an empty hooks folder of this run's
# own, removed after; no attributes file outside the tree, the system one included (GIT_ATTR_NOSYSTEM for the run's commands);
# a staged .gitattributes naming a filter fails step 4.
# Any refusal once the stage's worktree is being made says how to remove what Git holds: the worktree, and its branch when
# the branch is born (an orphan branch is unborn until the commit, and goes with the worktree until then).
$script:stageMade = $false
trap {
    if ($script:consoleEncoding) { [Console]::OutputEncoding = $script:consoleEncoding }
    if ($script:stageMade -and (Test-Path -LiteralPath (Join-Path $dest '.git'))) {
        & $gitExe -C $Target rev-parse --verify -q "refs/heads/snapshot-$sha" *> $null
        $born = -not $LASTEXITCODE
        Write-Output ("The worktree $dest stays; remove it with git -C '$Target' worktree remove --force '$dest'" + $(if ($born) { ", then git -C '$Target' branch -D snapshot-$sha (nothing was pushed)." } else { " (its unborn branch snapshot-$sha goes with it)." }))
    }
    break
}
function Invoke-WithoutHooks([string]$leaf, [scriptblock]$run) {
    $script:noHooks = Join-Path $Stage $leaf
    if (Test-Path -LiteralPath $script:noHooks) { throw "$script:noHooks exists already." }
    New-Item -ItemType Directory -Path $script:noHooks | Out-Null
    $script:quiet = @('-c', "core.hooksPath=$script:noHooks", '-c', 'core.fsmonitor=false', '-c', 'core.attributesFile=NUL', '-c', 'log.showSignature=false')
    $attrNoSystem = $env:GIT_ATTR_NOSYSTEM; $env:GIT_ATTR_NOSYSTEM = '1'
    try { $script:hookedExit = @(& $run)[-1] } finally { $env:GIT_ATTR_NOSYSTEM = $attrNoSystem; Remove-Item -LiteralPath $script:noHooks }   # the empty folder made above
}
if (-not $DryRun) {
    if (Test-Path -LiteralPath $dest) { throw "The stage $dest exists already; nothing written." }
    if ($Target) {
        New-Item -ItemType Directory -Force -Path $Stage | Out-Null
        $script:stageMade = $true   # before the add, so that a failure after it still prints the removal
        Invoke-WithoutHooks "$sha.no-hooks-add" { & $gitExe -C $Target @quiet worktree add --orphan -b "snapshot-$sha" $dest | Out-Null; $LASTEXITCODE }
        if ($script:hookedExit) { throw "git worktree add failed in $Target" }
        Assert-NoFilterConfig $dest   # only to stop before anything is written; the check before the add covers it again
    } else { New-Item -ItemType Directory -Force -Path $dest | Out-Null }
}
$redacted = [ordered]@{}; $inlineOut = [ordered]@{}; $instrLeft = [ordered]@{}; $suspectLeft = [ordered]@{}; $suspectRows = [Collections.Generic.List[string]]::new()
$suspectAllowed = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase); $suspectUsed = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
# The list as the exported commit holds it (the copy carries that one; a working tree's edit is not trusted).
$suspectBlob = & $gitExe -C $repo -c core.quotepath=false show "${sha}:scripts/export-suspects-allowed.txt" 2>$null
$suspectHash = if (-not $LASTEXITCODE -and $suspectBlob) { [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData([Text.Encoding]::UTF8.GetBytes(($suspectBlob -join "`n")))) } else { $suspectBlob = @(); '0' * 64 }
if ($suspectBlob.Count) {
    foreach ($l in $suspectBlob) {
        if ($l -match '^\s*(#|$)') { continue }
        $f = $l -split "`t"
        if ($f.Count -lt 3 -or $f[0] -notmatch '^[0-9A-Fa-f]{64}$' -or -not $f[2].Trim()) { throw "export-suspects-allowed.txt: a line without a hash, a file and a reason: $l" }
        [void]$suspectAllowed.Add($f[0])
    }
} $dropped = [Collections.Generic.List[string]]::new(); $residual = [ordered]@{}; $pasted = [ordered]@{}; $written = 0
$pngDropped = [ordered]@{}; $keyed = [Collections.Generic.List[string]]::new(); $gameBytes = [Collections.Generic.List[string]]::new(); $dense = [Collections.Generic.List[string]]::new()
$ignoreLines = "`n# The kit's output, rebuilt locally, never committed (D-0367): the exports (the folder, or a link or junction to it), the`n# executable's copy and the Ghidra project`n/decompiled`nDS3-1152-F-*`n/input/`n*.exe`n*.gpr`n*.rep/`n"
try {
    foreach ($p in $kept) {
        $bytes = Read-Blob $p
        $e = Get-Encoding $bytes
        if (-not $e) {
            $png = Get-CleanPng $bytes
            if (-not $png) { $failures.Add("not readable as text, nor a PNG: $p"); continue }
            if ($png.dropped.Count) { $pngDropped[$p] = ($png.dropped | Sort-Object -Unique) -join ' '; $bytes = $png.bytes }
        }
        if ($e) {
            $skip = $e.bom.Length
            $text = $e.enc.GetString($bytes, $skip, $bytes.Length - $skip)
            if ($keyLiteral.IsMatch($text)) {   # the file is left out; a native source never silently (the copy must build)
                if ($p -like 'native/*') { $failures.Add("a key literal in a native source: $p") }
                $keyed.Add($p); continue
            }
            $text = $userPattern.Replace($text, 'User')
            $text = $steamPattern.Replace($text, '<STEAM_ID>')
            if ($p -eq '.gitignore') { $text = $text.TrimEnd("`r", "`n") + "`n" + $ignoreLines }
            if ($p -like '*.md') {
                $n = 0; $open = 0; $q = 0; $listing = 0; $text = Convert-Markdown $text ([ref]$n) ([ref]$open) ([ref]$q) ([ref]$listing); if ($n) { $redacted[$p] = $n }; if ($q) { $inlineOut[$p] = $q }
                if ($open) { $failures.Add("a fence left open at line $open of $p") }
                if ($listing -ge 3) { $failures.Add("$listing disassembly lines outside replaced fences in $p") }
                if (Test-MostlyListing $text $localToken) { $dense.Add($p) }   # dense with the decompiler's own names: rewritten before a public tree (-Public fails)
            } elseif ($p -match '\.(c|cpp|h|hpp|inc|hlsl|hlsli|cs|java|mjs|py|ps1|txt)$') {
                $listed = Test-MostlyListing $text; $listedLocal = Test-MostlyListing $text $localToken   # judged before the spans go
                # The spans and prose of comments (« // » in C-like files outside strings, whole-line « # » in Python and
                # PowerShell outside here-strings), and every line of a text file but the kit's data (a backtick is no syntax
                # there). Code is never rewritten: what is left in it is listed below and fails -Public.
                $q = 0
                $text = if ($p -match '\.txt$' -and $p -notlike 'kit/*' -and $p -notlike 'scripts/*') { (@($text -split "`n" | ForEach-Object { Convert-ProseInstructions (Convert-InlineSpans $_ ([ref]$q)) ([ref]$q) }) -join "`n") } elseif ($p -match '\.(py|ps1)$') { Convert-CommentSpans $text ([ref]$q) '#' } elseif ($p -match '\.txt$') { $text } else { Convert-CommentSpans $text ([ref]$q) }
                if ($listed) {   # as below: dropped outside the module, listed (and failing -Public) inside it
                    if ($p -notlike 'native/*') { $dropped.Add($p); continue }
                    if ($listedLocal) { $dense.Add($p) }
                }
                if ($q) { $inlineOut[$p] = $q }
            } elseif (Test-MostlyListing $text) {
                # The module's own sources are never dropped (the copy must build): one dense with the decompiler's own names is
                # listed, and fails -Public.
                if ($p -notlike 'native/*') { $dropped.Add($p); continue }
                if (Test-MostlyListing $text $localToken) { $dense.Add($p) }
            }
            # Every kept text file, every line, but the kit's symbols: our names, each with its role in our words, citing other
            # functions by their Ghidra address names (an exemption the report names).
            if ($p -notlike 'kit/symbols/*') {
                $left = @($text -split "`n" | Where-Object { $token.IsMatch($_) }).Count
                $longest = Get-PastedRun @(Get-CodeUnits $text ($p -like '*.md'))
                if ($left) { $residual[$p] = $left }
                if ($longest) { $pasted[$p] = $longest }
            }
            # What is left of the game's instructions after the replacements, in any text file but the export's own script (its
            # self-tests hold invented forms; named in the report): a listing line, an instruction in a code span or written
            # out, decompiled code paraphrased in a span. Listed, and -Public fails.
            if ($p -ne 'kit/tools/Export-LightCopy.ps1') {
                $hits = 0
                foreach ($l in $text -split "`n") {
                    if (-not $l.Trim()) { continue }
                    $z = 0
                    if ((Test-ListingPrefixed $l) -or ((Convert-ProseInstructions $l ([ref]$z)) -ne $l)) { $hits++; continue }
                    if ($l.IndexOf('`') -ge 0) { foreach ($sp in $inlineSpan.Matches($l)) { if (Test-InlineInstruction $sp.Groups[1].Value) { $hits++; break } } }
                }
                if ($hits) { $instrLeft[$p] = $hits }
            }
            $n = 0
            $ln = 0
            $codeFile = $p -match '\.(c|cpp|h|hpp|inc|hlsl|hlsli|cs|java|mjs)$'   # C-like code is ours: its comments judged
            foreach ($l in $text -split "`n") {
                $ln++
                if ($codeFile) { $at = Get-CommentStart $l; if ($at -lt 0) { continue }; $l = $l.Substring($at) }
                if (-not (Test-Suspect $l)) { continue }
                $h = Get-LineHash $l
                if ($suspectAllowed.Contains($h)) { [void]$suspectUsed.Add($h); continue }
                $n++
                if ($Suspects) { $suspectRows.Add("$p`t$ln`t$h`t$($l.Trim() -replace '\t', ' ')") }
            }
            if ($n) { $suspectLeft[$p] = $n }
            if ($byteArray.IsMatch($text)) { $gameBytes.Add($p) }
            $bytes = [byte[]]($e.bom + $e.enc.GetBytes($text))
        }
        if (-not $DryRun) {
            $file = Join-Path $dest $p
            New-Item -ItemType Directory -Force -Path (Split-Path -Parent $file) | Out-Null
            [IO.File]::WriteAllBytes($file, $bytes)
        }
        $written++
    }
} finally { $gin.Close(); $git.WaitForExit(); $catExit = $git.ExitCode; $git.Dispose() }
if ($catExit) { throw "git cat-file exited with $catExit" }
if ($Public) {
    foreach ($d in $dense) { $failures.Add("decompiler names dense (outside fences) in $d (-Public)") }
    foreach ($r in $suspectLeft.Keys) { $failures.Add("suspect lines not reviewed: $($suspectLeft[$r]) in $r (-Public; scripts/export-suspects-allowed.txt)") }
    foreach ($r in $instrLeft.Keys) { $failures.Add("instructions of the game left: $($instrLeft[$r]) lines in $r (-Public)") }
    foreach ($r in $pasted.Keys) { $failures.Add("pasted decompiled code: a row of $($pasted[$r]) statement lines, two or more lines with the decompiler's own names, in $r (-Public)") }
    if ($DryRun) { Write-Warning 'The game-bytes search (Find-GameBytes.py) runs on the staged tree before its commit: not in a dry run (its inputs are checked with -Target).' }
}

# 4. The checks before anything is committed, on the written files, each decoded as text where it is text.
if (-not $DryRun) {
    $checked = [Collections.Generic.HashSet[string]]::new([StringComparer]::Ordinal)
    $checkedBlobs = [Collections.Generic.Dictionary[string, string]]::new([StringComparer]::Ordinal)
    # Git's blob id of bytes as written (core.autocrlf off and no filter; a .gitattributes converting line ends or encodings
    # makes the staged blob differ, and the comparison after the add refuses it).
    function Get-BlobId([byte[]]$bytes) {
        $hash = [Security.Cryptography.IncrementalHash]::CreateHash([Security.Cryptography.HashAlgorithmName]::SHA1)
        $hash.AppendData([Text.Encoding]::ASCII.GetBytes("blob $($bytes.Length)`0")); $hash.AppendData($bytes)
        return [Convert]::ToHexString($hash.GetHashAndReset()).ToLowerInvariant()
    }
    foreach ($f in Get-ChildItem -LiteralPath $dest -Recurse -File -Force) {
        $rel = [IO.Path]::GetRelativePath($dest, $f.FullName) -replace '\\', '/'
        if ($rel -eq '.git') { continue }
        [void]$checked.Add($rel)
        if (Get-Exclusion $rel) { $failures.Add("excluded file present: $rel") }
        if ($rel -like '*DS3-1152-F-*') { $failures.Add("a decompiled export's name: $rel") }
        $raw = [IO.File]::ReadAllBytes($f.FullName)
        $checkedBlobs[$rel] = Get-BlobId $raw   # what the add must stage: these bytes, not a later rewrite
        if ($f.Name -eq '.gitattributes' -and [Text.Encoding]::Latin1.GetString($raw) -match '(?m)(^|[\s"])[-!]?filter(=|\s|$)') { $failures.Add("a .gitattributes naming a filter: $rel (the light copy's add runs no filter driver)") }
        $e = Get-Encoding $raw
        if (-not $e) { $png = Get-CleanPng $raw; if (-not $png -or $png.dropped.Count) { $failures.Add("not readable as text, nor a PNG of the allowed chunks: $rel") } }
        $views = @([Text.Encoding]::Latin1.GetString($raw)); if ($e) { $views += $e.enc.GetString($raw) }
        foreach ($s in $views) {
            if ($userPattern.IsMatch($s)) { $failures.Add("the user name left in $rel"); break }
            if ($steamPattern.IsMatch($s)) { $failures.Add("a Steam id left in $rel"); break }
            if ($keyLiteral.IsMatch($s)) { $failures.Add("a key literal left in $rel"); break }
        }
        if ($views[0].StartsWith('MZ') -and $raw.Length -gt 64) { $failures.Add("an executable image: $rel") }
        if ($e -and $rel -notlike '*.md' -and $rel -notlike 'native/*' -and (Test-MostlyListing $views[-1])) { $failures.Add("mostly decompiler output: $rel") }
    }
    $ignore = Get-Content -LiteralPath (Join-Path $dest '.gitignore') -Raw
    foreach ($rule in '/decompiled', 'DS3-1152-F-*', '/input/', '*.exe', '*.gpr', '*.rep/') {
        if ($ignore -notmatch ('(?m)^' + [regex]::Escape($rule) + '\s*$')) { $failures.Add(".gitignore does not name $rule") }
    }
}
if ($Suspects) { [IO.File]::WriteAllLines($Suspects, [string[]]$suspectRows, [Text.UTF8Encoding]::new($false)) }
$report = [ordered]@{
    commit = $sha; stage = $dest; files_in_commit = $all.Count; files_written = $written; steam_ids_masked = $steamIds.Count
    excluded = $excluded; types_not_allowed = $others; png_chunks_dropped = $pngDropped; files_with_a_key_left_out = $keyed; text_files_dropped = $dropped; markdown_excerpts_replaced = $redacted; inline_instructions_replaced = $inlineOut
    files_with_decompiler_names = $residual; files_with_pasted_runs_of_decompiler_names = $pasted; exempt_from_the_names_count = 'kit/symbols/'; instructions_left = $instrLeft; suspect_lines_not_reviewed = $suspectLeft; suspect_list_entries_unused = @($suspectAllowed | Where-Object { -not $suspectUsed.Contains($_) } | Sort-Object); exempt_from_the_instructions_check = 'kit/tools/Export-LightCopy.ps1 (its self-tests, invented forms)'; pages_and_native_files_dense_with_decompiler_names = $dense; files_with_byte_literals_kept = $gameBytes; failures = $failures
    images_left_out = $imagesOut; public = [bool]$Public; dry_run = [bool]$DryRun; game_bytes_search = $gameBytesSearch
}
$reportFile = Join-Path $Stage "$sha.report.json"
if (-not $DryRun) { $report | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath $reportFile -Encoding utf8NoBOM }
else { foreach ($k in 'text_files_dropped', 'pages_and_native_files_dense_with_decompiler_names', 'types_not_allowed') { foreach ($v in $report[$k]) { Write-Output "${k}: $v" } } ; foreach ($k in $pngDropped.Keys) { Write-Output "png_chunks_dropped: $k ($($pngDropped[$k]))" }; foreach ($k in $excluded.Keys) { Write-Output "excluded: $k ($($excluded[$k]))" }; foreach ($v in $imagesOut) { Write-Output "image left out (-Public): $v" }; foreach ($k in $redacted.Keys) { Write-Output "excerpts replaced: $k ($($redacted[$k]))" }; foreach ($k in $inlineOut.Keys) { Write-Output "inline instructions replaced: $k ($($inlineOut[$k]))" } }
if ($failures.Count) {
    $failures | Select-Object -First 20 | ForEach-Object { Write-Output "FAIL $_" }
    throw "Checks failed ($($failures.Count)); nothing committed. Report: $(if ($DryRun) { '(dry run, none written)' } else { $reportFile })"
}

# 5. With -Target: one commit on the new orphan branch, as the earlier copies (« Copie de main <commit> »); never a push.
if ($Target -and -not $DryRun) {
    Assert-NoFilterConfig $dest   # again, with the written files in place (an include could name one of them)
    Invoke-WithoutHooks "$sha.no-hooks-stage" { & $gitExe -C $dest @quiet -c core.autocrlf=false add -A; $LASTEXITCODE }
    if ($script:hookedExit) { throw 'git add failed in the light copy.' }
    # What was staged is exactly what step 4 checked: the same files, each with the bytes the checks read.
    $stagedRows = @((& $gitExe -C $dest @quiet ls-files -s -z) -split "`0" | Where-Object { $_ })
    if ($LASTEXITCODE) { throw 'git ls-files failed in the light copy.' }
    $staged = @(foreach ($row in $stagedRows) { $meta, $path = $row -split "`t", 2; [pscustomobject]@{ path = $path; blob = ($meta -split ' ')[1] } })
    $late = @($staged | Where-Object { -not $checkedBlobs.ContainsKey($_.path) })
    $changed = @($staged | Where-Object { $checkedBlobs.ContainsKey($_.path) -and $checkedBlobs[$_.path] -ne $_.blob })
    if ($changed.Count) { throw "$($changed.Count) staged files differ from the bytes checked (first: $($changed[0].path)): rewritten after the checks, or converted by a .gitattributes rule (text, eol, working-tree-encoding, ident); nothing committed." }
    if ($late.Count -or $staged.Count -ne $checked.Count) { throw "The staged files differ from the checked ones ($($late.Count) not checked, $($staged.Count) staged, $($checked.Count) checked: a file that appeared or was removed after the checks, or one left out by a .gitignore, the target's info/exclude, core.excludesFile or a sparse checkout); nothing committed." }
    # The commit's identity is published with it: a GitHub noreply address, and neither the user name nor a Steam id.
    function Test-Identity([string]$ident) {
        $ident = $ident -replace '\s+\d+\s+[+-]\d{4}\s*$', ''
        return -not ($userPattern.IsMatch($ident) -or $steamPattern.IsMatch($ident) -or $ident -notmatch ('<(\d+\+)?' + [regex]::Escape($Owner) + '@users\.noreply\.github\.com>$'))
    }
    foreach ($who in 'GIT_AUTHOR_IDENT', 'GIT_COMMITTER_IDENT') {
        $ident = & $gitExe -C $dest var $who
        if ($LASTEXITCODE -or -not $ident -or -not (Test-Identity $ident)) {
            throw "The light copy's $who is not a GitHub noreply address free of personal values; set user.name and user.email there (git -C '$Target' config ...), and no author.* or committer.* setting."
        }
    }
    # -Public: the game's keys and bytes looked for in the tree as it will be committed (D-0366), by the project's own scanner,
    # with the pinned executable, the export's own git and the captured decrypted code (inputs checked above); a finding stops here, before the commit
    # (the trap prints how to remove the stage); the commit's tree is then compared with the tree searched.
    if ($Public) {
        $tree = (& $gitExe -C $dest @quiet write-tree)
        if ($LASTEXITCODE -or -not $tree) { throw 'git write-tree failed in the light copy.' }
        $tree = $tree.Trim()
        $bytesReport = Join-Path $Stage "$sha.game-bytes.tsv"
        $scanOut = & $python -I -B $scanner --repo $dest --exe $Game --git $gitExe --evidence $evidence --journal-cache $JournalCache --rev $tree @corpusArgs --out $bytesReport 2>&1
        $scanOut | Select-Object -Last 5 | ForEach-Object { Write-Output "  game-bytes: $_" }
        $scanExit = $LASTEXITCODE
        $summary = @($scanOut | Where-Object { "$_" -match '; failing (\d+) ' } | Select-Object -Last 1)
        $partial = @($scanOut | Where-Object { "$_" -cmatch 'NOT searched|not parsed' })
        $scanKind = if ($scanExit -lt 2 -and $summary.Count -and [int]([regex]::Match("$($summary[0])", '; failing (\d+) ').Groups[1].Value) -gt 0) { 'found' } elseif ($scanExit -or $partial.Count) { 'refused' } else { 'passed' }
        $refusal = if ($partial.Count) { $partial -join ' ' } else { @($scanOut | Select-Object -Last 1) -join '' }
        $allowList = Join-Path $repo 'scripts/game-bytes-allowed.txt'
        $scannerHash = (Get-FileHash -LiteralPath $scanner -Algorithm SHA256).Hash
        $allowHash = (Get-FileHash -LiteralPath $allowList -Algorithm SHA256).Hash   # the scanner refuses without it
        $report.game_bytes_scanner = "Find-GameBytes.py SHA-256 $scannerHash, game-bytes-allowed.txt SHA-256 $allowHash (the working tree's)"
        $report.game_bytes_search = switch ($scanKind) {
            'passed' { "passed (report $bytesReport)" }
            'found' { "found the game's keys or bytes (report $bytesReport): $($summary[0])" }
            default { "the scanner refused, failed or searched only in part (exit $scanExit): $refusal" }
        }
        $report | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath $reportFile -Encoding utf8NoBOM
        if ($scanKind -eq 'found') { throw "The game-bytes search found the game's keys or bytes in the tree (report $bytesReport, without bytes); nothing committed." }
        if ($scanKind -eq 'refused') { throw "The game-bytes scanner refused, failed or searched only in part (exit $scanExit): $refusal; nothing committed." }
    }
    # The marker a later export trusts in the target's history, a line of its own: this export's rules version, its scanner's and
    # its allow-list's hashes; an earlier
    # version's « yes » (before the scanner, or with the images kept) is not trusted. Bump the version when a -Public rule changes.
    $script:publicMark = if ($Public) { "export-v5, scanner $($scannerHash.Substring(0, 16)), allowed $($allowHash.Substring(0, 16)), suspects $($suspectHash.Substring(0, 16))" } else { 'no' }
    Invoke-WithoutHooks "$sha.no-hooks-commit" { & $gitExe -C $dest @quiet -c core.autocrlf=false -c commit.gpgsign=false commit -q --no-gpg-sign -m "Copie de $(if ($Commit -eq 'main') { 'main ' } else { '' })$sha" -m "Public checks: $script:publicMark."; $LASTEXITCODE }
    if ($script:hookedExit) { throw 'The commit in the light copy failed.' }
    $head = & $gitExe -C $dest rev-parse --short HEAD
    if ($LASTEXITCODE -or -not $head) { throw 'No commit in the light copy.' }
    if ($Public -and (& $gitExe -C $dest rev-parse 'HEAD^{tree}').Trim() -ne $tree) { throw "The commit's tree is not the tree searched; nothing pushed." }
    foreach ($fmt in '%an <%ae>', '%cn <%ce>') {   # the identities as committed
        $id = & $gitExe -C $dest log -1 --format=$fmt
        if (-not (Test-Identity $id)) { throw "The commit's identity $fmt is not a GitHub noreply address free of personal values; nothing pushed." }
    }
    $object = (& $gitExe -C $dest cat-file commit HEAD) -join "`n"   # the whole commit as published: headers and message
    if ($userPattern.IsMatch($object) -or $steamPattern.IsMatch($object)) { throw "The commit object holds a personal value; nothing pushed." }
    $author = & $gitExe -C $dest log -1 --format='%an <%ae>'
    Write-Output "Committed $($head.Trim()) on snapshot-$sha in $dest, author $author (the light copy's git identity)."
    if ($Public) {
        # The target's history as this clone knows it: a commit not checked as public there means the GitHub repository held
        # (or holds) what must not be public; a force-push would leave it readable by its id.
        Write-Output "The history checked is this clone's: if another clone pushed to the light copy, fetch it (git -C '$Target' fetch origin) and stage again. A commit replaced on GitHub by a force-push is in no clone: whether the repository ever held one is Thomas's record, not this count."
        $shallow = & $gitExe -C $Target rev-parse --is-shallow-repository
        if ($LASTEXITCODE -or "$shallow".Trim() -ne 'false') { throw "The light copy's clone is shallow: its history cannot be checked; clone it whole (or git fetch --unshallow) and stage again." }
        $logText = (& $gitExe --no-replace-objects -C $Target @quiet log --all -z --format='%H%x01%B' 2>$null) -join "`n"
        if ($LASTEXITCODE) { throw "The light copy's history could not be read ($Target); nothing to push from an unchecked history." }
        $markLine = '(?m)^Public checks: ' + [regex]::Escape($script:publicMark) + '\.\r?$'   # this export's mark only, as a line of its own
        $records = @($logText -split "`0" | Where-Object { $_ -match '\S' })
        $count = & $gitExe --no-replace-objects -C $Target @quiet rev-list --all --count
        if ($LASTEXITCODE -or [int]"$count".Trim() -ne $records.Count -or ($records | Where-Object { $_ -notmatch '^([0-9a-f]{40}|[0-9a-f]{64})\x01' })) { throw "The light copy's history could not be parsed ($($records.Count) records, $count commits); nothing to push from an unchecked history." }
        $unchecked = @($records | Where-Object { $_ -cnotmatch $markLine } | ForEach-Object { $_.Substring(0, 12) })
        if ($unchecked.Count) { Write-Output ("Not checked by this export's version, scanner and allow-list: " + ($unchecked -join ', ')) }
        if ($unchecked.Count) { Write-Output "This clone knows $($unchecked.Count) commit(s) of the light copy not checked by this export's version, scanner and allow-list (an earlier copy, or one checked under other rules): unless the GitHub repository was deleted and recreated since they were pushed, first delete it (Settings, Delete this repository) and recreate it empty and private (New repository, same name, Private, no README), then push." }
        Write-Output "Thomas's push (replaces the light copy's branch on GitHub; an earlier commit stays readable there by its id; a repository that ever held what must not be public is deleted and recreated first, which removes that commit from the repository only, not from forks or clones already made): git -C '$dest' push --force '$pushUrl' snapshot-${sha}:main"
    }
}
Write-Output ("{0}: {1} of {2} files, {3} Markdown pages with excerpts replaced, {4} text files dropped, {5} with a key left out, {6} files with byte literals kept, {7} files with decompiler names left ({9} dense), {10} files with inline instructions replaced; report {8}" -f `
    $sha, $written, $all.Count, $redacted.Count, $dropped.Count, $keyed.Count, $gameBytes.Count, $residual.Count, $(if ($DryRun) { '(dry run)' } else { $reportFile }), $dense.Count, $inlineOut.Count)
[Console]::OutputEncoding = $script:consoleEncoding
