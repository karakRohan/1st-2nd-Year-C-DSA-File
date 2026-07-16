frames = int(input("Enter number of frames: "))

status = [False] * frames

while not all(status):

    for i in range(frames):
        if not status[i]:
            print("Sending Frame", i + 1)

            ack = input("ACK received? (y/n): ")

            if ack.lower() == "y":
                status[i] = True
                print("Frame", i + 1, "Acknowledged")
            else:
                print("Frame", i + 1, "will be resent")

print("\nAll Frames Sent Successfully")