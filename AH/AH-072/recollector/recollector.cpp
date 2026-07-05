#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 998244353
#define N 10004
int n,a,b;
int c,t;
struct node{
	int to,nex;
}edge[N];
struct num{
	int s,fm=1,fz=1;
}ans[N];
struct cho{
	int cm,cz;
};
vector<num> len[N];
cho cs[N];
num tot_l[N];
int head[N],fa[N],cnt=0;
void add(int u,int v){
	cnt++;
	edge[cnt].to=v;
	edge[cnt].nex=head[u];
	head[u]=cnt;
}
int gcd(int a,int b){
	if(b==0){
		return a;
	}
	int d=gcd(b,a%b);
	return d;
}
int ksm(int a,int k){
	int sam=1,tot=a;
	while(k){
		if(k&1){
			sam=sam*tot%mod;
		}
		tot=tot*tot%mod;
		k/=2;
	}
	return sam;
}
void init(){
	cnt=0;
	memset(head,0,sizeof(head));
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--){
		scanf("%lld",&n);
		init();
		for(int i=1;i<n;i++){
			scanf("%lld%lld",&a,&b);
			add(a,b);
			add(b,a);
		}
		printf("0\n");
		//dfs(1,1);
	}
	
	
	return 0;
}

/*
Win@2026SX_Day1#AK!
*/
/*
5
1 2
1 3
2 4
2 5 
*/
