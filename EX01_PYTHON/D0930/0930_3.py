def counter():
    i=0
    def count():
        nonlocal i
        i += 1
        return i
    return count



c = counter()
for j in range(10):
    print(c(), end=' ')