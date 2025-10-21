if __name__ == '__main__':
    N = int(input())
    arr = []
    while N>0 :
        N-=1
        type = list(input().split())
        if type[0] =='append':
            arr.append(int(type[1]))
        elif type[0] =='insert':
            arr.insert(int(type[1]) , int(type[2]))
        elif type[0] =='remove':
            arr.remove(int(type[1]))
        elif type[0] =='sort':
            arr.sort()
        elif type[0] =='pop':
            arr.pop()
        elif type[0] =='reverse':
            arr.reverse()
        else:
            print(arr,end='\n')

'''
insert 0 5
insert 1 10
insert 0 6
print
remove 6
append 9
append 1
sort
print
pop
reverse
print
'''