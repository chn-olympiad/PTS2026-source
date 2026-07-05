#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
#define mod 998244353
#define INF 1e18
using namespace std;

int c,n,m,pos;
vector<int> t[100005];
int d[100005]; 

int getd(int u,int v){
	if(u==v)return 1;
	if(u==pos||v==pos)return 2;
	return 3;
}

void solve1(){
	for(int i=1;i<=n;i++){
		if(d[i]==n-1){
			pos=i;break;
		}
	}
	for(int k=1;k<=m;k++){
		int s,t,x,y,r,ans=0;
		cin>>s>>t>>x>>y>>r;
		int a[5],b[5],top1=0,top2=0,flag=0;
		if(s!=pos&&t!=pos)flag=1;
		if(x==0&&y==0){
			a[0]=s;b[0]=t;
		}
		if(x==0&&y==1){
			a[0]=s;b[0]=s;b[1]=t;top2=1;
			if(flag)b[2]=pos,top2++;
		}
		if(x==1&&y==0){
			a[0]=s;a[1]=t;b[0]=s;top1=1;
			if(flag)a[2]=pos,top1++;
		}
		if(x==1&&y==1){
			a[0]=s;a[1]=t;b[0]=s;b[1]=t;top1=1;top2=1;
			if(flag)a[2]=pos,b[2]=pos,top1++,top2++;
		}
		for(int i=0;i<=top1;i++){
			for(int j=0;j<=top2;j++){
				if(getd(a[i],b[j])<=r)ans++;
			}
		}
		cout<<ans<<"\n"; 
	}
}
void solve2(){
	while(m--){
		int s,t,x,y,r,ans=0;
		cin>>s>>t>>x>>y>>r;
		if(x==0||y==0)ans=1;
		//else ans=lca(x,y);
	}
}
void solve3(){
	
}

signed main(){
	ios::sync_with_stdio(false);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		t[u].push_back(v);
		t[v].push_back(u);
		d[u]++;d[v]++;
	}
	cin>>m;
	if(c==1)solve1();
    if(c==2)solve2();
    if(c==3||c==4)solve3();
}

