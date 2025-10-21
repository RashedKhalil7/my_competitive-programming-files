import numpy as np
import matplotlib.pyplot as plt

def main():
	t = np.arange(0, 5 , 0.2)
	# t, t , b^ reprsent my fun and it is color , t , t**2 , r^ the same as prev one
	plt.plot(t , t , 'b^' , t , t**2 , 'r^' , t , t**3 , 'g^')
	plt.ylabel("My Line")
	plt.show()

def data_plot():
	data = {
		'a' : np.random.randn(20),
		'b' : np.random.randn(20),
		'c' : np.random.randn(20)
	}

	plt.scatter('a' , 'b', data = data)
	plt.show()

def Line():
	Y = np.array([2 * x + 1 for x  in range(100)])
	Ys = np.arange(1 , 100 , 10)
	Xs = np.arange(1 , 100 , 10)
	plt.scatter(Xs , Ys)
	plt.plot(Y , 'r')
	plt.ylabel("Linear")
	plt.show()	
if __name__ == '__main__':
	# main()
	# data_plot()
	Line()