cmake_minimum_required(VERSION 3.10)
project(NotepadEsay)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Specify the executable
add_executable(NotepadEsay "Notepad - Esay.cpp")

# Set subsystem to Console
set_target_properties(NotepadEsay PROPERTIES LINK_FLAGS "/SUBSYSTEM:CONSOLE")

# Include directories for Windows SDK if needed
# target_include_directories(NotepadEsay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)