##1
def is_palindrome(word):
    if len(word) < 2:
        return True
    if word[0] != word[-1]:
        return False
    return is_palindrome(word[1:-1])

print(is_palindrome('hello'))
print(is_palindrome('level'))

#2
def fib(n):
    a=0
    b=1
    for i in range(n):
        a,b= b, a+b
    return a
n = int(input())
print(fib(n))
#3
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
#4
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