#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "lcd.h"
#include "DHT.h"
#include "IO_Macros.h"
#include "Common_Macros.h"

#define GREEN_1   B, 0
#define YELLOW_1  B, 1
#define RED_1     B, 2

#define GREEN_2   B, 3
#define YELLOW_2  B, 4
#define RED_2     B, 5

// تم إلغاء دالة display_time لأننا هنستخدم الـ Nested Loops مباشرة

void update_lcd(uint8_t time, double temp, double hum) {
	char buffer[20];
	lcd_set_cursor(0, 0);
	if (time > 30) {
		lcd_write_string("  Drive Safely! ");
		} else if (time > 20) {
		lcd_write_string("  Speed Kills!  ");
		} else if (time > 10) {
		lcd_write_string("Fasten Seatbelt!");
		} else {
		lcd_write_string(" Keep Your Lane ");
	}

	lcd_set_cursor(1, 0);
	sprintf(buffer, "T:%02dC | H:%02d%%   ", (int)temp, (int)hum);
	lcd_write_string(buffer);
}

int main(void) {
	lcd_init(1);
	DHT_Setup();
	
	PinMode(GREEN_1, Output); PinMode(YELLOW_1, Output); PinMode(RED_1, Output);
	PinMode(GREEN_2, Output); PinMode(YELLOW_2, Output); PinMode(RED_2, Output);
	
	DDRA |= 0x0F; // أول 4 بن في بورت A للعشرات
	DDRC |= 0x0F; // أول 4 بن في بورت C للآحاد
	
	double temp = 0;
	double hum = 0;
	
	int tens, ones, t, start_ones;

	while (1) {
		// ================= الدورة الأولى =================
		DigitalWrite(RED_2, High);     DigitalWrite(YELLOW_2, Low);   DigitalWrite(GREEN_2, Low);
		DigitalWrite(RED_1, Low);      DigitalWrite(YELLOW_1, Low);
		
		// لوب العشرات (من 4 لـ 0)
		for (tens = 4; tens >= 0; tens--) {
			// لو العشرات 4، الآحاد هتبدأ من 0 (عشان نبدأ من 40). غير كده هتبدأ من 9.
			start_ones = (tens == 4) ? 0 : 9;
			
			// لوب الآحاد (تنازلي لـ 0)
			for (ones = start_ones; ones >= 0; ones--) {
				if (tens == 0 && ones == 0) break; // بنوقف العد عند 1 ونخرج
				
				// إرسال القيم للـ 7-Segment مباشرة
				PORTC = (PORTC & 0xF0) | ones; // الآحاد على بورت C
				PORTA = (PORTA & 0xF0) | tens; // العشرات على بورت A
				
				// تجميع الرقم عشان باقي الشروط (الحساس، الإشارات، الشاشة)
				t = (tens * 10) + ones;
				
				// نقرأ الحساس كل خطوتين
				if (t % 2 == 0) {
					DHT_Read(&temp, &hum);
				}
				update_lcd(t, temp, hum);

				// التحكم في الإشارات والتأخير الزمني
				if (t > 6) {
					DigitalWrite(GREEN_1, High);
					_delay_ms(500);
					} else if (t > 3) {
					DigitalWrite(GREEN_1, Low); _delay_ms(250);
					DigitalWrite(GREEN_1, High); _delay_ms(250);
					} else {
					DigitalWrite(GREEN_1, Low); DigitalWrite(YELLOW_1, High);
					_delay_ms(500);
				}
			}
		}

		// ================= الدورة الثانية =================
		DigitalWrite(RED_1, High);     DigitalWrite(YELLOW_1, Low);   DigitalWrite(GREEN_1, Low);
		DigitalWrite(RED_2, Low);      DigitalWrite(YELLOW_2, Low);
		
		// لوب العشرات (من 4 لـ 0)
		for (tens = 4; tens >= 0; tens--) {
			start_ones = (tens == 4) ? 0 : 9;
			
			// لوب الآحاد (تنازلي لـ 0)
			for (ones = start_ones; ones >= 0; ones--) {
				if (tens == 0 && ones == 0) break; // بنوقف العد عند 1 ونخرج
				
				// إرسال القيم للـ 7-Segment مباشرة
				PORTC = (PORTC & 0xF0) | ones; // الآحاد
				PORTA = (PORTA & 0xF0) | tens; // العشرات
				
				t = (tens * 10) + ones;
				
				if (t % 2 == 0) {
					DHT_Read(&temp, &hum);
				}
				update_lcd(t, temp, hum);

				if (t > 6) {
					DigitalWrite(GREEN_2, High);
					_delay_ms(500);
					} else if (t > 3) {
					DigitalWrite(GREEN_2, Low); _delay_ms(250);
					DigitalWrite(GREEN_2, High); _delay_ms(250);
					} else {
					DigitalWrite(GREEN_2, Low); DigitalWrite(YELLOW_2, High);
					_delay_ms(500);
				}
			}
		}
	}
	return 0;
}