ROOT=pylib.root()

def createScene():
	ROOT.clear()
	T1=ROOT.create_task("NotEngine",name="toto")
	T2=ROOT.create_task("NotEngine",name="tata")
	
def play_with_link():
	T1=ROOT.get_task("toto")
	T2=ROOT.get_task("tata")
	T1_in=T1.get_input("input")
	T1_in.register(T2)
	
for i in range (1,10000):
	createScene()
	play_with_link()















