import bisect

def solve():
	n = int(input())
	a = list(map(int , input().split()))
	l = [[] for i in range(31)]
	ans = []
	for i in range(31):
		for j in range(n):
			if ((1<<i)& a[j]) == False:
				l[i].append(j)
		l[i].append(n)
		
	q = int(input())
	for _ in range(q):
		L, k = map(int , input().split())
		min_index = n
		max_index = 0
		for i in range(31,-1):
			if (1 << i)&k:
				min_index = min(min_index , bisect.bisect_right(l[i], L))
			elif (1<<i)>k:
				max_index = max(max_index , bisect_right(l[i],L))
		print(max(max_index , min_index))

if __name__=="__main__":
	t = int(input())
	for _ in range(t):
		solve()