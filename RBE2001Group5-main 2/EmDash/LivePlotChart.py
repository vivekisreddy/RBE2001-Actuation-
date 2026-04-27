# Copyright (C) 2022 The Qt Company Ltd.
# SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause
# FastPlotLib lmao

import random
import sys
import time
from enum import Enum

import numpy as np
from PyQt5 import QtWidgets
from PyQt5.QtCore import *
from PyQt5.QtGui import *
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout
from PyQt5.QtChart import *

class ChartMode(Enum):
    SCROLL = 1
    STRETCH = 2
    STATIC = 3

class LivePlotChart(QChart):
    def __init__(self, mainWidget, parent=None, startTime=0, timeRange=(0, 10), dataRange=(-10, 10), mode=ChartMode.SCROLL, dataNames=['data1', 'data2'], dataColors=[Qt.blue, Qt.red], dataStyles=[Qt.PenStyle.SolidLine, Qt.PenStyle.DotLine]):
        super().__init__(parent, Qt.WindowFlags())
        self.mode = mode
        self.mainWidget = mainWidget

        self.setAnimationOptions(QChart.NoAnimation)

        self.time = startTime
        self.seriesList = [QLineSeries(self) for data in dataNames]
        # for index, datapoint in enumerate(self.data):
        #     self.seriesList[index].append(self.time, datapoint)

        for index, series in enumerate(self.seriesList):
            pen = QPen(dataColors[index])
            pen.setWidth(3)
            pen.setStyle(dataStyles[index])
            series.setPen(pen)
            series.setName(dataNames[index])

        [self.addSeries(series) for series in self.seriesList]

        self.baseTimeRange = timeRange[1] - timeRange[0]
        self.baseDataRange = dataRange
        self.timeAxis = QValueAxis()
        self.dataAxis = QValueAxis()
        self.addAxis(self.timeAxis, Qt.AlignBottom)
        self.addAxis(self.dataAxis, Qt.AlignLeft)

        [series.attachAxis(self.timeAxis) for series in self.seriesList]
        [series.attachAxis(self.dataAxis) for series in self.seriesList]
        self.timeAxis.setTickCount(5)
        self.timeAxis.setRange(*timeRange)
        self.dataAxis.setRange(*dataRange)

        self.startTime = time.time()

        #
        # self.timer = QTimer()
        # self.timer.timeout.connect(self.test)
        # self.timer.setInterval(50)
        # self.timer.start()
        #
        # self.modetimer = QTimer()
        # self.modetimer.timeout.connect(self.switchMode)
        # self.modetimer.setInterval(5000)
        # self.modetimer.start()

        self.frameTimer = QTimer()
        self.frameTimer.timeout.connect(self.advanceTime)
        self.frameTimer.setInterval(6)
        self.frameTimer.start()


    def test(self):
        self.addAlignedPoints(self.time + 1, [(random.random() - 0.5) * 50, (random.random() - 0.5) * 20], updateAttribs=True)
        self.autoZoomDataRange()

    # def test2(self):
    #     self.addSinglePoint(self.time + 1, (random.random() - 0.5) * 50, 2)
    #     self.autoZoomDataRange()

    def advanceTime(self):
        self.time = time.time() - self.startTime
        match self.mode:
            case ChartMode.SCROLL:
                self.timeAxis.setRange(self.time - self.baseTimeRange, self.time)
                # for series in self.seriesList: # segfaults. no idea why. gonna just eat the mem leaks ig?
                #     if series.at(-1).x() < (self.timeAxis.min() - (self.baseTimeRange * 3)):
                #         series.remove(-1)
            case ChartMode.STRETCH:
                self.timeAxis.setRange(self.timeAxis.min(), self.time)
            case ChartMode.STATIC:
                pass

    def switchMode(self):
        if self.mode == ChartMode.SCROLL:
            self.mode = ChartMode.STRETCH
        else:
            self.mode = ChartMode.SCROLL

    def addAlignedPoints(self, timestamp, data, activeData=None, updateAttribs=False, dataNames=['data1', 'data2'], dataColors=[Qt.blue, Qt.red, Qt.green, Qt.yellow, Qt.magenta], dataStyles=[Qt.PenStyle.SolidLine, Qt.PenStyle.DotLine, Qt.PenStyle.SolidLine, Qt.PenStyle.SolidLine, Qt.PenStyle.SolidLine]):
        # print(data)
        # self.mainWidget.blockSignals(True)
        timestamp = timestamp - self.startTime

        if updateAttribs:
            for index, _ in enumerate(dataNames):
                if index >= len(self.seriesList):
                    self.newSeries(dataNames[index % len(dataNames)], dataColors[index % len(dataColors)], dataStyles[index % len(dataStyles)])
            # if len(dataNames) < len(self.seriesList):
            #     for index in range(len(dataNames), len(self.seriesList)):
            #         self.removeSeries(self.seriesList[index])
            #         self.serie
            #         self.seriesList.pop(index)
            for index, series in enumerate(self.seriesList):
                pen = QPen(dataColors[index % len(dataColors)])
                pen.setWidth(3)
                pen.setStyle(dataStyles[index % len(dataStyles)])
                series.setPen(pen)
                series.setName(dataNames[index % len(dataNames)])

        if activeData is not None:
            for index, isActive in enumerate(activeData):
                series = self.seriesList[index]
                series.setVisible(isActive)

        for index, datapoint in enumerate(data):
            self.seriesList[index].append(timestamp, float(datapoint))
            i = 0
            while i+1 < len(self.seriesList):
                if self.seriesList[index].at(i+1).x() < self.timeAxis.min(): #surprise fun segfault that will help us later
                    self.seriesList[index].remove(i)
                i += 1

        # match self.mode:
        #     case ChartMode.SCROLL:
        #         self.timeAxis.setRange(self.time - self.baseTimeRange, self.time)
        #         # for series in self.seriesList: # segfaults. no idea why. gonna just eat the mem leaks ig?
        #         #     if series.at(-1).x() < (self.timeAxis.min() - (self.baseTimeRange * 3)):
        #         #         series.remove(-1)
        #     case ChartMode.STRETCH:
        #         self.timeAxis.setRange(self.timeAxis.min(), self.time)
        #     case ChartMode.STATIC:
        #         pass
        # self.mainWidget.blockSignals(False)

    def addSinglePoint(self, timestamp, data, index, dataName='NewData', dataColor=QColor(51,205,50), dataStyle=Qt.PenStyle.SolidLine):
        # print(data)
        # self.mainWidget.blockSignals(True)

        # self.time = timestamp
        timestamp = timestamp - self.startTime
        if index >= len(self.seriesList):
            self.newSeries(dataName, dataColor, dataStyle)
        self.seriesList[index].append(timestamp, data)
        # match self.mode:
        #     case ChartMode.SCROLL:
        #         self.timeAxis.setRange(self.time - self.baseTimeRange, self.time)
        #         # for series in self.seriesList: # segfaults. no idea why. gonna just eat the mem leaks ig?
        #         #     if series.at(-1).x() < (self.timeAxis.min() - (self.baseTimeRange * 3)):
        #         #         series.remove(-1)
        #     case ChartMode.STRETCH:
        #         self.timeAxis.setRange(self.timeAxis.min(), self.time)
        #     case ChartMode.STATIC:
        #         pass
        # self.mainWidget.blockSignals(False)


    def newSeries(self, dataName='NewData', dataColor=Qt.red, dataStyle=Qt.PenStyle.SolidLine):
        newSeries = QLineSeries(self)
        self.addSeries(newSeries)
        self.seriesList.append(newSeries)
        newSeries.attachAxis(self.timeAxis)
        newSeries.attachAxis(self.dataAxis)
        pen = QPen(dataColor)
        pen.setWidth(3)
        pen.setStyle(dataStyle)
        newSeries.setPen(pen)
        newSeries.setName(dataName)

    def autoZoomDataRange(self, max=True, min=True):
        maxClipping = False
        minClipping = False
        for series in self.seriesList:
            if series.isVisible():
                for index in range(0, series.count()):
                    y = series.at(index).y()
                    if y > self.dataAxis.max():
                        if max:
                            self.dataAxis.setRange(self.dataAxis.min(), y)
                        else:
                            maxClipping = True
                    if y < self.dataAxis.min():
                        if min:
                            self.dataAxis.setRange(y, self.dataAxis.max())
                        else:
                            minClipping = True
        return [maxClipping, minClipping]

    def reset(self):
        [series.clear() for series in self.seriesList]
        self.timeAxis.setRange(0, self.baseTimeRange)
        self.dataAxis.setRange(*self.baseDataRange)


class LivePlot(QWidget):
    def __init__(self, title='Live Chart', startTime=0, timeRange=(-0, 2), dataRange=(-100, 100), mode=ChartMode.SCROLL, dataNames=['data1', 'data2'], dataColors=[QColor(254,69,0), QColor(28,144,255), QColor(51,205,50)], dataStyles=[Qt.PenStyle.SolidLine, Qt.PenStyle.DotLine]):
        super().__init__()

        self.chart = LivePlotChart(self, startTime=startTime, timeRange=timeRange, dataRange=dataRange, mode=mode, dataNames=dataNames, dataColors=dataColors, dataStyles=dataStyles)
        self.chart.setTitle(title)
        self.chart.setTitleFont(QFont("CMU Sans Serif", 16, QFont.Bold))
        self.chart.legend().setFont(QFont("CMU Sans Serif", 15, QFont.Bold))
        self.chart.setAnimationOptions(QChart.NoAnimation)

        self.chartView = QChartView(self.chart)
        self.chartView.setRenderHint(QPainter.Antialiasing)

        self.layout = QVBoxLayout(self)
        self.layout.addWidget(self.chartView)
        self.layout.setContentsMargins(0, 0, 0, 0)
        self.chart.layout().setContentsMargins(0, 0, 0, 0)


if __name__ == '__main__':
    app = QApplication(sys.argv)
    # app.setStyle('QtCurve')
    win = LivePlot()
    win.show()
    sys.exit(app.exec_())



