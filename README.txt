3DS SCANNER BETA 1.0 - CAMARA EN VIVO

Esta version de codigo agrega vista de video en vivo desde las camaras exteriores
usando CAMU/libctru, basada en el ejemplo oficial camera/video de devkitPro.

Incluye:
- Vista de camara exterior en la pantalla superior.
- Flujo continuo de captura.
- Catalogo local con los 1.452 registros del archivo Scratch original.
- A muestra/oculta la ficha del articulo seleccionado.
- Arriba/abajo recorren el catalogo.
- START sale.

Limitaciones:
- No hace reconocimiento automatico de imagen.
- No guarda fotos ni videos.
- Los precios son los valores de la base original, no precios actuales.
- Usa las dos camaras exteriores en modo estereo; la vista izquierda se muestra
  en pantalla superior. En Old 3DS, la velocidad y estabilidad pueden variar.

IMPORTANTE:
Este ZIP contiene codigo fuente, NO es CIA ni 3DSX compilado.
FBI no instala ZIP ni codigo fuente. Para producir CIA se necesita compilar
con devkitPro/devkitARM + libctru y empaquetar con herramientas de 3DS.

Compilar el homebrew:
- Instalar devkitPro con el componente 3DS.
- Abrir terminal en esta carpeta y ejecutar: make
- El resultado esperado es 3ds_scanner_beta.3dsx
- Para CIA hace falta configurar metadatos y empaquetar el titulo.

Referencias tecnicas:
- Ejemplo oficial de camara/video de devkitPro:
  https://github.com/devkitPro/3ds-examples/tree/master/camera/video
