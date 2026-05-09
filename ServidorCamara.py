import socket
import struct

# Dirección IP y puerto del servidor
HOST = '127.0.0.1'
PORT = 12345

# Array de 768 elementos (3 ciclos del 0 al 255)
data_array = [i % 256 for i in range(768)]  

# Crear un socket TCP/IP
with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server_socket:
    # Enlazar el socket a la dirección y puerto especificados
    server_socket.bind((HOST, PORT))
    
    # Escucha las conexiones entrantes
    server_socket.listen()

    print('Servidor escuchando en {}:{}'.format(HOST, PORT))
    
    # Acepta la conexión entrante
    conn, addr = server_socket.accept()
    with conn:
        print('Conexión aceptada desde', addr)
        
        # Convierte los elementos de la lista a bytes
        data_bytes = struct.pack('768B', *data_array)
        
        # Envía los datos al cliente
        conn.sendall(data_bytes)
        print('Array de datos enviado al cliente.')
