cmake_minimum_required(VERSION 3.30)

include(cmake/import-std/enable_import_std.cmake)
include(cmake/import-std.cmake)

enable_experimental_std()
project("os-tools"
		VERSION 0.0.10
		DESCRIPTION "Os tools library"
		LANGUAGES CXX
)

string(COMPARE EQUAL "${CMAKE_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}" is_top_level_project)

option(OS_TOOLS_BUILD_TESTS "Build os-tools tests" OFF)
option(OS_TOOLS_BUILD_EXAMPLES "Build os-tools examples" OFF)
option(OS_TOOLS_INSTALL "Generate target for installing os-tools" is_top_level_project)

set(OS_TOOLS_MAJOR_VERSION ${PROJECT_VERSION_MAJOR})
set(OS_TOOLS_MINOR_VERSION ${PROJECT_VERSION_MINOR})
set(OS_TOOLS_PATCH_VERSION ${PROJECT_VERSION_PATCH})
set(OS_TOOLS_VERSION ${PROJECT_VERSION})

include(GNUInstallDirs)

set(INSTALL_OS_TOOLS_LIB_DIR "${CMAKE_INSTALL_LIBDIR}" CACHE PATH "Installation directory for libraries")
set(INSTALL_OS_TOOLS_BIN_DIR "${CMAKE_INSTALL_BINDIR}" CACHE PATH "Installation directory for executables")
set(INSTALL_OS_TOOLS_INCLUDE_DIR "${CMAKE_INSTALL_INCLUDEDIR}" CACHE PATH "Installation directory for header files")
set(DEF_INSTALL_OS_TOOLS_CMAKE_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/os-tools")
set(INSTALL_OS_TOOLS_CMAKE_DIR "${DEF_INSTALL_OS_TOOLS_CMAKE_DIR}" CACHE PATH "Installation directory for cmake files")


add_library(${PROJECT_NAME})
add_library(os-tools::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

set(cxx_sources
	"os-tools/argv_parser.cpp"

	"os-tools/winapi/aliases.cpp"
	"os-tools/winapi/handle.cpp"
	"os-tools/winapi/mapping.cpp"
	"os-tools/winapi/exec/thread.cpp"
	"os-tools/winapi/exec/process.cpp"
	"os-tools/winapi/exec/dll.cpp"
	"os-tools/winapi/exec/process_ctors.cpp"
	"os-tools/winapi/exec/process_subcalls.cpp"
	"os-tools/winapi/sync/mutex.cpp"
	"os-tools/winapi/sync/condition_variable.cpp"
	"os-tools/winapi/ipc/pipe.cpp"
	"os-tools/winapi/ipc/signal.cpp"
	"os-tools/winapi/ipc/event.cpp"
	"os-tools/winapi/ipc/shared_memory.cpp"
	"os-tools/winapi/net/aliases.cpp"
	"os-tools/winapi/net/socket.cpp"
	"os-tools/winapi/numa/nodes.cpp"
	"os-tools/winapi/user/aliases.cpp"

	"os-tools/linapi/aliases.cpp"
	"os-tools/linapi/handle.cpp"
	"os-tools/linapi/mapping.cpp"
	"os-tools/linapi/exec/thread.cpp"
	"os-tools/linapi/exec/process.cpp"
	"os-tools/linapi/exec/process_ctors.cpp"
	"os-tools/linapi/exec/process_subcalls.cpp"
	"os-tools/linapi/sync/mutex.cpp"
	"os-tools/linapi/sync/condition_variable.cpp"
	"os-tools/linapi/ipc/pipe.cpp"
	"os-tools/linapi/ipc/signal.cpp"
	"os-tools/linapi/ipc/event.cpp"
	"os-tools/linapi/ipc/shared_memory.cpp"
	"os-tools/linapi/net/aliases.cpp"
	"os-tools/linapi/net/socket.cpp"
	"os-tools/linapi/user/user.cpp"
)
set(cxx_private_headers
	"os-tools/winapi/deps.hpp"
)
set(cxx_headers
	"os-tools/os_macro.hpp"
)
set(cxx_modules
	"os-tools/argv_parser.ixx"
	"os-tools/utils.ixx"
	"os-tools/os.ixx"

	"os-tools/winapi.ixx"
	"os-tools/winapi/aliases.ixx"
	"os-tools/winapi/handle.ixx"
	"os-tools/winapi/mapping.ixx"
	"os-tools/winapi/exec/thread.ixx"
	"os-tools/winapi/exec/process.ixx"
	"os-tools/winapi/exec/dll.ixx"
	"os-tools/winapi/sync/semaphore.ixx"
	"os-tools/winapi/sync/mutex.ixx"
	"os-tools/winapi/sync/condition_variable.ixx"
	"os-tools/winapi/ipc/pipe.ixx"
	"os-tools/winapi/ipc/signal.ixx"
	"os-tools/winapi/ipc/event.ixx"
	"os-tools/winapi/ipc/shared_memory.ixx"
	"os-tools/winapi/net/aliases.ixx"
	"os-tools/winapi/net/socket.ixx"
	"os-tools/winapi/numa/nodes.ixx"
	"os-tools/winapi/user/aliases.ixx"

	"os-tools/linapi.ixx"
	"os-tools/linapi/aliases.ixx"
	"os-tools/linapi/handle.ixx"
	"os-tools/linapi/mapping.ixx"
	"os-tools/linapi/exec/thread.ixx"
	"os-tools/linapi/exec/process.ixx"
	"os-tools/linapi/sync/mutex.ixx"
	"os-tools/linapi/sync/condition_variable.ixx"
	"os-tools/linapi/ipc/pipe.ixx"
	"os-tools/linapi/ipc/signal.ixx"
	"os-tools/linapi/ipc/event.ixx"
	"os-tools/linapi/ipc/shared_memory.ixx"
	"os-tools/linapi/net/aliases.ixx"
	"os-tools/linapi/net/socket.ixx"
	"os-tools/linapi/user/user.ixx"
)

target_sources(${PROJECT_NAME} PRIVATE ${cxx_sources})
target_sources(${PROJECT_NAME} PRIVATE FILE_SET os_tools_private_headers TYPE HEADERS FILES ${cxx_private_headers})
target_sources(${PROJECT_NAME} PUBLIC FILE_SET os_tools_headers TYPE HEADERS FILES ${cxx_headers})
target_sources(${PROJECT_NAME} PUBLIC FILE_SET os_tools_modules TYPE CXX_MODULES FILES ${cxx_modules})
target_include_directories(${PROJECT_NAME} PUBLIC
	$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/os-tools>
	$<INSTALL_INTERFACE:${INSTALL_OS_TOOLS_INCLUDE_DIR}>
)
if(WIN32)
	target_link_libraries(${PROJECT_NAME} PUBLIC wsock32 ws2_32)
endif()

source_group("Sources (private)" FILES ${cxx_sources})
source_group("Headers (private)" FILES ${cxx_private_headers})
source_group("Interfaces" FILES ${cxx_modules})
source_group("Headers" FILES ${cxx_headers})

set_target_properties(${PROJECT_NAME} PROPERTIES
	SOVERSION ${PROJECT_VERSION_MAJOR}
	VERSION ${PROJECT_VERSION}
)
enable_cxx_modules(${PROJECT_NAME} STANDARD 23 STD_MODULE ON)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

if (OS_TOOLS_BUILD_TESTS)
	enable_testing()
	add_subdirectory(tests)
endif()
if (OS_TOOLS_BUILD_EXAMPLES)
	add_subdirectory(examples)
endif()

include(CMakePackageConfigHelpers)

if (OS_TOOLS_INSTALL AND NOT CMAKE_SKIP_INSTALL_RULES)
	configure_package_config_file(cmake/os-tools-config.cmake.in
		"${CMAKE_CURRENT_BINARY_DIR}${CMAKE_FILES_DIRECTORY}/os-tools-config.cmake"
		INSTALL_DESTINATION "${INSTALL_OS_TOOLS_CMAKE_DIR}")
	write_basic_package_version_file(
		"${CMAKE_CURRENT_BINARY_DIR}/os-tools-config-version.cmake"
		COMPATIBILITY SameMinorVersion)

	install(TARGETS ${PROJECT_NAME}
		EXPORT os_tools_targets
		RUNTIME DESTINATION "${INSTALL_OS_TOOLS_BIN_DIR}" COMPONENT bin
		ARCHIVE DESTINATION "${INSTALL_OS_TOOLS_LIB_DIR}" COMPONENT lib
		LIBRARY DESTINATION "${INSTALL_OS_TOOLS_LIB_DIR}" COMPONENT lib
		FILE_SET os_tools_modules DESTINATION "${INSTALL_OS_TOOLS_INCLUDE_DIR}" COMPONENT lib
		FILE_SET os_tools_headers DESTINATION "${INSTALL_OS_TOOLS_INCLUDE_DIR}" COMPONENT lib
	)
	set(targets_file "os-tools-targets.cmake")
	install(EXPORT os_tools_targets
		COMPONENT dev
		FILE "${targets_file}"
		DESTINATION "${INSTALL_OS_TOOLS_CMAKE_DIR}"
		NAMESPACE os-tools::
	)
	install(FILES
		"cmake/import-std/enable_import_std.cmake"
		"cmake/import-std.cmake"
		"${CMAKE_CURRENT_BINARY_DIR}${CMAKE_FILES_DIRECTORY}/os-tools-config.cmake"
		"${CMAKE_CURRENT_BINARY_DIR}/os-tools-config-version.cmake"
		COMPONENT dev
		DESTINATION "${INSTALL_OS_TOOLS_CMAKE_DIR}"
	)
endif()
