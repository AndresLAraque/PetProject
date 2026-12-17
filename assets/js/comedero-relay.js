// Enlace entre el panel del comedero (iframe assets/panel-comedero.html) y el resto de la pagina.
// El panel avisa con postMessage:
//  - comedero-estado -> chip flotante "Comedero en linea"
//  - comedero        -> los animales 3D YA abiertos (ruta Modelos 3D) comen o beben
(function () {
  var chip = document.getElementById('chipComedero'), ultimo = null;
  function pintar() {
    if (!chip) return;
    var vivo = ultimo && ultimo.online && Date.now() - ultimo.t < 10000;
    chip.className = vivo ? 'ok' : (ultimo ? 'mal' : '');
    chip.textContent = !ultimo ? '\ud83d\udc3e Comedero: sin conectar'
      : '\ud83d\udc3e Comedero ' + (vivo ? 'en línea' : 'desconectado') +
        (vivo && ultimo.porciones !== undefined ? ' · ' + ultimo.porciones + ' porciones' : '');
  }
  pintar(); setInterval(pintar, 3000);
  function ocultarEnComedero(clave) { if (chip) chip.hidden = clave === 'comedero'; }
  document.addEventListener('ruta', function (e) { ocultarEnComedero(e.detail); });
  ocultarEnComedero(document.body.dataset.ruta);

  var cargados = function () {
    return Array.prototype.filter.call(document.querySelectorAll('iframe.model-frame'), function (f) {
      return f.getAttribute('src') && /modelos3d\/(perro|gato|loro|hamster|zorro)/.test(f.src);
    });
  };
  addEventListener('message', function (e) {
    var d = e.data;
    if (!d) return;
    if (d.tipo === 'comedero-estado') { ultimo = { online: d.online, porciones: d.porciones, t: Date.now() }; pintar(); return; }
    if (d.tipo !== 'comedero' || !d.accion) return;
    cargados().forEach(function (f) { f.contentWindow && f.contentWindow.postMessage(d, '*'); });
  });
})();
