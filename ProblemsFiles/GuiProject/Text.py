from tkinter import *
from tkinter import ttk

def hello(event):
	print(box_list)

root = Tk()
root.geometry('300x300')
box_label = Label(root,text = 'check list' , fg = 'blue')
box_list = ttk.Combobox(root , values = ["January", 
                                    "February",
                                    "March",
                                    "April"])
box_list.bind('<<ComboboxSelected>>' , hello)
box_label.grid(row = 0,column = 0)
box_list.grid(row=1 , column=0)


root.mainloop()