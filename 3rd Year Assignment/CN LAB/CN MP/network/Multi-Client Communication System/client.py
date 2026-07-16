import socket

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect(("localhost", 12345))

while True:
    message = input("Enter message: ")
    client.send(message.encode())
    
    if message.lower() == "exit":
        break
        
    reply = client.recv(1024).decode()
    print("Server:", reply)

client.close()