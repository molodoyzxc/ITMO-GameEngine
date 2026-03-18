cbuffer ObjectCB : register(b0)
{
    row_major float4x4 World;
    row_major float4x4 ViewProj;
};

struct VSInput
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
};

struct VSOutput
{
    float4 posH : SV_POSITION;
    float3 worldPos : TEXCOORD0;
    float3 normal : NORMAL;
};

VSOutput VSMain(VSInput IN)
{
    VSOutput OUT;

    float4 worldPos = mul(float4(IN.pos, 1.0), World);

    OUT.posH = mul(worldPos, ViewProj);
    OUT.worldPos = worldPos.xyz;

    OUT.normal = normalize(mul(IN.normal, (float3x3) World));

    return OUT;
}

float4 PSMain(VSOutput IN) : SV_TARGET
{
    float3 N = normalize(IN.normal);

    float3 L = normalize(float3(0.3, 0.8, 0.6));

    float diff = max(dot(N, L), 0);

    return float4(diff, diff, diff, 1);
}