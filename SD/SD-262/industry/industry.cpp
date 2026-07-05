#include <bits/stdc++.h>

#define int long long
//#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define pb emplace_back
#define piii pair<int,pair<int,int>>

using namespace std;

const int N=200010,mod=998244353;

bool BE;

int c,n,u,v,s,t,ox,oy,r,m;

int dag[N],ooo;

bool ED;

signed main(){
//	cerr<<abs(&ED-&BE)/1024.0/1024.0<<"\n";
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		dag[u]++;
		dag[v]++;
		if(dag[u]==n-1){
			ooo=u;
		}
		if(dag[v]==n-1){
			ooo=v;
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
			vector<int> a1;
			vector<int> a2;
			if(ox==0)a1.pb(s);
			else {
				a1.pb(s);
				if(s!=t)a1.pb(t);
				if(s!=ooo&&t!=ooo)
				a1.pb(ooo);
			}
			if(oy==0)a2.pb(t);
			else {
				a2.pb(s);
				if(s!=t)a2.pb(t);
				if(s!=ooo&&t!=ooo)
				a2.pb(ooo);
			}
			int ans=0;
			for(int aa:a1)for(int aaa:a2){
				if(aa==ooo){
					if(aaa!=ooo||(r==n))
					ans++;
				}
				if(aa!=ooo){
					if(aa==aaa){
						if(r==n)ans++;
					}
					else if(aaa==ooo){
							if(r>=n-1)ans++;
					}
					else ans++;
				}
			}
			cout<<ans<<"\n";
	}
	return 0;
}
