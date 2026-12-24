import heapq

def getVal(n):
    return n & -n


def Rohit_Adhikari():
    n = int(input())
    a = list(map(int, input().split()))

    m = {}

    for x in a:
        m[x] = m.get(x, 0) + 1

    pq = list(m.keys())
    heapq.heapify(pq)

    pending = set(pq)

    c = 0

    while pq:
        x = heapq.heappop(pq)
        pending.remove(x)

        if m[x] > 1:
            extra = m[x] - 1
            m[x] = 1

            nxt = x + getVal(x)

            if nxt not in m:
                m[nxt] = 0

            m[nxt] += extra

            if nxt not in pending:
                heapq.heappush(pq, nxt)
                pending.add(nxt)

            c += extra

    print(c)


t = int(input())

for _ in range(t):
    Rohit_Adhikari()