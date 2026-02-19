# Módulo Kernel: Mensaje configurable en /proc

### Equipo 03:

1. Ledesma Cuevas Eduardo
2. Méndez Camacho Monserrat

## Descripción

Módulo que crea /proc/message y devuelve un mensaje de texto que se fija con un parámetro de módulo.

## Hacer uso del módulo

### Compilar el módulo

Para compilar el módulo, se hace uso del archivo Makefile incluido. Para compilarlo, ejectuar el siguiente comando en la terminal:
```
make
```

### Cargarlo y configurar los parámetros
Para cargar el módulo y configurarlo se hace uso del siguiente comando:
```
sudo insmod mensaje.ko
```
Para agregar un mensaje como parámetro al módulo, se debe con el siguiente comando, poniendo el mensaje entre comillas dobles, envuelto por comillas simples:
```
sudo insmod mensaje.ko ''"<mensaje>"'
```

### Recuperar el mensaje
Para recuperar el mensaje pasado como parámetro al cargar el módulo, ejecutar el siguiente comando en la terminal:
```
cat /proc/message
```
Si no se cargó ningún mensaje, la salida del archivo será
```
Mensaje por defecto
```
### Remover el módulo
Para remover el módulo, se debe ejecutar el siguiente comando en la terminal:
```
sudo rmmod mensaje.ko
```