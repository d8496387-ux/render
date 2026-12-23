# Render

Render es un mod experimental de rendimiento para Geometry Dash **2.2091** en Windows y Android, basado en **Geode 6.0.0**.

## Estado actual

La primera implementación mide los intervalos del planificador de Cocos durante una partida. Cuando el promedio supera el presupuesto del FPS objetivo, puede omitir `GameObject::playShineEffect` para reducir brillos. Recupera los brillos tras varias muestras estables.

Esta optimización es experimental. Los intervalos del planificador son una aproximación y todavía no hay pruebas de mejora de FPS ni de compatibilidad en dispositivos. No se modifican deliberadamente la física ni las colisiones. Es necesario comprobar que el efecto omitido no afecte señales visuales importantes en cada nivel.

En los ajustes de Geode se puede desactivar la reducción de brillos, cambiar el FPS objetivo y activar el diagnóstico en el registro.

## Compilación

Instala Git, CMake 3.29 o posterior, un compilador C++ compatible con Geode y el SDK y CLI de Geode. Configura `GEODE_SDK` con la ruta del SDK. Para Windows ejecuta `geode build` desde la raíz del proyecto.

Para Android instala también el NDK y configura `ANDROID_NDK_ROOT`. Ejecuta `geode build -p android64` o `geode build -p android32`.

La guía oficial explica la preparación del entorno y la instalación de paquetes [Geode](https://docs.geode-sdk.org/getting-started/create-mod/).

## GitHub Actions

El flujo **Build Render** compila Windows de 64 bits y Android de 64 y 32 bits. Cada plataforma genera su propio artefacto si la compilación termina correctamente. También ejecuta pruebas de la lógica independiente. Consulta la pestaña Actions para ver el resultado de cada ejecución.

## Pruebas locales de la lógica

```sh
cmake -S . -B build-core -DRENDER_CORE_ONLY=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

## Organización

- `include/render/metrics.hpp` guarda intervalos recientes.
- `include/render/policy.hpp` decide cuándo reducir brillos.
- `src/main.cpp` integra el monitor y el efecto con Geode.
- `tests/metrics.cpp` comprueba las estadísticas y la política.

## Próximos pasos

1. Resolver cualquier error de compilación y probar la carga en cada plataforma.
2. Comparar tiempos de cuadro y calidad visual con el mod activado y desactivado en los mismos niveles.
3. Medir temperatura y consumo en móviles.
4. Añadir optimizaciones solo después de identificar cuellos de botella medibles.
