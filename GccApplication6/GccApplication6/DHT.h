#ifndef DHT_H_
#define DHT_H_

#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>

// إعدادات البن الخاصة بالحساس (متوصل على PA7)
#define DHT_PORT PORTA
#define DHT_DDR  DDRA
#define DHT_PIN  PINA
#define DHT_BIT  7

void DHT_Setup(void);
void DHT_Read(double *temp, double *hum);

#endif