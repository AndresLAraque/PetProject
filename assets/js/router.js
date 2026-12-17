// Router por hash, sin servidor: index.html#/academia muestra solo la ruta "academia".
// Funciona abriendo el archivo con doble clic y en Vercel sin reglas extra.
(function () {
  var rutas = document.querySelectorAll('.ruta'), enlaces = document.querySelectorAll('[data-nav]');
  // "#/comedero" no es una pagina aparte: abre Modelos 3D y baja al panel del comedero.
  var ALIAS = { comedero: { ruta: 'modelos-3d', ancla: 'seccionComedero' } };
  function actual() {
    var c = location.hash.replace(/^#\/?/, '').split('?')[0].replace(/\/$/, '');
    return c || 'inicio';
  }
  function ir() {
    var pedida = actual(), alias = ALIAS[pedida], clave = alias ? alias.ruta : pedida, activa = null;
    rutas.forEach(function (r) { var on = r.dataset.ruta === clave; r.hidden = !on; if (on) activa = r; });
    if (!activa) { pedida = clave = 'inicio'; alias = null; activa = rutas[0]; activa.hidden = false; }
    enlaces.forEach(function (a) {
      if (a.dataset.nav === pedida) a.setAttribute('aria-current', 'page'); else a.removeAttribute('aria-current');
    });
    document.title = pedida === 'inicio' ? activa.dataset.titulo : (alias ? 'Comedero' : activa.dataset.titulo) + ' | IA LAB';
    document.body.dataset.ruta = clave;
    // iframes pesados: se cargan la primera vez que se visita su ruta
    activa.querySelectorAll('iframe[data-ruta-src]').forEach(function (f) {
      if (!f.getAttribute('src')) f.src = f.dataset.rutaSrc;
    });
    var ancla = alias && document.getElementById(alias.ancla);
    if (ancla) { if (ancla.tagName === 'DETAILS') ancla.open = true; ancla.scrollIntoView(); } else window.scrollTo(0, 0);
    document.dispatchEvent(new CustomEvent('ruta', { detail: clave }));
  }
  addEventListener('hashchange', ir);
  ir();
})();
