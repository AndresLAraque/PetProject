// Asistentes 3D flotantes: se crean y se cargan cuando la pagina ya termino y el navegador esta libre.
// No se cargan con "ahorro de datos" ni en pantallas muy pequenas.
(function () {
  var datos = navigator.connection && navigator.connection.saveData;
  if (datos || innerWidth < 520) return;
  var HECHOS = [
    'Los Golden Retriever fueron criados para recuperar presas en agua, por eso muchos aman nadar.',
    'El olfato de un Beagle es tan potente que se usa en tareas de detección y rastreo.',
    'Los gatos siameses son famosos por \u201cconversar\u201d con maullidos para comunicarse con las personas.',
    'El Maine Coon es uno de los gatos domésticos más grandes y suele tener un carácter muy amigable.',
    'La IA aprende con datos y ejemplos: por eso necesita información de buena calidad para responder mejor.',
    'Un buen prompt es claro: dice el contexto, la tarea y el formato de respuesta que esperas.',
    'La IA puede equivocarse con mucha seguridad; por eso siempre conviene verificar con otras fuentes.',
    'Los perros Labrador suelen ser grandes compañeros de asistencia por su temperamento y capacidad de aprendizaje.'
  ];
  function montar() {
    var cont = document.createElement('div');
    cont.innerHTML =
      '<div class="assistant-widget left" id="assistantWidgetLeft"><div class="assistant-figure" title="Gatito asistente">' +
      '<iframe id="assistantFrameLeft" title="Asistente 3D Gatito" src="assets/modelos3d/gatito-asistente-v2.html"></iframe></div></div>' +
      '<button class="assistant-reopen left" id="assistantReopenLeft" type="button">\ud83d\udc31 Mostrar gatito</button>' +
      '<div class="assistant-widget" id="assistantWidget" aria-live="polite"><div class="assistant-bubble" id="assistantBubble">' +
      '<span class="label">Dato curioso</span><p id="assistantFact">Hola, soy Chad. Haz clic en "Otro dato" para conocer curiosidades sobre IA y mascotas.</p>' +
      '<div class="bubble-actions"><button class="assistant-mini-btn" id="assistantNext" type="button">Otro dato</button>' +
      '<button class="assistant-close" id="assistantClose" type="button" aria-label="Ocultar asistente">\u2715</button></div></div>' +
      '<div class="assistant-figure" id="assistantFigure" title="Haz clic para ver otro dato curioso">' +
      '<iframe id="assistantFrame" title="Asistente 3D Chad" src="assets/modelos3d/asistente-3d.html"></iframe></div></div>' +
      '<button class="assistant-reopen" id="assistantReopen" type="button">\ud83e\udd16 Mostrar asistente</button>';
    while (cont.firstChild) document.body.appendChild(cont.firstChild);
    var $ = function (id) { return document.getElementById(id); };
    var hecho = -1, timer = null;
    function dato(azar) {
      var n = azar ? Math.floor(Math.random() * HECHOS.length) : (hecho + 1) % HECHOS.length;
      if (n === hecho) n = (n + 1) % HECHOS.length;
      hecho = n; $('assistantFact').textContent = HECHOS[n];
    }
    function iniciar() { clearInterval(timer); timer = setInterval(function () { if ($('assistantWidget').style.display !== 'none') dato(false); }, 10000); }
    function reiniciar() { dato(true); iniciar(); }
    $('assistantNext').addEventListener('click', reiniciar);
    $('assistantFigure').addEventListener('click', reiniciar);
    $('assistantClose').addEventListener('click', function () { $('assistantWidget').style.display = 'none'; $('assistantReopen').classList.add('show'); clearInterval(timer); });
    $('assistantReopen').addEventListener('click', function () { $('assistantWidget').style.display = 'flex'; $('assistantReopen').classList.remove('show'); reiniciar(); });
    $('assistantWidgetLeft').addEventListener('dblclick', function () { $('assistantWidgetLeft').style.display = 'none'; $('assistantReopenLeft').classList.add('show'); });
    $('assistantReopenLeft').addEventListener('click', function () { $('assistantWidgetLeft').style.display = 'flex'; $('assistantReopenLeft').classList.remove('show'); });
    reiniciar();
  }
  // Solo en inicio, academia y petworld; se montan la primera vez que se entra a una de esas rutas.
  var CON = { inicio: 1, academia: 1, petworld: 1 }, montado = false;
  function alCambiarRuta(clave) {
    document.body.classList.toggle('sin-asistentes', !CON[clave]);
    if (CON[clave] && !montado) {
      montado = true;
      (window.requestIdleCallback || function (f) { setTimeout(f, 1500); })(montar, { timeout: 4000 });
    }
  }
  document.addEventListener('ruta', function (e) { alCambiarRuta(e.detail); });
  alCambiarRuta(document.body.dataset.ruta || 'inicio');
})();
