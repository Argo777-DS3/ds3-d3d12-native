#pragma once
// D-0182 (I-0135; the coordinator's agreement of 2026-11-12 06:03, option a): the game's Bandai Namco logo bytes, kept once.
// The module frees every game texture's bytes once uploaded (I-0096), and the page's image is then a resident resource bound as
// is, so the logo made for black (dark_logo.h) has nothing to start from. The texture admission (14_scene_step_and_storage.inc)
// keeps a copy of ONE texture, chosen by its TPF entry name MENU_BNE_Logo, with the resource it was uploaded to; the UI session
// (game_ui_session.cpp, DarkLogoAdapt) makes the logo for black from it once (`image`, kept here so that a UI session made later
// takes it too: the step review of 6f333c5d5's L3), then frees the copy and recognises the image by that resource. A later upload
// of the same texture (the page shown again at a return to the title) replaces the resource here, its bytes not copied once the
// logo for black is made, or Elden Ring's used or the image refused (`made`, the final review's L8); the last resource is kept
// for the session (Thomas, 2026-11-27: the page came back white when everything was released after its first showing). Close
// releases it before the device closes and marks the source closed (no later admission stores one: that review's L2); the object
// itself is leaked (as native_memory_ballast), so nothing of it runs at the module's unload when play quits without Close (its
// M1). One instance for the module (an inline function's static is shared by every unit).
#include <d3d12.h>
#include <wrl/client.h>
#include <cstdint>
#include <mutex>
#include <vector>

namespace ds3native::frame {
struct DarkLogoKeptSource {
    std::mutex lock;
    Microsoft::WRL::ComPtr<ID3D12Resource> resource;   // the logo's upload: how the page's image is recognised
    std::vector<uint8_t> bc1;                          // its first mip, freed once the logo for black is made
    std::vector<uint8_t> image;                        // the logo for black (768x768 RGBA, 2.25 MiB), once made
    uint32_t width{},height{};
    bool made{};                                       // no more copies: the logo for black made, Elden Ring's, or refused
    bool refused{};                                    // the image refused: a session made later leaves the page as the game draws it
    bool closed{};                                     // Close has run: nothing stored any more
};
inline DarkLogoKeptSource& DarkLogoKept(){static auto& kept=*new DarkLogoKeptSource;return kept;}   // leaked: never destroyed at the unload
}  // namespace ds3native::frame
