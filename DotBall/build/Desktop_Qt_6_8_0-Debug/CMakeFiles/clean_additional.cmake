# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/DotBall_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/DotBall_autogen.dir/ParseCache.txt"
  "DotBall_autogen"
  )
endif()
