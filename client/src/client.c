#include "client.h"

int main(void)
{
	/*---------------------------------------------------PARTE 2-------------------------------------------------------------*/

	int conexion;
	char *ip;
	char *puerto;
	char *valor;

	t_log *logger;
	t_config *config;

	/* ---------------- LOGGING ---------------- */

	logger = iniciar_logger();
	log_info(logger, "Soy un Log");

	// Usando el logger creado previamente
	// Escribi: "Hola! Soy un log"

	/* ---------------- ARCHIVOS DE CONFIGURACION ---------------- */

	config = iniciar_config();

	if (config == NULL)
	{
		// ¡No se pudo crear el config!
		// Terminemos el programa
		abort();
	}

	valor = config_get_string_value(config, "CLAVE");
	puerto = config_get_string_value(config, "PUERTO");
	ip = config_get_string_value(config, "IP");

	// Usando el config creado previamente, leemos los valores del config y los
	// dejamos en las variables 'ip', 'puerto' y 'valor'

	// Loggeamos el valor de config
	log_info(logger, valor);

	/* ---------------- LEER DE CONSOLA ---------------- */

	// leer_consola(logger);

	/*---------------------------------------------------PARTE 3-------------------------------------------------------------*/

	// ADVERTENCIA: Antes de continuar, tenemos que asegurarnos que el servidor esté corriendo para poder conectarnos a él

	// Creamos una conexión hacia el servidor
	conexion = crear_conexion(ip, puerto);
	// devuelve el socket

	// Enviamos al servidor el valor de CLAVE como mensaje
	enviar_mensaje(valor, conexion);

	// Armamos y enviamos el paquete
	paquete(conexion);

	terminar_programa(conexion, logger, config);

	/*---------------------------------------------------PARTE 5-------------------------------------------------------------*/
	// Proximamente
}

t_log *iniciar_logger(void)
{
	t_log *nuevo_logger = log_create("tp0.log", "Cliente", 1, LOG_LEVEL_INFO);

	return nuevo_logger;
}

t_config *iniciar_config(void)
{
	t_config *nuevo_config = config_create("cliente.config");

	return nuevo_config;
}

void leer_consola(t_log *logger)
{
	char *leido;

	// La primera te la dejo de yapa

	while (strcasecmp(leido, "") != 0)
	{
		leido = readline("> ");
		log_info(logger, leido);
		if (strcmp(leido, "") == 0)
		{
			log_info(logger, "Es un string vacio,saliendo");
			free(leido);
			return;
		}
		leido = readline("> ");
		log_info(logger, leido);
	}

	// El resto, las vamos leyendo y logueando hasta recibir un string vacío

	// ¡No te olvides de liberar las lineas antes de regresar!
}

void paquete(int conexion)
{
	// Ahora toca lo divertido!|
	char *leido;
	t_paquete *paquete;

	paquete = crear_paquete();
	leido = readline("> ");

	while (strcmp(leido, "") != 0)
	{
		// log_info(logger, leido);
		// Leemos y esta vez agregamos las lineas al paquete
		agregar_a_paquete(paquete, leido, sizeof(t_paquete));
		leido = readline("> ");

		// ¡No te olvides de liberar las líneas y el paquete antes de regresar!
		if (strcmp(leido, "") == 0)
		{
			free(leido);
			break;
		}
	}

	enviar_paquete(paquete, conexion);
	liberar_conexion(conexion);
	eliminar_paquete(paquete);
	return;
}

void terminar_programa(int conexion, t_log *logger, t_config *config)
{
	log_destroy(logger);
	config_destroy(config);
	/* Y por ultimo, hay que liberar lo que utilizamos (conexion, log y config)
	  con las funciones de las commons y del TP mencionadas en el enunciado */
}
