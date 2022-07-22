def doJob():
    for x in range(1, 30):
        CTX=flow.root()
        
        A=CTX.addObject("RTScheduler",name="A")
        A_ell = A.getData("ellapsed")
        
        B=CTX.addObject("RTScheduler",name="B")
        B_ell = B.getData("ellapsed")
        
        A_ell.connectTo(B_ell)
        
        CTX.delObject("A")
        
        CTX.delObject("B")




