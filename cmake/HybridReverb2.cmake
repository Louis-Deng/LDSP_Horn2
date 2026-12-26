# Consume only the DSP headers and embedded rooms. Never configure the upstream plugin.
set(LDSP_REVERB_REVISION "f98e6a1dd24e5de67ae16693fcc620a48eb8dcb9")
set(HYBRID_REVERB2_SOURCE_DIR "" CACHE PATH "Offline HybridReverb2 checkout at the pinned revision")
if(NOT HYBRID_REVERB2_SOURCE_DIR)
    include(FetchContent)
    FetchContent_Declare(hybridreverb2
        GIT_REPOSITORY https://github.com/Louis-Deng/HybridReverb2.git
        GIT_TAG ${LDSP_REVERB_REVISION}
        GIT_SUBMODULES ""
        SOURCE_SUBDIR _headers_only)
    FetchContent_MakeAvailable(hybridreverb2)
    set(HYBRID_REVERB2_SOURCE_DIR "${hybridreverb2_SOURCE_DIR}")
endif()
add_subdirectory(source/audio-components/ldsp_reverb)
target_link_libraries(LDSP_Horn2 PRIVATE ldsp_reverb)
