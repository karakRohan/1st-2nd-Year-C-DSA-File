def receive_and_check_hamming(received_code):
    """Checks a Hamming code for errors, corrects it, and extracts the data."""
    n = len(received_code)
    
    # Step 1: Figure out how many parity bits (r) are in this sequence
    r = 0
    while (2**r <= n):
        r += 1
        
    # Convert string to a list of integers and add a dummy '0' at the start
    # We do this so we can use 1-based indexing, which makes the math much easier
    code_list = [0] + [int(bit) for bit in received_code]
    
    error_position = 0
    
    # Step 2: Recalculate parity to find the error position (the Syndrome)
    for i in range(r):
        parity_pos = 2**i
        parity_val = 0
        
        # Check all bits that this specific parity bit is responsible for
        for j in range(1, n + 1):
            if j & parity_pos:  # Bitwise AND checks if position 'j' is covered
                parity_val ^= code_list[j] # XOR for even parity
                
        # If the parity is wrong (not 0), add its position value to our error tracker
        if parity_val != 0:
            error_position += parity_pos
            
    # Step 3: Report and correct the error
    if error_position == 0:
        print("\n✅ Transmission successful: No errors detected.")
    else:
        print(f"\n⚠️ Error detected at bit position: {error_position}")
        # Flip the corrupted bit (0 becomes 1, 1 becomes 0) using XOR
        code_list[error_position] ^= 1 
        corrected_string = ''.join(map(str, code_list[1:]))
        print(f"🔧 Corrected Hamming Code:  {corrected_string}")
        
    # Step 4: Extract the original data bits (ignoring the parity bits)
    original_data = ""
    for i in range(1, n + 1):
        # A bitwise trick: if (i & (i - 1)) is NOT 0, it is NOT a power of 2
        if (i & (i - 1)) != 0: 
            original_data += str(code_list[i])
            
    print(f"📦 Extracted Original Data: {original_data}")

if __name__ == "__main__":
    print("--- Receiving Node: Hamming Code Checker ---")
    
    # User input
    received_input = input("Enter the received Hamming code: ").strip()
    
    if all(bit in '01' for bit in received_input) and len(received_input) > 0:
        receive_and_check_hamming(received_input)
    else:
        print("Invalid input! Please enter a valid binary sequence.")