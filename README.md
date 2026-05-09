# Práctica 3 - Comunicación Cliente-Servidor usando Sockets en C++
# Nicolás Fernández


Esta práctica consiste en el desarrollo de un sistema de comunicación cliente-servidor utilizando sockets TCP/IP.

El servidor, desarrollado en Python, simula el envío de datos desde un sensor remoto.
El cliente, desarrollado en C++, se conecta al servidor, recibe los datos enviados, los almacena en memoria.
Posteriormente los guarda en un archivo de salida.


## Recursos utilizados

- C++
- Python
- Bash
- Sockets TCP/IP
- Linux / WSL


## Estructura del proyecto

```text
.
├── cliente.cpp
├── servidor.py
├── script.sh
├── temperaturas.txt
└── README.md
```



## Funcionamiento

Servidor Python → Socket TCP/IP → Cliente C++ → Archivo local

El servidor envía datos binarios al cliente mediante TCP/IP.  
El cliente recibe dichos datos utilizando `recv()`, los almacena en un vector dinámico y posteriormente los escribe en un archivo de texto.


## Compilación

Para compilar el programa manualmente:

```bash
g++ cliente.cpp -o cliente
```


## Ejecución

### Ejecutar el servidor

```bash
python3 servidor.py
```

### Ejecutar el cliente

```bash
./cliente
```

---

## Ejecución automática mediante script

También es posible ejecutar todo el código directamente mediante:

```bash
sh script.sh
```

El script:
- inicia el servidor Python
- compila el cliente
- ejecuta el programa


## Archivo de salida

El programa genera un archivo:

```text
temperaturas.txt
```

Este contiene los datos recibidos desde el servidor.
