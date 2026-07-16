import socket

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind(("localhost", 12345))
server.listen(1)

print("Server is waiting...")
client, address = server.accept()
print("Client connected:", address)

data = client.recv(1024).decode()
num1, num2 = data.split()

num1 = int(num1)
num2 = int(num2)
result = num1 + num2

client.send(("Sum is: " + str(result)).encode())

client.close()
server.close()