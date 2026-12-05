//
// Created by Stefan on 20.10.2026.
//

#include "Terrain.hpp"

#include <algorithm>

#include "GuiInterface.h"
#include "Engine/Core/EntityComponentSystem/Components/Render/MeshData2D.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/IO/InputHandler.hpp"
#include "Engine/Core/EntityComponentSystem/Systems/Loader/MeshLoader2D.hpp"
#include "_Projects_/ggmTanks/Components/Impact.hpp"

namespace ggmTanks {
    using namespace ggm;

    ArrayList<Vector2f> generateRandomHeightmap(int width);

    MeshData2D Terrain::reloadMesh() {
        MeshData2D out {};

        out.vertices = mHeightmap;
        out.vertices.insert(0, -mDepth);

        const size_t lastInHeightmap = mHeightmap.size();

        out.indices.push(1);
        out.indices.push(0);
        out.vertices.insert(mHeightmap[0].x, -mDepth);
        out.indices.push(out.vertices.size()-1);

        for (int i = 2; i < lastInHeightmap; ++i) {
            out.indices.push(i);
            out.indices.push(i-1);
            out.vertices.insert(mHeightmap[i-1].x, -mDepth);
            out.indices.push(out.vertices.size()-1);

            out.indices.push(i-1);
            out.indices.push(out.vertices.size()-2);
            out.indices.push(out.vertices.size()-1);
        }

        out.indices.push(lastInHeightmap-1);
        out.indices.push(out.vertices.size()-1);
        out.vertices.insert(mHeightmap[lastInHeightmap-1].x, -mDepth);
        out.indices.push(out.vertices.size()-1);

        const float maxWidth = mHeightmap.back().x;

        for (auto [x, y] : out.vertices) {
            out.uvs.insert(x/maxWidth, y/mDepth);
        }

        return out;
    }

    Terrain::Terrain(int width, int depth) :
        mHeightmap(generateRandomHeightmap(width)),
        mDepth(depth),
        mWidth(width),
        mPos(0, 500),
        mMeshDirty(true)
    {}

    ArrayList<Vector2f> generateRandomHeightmap(int width) {
        ArrayList<Vector2f> out;
        int height = 0;

        for (int i = 0; i < width; i += 10) {
            const int offset = ((rand()%20 -10)?:1);
            height += offset;
            out.insert(i, height);
        }
        return out;
    }

    void Terrain::registerMesh(Registry& registry) {
        mMeshEntity = registry.createEntity(
            Transformation{{1, 1}, mPos},
            reloadMesh(),
            TextureLocation{"ERROR.png"},
            Color::BLUE,
            SimpleCollider{mHeightmap, mPos}
        );
    }

    void Terrain::handleImpacts(Registry& registry) {
        auto handleImpact = [this](const Impact& impact) {
            for (auto& [x, y] : mHeightmap) {
                const float worldX = x + mPos.x;
                const float worldY = y + mPos.y;

                const float dx = worldX - impact.pos.x;

                if (std::abs(dx) >= impact.radius) continue;

                // Pythagoras
                const float dy = std::sqrtf(
                    impact.radius * impact.radius - dx * dx
                );

                float craterBottom = impact.pos.y - dy;

                y = std::min(worldY, craterBottom) - mPos.y;
            }
        };

        for (auto& [count, entities, impacts] : registry.popEntities(All<Impact>{})) {
            for (auto& impact : impacts) {
                Logger::debug({"Handling Impact at pos {} with radius {}", impact.pos, impact.radius});
                handleImpact(impact);
            }
            mMeshDirty = true;
        }
    }

    void Terrain::update(Registry& registry, Vector2f mousePos) {
        Logger::Suppress _ {};
        if (InputHandler::isMouseButtonPressed(MouseButton::LEFT)) {
            spawnImpact(registry, mousePos);
        }

        handleImpacts(registry);

        const ElementHandle* handle = gui_get("terrain_reload");

        if (handle && gui_wasClicked(*handle)) {
            mHeightmap = generateRandomHeightmap(mWidth);
            mMeshDirty = true;
        }

        if (mMeshDirty) {
            Logger::debug({"Reloading mesh"});
            registry.changeComponents(
                mMeshEntity,
                Not<Mesh2D, SimpleCollider>{},
                reloadMesh(),
                SimpleCollider{mHeightmap, mPos}
            );
            
            MeshLoader2D::load(registry);
            mMeshDirty = false;
        }
    }

    void Terrain::spawnImpact(Registry& registry, Vector2f pos) {
        registry.createEntity(Impact{.pos = pos, .radius = static_cast<float>(rand()%100 +50)});
    }
} // ggmTanks