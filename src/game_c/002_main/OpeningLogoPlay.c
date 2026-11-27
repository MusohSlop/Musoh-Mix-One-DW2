#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
extern void iMovieSkipSet(int);
extern int msPlayMovie(int);
int OpeningLogoPlay(int mode){
 int result=1;
 if(!mode){iMovieSkipSet(0);result=0;msPlayMovie(0);iMovieSkipSet(0);msPlayMovie(1);}
 else{iMovieSkipSet(1);if(!msPlayMovie(0)){iMovieSkipSet(1);if(!msPlayMovie(1))result=0;}}
 return result;
}
#endif
