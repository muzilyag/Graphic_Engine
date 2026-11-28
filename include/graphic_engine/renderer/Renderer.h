#ifndef RENDERER_H
#define RENDERER_H
#include <cstddef>
#include <memory>
#include <vector>
#include "engine_math/Bounds.h"
#include "engine_math/Math3d.h"
#include "graphic_engine/renderer/Framebuffer.h"
#include "graphic_engine/renderer/Material.h"
#include "graphic_engine/renderer/Mesh.h"
#include "graphic_engine/renderer/Shader.h"
#include "graphic_engine/renderer/Texture.h"

class ResourceManager;

struct SkyColors
{
    Vec3 zenith{0.04f, 0.09f, 0.24f};
    Vec3 horizon{0.32f, 0.45f, 0.65f};
    Vec3 ground{0.03f, 0.035f, 0.05f};
};

struct ShadowSettings
{
    Vec3 center{0.0f, -1.5f, -4.0f};
    float halfExtent = 16.0f;
    float nearPlane = 1.0f;
    float farPlane = 55.0f;
    float distance = 22.0f;
};

struct RenderStats
{
    int totalObjects = 0;
    int visibleObjects = 0;
    int culledObjects = 0;
    int drawCalls = 0;
};

struct RenderCommand
{
    const Mesh* mesh = nullptr;
    Shader* shader = nullptr;
    const Material* material = nullptr;
    Mat4 modelMatrix;
    AABB worldBounds;
    bool castsShadows = true;
    bool affectsSSAO = true;
    float distanceSq = 0.0f;
};

struct InstancedRenderCommand
{
    Mesh* mesh = nullptr;
    Shader* shader = nullptr;
    const Material* material = nullptr;
    const std::vector<Mat4>* transforms = nullptr;
    size_t visibleOffset = 0;
    size_t visibleCount = 0;
    bool useVisiblePool = false;
    bool castsShadows = true;
};

class Renderer
{
    struct MaterialTexBindings
    {
        bool albedo = false;
        bool normal = false;
        bool metallic = false;
        bool roughness = false;
        bool ao = false;
    };

    Mat4 viewMatrix;
    Mat4 projectionMatrix;
    Frustum cameraFrustum;
    Vec3 viewPos{0.0f, 0.0f, 0.0f};
    Vec3 sunDirection{0.45f, 0.65f, -0.6f};
    SkyColors skyColors;
    ShadowSettings shadowSettings;
    int viewportWidth = 800;
    int viewportHeight = 600;
    float clearR = 0.02f;
    float clearG = 0.02f;
    float clearB = 0.04f;
    float clearA = 1.0f;
    bool wireframe = false;
    bool bloomEnabled = true;
    bool fxaaEnabled = true;
    bool frustumCullingEnabled = true;
    bool ssaoEnabled = true;
    bool refractionEnabled = true;
    float exposure = 1.0f;
    float bloomStrength = 0.4f;
    float bloomThreshold = 1.2f;
    unsigned int screenVAO = 0;

    RenderStats stats;
    std::vector<RenderCommand> opaqueQueue;
    std::vector<RenderCommand> transparentQueue;
    std::vector<RenderCommand> shadowQueue;
    std::vector<InstancedRenderCommand> instancedQueue;
    std::vector<Mat4> visibleInstancePool;
    std::vector<Mat4> instanceScratch;
    std::vector<PointLight> lights;
    DirectionalLight dirLight;
    SpotLight spotLight;

    std::shared_ptr<Texture> defaultWhite;
    std::shared_ptr<Texture> defaultNormal;

    std::shared_ptr<Mesh> skyboxMesh;
    std::shared_ptr<Shader> skyboxShader;

    std::unique_ptr<Framebuffer> shadowFBO;
    std::shared_ptr<Shader> shadowShader;
    std::shared_ptr<Shader> shadowInstancedShader;

    std::unique_ptr<Framebuffer> gBufferFBO;
    std::unique_ptr<Framebuffer> ssaoFBO;
    std::unique_ptr<Framebuffer> ssaoBlurFBO;
    std::shared_ptr<Shader> gBufferShader;
    std::shared_ptr<Shader> gBufferInstancedShader;
    std::shared_ptr<Shader> ssaoShader;
    std::shared_ptr<Shader> ssaoBlurShader;

    std::unique_ptr<Framebuffer> hdrFBO;
    std::unique_ptr<Framebuffer> refractionFBO;
    std::unique_ptr<Framebuffer> pingPongFBO[2];
    std::unique_ptr<Framebuffer> ldrFBO;
    std::shared_ptr<Shader> blurShader;
    std::shared_ptr<Shader> postProcessShader;
    std::shared_ptr<Shader> fxaaShader;

    void setCullState(bool& cullEnabled, bool wantCull);
    void bindShaderFrameData(Shader* shader, const Mat4& lightSpaceMatrix, bool ssaoActive, bool refractionActive, MaterialTexBindings& texBindings);
    void bindMaterialTextures(const Material& mat, const MaterialTexBindings& texBindings);
    void prepareMaterialPass(Shader*& activeShader, bool& cullEnabled, MaterialTexBindings& texBindings, Shader* shader, const Material& mat, const Mat4& lightSpaceMatrix, bool ssaoActive, bool refractionActive);
    void drawCommandList(const std::vector<RenderCommand>& list, const Mat4& lightSpaceMatrix, bool ssaoActive, bool refractionActive);
    void drawInstancedList(const Mat4& lightSpaceMatrix, bool ssaoActive);
public:
    Renderer() = default;
    ~Renderer() = default;

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    void init(ResourceManager& resources, int width = 800, int height = 600);
    void shutdown();

    void setSkybox(std::shared_ptr<Mesh> mesh, std::shared_ptr<Shader> shader);
    void setShadowShader(std::shared_ptr<Shader> shader, std::shared_ptr<Shader> instancedShader = nullptr);
    void setSSAOShaders(std::shared_ptr<Shader> gBuf, std::shared_ptr<Shader> gBufInstanced, std::shared_ptr<Shader> ssao, std::shared_ptr<Shader> ssaoBlur);
    void setPostProcessShaders(std::shared_ptr<Shader> blur, std::shared_ptr<Shader> postProcess, std::shared_ptr<Shader> fxaa = nullptr);
    void setSunDirection(const Vec3& dir);
    void setSkyColors(const SkyColors& colors) { skyColors = colors; }
    void setShadowSettings(const ShadowSettings& settings) { shadowSettings = settings; }
    void setClearColor(float r, float g, float b, float a = 1.0f);
    void setWireframe(bool enabled) { wireframe = enabled; }
    void setBloomEnabled(bool enabled) { bloomEnabled = enabled; }
    bool isBloomEnabled() const { return bloomEnabled; }
    void setFxaaEnabled(bool enabled) { fxaaEnabled = enabled; }
    bool isFxaaEnabled() const { return fxaaEnabled; }
    void setFrustumCullingEnabled(bool enabled) { frustumCullingEnabled = enabled; }
    bool isFrustumCullingEnabled() const { return frustumCullingEnabled; }
    void setSSAOEnabled(bool enabled) { ssaoEnabled = enabled; }
    bool isSSAOEnabled() const { return ssaoEnabled; }
    void setRefractionEnabled(bool enabled) { refractionEnabled = enabled; }
    bool isRefractionEnabled() const { return refractionEnabled; }
    void setExposure(float value) { exposure = value; }
    void setBloomStrength(float value) { bloomStrength = value; }
    void setBloomThreshold(float value) { bloomThreshold = value; }
    const RenderStats& getStats() const { return stats; }

    void beginFrame(const Mat4& view, const Mat4& projection, const Vec3& cameraPos, int width, int height);
    void submitDirectionalLight(const DirectionalLight& light);
    void submitSpotLight(const SpotLight& light);
    void submitLight(const PointLight& light);
    void submit(const Mesh* mesh, Shader* shader, const Material* material, const Mat4& modelMatrix, bool castsShadows = true, bool affectsSSAO = true);
    void submitInstanced(Mesh* mesh, Shader* shader, const Material* material, const std::vector<Mat4>* transforms, bool castsShadows = true);
    void flush();
};
#endif