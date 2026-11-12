int get_character_cnt(int c,int punctuation){
 int chars[11]={'\'', '"', '#', ':', '%', '/', '.', ',', '!', '?', '-'};
 unsigned result;
 if((unsigned)(c-'0')<10)result=c-'0';
 else if((unsigned)(c-'a')<26)result=c-'a'+11;
 else if((unsigned)(c-'A')<26)result=c-'A'+11;
 else {result=10;if(punctuation){
  for(result=0;result<11;result++)if(chars[result]==c)break;
  if(result==11)result=10;else result+=37;
 }}
 return result;
}
