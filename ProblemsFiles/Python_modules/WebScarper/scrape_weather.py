import requests ,csv
from bs4 import BeautifulSoup as bs
result = requests.get("https://forecast.weather.gov/MapClick.php?lat=37.7772&lon=-122.4168")

page = bs(result.text , 'lxml')

#print(page.prettify())
seven_day = page.find(id='seven-day-forecast')
days = seven_day.select(".tombstone-container .period-name")
days = [day.get_text() for day in days]
short_desc = [short.get_text() for short in seven_day.select(".tombstone-container .short-desc")]
temp = [temp.get_text()for temp in seven_day.select(".tombstone-container .temp")]
print(days)
print(short_desc)
print(temp)

