make:
	emcc -O2 -Iraylib/include main.c -Lraylib/lib -lraylib -s USE_GLFW=3 -s ASYNCIFY -o index.html \
	--preload-file res \
	-s DISABLE_DEPRECATED_FIND_EVENT_TARGET_BEHAVIOR=1 \
	--shell-file minishell.html

#this DOES NOT WORK unfortunately but it's useful for posterity anyways
startup:
	cd emsdk && ./emsdk activate latest && ./emsdk_env.bat

clean:
	del /Q index.html index.js index.wasm 2>NUL`