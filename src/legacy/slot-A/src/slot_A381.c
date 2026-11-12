extern int sceCdSeek(int),sceCdSync(int),sceCdGetError(void);
void SeekToSectorBlock(int sector)
{
    while(!sceCdSeek(sector) || (sceCdSync(0),sceCdGetError()!=0)) {
    }
}
