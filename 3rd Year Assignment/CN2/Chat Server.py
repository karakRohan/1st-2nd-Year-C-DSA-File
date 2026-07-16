#server 
import socket

server = socket.socket()
server.bind(("localhost", 5000))
server.listen(1)

print("Waiting for client...")

conn, addr = server.accept()

msg = conn.recv(1024).decode()

print("Client:", msg)

conn.send("Message Received".encode())

conn.close()
server.close()



------------------------------------------------------------------------------------------------------------------

#client
import socket

client = socket.socket()

client.connect(("localhost", 5000))

msg = input("Enter message: ")

client.send(msg.encode())

reply = client.recv(1024).decode()

print("Server:", reply)

client.close()