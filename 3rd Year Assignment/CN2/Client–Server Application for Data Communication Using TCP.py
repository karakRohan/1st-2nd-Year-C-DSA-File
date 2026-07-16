# data_server.py
import socket

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind(("127.0.0.1", 5001))
server.listen(1)

print("Waiting for client...")

conn, addr = server.accept()
print("Connected:", addr)

data = conn.recv(1024).decode()

print("Received Data:", data)

conn.send("Data Received Successfully".encode())

conn.close()
server.close()



-------------------------------------------------------------------------------------------------------


# data_client.py
import socket

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

client.connect(("127.0.0.1", 5001))

data = input("Enter data to send: ")

client.send(data.encode())

response = client.recv(1024).decode()

print("Server Response:", response)

client.close()