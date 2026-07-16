# ==========================================
# PART 1: SENDER (Generating Hamming Code)
# ==========================================

d = input("Enter data bits: ")
print("Original Data: " + d)

# Reverse the string to make indexing from right-to-left easier
d = d[::-1] 
m = len(d)
r = 0

# Calculate the number of redundant (parity) bits needed
while (2**r < m + r + 1):
    r += 1

# Initialize the Hamming code array with 0s
hc = [0 for _ in range(m + r)]
j = 0

# Place data bits in non-power-of-2 positions
for i in range(1, len(hc) + 1):
    if (i & (i - 1)) != 0:  # Bitwise check: If 'i' is NOT a power of 2
        hc[i - 1] = int(d[j])
        j += 1

# Calculate the values for the parity bits
for i in range(r):
    p = 2**i
    x = 0
    for k in range(1, len(hc) + 1):
        if k & p:
            x ^= hc[k - 1]
    hc[p - 1] = x

# Reverse the array back and join it into a string
enc = "".join(map(str, hc[::-1]))
print("Generated Hamming code: " + enc)


# ==========================================
# PART 2: RECEIVER (Error Detection)
# ==========================================

rec = input("\nEnter received Hamming code: ")

# Convert received string into a list of integers and reverse it
arr = list(map(int, rec[::-1]))
n = len(arr)

# Calculate how many parity bits are in the received code
r_det = 0
while (2**r_det <= n):
    r_det += 1

err = 0

# Check parity bits to find the error position
for i in range(r_det):
    p = 2**i
    x = 0
    for k in range(1, n + 1):
        if k & p:
            x ^= arr[k - 1]
            
    # If a parity check fails, add its value to the error position
    if x != 0:
        err += p

# Output the results
if err == 0:
    print("No error detected!")
else:
    print("Error detected at position " + str(err) + " from right.")
    
    # Correct the error by flipping the bit at the error position (0 to 1, or 1 to 0)
    arr[err - 1] ^= 1 
    
    # Reverse back and join into a corrected string
    corrected = "".join(map(str, arr[::-1]))
    print("Corrected Hamming Code: " + corrected)