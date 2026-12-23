
n, x = map(int,input().split())
l = list(map(int,input().split()))[:n]
l.sort()
mod = 10**9 + 7
dp = [0]*(x+1)
dp[0] = 1

for s in range(1,x+1):
    total = 0
    for c in l:
        if c > s: break
        total += dp[s-c]
    dp[s] = total % mod

print(dp[x])





    
    

