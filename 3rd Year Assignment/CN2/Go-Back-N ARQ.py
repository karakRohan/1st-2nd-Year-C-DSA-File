frames = int(input("Enter number of frames: "))
window = int(input("Enter window size: "))

i = 1

while i <= frames:
    print("\nSending Window:")

    end = min(i + window - 1, frames)

    for j in range(i, end + 1):
        print("Frame", j, "sent")

    ack = int(input("Enter last ACK received (0 if lost): "))

    if ack == 0:
        print("Timeout! Resending from Frame", i)
    else:
        i = ack + 1

print("\nAll Frames Sent Successfully")