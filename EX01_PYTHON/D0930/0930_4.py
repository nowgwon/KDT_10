def countdown(n):

    i=n
    n += i

    def dcount():
        nonlocal i
        i += -1
        return i
    return dcount


n = int(input())

c= countdown(n)

for j in range(n):
    print(c(), end=' ')