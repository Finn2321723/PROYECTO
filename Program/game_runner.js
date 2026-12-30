/**
 * Puente entre el DOM del navegador y el módulo WebAssembly compilado desde C++ (Program/game.js).
 * Toda la lógica del juego, entrada WASD/E, colisión con enlaces y renderizado se ejecuta en C++.
 */
document.addEventListener("DOMContentLoaded", async () => {
    const canvas = document.getElementById("juego-canvas");
    const estadoEl = document.getElementById("juego-estado");
    const enlaceEl = document.getElementById("juego-enlace");
    const posicionEl = document.getElementById("juego-posicion");
    const areaJuego = document.getElementById("area-delimitada-juego");

    if (!canvas || typeof createGameModule !== "function") {
        if (estadoEl) {
            estadoEl.textContent = "ERROR: No se pudo cargar el módulo C++ WebAssembly.";
        }
        return;
    }

    const ctx = canvas.getContext("2d");
    const WIDTH = 320;
    const HEIGHT = 240;
    canvas.width = WIDTH;
    canvas.height = HEIGHT;

    const Module = await createGameModule();
    Module._game_init(WIDTH, HEIGHT);

    const imageData = ctx.createImageData(WIDTH, HEIGHT);
    const KEY_MAP = {
        KeyW: 0,
        KeyA: 1,
        KeyS: 2,
        KeyD: 3,
        KeyE: 4
    };

    const intentarInteractuar = () => {
        const enlaceIdx = Module._game_try_interact();
        if (enlaceIdx >= 0) {
            const nombre = Module.UTF8ToString(Module._game_get_enlace_name(enlaceIdx));
            const url = Module.UTF8ToString(Module._game_get_enlace_url(enlaceIdx));
            if (url === "365_dias_mas_juntos.html" || nombre === "Determinacion") {
                if (window.parent && typeof window.parent.detenerMusica === "function") {
                    window.parent.detenerMusica();
                }
            }
            if (url) {
                window.open(url, "_blank", "noopener,noreferrer");
            }
            if (estadoEl) {
                estadoEl.textContent = `* Enlace "${nombre}" abierto en una nueva pestaña.`;
            }
        } else if (estadoEl) {
            estadoEl.textContent = "* Acércate encima de un enlace y presiona E para abrirlo.";
        }
    };

    const actualizarTecla = (code, pressed) => {
        const keyId = KEY_MAP[code];
        if (keyId !== undefined) {
            Module._game_set_key(keyId, pressed ? 1 : 0);
            const badge = document.querySelector(`[data-key="${code}"]`);
            if (badge) {
                badge.classList.toggle("activa", pressed);
            }
            return true;
        }
        return false;
    };

    window.addEventListener("keydown", (event) => {
        if (event.repeat && event.code === "KeyE") {
            return;
        }
        if (actualizarTecla(event.code, true)) {
            if (["KeyW", "KeyA", "KeyS", "KeyD", "KeyE"].includes(event.code)) {
                event.preventDefault();
            }
            if (event.code === "KeyE") {
                intentarInteractuar();
            }
        }
    });

    window.addEventListener("keyup", (event) => {
        actualizarTecla(event.code, false);
    });

    const soltarTodasLasTeclas = () => {
        Object.keys(KEY_MAP).forEach((code) => actualizarTecla(code, false));
    };

    window.addEventListener("blur", soltarTodasLasTeclas);

    if (areaJuego) {
        areaJuego.addEventListener("click", () => areaJuego.focus());
    }

    // Soporte opcional para botones táctiles/clic en pantalla
    document.querySelectorAll("[data-key]").forEach((btn) => {
        const code = btn.getAttribute("data-key");
        btn.addEventListener("pointerdown", (e) => {
            e.preventDefault();
            actualizarTecla(code, true);
            if (code === "KeyE") {
                intentarInteractuar();
            }
        });
        btn.addEventListener("pointerup", () => actualizarTecla(code, false));
        btn.addEventListener("pointerleave", () => actualizarTecla(code, false));
    });

    if (estadoEl) {
        estadoEl.textContent = "* Muévete con WASD sobre un enlace y pulsa E para abrirlo.";
    }

    let lastTime = performance.now();
    let rafId = null;

    const frameLoop = (now) => {
        if (document.hidden) {
            rafId = null;
            return;
        }

        const dt = Math.min((now - lastTime) / 1000, 0.05);
        lastTime = now;

        Module._game_update(dt);
        Module._game_render();

        const ptr = Module._game_get_buffer();
        const byteLength = WIDTH * HEIGHT * 4;
        const wasmPixels = new Uint8ClampedArray(Module.HEAPU8.buffer, ptr, byteLength);
        imageData.data.set(wasmPixels);
        ctx.putImageData(imageData, 0, 0);

        if (enlaceEl) {
            const activeIdx = Module._game_get_active_enlace_index();
            enlaceEl.textContent = activeIdx >= 0
                ? `${Module.UTF8ToString(Module._game_get_enlace_name(activeIdx))} [E]`
                : "NINGUNO";
        }
        if (posicionEl) {
            posicionEl.textContent = `${Module._game_get_player_x()}, ${Module._game_get_player_y()}`;
        }

        rafId = requestAnimationFrame(frameLoop);
    };

    const pausarJuego = () => {
        if (rafId !== null) {
            cancelAnimationFrame(rafId);
            rafId = null;
        }
        soltarTodasLasTeclas();
    };

    const reanudarJuego = () => {
        if (!document.hidden && rafId === null) {
            lastTime = performance.now();
            rafId = requestAnimationFrame(frameLoop);
        }
    };

    document.addEventListener("visibilitychange", () => {
        if (document.hidden) {
            pausarJuego();
        } else {
            reanudarJuego();
        }
    });

    reanudarJuego();
});
