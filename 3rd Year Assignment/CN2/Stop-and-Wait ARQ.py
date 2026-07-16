frames = int(input("Enter number of frames: "))

for i in range(1, frames + 1):
    print("Sender: Sending Frame", i)

    ack = input("Receive ACK? (y/n): ")

    while ack.lower() != "y":
        print("Timeout! Resending Frame", i)
        ack = input("Receive ACK? (y/n): ")

    print("Receiver: ACK", i, "received")

print("All Frames Sent Successfully")