// I-0149 T5b (DESIGN §6.1 « T5b »): the effect cards' particle regions' draw arguments. Each GPU-particle draw carded was streamed out
// into a region of the ring (effect_cards.cpp's StreamRegion), its filled size (bytes) in a cell of 16 bytes; D3D12 has no DrawAuto, so
// each cell becomes a DRAW command's arguments here (the vertices a whole number of triangles, at most the region's), read by
// ExecuteIndirect in the effect stage's card section.
ByteAddressBuffer stream_cells : register(t0);
RWByteAddressBuffer stream_args : register(u0);
cbuffer StreamArgs : register(b0) {
    uint4 stream_head;          // x: the regions this frame
    uint4 stream_regions[32];   // two regions a register: (stride in bytes, room in vertices) in xy, then zw
};
[numthreads(64,1,1)] void main(uint3 id : SV_DispatchThreadID) {
    const uint k=id.x;
    if(k>=stream_head.x)return;
    const uint4 pair=stream_regions[k>>1];
    const uint2 region=(k&1u)?pair.zw:pair.xy;
    uint vertices=region.x?min(stream_cells.Load(k*16u)/region.x,region.y):0u;
    vertices-=vertices%3u;
    stream_args.Store4(k*16u,uint4(vertices,1u,0u,0u));
}
