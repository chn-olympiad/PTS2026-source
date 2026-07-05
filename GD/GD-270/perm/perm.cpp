#include <bits/stdc++.h>
#include "perm.h"
#define up(a,b,c) for(int (a)=(b);(a)<=(c);(a)++)
#define dn(a,b,c) for(int (a)=(b);(a)>=(c);(a)--)
#define Max(x,y) (((x)>(y))?(x):(y))
#define Min(x,y) (((x)<(y))?(x):(y))
using namespace std;
using vi=vector<int>;
void init(int c, int t){
	return ;
}int ans[30005],L[30005],R[30005];
bool vis[30005];
std::vector<int> perm(int n){
	up(i,0,n+1)L[i]=R[i]=0,ans[i]=-1,vis[i]=false;
	int pos=1,pre=n+1,x=n+1;
	while(pos<=n-1&&x){
		x=query(pos,n-1);
		if(pre==x)ans[pos-1]=-1;
		else vis[x]=true,ans[pos-1]=x;
		if(!x)break;
		pre=x;pos++;
	}
	pos--;ans[pos]=0;
	x=n+1,pre=n+1;
	int rpos=n-2;
	while(rpos>=pos){
		x=query(0,rpos);
		if(pre==x)ans[pos+1]=-1;
		else vis[x]=true,ans[rpos+1]=x;
		pre=x;rpos--;
	}
//	up(i,0,n-1)cout<<ans[i]<<" \n"[i==n-1];
	int now=-1;
	up(i,0,n-1){
		if(ans[i]==-1)L[i]=now;
		else now=ans[i];
	}
	now=-1;
	dn(i,n-1,0){
		if(ans[i]==-1)R[i]=now;
		else now=ans[i];
	}
	vector<pair<int,int>> need;
	int used=n-1;
	up(i,0,n-1)if(ans[i]==-1)need.push_back({Max(L[i],R[i])+1,i});
	sort(need.begin(),need.end(),[&](pair<int,int> x,pair<int,int> y){
		if(x.first==y.first)return x.second<y.second;
		return x.first>y.first;
	});
	for(auto v:need){
		while(vis[used])used--;
		ans[v.second]=used;
//		cout<<used<<' '<<v.second<<' '<<v.first<<'\n';
		vis[used]=true;
	}
//	cout<<'\n';
	vi ret;
	up(i,0,n-1)ret.push_back(ans[i]);
//	for(int v:ret)cout<<v<<' ';cout<<'\n';
	return ret;
}
//int main(){
//	return 0;
//}
