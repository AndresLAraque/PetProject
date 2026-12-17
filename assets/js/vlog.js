// Vlog: menu de paneles (las imagenes de los paneles ocultos no se descargan)
(function () {
  var botones = document.querySelectorAll('.vlog-menu-btn');
  botones.forEach(function (b) {
    b.addEventListener('click', function () {
      botones.forEach(function (x) { x.classList.remove('active'); });
      document.querySelectorAll('.vlog-panel').forEach(function (p) { p.classList.remove('active'); });
      b.classList.add('active');
      document.getElementById(b.dataset.panel).classList.add('active');
    });
  });
})();
