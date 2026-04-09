import random
import sys

def generate_data(total_lines, nums_per_line):
    filenames = ["ans.txt", "output.txt"]
    
    try:
        # Open both files in write mode
        files = [open(f, "w") for f in filenames]
        
        print(f"Generating {total_lines} lines ({total_lines * nums_per_line} numbers)...")
        
        for _ in range(total_lines):
            # Generate a list of random floats
            # We use a mix of small and large numbers to test the relative error logic
            row_data = [random.uniform(-1e12, 1e12) for _ in range(nums_per_line)]
            
            # Convert to string once to ensure both files are identical
            line_str = " ".join(map(str, row_data)) + "\n"
            
            for f in files:
                f.write(line_str)
                
        for f in files:
            f.close()
            
        # Create an empty input.txt if it's required by your C++ checker
        with open("input.txt", "w") as f:
            f.write("Dataset generated for benchmark.\n")
            
        print("Success: ans.txt and output.txt are ready.")
        
    except IOError as e:
        print(f"File error: {e}")
        sys.exit(1)

if __name__ == "__main__":
    # Default values or take from command line
    lines = int(sys.argv[1]) if len(sys.argv) > 1 else 100000
    per_line = int(sys.argv[2]) if len(sys.argv) > 2 else 10
    
    generate_data(lines, per_line)