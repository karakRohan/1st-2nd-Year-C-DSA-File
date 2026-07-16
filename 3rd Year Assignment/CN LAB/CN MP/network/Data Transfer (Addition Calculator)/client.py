import socket

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect(("localhost", 12345))

a = input("Enter first number: ")
b = input("Enter second number: ")

client.send((a + " " + b).encode())

result = client.recv(1024).decode()
print("Server says:", result)

client.close()