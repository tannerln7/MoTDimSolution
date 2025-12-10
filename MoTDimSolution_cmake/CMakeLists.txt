# Define minimal required version of CMake.
cmake_minimum_required(VERSION "3.25")

# Project definition
project(MoTDimSolution)

include(ExternalProject)

ExternalProject_Add(MoTDim
  SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/../MoTDim/cmake_gcc
  BINARY_DIR ${CMAKE_CURRENT_LIST_DIR}/../MoTDim/cmake_gcc/build
  CMAKE_ARGS --preset project
  BUILD_COMMAND ${CMAKE_COMMAND} --build . --config $<CONFIG>
  INSTALL_COMMAND ""
  BUILD_ALWAYS true
  USES_TERMINAL_BUILD 1
  WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/../MoTDim/cmake_gcc
)
ExternalProject_Add(MoTDim-Bootloader
  SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/../MoTDim-Bootloader/cmake_gcc
  BINARY_DIR ${CMAKE_CURRENT_LIST_DIR}/../MoTDim-Bootloader/cmake_gcc/build
  CMAKE_ARGS --preset project
  BUILD_COMMAND ${CMAKE_COMMAND} --build . --config $<CONFIG>
  INSTALL_COMMAND ""
  BUILD_ALWAYS true
  USES_TERMINAL_BUILD 1
  WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/../MoTDim-Bootloader/cmake_gcc
)

ExternalProject_Add_StepDependencies(MoTDim-Bootloader build MoTDim)


set(post_build_command ${POST_BUILD_EXE} postbuild "./MoTDimSolution.slpb")


add_custom_target(postbuild ALL
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/..
    COMMAND ${post_build_command}
)

add_dependencies(postbuild MoTDim MoTDim-Bootloader)

# BEGIN_SIMPLICITY_STUDIO_METADATA=eJyVUl1LwzAU/SuhiMwHm6lvtSq6+lBoV7EbKARGlmYaTXNrk9qB+N+92+zWgXvwMSfnI+fefHl5nD4k8SiePM/yyTSKs1meJdNJnI1naRbdJ17ghTfLUpNPWVsF5op5Z/6QeUQaAYUyLwjc5qM4Zt7NNauZCdMcdOOQagnqjA2WViHp1bkqoLRtW7+98KF+oefD4Rl9SpNcvMqSnypjHTdCojcqAgNjXkpbcSE3hAQEd5sX9Lys0nxufQEltZZ20b4UUKPT+kWEhPYX/z0j0jFTKBotH+VC1thIWqIKDLBa+C3U7+t4v+COM4/2xFEayYUyauVwWLEVoKQC6+aN0kXuZNW7wKsdfDTAHiU3haxPyFZBjj8acJdHg67FCU1hEqly29bqar4hhfSvkJAeig+rGt6kcMTgsLHGxhhXoHfTHgWM2dWUGdvP7c792RyyPL0DcBo4Vvun+56ytwS6t4Vu03Rv1SHd/cY14H3/AK7FBFI==END_SIMPLICITY_STUDIO_METADATA