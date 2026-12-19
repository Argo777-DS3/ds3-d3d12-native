# D-0366: finds what of the game a tree or a whole history would publish: the game's two AES keys, and byte runs that are the game's
# code or data. Read-only. Scans every blob of every commit reachable in a Git repository (--all, the history a push would carry), or
# the tracked files of one revision:
#  - the keys in their usual spellings (raw, ASCII, UTF-16, hex in either case, spaced hex, 0x lists, base64); the keys are read from
#    the player's own copy as tools/GameKeys.ps1 reads them (the executable's one 32-character string whose hash matches, the save key's file outside the
#    repository) and never written here or in the report;
#  - byte runs of 6 bytes or more (0x or 0X lists of bytes split by commas, comments and casts or by blanks; lists and single
#    constants of wider 0x words, any digit count, with C suffixes (u, l, ll, ull, i64), read at their element width in both byte
#    orders; decimal lists of 0 to 255 from 12 numbers (shorter ones match the executable by chance; only a key is looked for in
#    them); \x escapes, doubled or not, and bytes literals with printable characters; contiguous hex of any length with or without
#    0x; bare hex pairs split by blanks, commas, new lines, - or :, where ? or ?? stands for any byte; a list of bare pairs of
#    digits only, split by commas or lines, from 12 pairs), a run sharing 6 bytes with a key counted as the key (and 8 characters of
#    the regulation key's text anywhere), each other run looked for
#    in the player's DarkSoulsIII.exe 1.15.2 (EXE) and in captures of the decrypted code (CAPTURED: --evidence <store> reads the
#    whole evidence store's code dumps, *.code.bin and overlay*.bin, every "hex" value of 6 bytes or more in its .json files and
#    every "hex":"..." of 6 bytes or more in its run journals (.jsonl);
#    --corpus adds files); a run found in neither whole is looked at by 8-byte windows (EXE-piece, CAPTURED-piece: a shared
#    piece of 11 bytes or more, or any 6 bytes of the run not of 2 values or fewer, with numpy), else counted as « other » (a hash lands there: it is in neither);
#  - the decompiler's own words (Ghidra's stack and register locals, its CONCAT/SUB/ZEXT helpers, its casts to undefined or
#    longlong types): DECOMPILER, failing unless the line's SHA-256 (stripped) is allowed;
#  - UTF-16 text (a byte-order mark) read as text; other binary blobs (a NUL in their first 8,000 bytes: images, dumps), whose runs
#    are not read: each listed as BINARY with its blob's SHA-1 (Git's id) and failing unless that id is allowed.
# The report (--out, a TSV kept outside the repository) names kind, length and place, never the bytes. Exit code 2 when the
# inputs are refused (the executable or a file unreadable or wrong, a key, the evidence store, git, numpy missing without
# --no-pieces, no capture given without --no-captures), 1 when a key, decompiler text, a
# captured run, a piece of 6 bytes or more of the game, or a whole executable run of --fail-from bytes or more (default 6, every run looked for) is found and not allowed: a run
# can match the executable by chance (a list of small numbers, an instruction our own stub emits), and once read it is allowed by
# the SHA-256 of its bytes in scripts/game-bytes-allowed.txt (--allow; the hash, the file, the reason; no byte written there); a
# binary blob is allowed there by its Git id.
# --skip takes globs on the tracked path (decompiled/*, *.tsv), * crossing folders.
# Usage: python -I scripts/Find-GameBytes.py --repo <folder> --exe <DarkSoulsIII.exe> [--all | --rev <rev>] [--skip <glob>]...
#        [--evidence <store>] [--corpus <file>]... [--out <report.tsv>] [--fail-from <bytes>] [--allow <allowed.txt>] [--git <git.exe>]
#        [--no-captures] [--no-pieces] [--journal-cache <file>]
# A whole text file allowed by the SHA-256 of its content (a public library's file, unmodified) is not read for runs (its keys are).
# --journal-cache keeps the journals' code reads (the hex of the decrypted code, from the private store) in a file outside the
# repository, so that a scan reads only the journals added or changed since.
import argparse, base64, bisect, collections, fnmatch, hashlib, json, os, re, shutil, subprocess, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
from ds3_keys import save_key  # noqa: E402

EXE_SHA256 = 'EF5E07C55222F14FFDDECF2C724A0C2A95CEF0D4DA0E075B0DE0BB108B69498C'
REGULATION_KEY_SHA256 = '4FD06FCAC49142E8A28E847A54112D1F43CC558972D9EE83F384D3192AAC6CB8'

def refuse(why):   # a refusal (bad input) exits 2, a finding 1, a clean tree 0
    print(f'refused: {why}', file=sys.stderr)
    sys.exit(2)


ap = argparse.ArgumentParser()
ap.add_argument('--repo', required=True)
ap.add_argument('--exe', required=True)
ap.add_argument('--all', action='store_true')
ap.add_argument('--rev', default='HEAD')
ap.add_argument('--skip', action='append', default=[])
ap.add_argument('--corpus', action='append', default=[])
ap.add_argument('--evidence')
ap.add_argument('--git')
ap.add_argument('--out')
ap.add_argument('--fail-from', type=int, default=6)
ap.add_argument('--journal-cache')   # a file outside the repository keeping the journals' code reads between scans
ap.add_argument('--no-captures', action='store_true')   # accept a scan without the captured code (the executable only)
ap.add_argument('--no-pieces', action='store_true')     # accept a scan without numpy (no 8-byte windows)
ap.add_argument('--allow', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), 'game-bytes-allowed.txt'))
a = ap.parse_args()

try:   # a numpy index of 8-byte windows finds a piece of the game inside a longer run
    import numpy
except ImportError:
    numpy = None
if numpy is None and not a.no_pieces:
    refuse('numpy missing: the pieces of runs cannot be searched (install it, or accept that with --no-pieces)')
if not (a.evidence or a.corpus or a.no_captures):
    refuse('no captured code given (--evidence <store> or --corpus <file>; --no-captures to search the executable only)')


def read(p):
    try:
        with open(p, 'rb') as f:
            return f.read()
    except OSError as e:
        refuse(f'cannot read {p}: {e.strerror}')


exe = read(a.exe)
if hashlib.sha256(exe).hexdigest().upper() != EXE_SHA256:
    refuse(f'not DarkSoulsIII.exe 1.15.2: {a.exe}')
# the regulation key: the one 32-character string between NULs whose SHA-256 matches (as tools/GameKeys.ps1; no offset written)
regulation = next((m.group(0) for m in re.finditer(rb'(?<=\x00)[\x21-\x7e]{32}(?=\x00)', exe)
                   if hashlib.sha256(m.group(0)).hexdigest().upper() == REGULATION_KEY_SHA256), None)
if regulation is None:
    refuse('regulation key not found in the executable')
try:
    keys = {'regulation key': regulation, 'save key': save_key()}
except (SystemExit, OSError) as e:
    refuse(f'save key: {e}')
parts = [read(p) for p in a.corpus]
unread_json = 0
journals = journals_read = dangling = 0
if a.journal_cache and not a.evidence:
    refuse('--journal-cache needs --evidence')
def inside(path, folder):   # by real paths (links followed), case aside
    path, folder = os.path.normcase(os.path.realpath(path)), os.path.normcase(os.path.realpath(folder))
    try:
        return os.path.commonpath([path, folder]) == folder
    except ValueError:   # another drive
        return False


if a.journal_cache and inside(a.journal_cache, a.repo):
    refuse("the journal cache holds the game's code: keep it outside the repository")
if a.evidence:   # the decrypted code captured at run time, anywhere in the store: code dumps, and every JSON with records' hex
    found_bytes = 0
    journal_hex = re.compile(rb'"hex"\s*:\s*"((?:[0-9A-Fa-f]{2}){6,})"')
    journal_seen = set()
    if not os.path.isdir(a.evidence):
        refuse(f'no evidence store at {a.evidence}')
    # --journal-cache: per journal still in the store (its path in the store), its size, time and code reads; a journal changed is
    # read again, one gone is dropped with its reads (removed evidence is never kept)
    old, cache = {}, {}
    if a.journal_cache and os.path.isfile(a.journal_cache):
        try:
            old = json.loads(read(a.journal_cache))
        except ValueError:
            old = None
        if not isinstance(old, dict) or not all(
                isinstance(v, dict) and isinstance(v.get('size'), int) and isinstance(v.get('mtime'), int) and
                isinstance(v.get('hex'), list) and all(isinstance(h, str) and re.fullmatch(r'(?:[0-9A-Fa-f]{2}){6,}', h)
                                                         for h in v['hex']) for v in old.values()):
            refuse(f'{a.journal_cache} is not a journal cache')

    def unlisted(e):   # a link whose target was removed (removed evidence, never restored) is counted; any other refuses
        global dangling
        if os.path.lexists(e.filename) and not os.path.exists(e.filename):
            dangling += 1
            return
        refuse(f'cannot list {e.filename}: {e.strerror}')
    for top, _, names in os.walk(a.evidence, onerror=unlisted):
        for name in names:
            p = os.path.join(top, name)
            if name.endswith('.code.bin') or (name.startswith('overlay') and name.endswith('.bin')):
                parts.append(read(p))
                found_bytes += len(parts[-1])
            elif name.endswith('.jsonl'):   # the run journals (tens of GB): their records' code reads, read in pieces
                journals += 1
                try:
                    st = os.stat(p)
                    rel = os.path.relpath(p, a.evidence)
                    entry = old.get(rel)
                    if not (entry and entry['size'] == st.st_size and entry['mtime'] == st.st_mtime_ns):
                        entry = {'size': st.st_size, 'mtime': st.st_mtime_ns, 'hex': []}   # new or changed: read it
                        journals_read += 1
                        seen_here = set()
                        with open(p, 'rb') as f:
                            tail = b''
                            while True:
                                chunk = f.read(1 << 26)
                                data = tail + chunk
                                cut = data.rfind(b'\n') + 1 if chunk else len(data)
                                if b'"hex"' in data[:cut]:
                                    for h in journal_hex.findall(data, 0, cut):
                                        if h not in seen_here:
                                            seen_here.add(h)
                                            entry['hex'].append(h.decode())
                                tail = data[cut:]
                                if not chunk:
                                    break
                except OSError as e:
                    refuse(f'cannot read {p}: {e.strerror}')
                cache[rel] = entry
                for h in entry['hex']:
                    if h not in journal_seen:
                        journal_seen.add(h)
                        parts.append(bytes.fromhex(h))
                        found_bytes += len(parts[-1])
            elif name.endswith('.json'):
                raw = read(p)
                if b'"hex"' not in raw:
                    continue
                try:
                    docs = [json.loads(raw)]
                except ValueError:
                    unread_json += 1
                    continue
                stack = docs
                while stack:   # every "hex" value, at any depth
                    v = stack.pop()
                    if isinstance(v, dict):
                        h = v.get('hex')
                        if isinstance(h, str) and len(h) >= 12:
                            try:
                                parts.append(bytes.fromhex(h))
                                found_bytes += len(parts[-1])
                            except ValueError:
                                pass
                        stack.extend(x for x in v.values() if isinstance(x, (dict, list)))
                    elif isinstance(v, list):
                        stack.extend(x for x in v if isinstance(x, (dict, list)))
    if not found_bytes:
        refuse(f'no captured code under {a.evidence}')
    if a.journal_cache:   # written whole, then put in place
        try:
            with open(a.journal_cache + '.tmp', 'w', encoding='utf-8') as f:
                json.dump(cache, f)
            os.replace(a.journal_cache + '.tmp', a.journal_cache)
        except OSError as e:
            refuse(f'cannot write {a.journal_cache}: {e.strerror}')
corpus = b'\x00'.join(parts)
allowed = set()
try:
    allow_lines = [line.split('\t') for line in read(a.allow).decode('utf-8').splitlines() if line.strip() and not line.startswith('#')]
except UnicodeDecodeError:
    refuse(f'{a.allow} is not UTF-8')
for f in allow_lines:   # the hash (FILE:<hash> for a whole file), the file, the reason: a line without a reason is refused
    if len(f) < 3 or not re.fullmatch(r'(?:FILE:)?[0-9A-Fa-f]{64}|[0-9A-Fa-f]{40}', f[0].strip()) or f[2].strip() in ('', 'None'):
        refuse(f'{a.allow}: a line without its hash, file or reason: {f[0][:72]}')
allowed = {f[0].strip().upper() for f in allow_lines}


def spellings(k):
    s = {k, k.hex().encode(), k.hex().upper().encode(), base64.b64encode(k)}
    for sep in (' ', ''):
        s |= {sep.join(f'{b:02x}' for b in k).encode(), sep.join(f'{b:02X}' for b in k).encode()}
    for sep in (',', ', '):
        s |= {sep.join(f'0x{b:02X}' for b in k).encode(), sep.join(f'0x{b:02x}' for b in k).encode()}
    try:
        s.add(k.decode('ascii').encode('utf-16-le'))
    except UnicodeDecodeError:
        pass
    return s


key_forms = {name: spellings(k) for name, k in keys.items()}
key6 = {k[i:i + 6] for k in keys.values() for i in range(len(k) - 5)}   # every 6-byte piece of a key
regulation_text = {regulation[i:i + 8] for i in range(len(regulation) - 7)}   # 8 characters of the regulation key's text


GIT = a.git or shutil.which('git')   # a full path: a git.exe in the current folder is never started
if not GIT or not os.path.isabs(GIT):
    refuse('git not found (give --git <full path>)')


def git(*args):
    try:
        done = subprocess.run([GIT, '-C', a.repo, *args], capture_output=True)
    except OSError as e:
        refuse(f'git cannot start ({GIT}): {e.strerror}')
    if done.returncode:
        refuse(f'git {args[0]} failed in {a.repo}')
    return done.stdout


revs = git('rev-list', '--all').decode().split() if a.all else [git('rev-parse', a.rev).decode().strip()]
blobs, skipped = {}, set()
for r in revs:
    for entry in git('ls-tree', '-r', '-z', r).split(b'\0'):
        if not entry:
            continue
        meta, path = entry.split(b'\t', 1)
        _, kind, sha = meta.split()
        path = path.decode('utf-8', 'replace')
        if kind != b'blob':
            continue
        if any(fnmatch.fnmatchcase(path, g) for g in a.skip):
            skipped.add(path)
        else:
            blobs.setdefault(sha.decode(), set()).add(path)

# comments blanked in one linear pass (an unclosed /* runs to the end), the offsets kept, before 0x lists are read on that copy
comment = re.compile(rb'//[^\n]*|#[^\n]*|/\*(?:[^*]|\*(?!/))*(?:\*/|\Z)')
CAST = rb'\(\w+(?:\s+\w+)*\s*(?:\*\s*)?\)'   # (BYTE), (unsigned char): one way to match
GAP = rb'(?:\s|' + CAST + rb')*'
ITEM = rb'0[xX][0-9A-Fa-f]{1,2}[uUlL]*(?![0-9A-Fa-f])'   # 0x48, 0x5, 0x48u
hexlist = re.compile(ITEM + rb'(?:' + GAP + rb',' + GAP + ITEM + rb'){5,}')
blanklist = re.compile(ITEM + rb'(?:[ \t]+' + ITEM + rb'){5,}')   # 0x48 0x89 ... separated by blanks
decimals = re.compile(rb'(?<![\w.])(?:25[0-5]|2[0-4]\d|1\d\d|[1-9]?\d)(?:\s*,\s*(?:25[0-5]|2[0-4]\d|1\d\d|[1-9]?\d)(?![\w.])){5,}')
escapes = re.compile(rb'(?:\\\\?x[0-9A-Fa-f]{2}){6,}')   # \x48 or \\x48 (a Java, C# or regex string)
quoted = re.compile(rb"(['\"])\\\\?x[0-9A-Fa-f]{2}\1(?:\s*,\s*(['\"])\\\\?x[0-9A-Fa-f]{2}\2){5,}")   # '\x48', '\x8B', ...
ESC = rb'\\x([0-9A-Fa-f]{2})'
WORD = rb'0[xX]([0-9A-Fa-f]+)(?:[uU](?:[lL]{1,2}|i64)?|[lL]{1,2}[uU]?|i64)?(?![0-9A-Za-z_])'   # 0x5, 0x48u, 0x...ull
wordlist = re.compile(WORD + rb'(?:(?:\s|' + CAST + rb')*(?:,(?:\s|' + CAST + rb')*)?' + WORD + rb')*')   # commas, blanks, lines, casts
ghidra = re.compile(rb'\b[a-z]{1,5}Stack[X]?_[0-9a-f]+\b|\b[a-z]{1,4}Var[0-9]+\b|\bunaff_\w+|\bextraout_\w+|'
                    rb'\blocal_(?:res)?(?=[0-9a-f]*[0-9])[0-9a-f]+\b|\blocal_[a-f]{1,2}\b|\bin_(?:stack_[0-9a-f]+|[A-Z][A-Z0-9][A-Za-z0-9_]*)\b|'
                    rb'\b(?:CONCAT|SUB|ZEXT|SEXT|S?CARRY|SBORROW)[0-9]{1,4}\(|\((?:undefined[1-8]?|u?longlong)\s*\**\)(?=[\w(*&~!-])')
literal = re.compile(rb"\bb'((?:\\.|[^'\\\n])*)'|\bb\"((?:\\.|[^\"\\\n])*)\"")   # a Python bytes literal (its repr)
contig = re.compile(rb'(?<![0-9A-Za-z])(?:0[xX])?((?:[0-9A-Fa-f]{2}){6,})(?![0-9A-Za-z])')
WILD = rb'(?:[0-9A-Fa-f]{2}|\?\??)'
SEP = rb'(?:[ \t]*,[ \t]*(?:\r?\n[ \t]*)*|(?:[ \t]*\r?\n)+[ \t]*|[ \t]+|-|:)'   # a comma, lines (blank ones too), blanks
spaced = re.compile(rb'(?<![0-9A-Za-z?])' + WILD + rb'(?:' + SEP + WILD + rb'){5,}(?![0-9A-Za-z?])')


def runs(text):
    """Yields (offset, bytes or a compiled pattern, size): every run the text spells, a pattern where ? or ?? stands for a byte."""
    bare = comment.sub(lambda c: bytes(10 if x == 10 else 32 for x in c.group(0)), text)
    for src in (text, bare):   # the lists as written, and with their comments blanked (a comment's own hex never joins a list)
        for m in hexlist.finditer(src):
            yield m.start(), bytes(int(x[2:].rstrip(b'uUlL'), 16) for x in re.findall(ITEM, re.sub(CAST, b' ', m.group(0)))), None
    for m in blanklist.finditer(text):
        yield m.start(), bytes(int(x[2:].rstrip(b'uUlL'), 16) for x in m.group(0).split()), None
    for m in quoted.finditer(text):
        yield m.start(), bytes(int(x, 16) for x in re.findall(ESC, m.group(0))), None
    for src in (text, bare):   # 0x words, one or a list: their bytes at the element width, in memory's order and as written
        for m in wordlist.finditer(src):
            digits = re.findall(WORD, m.group(0))
            width = max((len(d) + 1) // 2 for d in digits)
            if len(digits) == 1 or width > 8:   # one constant, or words wider than 8 bytes: each its own bytes, both orders
                own = [bytes.fromhex(d.zfill(len(d) + len(d) % 2).decode()) for d in digits]
                yield m.start(), b''.join(own), None
                yield m.start(), b''.join(x[::-1] for x in own), None
            else:   # a list: every word at the list's width (1, 2, 4 or 8 bytes), in memory's order and as written
                width = 1 if width == 1 else 2 if width == 2 else 4 if width <= 4 else 8
                yield m.start(), b''.join(int(d, 16).to_bytes(width, 'little') for d in digits), None
                if width > 1:
                    yield m.start(), b''.join(int(d, 16).to_bytes(width, 'big') for d in digits), None
    for m in decimals.finditer(text):   # a decimal list: a key spelled so, or 12 bytes and more of the game (a short list of small
        run = bytes(int(x) for x in re.split(rb'\s*,\s*', m.group(0)))   # numbers matches the executable by chance)
        if len(run) >= 12 or key_in(run):
            yield m.start(), run, None
    for m in escapes.finditer(text):
        yield m.start(), bytes(int(x, 16) for x in re.findall(ESC, m.group(0))), None
    for m in literal.finditer(text):   # \x escapes with printable characters between them, as repr() writes bytes
        s = m.group(1) if m.group(1) is not None else m.group(2)
        if b'\\x' in s:
            out, i = bytearray(), 0
            while i < len(s):
                if s[i:i + 2] == b'\\x' and re.fullmatch(rb'[0-9A-Fa-f]{2}', s[i + 2:i + 4]):
                    out.append(int(s[i + 2:i + 4], 16)); i += 4
                elif s[i:i + 1] == b'\\' and i + 1 < len(s):
                    out += {b'n': b'\n', b'r': b'\r', b't': b'\t', b'0': b'\0'}.get(s[i + 1:i + 2], s[i + 1:i + 2]); i += 2
                else:
                    out.append(s[i]); i += 1
            yield m.start(), bytes(out), None
    for m in contig.finditer(text):
        run = bytes.fromhex(m.group(1).decode())
        yield m.start(), run, None
        if m.group(0)[:1] == b'0' and m.group(0)[1:2] in b'xX':   # a constant: its bytes in memory are in the other order
            yield m.start(), run[::-1], None
    for m in spaced.finditer(text):
        items = re.split(SEP, m.group(0))
        known = [x for x in items if not x.startswith(b'?')]
        if re.search(rb'[,\n]', m.group(0)) and all(x.isdigit() for x in items) and len(items) < 12 \
                and not key_in(bytes(int(x, 16) for x in items)):
            continue   # a short list of numbers split by commas or lines: decimals, not hex (12 pairs and more, or a key, looked up)
        if len(known) == len(items):
            yield m.start(), bytes(int(x, 16) for x in items), None
        elif len(known) >= 4:   # a pattern: at least 4 bytes known; its known pieces looked at too (a key with a ?)
            piece = []
            for x in items + [b'?']:
                if x.startswith(b'?'):
                    if len(piece) >= 6:
                        yield m.start(), bytes(piece), None
                    piece = []
                else:
                    piece.append(int(x, 16))
            pat = re.compile(b''.join(b'.' if x.startswith(b'?') else re.escape(bytes([int(x, 16)])) for x in items), re.S)
            yield m.start(), pat, len(items)


quads = {}


def maybe_in(b, data):   # False when some 4-byte window of the run is nowhere in data (a sorted index of every 4-byte window)
    if numpy is None or len(b) < 4 or len(data) < 4:
        return True
    if id(data) not in quads:
        quads[id(data)] = numpy.unique(numpy.lib.stride_tricks.as_strided(
            numpy.frombuffer(data, numpy.uint8), (len(data) - 3, 4), (1, 1)).copy().view('<u4').ravel())
    q = quads[id(data)]
    cand = numpy.lib.stride_tricks.as_strided(numpy.frombuffer(b, numpy.uint8), (len(b) - 3, 4), (1, 1)).copy().view('<u4').ravel()
    at = numpy.searchsorted(q, cand)
    at[at >= len(q)] = 0
    return bool(numpy.all(q[at] == cand))


def six_in(b, data):   # some 6-byte window of the run (not of 2 values or fewer) is in data: the 4-byte index picks the candidates
    if numpy is None or len(data) < 6 or len(b) < 7:
        return False
    if id(data) not in quads:
        maybe_in(b[:4], data)
    q = quads[id(data)]
    cand = numpy.lib.stride_tricks.as_strided(numpy.frombuffer(b, numpy.uint8), (len(b) - 3, 4), (1, 1)).copy().view('<u4').ravel()
    at = numpy.searchsorted(q, cand)
    at[at >= len(q)] = 0
    has = q[at] == cand
    tried = set()
    for i in numpy.flatnonzero(has[:-2] & has[1:-1] & has[2:]):
        w = b[i:i + 6]
        if len(set(w)) > 2 and w not in tried:
            tried.add(w)
            if data.find(w) >= 0:
                return True
    return False


def found(b, data):
    if not data:
        return False
    if isinstance(b, re.Pattern):
        return b.search(data) is not None
    return maybe_in(b, data) and data.find(b) >= 0


index = {}   # a run found nowhere whole may still hold a piece of the game: every 8-byte window at a 4-byte step of the executable
#              and of the captures indexed (sorted), so that a shared piece of 11 bytes or more is found in O(log n) per window


def windows(data):
    if len(data) < 8 or numpy is None:
        return None
    if id(data) not in index:
        n = (len(data) - 8) // 4 + 1
        view = numpy.lib.stride_tricks.as_strided(numpy.frombuffer(data, numpy.uint8), (n, 8), (4, 1))
        index[id(data)] = numpy.unique(view.copy().view('<u8').ravel())
    return index[id(data)]


def piece_in(b, data):
    w = windows(data)
    if w is None or len(b) < 11:
        return False
    cand = numpy.frombuffer(b, numpy.uint8)
    cand = numpy.lib.stride_tricks.as_strided(cand, (len(b) - 7, 8), (1, 1)).copy().view('<u8').ravel()
    at = numpy.searchsorted(w, cand)
    at[at >= len(w)] = 0
    return bool(numpy.any(w[at] == cand))


def key_in(b):   # a run sharing 6 bytes or more with a key
    return any(b[i:i + 6] in key6 for i in range(len(b) - 5))


def line_of(body, at, nls={}):   # the line of an offset, from a sorted list of the body's new lines (one per body)
    if nls.get('body') is not body:
        nls.clear()
        nls['body'], nls['at'] = body, [m.start() for m in re.finditer(b'\n', body)]
    return bisect.bisect_left(nls['at'], at) + 1


rows, counts, failing = [], collections.Counter(), 0
for sha, paths in blobs.items():
    body = git('cat-file', 'blob', sha)
    place = sorted(paths)[0]
    if body[:2] in (b'\xff\xfe', b'\xfe\xff'):   # UTF-16 text, read as text (keys looked for in both forms)
        try:
            texts = [body, body.decode('utf-16').encode('utf-8')]
        except UnicodeDecodeError:
            texts = [body]   # not UTF-16 after all: a binary blob below
    else:
        texts = [body]
    for name, forms in key_forms.items():
        if any(f in t for t in texts for f in forms):
            rows.append(('KEY', name, place, len(paths), ''))
            counts['KEY'] += 1
            failing += 1
    if any(w in t for t in texts for w in regulation_text):
        rows.append(('KEY', 'regulation key (a piece of its text)', place, len(paths), ''))
        counts['KEY'] += 1
        failing += 1
    body = texts[-1]
    if 'FILE:' + hashlib.sha256(texts[0]).hexdigest().upper() in allowed:   # a whole public file, unmodified (zlib's, by its manifest)
        counts['FILE-allowed'] += 1
        rows.append(('FILE-allowed', f'{len(texts[0])} bytes', place, len(paths), hashlib.sha256(texts[0]).hexdigest().upper()))
        continue
    if b'\0' in body[:8000]:   # a binary blob: its keys were looked for above, its runs are not read
        kind = 'BINARY-allowed' if sha.upper() in allowed else 'BINARY'
        counts[kind] += 1
        failing += kind == 'BINARY'
        rows.append((kind, f'{len(body)} bytes', place, len(paths), sha.upper()))
        continue
    for m in ghidra.finditer(body):
        start = body.rfind(b'\n', 0, m.start()) + 1
        end = body.find(b'\n', m.end())
        digest = hashlib.sha256(body[start:end if end >= 0 else len(body)].strip()).hexdigest().upper()
        kind = 'DECOMPILER-allowed' if digest in allowed else 'DECOMPILER'
        counts[kind] += 1
        failing += kind == 'DECOMPILER'
        at_line = line_of(body, m.start())
        rows.append((kind, m.group(0).decode('ascii', 'replace'), f'{place}:{at_line}', len(paths), digest))
    seen = set()
    for at, b, pattern_size in runs(body):
        pattern = pattern_size is not None
        ident = b.pattern if pattern else b
        if (not pattern and (len(b) < 6 or len(set(b)) <= 2)) or ident in seen:
            continue
        seen.add(ident)
        line = line_of(body, at)
        size = pattern_size if pattern else len(b)
        if not pattern and key_in(b):
            rows.append(('KEY', 'in a byte run', f'{place}:{line}', len(paths), ''))
            counts['KEY'] += 1
            failing += 1
            continue
        kind = 'EXE' if found(b, exe) else 'CAPTURED' if found(b, corpus) else 'other'
        if kind == 'other' and not pattern:
            kind = 'EXE-piece' if piece_in(b, exe) else 'CAPTURED-piece' if piece_in(b, corpus) else 'other'
        if kind == 'other' and not pattern:   # a 6-byte run of the game beside other bytes: every 6-byte window looked up
            kind = 'EXE-piece' if six_in(b, exe) else 'CAPTURED-piece' if six_in(b, corpus) else 'other'
        digest = hashlib.sha256(ident).hexdigest().upper()
        if kind != 'other' and digest in allowed:
            kind += '-allowed'
        counts[kind] += 1
        if kind in ('CAPTURED', 'CAPTURED-piece', 'EXE-piece') or (kind == 'EXE' and size >= a.fail_from):   # a piece always fails
            failing += 1
        rows.append((kind, f'{size} bytes' + (' (pattern)' if pattern else ''), f'{place}:{line}', len(paths),
                     digest if kind != 'other' else ''))

rows.sort()
if a.out:
    with open(a.out, 'w', encoding='utf-8') as f:
        f.write('kind\tsize\tplace\tpaths\tsha256\n' + ''.join('\t'.join(map(str, r)) + '\n' for r in rows))
print(f'commits {len(revs)}, blobs {len(blobs)} ({len(skipped)} paths skipped by --skip); ' + ', '.join(f'{k} {v}' for k, v in sorted(counts.items())) +
      f'; failing {failing} (keys, decompiler text, captured runs, executable runs of {a.fail_from} bytes or more)' +
      (f'; captured code searched: {len(corpus)} bytes ({journals} journals, {journals_read} read now)' if corpus else '; the captured decrypted code NOT searched (no --evidence nor --corpus)') +
      ('' if numpy is not None else '; pieces of runs NOT searched (numpy missing)') +
      (f'; {unread_json} JSON files with "hex" not parsed' if unread_json else '') +
      (f'; {dangling} links of the store to removed evidence' if dangling else ''))
for r in rows:
    if r[0] in ('KEY', 'DECOMPILER', 'CAPTURED', 'BINARY', 'EXE-piece', 'CAPTURED-piece') or (r[0] == 'EXE' and int(r[1].split()[0]) >= a.fail_from):
        print('\t'.join(map(str, r)))
sys.exit(1 if failing else 0)
