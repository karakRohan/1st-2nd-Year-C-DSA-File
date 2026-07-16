import socket
import threading

def handle_client(client, address):
    print("Client connected:", address)
    while True:
        try:
            message = client.recv(1024).decode()
            if message == "":
                break
            print("Message from", address, ":", message)
            client.send("Message received by server".encode())
        except:
            break
    print("Client disconnected:", address)
    client.close()

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind(("localhost", 12345))
server.listen()

print("Server is running...")
while True:
    client, address = server.accept()
    thread = threading.Thread(target=handle_client, args=(client, address))
    thread.start()