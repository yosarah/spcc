productions = {}
n = int(input("Enter number of productions: "))

print("Enter productions (S->AB format):")
for _ in range(n):
    p = input()
    left, right = p.split("->")
    
    if left not in productions:
        productions[left] = []
    productions[left].append(right)

# Function to find FIRST
def find_first(symbol):
    result = set()

    # If terminal
    if not symbol.isupper():
        result.add(symbol)
        return result

    for prod in productions.get(symbol, []):
        for char in prod:
            temp = find_first(char)

            # Add all except epsilon
            result.update(temp - {'e'})

            # If epsilon not in FIRST, stop
            if 'e' not in temp:
                break
        else:
            # If all symbols produce epsilon
            result.add('e')

    return result


# Print FIRST sets
print("\nFIRST Sets:")
for non_terminal in productions:
    first_set = find_first(non_terminal)
    print(f"FIRST({non_terminal}) = {{ {' '.join(first_set)} }}")