def calculate_redundant_bits(m):
    """Calculates the number of redundant (parity) bits required."""
    r = 0
    while (2**r < m + r + 1):
        r += 1
    return r

def generate_hamming_code(data):
    """Generates the even-parity Hamming code for a given binary string."""
    m = len(data)
    r = calculate_redundant_bits(m)
    
    # Initialize an array for the Hamming code (using 1-based indexing for easier bitwise math)
    hamming_code = [0] * (m + r + 1)
    
    # Step 1: Place data bits into non-power-of-2 positions
    j = 0
    for i in range(1, m + r + 1):
        # A bitwise trick to check if 'i' is a power of 2
        if (i & (i - 1)) == 0:
            hamming_code[i] = 0  # Placeholder for parity bit
        else:
            hamming_code[i] = int(data[j])
            j += 1
            
    # Step 2: Calculate the value for each parity bit
    for i in range(r):
        parity_pos = 2**i
        parity_val = 0
        
        for j in range(1, m + r + 1):
            # Check if the j-th position is covered by the current parity bit
            if j & parity_pos:
                parity_val ^= hamming_code[j] # XOR the value for even parity
                
        # Assign the calculated parity value back to its position
        hamming_code[parity_pos] = parity_val
        
    # Convert the list back to a string, skipping the 0th index placeholder
    return ''.join(map(str, hamming_code[1:]))

if __name__ == "__main__":
    print("--- Hamming Code Generator ---")
    # Take user input
    user_input = input("Enter the binary data bits (e.g., 10110110): ").strip()
    
    # Basic validation to ensure only 1s and 0s are entered
    if all(bit in '01' for bit in user_input) and len(user_input) > 0:
        final_code = generate_hamming_code(user_input)
        
        print("\n--- Results ---")
        print(f"Original Data: {user_input}")
        print(f"Hamming Code:  {final_code}")
    else:
        print("Invalid input! Please enter a valid binary sequence consisting of only 0s and 1s.")