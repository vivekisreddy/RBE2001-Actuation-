import matplotlib.pyplot as plt
from math import sqrt

# import matplotlib.pyplot as plt
# import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns
import cv2

if __name__ == '__main__':
    fourcc = cv2.VideoWriter_fourcc(*'MP4V')
    out = cv2.VideoWriter('output.mp4', fourcc, 20.0, (640, 480))

    for thetaL in range(-72, 70):
        img = cv2.imread('animation2/frame' + str(thetaL) + ".png")
        out.write(img)
    out.release()

