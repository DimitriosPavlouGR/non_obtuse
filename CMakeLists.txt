# Set the minimum version of CMake required.
cmake_minimum_required(VERSION 3.10)

# Project.
project(cdt)

# CGAL and its components
find_package( CGAL QUIET COMPONENTS  )

if ( NOT CGAL_FOUND )

  message(STATUS "This project requires the CGAL library, and will not be compiled.")
  return()  

endif()


# Qt and its components
find_package( Qt5 COMPONENTS Core Gui Widgets REQUIRED )

if ( NOT Qt5_FOUND )

  message(STATUS "This project requires the Qt5 library, and will not be compiled.")

  return()  

endif()

# Boost and its components
find_package( Boost 1.82 REQUIRED COMPONENTS json)

if ( NOT Boost_FOUND )

  message(STATUS "This project requires the Boost library, and will not be compiled.")

  return()  

endif()

# Include directories
include_directories(include)
include_directories(${Qt5_INCLUDE_DIRS})

# Source files.
file(GLOB_RECURSE SRC_FILES src/*.cpp)

# Executable.
add_executable(cdt ${SRC_FILES})

# Link libraries.
target_link_libraries(cdt Qt5::Widgets Qt5::Gui Qt5::Core CGAL::CGAL Boost::json)
