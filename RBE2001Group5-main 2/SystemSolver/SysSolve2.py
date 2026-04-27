import numpy as np
import matplotlib.pyplot as plt
from Vec import *
import matplotlib.patches as patches

def force360(angle):
    if angle < 0:
        return 360 + angle
    return angle

def curlArrow(loc, size, theta, rot=0, text=None):
    arrowhead = Vec(l=size/2, a=rot-25 if theta > 0 else rot+25)
    arrowdirection = arrowhead.perp().norm()*0.0001*(1 if theta<0 else 1)
    arrowhead += loc
    if theta > 0:
        plt.gca().add_patch(patches.Arc(loc.tup(), size, size, theta2=theta, linewidth=2, angle=rot-theta-25))
        plt.arrow(arrowhead.x, arrowhead.y, arrowdirection.x, arrowdirection.y)
        textLoc = Vec(l=size, a=rot - theta - 20) + loc
    else:
        plt.gca().add_patch(patches.Arc(loc.tup(), size, size, theta1=theta, theta2=0, linewidth=2, angle=rot-theta+25))
        plt.arrow(arrowhead.x, arrowhead.y, -arrowdirection.x, -arrowdirection.y)
        textLoc = Vec(l=size*1.2, a=rot - theta + 25) + loc
    # plt.scatter(textLoc.x, textLoc.y, marker="o")
    if text is not None:
        plt.text(textLoc.x, textLoc.y, text, bbox=dict(facecolor='white', alpha=0.7, linewidth=0), horizontalalignment='center', verticalalignment='center')

def reversedArrow(loc, x, y):
    if Vec(x, y).length < 0.0045:
        newLen = Vec(x, y).norm()*0.0045
        plt.arrow(loc.x - newLen.x, loc.y - newLen.y, newLen.x, newLen.y, length_includes_head=True)
    else:
        plt.arrow(loc.x-x, loc.y-y, x, y, length_includes_head=True)

class Force:
    def __init__(self, location, var=None, coeff=None, num=None):
        self.loc = location
        if num is not None:
            self.num = num
            self.numerical = True
        else:
            self.var = var
            self.coeff = coeff
            self.numerical = False

class FreeBodyDiagram:
    def __init__(self):
        self.xForces = []
        self.yForces = []
        self.moments = []

    def addXForce(self, force):
        self.xForces.append(force)

    def addYForce(self, force):
        self.yForces.append(force)

    def addMoment(self, moment):
        self.moments.append(moment)

    def plot(self, forceScale=1, momentRot=0, origin=Vec(0, 0)):
        for index, xForce in enumerate(self.xForces):
            yForce = self.yForces[index]
            if xForce.numerical:
                reversedArrow(xForce.loc, xForce.num*forceScale, yForce.num*forceScale)
            else:
                if SystemSolution is not {}:
                    reversedArrow(xForce.loc, SystemSolution[xForce.var]*forceScale*xForce.coeff, SystemSolution[yForce.var]*forceScale*yForce.coeff)
                else:
                    reversedArrow(xForce.loc, forceScale*xForce.coeff, forceScale*yForce.coeff)
        for moment in self.moments:
            if moment.numerical:
                curlArrow(origin, 0.02, moment.num*400, momentRot)
                # plt.gca().add_patch(patches.FancyArrowPatch(Vec(a=0, l=forceScale).tup(), Vec(a=moment.num*10*forceScale, l=forceScale).tup(), connectionstyle="arc3,rad=.5"))
            else:
                if SystemSolution is not {}:
                    curlArrow(origin, 0.02, SystemSolution[moment.var]*400, momentRot, text=str(round(SystemSolution[moment.var], 3)) + " Nm")
                else:
                    curlArrow(origin, 0.02, 70, momentRot)

    def getEquations(self, origin=Vec(0, 0)):
        # sum of forces in x direction equals zero:
        xSum = 0
        xDict = {}
        for force in self.xForces:
            if force.numerical: xSum += -force.num
            else: xDict[force.var] = force.coeff
        xEq = [xDict, xSum]

        ySum = 0
        yDict = {}
        for force in self.yForces:
            if force.numerical: ySum += -force.num
            else: yDict[force.var] = force.coeff
        yEq = [yDict, ySum]

        momentSum = 0
        momentDict = {}
        for force in self.xForces:
            if force.numerical: momentSum += -(force.num * (force.loc-origin).y)
            else: momentDict[force.var] = -force.coeff * (force.loc-origin).y
        for force in self.yForces:
            if force.numerical: momentSum += (force.num * (force.loc-origin).x)
            else: momentDict[force.var] = force.coeff * (force.loc-origin).x
        for moment in self.moments:
            if moment.numerical: momentSum += -moment.num
            else: momentDict[moment.var] = moment.coeff
        momentEq = [momentDict, momentSum]

        return [xEq, yEq, momentEq]


class Linkage(FreeBodyDiagram):
    def __init__(self, vec, origin=Vec(0, 0)):
        super().__init__()
        self.origin = origin
        self.vec = vec
        self.joints = []

    def START(self):
        return self.origin

    def END(self):
        return self.vec + self.origin

    def ALONG(self, dist):
        return (self.vec.norm() * dist) + self.origin

    def plot(self, forceScale=1):
        super().plot(forceScale, momentRot=self.vec.angle, origin=self.origin)
        plt.plot([self.START().x, self.END().x], [self.START().y, self.END().y], marker='o')

    def getEquations(self):
        return super().getEquations(self.origin)
    # def moveOrigin(self, newOrigin):
    #     delta = newOrigin -


SystemVars = []
SystemSolution = {}

def resetSystem():
    SystemVars.clear()
    SystemSolution.clear()

def PinJoint(name, link1, pos1, link2, pos2):
    x = name + "x"
    y = name + "y"
    SystemVars.append(x)
    SystemVars.append(y)

    link1.addXForce(Force(pos1, var=x, coeff=1))
    link1.addYForce(Force(pos1, var=y, coeff=1))

    link2.addXForce(Force(pos2, var=x, coeff=-1))
    link2.addYForce(Force(pos2, var=y, coeff=-1))

def KnownForce(vec, link, pos):
    link.addXForce(Force(pos, num=vec.x))
    link.addYForce(Force(pos, num=vec.y))

def VarForce(name, angle, link, pos):
    SystemVars.append(name)
    direction = Vec(a=angle)
    link.addXForce(Force(pos, var=name, coeff=direction.x))
    link.addYForce(Force(pos, var=name, coeff=direction.y))

def GroundPin(name, link, pos):
    x = name + "x"
    y = name + "y"
    SystemVars.append(x)
    SystemVars.append(y)

    link.addXForce(Force(pos, var=x, coeff=1))
    link.addYForce(Force(pos, var=y, coeff=1))

def KnownTorque(magnitude, link):
    link.addMoment(Force(Vec(0, 0), num=magnitude))

def VarTorque(name, link):
    SystemVars.append(name)
    link.addMoment(Force(Vec(0, 0), var=name, coeff=1))

def SolveSystem(links, defVars={}):
    equations = []
    for link in links:
        equations += link.getEquations()
    for var, num in defVars.items():
        equations.append([{var: 1}, num])
    a = []
    b = []
    for eq in equations:
        b.append(eq[1])
        symbolic = eq[0]
        eqA = []
        for symbol in SystemVars:
            if symbol in symbolic:
                eqA.append(symbolic[symbol])
            else:
                eqA.append(0)
        a.append(eqA)
    a = np.array(a)
    b = np.array(b)
    # print(a)
    # print(b)
    solution, residuals, rank, s = np.linalg.lstsq(a, b, rcond=None)  #, rcond=None , residuals, rank, s
    verification = np.allclose(np.dot(a, solution), b)
    solutionDict = {var: solution[index] for index, var in enumerate(SystemVars)}
    SystemSolution.update(solutionDict)
    return [solutionDict, verification]



if __name__ == '__main__':
    rVec = Vec(a=110, l=0.075)  # A from O
    gVec = Vec(a=180, l=0.045)  # C from O
    B = solveIntersection(gVec, 0.09, rVec, 0.045)[0]
    lVec = B - gVec  # B from C
    tVec = B - rVec  # B from A
    right = Linkage(rVec)
    left = Linkage(lVec, gVec)
    top = Linkage(tVec, rVec)

    f = Vec(a=-180, l=10)

    # VarForce("weight", -90, l2, l2.ALONG(l2.vec.length/2) + l2.vec.perp().norm() * 0.015)
    KnownForce(f, top, top.ALONG(top.vec.length/2))

    PinJoint("a", right, right.END(), top, top.START())
    PinJoint("b", top, top.END(), left, left.END())

    GroundPin("o", right, right.START())
    GroundPin("c", left, left.START())

    VarTorque("motorTorque", right)  # change to l1 for upper arm torque

    results = SolveSystem([top, left, right])
    scaling = 0.0008
    top.plot(scaling)
    left.plot(scaling)
    right.plot(scaling)
    plt.show()
    # print(results[0])
    # print(results[1])   # whether or not system was setup correctly

