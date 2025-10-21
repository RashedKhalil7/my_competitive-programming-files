import requests

def get_codeforces_user_info(handle):
    url = f'https://codeforces.com/api/user.info?handles={handle}'
    response = requests.get(url)

    if response.status_code == 200:
        data = response.json()
        if data['status'] == 'OK':
            user_info = data['result'][0]
            return user_info
        else:
            print("Error from Codeforces API:", data['comment'])
    else:
        print("HTTP error:", response.status_code)

    return None

# Example usage
handle = input()
info = get_codeforces_user_info(handle)

if info:
    for key, value in info.items():
        print(key , value)
