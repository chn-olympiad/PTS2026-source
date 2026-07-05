// D2T3
// exp. 8 / #1~2 : O(n log n) - O(log n)
#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<cmath>
#include<ctime>
#include<cctype>
#include<cstring>
#include<fstream>
#include<random>
#include<map>
#include<set>
#include<vector>
#include<algorithm>
#include<queue>
#include<string>
#define ll long long
#define ull unsigned long long
#define lf double
#define ld long double
using namespace std;
void file(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
}
ll c,n,q,u,v,x,y,r,fa[18][100010],dep[100010];
vector<ll> a[100010];
ll lca(ll x,ll y){
	if(dep[x]<dep[y]){
		swap(x,y);
	}
	while(dep[x]>dep[y]){
		x=fa[__lg(dep[x]-dep[y])][x];
	}
	if(x==y){
		return x;
	}
	for(int i=17;~i;i--){
		if(fa[i][x]!=fa[i][y]){
			x=fa[i][x];
			y=fa[i][y];
		}
	}
	return fa[0][x];
}
void getfa(ll now,ll lst){
	fa[0][now]=lst;
	dep[now]=dep[lst]+1;
	for(int i=0;i<a[now].size();i++){
		if(a[now][i]!=lst){
			getfa(a[now][i],now);
		}
	}
}
void subA(){
	ll rt;
	for(int i=1;i<=n;i++){
		if(a[i].size()==n-1){
			rt=i;
			break;
		}
	}
	cin>>q;
	while(q--){
		ll ts=0;
		cin>>u>>v>>x>>y>>r;
		if(r>=1){
			if(x+y==2){
				ll l=dep[lca(u,v)];
				ts+=dep[u]-l+dep[v]-l+1;
			}
			else if(u==v||x||y){
				ts++;
			}
		}
		if(r>=2){
			if(u==rt){
				ts+=(v!=rt)*max(x+y,1ll);
			}
			else{
				if(v==rt){
					ts+=max(x+y,1ll);
				}
				else if(u!=v){
					ts+=max(x,y)+min(x,y)*3;
				}
			}
		}
		if(r>=3){
			if(u!=rt&&v!=rt&&u!=v){
				ts+=max(x+y,1ll);
			}
		}
		cout<<ts<<endl;
	}
}
int main(){
	file();
	ios::sync_with_stdio(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		a[u].push_back(v);
		a[v].push_back(u);
	}
	getfa(1,1);
	for(int i=1;i<18;i++){
		for(int j=1;j<=n;j++){
			fa[i][j]=fa[i-1][fa[i-1][j]];
		}
	}
	if(c==1){
		subA();
		return 0;
	}
	cin>>q;
	while(q--){
		cin>>u>>v>>x>>y>>r;
		if(x+y==2){
			ll l=dep[lca(u,v)];
			cout<<dep[u]-l+dep[v]-l+1<<endl;
		}
		else if(x+y==1){
			cout<<1<<endl;
		}
		else{
			cout<<0<<endl;
		}
	}
	return 0;
}

