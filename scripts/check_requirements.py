import sys
import subprocess

"""
required librarys:
    minumum QT6 suggested QT6.5
    g++ (any version but use more new version )
    python3 or higher
"""

not_found_lib=""

def check_requirements():
    global not_found_lib
    qt6=subprocess.run(["ldconfig","-p"],capture_output=True,text=True).stdout
    compiler=subprocess.run(["which","g++"],capture_output=True,text=True).stderr
    python_=subprocess.run(["which","python3"],capture_output=True,text=True).stderr

    if(qt6.find("qt6")):
        print("[1/3] CHECKING QT6 IS SUCCESFUL")
    else:
        print("ERROR CANNOT FOUND QT6")
        not_found_lib+=", qt6"

    if(compiler != None):
        print("[2/3] CHECKING G++ IS SUCCESFUL")
        print(compiler)
    else:
        print("ERROR CANNOT FOUND G++")
        not_found_lib+=", g++"

    if(python_ !=None):
        print("[3/3] CHECKING PYTHON,PYTHON3 IS SUCCESFUL")
        print(python_)
        print("SUCCESFULY FINISHED TEST")
    else:
        print("ERROR CANNOT FOUND PYTHON OR PYTHON3")
        not_found_lib+=", python3 or python"

    if(not_found_lib !=""):
        print(f"not found librarys {not_found_lib}")

check_requirements()