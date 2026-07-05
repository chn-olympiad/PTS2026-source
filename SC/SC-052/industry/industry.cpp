#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,n,m;
ll spe;
ll ed[100005][2];
bool chk(ll x,ll y,ll r){
	if(x==spe){
		if(y==spe){
			return 1;
		}
		else{
			return r>1;
		}
	}
	else{
		if(y==x) return 1;
		if(y==spe) return r>1;
		return r>2;
	}
} 
void sub1(){
	cin>>n;
	for(ll i=1;i<n;i++){
		cin>>ed[i][0]>>ed[i][1];
	}
	if(n==2){
		spe=1;
	}
	else{
		if(ed[1][0]==ed[2][0]) spe=ed[2][0];
		if(ed[1][1]==ed[2][0]) spe=ed[2][0];
		if(ed[1][1]==ed[2][1]) spe=ed[2][1];
		if(ed[1][0]==ed[2][1]) spe=ed[2][1];
	}
	cin>>m;
	while(m--){
		ll s,t,x,y,r;
		cin>>s>>t>>x>>y>>r;
		ll ans=0;
		if(x==0){
			if(y==0){
				ans+=chk(s,t,r); 
			}
			else{
				if(s==spe||t==spe){
					ans+=chk(s,s,r);
					ans+=chk(s,t,r);
				}
				else{
					ans+=chk(s,s,r);
					ans+=chk(s,spe,r);
					ans+=chk(s,t,r);
				}
			}
		}
		else{
			if(y==0){
				if(s==spe||t==spe){
					ans+=chk(s,t,r);
					ans+=chk(t,t,r);
				}
				else{
					ans+=chk(s,t,r);
					ans+=chk(spe,t,r);
					ans+=chk(t,t,r);
				}
			}
			else{
				if(s==spe||t==spe){
					ans+=chk(s,t,r);
					ans+=chk(s,s,r);
					ans+=chk(t,t,r);
					ans+=chk(t,s,r);
				}
				else{
					ans+=chk(s,s,r);
					ans+=chk(s,t,r);
					ans+=chk(s,spe,r);
					ans+=chk(spe,s,r);
					ans+=chk(spe,t,r);
					ans+=chk(spe,spe,r);
					ans+=chk(t,s,r); 
					ans+=chk(t,spe,r); 
					ans+=chk(t,t,r); 
				}
			}
		}
		cout<<ans<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	sub1();
}