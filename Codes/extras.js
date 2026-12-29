const botones = ['btn-regalo1', 'btn-regalo2', 'btn-regalo3', 'btn-regalo4', 'btn-regalo5'];
const extras = ['extras-regalo1', 'extras-regalo2', 'extras-regalo3', 'extras-regalo4', 'extras-regalo5'];

document.addEventListener('DOMContentLoaded', () => {
    botones.forEach((botonId, index) => {
        const boton = document.getElementById(botonId);
        const extra = document.getElementById(extras[index]);

        boton.addEventListener('click', () => {
            const estaAbierto = extra.classList.toggle('activo');
            boton.setAttribute('aria-expanded', estaAbierto);
        });
    })
})

const btn_toggles = ['btn-toggle1', 'btn-toggle2', 'btn-toggle3'];
const img_toggles = ['img-togg1', 'img-togg2', 'img-togg3'];

document.addEventListener('DOMContentLoaded', () => {
    btn_toggles.forEach((botonId, index) => {
        const boton = document.getElementById(botonId);
        const imagen = document.getElementById(img_toggles[index]);

        const originalSrc = imagen.getAttribute('src');
        const altSrc = imagen.dataset.alt;

        boton.addEventListener('click', () => {
            const estaAlternada = imagen.dataset.active === 'true';
            
            imagen.src = estaAlternada ? originalSrc : altSrc;
            imagen.dataset.active = String(!estaAlternada);
            
            boton.setAttribute('aria-expanded', String(!estaAlternada));
        });
    })
})

const btn_special = 'btn-toggle4';
const img_special = 'img_sp4';

document.addEventListener("DOMContentLoaded", () => {
    const boton = document.getElementById(btn_special);
    const imagen = document.getElementById(img_special);

    const originalSrc = imagen.getAttribute('src');
    const altSrc = imagen.dataset.alt;

    boton.addEventListener('click', () => {
        const estaAlternada = imagen.dataset.active === 'true';
        if (estaAlternada) {
            imagen.style.width = '250px';
        }
        else {
            imagen.style.width = '750px';
        }
        imagen.src = estaAlternada ? originalSrc : altSrc;
        imagen.dataset.active = String(!estaAlternada);
    });
});