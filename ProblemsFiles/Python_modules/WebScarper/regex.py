import re

nameage = '''
Rashed is 19 and Khalil is 74 and Ramez is 11
and Rashudy is 19 
'''
names = re.findall(r'[A-Z][a-z]*' , nameage)
ages = re.findall(r'\d{1,3}' , nameage)
name_age = {i:j for i , j in zip(names,ages)}
print(name_age)

def check_out(string):
	pattren = '^a...n$'
	return 'YES' if re.match(pattren , string) else 'NO'
for _ in range(int(input())):
	print(check_out(input()))
