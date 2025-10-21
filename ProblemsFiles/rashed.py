def solve():
	n = int(input())
	a = list(map(int , input().split()))
	b = list(map(int , input().split()))
	last = dict()
	ans = []
	for i in range(n):
		last[a[i]] = i
	for i in range(n):
		if a[i] == b[i]:
			continue
		if b[i] in last:
			ans.append((last[b[i]] , i))
	ans.sort()
	for x ,y in ans:
		print(x, y)




if __name__ == "__main__":
	tc = int(input())
	for t in range(tc):
		solve()