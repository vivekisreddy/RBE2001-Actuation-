#include "fifo.h"
#include <Arduino.h>

FIFO::FIFO(int size)
{
    this->size = size;
    buffer = new int[size];
    count = 0;
}

void FIFO::push(int value){
    // If the buffer is not full, add the value to the buffer in the first open position
    //If the buffer is full, add the value to the buffer and push all the values down by one
    
    if(count < size){
        buffer[count] = value;
        count++;
    }else{
        for(int i = 0; i < size - 1; i++){
            buffer[i] = buffer[i+1];
        }
        buffer[size - 1] = value;
    }
}

int FIFO::getCount(){
    return count;
}

int FIFO::getSize(){
    return size;
}

bool FIFO::isFull(){
    return count == size;
}

bool FIFO::isEmpty() {
    return count == 0;
}

void FIFO::clear(){
    count = 0;
    for(int i = 0; i < size; i++){
        buffer[i] = 0;
    }
}

void FIFO::print(){
    Serial.print(" Count: ");
    Serial.print(count);
    Serial.print(" Size: ");
    Serial.print(size);
    Serial.print(" Average: ");
    Serial.print(average());
    Serial.print(" Buffer: ");
    for(int i = 0; i < size; i++){
        Serial.print(buffer[i]);
        Serial.print(" ");
    }

    Serial.println();
}

float FIFO::average(){
    float sum = 0;
    for(int i = 0; i < count; i++){
        sum += buffer[i];
    }
    return sum / size;
}