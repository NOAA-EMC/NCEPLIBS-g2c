# From the repository root, configure either standalone documentation with
# `cmake -S docs -B build-docs` or the library with `cmake -S . -B build -DENABLE_DOCS=ON`.
# Then run `cmake --build <build-dir> --target doc`.
# Set DOCS_USE_DOXYGEN_AWESOME=OFF to use the existing stylesheet.

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  cmake_minimum_required(VERSION 3.15)
  file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/../VERSION" pVersion)
  project(g2c_docs VERSION ${pVersion} LANGUAGES NONE)
endif()

find_package(Doxygen REQUIRED)

option(DOCS_USE_DOXYGEN_AWESOME "Use the doxygen-awesome theme" ON)

set(repo_root "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(docs_generated_header "${CMAKE_CURRENT_BINARY_DIR}/generated/grib2.h")
configure_file("${repo_root}/src/grib2.h.in" "${docs_generated_header}" @ONLY)

if(NOT DEFINED DOXYGEN_PROJECT_NUMBER)
  set(DOXYGEN_PROJECT_NUMBER "${PROJECT_VERSION}")
endif()

set(docs_stylesheet "${CMAKE_CURRENT_SOURCE_DIR}/customdoxygen.css")
if(DOCS_USE_DOXYGEN_AWESOME)
  set(awesome_css "${CMAKE_CURRENT_BINARY_DIR}/doxygen-awesome.css")
  file(DOWNLOAD
    "https://raw.githubusercontent.com/jothepro/doxygen-awesome-css/017cfe4143befb79a7fda1f128154623f049a1bf/doxygen-awesome.css"
    "${awesome_css}"
    EXPECTED_HASH SHA256=ea37516ec7a7a7780719b9d9a285fe3268a8d5411523d8b93af98d77e67cd1a1
    STATUS download_status TIMEOUT 10 TLS_VERIFY ON)
  list(GET download_status 0 download_code)
  if(download_code EQUAL 0)
    set(docs_stylesheet "${awesome_css}")
  else()
    message(WARNING "Could not download doxygen-awesome.css (${download_status}); using the existing stylesheet")
  endif()
endif()

set(docs_searchengine YES)
set(docs_footer "")
find_program(NPX_EXECUTABLE npx)
if(NPX_EXECUTABLE)
  set(docs_searchengine NO)
  set(docs_footer "\"${CMAKE_CURRENT_SOURCE_DIR}/footer.html\"")
else()
  message(WARNING "npx not found; using Doxygen's built-in search")
endif()

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in"
  "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile" @ONLY)

add_custom_target(doc ALL
  COMMAND "${DOXYGEN_EXECUTABLE}" "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
  COMMENT "Generating API documentation with Doxygen"
  VERBATIM)

if(NPX_EXECUTABLE)
  add_custom_command(TARGET doc POST_BUILD
    COMMAND "${NPX_EXECUTABLE}" --yes pagefind@1.4.0 --site "${CMAKE_CURRENT_BINARY_DIR}/html"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT "Indexing documentation with Pagefind"
    VERBATIM)
endif()
