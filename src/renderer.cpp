#include <Geode/Geode.hpp>
#include <Geode/modify/CCSpriteBatchNode.hpp>
#include <Geode/modify/CCTextureAtlas.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/cocos/shaders/CCShaderCache.h>
#include <Geode/cocos/shaders/CCGLProgram.h>
#include <render/culling.hpp>
#include <render/renderer.hpp>
#include <array>
#include <cstring>

using namespace geode::prelude;

namespace {
constexpr unsigned kMaxQuads = 8192;
constexpr unsigned kMinQuads = 32;
bool enabled = false;
float margin = 64;
CCTextureAtlas* scratch = nullptr;
thread_local CCSpriteBatchNode* activeBatch = nullptr;
std::array<unsigned, kMaxQuads> visibleIndices{};
render::CullingStats stats;

// Only touch ordinary gameplay batches in the normal object layer.
// Shader layers, detached nodes and UI use the original renderer.
bool eligible(CCSpriteBatchNode* batch) {
    auto* layer = PlayLayer::get();
    if (!layer || !layer->m_objectLayer) return false;
    bool inObjects = false;
    auto* node = static_cast<CCNode*>(batch);
    for (int depth = 0; node && depth < 48; ++depth, node = node->getParent()) {
        // Cocos camera, grid and depth transforms are not represented by
        // nodeToWorldTransform. Leave these batches to the game.
        if (node->m_pCamera || node->m_pGrid || node->m_fVertexZ != 0) return false;
        if (node == layer->m_inShaderParent || node == layer->m_aboveShaderParent ||
            node == layer->m_inShaderObjectLayer || node == layer->m_aboveShaderObjectLayer)
            return false;
        if (node == layer->m_objectLayer) inObjects = true;
        if (node == layer) {
            if (!inObjects) return false;
            auto* shader = CCShaderCache::sharedShaderCache()->programForKey(
                kCCShader_PositionTextureColor);
            return shader && batch->getShaderProgram() == shader;
        }
    }
    return false;
}

bool drawCulled(CCTextureAtlas* atlas, CCSpriteBatchNode* batch) {
    unsigned total = atlas->getTotalQuads();
    if (total < kMinQuads || total > kMaxQuads || total > atlas->getCapacity() ||
        !atlas->getTexture()) return false;
    auto* director = CCDirector::sharedDirector();
    if (!director) return false;
    auto origin = director->getVisibleOrigin();
    auto size = director->getVisibleSize();
    auto t = batch->nodeToWorldTransform();
    render::Rect view;
    if (!render::localView({origin.x - margin, origin.y - margin,
            origin.x + size.width + margin, origin.y + size.height + margin},
            {t.a, t.b, t.c, t.d, t.tx, t.ty}, view)) return false;

    // Read after the native batch has updated its sprite transforms.
    // The getter marks the original atlas dirty even for read-only access.
    auto const* quads = atlas->m_pQuads;
    if (!quads) return false;
    unsigned count = 0;
    for (unsigned i = 0; i < total; ++i) {
        auto const& q = quads[i];
        auto vertex = [](auto const& corner) {
            auto const& v = corner.vertices;
            return render::Vertex{v.x, v.y, v.z};
        };
        std::array<render::Vertex, 4> vertices{
            vertex(q.bl), vertex(q.br), vertex(q.tl), vertex(q.tr)};
        if (!render::outside(view, vertices)) visibleIndices[count++] = i;
    }
    // Avoid an extra upload when compaction saves little.
    if (total - count < (total + 4) / 5) return false;
    if (count) {
        if (!scratch || scratch->getCapacity() < total) {
            auto* replacement = CCTextureAtlas::createWithTexture(atlas->getTexture(), total);
            if (!replacement) return false;
            replacement->retain();
            if (!replacement->m_pQuads || replacement->getCapacity() < total) {
                replacement->release();
                return false;
            }
            if (scratch) scratch->release();
            scratch = replacement;
        }
        if (scratch->getTexture() != atlas->getTexture())
            scratch->setTexture(atlas->getTexture());
        scratch->removeAllQuads();
        scratch->increaseTotalQuadsWith(count);
        auto* output = scratch->getQuads();
        if (!output) return false;
        for (unsigned i = 0; i < count; ++i)
            std::memcpy(&output[i], &quads[visibleIndices[i]], sizeof(output[i]));
        // The native batch has already established shader and blend state.
        scratch->drawNumberOfQuads(count);
    }
    ++stats.batches;
    stats.submitted += count;
    stats.skipped += total - count;
    return true;
}
}

namespace render {
void configureCulling(bool value, float padding) {
    enabled = value;
    margin = std::clamp(padding, 0.0f, 512.0f);
}
void releaseRenderer() {
    enabled = false;
    if (scratch) {
        scratch->release();
        scratch = nullptr;
    }
    stats = {};
}
CullingStats takeCullingStats() {
    auto result = stats;
    stats = {};
    return result;
}
}

class $modify(RenderBatchNode, CCSpriteBatchNode) {
    void draw() {
        if (!enabled || !eligible(this)) {
            CCSpriteBatchNode::draw();
            return;
        }
        auto* previous = activeBatch;
        activeBatch = this;
        CCSpriteBatchNode::draw();
        activeBatch = previous;
    }
};

class $modify(RenderTextureAtlas, CCTextureAtlas) {
    void drawQuads() {
        if (activeBatch && activeBatch->m_pobTextureAtlas == this &&
            drawCulled(this, activeBatch)) return;
        CCTextureAtlas::drawQuads();
    }
};

class $modify(RenderPlayLayer, PlayLayer) {
    void onExit() {
        render::releaseRenderer();
        PlayLayer::onExit();
    }
};
