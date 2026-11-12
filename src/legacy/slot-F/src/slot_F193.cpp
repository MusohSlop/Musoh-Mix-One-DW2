namespace CS{
struct SNodeArray{char nodes[0x1080];int count;char tail[12];void Reset(){count=0;}};
struct SNodeArraySet{SNodeArray arrays[2];SNodeArray *active,*inactive;int unknown,count;void Reset();};
void SNodeArraySet::Reset(){arrays[0].Reset();count=0;arrays[1].Reset();active=&arrays[0];inactive=&arrays[1];}
}
