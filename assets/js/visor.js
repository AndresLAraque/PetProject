// Museo 3D y Juegos 3D: un solo iframe que cambia de modelo/juego
(function () {
  function enlazar(selector, attr, frameId, titleId, cargarYa) {
    var botones = document.querySelectorAll(selector), frame = document.getElementById(frameId);
    var titulo = document.getElementById(titleId);
    if (!botones.length || !frame) return;
    botones.forEach(function (b) {
      b.addEventListener('click', function () {
        botones.forEach(function (x) { x.classList.remove('active'); });
        b.classList.add('active');
        if (titulo) titulo.textContent = b.textContent.trim();
        var src = b.getAttribute(attr);
        frame.dataset.src = src;
        if (cargarYa || !frame.classList.contains('hidden')) {
          frame.classList.remove('hidden'); frame.src = src;
          var caja = document.getElementById('gameLaunchBox'); if (caja) caja.classList.add('hidden');
        }
        frame.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
      });
    });
  }
  enlazar('.museum-btn:not(.game-btn)', 'data-museum-src', 'museumFrame', 'museumModelTitle', true);
  enlazar('.game-btn', 'data-game-src', 'gameFrame', 'gameTitle', false);
  var jugar = document.getElementById('gameLaunch'), juego = document.getElementById('gameFrame');
  if (jugar && juego) jugar.addEventListener('click', function () {
    juego.classList.remove('hidden'); juego.src = juego.dataset.src;
    document.getElementById('gameLaunchBox').classList.add('hidden');
  });
})();
