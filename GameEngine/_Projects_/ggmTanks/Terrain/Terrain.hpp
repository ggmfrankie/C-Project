//
// Created by Stefan on 20.10.2026.
//

#pragma once
#include <vector>

#include "ggmdef.hpp"
#include "Engine/Core/EntityComponentSystem/Components/Render/MeshData2D.hpp"
#include "Math/Vector.hpp"
#include "_Projects_/ggmTanks/Registry.hpp"

namespace ggmTanks {
    class Terrain {
        static constexpr int WIDTH  = 64;
        static constexpr int HEIGHT = 32;

        ggm::ArrayList<ggm::Vector2f> mHeightmap;

        float mDepth = 0;
        float mWidth = 0;

        ggm::Vector2f mPos {};

        ggm::Entity mMeshEntity {};
        bool mMeshDirty;

        ggm::MeshData2D reloadMesh();

    public:
        Terrain(int width, int depth);

        void registerMesh(Registry& registry);

        void handleImpacts(Registry& registry);

        void update(Registry& registry, ggm::Vector2f mousePos);

        static void spawnImpact(Registry& registry, ggm::Vector2f pos);
    };
} // ggmTanks
