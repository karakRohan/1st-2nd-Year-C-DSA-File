data = input("Enter binary data: ")

m = len(data)
r = 0

while (2 ** r) < (m + r + 1):
    r += 1

hamming = []
j = 0
k = 0

for i in range(1, m + r + 1):
    if i == 2 ** j:
        hamming.append('0')
        j += 1
    else:
        hamming.append(data[-1 - k])
        k += 1

n = len(hamming)

for i in range(r):
    pos = 2 ** i
    count = 0
    for j in range(1, n + 1):
        if j & pos:
            count += int(hamming[j - 1])
    hamming[pos - 1] = str(count % 2)

print("Hamming Code:", "".join(hamming[::-1]))