def fib(n):
    a=0
    b=1
    for i in range(n):
        a,b= b, a+b
    return a
n = int(input())
print(fib(n))

# def fib(n):
#     a=0
#     b=1

#     for i in range(n):
#         a,b= b, a+b

#         print(a, end=' ')
    
# n = int(input())
# print(fib(n))

