// I-0144 5j (rt-cover-light-50.flag, a bounded run's test tool): GB4's scale by the dose (scene_pass_velocity.cpp's CoverScalePipeline, drawn before the lighting).
// A full-screen triangle (velocity_half.hlsl's) into GB4 (R11G11B10_FLOAT); the pixel shader is black and the pipeline's blend is source x 0 + destination x the blend factor
// (the dose), the colour channels alone, so each pixel's baked diffuse ambient is multiplied by the dose.
float4 VS(uint id : SV_VertexID) : SV_Position { const float2 t=float2((id<<1)&2,id&2); return float4(t*float2(2,-2)+float2(-1,1),0,1); }
float4 PS(float4 position : SV_Position) : SV_Target { return float4(0,0,0,0); }
