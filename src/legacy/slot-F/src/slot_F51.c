extern int IsPushLeft__6CKzPad(void*);
extern int IsPushRight__6CKzPad(void*);
extern int IsPushUp__6CKzPad(void*);
extern int IsPushDown__6CKzPad(void*);
extern int IsPushMaru__6CKzPad(void*);
extern int IsPushShikaku__6CKzPad(void*);
extern int IsPushSankaku__6CKzPad(void*);
extern int IsPushBatsu__6CKzPad(void*);
extern int IsPushL1__6CKzPad(void*);
extern int IsPushL2__6CKzPad(void*);
extern int IsPushR1__6CKzPad(void*);
extern int IsPushR2__6CKzPad(void*);
extern int IsPushStart__6CKzPad(void*);
extern int IsPushSelect__6CKzPad(void*);
int IsPushAnyButton__6CKzPad(void*s){int pressed=0;if(IsPushLeft__6CKzPad(s)||IsPushRight__6CKzPad(s)||IsPushUp__6CKzPad(s)||IsPushDown__6CKzPad(s)||IsPushMaru__6CKzPad(s)||IsPushShikaku__6CKzPad(s)||IsPushSankaku__6CKzPad(s)||IsPushBatsu__6CKzPad(s)||IsPushL1__6CKzPad(s)||IsPushL2__6CKzPad(s)||IsPushR1__6CKzPad(s)||IsPushR2__6CKzPad(s)||IsPushStart__6CKzPad(s)||IsPushSelect__6CKzPad(s))pressed=1;return pressed;}
