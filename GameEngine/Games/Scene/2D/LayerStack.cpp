//
// Created by Stefan on 06.05.2026.
//

#include "LayerStack.hpp"

namespace ggm {
    LayerStack::LayerStack(ggm::SparseSet<GameObject2D>& objects) :
        mObjects(objects)
    {}

    void LayerStack::pushLayer(std::unique_ptr<ILayer> layer) {
        layer->onAttach(mObjects);
        mLayer.push(std::move(layer));
    }

    void LayerStack::updateAll(float dt) const {
        for (const auto& layer: mLayer) {
            if (layer->enabled) layer->onUpdate(dt);
        }
    }

    void LayerStack::renderAll(int width, int height) const {
        for (const auto& layer: mLayer) {
            if (layer->enabled) layer->onRender(width, height);
        }
    }

    void LayerStack::initAll() const {
        for (const auto& layer: mLayer) {
            if (layer->enabled) layer->onInit();
        }
    }
}
