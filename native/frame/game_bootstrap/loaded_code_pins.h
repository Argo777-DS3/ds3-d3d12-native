#pragma once
// I-0154 (D-0366, no byte of the game's code in the tree): the game's functions that Steam's protection decrypts at run time,
// known by the SHA-256 (upper-case hex) of their first bytes as the module reads them, checked with CodeIs (01_state.inc).
// The values were computed from the maintainers' captures of the decrypted code (evidence/I-0066/artifacts/, private);
// Build-GameBootstrap.ps1 checks them against those captures whenever they are present, and builds without them otherwise.
struct LoadedCodePin { DWORD rva; size_t length; const char* sha256; };
// The scene-reset leaf, whole (its 53 bytes up to its ret), and its first 16 bytes (22_setup.inc's accepted decrypted pin).
constexpr LoadedCodePin loaded_sfx_scene_reset_pin{0xE6E620,53,"0A94288754AAE7C8F1762BCCF0F7C36E4B2101393EDD06CE44FFC7AF8C45E751"};
constexpr LoadedCodePin loaded_sfx_scene_reset_head{0xE6E620,16,"432F1BA6E20C269708E7803EF48774D103F620A6C01D3E6DC9F0256DE8EAC147"};
constexpr LoadedCodePin loaded_scene_update_pins[]{
    {0x7D9C50,16,"1207CD03D9038601BF823850DE85A517EB0E75BDF0112B40A2828FA7396AFCED"},
    {0xD5E550,16,"2293C60BF9604642C31B3CF562247C6890B4C7DDC606783D65D890DCFE4AE31C"},
    {0xD5D7E0,16,"DB83C5368D8BBC57222497E95A62BD2E8EE33F527A679B9B8AB3BC85A23FCCCC"}};
constexpr LoadedCodePin loaded_request_pins[]{
    {0x506450,16,"5D4ECF2392BB7BF4CE4035BEC9A9B5EB1EC770B5A9B04FB2C75EB903AD703780"},
    {0x4FB2B0,16,"990D5C4D8269187E7306166F36C5FE342CE0B760F7166EA87158DF93D9923549"}};
constexpr LoadedCodePin loaded_material_pins[]{
    {0xD42F60,16,"DF132E794E915A69ED9CC23C3969456663EAFE0858B02D0588E3DAF00F2595C5"},
    {0xD42FD0,16,"066FF7A4499D90014E191ED161D69C20F4F352D53173515109C375E3144D1760"},
    {0xD42EB0,16,"26F215E9236C00AC925D90607CD4811CA18732CEB8D8D15E122A79AF2A56FB2E"},
    {0xD401C0,16,"EC7146C8E832F37DB7FB2EEC9B5CC0308BA35499F9DDBB5E71276A57F208DB57"}};
static_assert(std::size(loaded_scene_update_pins)==3 && std::size(loaded_request_pins)==2 && std::size(loaded_material_pins)==4);
static_assert(loaded_sfx_scene_reset_pin.length==53 && loaded_sfx_scene_reset_head.length==16);   // CodeIs reads at most 128
