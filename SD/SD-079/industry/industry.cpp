#include<iostream>
#include<algorithm>
#include<cstring>
#include<vector>

#define ll long long

using namespace std;

const int N=2e3+10;

int c,n,m;

int a[N][N],f[N][N];

vector<int> vt[N];

void dfs(int rt,int u,int fa){
	for(int i=0;i<vt[u].size();i++){
		int v=vt[u][i];
		if(v==fa) continue;
		dfs(rt,v,u);
		a[rt][u]+=a[rt][v]+1;
	}
}

struct nn{
	int num,bh;
}aa[N][N];

bool cmp(nn x,nn y){
	return x.num>y.num;
}

void qiu(){
	for(int i=1;i<=n;i++){
		dfs(i,i,0);
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			aa[i][j]={a[i][j],j};
		}
		sort(aa[i]+1,aa[i]+1+n,cmp);
		int lst=0;
		for(int j=1;j<=n;j++){
			f[i][aa[i][j].bh]=lst+1;
			while(aa[i][j+1].num==aa[i][j].num){
				j++;
				f[i][aa[i][j].bh]=lst+1;
			}
			lst=j;
		}
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
	qiu();
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(f[s][t]<=r){
			cout<<1<<"\n";
		}else{
			cout<<0<<"\n";
		}
	}
	return 0;
}
