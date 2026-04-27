import matplotlib.pyplot as plt
from math import sqrt
import os

# import matplotlib.pyplot as plt
# import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns
import cv2

from SysSolve2 import *

if __name__ == '__main__':
    mount = Vec(a=0, l=0.058211)

    torqueList = []
    my_path = os.path.abspath(__file__)

    upperLength = 0.13465
    gripperLength = 0.040
    lowerLength = 0.093655

    # a, b, g, h
    revoluteLength = 0.0155416910014
    remotingAlong = 0.059
    revoluteLoc = Vec(-0.0048, -0.032) + mount
    remotingLength = 0.0742071368502

    # thetaRev = 150

    for thetaRev in range(-180, 180):

        revolveVec = Vec(a=thetaRev, l=revoluteLength)
        revolveEndpoint = revolveVec + revoluteLoc

        # linkLoc = solveIntersection(revolveEndpoint, remotingLength, ORIGIN, remotingAlong)[1]
        # remoteVec = linkLoc - revolveEndpoint
        #
        # lower = Vec(a=linkLoc.angle, l=lowerLength)
        #
        # intersection = solveIntersection(mount, upperLength, lower, gripperLength)[1]
        # upper = intersection - mount
        # gripper = intersection - lower

        linkLoc = solveIntersection(revolveEndpoint, remotingLength, mount, remotingAlong)[0]
        remoteVec = linkLoc - revolveEndpoint

        upperDirec = linkLoc - mount
        upper = Vec(a=upperDirec.angle, l=upperLength)

        intersection = solveIntersection(upper+mount, gripperLength, ORIGIN, lowerLength)[1]
        lower = intersection
        gripper = upper + mount - lower

        l1 = Linkage(upper, mount)
        l2 = Linkage(gripper, lower)
        l3 = Linkage(lower)
        l4 = Linkage(remoteVec, revolveEndpoint)
        l5 = Linkage(revolveVec, revoluteLoc)

        f = Vec(a=-90, l=2.8)

        VarForce("weight", -90, l2, l2.ALONG(l2.vec.length/2) + l2.vec.perp().norm() * 0.015)

        PinJoint("joint1", l2, l2.END(), l1, l1.END())
        PinJoint("joint2", l2, l2.START(), l3, l3.END())
        PinJoint("lift", l1, l1.ALONG(remotingAlong), l4, l4.END())
        # PinJoint("lift", l3, l3.ALONG(remotingAlong), l4, l4.END())
        PinJoint("pivot", l4, l4.START(), l5, l5.END())


        GroundPin("upper", l1, l1.START())
        GroundPin("lower", l3, l3.START())
        GroundPin("rev", l5, l5.START())

        VarTorque("motorTorque", l5)  # change to l1 for upper arm torque
        # VarTorque("upperTorque", l1)  # change to l1 for upper arm torque

        weightGrams = 280
        results = SolveSystem([l1, l2, l3, l4, l5], {"weight": (weightGrams/1000)*9.8})
        scaling = 0.002
        l2.plot(scaling)
        l1.plot(scaling)
        l3.plot(scaling)
        l4.plot(scaling)
        l5.plot(scaling)
        ax = plt.gca()
        ax.set_aspect('equal', adjustable='box')

        # plt.show()
        ax.set(xlim=(-0.14, 0.10), ylim=(-0.08, 0.14))
        plt.savefig('animation4/frame' + str(thetaRev))

        plt.cla()
        resetSystem()

    fourcc = cv2.VideoWriter_fourcc(*'MP4V')
    out = cv2.VideoWriter('BasedOption280.mp4', fourcc, 20.0, (640, 480))

    for thetaRev in range(-180, 180):
        img = cv2.imread('animation4/frame' + str(thetaRev) + ".png")
        out.write(img)
    out.release()





    # torqueList.append(results[0]['motorTorque'])
    # resetSystem()
    #
    # torqueList = np.array(torqueList)
    # df = pd.DataFrame(torqueList)
    # df.to_csv('lowerTorqueCurve.csv')
    #
    # plt.plot(np.arange(-20, 70), -torqueList)
    # plt.grid()
    # plt.xlabel('Lower link angle (degrees)')
    # plt.ylabel('Motor torque (Nm)')
    # plt.title("Torque vs. position for 4 bar linkage")
    #
    # plt.savefig('torqueCurve')
    # plt.show()
    df = pd.DataFrame.from_dict(torqueList)
    df.to_csv('allForces.csv')
