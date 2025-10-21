import requests ,csv
from bs4 import BeautifulSoup as bs

page = requests.get("http://dataquestio.github.io/web-scraping-pages/ids_and_classes.html")
soup = bs(page.content, 'lxml')
'''print(soup.prettify())
print(list(soup.children))
p = list(soup.children)[1]
print(p.get_text())

with open('pragraph.csv' , 'w',newline='') as f:
	writer = csv.writer(f)
	all_p = soup.find_all('p')
	all_p.insert(0,'pragraph')
	writer.writerows(all_p)
for p in all_p:
	print(p)

p_with_class = soup.find_all('p' , class_='outer-text')
print((p_with_class[0].text).strip())'''

print(soup.select('div p'))