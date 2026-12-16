
#include <assert.h>
#include <stdio.h>
#include "reactor.h"
// LAS RESPUESTAS DE CAJA NEGRA ESTAN EN EL PDF
int main(void) {


    assert(evaluar_estabilidad_termica(-274) == -1);
    
    assert(evaluar_estabilidad_termica(-273) == 0);
    
    assert(evaluar_estabilidad_termica(14) == 0);

    assert(evaluar_estabilidad_termica(15) == 1);

    assert(evaluar_estabilidad_termica(50) == 1);

    assert(evaluar_estabilidad_termica(95) == 1);

    assert(evaluar_estabilidad_termica(96) == 0);

    printf("Todas las pruebas de caja negra fueron exitosas.\n");

    return 0;
}
