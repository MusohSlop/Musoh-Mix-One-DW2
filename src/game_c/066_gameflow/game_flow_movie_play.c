#include "region.h"
/* Europe's movie list has one more entry ahead of these: each index is one higher. */
#if DW2_REGION >= DW2_REGION_EU
#define GFLOW_MOVIE(n) ((n) + 1)
#else
#define GFLOW_MOVIE(n) (n)
#endif
extern int movie_skip_key(void);
extern void set_movie_abortfunc(int(*)(void)),set_movie_appfunc(void(*)(void));
extern void msPlayMovie(int),init_main_reload(int);
void game_flow_movie_play(unsigned type){int movie;set_movie_abortfunc(movie_skip_key);set_movie_appfunc(0);switch(type){case 0:movie=GFLOW_MOVIE(6);break;case 1:movie=GFLOW_MOVIE(7);break;case 2:movie=GFLOW_MOVIE(8);break;case 4:movie=GFLOW_MOVIE(9);break;case 3:movie=GFLOW_MOVIE(10);break;case 5:movie=GFLOW_MOVIE(11);break;case 6:movie=GFLOW_MOVIE(12);break;case 7:movie=GFLOW_MOVIE(13);break;default:movie=0;}msPlayMovie(movie);set_movie_abortfunc(0);set_movie_appfunc(0);init_main_reload(1);}
