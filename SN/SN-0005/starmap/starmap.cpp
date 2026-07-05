#include<bits/stdc++.h>
//#define int long long
#define vi vector<int>
#define pr pair<int,int>
#define fi first
#define se second
#define pb push_back
#define ptn putchar('\n')
#define For(i,l,r) for(int i=l;i<=r;i++)
#define Rof(i,r,l) for(int i=r;i>=l;i--)
#include "starmap.h"
using namespace std;
const int N=3e4+10,inf=1e9;int TT=1,TID,tcase;


//int n,m,k,p,a[N],ans;
//vi pp;
//map<vi,vi>mp;
//void dfs(vi v){
////	for(int x:v)cout<<x<<" ";cout<<endl;
//	int o=0;
//	for(int i=0;i<n;i++)o+=__builtin_popcount(v[i]);
//	if(o>ans){
//		ans=o;
//		pp=v;
//	}
////	if(ans==40)return;
//	for(int i1=0;i1<n;i1++){
//		for(int i2=i1+1;i2<n;i2++){
//			for(int i3=i2+1;i3<n;i3++){
//				for(int i4=i3+1;i4<n;i4++){
//					vi vv=v;
//					vv[i1]^=(1<<i2)|(1<<i3)|(1<<i4);
//					vv[i2]^=(1<<i1)|(1<<i3)|(1<<i4);
//					vv[i3]^=(1<<i1)|(1<<i2)|(1<<i4);
//					vv[i4]^=(1<<i1)|(1<<i2)|(1<<i3);
//	if(mp.find(vv)!=mp.end()){
//		continue;
//	}
//	mp[vv]=v;
//					dfs(vv);
//				}
//			}
//		}
//	}
//}
set<int>g[N];
int mp[505][505],d[505],ff[505];
void init(int c,int t){

}
void starmap(int n,int m,int k,int p,vi u, vi v){
	memset(d,0,sizeof(d));memset(ff,0,sizeof(ff));memset(mp,0,sizeof(mp));
	For(i,1,n)g[i].clear();
	For(i,0,m-1){
		int x=u[i],y=v[i];
		// scanf("%d%d",&x,&y);
		mp[x][y]=mp[y][x]=1;
		d[x]++;d[y]++;
	}
	int cc=n*(n-1)/2;
	if(k&1){
		cc=0;
		For(i,1,n){
			if(d[i]&1){
				if(n&1)d[i]=n-2;
				else d[i]=n-1;
			}
			else {
				if(n&1)d[i]=n-1;
				else d[i]=n-2;
			}
			cc+=d[i];
		}cc/=2;
	}
	if(k*(k-1)/2%2==0){
		if((cc&1)!=(m&1))cc--;
	}
	report(cc);
	if(k==3){
		For(i,1,n){
			if(d[i]==n-1){
				For(j,1,n){
					if(i==j)continue;
					if(!mp[i][j])g[i].insert(j);
				}
			}
			else {
				// cout<<i<<" "<<ff[i]<<endl;
				For(j,1,n){
					if(i==j)continue;
					if(ff[i]){
						if(j!=ff[i]){
							if(!mp[i][j])g[i].insert(j);
						}
						else {
							if(mp[i][j])g[i].insert(j);
						}
					}
					else {
						if(d[j]!=n-1&&i<j){
							ff[j]=i;
							ff[i]=j;
							if(mp[i][j])g[i].insert(j);
						}
						else {
							if(!mp[i][j])g[i].insert(j);
						}
					}
				}
			}
		}
//		cout<<cc<<endl;
		// report(cc);
		For(i,1,n)if(g[i].size()&1)assert(0);
		// return;
		For(i,1,n){
			// if(g[i].size()&1)assert(0);
			while(g[i].size()){
				int x=*g[i].begin();g[i].erase(x);
				int y=*g[i].begin();g[i].erase(y);
				invert(vi{i,x,y});
				g[x].erase(i);g[y].erase(i);
				if(g[x].find(y)!=g[x].end())g[x].erase(y),g[y].erase(x);
				else g[x].insert(y),g[y].insert(x);
			}
		}
	}
//	cout<<cc<<endl;
}
//signed main(){
////	freopen("1.in","r",stdin);
//	cin>>TID>>TT;
//	for(tcase=1;tcase<=TT;tcase++)Solve();
//	return 0;
//}

