import numpy as np

n = int(input())

AA = np.array([[float(i) for i in input().split()] for _ in range(n)])
A = AA.copy()

b = np.array([float(i) for i in input().split()])

P = np.array([list(map(lambda a: 1 if a == i else 0, range(n))) for i in range(n)])

L = np.zeros((n, n))
U = np.zeros((n, n))


for offset in range(n):
    a = A[offset:, offset:]
    pivot = max(enumerate(a[:, 0]), key=lambda x:abs(x[1]))[0] + offset
    
    P[[offset, pivot]] = P[[pivot, offset]]
    A[[offset, pivot]] = A[[pivot, offset]]
    L[[offset, pivot]] = L[[pivot, offset]]

    a = A[offset:, offset:]

    L[offset:, offset:] = a / a[0, 0]
    L[offset:, offset+1:] = 0
    U[offset:, offset:] = a
    U[offset+1:, offset:] = 0

    a = a - L[offset:, offset:]@U[offset:, offset:]
    A[offset:, offset:] = a



print(L)
print(U)
print(P)

print(np.linalg.inv(P)@(L@U))