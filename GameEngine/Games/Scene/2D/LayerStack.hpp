//
// Created by Stefan on 06.05.2026.
//

#pragma once
#include "../EngineDefines.hpp"
#include <memory>

#include "ILayer.hpp"
#include "Utils/DataStorage/ArrayList.hpp"

namespace ggm {

class LayerStack {
    SparseSet<GameObject2D>& mObjects;
    ArrayList<std::unique_ptr<ILayer>> mLayer;
public:
    explicit LayerStack(SparseSet<GameObject2D>& objects);
    void pushLayer(std::unique_ptr<ILayer> layer);

    void updateAll(float dt) const;
    void renderAll(int width, int height) const;
    void initAll() const;
};

}
