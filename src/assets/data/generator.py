import random 

def main():
    N = 50
    WIDTH = 500
    HEIGHT = 500
    
    with open("dots.txt", "w") as f:
        for i in range(N):
            x = random.randint(0, WIDTH)
            y = random.randint(0, HEIGHT)
            string: str = str(x) + "," + str(y) + "\n"
            f.write(string)
            
main()