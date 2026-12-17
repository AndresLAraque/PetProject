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
  var barra = document.getElementById('efectoComedero');
  function mostrar(texto, flash) {
    if (!barra) return;
    barra.textContent = texto;
    if (flash) { barra.classList.remove('flash'); void barra.offsetWidth; barra.classList.add('flash'); }
  }
  var hora = function () { return new Date().toLocaleTimeString('es', { hour12: false }); };
  var ultimaAccion = '';
  function pintarBarra() {
    if (!barra) return;
    var vivo = ultimo && ultimo.online && Date.now() - ultimo.t < 10000;
    barra.classList.toggle('ok', !!vivo); barra.classList.toggle('mal', !vivo && !!ultimo);
    if (!ultimo) return;
    if (!vivo) { barra.textContent = '\ud83d\udc3e Comedero desconectado'; return; }
    if (!ultimaAccion) barra.textContent = '\ud83d\udc3e Comedero en línea · ' + ultimo.porciones + ' porciones servidas';
  }
  pintar(); setInterval(function () { pintar(); pintarBarra(); }, 3000);
  function ocultarEnComedero(clave) { if (chip) chip.hidden = clave === 'modelos-3d'; }
  document.addEventListener('ruta', function (e) { ocultarEnComedero(e.detail); });
  ocultarEnComedero(document.body.dataset.ruta);

  // Animales 3D (ruta Modelos 3D): si la ruta esta abierta, se cargan solos y comen o beben.
  // Si estas en otra ruta, la ultima accion se guarda 20 s y se reproduce al entrar a Modelos 3D.
  var pendiente = null;
  function marcos() {
    return Array.prototype.filter.call(document.querySelectorAll('iframe.model-frame'),
      function (f) { return /modelos3d\/(perro|gato|loro|hamster|zorro)/.test(f.dataset.src || f.src || ''); });
  }
  function enviar(f, d) {
    var mandar = function () { setTimeout(function () { f.contentWindow && f.contentWindow.postMessage(d, '*'); }, 1500); };
    if (f.dataset.cargado === '1') f.contentWindow.postMessage(d, '*');
    else f.addEventListener('load', function () { f.dataset.cargado = '1'; mandar(); }, { once: true });
  }
  marcos().forEach(function (f) { f.addEventListener('load', function () { f.dataset.cargado = '1'; }); });
  function animar(d) {
    var boton = document.getElementById('showModelsBtn'), escena = document.getElementById('viewerStage');
    if (boton && escena && !escena.classList.contains('show')) boton.click();   // abre y carga los modelos
    marcos().forEach(function (f) { if (!f.getAttribute('src') && f.dataset.src) f.src = f.dataset.src; enviar(f, d); });
  }
  document.addEventListener('ruta', function (e) {
    if (e.detail === 'modelos-3d' && pendiente && Date.now() - pendiente.t < 20000) { var d = pendiente.d; pendiente = null; animar(d); }
  });
  addEventListener('message', function (e) {
    var d = e.data;
    if (!d) return;
    if (d.tipo === 'comedero-estado') { ultimo = { online: d.online, porciones: d.porciones, t: Date.now() }; pintar(); pintarBarra(); return; }
    if (d.tipo !== 'comedero' || !d.accion) return;
    ultimaAccion = d.accion;
    mostrar((d.accion === 'agua' ? '\ud83d\udca7 Agua servida' : '\ud83c\udf56 Croquetas servidas') + ' · ' + hora() + ' · los animales reaccionan', true);
    if (barra) { barra.classList.add('ok'); barra.classList.remove('mal'); }
    if (document.body.dataset.ruta === 'modelos-3d') animar(d);
    else pendiente = { d: d, t: Date.now() };
  });
})();
