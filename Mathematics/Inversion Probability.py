from fractions import Fraction

n = int(input())
rs = list(map(int, input().split()))

ans = Fraction(0);

for i in range(n):
    for j in range(i+1, n):
        if rs[i] <= rs[j]:
            cnt = rs[i] * (rs[i] - 1) // 2
        else:
            cnt = rs[i] * rs[j] - rs[j] * (rs[j] + 1) // 2
        ans += Fraction(cnt, (rs[i] * rs[j]))

print(f"{float(round(ans, 6)):.6f}")
