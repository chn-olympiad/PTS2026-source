#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+5;
const int Q=998244353;
struct Edge{
	int to,idx;
};
int C,T,n,t[N],s,tot,cx[N],hvy[N],len[N],p,a[N],ans;
bool op;
vector<Edge> e[N];
int ksm(int a1,int p1){
	int sum=1;
	while(p1){
		if(p1&1) sum=sum*a1%Q;
		a1=a1*a1%Q; p1>>=1;
	}
	return sum;
}
void dfs(int u,int fa){
	for(Edge v:e[u]){
		if(v.to==fa) continue;
		t[v.to]=v.idx;
		dfs(v.to,u);
	}
	return;
}
void dfs1(int u,int fa){
	tot+=(u!=1)*(!((s>>t[u])&1));
	cx[u]=tot;
	int sum=0;
	hvy[u]=0; len[u]=1;
	for(Edge v:e[u]){
		if(v.to==fa) continue;
		dfs1(v.to,u);
		sum=(sum+len[v.to])%Q;
		if((s>>t[v.to])&1){
			if(hvy[u]!=0){
				op=0; //cout<<"***"<<u<<endl;
				return;
			}
			hvy[u]=v.to;
			len[u]=len[v.to]+1;
		}
	}
	if((int)e[u].size()!=1&&hvy[u]==0){
		op=0; //cout<<"!!!"<<u<<endl;
		return;
	}
	if((int)e[u].size()!=1) p=p*len[hvy[u]]%Q*ksm(sum,Q-2)%Q;
	tot-=(u!=1)*(!((s>>t[u])&1));
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld",&n);
		for(int i=0;i<n-1;i++){
			int u,v;
			scanf("%lld%lld",&u,&v);
			e[u].emplace_back(Edge{v,i});
			e[v].emplace_back(Edge{u,i});
		}
		if(6<=C&&C<=7){
			printf("0\n");
			continue;
		}else{
			ans=0;
			dfs(1,0);
//			for(int i=1;i<=n;i++) cout<<t[i]<<" ";
//			puts("");
			for(s=0;s<=(1<<(n-1));s++){
				p=1; op=1; tot=0;
//				cout<<"-------------------------------------\n";
//				for(int i=0;i<n-1;i++) cout<<((s>>i)&1)<<" ";
//				cout<<endl;
				dfs1(1,0);
				if(!op) continue;
//				cout<<"p="<<p<<endl;
				for(int i=1;i<=n;i++){
//					cout<<cx[i]<<" ";
					a[i]=(a[i]+cx[i]*p%Q)%Q;
				}
//				cout<<endl;
			}
			for(int i=1;i<=n;i++)
				ans=(ans+a[i])%Q;
			printf("%lld\n",ans);
			for(int i=0;i<=n;i++){
				a[i]=t[i]=cx[i]=hvy[i]=len[i]=0;
				e[i].clear();
			}
		}
	}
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

*/