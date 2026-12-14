
# PRACTICAS PROGRAMACIÓN DE APLICACIONES GRÁFICAS
## PRACTICA 1 PAG

### Explicación de la práctica 
He implementado el cambio del color con la rueda del ratón, haciendo que cuando se mueva la rueda se vaya sumando un número (en este caso he puesto que de arriba a abajo sea  el mismo para los tres colores y hacia los lados sean números distintos). Esta parte la he implementado en la función de callback scroll_callback. A continuación he añadido en el while del main en el que se gestionan los eventos glClearColor(r,g,b,1) poniendo los colores como constantes globales, y  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT). Por último al final de este while la función para el intercambio de ventanas (glfwSwapBuffers ( window )) para que se muestre el nuevo color pintado y glfwPollEvents (). 

### Respuesta reflexión

Para poder llamar a los métodos de la nueva clase y usarlos como callbacks, primero debemos crear un objeto de nuestra nueva clase. A continuación en la misma clase crearemos una función que, pasandole este objeto, llame a nuestra función nueva de refrescar ventana, usándola así como función puente. El punto está en que esta función puente debe ser estática, así C++ nos permitirá usarla en el registro del callback, quedando así:

*glfwSetWindowRefreshCallback ( window, PAG::Renderer::funcionpuente)*


## PRACTICA 2 PAG

### Explicación de la práctica 
En esta práctica se han realizado 3 cambios

- Primero hemos pasado toda la parte del main.cpp que tuviera que ver con OpenGl a una nueva clase Renderer, con un espacio de nombres propio llamado PAG. Esto nos permitirá poder reutilizar el main y otras clases en caso de que haya algún cambio y ya no se utilice más OpenGl sino otra API. Esto lo haremos siguiendo el patrón Singleton
Este patron nos dice que solo debe de haber una instacia de esa clase. Para ello, la creamos junto con una funcion getInstancia para recuperarla desde cualquier clase donde queramos usar alguna funcion de la clase Renderer. En esta clase haremos las distintas funciones que llamen a OpenGL y serán estas las que se llamen desde el main.


![alt text](diagramas/diagrama-p1.png)


- Ahora descargamos ImGui y hacemos también una clase específica con su propia instancia. Crearemos dos ventanas flotantes, una para cambiar el color del fondo y otra para sacar el texto. Haremos lo mismo que con OpenGl, cualquier funcion de Imgui solo se llamará desde su clase con su instancia única.

![alt text](diagramas/image-1.png)

- Modificaremos los callbacks del main para que en caso de estar haciendo alguna acción tocando las ventanas, no influya en las acciones que hemos programado con OpenGl (por ejemplo, si estamos haciendo click en el fondo, o moviendo la rueda del ratón). En este caso como no tenemos ninguna acción con Imgui, haremos un if que si se hace click en la ventana, salga de la función.
- Para que saque el texto por pantalla en vez de por consola, he creado una función que añade los mensajes a un vector, y en la ventana de los mensajes se irán mostrando con un for. Además he añadido un scroll para que se puedan visualizar los mensajes más antiguos, y un autoscroll para que srgún haya mensajes nuevos se vaya mostrando el más reciente. 



## PRACTICA 3 PAG
En esta práctica se han realizado diversos cambios con respecto a la anterior.

- Primero he creado las funciones necesarias para crear el shader program, y para crear el modelo que se pide, que en este caso es un triángulo. Para ello me he ayudad de las funciones que se me facilitan en el guión.

- A continuación, he hecho la comprobación de errores de las diversas funciones que se llamaban al crear el shader program. He realizado una pequeña modificación, ya que como quería sacar los errores por la ventana de texto creada en la práctica anterior, para que Renderer pueda usar Gui sin que esten enlazadas entre ellas, he hecho que la funcion de crear el shader program sea un bool al que se le pasa una cadena de texto error. De esta manera cuando ocurra algun error, la funcion sustituye la cadena de texto error por el texto del error y devuelve false (para que no siga ejecutando el programa nada), y en el main si la funcion de crear el shader program es false, llama automaticamente a la funcion addMensaje de Gui y le pasa el texto del error para que lo muestre en la ventana.


- Después he sustituido el texto que venía en la funcion con el codigo de los shaders. He pasado el texto a dos archivos que empiezan por pag03, y he hecho que desde renderer con una funcion para leer los archivos pueda utilizar estos códigos. Además, por si cambiase el prefijo de los archivos, se le ha pasado un parámetro a la funcion para que busque los archivos que tengan como inicio específicamentr "pag03". Si el archivo se llamase "pag04-vs.glsl" saltaría un error. Así si alguien lo quiere utilizar solo tiene que cambiar el prefijo con el que tengan sus archivos. 

- Por último he añadido color a los vértices, haciendo que estos se interpolen y salga un degradado. Esto lo hago añadiendo un atributo más al codigo del vertex shader, y un atributo de salida que se pasará al fragment shader, y este sacará en pantalla los colores. En el código del render para hacerlo no entrelazado, he hecho dos vectores distintos y he usado las funciones de cada uno de ellos por separado, sin embargo el entrelazado junto ambos en un mismo vector con altos y desplazamientos, que uso en cada función. 


- Con respecto a la pregunta que se hace, como cada vértice del triángulo tiene una posición asignada, por ejemplo al agrandar la ventana lo que pasa es que los píxeles se estiran, haciendo así que el mismo triángulo se estire a la vez, lo mismo si se hace más pequeña, los pixeles se encogen





## PRACTICAS 4 Y 5

En estas dos prácticas se ha realizado principalmente el movimiento de la cámara. Para empezar quiero explicar las reglas de uso de mi programa:

1. Cargar el shader program y darle a load (en este caso se llama pag03) para cargar el objeto
2. Si se quiere utilizar la camara tanto con los botones como con el raton, se tiene que clickar la casilla de activar la camara, sino no se podrá utilizar
3. Para cada movimiento de cámara, se elige en la lista que hay y se puede llevar a cabo tanto con los botones como con el ratón.

- Lo primero que he hecho ha sido crear la clase ShaderProgram y desacoplar todo lo hecho en la práctica anterior. Además he creado una nueva ventana para que se escriba el nombre del ShaderProgram y este se cree, por tanto ya no se crea solo sino que debes subirlo primero. 

- Después he creado la clase camara. He añadido los parámetros necesarios para esta clase, como la direccion a la que mira la camara, la relación de aspecto... Y los métodos para obtener las matrices de vista y proyeccion. También he añadido el uniform mat4 u_matrizMVP a mi archivo del vertex shader. Todo esto lo uso en el archivo refrescar de la clase Renderer.

- A continuación he hecho la parte de los movimientos. He creado una función para el cambio de cada uno de los movimientos en la clase camara. Después he creado la ventana, en la que primero aparece un check para activar la camara, y solo si se selecciona aparecerán las funcionalidades de cámara, donde puedes elegir el movimiento para hacer, y cada cual tiene botones o barras para que los hagas al nivel que quieras. Cuando se elige un movimiento de cámara los demás quedan bloqueados, es decir solo se puede hacer uno a la vez.

- Por último he implementado los movimientos de camara con el ratón. PAra ello he creado un nuevo callback, que mira si esta el click pulsado o no, y según el movimiento que esté seleccionado y hacia donde muevas el ratón hará una cosa u otra. Por ejemplo en el zoom, si mueves el ratón hacia arriba hace zoom y hacia abajo se aleja, pero hacia los lados por ejemplo no funciona ya que no le añadimos el movimiento en X del ratón, solo modificamos con respecto al movimiento de Y. Aparte he añadido un parámetro de sensibilidad para los cambios de posicion de la X y la Y ya que sino hacía un cambio muy brusco y no queremos eso. 


Aquí muestro un diagrama UML que va enseñando como quedan actualmente las clases y las API utilizadas

![alt text](diagramas/diagrama-p5.png)


## PRACTICA 6

En esta práctica he añadido la gestion de modelos a la interfaz.

Antes de explicar las decisiones que he tomado, voy a explicar como se usa la aplicación.

1. Se escribe en la pestaña del shader program el shader program que vamos a usar, en este caso pag03
2. Se carga el modelo en la pestaña de modelos, debe ser obj o sino no aparecerá para seleccionarlo. 
3. se realizan las tranformaciones del modelo, seleccionando el numero de modelo y aplicandolas en la pestaña de transformaciones


He agregado una carpeta con dos modelos, uno de los que había en la práctica, y uno hecho por mí, para comprobar que funciona con cualquier tipo de modelo.

#### Clase modelo
Lo primero que he hecho ha sido crear la clase modelo. A esta clase le he añadido una funcion loadobject que será la que cargue los obj. En este caso he decidido que no aparezcan los otros archivos con distintas extensiones a obj, igualmente si se quisiera otro tipo de extensión de modelo habría que añadirlo en la parte del codigo del gui, donde creamos la pestaña de crear modelo, añadiendo la extensión que queramos. 


#### Clase renderer

En la clase renderer he borrado toda la parte que dibujaba el triangulo de las practicas anteriores, y en su lugar he añadido un vector con los modelos.
 También he añadido las funciones que se usarán después en la clase gui, para añadir los modelos que se vayan cargando a la interfaz y al vector de modelos que hemos creado, y para poder eliminarlos tanto de la interfaz como del vector

#### Vertex shader y fragment shader

En el vertex shader he añadido un nuevo location para que se pasen las normales, he pasado las matrices de vision, modelado y proyeccion por separado, y he tranfromado las normales a coordenadas de mundo, haciendo la traspuesta de la inversa.
En el fragment shader normalizo las normales, a parte de darle colores a las normales, para que así se visualicen, ya que no tenemos aún los métodos para la iluminación


#### CLase gui

 En la clase gui, lo que he hecho ha sido crear dos nuevas ventanas. 
 La primera es para cargar el modelo. Para que se pueda acceder a nuestro gestor de archivos, he usado imfilebrowser. Aparte en esta ventana cuando cargas un modelo, al lado te saldrá un botón para eliminarlo si quieres, que accederá al metodo de la clase renderer mencionado antes. Además, cuando creamos los modelos, se van creando en posiciones aleatorias, asignandole un numero aleatorio entre -1.5 y 1.5 a la posicion X y Z antes de añadirlo al vector y mostrarlo.
La otra ventana que he creado es para realizarle las tranformaciones al objeto que seleccionemos en un desplegable, pudiendo hacer rotacion traslacion y escalado en cualquiera de los ejes. 



Por último incluyo un diagrama UML de como está el proyecto en la actualidad

![alt text](diagramas/diagrama-p6.png)




## PRACTICA 7


Para esta practica, solo he implementado una clase nueva, y las demás han sido modificadas. He utilizado las propiedades de los materiales y las subrutinas.

Antes de explicar las decisiones que he tomado, voy a explicar como se usa la aplicación.

1. Se escribe en la pestaña del shader program el shader program que vamos a usar, en este caso pag03
2. Se carga el modelo en la pestaña de modelos, debe ser obj o sino no aparecerá para seleccionarlo. 
3. se realizan las tranformaciones del modelo, seleccionando el numero de modelo y aplicandolas en la pestaña de transformaciones
4. Se elige si el objeto quiere ser mostrado en modo alambre o no.
5. En el caso del modo liso, habrá que añadir un material para que se vea bien. Esto lo haremos creando un nuevo material en la ventana de materiales, modificandolo al gusto, y agregando ese material al objeto en la ventana de transformaciones.

#### Clase Material
La clase material es la nueva clase que añadimos. En esta he puesto los atributos del material (color difuso, ambiental, especular y el brillo ), aunque solo vaya a utilizar la difusa, ya que al no tener luces como tal implementadas lo unico que queremos es que se vea un color plano. También he añadido los métodos get y set para cada atributo.

#### Clase Modelo
He adaptado la clase modelo para que cada uno tenga su propio material. En su metodo render he añadido los setuniform que vamos a pasar al shader program con las propiedades del materiales.

#### Clase Shader program 
En shader program he añadido los metodos uniform mencionados anteriormente, para pasar los distintos materiales. Además, también he creado el metodo setsubrutina, que usa dos funciones de opengl, una que me coge el indice de la subrutina que voy a utilizar, y otra que lo envía. Estas subrutinas se usarán más adelante para el tema de cambiar de alambre a color plano.

#### Vertex y fragment shaders
En el vertex y el fragment shader, primero he actualizado los atributos de entrada y salida de esta manera en un struct:

out salidaVS {
    vec3 posicionV;
    vec3 normalV;
    vec2 texCoordV;
} salida;

A continuacion, en el fragment shader he hecho dos subrutinas para elegir el modo de colorear: la primera usa el color para el modo alambre (en color rojo para que se aprecie bien) y la segunda con el material, en modo liso, utilizando el color difuso del material.



#### Clase render
En la clase render solo he actualizado su metodo refrescar, para que si esta en modo alambre lo muestre en modo alambre y le añada el color que hemos definido en el fragment shader, y si es el modo normal que lo muestre plano con el material elegido.7


#### Clase gui
Como ventanas para la clase gui, he decidido hacer 2 ventanas nuevas y modificar una existente. La primera ventana es para marcar si se quieren ver los objeto en modo alambre o no. La siguiente ventana es para ir añadiendo materiales, y poder modificarlos al gusto (en este caso solo el color difuso). La ventana que he modificado ha sido donde anteriormente tenia las transformaciones, a la cual le he añadido un apartado para que puedas añadir un material al objeto.




## PRACTICA 8
En esta practica vamos a añadir los tipos de luces a nuestro codigo. Solo he implementado una clase nueva y las demás han sido modificadas. Además, en general he hecho una modificacion en todas las clases, ya que algunas de ellas no tenian los destructores correspondientes, para así tener una mejor gestión de la memoria.
Antes de explicar las decisiones tomadas, voy a explicar como se usa la aplicacion


1. Se escribe en la pestaña del shader program el shader program que vamos a usar, en este caso pag03
2. Se carga el modelo en la pestaña de modelos, debe ser obj o sino no aparecerá para seleccionarlo. 
3. Se realizan las tranformaciones del modelo, seleccionando el numero de modelo y aplicandolas en la pestaña de transformaciones
4. Se elige si el objeto quiere ser mostrado en modo alambre o no. Si se selecciona el modo alambre, no hará falta hacer más transformaciones, en caso de modo liso, hay que realizar los siguientes pasos
5. Para que se vea bien el objeto, habrá que añadir un material a este. Esto lo haremos creando un nuevo material en la ventana de materiales, modificandolo al gusto, y agregando ese material al objeto en la ventana de transformaciones.
6. En el caso de las luces, se añadirán en la pestaña de luces. Para cada tipo de luz que querramos añadir, seleccionaremos añadir luz, daremos click a la luz que acabamos de crear, y le pondremos el tipo (ambiente, puntual, tipo foco o direccional), y podremos modificar el color, la posicion/direccion en el caso de la direccional y la puntual, y lo grande que es la luz tipo foco, además de lo "difuminada" que esté. Cada luz se puede activar y desactivar


#### Clase Luz
La clase luz es la nueva clase que se ha creado. La he hecho con un enum que indica que luz está escogida, y tiene los atributos de la luz tales como direccion, posicion, las intensidades de la luz...
Como metodos he añadido los getters y setters correspondientes, un switch para cambiar entre tipos de luz, y el metodo aplicar luz para usarlo en el renderer posteriormente

#### Clase Renderer
En la clase Renderer lo primero que hcaemos es añadir un vector de luces. A continuacion, he puesto que desde el principio haya dos luces por defecto (una ambiental y otra puntual, aunque se pueden borrar y desactivar ambas). Como pedía la practica, he hecho una pasada de rendering por cada luz que haya activa, mediante un bool y un bucle for que va pasando por las luces que estan puestas. Hay un detalle en este for ya que si la luz es la primera, hará ``glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);`` mientras que si no, hará ``glBlendFunc(GL_SRC_ALPHA, GL_ONE);``. Esto se hará para que las luces que vengan después de la primera, se mezclen con ella.
Por último selecciona la subrutina de la luz y dibuja los modelos iluminados por la luz.
También he añadido las funcion para borrar una luz.

#### Vertex y Fragment shaders
En el vertex shader he hecho que todos los calculos en coordenadas de mundo pasen a ser calculos en el espacio de vision, multiplicando la matriz de vision por la de modelado.
En el fragment shader simplemente creamos las subrutinas para cada una de las luces.

### Clase gui
En la clase gui se ha creado una ventana para poder añadir las luces y modificarlas en la escena. Además he remodelado todas las ventanas para que aparezcan a la izquierda y derecha de la pantalla cerradas, y que si una se abre no se pise con la siguiente, para no tener ventanas superpuestas.

Ahora adjunto un diagrama UML de como esta mi proyecto actualmente.
![alt text](diagramas/diagrama-p8.png)


## PRACTICA 9
Para esta práctica he implementado las distintas funcionalidades para que los modelos tengan texturas.
Antes de nada voy a explicar el uso de la aplicación.

1. Se escribe en la pestaña del shader program el shader program que vamos a usar, en este caso pag03
2. Se carga el modelo en la pestaña de modelos, debe ser obj o sino no aparecerá para seleccionarlo. 
3. Se realizan las tranformaciones del modelo, seleccionando el numero de modelo y aplicandolas en la pestaña de transformaciones
4. Se elige si el objeto quiere ser mostrado en modo alambre, sólido o textura. Para el modo alambre, todos los pasos habrían terminado aquí.
5. Para que se vea bien el objeto en modo sólido , habrá que añadir un material a este. Esto lo haremos creando un nuevo material en la ventana de materiales, modificandolo al gusto, y agregando ese material al objeto en la ventana de transformaciones. Si es el modo textura, primero habrá que añadir una textura en la pestaña de texturas, y añadir la textura al material cuando estemos modificandolo. Para cada modificación que hagamos en el material habrá que volver a añadirlo al objeto para quee este se actualice
6. En el caso de las luces, se añadirán en la pestaña de luces. Para cada tipo de luz que querramos añadir, seleccionaremos añadir luz, daremos click a la luz que acabamos de crear, y le pondremos el tipo (ambiente, puntual, tipo foco o direccional), y podremos modificar el color, la posicion/direccion en el caso de la direccional y la puntual, y lo grande que es la luz tipo foco, además de lo "difuminada" que esté. Cada luz se puede activar y desactivar, o borrarla.

Puntualizar que se ha añadido lodepng al proyecto para el manejo de las texturas png.


#### CLase texturas
He añadido una clase textura, la cual contiene los constructores y el destructor pertinente, una funcion para darle la vuelta a la textura (ya que en opengl el 0,0 no esta en el mismo lugar que el 0,0 de la textura) y la funcion para activarla, con su glActiveTexture() y su glBindTexture()

#### fragment y vertex shader
En este caso solo he modificado el fragment shader añadiendo una nueva subrutina, la cual nos hace que decidamos entre si queremos un color sólido o queremos añadir la textura. Esto lo manejo en el shaderprogram más tarde con una nueva función a partir de índices

#### Clase ShaderProgram
Para esta clase, he añadido una nueva función setsubroutine que me maneja las dos subrutinas que he creado. Lo hago a partir de un vector, que, dandole un indice a cada una de las funciones de las subrutinas, y un indice a cada subrutina (en este caso al haber 2 serán 0 y 1), crea un vector diciendo que función se usará para cada subrutina dependiendo del nombre que se le pase. Por ejemplo, si la subrutina ``FCalcularColor`` tiene el indice 0 y ``UElegirColor`` tiene el indice 1, y usamos la luzpuntual (pongamos que esta tieen indice 3) y colorsolido (pongamos que este tiene indice 1) nos devolvería un vector [5,1], el 5 en la posicion 0 porque es de esa subrutina y el 1 en la posicion 1 porque pertenece a esa subrutina.

#### Clase Luz
En la clase luz he cambiado el switch para elegir el tipo de luz, ya que antes ese switch llamaba a la subrutina directamente, pero al tener ahora dos, lo que hacemos es coger el nombre de la subrutina de la luz, para pasarla al renderer, y que este mediante el shader program saque el indice y sepa que subrutina tiene que utilizar, mediante la funcion que he explicado antes.


#### CLase Renderer
En el renderer he añadido un vector de texturas igual que como he estado haciendo con las luces y modelos, además de la funcion para borrarlas en caso de que queramos eliminarlas de nuestra apliación. Además, he quitado el bool del modo alambre y he añadido un enum que me diga si es alambre, solido o textura. En la funcion refrescar se maneja cada uno de los casos, cogiendo las subrutinas que correspondan segun el caso y la luz que llegue desde la clase Luz.

#### Clase gui
En gui, hemos quitado la pestaña de activar el modo alambre para que te deje elegir entre los 3 modos que hay. Además hemos añadido al material la opción de enlazarle una textura, y una pestaña para cargar una textura png para poder añadirla a cualquier material.



Adjunto un diagrama UML de como ha quedado finalmente el proyecto:
![alt text](diagramas/diagrama-p9.png)
