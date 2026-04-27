#include "EmDash.h"

String configVarNames[18] = {String("Target"), String("cmPerTick"), String("trackWidth"),
                             String("aO"), String("bG"), String("bO"),
                             String("aG"), String("x"), String("y"),
                             String("moveP"), String("turnP"), String("doMove"),
                             String("doHome"), String("gripperTarget"), String("kP"),
                             String("deadband"), String("state"), String("stateCtrl")};

double configVarValues[18] = {-72, 0.0150723051799, 13.8556,
                          0.2, 0.9, 0.08,
                          0.08, 10, 10,
                          20, 35, 0,
                          0, 0, 9, 169, 0, 0};

double configVar(String varName){ //please ignore these crimes against the concept of header files
    foreach(i, configVarNames){
        if (configVarNames[i].equals(varName)){
            return configVarValues[i];
        }
    }
    return 0;
}

void setConfigVar(String varName, double val){ //please`ignore these crimes against the concept of header files
    foreach(i, configVarNames){
        if (configVarNames[i].equals(varName)){
            configVarValues[i] = val;
        }
    }
}

void updateDash(){
    if (Serial.available() > 0) {
        String receivedString = Serial.readStringUntil('\n');
        int seperator = receivedString.indexOf(":");
        if (seperator > -1){
            String varName = receivedString.substring(0, seperator);
            String varVal = receivedString.substring(seperator+1);
            foreach(i, configVarNames){
                if (configVarNames[i].equals(varName)){
                    configVarValues[i] = varVal.toDouble();
                }
            }
        }else{
        }
    }
}
