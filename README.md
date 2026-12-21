# Corner Grocer | Frecuencia de compra

**Francis Joseph Anton Giler · CS 210ES · Lenguajes de Programación · Proyecto III**

Corner Grocer quería reorganizar su sección de frutas y verduras. El registro del día indicaba qué producto se había comprado en cada ocasión, pero para saber cuáles se vendían más había que contar los nombres repetidos. Escribí un programa de consola en C++17 que lee ese registro y permite buscar un producto, ver la lista de frecuencias en orden alfabético o mostrar un histograma. Con los datos del proyecto conté 104 compras de 20 productos distintos. Cranberries y Zucchini aparecieron 10 veces cada uno. Si tuviera que decidir qué productos colocar en una zona de fácil acceso, empezaría por esos dos.

## Reflexión

### ¿Qué hice particularmente bien?

Creo que acerté al leer el archivo una sola vez y guardar las cantidades en un `std::map`. Así, si alguien consulta cinco productos seguidos, el programa aprovecha el mismo recuento en las cinco búsquedas. El orden del mapa también me sirvió para mostrar la lista alfabéticamente. Para comprobar que las opciones del menú eran coherentes entre sí, busqué `cranberries`: obtuve 10, vi ese mismo 10 en la lista y conté diez asteriscos en el histograma.

### ¿Qué mejoraría?

El programa espera nombres en inglés de una sola palabra. Si la tienda incorporara «Green Beans», la lectura actual contaría dos productos y el menú rechazaría la búsqueda completa. Cambiaría el formato de entrada a un producto por línea y aplicaría las mismas reglas de validación al archivo y a las consultas. Añadiría una prueba con «Green Beans» y otra con una línea en blanco. Así podría ampliar el catálogo sin alterar los recuentos de los productos actuales.

### ¿Qué reto resolví y qué recursos me llevo?

Una parte que tuve que cuidar fue distinguir entre registrar una compra y consultar un producto que nunca se compró. Al cargar el archivo me interesa crear el contador la primera vez que aparece un nombre. Al buscar «Mango», en cambio, usar `[]` habría añadido una entrada al mapa solo por hacer la pregunta. Resolví la consulta con `find` y la comprobé en dos pasos: primero obtuve cero y después volví a la lista para verificar que seguía teniendo 20 productos. Para futuros proyectos me quedo con esa forma de probar, con la documentación de la biblioteca estándar de C++ y con los scripts pequeños de Python para contrastar resultados.

### ¿Qué habilidades puedo aplicar en otros proyectos?

Aprendí a elegir una estructura de datos según lo que necesita hacer quien usa el programa. También practiqué cómo verificar el resultado con una herramienta independiente. En este proyecto, el script de Python usa `Counter` para calcular las cantidades esperadas y compararlas con lo que imprime el ejecutable de C++. Podría aplicar la misma técnica en un curso de análisis de datos para comprobar un resumen de ventas antes de usarlo en un informe.

### ¿Cómo hice que el programa fuera mantenible, legible y adaptable?

Separé la interacción con el usuario en `main.cpp` y dejé el recuento en la clase `RegistroCompras`. Si quiero cambiar el texto de una opción, sé dónde hacerlo sin tocar la lectura del archivo. Los nombres `cargar`, `frecuencia` y `guardarCopia` describen qué hace cada operación. El menú recibe el registro por referencia constante, de modo que puede consultarlo sin copiarlo ni modificarlo. Además, la lista y el histograma reciben un flujo de salida: si más adelante la tienda necesita un informe en un archivo, puedo reutilizar esas funciones.

## Cómo ejecutarlo y comprobarlo

1. Abre `CornerGrocer.sln` en Visual Studio con la carga de trabajo **Desarrollo para el escritorio con C++**.
2. Selecciona **Release** y **x64**. Pulsa **Ctrl + F5** para compilar e iniciar el programa. El archivo de entrada incluido es `CS210_Project_Three_Input_File.txt`. Al arrancar, el programa guarda el recuento en `frequency.dat`.
3. Para reproducir la prueba de «Mango», elige **1**, escribe `Mango` y después elige **2**. La búsqueda devuelve cero y «Mango» sigue sin aparecer en la lista. Elige **4** para salir.
4. Para ejecutar las pruebas automáticas después de compilar, abre una terminal en la carpeta de la solución y ejecuta `python pruebas/verificar.py`. El script utiliza una carpeta temporal para comprobar las consultas, la lista, el histograma, el respaldo y el manejo de entradas incorrectas.

Las capturas de las tres consultas se encuentran en [capturas](capturas/). La [documentación del proyecto](CS210_Documentacion_Francis_Giler.docx) recoge los resultados de la prueba con los datos de la tienda.
