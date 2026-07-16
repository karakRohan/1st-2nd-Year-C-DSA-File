# selective_server.py
import socket
import threading

clients = {}

def handle_client(conn, name):
    while True:
        try:
            msg = conn.recv(1024).decode()

            target, message = msg.split(":", 1)

            if target in clients:
                clients[target].send(
                    f"{name}: {message}".encode()
                )

        except:
            break

    del clients[name]
    conn.close()

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

server.bind(("127.0.0.1", 5004))
server.listen()

print("Selective Communication Server Started")

while True:
    conn, addr = server.accept()

    name = conn.recv(1024).decode()

    clients[name] = conn

    print(f"{name} Connected")

    thread = threading.Thread(
        target=handle_client,
        args=(conn, name)
    )

    thread.start()







------------------------------------------------------------------------------------------------------------------------------------------------


# selective_client.py
import socket
import threading

def receive_messages():
    while True:
        try:
            print("\n" + client.recv(1024).decode())
        except:
            break

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

client.connect(("127.0.0.1", 5004))

name = input("Enter Your Name: ")
client.send(name.encode())

threading.Thread(target=receive_messages, daemon=True).start()

while True:
    target = input("Send To: ")
    message = input("Message: ")

    client.send(f"{target}:{message}".encode())