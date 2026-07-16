# multi_server.py
import socket
import threading

def handle_client(conn, addr):
    print(f"Connected: {addr}")

    while True:
        try:
            message = conn.recv(1024).decode()

            if not message:
                break

            print(f"{addr}: {message}")

            conn.send("Message Received".encode())

        except:
            break

    conn.close()
    print(f"Disconnected: {addr}")

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

server.bind(("127.0.0.1", 5003))
server.listen()

print("Server Started...")

while True:
    conn, addr = server.accept()

    thread = threading.Thread(target=handle_client, args=(conn, addr))
    thread.start()




---------------------------------------------------------------------------------------------------------------------------------------------------





# multi_client.py
import socket

client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

client.connect(("127.0.0.1", 5003))

while True:
    msg = input("Enter Message: ")

    if msg.lower() == "exit":
        break

    client.send(msg.encode())

    response = client.recv(1024).decode()
    print("Server:", response)

client.close()