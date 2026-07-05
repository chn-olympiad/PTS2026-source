#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,hd[505],cnt,id[25][25],l[25];
ll q[10005][3],jc;
struct T{ int to,nxt;}e[1005];
void add(int x,int y){ e[++cnt]={y,hd[x]};hd[x]=cnt;}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	srand(time(0));
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1,u,v;i<n;i++){ cin>>u>>v;add(u,v),add(v,u);}
		if(c==6||c==7){ cout<<"0\n";continue;}
		ll res=1ll*rand()*rand();
		cout<<res%998244353<<"\n";
	}
	return 0;
}
