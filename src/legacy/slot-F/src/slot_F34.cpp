class CSdfReader{public:void*data;int alias;virtual ~CSdfReader();virtual void Clear();};
extern "C" int Read__2FUPCcPPUI80Pib(const char*,void**,int*,bool);
extern "C" void Trace__FPCce(const char*,...);
extern "C" int Read__10CSdfReaderPCc(CSdfReader*s,const char*name){int size;s->Clear();s->alias=0;if(!Read__2FUPCcPPUI80Pib(name,&s->data,&size,true)){Trace__FPCce("(CSdfReader::Read) Cannot open file %s.",name);return 0;}return 1;}
