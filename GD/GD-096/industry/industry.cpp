#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=1e5+5;
int n,m,buk[N],rt;
int a[N],b[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int Cn;cin>>Cn;cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		buk[u]++,buk[v]++;
	}
	for(int i=1;i<=n;i++)
		if(buk[i]==n-1){rt=i;break;}
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(Cn==1){
			int cnta=0,cntb=0,ans=0;
			
			if(!ox)a[++cnta]=s;
			else{
				if(s!=rt)a[++cnta]=s;
				a[++cnta]=rt;
				if(t!=rt)a[++cnta]=t;
			}
			
			if(!oy)b[++cntb]=t;
			else{
				if(s!=rt)b[++cntb]=s;
				b[++cntb]=rt;
				if(t!=rt)b[++cntb]=t;
			}
			
			for(int i=1;i<=cnta;i++){
				int u=a[i];
				for(int j=1;j<=cntb;j++){
					int v=b[j];
					if(n>=3){
						if(u==rt){
							if(v==rt)ans+=(1<=r);
							else ans+=(2<=r);
						}
						else {
							if(v==u)ans+=(1<=r);
							else if(v==rt)ans+=(2<=r);
							else ans+=(3<=r);
						}
					}
					else {
						if(u==v)ans+=(1<=r);
						else ans+=(2<=r);
					}
				}
			}
			cout<<ans<<'\n';
		}
		else cout<<'0'<<'\n';
	}
	return 0;
}

