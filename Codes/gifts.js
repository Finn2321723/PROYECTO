// ==========================================
// UTILIDADES DE TERMINAL (clear, sleep, input)
// ==========================================
const screenEl = document.getElementById("screen");
const inputArea = document.getElementById("input-area");
const promptLabel = document.getElementById("prompt-label");
const userInput = document.getElementById("user-input");

function clear() {
  screenEl.textContent = "";
}

function sleep(ms) {
  return new Promise((resolve) => setTimeout(resolve, ms));
}

function pedirInput(mensaje) {
  return new Promise((resolve) => {
    promptLabel.textContent = mensaje;
    inputArea.style.display = "flex";
    userInput.value = "";
    userInput.focus();

    const onKeyDown = (e) => {
      if (e.key === "Enter") {
        const valor = userInput.value;
        userInput.removeEventListener("keydown", onKeyDown);
        inputArea.style.display = "none";
        resolve(valor);
      }
    };
    userInput.addEventListener("keydown", onKeyDown);
  });
}

// ==========================================
// POSICIONAMIENTO Y FIGURAS ASCII
// ==========================================
function CursorPosition(x, y, columnas, figura) {
  let resultado = "\n".repeat(y);
  const figura_dividida = figura.split("\n");
  const limite = Math.min(columnas + 1, figura_dividida.length);
  for (let i = 0; i < limite; i++) {
    resultado += " ".repeat(x) + figura_dividida[i] + "\n";
  }
  return resultado;
}

function rosa() {
  const tulipan = `
 |\\/\\/|
 |    |
_\\____/
\\\\ ||  _
 \\\\|| //
  \\||//
   ||/
^^^^^^^^
`;
  // tiene 8 filas con 8 columnas
  return tulipan;
}

function corazon() {
  const corazonFig = `
/-\\ /-\\
 \\   /
   v
   `;
  // tiene 3 filas con 7 columnas
  return corazonFig;
}

// ==========================================
// DATOS DE AMOR 2026
// ==========================================
const posicionesCorazonesX = [14, 7, 14, 21, 28, 35, 28, 21, 140, 133, 140, 147, 154, 161, 154, 147];
const posicionesCorazonesY = [3, 9, 15, 21, 15, 9, 3, 9, 3, 9, 15, 21, 15, 9, 3, 9];
// son en total 16 corazones
const posicionTulipanX = 83;
const posicionTulipanY = 9;
const posicionFraseX = 73;
const posicionFraseY = 7;

const frases = [
  "Henos aqui, ha pasado 1 año y poco mas de 1 mes...",
  "Hemos pasado muchas situaciones, felices pero a la vez complicadas...",
  "Pero seguimos aqui, seguimos juntos...",
  "Ha pasado mas de 1 año desde que empezamos nuestra relacion...",
  "Pero ya desde antes nos llevabamos bien...",
  "Nos juntabamos para charlar, hacer travesuras, matar bichos (Genocidio de hormmigas XDDDD)",
  "Pero sobre todo, para apoyarnos, apoyarnos, animarnos en los momentos mas dificiles...",
  "Belén, mi bella belén, fuiste una gran amiga, la mejor amiga que un chico pudo desear",
  "pero ya no somos amigos, ahora somos algo mas, algo que nuestros corazones deseaban con mucho fervor",
  "Somos novios, jovenes llenos de amor por el otro...",
  "Y aunque no sea San Valentin, quiero expresarte todo mi amor el dia de hoy",
  "Porque eres la chica mas importante en mi vida, en mi corazon y todo mi ser",
  "Eres mi pareja, pero aunque hayamos evolucionado nuestra relacion...",
  "Aun sigues siendo mi mejor amiga, mi compañera, mi colega de experimentos",
  "Mi compañeroa de fulvo :3...",
  "Por eso, quiero decirte...",
  "Feliz dia de la amistad Belén ^v^",
  "Feliz dia de nuestra amistad ^U^",
  "Y Feliz San Valentin Belén <3",
  "Feliz San Valentin amada mia ^3^",
  "Feliz dia del amor mi tierna ovejita ^w^"
];
const Amor = "FELIZ SAN VALENTIN BELÉN <3";

async function animacionCorazon() {
  for (let i = 0; i < 10; i++) {
    for (let j = 0; j < 16; j++) {
      screenEl.textContent = CursorPosition(posicionesCorazonesX[j], posicionesCorazonesY[j], 3, corazon());
      await sleep(500);
      clear();
    }
  }
}

async function amor2026() {
  let codigo = 0;
  let aviso = "";
  while (codigo !== 1723) {
    screenEl.textContent = aviso;
    const entrada = await pedirInput("Ingrese el codigo para iniciar (unicamente numeros): ");
    const parsed = parseInt(entrada, 10);
    codigo = Number.isNaN(parsed) ? 0 : parsed;
    if (codigo !== 1723) {
      aviso += "Codigo incorrecto, intente denuevo...\n";
    }
  }

  clear();
  for (const frase of frases) {
    clear();
    screenEl.textContent = "\n".repeat(3) + " ".repeat(2);
    for (const letra of frase) {
      screenEl.textContent += letra;
      await sleep(100);
    }
    await sleep(5000);
  }
  clear();

  await animacionCorazon();
  clear();
  await sleep(500);

  // Dibujar primero la frase y luego el tulipan (restarle al Y del tulipan el Y de la frase)
  const textoFrase = CursorPosition(posicionFraseX, posicionFraseY, 0, Amor);
  const textoTulipan = CursorPosition(posicionTulipanX, posicionTulipanY - posicionFraseY, 8, rosa());
  screenEl.textContent = textoFrase + textoTulipan;
}

// ==========================================
// AUDIO DESDE GITHUB
// ==========================================
function ejecutarCancionPublicaGitHub() {
  const url_cancion = "https://github.com/Finn23217/MscDelta23/raw/refs/heads/main/DELTARUNE.MP3";
  const audio = new Audio(url_cancion);
  audio.play().catch(() => {
    // Si el navegador bloquea el autoplay, se reproduce al primer clic
    document.addEventListener("click", () => audio.play(), { once: true });
  });
}

// ==========================================
// DATOS DE CUMPLEAÑOS 2026
// ==========================================
const frases1 = [
  "19 años no... un largo trayecto",
  "Haz vivido mucho, pasado por mucho...",
  "Pero hoy... este dia... es momento de descansar...",
  "Dejar los lapices, los cuadernos, y reponer fuerzas...",
  "Belén, haz pasado por mucho, y logrado mucho...",
  "En este nuevo año, haz conseguido mucho, completar tu primer ciclo",
  "Quedar en el primer puesto de tu carrera", // lo cual es un gran logro que tiene mucho merito uwu
  "Y aunque en tu segundo ciclo te haya ido mas complicado",
  "Teniendo que hacer frente a profesores complicados, y compañeros que",
  "En ciertos aspectos, no fueron muy... dedicados...",
  "Pero pese a todo eso, lo lograste... lograste seguir adelante...",
  "Y henos aqui... frente a un nuevo mañana por venir",
  "Que quizas la vida sea complicada... y ponga miles y miles de trabas...",
  "Pero ante todo ello... soy testigo... testigo de todo",
  "De todo lo que tuviste que pasar... y como lograste salir adelante"
];

const frases2 = `
He sido testigo de lo capas que eres0
O deberia decir, de tus capacidades, habilidades0
Podria decirse que eres una chica llena de sorpresas0
Eres capas de sobreponerte a las dificultades y salir adelante0
Salir de situaciones que para otros les seria casi imposible0

Ademas de tener una creatividad, que muchos envidiarian0
No exagero cuando lo digo, no cualquiera llega a tener tantas ideas y proyectos en mente0
Dominando tantos lenguajes, conocimientos y temas que enriquezen mas tus historias0

De verdad eres alguien excepcional... aunque tambien... alguien con dificutades0
Realmente, dificultades que no te permiten sacar todo tu potencial0
E de decir, que aunque eres una persona bendecida, tambien tienes trabas que mejorar, pero...
Aun asi, se que vas a mejorar, como lo hiciste este año, y todos estos años que llevo conociendote0
Mejorando emocionalmente, academicamente... y encaminandote hacia un futuro muy brillante0
Sabes porque... porque estas llena de ESPERANZA Y SUEÑOS0
`;

const frases3 = [
  "Por eso, no te rindas, disfruta este dia",
  "Recuerda y valora todo lo vivido",
  "Agradece la oportunidad... y sigue adelante",
  "Porque este mundo aun no a visto todo de lo que es capaz Sara Belén Ore Prieto",
  "Asi que no te rindas Belén... no te rindas... quizas sea complicado",
  "Pero tras la tormenta, siempre viene la calma", // no hablemos de la otra frase :3
  "Y sea cual sea el momento... estaremos aqui para apoyarte",
  "Tu familia, tus amigos, yo... seguiremos aqui para apoyarte, motivarte",
  "Estaremos contigo en la luz y en la oscuridad"
];

const palabra1 = `
                                                                                      ▄▄  ▄
                                                                                     ▀  ▀▀
██████ ██████ ██     ██ ██████   ▄█████ ██  ██ ██▄  ▄██ █████▄ ██     ██████ ▄████▄ ███  ██ ▄████▄ ▄█████
██▄▄   ██▄▄   ██     ██  ▄▄▀▀    ██     ██  ██ ██ ▀▀ ██ ██▄▄█▀ ██     ██▄▄   ██▄▄██ ██ ▀▄██ ██  ██ ▀▀▀▄▄▄
██     ██▄▄▄▄ ██████ ██ ██████   ▀█████ ▀████▀ ██    ██ ██     ██████ ██▄▄▄▄ ██  ██ ██   ██ ▀████▀ █████▀
`;

const palabra2 = `
                         ▄
                        ▀
█████▄ ██████ ██     ██████ ███  ██
██▄▄██ ██▄▄   ██     ██▄▄   ██ ▀▄██
██▄▄█▀ ██▄▄▄▄ ██████ ██▄▄▄▄ ██   ██
`;

function mostrar_texto(texto, columnas = 0) {
  clear();
  screenEl.textContent = CursorPosition(1, 2, columnas, texto);
}

async function cumpleanios2026() {
  let codigo = "";
  while (codigo !== "OUT") {
    codigo = (await pedirInput("Desea reproducir el mensaje? (YES/NO): ")).toUpperCase();
    if (codigo === "NO") {
      screenEl.textContent = "Saliendo del programa...";
      codigo = "OUT";
    } else {
      screenEl.textContent = "Reproduciendo...";
      await sleep(500);
      clear();
      ejecutarCancionPublicaGitHub();
      await sleep(2000);

      for (const frase1 of frases1) {
        let frase2 = "";
        for (const letra of frase1) {
          frase2 += letra;
          mostrar_texto(frase2);
          await sleep(50);
        }
        await sleep(2500);
        clear();
      }

      clear();
      let frase3 = "";
      for (const letra of frases2) {
        if (letra === "0") {
          await sleep(1500);
        } else {
          frase3 += letra;
        }
        const saltos = (frase3.match(/\n/g) || []).length;
        mostrar_texto(frase3, saltos);
        await sleep(50);
      }
      await sleep(2000);

      clear();
      let frase4 = "";
      for (let k = 0; k < frases2.length - 1; k++) {
        if (frases2[k] === "\n") {
          frase4 += frases2[k];
          frase4 += frases2[k + 1];
        }
      }
      frase4 += "\n" + corazon();
      const saltos4 = (frase4.match(/\n/g) || []).length;
      mostrar_texto(frase4, saltos4);
      await sleep(4000);

      clear();
      for (const j of frases3) {
        let frase5 = "";
        for (const letra of j) {
          frase5 += letra;
          mostrar_texto(frase5);
          await sleep(50);
        }
        await sleep(2500);
        clear();
      }

      const texto1 = CursorPosition(20, 1, 5, palabra1);
      const texto2 = CursorPosition(30, 1, 5, palabra2);
      const texto3 = CursorPosition(40, 1, 8, rosa());
      clear();
      screenEl.textContent = texto1 + texto2 + texto3;

      codigo = "OUT";
    }
  }
}

// ==========================================
// PRIMAVERA 2026
// ==========================================
function primavera2026() {
  screenEl.innerHTML = `
          <span class="amarillo">Feliz dia de la primavera &lt;3

                    |\\/\\/|
                    |    |
                    \\____/ </span>
                  <span class="verde"> \\\\ ||  _
                    \\\\|| //
                     \\||//
                      ||/ </span>
  `;
}

// ==========================================
// CIFRADO Y DESCIFRADO RSA
// ==========================================
function gcd(a, b) {
  while (b !== 0) {
    const temp = b;
    b = a % b;
    a = temp;
  }
  return a;
}

function modPow(base, exp, mod) {
  let result = 1n;
  let b = BigInt(base) % BigInt(mod);
  let e = BigInt(exp);
  const m = BigInt(mod);
  while (e > 0n) {
    if (e % 2n === 1n) {
      result = (result * b) % m;
    }
    e = e / 2n;
    b = (b * b) % m;
  }
  return Number(result);
}

function modInverse(a, m) {
  let m0 = m;
  let x0 = 0;
  let x1 = 1;
  let aa = a;
  let mm = m;
  while (aa > 1) {
    const q = Math.floor(aa / mm);
    [aa, mm] = [mm, aa % mm];
    [x0, x1] = [x1 - q * x0, x0];
  }
  if (x1 < 0) x1 += m0;
  return x1;
}

const p = 17;
const q = 23;
const n = p * q;
const euler = (p - 1) * (q - 1);
let d = 0;
for (let i = 2; i < euler - 1; i++) {
  if (gcd(i, euler) === 1) {
    d = i;
    break;
  }
}
const e = modInverse(d, euler);

const letras = {
  1: "A", 2: "B", 3: "C", 4: "D", 5: "E", 6: "F", 7: "G",
  8: "H", 9: "I", 10: "J", 11: "K", 12: "L", 13: "M", 14: "N",
  15: "Ñ", 16: "O", 17: "P", 18: "Q", 19: "R", 20: "S", 21: "T",
  22: "U", 23: "V", 24: "W", 25: "X", 26: "Y", 27: "Z", 28: " "
};

const funciones = {
  PRIMAVERA: primavera2026,   // 153-365-236-225-1-345-249-365-1
  CUMPLEAÑOS: cumpleanios2026, // 58-45-225-153-312-249-1-366-101-126
  AMOR: amor2026              // 1-225-101-365
};

function cifrado_RSA(palabra) {
  const lista_cifrada_numeros = [];
  const claves = Object.keys(letras);
  for (const letra of palabra) {
    let M_clave = 0;
    for (const i of claves) {
      if (letras[i] === letra) {
        M_clave = Number(i);
        break;
      }
    }
    const C_clave = modPow(M_clave, e, n);
    lista_cifrada_numeros.push(C_clave);
  }
  return lista_cifrada_numeros;
}

function descifrado_RSA(lista_cifrada_numeros) {
  let palabra_descifrada = "";
  for (const C_clave_numero of lista_cifrada_numeros) {
    const M_clave_recuperada = modPow(C_clave_numero, d, n);
    palabra_descifrada += letras[M_clave_recuperada] ?? "";
  }
  return palabra_descifrada;
}

function cifrado_a_cadena_numerica(lista_numeros_cifrados) {
  return lista_numeros_cifrados.map(String).join("-");
}

function cadena_numerica_a_cifrado(cadena_numerica_cifrada) {
  return cadena_numerica_cifrada.split("-").map((num) => parseInt(num, 10));
}

async function ejecutar_codigos(texto) {
  for (const key of Object.keys(funciones)) {
    if (texto === key) {
      screenEl.textContent += `${texto}.exe\n`;
      await funciones[key]();
    }
  }
}

async function analizar(codigo) {
  const cod = descifrado_RSA(cadena_numerica_a_cifrado(codigo));
  let existe = false;
  for (const key of Object.keys(funciones)) {
    if (cod === key) {
      screenEl.textContent = "Ejecutando programa...\n";
      await ejecutar_codigos(cod);
      existe = true;
      break;
    }
  }
  if (!existe) {
    screenEl.textContent = "Palabra cifrada:  " + cod;
  }
}

// ==========================================
// INICIO DEL PROGRAMA
// ==========================================
async function main() {
  let mensaje_cifrado = await pedirInput("Ingrese el codigo: ");
  if (mensaje_cifrado === "PRIMAVERA") {
    mensaje_cifrado = "153-365-236-225-1-345-249-365-1";
  } else if (mensaje_cifrado === "CUMPLEAÑOS") {
    mensaje_cifrado = "58-45-225-153-312-249-1-366-101-126";
  } else if (mensaje_cifrado === "AMOR") {
    mensaje_cifrado = "1-225-101-365";
  } else {
    mensaje_cifrado = "0";
  }
  await analizar(mensaje_cifrado);
  await sleep(5000);
  location.reload();

  // Prueba RSA equivalente al final de flores.py (visible en la consola del navegador F12)
  const palabra = "PRIMAVERA".toUpperCase();
  console.log(`Mensaje original: ${palabra}`);
  const palabra_cifrada_numeros = cifrado_a_cadena_numerica(cifrado_RSA(palabra));
  console.log(`Mensaje cifrado (números): ${palabra_cifrada_numeros}`);
  const palabra_descifrada = descifrado_RSA(cadena_numerica_a_cifrado(palabra_cifrada_numeros));
  console.log(`Mensaje descifrado: ${palabra_descifrada}`);
}

main();