// I-0144 RESULT-31 (D-0358; RESULT-29's final review M2 and M3): the world's far-pixel fill as its own pass, the original's
// OutputColor (1072C0, recorded by 103510 for the world's pipeline, pass 0x1A order 1): ScreenSpaceQuadShaderZ at z = 1 with the
// depth test LESS_EQUAL and no write, so only the pixels without a surface (depth 1) pass, and `o0 = cb2[0]`, the view's BG Color as
// 112B40 makes it (R, G, B squared, alpha linear), written whole into the lit HDR (RGBA, no blend). Natively drawn after
// GXLightComposite (which the native draws over every pixel, where the original's stencil keeps it off these), so the composite's
// value at depth 1 is replaced: the original's pixels unless a depth-1 pixel carries the surface bit its composite tests (its
// depth-stencil state not read; scene_pass_lighting.cpp's pipeline). Compiled by dxc at build time (Build-GameBootstrap.ps1): vs_6_6
// `vs`, ps_6_6 `fill`.
#define FillRoot "RootConstants(num32BitConstants=4, b0)"
cbuffer Fill:register(b0){float4 colour;};
struct Out {float4 position:SV_Position;};
[RootSignature(FillRoot)]
Out vs(uint id:SV_VertexID){Out o;const float2 uv=float2((id<<1)&2,id&2);o.position=float4(uv*float2(2,-2)+float2(-1,1),1,1);return o;}   // z 1: the far plane (ScreenSpaceQuadShaderZ's cb8[0].x)
[RootSignature(FillRoot)]
float4 fill(Out i):SV_Target{return colour;}
