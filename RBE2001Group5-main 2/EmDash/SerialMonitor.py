import random
import sys
import time
from enum import Enum

import numpy as np
from PyQt5 import QtWidgets
from PyQt5.QtCore import *
from PyQt5.QtGui import *
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QPlainTextEdit, QLineEdit, QTabWidget, QSizePolicy, \
    QGridLayout, QLabel, QCheckBox
from PyQt5.QtChart import *

import ArduinoComms


def formatDict(toFormat):
    formatString = str(toFormat)
    formatString = formatString.replace("{", "").replace("}", "")
    formatString = formatString.replace("'", "")
    return formatString.replace(", ", "\n")

class CheckBoxList(QWidget):
    def __init__(self):
        super().__init__()
        self.scrollLayout = QVBoxLayout()
        self.scrollLayout.setSpacing(0)

        self.scroll = QtWidgets.QScrollArea(self)
        widget = QtWidgets.QWidget()
        widget.setLayout(self.scrollLayout)
        self.scroll.setWidget(widget)
        self.scroll.setWidgetResizable(True)
        self.layout = QVBoxLayout(self)
        self.layout.addWidget(self.scroll, 1)
        self.scroll.setSizePolicy(QSizePolicy.Minimum, QSizePolicy.Minimum)
        # self.layout.setSizeConstraint(QLayout.SetMinimumSize)
        self.layout.addWidget(QWidget())
        self.scrollLayout.setAlignment(Qt.AlignTop)

        self.widgetList = []
        self.dataDict = {}

    def setDict(self, data):
        self.dataDict = data
        # print(self.scrollLayout.count())
        for index, key in enumerate(data):
            if index < self.scrollLayout.count():
                self.widgetList[index].setText((key + ": " + str(data[key])))
            else:
                newWidget = QCheckBox((key + ": " + str(data[key])))
                self.scrollLayout.addWidget(newWidget)
                self.widgetList.append(newWidget)
        if len(data) < self.scrollLayout.count():
            for index in range(len(data), self.scrollLayout.count()):
                toRemove = self.widgetList[index]
                self.scrollLayout.removeWidget(toRemove)
                self.widgetList.pop(index)
                toRemove.close()

    def getDict(self):
        return {key: self.dataDict[key] for index, key in enumerate(self.dataDict) if self.widgetList[index].isChecked()}

    def getActive(self):
        return [widget.isChecked() for widget in self.widgetList]

class SerialMonitor(QWidget):
    transmitSignal = pyqtSignal(str)
    def __init__(self):
        super().__init__()
        self.layout = QVBoxLayout(self)

        self.constantFeed = QPlainTextEdit()
        # self.textWidget.setEnabled(False)
        self.constantFeed.setPlainText("")
        # self.layout.addWidget(self.constantFeed)
        self.constantFeed.setReadOnly(True)
        # self.constantFeed.mousePressEvent.connect(self.clearScroll)
        # self.textWidget.setCenterOnScroll(True)
        self.scrollBar = self.constantFeed.verticalScrollBar()
        self.prevScroll = self.scrollBar.value()
        self.autoScroll = True
        self.scrollBar.sliderPressed.connect(self.disableSlider)
        self.scrollBar.sliderReleased.connect(self.enableSlider)
        self.constantFeed.setLineWrapMode(0)

        # self.staticTelem = QPlainTextEdit()
        # self.staticTelem.setReadOnly(True)
        # self.staticTelem.setLineWrapMode(0)
        self.newStatic = CheckBoxList()

        self.tabs = QTabWidget()
        self.tabs.addTab(self.constantFeed, "Raw Serial")
        # self.tabs.addTab(self.staticTelem, "Live Data")
        self.tabs.addTab(self.newStatic, "Live Data")
        self.tabs.setTabPosition(QTabWidget.North)
        self.layout.addWidget(self.tabs)

        self.sendLine = QLineEdit()
        self.sendLine.editingFinished.connect(self.sendString)
        self.sendLine.setPlaceholderText("Send to arduino")
        self.layout.addWidget(self.sendLine)

    def clearScroll(self):
        self.constantFeed.setPlainText("")

    def disableSlider(self):
        self.autoScroll = False

    def enableSlider(self):
        self.autoScroll = True

    def updateComms(self, newText, dataDict):
        # newText = self.arduino.rx()
        # print(formatDict(dataDict))
        scrollBarAtBottom = self.scrollBar.value() >= self.scrollBar.maximum()
        self.prevScroll = self.scrollBar.value()
        # print(str(self.scrollBar.value()) + " > " + str(self.scrollBar.maximum()))
        self.constantFeed.appendPlainText(repr(newText))
        # self.staticTelem.setPlainText(formatDict(dataDict))
        self.newStatic.setDict(dataDict)
        if scrollBarAtBottom and self.autoScroll:
            self.constantFeed.ensureCursorVisible()
            self.constantFeed.moveCursor(QTextCursor.End)

    def sendString(self):
        self.transmitSignal.emit(self.sendLine.text())
        self.sendLine.clear()

if __name__ == '__main__':
    app = QApplication(sys.argv)
    # app.setStyle('QtCurve')
    win = CheckBoxList()
    win.setDict({'A': 1, 'B': 2, 'C': 3})
    win.show()
    sys.exit(app.exec_())