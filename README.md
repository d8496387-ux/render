# Render

Mod experimental de Geometry Dash **2.2091** para Windows y Android, basado en **Geode 6.0.0**.

## Renderizado

La opción **Render con culling** activa una pasada propia para lotes de sprites de la capa normal del nivel. Después de que Cocos actualiza sus vértices, Render conserva los quads que intersectan la pantalla y su margen, mantiene su orden y los envía mediante un atlas temporal. Los quads externos se omiten durante ese dibujo.

Los objetos del juego conservan sus propiedades de visibilidad y opacidad. La pasada evita capas de shaders, cámaras o rejillas propias, geometría con profundidad, lotes demasiado grandes y transformaciones inválidas. Cuando no puede aplicar el método, usa el dibujo original. El resto de la escena continúa usando Cocos.

La función está desactivada inicialmente porque aún requiere pruebas visuales y de rendimiento en dispositivos reales. Actívala desde los ajustes del mod en Geode. El margen predeterminado es de 64 puntos de Cocos. Un margen menor recorta antes, con mayor riesgo de cortes si la cámara usa transformaciones especiales.

La compactación añade trabajo de CPU y una subida de vértices. Puede resultar más lenta en algunos niveles. No hay una mejora de FPS demostrada. La opción **Reducir brillos** es una función experimental independiente y puede desactivarse para medir solo el culling.

## Medición

Activa **Diagnostico en registro** para registrar intervalos del planificador y los lotes compactados, junto con los quads enviados y omitidos. Los intervalos son una aproximación al ritmo del juego.

Compara el mismo nivel, posición, resolución y límite de FPS con el culling desactivado y activado. Repite varias veces en Windows y Android. Revisa los bordes de pantalla, zoom, giros, portales, objetos móviles y niveles con shaders. Si aparecen cortes o baja el rendimiento, desactiva la opción y conserva el registro.

## Compilar

Instala Git, CMake 3.29 o posterior, un compilador C++ compatible con Geode y el SDK y CLI de Geode. Configura `GEODE_SDK` con la ruta del SDK. Desde la raíz ejecuta `geode build`.

Para Android instala también el NDK y configura `ANDROID_NDK_ROOT`. Ejecuta `geode build -p android64` o `geode build -p android32`.

Consulta la [guía oficial de Geode](https://docs.geode-sdk.org/getting-started/create-mod/).

## GitHub Actions

El flujo **Build Render** está configurado para Windows de 64 bits y Android de 64 y 32 bits. Los artefactos aparecen en la ejecución correspondiente si la compilación termina correctamente.

## Pruebas de la lógica independiente

```sh
cmake -S . -B build-core -DRENDER_CORE_ONLY=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

## Archivos

- `src/renderer.cpp` integra la pasada de lotes con Cocos.
- `include/render/culling.hpp` calcula límites conservadores.
- `src/main.cpp` mide intervalos y controla el ajuste de brillos.
- `tests/metrics.cpp` prueba las estadísticas, la política y los límites.

La integración necesita validación de compilación, carga y rendimiento en cada plataforma antes de distribuirse.
