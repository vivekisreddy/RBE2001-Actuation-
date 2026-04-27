from matplotlib import pyplot as plt
from math import degrees, radians, atan2, sin, cos, hypot, sqrt



class Vec:
    allInstances = []

    @classmethod
    def plotAll(cls):
        [plt.scatter(vec.x, vec.y) for vec in cls.allInstances]

    def __init__(self, x=None, y=None, length=None, l=1, angle=None, a=None):
        if angle is None and a is None:
            self.x = x
            self.y = y
            self.length = hypot(x, y)
            self.angle = degrees(atan2(y, x))
        else:
            self.length = length if l is None else l
            self.angle = angle if a is None else a
            self.x = round(cos(radians(self.angle)), 15) * float(self.length) # live floating point reaction
            self.y = round(sin(radians(self.angle)), 15) * float(self.length)
        Vec.allInstances.append(self)

    def __add__(self, other):
        return Vec(x=self.x + other.x, y=self.y + other.y)

    def __sub__(self, other):
        return Vec(x=self.x - other.x, y=self.y - other.y)

    def __mul__(self, other):
        return Vec(x=self.x * other, y=self.y * other)

    def __truediv__(self, other):
        return Vec(x=self.x / other, y=self.y / other)

    __rmul__ = __mul__

    def tup(self):
        return [self.x, self.y]

    def dot(self, other):
        return (self.x*other.x) + (self.y*other.y)

    def cross(self, other):
        return (self.x*other.y) - (self.y*other.x)

    def dist(self, other):
        return hypot(self.x-other.x, self.y-other.y)

    def rot(self, angle):
        return Vec(length=self.length, angle=self.angle + angle)

    def norm(self):
        return Vec(length=1, angle=self.angle)

    def perp(self):
        return Vec(-self.y, self.x)

    def asArr(self):
        return [self.x, self.y]

    def __str__(self):
        return f"({self.x}, {self.y}) - length {self.length}, angle {self.angle}"

def plotVecs(vecs):
    [plt.scatter(vec.x, vec.y) for vec in vecs]

def solveIntersection(vec1, l1, vec2, l2):
    vec = vec2 - vec1
    h = vec.dot(vec)
    w = h + l1 ** 2 - l2 ** 2
    s = max(4 * (l1 ** 2) * h - w ** 2, 0)
    return [((w * vec + vec.perp() * sqrt(s)) * 0.5 / h) + vec1, ((w * vec - vec.perp() * sqrt(s)) * 0.5 / h) + vec1]

ORIGIN = Vec(0, 0)

