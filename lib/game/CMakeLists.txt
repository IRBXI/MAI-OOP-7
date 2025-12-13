project(Game)

set(SOURCES coordinates.cpp coroutine.cpp fighter.hpp game_cycle.hpp logger.cpp map.hpp map.cpp npc.cpp npc.hpp npc_factory.cpp random.cpp)
add_library(game ${SOURCES})

set_target_properties(game PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(game PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
