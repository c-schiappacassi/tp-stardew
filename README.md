# Stardew Valley - Taller de Programación - Cátedra Veiga

### Integrantes
| Nombre y apellido     | Legajo |
| :---                  | :---   |
| Agustin De Carlo      | 113744 |
| Carolina Pizzul       | 113244 |
| Ciro Schiappacassi    | 113440 |
| Luisana Agrenci       | 111801 |


# Tecnologías y librerías del TP

-El cliente, el servidor y el editor de mapas están hechos en C++20.

## Juego e interfaces

- SDL2 y SDL2pp manejan los gráficos 2D, el teclado y el mouse durante la partida.
- SDL2_image carga los sprites y SDL2_mixer reproduce el audio. La compilación del cliente también incluye SDL2_ttf para soporte de fuentes.
- Qt 6 Widgets se usa para los menús del cliente, la selección de personajes y el editor de mapas.

## Herramientas de desarrollo

- CMake configura la compilación y Make ofrece comandos para compilar, ejecutar y probar el proyecto.
- GoogleTest se usa para escribir las pruebas y CTest para ejecutarlas.
- pre-commit ejecuta clang-format, cpplint y cppcheck para verificar el formato y la calidad del código.

## Licencia de SOCKET:

-Para este TP se utilizo la implementacion de "https://github.com/eldipa/hands-on-sockets-in-cpp" provista por la catedra para el socket

## Licencia de THREAD Y QUEUE

-Para este Tp se utilizo la implementacion de "https://github.com/eldipa/hands-on-threads/tree/master/libs" provista por la catedra para el THREAD Y QUEUE

## Licencia de SONIDOS:
- https://sounds.spriters-resource.com/pc_computer/stardewvalley/
  
## Licencia de SPRITES:
- https://www.spriters-resource.com/pc_computer/stardewvalley/
- https://github.com/Huu-Yuu/StardewValley-Assets
