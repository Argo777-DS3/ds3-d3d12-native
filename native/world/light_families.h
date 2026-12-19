#pragma once
// I-0144 tranche 3 (STUDY §2.4 point 1, D-0307): a placed light's family from its name in the light bank (BTL). The game keeps
// no light's own name: the loader 140018490 copies its map's name to every light's +0x30 string (empty for an effect's light,
// FXR 609 and 11000) and the record's first 16 bytes to +0xBC..+0xC8, an id unique inside one bank file. The names are
// classified offline by New-LightFamilyTable.py with this file's words (it parses them from here) into light_family_table.h,
// looked up by that id at run time. The tags are the census's (CENSUS-BTL-FAMILIES « Name tags », the designers' words: names,
// not geometry; INFERRED translations). The code points are written as numbers (no escapes in this file).
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cwctype>
#include "light_family_table.h"

namespace ds3light {

enum class LightFamily : uint8_t {
    None=0,      // not classified: unreadable, or a bank light whose id the table does not hold (unlisted or ambiguous)
    Source=1,    // named after a light-giving thing: candle, chandelier, torch, lantern, bonfire, hearth
    Window=2,    // named after a window or a stained glass: the outside's light through it
    Fill=3,      // named a fill: Fill, Fake, « uso » (a lie), « hojo » (auxiliary), « baunsu » (bounce), « kankyo » (ambient)
    AtEmitter=4, // no such word, placed within kAtEmitterMetres of an effect's light (a flame the bank light doubles)
    Free=5,      // no such word and no effect's light near: a placed light without a visible source
    Effect=6,    // an effect's own light (empty name)
    Unplaced=7,  // a listed bank light whose name has no family word, before the collect's end places it (AtEmitter or Free)
    Count=8
};
inline constexpr float kAtEmitterMetres=1.5f;   // the census's inner threshold (a flame sits 0.5 to 1.5 m from its object's origin)
inline const char* LightFamilyName(LightFamily f) noexcept {
    switch(f){case LightFamily::Source:return "source";case LightFamily::Window:return "window";case LightFamily::Fill:return "fill";
        case LightFamily::AtEmitter:return "at_emitter";case LightFamily::Free:return "free";case LightFamily::Effect:return "effect";
        case LightFamily::Unplaced:return "unplaced";default:return "none";}
}

namespace light_family_detail {
// The word's length when it stands at text[i], else 0: case-insensitive for ASCII, exact for the rest.
inline size_t MatchAt(const char16_t* text,size_t n,size_t i,const char16_t* word) noexcept {
    size_t m=0;while(word[m])++m;
    if(!m || i>n || m>n-i)return 0;
    for(size_t j=0;j<m;++j){char16_t a=text[i+j],b=word[j];if(a<128)a=char16_t(std::towlower(a));if(b<128)b=char16_t(std::towlower(b));if(a!=b)return 0;}
    return m;
}
inline bool Contains(const char16_t* text,size_t n,const char16_t* word) noexcept {
    for(size_t i=0;i<n;++i)if(MatchAt(text,n,i,word))return true;
    return false;
}
inline bool Any(const char16_t* text,size_t n,const char16_t* const* words) noexcept {
    for(;*words;++words)if(Contains(text,n,*words))return true;
    return false;
}
// Fill: Fill, Fake, ウソ, 補助, バウンス, ブリン, 環境.
inline constexpr char16_t kFillA[]{u'f',u'i',u'l',u'l',0},kFakeA[]{u'f',u'a',u'k',u'e',0},kUso[]{0x30A6,0x30BD,0},kHojo[]{0x88DC,0x52A9,0},
    kBounce[]{0x30D0,0x30A6,0x30F3,0x30B9,0},kBurin[]{0x30D6,0x30EA,0x30F3,0},kKankyo[]{0x74B0,0x5883,0};
inline constexpr const char16_t* kFill[]{kFillA,kFakeA,kUso,kHojo,kBounce,kBurin,kKankyo,nullptr};
// Window: 窓, ステンド, window.
inline constexpr char16_t kMado[]{0x7A93,0},kStained[]{0x30B9,0x30C6,0x30F3,0x30C9,0},kWindowA[]{u'w',u'i',u'n',u'd',u'o',u'w',0};
inline constexpr const char16_t* kWindow[]{kMado,kStained,kWindowA,nullptr};
// Source: ろうそく, 蝋燭, 蜀台, 燭台, candle; シャンデリア, chandelier; 松明, torch; ランタン, lantern; 篝火, bonfire; かまど, だんろ, 暖炉.
inline constexpr char16_t kRousoku[]{0x308D,0x3046,0x305D,0x304F,0},kRousokuK[]{0x874B,0x71ED,0},kShokudaiA[]{0x8700,0x53F0,0},kShokudai[]{0x71ED,0x53F0,0},
    kCandleA[]{u'c',u'a',u'n',u'd',u'l',u'e',0},kChandelier[]{0x30B7,0x30E3,0x30F3,0x30C7,0x30EA,0x30A2,0},
    kChandelierA[]{u'c',u'h',u'a',u'n',u'd',u'e',u'l',u'i',u'e',u'r',0},kTaimatsu[]{0x677E,0x660E,0},kTorchA[]{u't',u'o',u'r',u'c',u'h',0},
    kLantern[]{0x30E9,0x30F3,0x30BF,0x30F3,0},kLanternA[]{u'l',u'a',u'n',u't',u'e',u'r',u'n',0},kKagaribi[]{0x7BDD,0x706B,0},
    kBonfireA[]{u'b',u'o',u'n',u'f',u'i',u'r',u'e',0},kKamado[]{0x304B,0x307E,0x3069,0},kDanro[]{0x3060,0x3093,0x308D,0},kDanroK[]{0x6696,0x7089,0};
inline constexpr const char16_t* kSource[]{kRousoku,kRousokuK,kShokudaiA,kShokudai,kCandleA,kChandelier,kChandelierA,kTaimatsu,kTorchA,kLantern,
    kLanternA,kKagaribi,kBonfireA,kKamado,kDanro,kDanroK,nullptr};
// A source word directly followed by one of these names a place, not the thing (OBSERVED in the census: m30_01's « 篝火部屋 »
// lights, « the bonfire room », of radius 16 m and « lighting the whole room »; m51_00's « 篝火エリア », the bonfire area, and « 篝火先 »,
// past the bonfire): 部屋, エリア, 先.
inline constexpr char16_t kHeya[]{0x90E8,0x5C4B,0},kEria[]{0x30A8,0x30EA,0x30A2,0},kSaki[]{0x5148,0};
inline constexpr const char16_t* kPlaceAfter[]{kHeya,kEria,kSaki,nullptr};
// A source word that does not name a place (kPlaceAfter right after it).
inline bool AnySource(const char16_t* text,size_t n) noexcept {
    for(const char16_t* const* w=kSource;*w;++w)for(size_t i=0;i<n;++i){const size_t m=MatchAt(text,n,i,*w);if(!m)continue;
        bool place=false;for(const char16_t* const* p=kPlaceAfter;*p && !place;++p)place=MatchAt(text,n,i+m,*p)!=0;
        if(!place)return true;}
    return false;
}
}   // namespace light_family_detail

// The family a bank light's name gives (Fill before Window before Source: « a window's fill » is a fill; a source word naming a
// place, « the bonfire room », is no source), or None when the name
// names none of them: the caller then places it (AtEmitter or Free) by the effect lights near it. An empty name: Effect.
inline LightFamily LightFamilyOfName(const char16_t* name,size_t n) noexcept {
    using namespace light_family_detail;
    if(!name || !n)return LightFamily::Effect;
    if(Any(name,n,kFill))return LightFamily::Fill;
    if(Any(name,n,kWindow))return LightFamily::Window;
    if(AnySource(name,n))return LightFamily::Source;
    return LightFamily::None;
}

// A bank light's family by its record id (light +0xBC..+0xC8): Source, Window or Fill when its name gives one, Unplaced when it
// gives none; false when the table does not hold the id or holds it as ambiguous (the light stays None).
inline bool BankLightFamily(const uint32_t id[4],LightFamily* family) noexcept {
    size_t lo=0,hi=sizeof kBankLights/sizeof kBankLights[0];
    const auto less=[&](const BankLightEntry& e){for(int i=0;i<4;++i)if(e.id[i]!=id[i])return e.id[i]<id[i];return false;};
    while(lo<hi){const size_t mid=(lo+hi)/2;if(less(kBankLights[mid]))lo=mid+1;else hi=mid;}
    if(lo==sizeof kBankLights/sizeof kBankLights[0])return false;
    const auto& e=kBankLights[lo];
    for(int i=0;i<4;++i)if(e.id[i]!=id[i])return false;
    if(e.family==kBankLightAmbiguous || e.family>uint8_t(LightFamily::Fill))return false;
    if(family)*family=e.family?LightFamily(e.family):LightFamily::Unplaced;
    return true;
}
// An Unplaced light's family on this frame: AtEmitter when one of the frame's effect lights (points and spots, `emitters` world
// positions) stands within kAtEmitterMetres, else Free. Decided again on every frame (no memory: a sheet does not depend on the
// path walked before it); an unplaced light whose position is not finite is None (not placed, never cut; a light its name
// classifies keeps that family whatever its position).
inline LightFamily PlaceUnplaced(const std::array<float,3>& at,const std::array<float,3>* emitters,size_t n) noexcept {
    if(!std::isfinite(at[0]) || !std::isfinite(at[1]) || !std::isfinite(at[2]))return LightFamily::None;
    for(size_t i=0;i<n;++i){const float dx=emitters[i][0]-at[0],dy=emitters[i][1]-at[1],dz=emitters[i][2]-at[2];
        if(dx*dx+dy*dy+dz*dz<=kAtEmitterMetres*kAtEmitterMetres)return LightFamily::AtEmitter;}
    return LightFamily::Free;
}

}   // namespace ds3light
