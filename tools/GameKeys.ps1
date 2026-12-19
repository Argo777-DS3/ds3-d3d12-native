# D-0366 (no key of the game in the tree): the two AES keys of Dark Souls III 1.15.2 that the investigation scripts
# use, never written in the repository. Dot-source this file, then call:
#   Get-Ds3RegulationKey -Exe <DarkSoulsIII.exe>   the regulation's key (Data0.bdt), found in the player's own executable (the one
#                                                  32-character string between NULs whose SHA-256 matches; no offset
#                                                  is written here), the executable checked by its SHA-256 first;
#   Get-Ds3SaveKey                                 the save files' key (DS30000.sl2), which the executable's file does not hold in
#                                                  clear: read from a 16-byte file kept outside the repository, $env:DS3_SAVE_KEY_FILE
#                                                  or <user folder>/Tools/DS3-Decompilation/keys/ds3-save.key.
# Each key is checked by its SHA-256 before it is returned; a missing or different key throws.
$script:Ds3ExeSha256 = 'EF5E07C55222F14FFDDECF2C724A0C2A95CEF0D4DA0E075B0DE0BB108B69498C'
$script:Ds3RegulationKeySha256 = '4FD06FCAC49142E8A28E847A54112D1F43CC558972D9EE83F384D3192AAC6CB8'
$script:Ds3SaveKeySha256 = 'DAB00FF4084D378C69222104243178DAC8BC20BF2EFFDC122AE9DFB84206975A'

function Get-Ds3RegulationKey([Parameter(Mandatory)][string]$Exe) {
    $bytes = [IO.File]::ReadAllBytes($Exe)
    if ([Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($bytes)) -cne $script:Ds3ExeSha256) { throw "Not DarkSoulsIII.exe 1.15.2: $Exe" }
    $latin = [Text.Encoding]::Latin1
    foreach ($m in [regex]::Matches($latin.GetString($bytes), '(?<=\x00)[\x21-\x7e]{32}(?=\x00)')) {
        $key = $latin.GetBytes($m.Value)
        if ([Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($key)) -ceq $script:Ds3RegulationKeySha256) { return , $key }
    }
    throw 'Regulation key not found in the executable'
}

function Get-Ds3SaveKey {
    $file = if ($env:DS3_SAVE_KEY_FILE) { $env:DS3_SAVE_KEY_FILE } else { Join-Path $HOME 'Tools/DS3-Decompilation/keys/ds3-save.key' }
    if (-not (Test-Path -LiteralPath $file -PathType Leaf)) { throw "The save key file is missing: $file (16 bytes, kept outside the repository)" }
    $key = [IO.File]::ReadAllBytes($file)
    if ($key.Length -ne 16 -or [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($key)) -cne $script:Ds3SaveKeySha256) { throw "Not the DS3 save key: $file" }
    , $key
}
