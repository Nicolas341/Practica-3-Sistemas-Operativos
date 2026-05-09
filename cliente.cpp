#include <iostream>
#include <vector>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
#include <fstream>
#include <sstream>

#define PUERTO 12345
#define IP_SERVIDOR "127.0.0.1"

//crea el socket

int crearSocket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        std::cerr << "Error al crear el socket" << std::endl;
    }

    return sockfd;
}

//configura el servidor

sockaddr_in configurarServidor() {
    sockaddr_in serv_addr;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PUERTO);

    if (inet_pton(AF_INET, IP_SERVIDOR, &serv_addr.sin_addr) <= 0) {
        std::cerr << "Direccion IP invalida o no soportada" << std::endl;
    }

    return serv_addr;
}


//se conecta con el servidor

bool conectarServidor(int sockfd, sockaddr_in& serv_addr) {

    if (connect(sockfd,
        (struct sockaddr*)&serv_addr,
        sizeof(serv_addr)) == -1) {

        std::cerr << "Error al conectar con el servidor" << std::endl;
        return false;
    }

    std::cout << "Conexion establecida correctamente" << std::endl;

    return true;
}


//recibe los datos

std::vector<int> recibirDatos(int sockfd) {

    std::vector<int> datos;

    unsigned char buffer[1024];

    int bytesRecibidos;

    std::cout << "Recibiendo datos..." << std::endl;

    while ((bytesRecibidos = recv(sockfd,
        buffer,
        sizeof(buffer),
        0)) > 0) {

        for (int i = 0; i < bytesRecibidos; i++) {
            datos.push_back((int)buffer[i]);
        }
    }

    std::cout << "Datos recibidos correctamente" << std::endl;

    return datos;
}


//guarda los datos en un archivo

void guardarDatos(const std::vector<int>& datos,
    const std::string& nombreArchivo) {

    std::ofstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        std::cerr << "Error al abrir el archivo" << std::endl;
        return;
    }

    for (int dato : datos) {
        archivo << dato << std::endl;
    }

    archivo.close();

    std::cout << "Datos guardados en: "
        << nombreArchivo << std::endl;
}


//imprime los datos

void imprimirDatos(const std::vector<int>& datos) {

    std::cout << "\nTemperaturas recibidas:\n" << std::endl;

    for (int dato : datos) {
        std::cout << dato << " °C" << std::endl;
    }
}


//main

int main() {

    //crear socket
    int sockfd = crearSocket();

    if (sockfd == -1) {
        return 1;
    }

    //configurar servidor
    sockaddr_in serv_addr = configurarServidor();

    //conectar
    if (!conectarServidor(sockfd, serv_addr)) {
        close(sockfd);
        return 1;
    }

    //recibir datos
    std::vector<int> datos = recibirDatos(sockfd);

    //guardar archivo
    guardarDatos(datos, "temperaturas.txt");

    //imprimir resultados
    imprimirDatos(datos);

    //cerrar socket
    close(sockfd);

    std::cout << "\nConexion cerrada" << std::endl;

    return 0;
}
