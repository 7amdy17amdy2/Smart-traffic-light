#include "DHT.h"

void DHT_Setup(void) {
	// إعطاء الحساس وقت كافي للاستقرار عند تشغيل الدائرة
	_delay_ms(1500);
}

// دالة لبدء التواصل مع الحساس
uint8_t DHT_Request(void) {
	DHT_DDR |= (1<<DHT_BIT);    // البن خروج
	DHT_PORT &= ~(1<<DHT_BIT);  // إرسال إشارة Low
	_delay_ms(20);              // الانتظار 20 ملي ثانية
	DHT_PORT |= (1<<DHT_BIT);   // إرجاع البن High
	DHT_DDR &= ~(1<<DHT_BIT);   // البن دخول لاستقبال الرد

	_delay_us(40);
	if(DHT_PIN & (1<<DHT_BIT)) {
		return 0; // خطأ: الحساس لم يرد
	}
	_delay_us(80);
	if(!(DHT_PIN & (1<<DHT_BIT))) {
		return 0; // خطأ: رد غير مكتمل
	}
	_delay_us(80);
	return 1; // تم الاستجابة بنجاح
}

// دالة لقراءة الداتا من الحساس
uint8_t DHT_Receive_Data(void) {
	uint8_t data = 0;
	for (int i=0; i<8; i++) {
		while((DHT_PIN & (1<<DHT_BIT)) == 0); // انتظار أن يكون البن High
		_delay_us(30);
		
		if(DHT_PIN & (1<<DHT_BIT)) {
			// لو استمر High بعد 30 مايكرو، إذن البت = 1
			data = (data<<1) | 0x01;
			} else {
			// لو نزل Low بسرعة، إذن البت = 0
			data = (data<<1);
		}
		
		while(DHT_PIN & (1<<DHT_BIT)); // انتظار عودة البن Low للبت اللي بعده
	}
	return data;
}

// الدالة الرئيسية اللي بتستدعيها في الـ main
void DHT_Read(double *temp, double *hum) {
	uint8_t I_RH, D_RH, I_Temp, D_Temp, CheckSum;

	if (DHT_Request() == 1) {
		I_RH = DHT_Receive_Data();       // الرطوبة (الرقم الصحيح)
		D_RH = DHT_Receive_Data();       // الرطوبة (الرقم العشري)
		I_Temp = DHT_Receive_Data();     // الحرارة (الرقم الصحيح)
		D_Temp = DHT_Receive_Data();     // الحرارة (الرقم العشري)
		CheckSum = DHT_Receive_Data();   // مجموع التأكد (Checksum)

		// التأكد من أن البيانات لم تتلف في الطريق
		if ((I_RH + D_RH + I_Temp + D_Temp) == CheckSum) {
			*hum = (double)I_RH;
			*temp = (double)I_Temp;
		}
	}
}