#include "types.h"
#include "stat.h"
#include "user.h"

struct memstats {
int allocaciones;
int liberaciones;
int paginas_uso;
int pico_paginas;
};

void prueba1()
{
printf(1, "\n=== PRUEBA 1: Reserva pequena ===\n");

sbrk(4096);

printf(1, "Reservada 1 pagina (4 KB)\n");

}

void prueba2()
{
int i;

printf(1, "\n=== PRUEBA 2: Reserva moderada ===\n");

for(i = 0; i < 20; i++)
    sbrk(4096);

printf(1, "Reservadas 20 paginas (80 KB)\n");

}

void prueba3()
{
int i;

printf(1, "\n=== PRUEBA 3: Caso concreto ===\n");

for(i = 0; i < 100; i++)
    sbrk(4096);

printf(1, "Reservadas 100 paginas (400 KB)\n");

printf(1, "Esta prueba permite observar claramente\n");
printf(1, "el comportamiento del gestor de memoria.\n");

}

void prueba4()
{
int i;

printf(1, "\n=== PRUEBA 4: Prueba masiva ===\n");

for(i = 0; i < 1000; i++)
    sbrk(4096);

printf(1, "Reservadas 1000 paginas (~4 MB)\n");

}

int
main(int argc, char *argv[])
{
struct memstats m;

printf(1, "\n===== TEST DE MEMORIA FIFO =====\n");

prueba1();
prueba2();
prueba3();
prueba4();

memstats(&m);

printf(1,
    "\n[MEM_METRICAS] alloc=%d free=%d uso=%d pico=%d memoria_actual=%dKB pico_memoria=%dKB\n",
    m.allocaciones,
    m.liberaciones,
    m.paginas_uso,
    m.pico_paginas,
    m.paginas_uso * 4,
    m.pico_paginas * 4);

printf(1, "\n===== FIN DE PRUEBAS =====\n");

exit();

}
