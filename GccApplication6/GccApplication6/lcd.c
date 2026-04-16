#define F_CPU 8000000UL
#include "lcd.h"
#include <avr/io.h>
#include <util/delay.h>

static int bit4 = 0;

void lcd_send_command(unsigned char cmd) {
	if (bit4==0){
		DATAPORT=cmd;
		_delay_ms(1);
		CONPORT &= ~(1<<RS) & ~(1<<RW);
		CONPORT |= (1<<EN);
		_delay_ms(1);
		CONPORT &= ~(1<<RS) & ~(1<<RW) & ~(1<<EN);
		return;
		}else if(bit4 == 1){
		DATAPORT = (cmd&0xF0) | (DATAPORT & 0x0F);
		CONPORT &= ~(1<<RW);
		CONPORT &= ~(1<<RS);
		CONPORT |= (1<<EN);
		_delay_ms(1);
		CONPORT &= ~(1<<RW) & ~(1<<EN);
		CONPORT &= ~(1<<RS);
		_delay_ms(1);
		DATAPORT = (cmd << 4) | (DATAPORT & 0x0F);
		CONPORT &= ~(1<<RW);
		CONPORT &= ~(1<<RS);
		CONPORT |= (1<<EN);
		_delay_ms(1);
		CONPORT &= ~(1<<RW) & ~(1<<EN);
		CONPORT &= ~(1<<RS);
		_delay_ms(2);
		return;
	}
}

void lcd_init(unsigned int mode) {
	if (mode == 0) bit4 = 0;
	else if (mode == 1) bit4 = 1;
	
	if (bit4 == 0) {
		DATADDR = 0xFF;
		CONDDR |= (1<<RS) | (1<<RW) | (1<<EN);
		_delay_ms(50);
		lcd_send_command(0x38);
		_delay_ms(1);
		lcd_send_command(0x0C);
		_delay_ms(1);
		lcd_send_command(0x01);
		_delay_ms(2);
		lcd_send_command(0x06);
		_delay_ms(1);
		return;
		} else if (bit4 == 1) {
		DATADDR |= 0xF0;
		CONDDR |= (1<<RS) | (1<<RW) | (1<<EN);
		_delay_ms(50);
		lcd_send_command(0x02);
		_delay_ms(1);
		lcd_send_command(0x28);
		_delay_ms(1);
		lcd_send_command(0x0C);
		_delay_ms(1);
		lcd_send_command(0x01);
		_delay_ms(2);
		lcd_send_command(0x06);
		_delay_ms(1);
		return;
	}
}

void lcd_send_data(unsigned char data) {
	if(bit4 == 0){
		DATAPORT=data;
		CONPORT &= ~(1<<RW);
		CONPORT |= (1<<RS) | (1<<EN);
		_delay_ms(1);
		CONPORT &= ~(1<<RW) & ~(1<<EN);
		CONPORT |= (1<<RS);
		_delay_ms(1);
		return;
		} else if(bit4 == 1){
		DATAPORT = (data & 0xF0) | (DATAPORT & 0x0F) ;
		CONPORT &= ~(1<<RW);
		CONPORT |= (1<<RS) | (1<<EN);
		_delay_ms(1);
		CONPORT &= ~(1<<RW) & ~(1<<EN);
		CONPORT |= (1<<RS);
		_delay_ms(1);
		DATAPORT = (data << 4) | (DATAPORT & 0x0F);
		CONPORT &= ~(1<<RW);
		CONPORT |= (1<<RS) | (1<<EN);
		_delay_ms(1);
		CONPORT &= ~(1<<RW) & ~(1<<EN);
		CONPORT |= (1<<RS);
		_delay_ms(2);
		return;
	}
}

void lcd_write_string(char *string) {
	while(*string != '\0'){
		lcd_send_data(*string);
		string++;
	}
}

void lcd_set_cursor(int row, int column) {
	int position = 0x80;
	if(row == 0) position = 0x80 + column;
	else if(row == 1) position = 0xC0 + column;
	else if(row == 2) position = 0x94 + column;
	else if(row == 3) position = 0xD4 + column;
	lcd_send_command(position);
}

void lcd_clrscr(void) { lcd_send_command(CLRSCR); }
void lcd_show_cursor_underline(void) { lcd_send_command(0x0E); }
void lcd_show_cursor_block(void) { lcd_send_command(0x0F); }
void lcd_hide_cursor(void) { lcd_send_command(0x0C); }