#pragma once

#include <memory>
#include <string>
#include <vector>

namespace dt {

struct Feature; // from core/Document.h

// Abstraction over the BREP geometry kernel. The default implementation will
// wrap OpenCASCADE (OCCT); keeping it behind this interface means the kernel
// can later be swapped for a commercial one (Parasolid/ACIS) without touching
// the command/model layers.
//
// STATUS: interface only. The OCCT-backed implementation is not built in this
// environment (no Qt/OCCT toolchain) -- see docs/ARCHITECTURE.md, Phase 0-2.
class GeometryKernel {
public:
    virtual ~GeometryKernel() = default;

    // Recompute the solid model by replaying the feature history. Returns false
    // and fills `error` if a feature fails (e.g. self-intersecting sketch).
    virtual bool recompute(const std::vector<Feature>& history, std::string& error) = 0;

    // Export the current solid to STEP/IGES (OCCT STEPControl/IGESControl).
    virtual bool exportStep(const std::string& path, std::string& error) = 0;
};

// Factory for the default OCCT-backed kernel (to be implemented).
std::unique_ptr<GeometryKernel> makeOcctKernel();

} // namespace dt
