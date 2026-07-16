# server.py
import socket

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

host = "127.0.0.1"
port = 5000

server.bind((host, port))
server.listen(1)

print("Server is waiting for connection...")

conn, addr = server.accept()

print("Connected by:", addr)

message = conn.recv(1024).decode()
print("Client:", message)

conn.send("Hello Client!".encode())

conn.close()
server.close()




--------------------------------------------------------------------------------------------------------------







# client.py
import socket

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

host = "127.0.0.1"
port = 5000

client.connect((host, port))

client.send("Hello Server!".encode())

message = client.recv(1024).decode()
print("Server:", message)

client.close()