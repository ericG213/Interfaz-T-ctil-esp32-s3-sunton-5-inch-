# 🖥️ Control de Riego a Distancia — ESP32-S3 Sunton

Interfaz gráfica táctil desarrollada con **PlatformIO + Arduino + LVGL 8.4** para una pantalla ESP32-S3 Sunton de 5 pulgadas con touch capacitivo. Las interfaces fueron diseñadas con **SquareLine Studio** y exportadas a LVGL.

---

## 📷 Fotos del proyecto

![Pantalla - Selección de surco](docs/surco.jpeg)
![Pantalla - Calendario de riego](docs/calendario.jpeg)

---

## 📋 Descripción

El sistema muestra una interfaz de control de riego con dos pantallas principales:

- **Pantalla 1** — Selección de surco a regar con toggles (Switch 1, 2 y 3) que controlan directamente las electroválvulas
- **Pantalla 2** — Calendario mensual con título "Control de riego a distancia"

Cada toggle en pantalla envía una señal digital al PIC16F877 vía GPIO. El PIC16F877 se comunica por RF con otro PIC en campo, el cual activa o desactiva físicamente las electroválvulas de cada surco.

---

## ⚙️ Hardware requerido

| Componente | Descripción |
|---|---|
| ESP32-S3 Sunton 5" | Pantalla RGB con touch capacitivo integrado |
| 3× Electroválvula | Una por surco de riego |
| PIC16F877 | Recibe señales del ESP32 y las transmite por RF |
| Módulo RF | Comunicación inalámbrica entre PICs |
| 3× Electroválvula | Controladas por el PIC receptor en campo |

---

## 🔌 Conexiones de pines — Electroválvulas

| GPIO | Componente | Función |
|---|---|---|
| GPIO 11 | Relay → Electroválvula 1 | Surco 1 (Switch 1 en pantalla) |
| GPIO 12 | Relay → Electroválvula 2 | Surco 2 (Switch 2 en pantalla) |
| GPIO 13 | Relay → Electroválvula 3 | Surco 3 (Switch 3 en pantalla) |

> Los pines se inicializan en LOW al arrancar. Al activar un switch en la pantalla el pin pasa a HIGH, y al desactivarlo vuelve a LOW.

> Los GPIO del ESP32-S3 se conectan al PIC16F877, que se encarga de la comunicación RF con el sistema de control en campo.

> El código del PIC16F877 y del PIC receptor fue desarrollado por otro integrante del equipo y no está incluido en este repositorio.

---

## 🗂️ Estructura del proyecto

```
Pantalla/
├── src/
│   ├── main.cpp                    # Punto de entrada (llama a gui_start())
│   ├── lv_conf.h                   # Configuración de LVGL
│   ├── touch.h                     # Configuración del touch capacitivo
│   ├── gui/
│   │   ├── gui.cpp                 # Inicialización de pantalla, LVGL y GPIOs
│   │   └── gui.h
│   ├── gfx/
│   │   └── LGFX_ESP32S3_RGB_...h   # Configuración de LovyanGFX para la placa
│   ├── ui/                         # Generado por SquareLine Studio
│   │   ├── ui.c / ui.h             # Inicialización de la UI
│   │   ├── ui_events.c / .h        # Eventos de los botones/toggles
│   │   ├── ui_helpers.c / .h       # Funciones auxiliares de LVGL
│   │   └── screens/
│   │       ├── ui_Screen1.c        # Pantalla de selección de surco
│   │       └── ui_Screen2.c        # Pantalla de calendario
│   ├── images/
│   │   ├── ui_img_huerto1_png.c    # Imagen de fondo del huerto (array C)
│   │   └── ui_img_reloj_png.c      # Imagen de fondo del calendario (array C)
│   └── components/
│       └── ui_comp_hook.c          # Hooks de componentes de SquareLine
├── boards/
│   └── sunton_s3.json              # Definición personalizada de la placa
├── lib/
│   └── lvgl-8.4.0/                 # Librería LVGL incluida localmente
├── platformio.ini                  # Configuración del proyecto
└── README.md
```

---

## 🚀 Cómo compilar y flashear

### Requisitos previos

- [VSCode](https://code.visualstudio.com/) con extensión [PlatformIO](https://platformio.org/install/ide?install=vscode)
- Driver USB para la placa Sunton (CH340 o CP2102 según tu modelo)

### Pasos

```bash
# 1. Clonar el repositorio
git clone https://github.com/tu-usuario/tu-repo.git
cd tu-repo

# 2. Abrir en VSCode con PlatformIO
# File → Open Folder → seleccionar la carpeta del proyecto

# 3. Compilar
pio run

# 4. Flashear (ajusta el puerto en platformio.ini si es necesario)
pio run --target upload

# 5. Ver monitor serial
pio device monitor
```

> El puerto está configurado como `COM6` en `platformio.ini`. Cámbialo al que corresponda en tu sistema (`COM3`, `/dev/ttyUSB0`, etc.)

---

## 🛠️ Tecnologías utilizadas

| Herramienta | Versión | Uso |
|---|---|---|
| PlatformIO | - | Entorno de desarrollo |
| Arduino Framework | - | Framework base |
| LVGL | 8.4.0 | Librería de interfaz gráfica |
| LovyanGFX | ^1.1.8 | Driver de pantalla y touch |
| SquareLine Studio | - | Diseño visual de las interfaces |
| Espressif32 | 6.3.1 | Platform de PlatformIO |

---

## 📝 Notas

- Las imágenes de fondo fueron convertidas a arrays de C con la herramienta de LVGL para almacenarse en flash.
- La configuración de pantalla RGB y touch está en `src/gfx/LGFX_ESP32S3_RGB_MakerfabsParallelTFTwithTouch70.h`.
- Los archivos en `src/ui/` fueron generados por SquareLine Studio — no editarlos manualmente.

---

## 📄 Créditos y atribuciones

El archivo `src/gfx/LGFX_ESP32S3_RGB_MakerfabsParallelTFTwithTouch70.h` está basado en el código publicado por **Harald Kreuzer** en:

> https://www.haraldkreuzer.net/en/news/getting-started-sunton-esp32-s3-7-inch-display-lovyangfx-and-lvgl

Se realizaron modificaciones en la asignación de pines para adaptarlo a la pantalla Sunton de 5 pulgadas utilizada en este proyecto.
