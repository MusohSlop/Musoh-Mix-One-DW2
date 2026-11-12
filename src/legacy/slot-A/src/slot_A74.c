extern volatile unsigned long long pad_data;
extern void AngMovOfView(float),MoveOfView(float),SetView(void);
void debug_view(void){float speed=50.25f;if(pad_data&0x02000000)speed=10.0f;if(pad_data&0x08000000)AngMovOfView(speed);else MoveOfView(speed);SetView();}
