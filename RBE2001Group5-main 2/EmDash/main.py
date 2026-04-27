import numpy as np

import random
import sys
import time
from enum import Enum

import numpy as np
import pandas as pd
from datetime import datetime
from PyQt5 import QtWidgets
from PyQt5.QtCore import *
from PyQt5.QtGui import *
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QHBoxLayout, QPushButton, QLineEdit
from PyQt5.QtChart import *

import ArduinoComms
import LivePlotChart
from LivePlotChart import LivePlot
from SerialMonitor import SerialMonitor
from ConfigVars import VarList

#TODO:
#   adding additional vars doesn't (they don't then send)
#   it still segfaults if it gets data after or stop recieving data lmaooooooo
#   multiple graphs, xy mode, etc.
#   make autoscaling based
#   chart pause mode, triggering, and memory (so like only update when things actually change)


class OverallWindow(QWidget):

    def __init__(self):
        super().__init__()
        self.arduino = ArduinoComms.Arduino()


        self.rightLayout = QVBoxLayout()

        self.varList = VarList()
        self.varList.varChanged.connect(self.arduino.tx)
        self.rightLayout.addWidget(self.varList)

        self.serialMonitor = SerialMonitor()
        self.serialMonitor.transmitSignal.connect(self.arduino.tx)
        self.rightLayout.addWidget(self.serialMonitor)


        self.hLayout = QHBoxLayout(self)

        self.leftLayout = QVBoxLayout()
        self.leftLayout.setContentsMargins(0, 0, 0, 0)
        self.leftLayout.setSpacing(5)

        self.chartVButtonsLayout = QVBoxLayout()
        self.chartVButtonsLayout.setContentsMargins(0, 0, 0, 0)
        self.doAutoscaleMax = True
        self.doAutoscaleMin = True

        chartVControlsWidth = 50
        self.yAxisMax = QLineEdit()
        self.yAxisMax.setPlaceholderText("Y-max")
        self.yAxisMax.setValidator(QDoubleValidator())
        self.yAxisMax.editingFinished.connect(self.lockYMax)

        self.yAxisMax.setMinimumWidth(chartVControlsWidth)
        self.chartVButtonsLayout.addWidget(self.yAxisMax)

        self.resetYButton = QPushButton("Auto")
        self.resetYButton.pressed.connect(self.resetYRange)
        self.resetYButton.setMinimumWidth(chartVControlsWidth)
        self.chartVButtonsLayout.addWidget(self.resetYButton)
        self.lockYButton = QPushButton("Man.")
        self.lockYButton.pressed.connect(self.freezeYRange)
        self.lockYButton.setMinimumWidth(chartVControlsWidth)
        self.chartVButtonsLayout.addWidget(self.lockYButton)

        self.yAxisMin = QLineEdit()
        self.yAxisMax.setPlaceholderText("Y-min")
        self.yAxisMin.setValidator(QDoubleValidator())
        self.yAxisMin.editingFinished.connect(self.lockYMin)
        self.yAxisMin.setMinimumWidth(chartVControlsWidth)
        self.chartVButtonsLayout.addWidget(self.yAxisMin)

        self.chartLayout = QHBoxLayout()
        self.chartLayout.addLayout(self.chartVButtonsLayout, 1)

        self.plotChart = LivePlot(dataNames=[])
        # self.hLayout.addWidget(self.plotChart, 2)
        self.chartLayout.addWidget(self.plotChart, 15)
        self.leftLayout.addLayout(self.chartLayout)

        self.chartHButtonsLayout = QHBoxLayout()

        self.chartStretchButton = QPushButton("STRETCH")
        self.chartStretchButton.pressed.connect(self.chartStretch)
        self.chartHButtonsLayout.addWidget(self.chartStretchButton)

        self.chartScrollButton = QPushButton("SCROLL")
        self.chartScrollButton.pressed.connect(self.chartScroll)
        self.chartHButtonsLayout.addWidget(self.chartScrollButton)

        self.chartTimeAdjust = QLineEdit()
        self.chartTimeAdjust.setPlaceholderText("Time window (s)")
        self.chartTimeAdjust.setValidator(QDoubleValidator())
        self.chartTimeAdjust.editingFinished.connect(self.adjustTime)
        self.chartHButtonsLayout.addWidget(self.chartTimeAdjust)

        self.dataframe = pd.DataFrame()
        self.saveButton = QPushButton("Save (CSV)")
        self.saveButton.pressed.connect(self.saveCSV)
        self.chartHButtonsLayout.addWidget(self.saveButton)

        self.csvFileName = QLineEdit()
        self.csvFileName.setPlaceholderText("CSV file name")
        self.csvFileName.setText("logFile")
        self.csvFileName.setValidator(QRegExpValidator(QRegExp("^[a-zA-Z0-9_ -]+$")))
        self.chartHButtonsLayout.addWidget(self.csvFileName)

        self.leftLayout.addLayout(self.chartHButtonsLayout)

        self.hLayout.addLayout(self.leftLayout, 3)
        self.hLayout.addLayout(self.rightLayout, 2)

        self.commsTimer = QTimer()
        self.commsTimer.timeout.connect(self.updateComms)
        self.commsTimer.setInterval(10)
        self.commsTimer.start()

    def lockYMax(self):
        print('hi')
        if self.yAxisMax.text is not '':
            self.doAutoscaleMax = False
            self.plotChart.chart.dataAxis.setRange(self.plotChart.chart.dataAxis.min(), float(self.yAxisMax.text()))
        else:
            self.doAutoscaleMax = True

    def lockYMin(self):
        if self.yAxisMin.text is not '':
            self.doAutoscaleMin = False
            self.plotChart.chart.dataAxis.setRange(float(self.yAxisMin.text()), self.plotChart.chart.dataAxis.max())
        else:
            self.doAutoscaleMin = True

    def resetYRange(self):
        self.plotChart.chart.dataAxis.setRange(0, 1)
        self.doAutoscaleMax = True
        self.doAutoscaleMin = True

    def freezeYRange(self):
        self.yAxisMax.setText(str(self.plotChart.chart.dataAxis.max()))
        self.yAxisMin.setText(str(self.plotChart.chart.dataAxis.min()))
        self.lockYMax()
        self.lockYMin()

    def saveCSV(self):
        self.dataframe.to_csv(self.csvFileName.text() + ".csv")

    def adjustTime(self):
        self.plotChart.chart.baseTimeRange = float(self.chartTimeAdjust.text())
        self.chartTimeAdjust.clear()

    def chartStretch(self):
        self.plotChart.chart.mode = LivePlotChart.ChartMode.STRETCH

    def chartScroll(self):
        self.plotChart.chart.mode = LivePlotChart.ChartMode.SCROLL

    def updateComms(self):
        if self.arduino.readFinished:
            newText = self.arduino.rx()
            dataDict = self.arduino.dataDict
            csvDict = {'Timestamp': time.time()}
            csvDict.update(dataDict)
            self.dataframe = self.dataframe._append(csvDict, ignore_index=True)
            self.serialMonitor.updateComms(newText, dataDict)
            if newText != "":
                # plotDict = self.serialMonitor.newStatic.getDict()
                # print(plotDict)
                toPlot = self.serialMonitor.newStatic.getActive()
                self.plotChart.chart.addAlignedPoints(time.time(), activeData=toPlot, data=list(dataDict.values()), dataNames=list(dataDict.keys()), updateAttribs=True)
                self.plotChart.chart.autoZoomDataRange(min=self.doAutoscaleMin, max=self.doAutoscaleMax)
                # print(self.doAutoscaleMax)

if __name__ == '__main__':
    app = QApplication(sys.argv)
    # app.setStyle('QtCurve')
    win = OverallWindow()
    win.show()
    sys.exit(app.exec_())
