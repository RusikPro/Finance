# C++ Components CMakeLists.txt

# Order Book
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/orderbook/standard.cpp")
    add_executable(orderbook_standard
        orderbook/standard.cpp
    )
    target_include_directories(orderbook_standard PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/common
    )
endif()

# Add other C++ components here as they are created
# Example:
# add_executable(hft_component
#     hft/component.cpp
# )
# target_include_directories(hft_component PRIVATE
#     ${CMAKE_CURRENT_SOURCE_DIR}/common
# )
