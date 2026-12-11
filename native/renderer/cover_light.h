#pragma once
// I-0144 5j, the cover (D-0328's default at dose 1; rt-cover-light-50.flag, a bounded run's test tool, 0.5; Thomas's « lumiere peinte sous couvert »): the dose a light set's fill
// lights are kept at on the traced frames: the caller's dose (0 under no-rt-cover-light, rt-cover-shadowed and share bit 1). Pure: the 288-byte light set's rows 5, 6, 7 (the Col rows of lights 1 to 3) and 9, 10, 11 (their Spc rows) have their
// xyz floats multiplied by `dose` (w unchanged; at a dose of 0 the row's 16 bytes cleared, as the forward rows' and the rays' zeroing: the final review's L7, its step review's M3, no -0 or NaN from the source), read from `source` (the CPU block: upload memory is write-combined, never read back) and written to
// `destination` (the same address as `source` is allowed: the forward rows scale in place); everything else of the set is left to the caller's copy.
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace ds3native {
inline void ScaleFillRows(uint8_t* destination,const uint8_t* source,size_t set_offset,float dose) noexcept {
    for(const size_t row:{5,6,7,9,10,11}){
        const size_t at=set_offset+16*row;
        if(dose==0.f){std::memset(destination+at,0,16);continue;}
        for(size_t lane=0;lane<4;++lane){float v;std::memcpy(&v,source+at+4*lane,4);if(lane<3)v*=dose;std::memcpy(destination+at+4*lane,&v,4);}}}
}
