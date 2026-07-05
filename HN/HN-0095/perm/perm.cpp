# include "perm.h"
# include <bits/stdc++.h>
# define pb push_back
using namespace std ;
constexpr int N = 105 ; 
int n , match[N] , vis[N] , ans[N] , no[N] , C , T ;
vector < int > g[N];   
int query ( int l , int r ) ; 
void init ( int c , int t ) {
	C = c , T = t ;
	// zhe shi xian ge sha 
    return ;
}
set < int > now[N] ; 
struct node { int l , r , v ; } ; 
std:: vector < int > perm ( int n ) {
	memset ( match , -1 , sizeof match ) ; 
	memset ( ans , -1 , sizeof ans ) ; 
	memset ( no , 0 , sizeof no ) ; 
	vector < node > rg ;
	if ( C == 9 || C == 10 ) {
		for ( int i = 0 ; i < n ; ++ i ) rg.pb ( { 0 , i , query ( 0 , i ) } ) ;
		rg.pb ( { 2 , n - 1 , 0 } ) ; 
	}
	else if ( C <= 8 ) {
		for ( int i = 0 ; i < n ; ++ i ) for ( int j = i ; j < n ; ++ j ) rg.pb ( { i , j , query ( i , j ) } ) ;
	} 
	sort ( rg.begin() , rg.end() , [&] ( node hh , node gg ) { return hh.v == gg.v ? hh.r - hh.l < gg.r - gg.l : hh.v < gg.v ; } ) ; 
	int prel = 0 , prer = 0 ; 
	for ( int j = rg[0].l ; j <= rg[0].r ; ++ j ) no[j] = 1 ; 
	for ( int i = 1 ; i < (int)rg.size() ; ++ i ) {
		if ( rg[i].v == rg[i - 1].v ) {
			for ( int j = rg[i].l ; j <= rg[i].r ; ++ j ) 
				no[j] = 1 ; 
			continue ; 
		}
		int now = rg[i - 1].v ; 
		for ( int j = rg[i].l ; j <= rg[i].r ; ++ j ) {
			if ( !~ans[j] && now < rg[i].v ) 
				if ( now == rg[i - 1].v && !no[j] ) ans[j] = now++ ; 
				else if ( now != rg[i - 1].v ) ans[j] = now ++ ; 
		}
		for ( int j = rg[i].l ; j <= rg[i].r ; ++ j ) {
			if ( !~ans[j] && now < rg[i].v ) 
				if ( now == rg[i - 1].v && !no[j] ) ans[j] = now++ ; 
				else if ( now != rg[i - 1].v ) ans[j] = now ++ ; 
		}
		memset ( no , 0 , sizeof no ) ; 
		for ( int j = rg[i].l ; j <= rg[i].r ; ++ j ) 
			no[j] = 1 ; 
	}
	vector < int > otto ; 
	for ( int i = 0 ; i < n ; ++ i ) otto.pb ( ans[i] ); 
	return otto ;
    
}
// 66 xie le ban tian fa xian zhi jie pi pei shi cuo de cao le ya
