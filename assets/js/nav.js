// Menu movil
(function () {
  var t = document.getElementById('menuToggle'), n = document.getElementById('navLinks');
  if (!t || !n) return;
  t.addEventListener('click', function () {
    var abierto = n.classList.toggle('open');
    t.setAttribute('aria-expanded', abierto ? 'true' : 'false');
  });
  n.addEventListener('click', function (e) {   // cerrar el menu al elegir una ruta (movil)
    if (e.target.closest('a')) { n.classList.remove('open'); t.setAttribute('aria-expanded', 'false'); }
  });
})();
