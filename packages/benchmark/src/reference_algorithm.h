#pragma once

#include <api/api.h>
#include <uniform_grid/uniform_grid.h> // arbitrarily selected reference implementation.

namespace algorithm_benchmark {

using ReferenceAlgorithm = api::SpatialSearchAlgorithm<uniform_grid::UniformGrid>;

} // namespace algorithm_benchmark
