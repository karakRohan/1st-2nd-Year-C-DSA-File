#server
import socket

server = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

server.bind(("127.0.0.1", 5004))

print("Waiting for client...")

msg, addr = server.recvfrom(1024)

print("Client:", msg.decode())

server.sendto("Message Received".encode(), addr)

server.close()


------------------------------------------------------------------------------------------------------

#client
import socket

client = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

msg = input("Enter Message: ")

client.sendto(msg.encode(), ("127.0.0.1", 5004))

reply, addr = client.recvfrom(1024)

print("Server:", reply.decode())

client.close()