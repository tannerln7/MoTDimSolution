# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/../MoTDim/cmake_gcc")
  file(MAKE_DIRECTORY "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/../MoTDim/cmake_gcc")
endif()
file(MAKE_DIRECTORY
  "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/../MoTDim/cmake_gcc/build"
  "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/build/MoTDim-prefix"
  "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/build/MoTDim-prefix/tmp"
  "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/build/MoTDim-prefix/src/MoTDim-stamp"
  "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/build/MoTDim-prefix/src"
  "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/build/MoTDim-prefix/src/MoTDim-stamp"
)

set(configSubDirs base)
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/build/MoTDim-prefix/src/MoTDim-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/slabs/MoTDimSolution/MoTDimSolution_cmake/build/MoTDim-prefix/src/MoTDim-stamp${cfgdir}") # cfgdir has leading slash
endif()
