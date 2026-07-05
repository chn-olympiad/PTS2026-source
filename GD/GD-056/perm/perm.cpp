#include<bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define fi first
#define se second
#define MP make_pair
#define ep emplace
#define eb emplace_back
#define SZ(x) (int)x.size()
#define ALL(x) x.begin(),x.end()
#define rep(i,j,k) for(int i=j;i<=k;i++)
#define per(i,j,k) for(int i=j;i>=k;i--) 
using namespace std;

template<typename T>void chkmax(T&x,T y){if(x<y)x=y;}
template<typename T>void chkmin(T&x,T y){if(y<x)x=y;}
void init(int c, int t) {
    return;
}
int query(int l, int r);
const int N=30005;
int ansl[N],ansr[N],ans[N],vis[N],vl[N],vr[N];
std::vector<int> perm(int n) {
	memset(ans,-1,sizeof ans);
	memset(vis,0,sizeof vis);
	ansl[1]=ansr[n]=n;
	int pos=n;
	rep(i,2,n){
		ansl[i]=query(i-1,n-1);
		if(!ansl[i]){
			pos=i-1;
			break;
		}
	}
	rep(i,pos,n-1)ansr[i]=query(0,i-1);
	vis[ans[pos]=0]=1;
	rep(i,pos+1,n)if(ansr[i]>ansr[i-1])vis[ans[i]=ansr[i-1]]=1;
	per(i,pos-1,1)if(ansl[i]>ansl[i+1])vis[ans[i]=ansl[i+1]]=1;
	vector<int>vec,res;
	per(i,n-1,0)if(!vis[i])vec.eb(i);
	rep(i,1,n)vl[i]=~ans[i]?ans[i]:vl[i-1];
	per(i,n,1)vr[i]=~ans[i]?ans[i]:vr[i+1];
	int pl=pos,pr=pos;
	while(!vec.empty()){
		while(pl&&~ans[pl])pl--;
		while(pr<=n&&~ans[pr])pr++;
		if(pr>n||(pl&&vl[pl]<vr[pr]))ans[pl--]=vec.back(),vec.pop_back();
		else ans[pr++]=vec.back(),vec.pop_back();
	}
	rep(i,1,n)res.eb(ans[i]);
	return res;
}
/*
0 10
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
*/
