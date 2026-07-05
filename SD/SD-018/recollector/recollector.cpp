/*
By JuRuoOIer
Win@2026SX_Day1#AK!
Can I AK for real?
*/
// D1T1
// exp. 28 / 1~5 : O(n2^n) / 6~7 : O(1)
#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<cctype>
#include<cmath>
#include<ctime>
#include<fstream>
#include<string>
#include<random>
#include<map>
#include<set>
#include<vector>
#include<queue>
#include<deque>
#include<stack>
#include<algorithm>
#define ll long long
#define ull unsigned long long
using namespace std;
void file(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
}
const ll mod=998244353;
ll ksm(ll x,ll y){
	if(y==0){
		return 1;
	}
	ll tmp=ksm(x,y>>1);
	return tmp*tmp%mod*(y&1?x:1)%mod;
}
struct node{
	ll w,p;
};
ll c,T,n,u,v,sz[5010],ans;
vector<ll> a[5010];
vector<node> lf[5010];
void dfs2(ll now,ll lst,ll dep,ll sum,ll pro,node sel){
	if(dep==a[now].size()){
		ans+=pro*ksm(sum,mod-2)%mod*lf[a[now][sel.w]][sel.p].w%mod*(sz[now]-sz[a[now][sel.w]]-1)%mod;
		ans%=mod;
		lf[now].push_back({lf[a[now][sel.w]][sel.p].w+1,pro*ksm(sum,mod-2)%mod*lf[a[now][sel.w]][sel.p].w%mod});
		return ;
	}
	if(a[now][dep]==lst){
		dfs2(now,lst,dep+1,sum,pro,sel);
		return ;
	}
	if(dep==sel.w){
		dfs2(now,lst,dep+1,sum+lf[a[now][dep]][sel.p].w,pro*lf[a[now][dep]][sel.p].p%mod,sel);
		return ;
	}
	for(int i=0;i<lf[a[now][dep]].size();i++){
		dfs2(now,lst,dep+1,sum+lf[a[now][dep]][i].w,pro*lf[a[now][dep]][i].p%mod,sel);
	}
}
void dfs(ll now,ll lst){
	sz[now]=1;
	if(now!=1&&a[now].size()==1){
		lf[now].push_back({1,1});
		return ;
	}
	for(int i=0;i<a[now].size();i++){
		if(a[now][i]!=lst){
			dfs(a[now][i],now);
			sz[now]+=sz[a[now][i]];
		}
	}
	for(int i=0;i<a[now].size();i++){
		for(int j=0;j<lf[a[now][i]].size();j++){
			dfs2(now,lst,0,0,1,{i,j});
		}
	}
}
int main(){
	file();
	ios::sync_with_stdio(0);
	cin>>c>>T;
	while(T--){
		if(c==6||c==7){
			cout<<0<<endl;
			continue;
		}
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<endl;
		for(int i=1;i<=n;i++){
			a[i].clear();
			lf[i].clear();
		}
		ans=0;
	}
	return 0;
}
//I often recall the past.

