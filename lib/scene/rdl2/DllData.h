// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0
// Windows DLL data import for scene_rdl2's rdl2 library (target scene_rdl2_tmp). Functions and
// classes are exported automatically (CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS), but static DATA members
// used from another DLL (SceneObject keys, SceneClass::sComment...) must be declared dllimport
// outside the defining DLL. CMake defines scene_rdl2_tmp_EXPORTS while building that DLL.
// Empty on every other platform.
#pragma once

#if defined(_WIN32) && !defined(scene_rdl2_tmp_EXPORTS)
#define RDL2_DATA_API __declspec(dllimport)
#else
#define RDL2_DATA_API
#endif
