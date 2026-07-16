data = input("Enter data: ")
divisor = input("Enter divisor: ")

n = len(divisor)

temp = list(data + "0" * (n - 1))

for i in range(len(data)):
    if temp[i] == '1':
        for j in range(n):
            temp[i + j] = str(int(temp[i + j] != divisor[j]))

crc = "".join(temp[-(n - 1):])

print("CRC:", crc)
print("Transmitted Data:", data + crc)
