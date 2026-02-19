/**
 * Módulo de Kernel que se comunica con el sistema de archivos /proc
 * Guarda un mensaje pasado como parámetro al cargar el módulo
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <asm/uaccess.h>

/* Define el tamaño del buffer */
#define BUFFER_SIZE 128

/* Define el nombre del archivo en /proc/*/
#define PROC_NAME "message"

/* Define el mensaje por defecto */
static char *mensaje = "Mensaje por defecto";

/* Función que recibe el parámetro al cargar el módulo */
module_param(mensaje, charp, 0);

/**
 * Declaración de los prototipos de las funciones
 */
static ssize_t proc_read(struct file *file, char *buf, size_t count, loff_t *pos);

static const struct proc_ops proc_ops = {
	.proc_read = proc_read,
};

/** 
 * Función que se llama al cargar el módulo
 * Se encarga de crear el archivo donde se guarda el mensaje
 * Guarda un mensaje en dmseg después de crear el directorio
 */
static int proc_init(void)
{
	proc_create(PROC_NAME, 0, NULL, &proc_ops);

	printk(KERN_INFO "/proc/%s created\n", PROC_NAME);

	return 0;
}

/**
 * Función que se llama al quitar el módulo
 * Guarda un mensaje en dmseg avisando que se removió el módulo
 */
static void proc_exit(void) {

	remove_proc_entry(PROC_NAME, NULL);

	printk(KERN_INFO "/proc/%s removed\n", PROC_NAME);
}

/**
 * Función que se llama cada que se lee el archivo en /proc/message
 * 
 * Se llama múltiples veces durante la lectura hasta que devuelve 0 (EOF)
 * Una vez termina de leer, escribe el mensaje en el buffer en espacio de 
 * kernel, para luego copiarlo al buffer del usuario.
 * 
 * Finalmente, regresa al sistema el número de bytes leídos.
 */
static ssize_t proc_read(struct file *file, char __user *usr_buf, size_t count, loff_t *pos)
{
	int rv = 0;
	char buffer[BUFFER_SIZE];
	static int completed = 0;

	if(completed) {
		completed = 0;
		return 0;
	}

	completed = 1;

	rv = sprintf(buffer,"%s\n", mensaje);
	
	copy_to_user(usr_buf, buffer, rv);

	return rv;
}

/* Macros para registrar los mensajes de carga y eliminación del módulo en dsmeg */
module_init(proc_init);
module_exit(proc_exit);

/* Licencia y descripción del módulo */
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Mensaje configurable");