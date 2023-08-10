ROOT=pylib.root()

def createScene():
	ROOT.clear()
	ROOT.create_task("NotEngine",name="task")
	#ROOT.create_task("NotEngine",name="tata")
	ROOT.create_data("bool",name="input")
	ROOT.create_data("bool",name="output")
	ROOT.create_data("bool",name="input2")
	ROOT.create_data("bool",name="output2")
	
def play_with_link():
	T=ROOT.get_task("task")
	
	D_IN=ROOT.get_data("input")
	D_OUT=ROOT.get_data("output")
	D_IN2=ROOT.get_data("input2")
	D_OUT2=ROOT.get_data("output2")
	
	T1_in=T.get_input("input")
	T1_out=T.get_output("output")
	
	T1_in2=T.get_input("input2")
	T1_out2=T.get_output("output2")
	
	#T1_in.register(T2)
	#help(T1_in)
	T1_in.connect(D_IN)
	T1_out.connect(D_OUT)
	
	T1_in2.connect(D_IN2)
	T1_out2.connect(D_OUT2)
	
	#D_IN2.print_listeners()
	ROOT.del_object(T)
	
#for i in range (1,10000):
createScene()
play_with_link()

def pyfunc():
	ROOT.clear()
	T=ROOT.create_task("PyExecuteFunction",name="task")
	D=ROOT.create_data("bool",name="trigger")
	T.get_signal("signal").connect(D)


#pyfunc()

def test(A,B):
	print(A,B)

#ROOT.clear()
#ROOT.create_task("PyExecuteFunction",name="task")
#T=ROOT.get_task("task")
#P=T.get_param("input")
#P.set_value_str("")











