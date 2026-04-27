import copy
import time

import serial
import serial.tools.list_ports
import re

from PyQt5.QtCore import pyqtSignal, QObject


class Arduino:
    # readFinished = pyqtSignal()
    def __init__(self):
        self.arduino = None
        port = list(serial.tools.list_ports.comports())
        for p in port:
            if p.manufacturer != None and (p.manufacturer.startswith('Arduino') or p.manufacturer.startswith('Pololu')):
                print("Arduino Found")
                self.arduino = serial.Serial(port=p.device, baudrate=115200, timeout=.1)
        if (self.arduino == None):
            print("Arduino controller not connected")

        self.dataDict = {}
        self.dataRegEx = re.compile("[A-Za-z0-9]+:+")
        self.readFinished = True

    def rx(self):
        self.readFinished = False
        # self.arduino.flushInput()
        # self.arduino.reset_input_buffer()
        data = self.arduino.readline()
        data = data.decode()
        # print(repr(data))
        if self.dataRegEx.search(data):
            dataPoints = data.split(",")
            for dataPoint in dataPoints:
                if self.dataRegEx.search(dataPoint):
                    dataSplits = dataPoint.split(":")
                    self.dataDict[dataSplits[0]] = dataSplits[1].rstrip()
        # print(self.dataDict)
        self.readFinished = True
        # self.readFinished.emit()
        # self.arduino.reset_input_buffer()
        return data



    def tx(self, sendStr):
        self.arduino.write((sendStr + "\n").encode())

if __name__ == '__main__':
    # port = list(serial.tools.list_ports.comports())
    # for p in port:
    #     print(p.manufacturer)
    arduino = Arduino()
    while(True):
        print(repr(arduino.rx()))
        # arduino.tx("700")