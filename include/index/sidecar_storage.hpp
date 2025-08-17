
#pragma once
#include "index_types.hpp"
#include <string>

namespace idx::sidecar {

// Read/Write the catalog JSON sidecar.
IdxStatus load(const std::string& sidecarPath, IndexCatalog& cat);
IdxStatus save(const std::string& sidecarPath, const IndexCatalog& cat);

} // namespace idx::sidecar
