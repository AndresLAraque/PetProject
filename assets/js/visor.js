// Museo 3D y Juegos 3D: un solo iframe que cambia de modelo/juego
(function () {
  function enlazar(selector, attr, frameId, titleId) {
    var botones = document.querySelectorAll(selector), frame = document.getElementById(frameId);
    var titulo = document.getElementById(titleId);
    if (!botones.length || !frame) return;
    botones.forEach(function (b) {
      b.addEventListener('click', function () {
        botones.forEach(function (x) { x.classList.remove('active'); });
        b.classList.add('active');
        if (titulo) titulo.textContent = b.textContent.trim();
        frame.src = b.getAttribute(attr);
        frame.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
      });
    });
  }
  enlazar('.museum-btn:not(.game-btn)', 'data-museum-src', 'museumFrame', 'museumModelTitle');
  enlazar('.game-btn', 'data-game-src', 'gameFrame', 'gameTitle');
})();
