# Render

Mod experimental de rendimiento para Geometry Dash en Windows y Android, basado en Geode.

## Estado

La primera versión mide intervalos entre actualizaciones del juego y calcula estadísticas. Incluye una política adaptable independiente para evaluar futuros ajustes visuales. Todavía no modifica efectos ni garantiza mejoras de FPS.

## Compilar

Instala Git, CMake 3.29 o posterior, un compilador C++ compatible con Geode y el SDK y CLI de Geode. Configura `GEODE_SDK` con la ruta del SDK. Consulta la guía oficial https://docs.geode-sdk.org/getting-started/create-mod/

En Windows, ejecuta `geode build` desde la raíz. Para Android instala también el NDK, configura `ANDROID_NDK_ROOT` y sigue la guía oficial. El comando es `geode build -p android64`.

Ajusta las versiones de Geode y Geometry Dash en `mod.json` a tu SDK y juego antes de distribuir. La compatibilidad aún no se ha probado en dispositivos.

## Desarrollo

La lógica de estadísticas está en `include/render/metrics.hpp`. La política experimental está en `include/render/policy.hpp`. El adaptador de Geode está en `src/main.cpp`.

Prueba la lógica independiente con un compilador C++17: `c++ -std=c++17 -Iinclude tests/metrics.cpp -o metrics-test` y después ejecuta `./metrics-test`.

## Hoja de ruta

1. Verificar compilación y carga en Windows y Android.
2. Medir tiempos de cuadro reales y comparar niveles con y sin el mod.
3. Identificar efectos puramente visuales costosos y añadir opciones reversibles.
4. Evaluar calidad visual, temperatura y consumo en móviles.

Render debe preservar la física, las colisiones y la sincronización del juego.
