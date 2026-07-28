struct PixelInput
{
    float4 PositionH : SV_POSITION;
    float3 PositionW : POSITION;
    float3 NormalW : NORMAL;
    float3 TangentW : TANGENT;
    float2 TexCoord : TEXCOORD;
    nointerpolation uint MaterialID : MATERIAL_ID;
};

float4 PSMain(PixelInput input) : SV_TARGET
{
    float3 N = normalize(input.NormalW);
    
    // Varsayılan Ahşap Rengi
    float3 albedo = float3(0.55f, 0.32f, 0.14f);

    if (input.MaterialID == 1)
        albedo = float3(0.25f, 0.25f, 0.28f); // Metal
    else if (input.MaterialID == 2)
        albedo = float3(0.85f, 0.65f, 0.20f); // Pirinç / Kilit

    // Basit Işık Mantığı
    float3 lightDir = normalize(float3(0.5f, 1.0f, -0.8f));
    float diff = max(dot(N, lightDir), 0.3f); // 0.3 Ortam Işığı (Ambient)

    return float4(albedo * diff, 1.0f);
}