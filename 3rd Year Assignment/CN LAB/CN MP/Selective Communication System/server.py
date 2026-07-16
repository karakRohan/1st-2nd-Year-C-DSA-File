import socket
import threading

clients = []

def receive_messages(client, client_number):
    while True:
        try:
            message = client.recv(1024).decode()
            if message == "":
                break
            print("Client", client_number, "says:", message)
        except:
            break
    client.close()

def accept_clients():
    client_number = 1
    while True:
        client, address = server.accept()
        clients.append(client)
        print("Client", client_number, "connected:", address)
        thread = threading.Thread(target=receive_messages, args=(client, client_number))
        thread.start()
        client_number += 1

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
server.bind(("localhost", 12345))
server.listen()

print("Server is running...")
thread = threading.Thread(target=accept_clients)
thread.start()

while True:
    print("\nConnected clients:", len(clients))
    number = int(input("Enter client number to send message: "))
    message = input("Enter message: ")
    
    if number <= len(clients):
        clients[number - 1].send(message.encode())
    else:
        print("Invalid client number")