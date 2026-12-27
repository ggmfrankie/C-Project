//
// Created by Stefan on 12.10.2026.
//

#pragma once
#include <bitset>
#include <deque>
#include <ranges>
#include <optional>
#include <span>
#include <variant>
#include <format>
#include <numbers>
#include <sstream>

#include "Entity.hpp"
#include "GuiInterface.h"
#include "DataStorage/HashMap.hpp"
#include "Debug/Assert.hpp"
#include "Debug/Exception.hpp"
#include "Engine/Core/Gui/TestElement.hpp"
#include "Meta/ClassDefaults.hpp"
#include "Meta/Types.hpp"
#include "Meta/TypeSet.hpp"
#include "Utils/Debug/Logger.hpp"
#include "_Projects_/ggmTanks/Gui/GameGui.h"
#include "../../../_Projects_/ggmTanks/Gui/Components/ArchetypeDisplay.hpp"

namespace ggm {
    template<typename T, typename... Ts>
        concept ContainsType = (std::is_same_v<std::remove_cvref_t<T>, Ts> || ...);

    template<typename...>
        struct All {};

    template<typename...>
        struct Any {};

    template<typename...>
        struct Not {};

    template<typename... Components>
        requires AllUnique<Components...>
    class ComponentRegistry {
        using ComponentTypeList = CleanTypeSet<Components...>;

        using ComponentVec = std::variant<ArrayList<std::remove_cvref_t<Components>>...>;
        using ComponentId = i16;

        using TypeMapping = std::array<ComponentId, ComponentTypeList::size>;

        template<typename... UsedComponents>
        static consteval auto componentIds() {
            return std::array<ComponentId, sizeof...(UsedComponents)>{
                static_cast<ComponentId>(
                    ComponentTypeList::template index<UsedComponents>
                )...
            };
        }

        template<typename Searched>
        static constexpr i16 ComponentIndex = ComponentTypeList::template index<Searched>;

        template<u64 index>
        using ComponentType = ComponentTypeList::template at<index>;

        struct TypeSignature {
            std::bitset<ComponentTypeList::size> bits;

            template<typename... RemovedComponents>
                requires (ContainsType<RemovedComponents, Components...> && ...)
            TypeSignature removeTypes(All<RemovedComponents...>) const {
                std::bitset<ComponentTypeList::size> newBits = bits;
                ((
                    newBits.set(
                        ComponentIndex<RemovedComponents>,
                        false
                    )
                ), ...);
                return {newBits};
            }

            template<typename... AddedComponents>
                requires (ContainsType<AddedComponents, Components...> && ...)
            TypeSignature addTypes(All<AddedComponents...>) const {
                std::bitset<ComponentTypeList::size> newBits = bits;
                ((newBits.set(ComponentIndex<AddedComponents>, true)), ...);
                return {newBits};
            }

            bool operator==(const TypeSignature& other) const {
                return other.bits == bits;
            }

            size_t size() const {
                return bits.size();
            }

            TypeSignature operator&(const TypeSignature& other) const {
                return {other.bits & bits};
            }

            bool operator[](size_t index) const {
                return bits[index];
            }

            void set(size_t index, bool value) {
                bits.set(index, value);
            }

            std::string getTypeNames() {
                std::ostringstream out;
                out << ' ';
                (
                    [&] {
                        constexpr ComponentId id = ComponentIndex<Components>;
                        using T = ComponentType<id>;
                        if (bits[id]) out << Types::name<T> << ' ';
                    }(), ...
                );

                return out.str();
            }

            friend std::ostream& operator<<(std::ostream& os, const TypeSignature& ts) {
                os << ts.bits;
                return os;
            }
        };

    public:
        class Archetype  {
            template<typename T>
            static void setMapping(TypeMapping& mapping, ComponentId index) {
                mapping[ComponentIndex<T>] = index;
            }

            template<typename... UsedComponents, std::size_t... Ids>
                requires (ContainsType<UsedComponents, Components...> && ...)
            static void setMappings(TypeMapping& mapping, std::index_sequence<Ids...>) {
                (setMapping<UsedComponents>(mapping, Ids), ...);
            }

            static void setMappings(TypeMapping& mapping, const TypeSignature& signature) {
                for (int i = 0, index = 0; i < signature.size(); ++i) {
                    mapping[i] = (signature[i]) ? index++ : EMPTY_MAPPING;
                }
            }

            bool hasAll(std::span<const ComponentId> ids) const {
                for (auto id : ids) {
                    if (mMappings[id] == EMPTY_MAPPING) return false;
                }
                return true;
            }

            bool hasAny(std::span<const ComponentId> ids) const {
                for (auto id : ids) {
                    if (mMappings[id] != EMPTY_MAPPING) return true;
                }
                return false;
            }

            void updateSignature() {
                for (int i = 0; i < mMappings.size(); ++i) {
                    mSignature.set(i, mMappings[i] != EMPTY_MAPPING);
                }
            }

            void registerGuiComponent() {
                constexpr auto nameList = ComponentTypeList::allNames;

                [&]<std::size_t... Is>(std::index_sequence<Is...>) {
                    (
                        [&] {
                            if (mSignature[Is]) {
                                mGui.nameList.insert(std::get<Is>(nameList).data());
                            }
                        }(),
                        ...
                    );
                }(std::index_sequence_for<Components...>{});

                mGui.mElement.emplace(mGui.nameList);
            }

            TypeMapping mMappings;
            TypeSignature mSignature;
            ArrayList<ComponentVec> mComponents;
            ArrayList<Entity> mEntities;

            struct Gui {
                CLASS_DEFAULT_MOVE_ONLY(Gui)

                ArrayList<const char*> nameList;
                std::optional<ggmTanks::ArchetypeDisplay> mElement;

                Gui() = default;
            } mGui;

            HashMap<decltype(std::declval<Entity>().id()), size_t> mEntityMappings;

            static constexpr i16 EMPTY_MAPPING = -1;

            Archetype() {
                static u64 count = 0;
                ++count;
                if (const ElementHandle* element = gui_get("archetype_counter")) gui_setTextF(*element, "Active archetypes: %zu", count);

                std::ranges::fill(mMappings, EMPTY_MAPPING);
            }

            [[nodiscard]] ArrayList<ComponentVec>& getComponents() {
                return mComponents;
            }
        public:

            [[nodiscard]] size_t getEntityCount() const {
                assert(mEntities.size() == mEntityMappings.size());
                return mEntities.size();
            }

            [[nodiscard]] TypeSignature getSignature() {
                return mSignature;
            }

            [[nodiscard]] auto& getEntityMappings() {
                return mEntityMappings;
            }

            [[nodiscard]] ArrayList<Entity>& getEntities() {
                return mEntities;
            }

            [[nodiscard]] TypeMapping& getMappings() {
                return mMappings;
            }

            [[nodiscard]] u64 getByteSize() {
                u64 total = sizeof(*this);

                for (auto& component : mComponents) {
                    std::visit([&]<typename Type>(Type& sourceVector) {
                        total += sizeof(Type);
                        total += sizeof(sourceVector[0]) * sourceVector.size();
                    }, component);
                }

                total += sizeof(mEntities[0]) * mEntities.size();
                total += sizeof(mEntityMappings[0]) * mEntityMappings.size();
                total += sizeof(mGui.nameList[0]) * mGui.nameList.size();

                return total;
            }

            Archetype(const Archetype&) = delete;
            Archetype& operator=(const Archetype&) = delete;

            Archetype(Archetype&&) noexcept = default;
            Archetype& operator=(Archetype&&) noexcept = default;

            template<typename... UsedComponents>
                requires (ContainsType<UsedComponents, Components...> && ...)
            static Archetype New() {
                Archetype out {};

                auto& components = out.getComponents();

                // Add all the needed vectors that are required for this archetype
                (components.insert(
                    std::in_place_type<ArrayList<std::remove_cvref_t<UsedComponents>>>
                ), ...);

                // Adjust the mappings
                setMappings<std::remove_cvref_t<UsedComponents>...>(out.getMappings(), std::index_sequence_for<UsedComponents...>{});

                out.updateSignature();
                out.registerGuiComponent();

                Logger::debug({"Created new Archetype with signature {} and types\n [{}]", out.getSignature().bits, out.getSignature().getTypeNames()});
                return out;
            }

            static Archetype New(TypeSignature& signature) {
                Archetype out {};
                auto& components = out.getComponents();

                [&]<std::size_t... Is>(std::index_sequence<Is...>) {
                    (
                        [&] {
                            if (signature[Is]) {
                                using T = ComponentTypeList::template at<Is>;
                                components.insert(std::in_place_type<ArrayList<T>>);
                            }
                        }(),
                        ...
                    );
                }(std::index_sequence_for<Components...>{});

                // Make this a member
                setMappings(out.getMappings(), signature);
                out.updateSignature();
                out.registerGuiComponent();

                Logger::debug({"Created new Archetype from signature {} and types\n [{}]", signature.bits, out.getSignature().getTypeNames()});
                return out;
            }

            template<typename UsedComponent>
            ArrayList<UsedComponent>& getComponentVector() {
                return std::get<ArrayList<std::remove_cvref_t<UsedComponent>>>(mComponents[mMappings[ComponentIndex<UsedComponent>]]);
            }

            ComponentVec& getComponentVector(ComponentId id) {
                return mComponents[mMappings[id]];
            }

            template<typename... UsedComponents>
                requires (ContainsType<UsedComponents, Components...> && ...)
            bool has(All<UsedComponents...>) const {
                constexpr auto ids = componentIds<UsedComponents...>();
                return hasAll(std::span<const ComponentId>{ids});
            }

            template<typename... UsedComponents>
                requires (ContainsType<UsedComponents, Components...> && ...)
            bool has(Any<UsedComponents...>) const {
                constexpr auto ids = componentIds<UsedComponents...>();
                return hasAny(std::span<const ComponentId>{ids});
            }

            template<typename... UsedComponents>
                requires (ContainsType<UsedComponents, Components...> && ...)
            void add(Entity entity, UsedComponents&&... args) {
                mEntityMappings.insert(entity.id(), mEntities.size());
                mEntities.push(entity);

                //Logger::debug({"CREATED NEW ENTITY. Count is {}", mEntities.size()});

                updateGui();

                (getComponentVector<std::remove_cvref_t<UsedComponents>>().insert(
                    std::forward<UsedComponents>(args)), ...);
            }

            void remove(Entity e) {
                const auto it = getIndex(e);
                assert(it);

                const ssize_t index = *it;
                const ssize_t lastIndex = mEntities.size()-1;

                if (index != lastIndex) {
                    mEntities[index] = std::move(mEntities.back());

                    *mEntityMappings[mEntities[index].id()] = index;
                }

                // Delete all components
                for (auto& component : mComponents) {
                    std::visit([&]<typename Type>(Type& sourceVector) {
                        if (index != lastIndex) {
                            sourceVector[index] = std::move(sourceVector.back());
                        }
                        sourceVector.pop();
                    }, component);
                }

                mEntities.pop();
                mEntityMappings.remove(e.id());
                updateGui();
            }

            void clear() {
                for (ComponentVec& components : mComponents) {
                    std::visit([&]<typename Type>(Type& sourceVector) {
                        sourceVector.clear();
                    }, components);
                }
                mEntities.clear();
                mEntityMappings.clear();
                updateGui();
            }

            bool contains(const Entity& entity) const {
                return mEntityMappings.contains(entity.id());
            }

            bool isEmpty() const {
                return mEntities.isEmpty();
            }

            std::optional<size_t> getIndex(const Entity& entity) {
                if (size_t* index = mEntityMappings[entity.id()]) {
                    return *index;
                }
                return std::nullopt;
            }

            bool hasTypeSignature(const TypeSignature& signature) {
                return mSignature == signature;
            }

            void updateGui() {
                mGui.mElement->setEntityCount(mEntities.size());
                mGui.mElement->setByteCount(getByteSize());
            }

            ~Archetype() = default;
        };

    private:
        std::deque<Archetype> mArchetypes;

        Archetype& getArchetype(const Entity& entity) {
            for (auto& a : mArchetypes) {
                if (a.contains(entity)) return a;
            }
            throw Exception({"Entity with id: {} not found", entity.id()});
        }

        Archetype& getOrCreateArchetype(TypeSignature signature) {
            auto it = std::ranges::find_if(mArchetypes, [signature](Archetype& archetype) {
                return archetype.hasTypeSignature(signature);
            });

            if (it != mArchetypes.end())
                return *it;
            else {
                mArchetypes.push_back(Archetype::New(signature));
                return mArchetypes.back();
            }
        }

        template<typename... RemovedComponents, typename... AddedComponents>
            requires (ContainsType<RemovedComponents, Components...> && ...) &&  (ContainsType<AddedComponents, Components...> && ...)
        void changeComponents(Entity entity, Archetype& sourceArchetype, Not<RemovedComponents...> removed, AddedComponents&&... added) {
            auto it = sourceArchetype.getIndex(entity);
            Assert::check(it.has_value());
            Assert::check(sourceArchetype.has(All<RemovedComponents...>{}), {"Source Archetype {} with Entity {} does not have the components requested to be removed", sourceArchetype.getSignature().bits, entity.id()});

            ssize_t changedEntityIndex = *it;
            (void) changedEntityIndex;

            struct {
                TypeSignature present;
                TypeSignature required;
                TypeSignature transferable;
            } signatures = {};

            signatures.present      = sourceArchetype.getSignature();
            signatures.required     = signatures.present.removeTypes(All<RemovedComponents...>{}).addTypes(All<AddedComponents...>{});
            signatures.transferable = signatures.present & signatures.required.removeTypes(All<AddedComponents...>{});

            Archetype& destinationArchetype = getOrCreateArchetype(signatures.required);

            using AddedTypes = CleanTypeSet<AddedComponents...>;
            std::tuple<AddedComponents...> addedComponents {std::forward<AddedComponents>(added)...};

            // Adding of the components to the destinationVector
            for (int i = 0; i < signatures.required.size(); ++i) {
                if (not signatures.required[i]) continue;

                if (signatures.transferable[i]) {
                    // Transfer the component from the sourceVector to the destinationVector
                    std::visit([&]<typename Data>(Data& sourceVector) {
                        using T = Data::value_type;

                        ArrayList<T>& destinationVector = destinationArchetype.template getComponentVector<T>();

                        destinationVector.push(
                            std::move(sourceVector[changedEntityIndex])
                        );

                    }, sourceArchetype.getComponentVector(i));
                } else {
                    [&]<std::size_t... Is>(std::index_sequence<Is...>) {
                        (
                        [&]<std::size_t I>() {
                            using T = AddedTypes::template at<I>;

                            if (ComponentIndex<T> != i) return false;

                            auto& destinationVector = destinationArchetype.template getComponentVector<T>();
                            destinationVector.push(std::move(std::get<Is>(addedComponents)));

                            return true;
                        }.template operator()<Is>() || ...
                        );
                    }(std::index_sequence_for<AddedComponents...>{});
                }
            }

            {
                auto& destinationMappings = destinationArchetype.getEntityMappings();
                auto& destinationEntities = destinationArchetype.getEntities();

                destinationMappings.insert(entity.id(), destinationEntities.size());
                destinationEntities.push(entity);

                destinationArchetype.updateGui();
            }

            // Removing of the components from the sourceVector
            sourceArchetype.remove(entity);
        }

    public:
        template<typename... UsedComponents>
            requires (ContainsType<UsedComponents, Components...> && ...)
        Entity createEntity(UsedComponents&&... args) {
            // Use static initialization to create a new archetype or use old one if archetype already exists
            static int index = -1;
            if (index == -1) {
                mArchetypes.push_back(Archetype::template New<std::remove_cvref_t<UsedComponents>...>());
                index = mArchetypes.size()-1;
            }
            Entity entity {};
            mArchetypes[index].add(entity, std::forward<UsedComponents>(args)...);

            return entity;
        }

        void deleteEntity(Entity entity) {
            Archetype& archetype = getArchetype(entity);

            archetype.remove(entity);
        }

        /**
         * @tparam RemovedComponents The components types that are being removed
         * @tparam AddedComponents The component types that are being added
         * @param entity The entity that should be changed
         * @param removed A TypeList listing all removed components
         * @param added All the Components that should be added with their data
         */
        template<typename... RemovedComponents, typename... AddedComponents>
            requires (ContainsType<RemovedComponents, Components...> && ...) &&  (ContainsType<AddedComponents, Components...> && ...)
        void changeComponents(Entity entity, Not<RemovedComponents...> removed, AddedComponents&&... added) {
            // Find the Archetype the entity is inside
            for (auto& a : mArchetypes) {
                if (a.contains(entity)) {
                    changeComponents(entity, a, removed, std::forward<AddedComponents>(added)...);
                    return;
                }
            }
        }

        /**
         *
         * @tparam Whitelist The components the entity must have
         * @tparam Blacklist The components the entity must not have
         * @return List of Lists of the requested components containing Whitelist but not Blacklist
         */
        template<typename... Whitelist, typename... Blacklist>
            requires (ContainsType<Whitelist, Components...> && ...) && (ContainsType<Blacklist, Components...> && ...)
        auto& getEntities(All<Whitelist...>, Not<Blacklist...> = {}) {
            using ComponentBatch = std::tuple<std::size_t, ArrayList<Entity>&, ArrayList<Whitelist>&...>;

            static ArrayList<ComponentBatch> batches {};
            batches.clear();

            for (auto& archetype : mArchetypes) {
                if (!archetype.has(All<Whitelist...>{})) continue;

                if constexpr (sizeof...(Blacklist) > 0) {
                    if (archetype.has(Any<Blacklist...>{})) continue;
                }

                batches.insert(
                    archetype.getEntityCount(),
                    archetype.getEntities(),
                    archetype.template getComponentVector<Whitelist>()...
                );
            }

            return batches;
        }

        template<typename... Whitelist, typename... Blacklist>
            requires (ContainsType<Whitelist, Components...> && ...) && (ContainsType<Blacklist, Components...> && ...)
        auto popEntities(All<Whitelist...>, Not<Blacklist...> = {}) {
            using ComponentBatch = std::tuple<std::size_t, ArrayList<Entity>, ArrayList<Whitelist>...>;

            ArrayList<ComponentBatch> batches {16};

            for (auto& archetype : mArchetypes) {
                if (not archetype.has(All<Whitelist...>{})) continue;

                if constexpr (sizeof...(Blacklist) > 0) {
                    if (archetype.has(Any<Blacklist...>{})) continue;
                }

                if (archetype.isEmpty()) continue;

                batches.insert(
                    archetype.getEntityCount(),
                    std::move(archetype.getEntities()),
                    std::move(archetype.template getComponentVector<Whitelist>())...
                );

                archetype.clear();
            }

            return batches;
        }

        template<typename... Whitelist, typename... Blacklist>
            requires (ContainsType<Whitelist, Components...> && ...) && (ContainsType<Blacklist, Components...> && ...)
        auto deleteEntities(All<Whitelist...>, Not<Blacklist...> = {}) {
            for (auto& archetype : mArchetypes) {
                if (not archetype.has(All<Whitelist...>{})) continue;

                if constexpr (sizeof...(Blacklist) > 0) {
                    if (archetype.has(Any<Blacklist...>{})) continue;
                }

                if (archetype.isEmpty()) continue;

                archetype.clear();
            }
        }
    };
} // ggm

template<std::size_t N>
struct std::formatter<std::bitset<N>> : std::formatter<std::string_view> {
    auto format(const std::bitset<N>& bits, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "{}", bits.to_string());
    }
};