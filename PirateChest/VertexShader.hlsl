cbuffer PerObjectBuffer : register(b0)
{
    row_major float4x4 gWorld;
    row_major float4x4 gNormalMatrix;
    uint gMaterialID;
};

cbuffer FrameBuffer : register(b1)
{
    row_major float4x4 gView;
    row_major float4x4 gProj;
    float3 gEyePositionW;
    float gTime;
};

struct VertexInput
{
    float3 Position : POSITION;
    float3 Normal : NORMAL;
    float4 Tangent : TANGENT;
    float2 TexCoord : TEXCOORD;
    uint MaterialID : MATERIAL_ID;
};

struct VertexOutput
{
    float4 PositionH : SV_POSITION;
    float3 PositionW : POSITION;
    float3 NormalW : NORMAL;
    float3 TangentW : TANGENT;
    float2 TexCoord : TEXCOORD;
    nointerpolation uint MaterialID : MATERIAL_ID;
};

VertexOutput VSMain(VertexInput input)
{
    VertexOutput output;

    // Local -> World -> View -> Projection Dönüşümleri
    float4 posW = mul(float4(input.Position, 1.0f), gWorld);
    output.PositionW = posW.xyz;
    
    float4 posV = mul(posW, gView);
    output.PositionH = mul(posV, gProj);

    output.NormalW = normalize(mul(input.Normal, (float3x3) gWorld));
    output.TangentW = normalize(mul(input.Tangent.xyz, (float3x3) gWorld));
    output.TexCoord = input.TexCoord;
    output.MaterialID = input.MaterialID;

    return output;
}