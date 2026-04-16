#ifndef LCD_H
#define LCD_H
#include "lcd_config.h"

#define CLRSCR          0x01
#define BIT8LINE2       0x38
#define CURSORVISIBLE   0x0E
#define GOTOHOME        0x80

void lcd_init(unsigned int mode);
void lcd_send_data(unsigned char data);
void lcd_send_command(unsigned char cmd);
void lcd_write_string(char *string);
void lcd_set_cursor(int row, int column);
void lcd_clrscr(void);
void lcd_show_cursor_underline(void);
void lcd_show_cursor_block(void);
void lcd_hide_cursor(void);

#endif