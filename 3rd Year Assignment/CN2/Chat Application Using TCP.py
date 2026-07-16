# chat_server.py
import socket

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

server.bind(("127.0.0.1", 5002))
server.listen(1)

print("Waiting for client...")

conn, addr = server.accept()

print("Connected:", addr)

while True:
    client_msg = conn.recv(1024).decode()

    if client_msg.lower() == "bye":
        break

    print("Client:", client_msg)

    msg = input("Server: ")
    conn.send(msg.encode())

conn.close()
server.close()




-----------------------------------------------------------------------------------------------------------------------




# chat_client.py
import socket

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

client.connect(("127.0.0.1", 5002))

while True:
    msg = input("Client: ")
    client.send(msg.encode())

    if msg.lower() == "bye":
        break

    server_msg = client.recv(1024).decode()
    print("Server:", server_msg)

client.close()