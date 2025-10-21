import matplotlib.pyplot as plt 
import numpy as np 

def Pow2(x):
    return x*x
X = np.array(list([i for i in range(20)]))
Y = np.array(list(map(Pow2 , [i for i in range(20)])))

plt.title("Random Points")

plt.plot(X , Y , label ="Y = Random(X)" , color ='red' , marker = 'o' ,linestyle ='--')
plt.grid()
plt.show()