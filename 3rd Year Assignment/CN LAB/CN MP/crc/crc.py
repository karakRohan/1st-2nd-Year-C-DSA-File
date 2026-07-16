def xor(a, b):
    result = ""
    # Starts from 1 to skip the leading bit (simulating left shift)
    for i in range(1, len(b)):
        if a[i] == b[i]:
            result += "0"
        else:
            result += "1"
    return result

def crc(data, divisor):
    n = len(divisor)
    # Take the first 'n' bits of data to start the division
    remainder = data[0:n]
    
    # Loop through the rest of the data bits
    for i in range(n, len(data)):
        if remainder[0] == "1":
            remainder = xor(divisor, remainder) + data[i]
        else:
            # If the leading bit is 0, XOR with all zeros
            remainder = xor("0" * n, remainder) + data[i]
            
    # Final XOR step after all bits are brought down
    if remainder[0] == "1":
        remainder = xor(divisor, remainder)
    else:
        remainder = xor("0" * n, remainder)
        
    return remainder

# ==========================================
# PART 1: SENDER SIDE
# ==========================================
data = input("Enter data: ")
divisor = input("Enter divisor: ")

original_data = data

# Append zeros to the original data (length of divisor - 1)
data = data + "0" * (len(divisor) - 1)

# Calculate the CRC remainder
remainder = crc(data, divisor)
print("CRC remainder:", remainder)

# Create the final codeword to send
codeword = original_data + remainder
print("Transmitted codeword:", codeword)


# ==========================================
# PART 2: RECEIVER SIDE
# ==========================================
print("\n--- Receiver Side ---")
received_data = input("Enter received codeword: ")

# The receiver divides the received codeword by the same divisor
check_remainder = crc(received_data, divisor)

# If the remainder is not all zeros, an error occurred
if "1" in check_remainder:
    print("Error detected in received data")
else:
    print("No error detected")