from tkinter import *
import tkinter as tk

root = Tk()
root.geometry('500x300')
#root.attributes('-zoomed', True)
root.title('Sign Form')
root.rowconfigure(0, minsize=3, weight=0)
root.columnconfigure([0, 1, 2], minsize=3, weight=1)

notif = Label(root , text = 'SIGN IN FORM' , fg='green')
notif.grid(row=0 , column=1)
fn = Label(root ,text= 'Frist Name' , fg = 'blue')
fn.grid(row=1 , column=0 , padx = 10,pady=10)
fnf= Entry(root )
fnf.grid(row=1 , column=1)

ln = Label(root ,text= 'Last Name' , fg = 'blue')
ln.grid(row=2 , column=0 , padx=10 , pady=10)
lnf = Entry(root )
lnf.grid(row=2 , column=1)

em = Label(root ,text = 'E-mail' , fg = 'blue')
em.grid(row=3, column=0,padx=10,pady=10)
emf = Entry(root )
emf.grid(row=3 , column=1)

submit = Button(root  , text='Submit')
submit.grid(row=4 , column=1 , sticky = 'sw')

exit = Button(root  , text='Exit' , command=root.destroy)
exit.grid(row=4 , column=1 , sticky='se')


mainloop()