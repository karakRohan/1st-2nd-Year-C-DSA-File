import socket

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect(("localhost", 12345))

client.send("Hello Server".encode())
message = client.recv(1024).decode()
print("Server says:", message)

client.close()