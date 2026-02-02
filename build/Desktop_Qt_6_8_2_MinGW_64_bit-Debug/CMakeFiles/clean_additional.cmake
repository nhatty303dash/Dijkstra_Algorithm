# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "BTL_autogen"
  "CMakeFiles\\BTL_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\BTL_autogen.dir\\ParseCache.txt"
  )
endif()
