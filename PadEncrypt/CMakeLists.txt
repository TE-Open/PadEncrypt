cmake_minimum_required(VERSION 4.0)
project(PadEncrypt LANGUAGES C)

add_library(PadEncrypt SHARED)

target_compile_features(PadEncrypt PRIVATE c_std_17)

target_sources(PadEncrypt
	PRIVATE
		src/padEncrypt.c

	PUBLIC
		FILE_SET HEADERS
		FILES
			src/padEncrypt.h
)

set_target_properties(PadEncrypt PROPERTIES PREFIX "")

if(WIN32)
	target_sources(PadEncrypt PRIVATE src/padEncrypt.def)
elseif(UNIX)
	target_link_options(PadEncrypt PRIVATE "LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/src/padEncrypt.map")
	set_target_properties(PadEncrypt PROPERTIES LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/padEncrypt.map")
endif()

target_link_options(PadEncrypt PRIVATE $<$<CONFIG:Release>:-s>)

install(
	TARGETS PadEncrypt
	FILE_SET HEADERS
)