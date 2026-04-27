#ifndef FIFO_H
#define FIFO_H

#include <Arduino.h>

class FIFO
{
    private:
        int *buffer;
        int size;
        int count;
    public:
        FIFO(int size);
        void push(int value);
        int getCount();
        int getSize();
        bool isFull();
        bool isEmpty();
        void clear();
        void print();
        float average();
};

#endif