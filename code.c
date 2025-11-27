#include<reg51.h>
#define displayport P2
sbit rs = P3^2;
sbit rw = P3^3;
sbit en = P3^4;
sbit r1 = P1^0;
sbit r2 = P1^1;
sbit r3 = P1^2;
sbit r4 = P1^3;
sbit c1 = P1^4;
sbit c2 = P1^5;
sbit c3 = P1^6;
sbit motorp=P3^6;
sbit motorn=P3^7;
void lcd_cmd(unsigned char command);
void lcd_data(unsigned char dat);
void delay(unsigned int d);
void lcd_dis(unsigned char *q);
void check();
char keypad();
unsigned char pin[4] = {"1234"};
unsigned char epin[4];
void init();
void datapin();
unsigned int k,p,m,i;
char keypad1();
void main ()
{
up:
init();
lcd_dis("WELCOME HOME");
delay(100);
lcd_cmd(0x01);
lcd_cmd(0x80);
lcd_dis("1.SET NEW PIN");
lcd_cmd(0xC0);
lcd_dis("2.ENTER PIN");
epin[0]= keypad1();
	
if (epin[0]=='1')
	{
	lcd_cmd(0x01);
	lcd_cmd(0x81);
	lcd_dis("ENTER OLD PIN");
	lcd_cmd(0xC0);
	delay(10);
	datapin();
		
	 if (pin[0] == epin[0] && pin[1] == epin[1] && pin[2] == epin[2] && pin[3] == epin[3] )
	 {
		 lcd_cmd(0x01);
		 lcd_dis("ENTER NEW PIN");
		 lcd_cmd(0xC0);
		 datapin();
		  delay(10);
		 for (p=0;pin[p]!='\0';p++)
		 {
			  pin[p]=epin[p];
		    delay (10);
			}
		 lcd_cmd(0x01);
		 lcd_cmd(0x81);
		 lcd_dis("NEW PIN");
		 lcd_cmd(0xC0);
		for (k=0;pin[k]!='\0';k++)
			{
				lcd_data(pin[k]);
				delay(10);
				delay(10);
			}
	   lcd_cmd(0x01);
	   lcd_cmd(0x81);
	   lcd_dis("ENTER PIN");
	   lcd_cmd(0xC0);
	   datapin();
	   delay(10);
	   check();
	 }
	 else
		 {
			 lcd_cmd(0x01);
	     lcd_cmd(0x81);
			 delay(10);
			 lcd_dis ("WRONG PIN");
			 delay(10);
		 }
	
	}
else if (epin[0]=='2')
	{
	lcd_cmd(0x01);
	lcd_cmd(0x81);
	lcd_dis("ENTER PIN");
	lcd_cmd(0xC0);
	datapin();
	delay(10);
	check();
	}
	
else
	{ lcd_cmd(0x01);
		lcd_cmd(0x80);
		lcd_dis("WRONG ENTRY");
	}
goto up;
}


void lcd_cmd(unsigned char command)
{
	displayport =command;
	rs =0;
	rw =0;
	en =1;
	delay(10);
	en=0;
}

void lcd_data(unsigned char dat)
{
	displayport =dat;
	rs =1;
	rw =0;
	en =1;
	delay(10);
	en=0;
}
void delay(unsigned int d)
{
	unsigned int i,j;
	for (i=0;i<d;i++)
		
	for (j=0;j<1275;j++);

}
void init()
{
	lcd_cmd(0x38);  
    delay(10);

    lcd_cmd(0x0F); 

    delay(10);

    lcd_cmd(0x01);  
    delay(10);

    lcd_cmd(0x81);  

    delay(10);




}
void lcd_dis(unsigned char *q)
{
	int k;
    for (k = 0; q[k] != '\0'; k++)
    {
        lcd_data(q[k]);
			  
    }
    delay(10);
}

char keypad()
{
	int x=0;
		while(x==0)
	{
		
		
		r1=0,r2=1,r3=1,r4=1;
		
		if (c1==0)
		{ 
			lcd_data('*');
			delay(10);
			x=1;
			return '1';
		}
		if (c2==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '2';
		}
		if (c3==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '3';
		}
		r2=0,r1=1,r3=1,r4=1;
		
		if (c1==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '4';
		}
		if (c2==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '5';
		}
		if (c3==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '6';
		}
		r3=0,r2=1,r1=1,r4=1;
		
		if (c1==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '7';
		}
		if (c2==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '8';
		}
		if (c3==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '9';
		}
		r4=0;
		r2=r3=r1=1;
		if (c1==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '*';
		}
		if (c2==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '0';
		}
		if (c3==0)
		{ 
			 
			lcd_data('*');
			delay(10);
			x=1;
			return '#';
		}
		
	
   }
	return 0;
 }

 
char keypad1()
{
	int x=0;
		while(x==0)
	{
		
		
		r1=0,r2=1,r3=1,r4=1;
		
		if (c1==0)
		{ 
			
			delay(10);
			x=1;
			return '1';
		}
		if (c2==0)
		{ 
			 
			
			delay(10);
			x=1;
			return '2';
		}
	 }
	  return 0;
 }
		
void check()
{
	if (pin[0]==epin[0]&&pin[1]==epin[1]&&pin[2]==epin[2]&&pin[3]==epin[3])
		{
		delay(10);
		lcd_cmd(0x01);
		lcd_cmd(0x80);
		lcd_dis("PIN CORRECT");
		lcd_cmd(0xC0);
		lcd_dis("DOOR OPENING...");
		motorp=1;
		motorn=0;
		delay(500);
		
		motorp=0;
		motorn=0;
		init();
	  lcd_dis("DOOR OPENED!");
		delay (1000);
			
		motorp=0;
		motorn=1;
		init();
	  lcd_dis("DOOR CLOSING...");
		delay (500);
		
		motorp=0;
		motorn=0;
		init();
		lcd_dis("DOOR CLOSED!");
		delay(20);
		
		}
	else
	{
		lcd_cmd(0x01);
		lcd_cmd(0x80);
		delay(10);
		lcd_dis("WRONG PIN");
		lcd_cmd(0x01);
		
		delay(15);
	}
}



void datapin()
{
	unsigned int m=0;
	while (pin[m] != '\0')
        {
            epin[m] = keypad();
            delay(10);
            m++;
        }
}