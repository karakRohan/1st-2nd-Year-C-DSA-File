import socket

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind(("localhost", 12345))
server.listen(1)

print("Server is waiting for client...")
client, address = server.accept()
print("Client connected:", address)

while True:
    message = client.recv(1024).decode()
    print("Client:", message)
    
    if message.lower() == "exit":
        break
        
    reply = input("Server: ")
    client.send(reply.encode())

client.close()
server.close()