@echo off
setlocal
call C:\emsdk\emsdk_env.bat
call em++ -std=c++17 -O2 --no-entry ^
  main.cpp Game.cpp Sprite.cpp Enlace.cpp Renderer.cpp ^
  -s WASM=1 ^
  -s SINGLE_FILE=1 ^
  -s MODULARIZE=1 ^
  -s EXPORT_NAME="createGameModule" ^
  -s EXPORTED_FUNCTIONS="['_game_init','_game_set_key','_game_update','_game_render','_game_try_interact','_game_get_active_enlace_index','_game_get_enlace_name','_game_get_enlace_url','_game_get_buffer','_game_get_width','_game_get_height','_game_get_interaction_count','_game_get_player_x','_game_get_player_y']" ^
  -s EXPORTED_RUNTIME_METHODS="['HEAPU8','UTF8ToString']" ^
  -o game.js
if %errorlevel% neq 0 exit /b %errorlevel%
echo Compilacion WebAssembly completada: Program\game.js
