// Enlace con el comedero real: la pagina principal envia {tipo:'comedero', accion:'croquetas'|'agua'}
// y el animal hace lo mismo que al pulsar su boton de comer / beber.
// El comedero real repone la comida, asi que antes de cada accion se "rellenan los platos" del modelo
// (si no, el animal se niega a comer cuando su plato virtual queda vacio, p. ej. el loro tras 4 porciones).
// Si el animal sigue ocupado con la accion anterior, se reintenta hasta 10 veces (cada 1,2 s).
(function () {
  var BOTONES = {
    croquetas: ['#bf', '#comer', '[data-act="eat"]', '[data-m="walk"]'],
    agua:      ['#bw', '#beber', '[data-act="drink"]', '[data-m="sniff"]']
  };
  function buscar(lista) {
    for (var i = 0; i < lista.length; i++) {
      var b = document.querySelector(lista[i]);
      if (b) return b;
    }
    return null;
  }
  function rellenar() {
    var botones = document.querySelectorAll('button, [role="button"]');
    for (var i = 0; i < botones.length; i++) {
      if (/rellenar/i.test(botones[i].id + ' ' + botones[i].textContent) && !botones[i].disabled) { botones[i].click(); return; }
    }
  }
  function intentar(accion, veces) {
    var b = buscar(BOTONES[accion]);
    if (!b) return;
    if (b.disabled && veces > 0) { setTimeout(function () { intentar(accion, veces - 1); }, 1200); return; }
    rellenar();
    b.click();
  }
  addEventListener('message', function (e) {
    var d = e.data;
    if (!d || d.tipo !== 'comedero' || !BOTONES[d.accion]) return;
    intentar(d.accion, 10);
  });
})();
