# Documento Técnico — Servidor

## 1.General

El servidor sigue un modelo cliente-servidor autoritativo. Los clientes solo envían intenciones del jugador (moverse, interactuar, escribir en el chat, donar, etc.) y reciben periódicamente el estado `ServerStatus`. Toda la logica del juego (colisiones, economia, combate, paso del tiempo y guardado) se resuelve del lado del servidor.

El codigo esta dividido en tres capas:

- Red y protocolo (`network/`):maneja conexiones TCP, concurrencia por cliente y serialización binaria `ServerProtocol`.
- Orquestación y persistencia (`game/`, `persistence/`, `config/`): administran multiples partidas simultáneas en hilos separados, lee la configuración y los mapas en `.toml`, y persiste el progreso en disco.
- Dominio de la partida (`player/`, `world/`, `farm/`, `dungeon/`, `town/`, `commerce/`, `community/`, `chests/`, `chat/`):** concentra las reglas del juego repartidas en `managers`.

Al arrancar con `make run-server`, el servidor usa las reglas por defecto y carga las plantillas de `server/config/interiors.toml`. Instancia un único `GameManager` compartido y levanta el `Acceptor` para escuchar conexiones. Al crear cada partida, carga el mapa elegido en el cliente. Para cerrar el servidor, se escribe `q` en la consola. Esto detiene nuevas conexiones y apaga las partidas activas de forma ordenada.

---

## 2.Concurrencia y modelo de red

Para soportar varias partidas en simultáneo y hasta 4 jugadores por partida (las cuales se ven limitadas por las casa que tenga el mapa) sin bloqueos cruzados, la comunicación por red está totalmente separada de la simulación mediante colas.

### Hilos del servidor

- Hilo principal (`main`): lee los `.toml` de configuración, crea `GameManager` y `Acceptor`, y espera `q` para realizar el apagado ordenado.
- `Acceptor` (1 hilo): acepta conexiones TCP entrantes, crea un `ClientHandler` por cada cliente y libera periódicamente los handlers que ya terminaron.
- `ClientHandler` (1 hilo por cliente): atiende al cliente en dos etapas. Primero resuelve de forma sincrona el menú de Qt (listar partidas, validar código, crear, unirse o retomar). Una vez que esta en una partida, se le envía el estado inicial junto con el mapa estático por unica vez (`ConstMapData`), inicia el `ClientSender` y pasa a leer comandos continuamente para encolarlos en `GameManager`.
- `ClientSender` (1 hilo por cliente en partida): se dedica solo a sacar snapshots `ServerStatus` de la cola de salida (`OutQueue`) de ese jugador y mandarlos por el socket.
- `Game` (1 hilo por partida activa): corre el game loop a tasa fija de 30 ticks por segundo (`TICK_MS = 1000 / 30`), procesando la cola de comandos (`CommandQueue`) propia de esa partida.

### Sincronización

- Cada partida esta aislada: tiene su propio hilo, su `CommandQueue` y su mutex interno (`mtx`). Una partida cargada de actividad no frena a las otras.
- `GameManager` usa `lifecycleMtx` para proteger el alta, baja y búsqueda de partidas activas (`GameRegistry`), y `persistenceMtx` para evitar escrituras simultaneas a disco.
- Cuando toca guardar la partida, `Game` arma la foto del estado (`PersistenceDTO`) bajo `mtx`, pero hace la escritura en disco fuera del lock, evitando sacar el acceso a la partida mientras se escribe el archivo.

---

## 3.Estructura de los managers y subsistemas

La arquitectura interna se organiza como un arbol de managers. `GameManager` coordina el servidor a nivel global y cada `Game` conecta los managers que hacen funcionar una partida:

Red (Acceptor / ClientHandler / ClientSender)
 └── GameManager
      ├── PersistenceManager
      └── Game  (1 hilo por partida)
           ├── PlayerManager  (jugadores, ciclo de dia, chat y snapshots)
           ├── WorldManager   (mundo, colisiones y viajes)
           │    ├── FarmManager
           │    │    ├── CropManager        (tierra arada y cultivos)
           │    │    ├── AnimalManager      (movimiento y producción animal)
           │    │    ├── DecorationManager  (decoraciones)
           │    │    └── ChestManager       (cofres)
           │    ├── DungeonManager          (10 pisos, mineria, combate y trampas)
           │    └── TownMap e InteriorRooms (pueblo, casas, tiendas y Centro Comunitario)
           ├── CommerceManager              (precios, catalogo diario y compraventa)
           └── CommunityCenter y Rewards    (bundles, recompensas y fin de partida)

### Que resuelve cada subsistema

- Orquestación y carga (`GameManager`, `Game`, `GameLoader`)
`GameManager` es el punto de entrada desde la red: crea, reanuda, une o lista partidas, enruta comandos a la partida correspondiente y frena el hilo de un `Game` cuando se desconecta su ultimo jugador. Al cargar un mapa `.toml`, `GameLoader` valida que la ruta esté dentro de `maps/predefined` o `maps/custom` (de esta forma evitamos accesos fuera del directorio) y `MapConverter` separa la lógica del mundo (`WorldSetup`) de las capas visuales fijas (`ConstMapData`). Tambien, cada partida guarda una semilla propia (`worldSeed`) para que la generación aleatoria de animales, cultivos y pisos de la mina sea consistente.

- Jugadores, ciclo de día y chat (`PlayerManager`)
Junta todo lo relacionado con los jugadores en partes especificas:
* `PlayerRoster` y `Player`:** maneja ingresos, reconexiones, inventario (9 slots, stacks de hasta 50), oro, estado vital (`PlayerVitals`: vida, energía, inmunidad despues de recibir daño, penalizaciones por baja vida y energia, y bonus de combate) y acciones en curso (`PlayerActivity`: cooldown de herramientas, sueño o desmayo).
* `DayCycle`: maneja el reloj del dia (`06:00` a `02:00`) sobre una duracion real configurable. Si un jugador se queda sin vida o energia, o llega a las `02:00`, se desmaya (pierde oro y se despierta en su casa con mitad de vida y energia). En multijugador, el dia termina cuando se termina el tiempo o cuando todos los conectados están durmiendo/desmayados y confirmaron (`DayOk`, pudiendo cancelar con `DayCancel` si el dia todavia sigue activo).
* `CommandRouter` y `PlayerUpdates`: despachan los comandos que llegan de la queue y avanzan el movimiento paso a paso validando colisiones contra `WorldManager`.
* `PlayerChat` y `PlayerStatus`: `PlayerChat` unifica el chat global, mensajes individuales (`@personaje`), regalos entre jugadores (`PlayerGifts`) y comandos con `/` (`ChatCommandParser`). `PlayerStatus` arma y publica el `ServerStatus` individual de cada jugador en su `OutQueue`.

-Juego (`WorldManager`)
Es la fachada del mundo. Usa un sistema comun (`Placement`) para que cultivos, animales, muebles, cofres y entidades nunca se superpongan ni invadan zonas no transitables. Delega en:
* `FarmManager`: maneja la granja, los items en el suelo (`GroundItems`) y cuatro sub-managers: `CropManager` (arado, expiracion de tierra vacia, riego, crecimiento por tiempo y cosecha con calidad), `AnimalManager` (vacas y gallinas con movimiento autonomo que esquiva jugadores, obstaculos, y producción), `DecorationManager` y `ChestManager`.
* `DungeonManager`: maneja los 10 niveles de la mina (`DungeonRooms`), mineria (`DungeonMining`), cofres de mina y combate (`DungeonCombat`: enemigos, proyectiles y trampas). Cuando todos los jugadores salen de la mina y alguien vuelve a entrar, se regeneran enemigos y trampas y se mezcla el orden de los pisos. Los minerales rotos se eliminan recien después de publicar el `ServerStatus` (`afterStatusPublished`), para que sdl llegue a mostrar como se rompe el mineral.
* `TownMap` e `InteriorRooms`: el pueblo conecta la granja con la mina y con los edificios. `InteriorRooms` administra las casas de los jugadores (camas y puntos de aparicion), los locales con comerciantes y el Centro Comunitario.
* `WorldTravel`: centraliza puertas, portales entre zonas, entrada y salida de minas y teletransportes por cheats.

- Economia y progreso (`CommerceManager`, `CommunityCenter`)
* `CommerceManager`: maneja precios de mercado (`MarketPrices`), catalogo de cada comerciante (`MerchantCatalog`, incluyendo la rotación diaria de 7 decoraciones de Robin mas el cofre permanente) y las operaciones de compra y venta por chat.
* `CommunityCenter` y `CommunityRewards`: sigue el avance de los 5 bundles (Cultivos, Metales, Animales, Combate). Las recompensas (semillas, oro, animales en la granja compensados en oro si no hay lugar, bonus de combate y descuento en el mercado al dia siguiente) se guardan en colas pendientes por jugador para no perderse si el inventario esta lleno o si algun jugador esta desconectado. Al completar los 5 bundles, la partida termina (`gameCompleted = true`) y no se puede jugar mas.

- Persistencia (`PersistenceManager`)


---

## 4. Flujos principales mediante los managers

## 4.1 Ingreso, carga y salida de una partida

ClientHandler → GameManager → PersistenceManager / GameLoader → Game → PlayerManager ↔ WorldManager

1. En el menu, `ClientHandler` recibe `CreateGame`, `JoinGame` o `ResumeGame` y se lo pasa a `GameManager`.
2. Si la partida no está corriendo en memoria, `GameManager` consulta a `PersistenceManager` (si ya existía en disco), prepara el mapa con `GameLoader` e instancia `Game`.
3. `Game` delega el alta o reingreso en `PlayerManager`, que le pide a `WorldManager` la posición inicial (`spawnFor`) y los datos de la zona donde arranca ese jugador.
4. `GameManager` registra la partida o el nuevo jugador en `PersistenceManager`, arranca el hilo `Game` si todavía no estaba corriendo y devuelve la sesión a `ClientHandler`.
5. `ClientHandler` manda el `ServerStatus` inicial y el mapa estático (`ConstMapData`), inicia `ClientSender` y entra en el loop de partida.
6. Al desconectarse un jugador, `ClientHandler` manda un `DisconnectDTO` a `GameManager`. `Game` procesa antes cualquier comando que hubiera quedado en cola, desconecta al jugador en `PlayerManager` y, si ya no queda nadie conectado, `GameManager` detiene el hilo de esa partida.

---

## 4.2 Un tick del game loop

Cada 33 ms (`TICK_MS`), el hilo de `Game` mide con `GameClock` el tiempo real transcurrido y ejecuta el tick siempre en el mismo orden:

1. PlayerManager   → Actualiza cooldowns de herramientas activas
2. PlayerManager   → Vacia CommandQueue y despacha comandos pendientes
3. PlayerManager   → Avanza jugadores validando cada paso contra WorldManager
4. WorldManager    → Simula granja (cultivos/animales), mina (enemigos/trampas) y agarra items del piso
5. CommunityCenter → Mira progreso de combate, entrega recompensas pendientes y chequea fin de juego
6. PlayerManager   → Avanza el reloj del día (si termina, dispara el cierre de día y arma el snapshot)
7. Game            → Si hay un snapshot pendiente, lo guarda en disco afuera del mutex
8. PlayerManager   → Arma un ServerStatus por jugador (consultando su zona a WorldManager) y lo encola en OutQueue
   WorldManager    → Limpia minerales rotos ya informados en ese tick

Este orden asegura que cada `ServerStatus` mandado a los clientes sea coherente: ya refleja todos los comandos recibidos, el movimiento validado, los cambios del mundo y el progreso del Centro Comunitario de ese instante.

---

## 4.3 Interacciones en el mundo, chat y servicios

Todos los comandos en partida entran por `PlayerManager` y pasan por `CommandRouter`, que los reparte según el tipo de acción:

PlayerManager (CommandRouter)
 ├── Movimiento / selección de slot  → actualiza directamente el estado del Player
 ├── Confirmar o cancelar sueño      → DayCycle
 ├── Interact / cofres               → WorldManager
 │    ├── 1. ¿Hay puerta, portal o entrada de mina? → WorldTravel
 │    └── 2. Uso de ítem según zona actual:
 │         ├── Granja   → FarmManager (cultivos, animales, decoraciones, cofres)
 │         ├── Mina     → DungeonManager (minería, espada/combate, cofres)
 │         └── Interior → InteriorRooms (camas, cofres, decoraciones)
 └── Chat / donaciones               → PlayerChat
      ├── Comerciantes               → CommerceManager
      ├── Bundles y donaciones       → CommunityChat → CommunityCenter
      ├── Comandos /cheat            → CheatChat → WorldManager / PlayerManager
      └── Mensajes globales, @privados y /gift → jugadores conectados

- Orden de prioridad en `Interact`: antes de ir al mundo, `PlayerChat` se fija si el jugador esta interactuando con un comerciante cercano (`CommerceManager`). Si no es así, `WorldManager` prueba primero si está sobre un portal o puerta (`WorldTravel`), y recién después aplica la herramienta, semilla, arma o interacción de cofre en su zona.
- Vuelta hacia el jugador: cuando `FarmManager`, `DungeonManager`, `CommerceManager` o `CommunityRewards` necesitan modificar al jugador (cobrar oro, agregar o quitar ítems, aplicar daño, moverlo de zona o acostarlo), nunca tocan `Player` directamente; le piden el cambio a `PlayerManager::apply` mediante una acción tipada (`PlayerAction`).

---

### 4.4 Cierre de dia y guardado en disco

Game → PlayerManager (DayCycle) → WorldManager + CommerceManager → Game (snapshot) → GameManager → PersistenceManager

1. En cada tick, `Game` consulta a `PlayerManager::advanceDay`. Cuando se hacen las `02:00` o todos los jugadores conectados durmieron/se desmayaron y confirmaron con `DayOk`, `DayCycle` despierta a todos, los reubica en su casa y reinicia el reloj.
2. `Game` llama a `WorldManager::finishDay`: `FarmManager` avanza el tiempo restante del día para cultivos y animales, y `WorldTravel` limpia los retornos pendientes de la mina.
3. `Game` llama a `CommerceManager::finishDay`, que rota el catalogo diario de robin y activa si hay los descuentos programados del mercado.
4. Se incrementa `currentDay` y se hace el `PersistenceDTO` (juntando jugadores, mundo/cofres y progreso del Centro Comunitario) bajo `mtx`.
5. Afuera del mtx, `Game` invoca el callback de guardado hacia `GameManager` y `PersistenceManager`.
6. `PersistenceManager` escribe `saves/<id>.toml` y actualiza `saves/index.toml` usando escritura atómica: primero graba un archivo temporal `.tmp` y luego hace `rename` sobre el archivo definitivo.

El mismo guardado se ejecuta de forma automatica cuando se completan los 5 bundles del Centro Comunitario, asegurando que la victoria quede persistida aunque los jugadores cierren enseguida.

---

## 5. Decisiones clave de diseño

- Desacoplamiento mediante interfaces (puertos): `PlayerManager` no depende de `WorldManager` de forma directa, sino de cuatro interfaces pequeñas (`MovementRules`, `ZoneDataSource`, `PlayerInteractions` y `PlayerSpawnSource`) que `WorldManager` implementa. Lo mismo se aplico en el chat con `MerchantChatService`, `CommunityChatService` y `CheatChatService`. Esto evita dependencias circulares.
- Estado del jugador encapsulado (`PlayerSnapshot` y `PlayerAction`): el resto de los managers solo recibe lecturas inmutables del jugador (`PlayerSnapshot`) y pide modificaciones vía `PlayerAction`. Así todas las reglas de inventario, energia, vida y ubicación quedan centralizadas en `PlayerManager`.
- Actualizaciones consistentes (*prepare-and-commit*): operaciones sensibles como inicializar la granja, regenerar la mina, pasar de día o actualizar el índice de partidas arman primero el estado nuevo en copias temporales y solo lo reemplazan si todas las validaciones pasan, evitando estados rotos a mitad de camino.

