# SPDX-License-Identifier: GPL-3.0-only
# native-v1 builds the native core, not FM1VST's separate .rfm1 package.
# Its CMake template does not load FM1Rfm1.cmake, which defines this helper.
if(NOT COMMAND fm1_add_rfm1)
    function(fm1_add_rfm1)
    endfunction()
endif()

include("${CMAKE_SOURCE_DIR}/core-glue/choralroot/core_choralroot.cmake")
