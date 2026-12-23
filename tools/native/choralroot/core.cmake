# SPDX-License-Identifier: GPL-3.0-only
# native-v1 builds the native core, not FM1VST's separate .rfm1 package.
# Its CMake template does not load FM1Rfm1.cmake, which defines this helper.
if(NOT COMMAND fm1_add_rfm1)
    function(fm1_add_rfm1)
    endfunction()
endif()

# The native builder mirrors this custom glue's firmware under cores/choralroot,
# while FM1VST's ChoralRoot CMake file expects cores/ChoralRootFM1.
set(_cr_tree "${CMAKE_SOURCE_DIR}/cores/choralroot")
set(_cr_expected "${CMAKE_SOURCE_DIR}/cores/ChoralRootFM1")
if(NOT EXISTS "${_cr_tree}")
    message(FATAL_ERROR "native firmware mirror is missing: ${_cr_tree}")
endif()
if(NOT EXISTS "${_cr_expected}")
    file(CREATE_LINK "${_cr_tree}" "${_cr_expected}" SYMBOLIC)
endif()

include("${CMAKE_SOURCE_DIR}/core-glue/choralroot/core_choralroot.cmake")
