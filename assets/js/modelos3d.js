// Carga los 5 modelos 3D solo cuando se pulsa el boton (cada uno es un iframe pesado con Three.js)
(function () {
  var boton = document.getElementById('showModelsBtn'), escena = document.getElementById('viewerStage');
  if (!boton || !escena) return;
  boton.addEventListener('click', function () {
    var mostrar = !escena.classList.contains('show');
    escena.classList.toggle('show', mostrar);
    boton.setAttribute('aria-expanded', mostrar ? 'true' : 'false');
    boton.innerHTML = '<span aria-hidden="true">\ud83e\uddca</span> ' + (mostrar ? 'Ocultar modelos 3D' : 'Ver modelos 3D');
    if (mostrar) {
      escena.querySelectorAll('iframe[data-src]').forEach(function (f) { if (!f.src) f.src = f.dataset.src; });
      setTimeout(function () { escena.scrollIntoView({ behavior: 'smooth', block: 'nearest' }); }, 60);
    }
  });
})();
