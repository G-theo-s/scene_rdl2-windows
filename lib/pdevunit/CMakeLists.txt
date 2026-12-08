# Copyright 2023-2024 DreamWorks Animation LLC
# SPDX-License-Identifier: Apache-2.0

set(component pdevunit)

set(installIncludeDir ${PACKAGE_NAME}/pdevunit)
set(exportGroup ${PROJECT_NAME}Targets)

if(WIN32)
    # CppUnit is a static library on Windows: a pdevunit DLL would hold its own copy of the test registry,
    # apart from the one each test program registers its tests in, and run no test
    add_library(${component} STATIC "")
else()
    add_library(${component} SHARED "")
endif()
add_library(${PROJECT_NAME}::${component} ALIAS ${component})

target_sources(${component} PRIVATE pdevunit.cc)

set_property(TARGET ${component}
    PROPERTY PUBLIC_HEADER
        pdevunit.h
)

target_include_directories(${component}
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(${component} PUBLIC CppUnit::CppUnit)

# If at Dreamworks add a SConscript stub file so others can use this library.
SConscript_Stub(${component})

# Set standard compile/link options
SceneRdl2_cxx_compile_definitions(${component})
SceneRdl2_cxx_compile_features(${component})
SceneRdl2_cxx_compile_options(${component})
SceneRdl2_link_options(${component})

# -------------------------------------
# Install the target and the export set
# -------------------------------------
include(GNUInstallDirs)

# install the target
install(TARGETS ${component}
    COMPONENT ${component}
    EXPORT ${exportGroup}
    LIBRARY
        DESTINATION ${CMAKE_INSTALL_LIBDIR}
        NAMELINK_SKIP
    RUNTIME
        DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE
        DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${installIncludeDir}
)

