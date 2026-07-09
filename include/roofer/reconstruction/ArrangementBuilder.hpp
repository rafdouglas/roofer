// Copyright (c) 2018-2024 TU Delft 3D geoinformation group, Ravi Peters (3DGI),
// and Balazs Dukai (3DGI)

// This file is part of roofer (https://github.com/3DBAG/roofer)

// geoflow-roofer was created as part of the 3DBAG project by the TU Delft 3D
// geoinformation group (3d.bk.tudelf.nl) and 3DGI (3dgi.nl)

// geoflow-roofer is free software: you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option) any
// later version. geoflow-roofer is distributed in the hope that it will be
// useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
// Public License for more details. You should have received a copy of the GNU
// General Public License along with geoflow-roofer. If not, see
// <https://www.gnu.org/licenses/>.

// Author(s):
// Ravi Peters

#pragma once
#include <memory>
#include <roofer/common/datastructures.hpp>
#include <roofer/reconstruction/cgal_shared_definitions.hpp>

namespace roofer::reconstruction {

  struct ArrangementBuilderConfig {
    int max_arr_complexity = 400;
    int dist_threshold_exp = 2;
    float fp_extension = 0.0;
    bool insert_with_snap = false;
    bool insert_lines = true;
    // Snap the endpoints of hip/valley (plane-intersection) lines onto a nearby
    // footprint corner, so they terminate exactly at the corner instead of
    // carving a sliver ("ear") near the eave. Off by default: it is
    // non-monotonic (can open new gaps on complex footprints). The monotonic
    // ArrangementOptimiser "extend_planes_to_fp" fix supersedes it for ears.
    bool snap_hips_to_fp_corners = false;
    // Gate 1: only snap when the hip endpoint is within this distance (m) of the
    // corner.
    float hip_corner_snap_dist = 0.5;
    // Gate 2: only snap toward corners whose two incident footprint edges are
    // both at least this long (m), to avoid snapping to vertices of
    // curved/jagged walls approximated by many short segments.
    float hip_corner_min_edge_length = 1.5;
    // Line overshoot applied upstream by LineRegulariser (thres_reg_line_ext).
    // Bounds how far a corner-snap may move an endpoint: max_move =
    // line_extension + hip_corner_snap_dist. A snap only needs to retract this
    // overshoot; a larger move means the line merely grazes a distant mid-span
    // corner, and snapping it would swing the whole line and open a new gap.
    float line_extension = 3.0;
  };

  struct ArrangementBuilderInterface {
    // add_vector_input("lines", {typeid(Segment), typeid(linereg::Segment_2)});
    // add_input("footprint", {typeid(linereg::Polygon_with_holes_2),
    // typeid(LinearRing)});

    virtual ~ArrangementBuilderInterface() = default;
    virtual void compute(
        Arrangement_2& arrangement, LinearRing& footprint,
        std::vector<EPECK::Segment_2>& input_edges,
        const std::vector<bool>& input_edge_is_intersection = {},
        ArrangementBuilderConfig config = ArrangementBuilderConfig()) = 0;
  };

  std::unique_ptr<ArrangementBuilderInterface> createArrangementBuilder();
}  // namespace roofer::reconstruction
