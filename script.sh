#!/bin/bash

clear

echo "PRÁCTICA 3: SOCKETS"

echo ""
echo "Iniciando servidor Python..."

#ejecuta el servidor de la cámara, en segundo plano (&)
python3 ServidorCamara.py &

#se pausa dos segundos para que el servidor tenga tiempo para arrancar
sleep 2

echo ""
echo "Compilando cliente..."

#compila el archivo cpp en bash
g++ cliente.cpp -o cliente

#comprueba si la compilación salió bien o mal
#si el código de salida del último comando es distinto de 0, significa que hubo errores
if [ $? -ne 0 ]; then
    echo "Error en la compilacion"
    exit 1
fi

echo ""
echo "Ejecutando cliente..."

#ejecuta el archivo cpp
./cliente

echo ""
echo "Programa finalizado"
