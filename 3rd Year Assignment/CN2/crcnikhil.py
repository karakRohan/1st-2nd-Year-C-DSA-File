
data = input("Enter Dataword: ")
divisor = input("Enter Divisor: ")

temp = list(data + "0" * (len(divisor) - 1))

for i in range(len(data)):
    if temp[i] == '1':
        for j in range(len(divisor)):
            temp[i + j] = '0' if temp[i + j] == divisor[j] else '1'

crc = "".join(temp[-(len(divisor) - 1):])
codeword = data + crc

print("\nGenerated CRC Bits :", crc)
print("Generated Codeword :", codeword)


received = input("\nEnter Received Codeword: ")

temp = list(received)

for i in range(len(received) - len(divisor) + 1):
    if temp[i] == '1':
        for j in range(len(divisor)):
            temp[i + j] = '0' if temp[i + j] == divisor[j] else '1'

remainder = "".join(temp[-(len(divisor) - 1):])

print("Remainder :", remainder)

if remainder == "0" * (len(divisor) - 1):
    print("No Error Detected")
else:
    print("Error Detected")
