"""D-0337 (Thomas, 2026-12-05: every native run in a borderless window, the original in its window measured on its client area).

A run made by Run-AlphaCast since D-0337 keeps client.json (the screen, the window and its client, Pilot-Game -Action client),
borderless or not: a borderless run's native shots hold the client from their top-left corner, not at 8, 31 below a title bar; a
windowed run of a runner not yet moved to -Borderless is refused here too (the final review's L6), though its old crop would hold. A reader that crops the earlier window's
layout (rows 32 on, a fixed rectangle of the ASUS window's shot, the 1280x720 client at 8, 31) calls refuse_client_run(folder, reader)
before reading a run, so that a borderless run is refused instead of measured at the wrong place; moving it to the client crop is
scripts/Get-RunClient.ps1's (and Make-I138HoldPairs.ps1's, Compare-I141HoldVariants.py's) way.
"""
import json
import os
import re
import sys


def has_client(folder):
    """True when the run's shots do not have the earlier window's layout: the folder holds client.json or client-start.json (a run
    made under D-0337), its alphacast-args.json says Borderless (the original unframed, which baseline.json does not show), or its
    baseline.json names the borderless flag or a screen mode other than WINDOW (a run that lost its client files: the game gone
    before the end, the window not found). scripts/Test-NewLayout.ps1 is the same test for PowerShell readers."""
    for n in ('client.json', 'client-start.json'):
        if os.path.exists(os.path.join(folder, n)): return True
    args = os.path.join(folder, 'alphacast-args.json')
    if os.path.exists(args):
        with open(args, encoding='utf-8-sig') as f:
            if json.load(f).get('Borderless') is True: return True
    base = os.path.join(folder, 'baseline.json')
    if not os.path.exists(base): return False
    with open(base, encoding='utf-8-sig') as f: b = json.load(f)
    if 'borderless' in [x.strip() for x in re.split('[;,]', b.get('effect_flags') or '')]: return True
    for kv in re.split(r'[;\s]+', b.get('graphics_levels') or ''):   # case-blind, as PowerShell's -match and -ne (the review's L6)
        if kv.lower().startswith('screenmode=') and kv[len('ScreenMode='):].upper() != 'WINDOW': return True
    return False


def read_client(folder):
    """The run's client line (Pilot-Game -Action client: screen, window, client) from client.json, else client-start.json; None
    without either; exits when both hold different clients (a frame put back during the run), as scripts/Get-RunClient.ps1 does."""
    def load(n):
        p = os.path.join(folder, n)
        if not os.path.exists(p): return None
        with open(p, encoding='utf-8-sig') as f: return json.load(f)
    end, start = load('client.json'), load('client-start.json')
    if end and start and any(end['client'][k] != start['client'][k] for k in ('x', 'y', 'width', 'height')):
        sys.exit('%s: its client changed during the run: its shots do not share one crop' % folder)
    return end or start


def refuse_client_run(folder, reader):
    """Exit with a message when the run is of the new layout (has_client): reader crops the window layout before D-0337."""
    if has_client(folder):
        sys.exit('%s: %s crops the window layout before D-0337 (title bar, client at 8, 31); this run has client files or ran borderless or unframed: '
                 'crop by its client (scripts/Get-RunClient.ps1) first' % (folder, reader))
