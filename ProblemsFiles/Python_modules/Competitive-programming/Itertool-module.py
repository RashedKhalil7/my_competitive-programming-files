from itertools import count,cycle,repeat,chain , accumulate,compress,dropwhile,filterfalse,groupby
'''
count 
its powerful tool to make infinte number with two arg start and step
'''
for i in count(start=0.5 , step = -0.5):
	#print(i , end=' ')
	if i==-3:
		break
negative_number = [list(next(count(-5,5))for i in range(10))]
#print(negative_number)

#cycle 
''' this library to make a cycle in itertable items  i think its quite clear'''
count=0
for i in cycle([1,2,3,4]):
	count+=1
	#print(i,end=' ')
	if count==8:
		break

'''
repeat function
like it name repeat mean repeat item more than one time and i think its more useful module
it takes two args frist for item which i need to repeat it and second arg for repeat times
and the most comman use with zip() and map()
'''
count=0
for i in repeat(7,7):
	count+=1
	#print(i,end=' ')
	if count==7:
		break

squitems = list(map(pow ,range(1,10),repeat(2)))
fruits=['banana' , 'oranges' , 'apples']
fruits_dict = dict(zip(fruits , repeat(0)))
#print(squitems,fruits_dict)


fruits = ['apples', 'oranges', 'bananas', 'pineapples','grapes',"berries"]

inventory = list(zip(fruits, chain(repeat(10,2),cycle(range(1,3)))))

#print(inventory)

'''
accumulate function 
it uses for doing specfic operation on any iterable object and it function takes two arg first iterable object
and the second one is optional its for operation function it will be more clear with examples
'''
arr = [i for i in range(1,11)]
arr = list(accumulate(arr))

#it find item and compare it with another item which one is the minimum and put it into list
iterable =[-1,1,2,3,4,52,43,-3,3,-5,-3]
#print(list(accumulate(iterable,min))) 

myfun = lambda a,b:(a+b)*2
#print(list(accumulate(arr,myfun)))


'''
chain functions
it take one or more than one and returns them into one iterable object ,it take arg regredless to you need to combine it
'''
combine_chain=list(chain(range(1,11) , [i for i in range(21)if i%2==0],'abcdefghij'))
#print(combine_chain)


'''
compress(data, selectors): This makes an iterator that filters elements from data returning only those that have 
a corresponding element in selectors that evaluates to True.It stops when either of the two is exhausted. '''

data = [i for i in range(1,20)]
selector= []
for i,v in enumerate(cycle([0,1])):
	selector.append(v)
	if i ==20:break
#print(list(compress(data,selector)))


'''
dropwhile its a strange funcion hhhhhhhh , lets to be seriesly it take two arg one like a condition and anothe is
iterable object it excuite the condition untill the condition being true and never excuite the condition another time.
aren't strange hhhhhh.

dropwhile(predicate, iterable): This iterator starts returning the characters only after the predicate in argument returns false for the first time. 
'''

iterable = [1,3,11,7,4,5,6,7,8,9,0]
fun = lambda x:x%2==1
#print(list(dropwhile(fun , iterable)))


'''
like it name its a filter true condition and takes two arg predicate and iterable object
if a perdicate is None it returns the false item like ,0,false etc ...
'''
fun1 = lambda x:x%2==0
perdicate = fun1
#print(list(filterfalse(perdicate,iterable)))

alist = [('one' , 1) , ('two' , 2) , ('three' , 3)]
for i,v in groupby(alist , key=lambda x:x[0]):
	print(i,dict(v) ,end=' ')

