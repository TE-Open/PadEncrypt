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
			src/main.h
)

set_target_properties(PadEncrypt PROPERTIES PREFIX "")

if(TARGET_WIN)
	target_compile_definitions(PadEncrypt PRIVATE BUILD_DLL)
endif()

install(
	TARGETS PadEncrypt
	FILE_SET HEADERS
)