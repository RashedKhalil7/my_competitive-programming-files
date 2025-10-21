from tkinter import *
from tkinter.filedialog import *

#Create MenuBar items functions 
global filename
filename = None

def open_file():
	filename=askopenfile(mode = 'r' ,filetypes = [('Text file' , '*.txt') , ('All files' , '*.*')])
	if filename:
		content = filename.read()
		text.insert(END , content)

def Delete_text():
	text.delete('0.0' , END)

def New_file():
	root.title('Untitle - Notepad')
	filename = None
	text.delete(END)

def Save_file():
	if filename == None:
		filesave=asksaveasfilename(defaultextension = '*.txt' , filetypes =[('Text Document' ,'*.txt') , ('All files' , '*.*')] )
		if filesave== '':
			filesave=None
		else:
			file = open(filesave , 'w')
			file.write(text.get('1.0' , END))
			file.close()
	else:
		file = open(filesave , 'w')
		file.write(text.get('1.0' , END))
		file.close()
	Split_file = filesave.split('/')
	root.title(f'{Split_file[-1]} - Notepad')

def Save_file_as():
	pass

def Cut_text():
	text.event_generate('<<Cut>>')


root = Tk()
#create a title and geometry 
root.geometry('700x500')
root.config(background='orange')
#root.attributes('-fullscreen', True)
root.title('TextEditor')


#create a text field
text = Text(root , width = 200 , height = 250)
text.pack(padx =5 , pady =20)

#create menubar and its items
menubar = Menu(root)
menu_bar_items = Menu(menubar)
root.config(menu = menubar)
menubar.add_cascade(label='File' , menu = menu_bar_items)
menu_bar_items.add_command(label='New File' , command=New_file)
menu_bar_items.add_command(label='Open File' , command=open_file)
menu_bar_items.add_command(label='Save' , command=Save_file)
menu_bar_items.add_command(label='Save as' , command=Save_file_as)
menu_bar_items.add_command(label='Delete' , command=Delete_text)
menu_bar_items.add_separator()
menu_bar_items.add_command(label='Exit' , command=root.destroy)

#create Edit and it item
menu_edit_items = Menu(menubar)
menubar.add_cascade(label='Edit' , menu=menu_edit_items)
menu_edit_items.add_command(label='Copy' , command=None)
menu_edit_items.add_command(label='Paste' , command=None)
menu_edit_items.add_command(label='Cut' , command=Cut_text)

#create exit button on bottom side
exit = Button(root ,text = 'Exit' ,command=root.destroy)
exit.pack(side=BOTTOM)

#create mainloop 
root.mainloop()
