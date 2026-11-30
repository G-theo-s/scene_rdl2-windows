# Copyright 2023-2024 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0


option(SCENE_RDL2_BUILD_PYTHON "Build the scene_rdl2 Python bindings (needs Boost.Python)" ON)
if(SCENE_RDL2_BUILD_PYTHON)
    add_subdirectory(python)
endif()
