// Router por hash, sin servidor: index.html#/academia muestra solo la ruta "academia".
// Funciona abriendo el archivo con doble clic y en Vercel sin reglas extra.
(function () {
  var rutas = document.querySelectorAll('.ruta'), enlaces = document.querySelectorAll('[data-nav]');
  function actual() {
    var c = location.hash.replace(/^#\/?/, '').split('?')[0].replace(/\/$/, '');
    return c || 'inicio';
  }
  function ir() {
    var clave = actual(), activa = null;
    rutas.forEach(function (r) { var on = r.dataset.ruta === clave; r.hidden = !on; if (on) activa = r; });
    if (!activa) { clave = 'inicio'; activa = rutas[0]; activa.hidden = false; }
    enlaces.forEach(function (a) {
      if (a.dataset.nav === clave) a.setAttribute('aria-current', 'page'); else a.removeAttribute('aria-current');
    });
    document.title = clave === 'inicio' ? activa.dataset.titulo : activa.dataset.titulo + ' | IA LAB';
    document.body.dataset.ruta = clave;
    // iframes pesados: se cargan la primera vez que se visita su ruta
    activa.querySelectorAll('iframe[data-ruta-src]').forEach(function (f) {
      if (!f.getAttribute('src')) f.src = f.dataset.rutaSrc;
    });
    window.scrollTo(0, 0);
    document.dispatchEvent(new CustomEvent('ruta', { detail: clave }));
  }
  addEventListener('hashchange', ir);
  ir();
})();
