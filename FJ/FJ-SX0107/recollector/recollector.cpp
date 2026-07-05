#include <bits/stdc++.h>
using namespace std;
#define int long long
int p=998244353,n;
vector<int>bian[5005];
int sd[5005],ansa,ansb;
struct sbb{
	int cd;
	int a,b;
	int zz;
	int fz;
}sb[5005];
struct ANS{
	int a,b;
	int zz;
	int fz;
}ans[5005];
int ksm(int x,int y){
	int ans=1;
	while(y!=0){
		if(y%2==1){
			ans*=x;
			ans%=p;
			
		}
		x*=x;
		x%=p;
		y/=2;
	}
	return ans;
}
int dfs(int wz,int fa){
	int maxx=1,zh=0;
	for(auto nwz:bian[wz]){
		if(nwz==fa)continue;
		int DFS=dfs(nwz,wz);
		maxx=max(DFS+1,maxx);
		zh+=DFS;
	}
	sd[wz]=maxx;
	for(auto nwz:bian[wz]){
		if(nwz==fa)continue;
		sb[nwz].a=sd[nwz];
		sb[nwz].b=zh;
//		if(wz==1&&nwz==2)zh=6,sd[nwz]=5;
//		if(wz==1&&nwz==3)zh=6,sd[nwz]=1;
		int KSM=ksm(zh,p-2);
		sb[nwz].zz=sd[nwz]*KSM%p;
		sb[nwz].fz=(zh-sd[nwz])*KSM%p;
	}
	return maxx;
}
void ddfs(int wz,int fa){
	for(auto nwz:bian[wz]){
		if(nwz==fa)continue;
		ans[nwz].a=ans[wz].a*sb[nwz].a+(ans[wz].a+ans[wz].b)*(sb[nwz].b-sb[nwz].a);
		ans[nwz].b=ans[wz].b*sb[nwz].b;
		ans[nwz].zz=ans[wz].zz*sb[nwz].zz+(ans[wz].zz+1)*sb[nwz].fz;
		ansa+=ans[nwz].zz;
		ansa%=p;
		ddfs(nwz,wz);
	}
	return ;
}
void chuli(){
	cin>>n;
	for(int i=1;i<=n;i++)sb[i].cd=sb[i].a=sb[i].b=sd[i],bian[i].clear();
	for(int i=1;i<n;i++){
		int a,b;
		cin>>a>>b;
		bian[a].push_back(b);
		bian[b].push_back(a);
	}
	dfs(1,0);
	ansa=0;
	ddfs(1,0);
	cout<<ansa%p<<'\n';
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--)chuli();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
156866979
*/
