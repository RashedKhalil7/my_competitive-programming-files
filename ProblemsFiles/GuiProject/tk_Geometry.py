from tkinter import *

if __name__ == '__main__':
	#initally
	win = Tk()
	win.title("TO DO LIST")
	win.geometry('400x300')

	frame = Frame(win , width = 150 , height=150, bg='green')
	frame1 = Frame(win , width=100 , height = 100 , bg='orange')
	frame2 = Frame(win , width=100 , height=100 , bg='blue')
	label1 =Label(frame , text = 'Its me Rashed' , fg = 'black')
	

	frame2.pack(fill = BOTH , side=LEFT,expand=True)
	frame1.pack(fill=BOTH , side = LEFT , expand=True)
	frame.pack()
	label1.place(x=20, y =50)
	
	win.mainloop()