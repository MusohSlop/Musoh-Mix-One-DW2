int make_buff_from_num(char*buf,int used,unsigned long long number,unsigned long long radix){
 int count=0;
 do{
  int digit=number%radix;
  number/=radix;
  if(digit>=10)digit+=55;else digit+=48;
  *buf--=digit;used++;count++;
 }while(used<128&&number);
 return count;
}
