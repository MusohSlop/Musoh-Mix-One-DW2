class Obj{char pad[92];public:virtual ~Obj();virtual void Update();};
struct Array{Obj*items[4096];int count;int Count(){return count;}Obj*operator[](int i){return items[i];}};
extern Array leaders,soldiers;
extern "C" int Update__10CBaseScene(void*){for(int i=0;i<leaders.Count();i++){Obj*p=leaders[i];if(p)p->Update();}for(int j=0;j<soldiers.Count();j++)soldiers[j]->Update();return 1;}
