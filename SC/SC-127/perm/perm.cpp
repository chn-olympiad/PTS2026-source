#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
using namespace std;
void init(int c, int t) {
//	freopen("perm.in","r",stdin);??freopen加哪都不对啊 又不能写main F**K CCF 到底写不写啊
//	cerr<<"init\n";
    return;
}
const int N = 30005;
unordered_map<int,int> vis;
vector<int> p;
int L,R,tar;
int ttt = 0;
int Q(int l,int r){
	if(l > r)	return 0;
	int x = l * N + r;
	if(vis.count(x))	return vis[x];
	int z = query(l,r);
	++ttt;
//	if(ttt % 10 == 0)fprintf(stderr,"  %d | [%d..%d] %d\n",ttt,l,r,z);
	vis[x] = z;
	return z;
}
int v[N];
std::vector<int> perm(int n) {
//	cerr<<"start perm\n";
	ttt = 0;
	vis.clear();
	p.resize(n);
	int l = 0,r = n-1;
	while(l < r){
		int mid = (l+r)>>1;
		if(Q(0,mid))	r = mid;
		else	l = mid+1;
	}
//	fprintf(stderr,"!!!!!!0:%d  %d,%d\n",l,Q(0,l-1),Q(0,l));
//	cerr<<"---------------"<<n<<"\n";
	for(int i = 0;i < n;i++)	p[i] = -1,v[i] = 0;
	p[l] = 0,L = R = tar = l,v[0] = 1;
	for(int i = 1;i < n;){
//		fprintf(stderr,"%d | [%d..%d]\n",i,L,R);
		if(!L && R == n-1)	break;
		if(R < n-1 && Q(L,n-1) > i){
			int l = R+1,r = n-1;
			while(l < r){
				int mid = (l+r)>>1;
				if(Q(L,mid) > i)	r = mid;
				else	l = mid+1;
			}
//			printf("  into 1 p[%d] = %d\n",l,i);
			p[l] = i,v[i] = 1;
			int x = Q(L,l)-1;
			R = l;
			for(int j = i+1,k = R;j <= x;j++){
				while(k && p[k] != -1)	k--;
				p[k] = j,v[j] = 1;
			}
			i = x+1;
		}else if(L && Q(0,R) > i){
			int l = 0,r = L-1;
			while(l < r){
				int mid = (l+r+1)>>1;
				if(Q(mid,R) > i)	l = mid;
				else	r = mid-1;
			}
//			printf("  into 2 p[%d] = %d\n",l,i);
			p[l] = i,v[i] = 1;
			int x = Q(l,R)-1;
			L = l;
			for(int j = i+1,k = R;j <= x;j++){
				while(k && p[k] != -1)	k--;
				p[k] = j,v[j] = 1;
			}
			i = x+1;
		}else	break;
//		fprintf(stderr,"    p[] : ");for(int i = 0;i < n;i++)	fprintf(stderr,"%d%c",p[i]," \n"[i==n-1]);
	}
	for(int i = 0,j = 0;i < n;i++){
		while(v[j])	j++;
		if(p[i] == -1)	p[i] = j++;
	}
//	fprintf(stderr,"    p[] : ");for(int i = 0;i < n;i++)	fprintf(stderr,"%d%c",p[i]," \n"[i==n-1]);
	return p;
}