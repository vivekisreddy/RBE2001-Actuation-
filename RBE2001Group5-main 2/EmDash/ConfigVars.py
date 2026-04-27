import sys

import numpy as np
from PyQt5 import QtWidgets
from PyQt5.QtCore import *
from PyQt5.QtGui import *
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QPushButton, QHBoxLayout, QLineEdit, QScrollArea, \
    QLayout, QSizePolicy
from PyQt5.QtChart import *

class EditableVar(QWidget):
    remove = pyqtSignal(object)
    updateVar = pyqtSignal(str)
    def __init__(self):
        super().__init__()
        self.layout = QHBoxLayout(self)
        self.layout.setContentsMargins(0, 0, 0, 0)

        self.removeButton = QPushButton("-")
        # self.removeButton.setStyleSheet("QPushButton{background-color : tomato;}")
        self.removeButton.setStyleSheet("QPushButton { background-color : indianred; }")
        self.removeButton.setFixedWidth(30)
        self.layout.addWidget(self.removeButton, 1)

        self.varName = QLineEdit()
        self.varName.setFont(QFont(None, 12, QFont.Bold))
        self.layout.addWidget(self.varName, 2)

        self.varValue = QLineEdit()
        self.layout.addWidget(self.varValue, 2)

        self.varValue.editingFinished.connect(self.onValEnter)
        self.varValue.setValidator(QDoubleValidator())

        # self.varName.editingFinished.connect(self.onVarEnter)
        self.varName.setValidator(QRegExpValidator(QRegExp("^[a-zA-Z].[a-zA-Z0-9]*$")))
        self.setSizePolicy(QSizePolicy.Fixed, QSizePolicy.Fixed)
        self.setMinimumHeight(50)
        self.setMaximumHeight(50)

        self.removeButton.pressed.connect(self.removeEmit)
        # self.show()

    def removeEmit(self):
        self.remove.emit(self)

    def keyPressEvent(self, event):
        print(event.key())
        if event.key() == 9:
            self.varValue.setFocus()
        if event.key() == 16777220:
            self.setFocus()


    def onValEnter(self):
        val = QDoubleValidator()
        if val.validate(self.varValue.text(), 0)[0] == QValidator.Acceptable:
            self.updateVar.emit(self.varName.text() + ":" + self.varValue.text())
            # print("hi")
        else:
            QApplication.beep()

    def onVarEnter(self):
        val = QRegExpValidator(QRegExp("^[a-zA-Z]+$"))
        if val.validate(self.varName.text(), 0)[0] == QValidator.Acceptable:
            # self.setFocus()
            pass
        else:
            QApplication.beep()

class VarList(QWidget):
    varChanged = pyqtSignal(str)
    def __init__(self):
        super().__init__()
        self.scrollLayout = QVBoxLayout()
        self.scrollLayout.setSpacing(0)

        self.scroll = QtWidgets.QScrollArea(self)
        widget = QtWidgets.QWidget()

        self.vars = []
        for i in range(8):
            newVar = EditableVar()
            self.vars.append(newVar)
            self.scrollLayout.addWidget(newVar)
            newVar.remove.connect(self.removeVar)
            newVar.updateVar.connect(self.updateVar)

        self.addButton = QPushButton("+")
        self.addButton.setStyleSheet("QPushButton { background-color : forestgreen; }")
        self.addButton.pressed.connect(self.addVar)
        self.scrollLayout.addWidget(self.addButton)

        widget.setLayout(self.scrollLayout)
        self.scroll.setWidget(widget)
        self.scroll.setWidgetResizable(True)
        self.layout = QVBoxLayout(self)
        self.layout.addWidget(self.scroll, 1)
        self.scroll.setSizePolicy(QSizePolicy.Minimum, QSizePolicy.Minimum)
        # self.layout.setSizeConstraint(QLayout.SetMinimumSize)
        self.layout.addWidget(QWidget())
        self.scrollLayout.setAlignment(Qt.AlignTop)


        # self.setGeometry(300, 300, 300, 150)
        # self.show()

    def updateVar(self, event):
        print(event)
        self.varChanged.emit(event)

    def addVar(self):
        newVar = EditableVar()
        newVar.remove.connect(self.removeVar)
        self.vars.append(newVar)
        self.scrollLayout.insertWidget(len(self.vars) - 1, newVar)

    def removeVar(self, toRemove):
        oldVar = self.vars.pop(self.scrollLayout.indexOf(toRemove))
        self.scrollLayout.removeWidget(oldVar)
        oldVar.close()



if __name__ == '__main__':
    app = QApplication(sys.argv)
    # app.setStyle('QtCurve')
    win = VarList()
    win.show()
    sys.exit(app.exec_())