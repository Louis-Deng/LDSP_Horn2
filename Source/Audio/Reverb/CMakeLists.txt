# Consume HybridReverb2's DSP headers without configuring its plugin targets.
set(hr_source "${HYBRID_REVERB2_SOURCE_DIR}/Source")
# ConvolutionManager indexes the complete five-room BinaryData bank.
juce_add_binary_data(ldsp_room_data SOURCES
    "${hr_source}/IR/aula.wav"
    "${hr_source}/IR/lecture.wav"
    "${hr_source}/IR/meeting.wav"
    "${hr_source}/IR/office.wav"
    "${hr_source}/IR/stair.wav")
set_target_properties(ldsp_room_data PROPERTIES POSITION_INDEPENDENT_CODE ON)
add_library(ldsp_reverb INTERFACE)
target_include_directories(ldsp_reverb INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(ldsp_reverb SYSTEM INTERFACE "${hr_source}")
target_link_libraries(ldsp_reverb INTERFACE ldsp_room_data)
