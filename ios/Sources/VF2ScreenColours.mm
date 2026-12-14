#include <SDL3/SDL.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#include "../../src/host/ios_metal_colours.h"

namespace {
const char shader[] = R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Raster {
    float4 pos [[position]];
    float2 uv;
};
vertex Raster vf2_colour_vertex(uint i [[vertex_id]]) {
    // One oversized triangle, covering the SDL-calculated picture viewport.
    float2 p = float2(float((i << 1) & 2), float(i & 2));
    return {float4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0, 1), p};
}
fragment float4 vf2_colour_fragment(Raster in [[stage_in]],
                                  texture2d<float> picture [[texture(0)]],
                                  sampler filter [[sampler(0)]],
                                  constant float4 *u [[buffer(0)]]) {
    const float3 rgb = saturate(picture.sample(filter, in.uv).rgb);
    const float3 lo = rgb / 12.92;
    const float3 hi = pow((rgb + 0.055) / 1.055, float3(2.4));
    const float3 linear = u[0].w > 0.0 ? pow(rgb, float3(u[0].w))
                                       : select(hi, lo, rgb <= 0.04045);
    const float3 corrected = saturate(float3(dot(u[0].xyz, linear),
                                             dot(u[1].xyz, linear),
                                             dot(u[2].xyz, linear)));
    const float3 srgb = select(1.055 * pow(corrected, float3(1.0 / 2.4)) - 0.055,
                              12.92 * corrected, corrected <= 0.0031308);
    return float4(srgb, 1.0);
}
)MSL";
bool failed = false;

bool failure(const char *why)
{
    if (!failed) SDL_Log("VF2 iOS screen colours: %s", why);
    failed = true;
    return false;
}
}

bool ios_game_colours_failed() { return failed; }

bool ios_draw_game_colours(SDL_Renderer *renderer, SDL_Texture *picture, const float (&uniforms)[12])
{
    @autoreleasepool {
        CAMetalLayer *layer = (__bridge CAMetalLayer *)SDL_GetRenderMetalLayer(renderer);
        id<MTLTexture> source = (__bridge id<MTLTexture>)SDL_GetPointerProperty(
            SDL_GetTextureProperties(picture), "vf2.texture.metal", nullptr);
        if (!layer || !source || source.device != layer.device)
            return failure("the active renderer did not provide its Metal texture");
        static id<MTLDevice> device;
        static MTLPixelFormat pixel_format = MTLPixelFormatInvalid;
        static id<MTLRenderPipelineState> pipeline;
        static id<MTLSamplerState> linear_sampler, nearest_sampler;
        if (device != layer.device || pixel_format != layer.pixelFormat) {
            device = layer.device;
            pixel_format = layer.pixelFormat;
            pipeline = nil;
            linear_sampler = nearest_sampler = nil;
            NSError *error = nil;
            id<MTLLibrary> library = [device newLibraryWithSource:[NSString stringWithUTF8String:shader]
                                                        options:nil error:&error];
            if (!library) return failure(error.localizedDescription.UTF8String ?: "could not compile Metal colour shader");
            MTLRenderPipelineDescriptor *desc = [MTLRenderPipelineDescriptor new];
            desc.vertexFunction = [library newFunctionWithName:@"vf2_colour_vertex"];
            desc.fragmentFunction = [library newFunctionWithName:@"vf2_colour_fragment"];
            desc.colorAttachments[0].pixelFormat = pixel_format;
            pipeline = [device newRenderPipelineStateWithDescriptor:desc error:&error];
            if (!pipeline) return failure(error.localizedDescription.UTF8String ?: "could not create Metal colour pipeline");
            MTLSamplerDescriptor *sampler = [MTLSamplerDescriptor new];
            sampler.sAddressMode = sampler.tAddressMode = MTLSamplerAddressModeClampToEdge;
            sampler.minFilter = sampler.magFilter = MTLSamplerMinMagFilterLinear;
            linear_sampler = [device newSamplerStateWithDescriptor:sampler];
            sampler.minFilter = sampler.magFilter = MTLSamplerMinMagFilterNearest;
            nearest_sampler = [device newSamplerStateWithDescriptor:sampler];
        }
        if (!pipeline || !linear_sampler || !nearest_sampler) return failure("the Metal colour pipeline is unavailable");
        SDL_FRect r{};
        if (!SDL_GetRenderLogicalPresentationRect(renderer, &r) || r.w <= 0 || r.h <= 0)
            return false; // Window may be paused or changing size.
        if (!SDL_FlushRenderer(renderer)) return false;
        id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)SDL_GetRenderMetalCommandEncoder(renderer);
        if (!encoder) return false; // No drawable while backgrounded; retry next frame.
        SDL_ScaleMode mode = SDL_SCALEMODE_LINEAR;
        SDL_GetTextureScaleMode(picture, &mode);
        [encoder setViewport:MTLViewport{r.x, r.y, r.w, r.h, 0, 1}];
        [encoder setRenderPipelineState:pipeline];
        [encoder setFragmentTexture:source atIndex:0];
        [encoder setFragmentSamplerState:(mode == SDL_SCALEMODE_NEAREST ? nearest_sampler : linear_sampler) atIndex:0];
        [encoder setFragmentBytes:uniforms length:sizeof uniforms atIndex:0];
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        failed = false;
        return true;
    }
}
