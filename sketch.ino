#include <Arduino.h>
#include <stdint.h>

#define BUFFER_SIZE 16

typedef struct {
    volatile uint8_t buffer[BUFFER_SIZE];
    volatile uint8_t head;
    volatile uint8_t tail;
} CircularBuffer;

CircularBuffer rxBuffer, txBuffer;

// ===== Circular Buffer Functions =====
void CB_Init(CircularBuffer *cb) {
    cb->head = 0;
    cb->tail = 0;
}

int CB_Full(CircularBuffer *cb) {
    return ((cb->tail + 1) % BUFFER_SIZE) == cb->head;
}

int CB_Empty(CircularBuffer *cb) {
    return cb->head == cb->tail;
}

int CB_Add(CircularBuffer *cb, uint8_t data) {
    if (!CB_Full(cb)) {
        cb->buffer[cb->tail] = data;
        cb->tail = (cb->tail + 1) % BUFFER_SIZE;
        return 1;
    }
    return 0;
}

uint8_t CB_Remove(CircularBuffer *cb) {
    uint8_t data = 0;
    if (!CB_Empty(cb)) {
        data = cb->buffer[cb->head];
        cb->head = (cb->head + 1) % BUFFER_SIZE;
    }
    return data;
}

// ===== Setup (run once) =====
void setup() {
    Serial.begin(115200);  // UART0, pins 1(TX) & 3(RX)
    delay(100);            // Wait for serial to initialize
    
    CB_Init(&rxBuffer);
    CB_Init(&txBuffer);
    
    Serial.println("ESP32 Echo Lab Ready");
}

// ===== Main Echo Loop =====
void loop() {
    if (Serial.available()) {
        CB_/*fill in*/ (& /*rx or tx*/Buffer, Serial.read());
    }
    
    // Transmit: Echo back anything in receive buffer
    if (!CB_/*fill in*/ (& /*rx or tx*/xBuffer)) {
        uint8_t data = CB_/*fill in*/(&/*rx or tx*/xBuffer);
        Serial.write(data);  // Echo the character
    }
}
