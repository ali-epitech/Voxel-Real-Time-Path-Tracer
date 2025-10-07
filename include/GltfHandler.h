#ifndef GLTFHANDLER_H
    #define GLTFHANDLER_H

    #include <assimp/Importer.hpp>
    #include <assimp/scene.h>
    #include <assimp/postprocess.h>
    #include <string>
    #include <vector>
    #include <memory>

    class GltfHandler {
    public:
        GltfHandler() = default;

        // Load a single GLTF/GLB
        bool loadSingle(const std::string& path);

        // Load a folder of GLTF/GLB files
        bool load(const std::string& path);

        // Access all importers
        std::vector<std::unique_ptr<Assimp::Importer>>&& getImporters() {return std::move(importers);}

        // Number of loaded scenes
        size_t sceneCount() const { return importers.size(); }

    private:
        std::vector<std::unique_ptr<Assimp::Importer>> importers;

        // Default Assimp postprocessing flags
        unsigned int assimpFlags = aiProcess_Triangulate
                                | aiProcess_JoinIdenticalVertices
                                | aiProcess_GenSmoothNormals
                                | aiProcess_CalcTangentSpace
                                | aiProcess_FlipUVs
                                | aiProcess_ImproveCacheLocality
                                | aiProcess_SortByPType
                                | aiProcess_LimitBoneWeights
                                | aiProcess_RemoveRedundantMaterials
                                | aiProcess_FindDegenerates
                                | aiProcess_FindInvalidData
                                | aiProcess_OptimizeMeshes
                                | aiProcess_OptimizeGraph;
    };

#endif /* GLTFHANDLER_H */
