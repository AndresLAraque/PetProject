// Pestanas Perros / Gatos
(function () {
  var botones = document.querySelectorAll('.tab-btn'), paneles = document.querySelectorAll('.pet-group');
  botones.forEach(function (b) {
    b.addEventListener('click', function () {
      botones.forEach(function (x) { x.classList.remove('active'); x.setAttribute('aria-selected', 'false'); });
      paneles.forEach(function (p) { p.classList.remove('active'); });
      b.classList.add('active'); b.setAttribute('aria-selected', 'true');
      document.getElementById(b.dataset.target).classList.add('active');
    });
  });
})();
