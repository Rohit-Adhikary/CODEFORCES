def can(m, n, k, a):
    for i in range(n):
        ops = 0
        need = m
        for j in range(i, n):
            if a[j] >= need:
                return True
            ops += need - a[j]
            if ops > k:
                break
            need -= 1
    return False


def main():
    n, k = map(int, input().split())
    a = list(map(int, input().split()))[:n]

    lo = max(a)
    hi = lo + min(k, n - 1)
    ans = lo

    while lo <= hi:
        mid = (lo + hi) // 2
        if can(mid, n, k, a):
            ans = mid
            lo = mid + 1
        else:
            hi = mid - 1

    print(ans)


t = int(input())
for _ in range(t):
    main()
