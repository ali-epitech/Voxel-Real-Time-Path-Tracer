#ifndef SCENE_H
    #define SCENE_H

    #include <glm/glm.hpp>
    #include "Ray.h"
    #include "RayInteraction.h"
    #include <assimp/scene.h>
    #include <assimp/Importer.hpp>
    #include <vector>
    #include <memory>

    class Scene {
    public:
        Scene() = default;

        // Assign multiple loaded GLTF importers
        void setImporters(std::vector<std::unique_ptr<Assimp::Importer>>&& importers) {this->importers = std::move(importers);}

        // Returns the RayInteraction directly
        RayInteraction hit(const Ray& ray, float tMin, float tMax) const;

    private:
        std::vector<std::unique_ptr<Assimp::Importer>> importers;

        bool rayTriangleIntersect(const Ray& ray,const glm::vec3& v0,const glm::vec3& v1,const glm::vec3& v2,float& tHit,glm::vec3& nHit) const;
    };

#endif // SCENE_H
