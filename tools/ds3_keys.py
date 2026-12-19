# D-0366 (no key of the game in the tree): the save files' AES key of Dark Souls III 1.15.2 (DS30000.sl2), never
# written in the repository, as tools/GameKeys.ps1's Get-Ds3SaveKey: the executable's file does not hold it in clear, so it is read
# from a 16-byte file kept outside the repository ($DS3_SAVE_KEY_FILE, or <user folder>/Tools/DS3-Decompilation/keys/ds3-save.key)
# and checked by its SHA-256; a missing or different key stops the script.
import hashlib, os

SAVE_KEY_SHA256 = 'DAB00FF4084D378C69222104243178DAC8BC20BF2EFFDC122AE9DFB84206975A'


def save_key():
    path = os.environ.get('DS3_SAVE_KEY_FILE') or os.path.join(os.path.expanduser('~'), 'Tools', 'DS3-Decompilation', 'keys', 'ds3-save.key')
    if not os.path.isfile(path):
        raise SystemExit(f'the save key file is missing: {path} (16 bytes, kept outside the repository)')
    with open(path, 'rb') as f:
        key = f.read()
    if len(key) != 16 or hashlib.sha256(key).hexdigest().upper() != SAVE_KEY_SHA256:
        raise SystemExit(f'not the DS3 save key: {path}')
    return key
