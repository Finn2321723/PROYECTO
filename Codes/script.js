// Escucha el clic en cualquier botón que tenga el atributo data-target
document.addEventListener("DOMContentLoaded", () => {
    const botonesNavegacion = document.querySelectorAll("button[data-target]");

    botonesNavegacion.forEach((boton) => {
        boton.addEventListener("click", () => {
            const archivoDestino = boton.getAttribute("data-target");
            if (archivoDestino) {
                window.location.href = archivoDestino;
            }
        });
    });
});

//Script para animacion de maquina de escribir y aparicion de imagenes en cola
document.addEventListener("DOMContentLoaded", () => {
  // Seleccionamos textos e imágenes en el orden en que aparecen en el HTML
  const elementos = document.querySelectorAll(".maquina-escribir, .aparecer-cola");
  const cola = [];
  let estaAnimando = false;

  // Animación para textos
  const escribirTexto = (elemento) => {
    return new Promise((resolve) => {
      const textoOriginal = elemento.getAttribute("data-texto");
      const velocidad = parseInt(elemento.getAttribute("data-velocidad")) || 50;
      let indice = 0;

      elemento.textContent = "";
      elemento.classList.add("escribiendo");

      const intervalo = setInterval(() => {
        elemento.textContent += textoOriginal.charAt(indice);
        indice++;

        if (indice >= textoOriginal.length) {
          clearInterval(intervalo);
          elemento.classList.remove("escribiendo");
          elemento.classList.add("terminado");
          resolve();
        }
      }, velocidad);
    });
  };

  // Animación para imágenes
  const mostrarImagen = (elemento) => {
    return new Promise((resolve) => {
      elemento.classList.add("visible");
      // Espera 600ms (lo que dura la transición CSS) antes de dar paso al siguiente texto
      setTimeout(resolve, 600); 
    });
  };

  // Procesador de la cola
  const procesarCola = async () => {
    if (estaAnimando || cola.length === 0) return;

    estaAnimando = true;
    const siguiente = cola.shift();

    if (siguiente.classList.contains("maquina-escribir")) {
      await escribirTexto(siguiente);
    } else if (siguiente.classList.contains("aparecer-cola")) {
      await mostrarImagen(siguiente);
    }

    estaAnimando = false;
    procesarCola();
  };

  // Observador de scroll
  const observador = new IntersectionObserver((entradas, obs) => {
    entradas.forEach((entrada) => {
      if (entrada.isIntersecting) {
        cola.push(entrada.target);
        procesarCola();
        obs.unobserve(entrada.target);
      }
    });
  }, {
    threshold: 0.2
  });

  // Inicialización
  elementos.forEach((el) => {
    if (el.classList.contains("maquina-escribir")) {
      el.setAttribute("data-texto", el.textContent.trim());
      el.textContent = "";
    }
    observador.observe(el);
  });
});