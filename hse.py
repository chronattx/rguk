n = int(input())
a = list(map(int, input().split()))
m = int(input())
b = list(map(int, input().split()))

dp = [[0 for _ in range(m + 1)] for _ in range(n + 1)]
for i in range(n):
    for j in range(m):
        if a[i] == b[j]:
            dp[i + 1][j + 1] = dp[i][j] + 1
        else:
            dp[i + 1][j + 1] = max(dp[i + 1][j], dp[i][j + 1])
i = n
j = m
res = []
while dp[i][j] != 0:
    if dp[i - 1][j] == dp[i][j]:
        i -= 1
    elif dp[i][j - 1] == dp[i][j]:
        j -= 1
    else:
        res.append(b[j - 1])
        i -= 1
        j -= 1
print(dp)
print(" ".join(map(str, res[::-1])))