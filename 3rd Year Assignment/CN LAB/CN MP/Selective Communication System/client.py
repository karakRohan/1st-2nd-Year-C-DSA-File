import socket
import threading

def receive_messages():
    while True:
        try:
            message = client.recv(1024).decode()
            if message == "":
                break
            print("\nServer:", message)
        except:
            break

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect(("localhost", 12345))

thread = threading.Thread(target=receive_messages)
thread.start()

while True:
    message = input("Client: ")
    client.send(message.encode())
    
    if message.lower() == "exit":
        break

client.close()