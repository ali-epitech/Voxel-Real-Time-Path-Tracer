#include "GltfHandler.h"
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

bool GltfHandler::loadSingle(const std::string& path)
{
    auto importer = std::make_unique<Assimp::Importer>();
    const aiScene* scene = importer->ReadFile(path, assimpFlags);

    if (!scene) {
        std::cerr << "Failed to load " << path << ": " << importer->GetErrorString() << "\n";
        return false;
    }

    importers.push_back(std::move(importer));
    return true;
}

bool GltfHandler::load(const std::string& path)
{
    bool ok = true;

    if (fs::is_directory(path)) {
        for (const auto& entry : fs::directory_iterator(path)) {
            const auto file = entry.path();
            if (file.extension().string() == ".gltf" || file.extension().string() == ".glb") {
                ok = ok && loadSingle(file.string());
            }
        }
    } else {
        ok = loadSingle(path);
    }

    return ok;
}
