// Enlace con el comedero real: la pagina principal envia {tipo:'comedero', accion:'croquetas'|'agua'}
// y el animal hace lo mismo que al pulsar su boton de comer / beber.
(function () {
  var BOTONES = {
    croquetas: ['#bf', '#comer', '[data-act="eat"]', '[data-m="walk"]'],
    agua:      ['#bw', '#beber', '[data-act="drink"]', '[data-m="sniff"]']
  };
  addEventListener('message', function (e) {
    var d = e.data;
    if (!d || d.tipo !== 'comedero' || !BOTONES[d.accion]) return;
    var lista = BOTONES[d.accion];
    for (var i = 0; i < lista.length; i++) {
      var b = document.querySelector(lista[i]);
      if (b) { b.click(); return; }
    }
  });
})();
