#include<bits/stdc++.h>
#define INF 2e18
#define endl '\n'
#define int long long
#define fi first
#define se second
#define mem(x,v) memset(x,v,sizeof x)
using namespace std;
const int N = 1e5+5;

int c,n,m;
int num[N],rt;
int X[5],Y[5];

signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	if(c==0||c==1){
		for(int i=1,u,v;i<n;i++)cin>>u>>v,num[u]++,num[v]++;
		for(int i=1;i<=n;i++)if(num[i]==n-1)rt=i;
		cin>>m;
		for(int i=1,s,t,ox,oy,r,ans;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r,X[0]=Y[0]=0,ans=0;
//			if(i!=6)continue;
			if(t==rt)swap(s,t),swap(ox,oy);
			if(s==rt){
				if(ox==0)X[++X[0]]=s;
				if(ox==1)X[++X[0]]=s,X[++X[0]]=t;
				if(oy==0)Y[++Y[0]]=t;
				if(oy==1)Y[++Y[0]]=s,Y[++Y[0]]=t;
			} 
			else{
				if(ox==0)X[++X[0]]=s;
				if(ox==1)X[++X[0]]=s,X[++X[0]]=rt,X[++X[0]]=t;
				if(oy==0)Y[++Y[0]]=t;
				if(oy==1)Y[++Y[0]]=s,Y[++Y[0]]=rt,Y[++Y[0]]=t;
			}
//			for(int u=1;u<=X[0];u++)cout<<X[u]<<" ";cout<<endl;
//			for(int u=1;u<=Y[0];u++)cout<<Y[u]<<" ";cout<<endl;
			for(int u=1;u<=X[0];u++)for(int v=1;v<=Y[0];v++){
				int x=X[u],y=Y[v],f;
//				cout<<x<<" "<<y<<endl;
				if(x==rt&&y==rt)f=1;
				else if(x==rt||y==rt)f=2;
				else{
					if(x==y)f=1;
					else f=3;
				}
				if(f<=r)ans++;
			}
			cout<<ans<<endl;
		}
	}
	return 0;
}
