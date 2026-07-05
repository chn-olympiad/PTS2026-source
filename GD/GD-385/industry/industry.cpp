#include<bits/stdc++.h>
using namespace std;
int c,n,u,v,d[500010],m,s,t,opx,opy,r,rt;
vector<int>vc[100010];
bool check(int x,int y){
	if(x==rt){
		if(y!=x){
			if(2<=r)return 1;
			return 0;
		}
		else{
			if(1<=r)return 1;
			return 0;
		}
	}
	else{
		if(y==x){
			if(1<=r)return 1;
			return 0;
		}
		if(y==rt){
			if(2<=r)return 1;
			return 0;
		}
		if(3<=r)return 1;
		return 0;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		d[u]++;
		d[v]++;
		if(d[u]==n-1){
			rt=u;
		}
		if(d[v]==n-1){
			rt=v;
		}
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>opx>>opy>>r;
		if(opx==0&&opy==0){
			if(check(s,t)){
				cout<<1<<endl;
			}
			else{
				cout<<0<<endl;
			}
		}
		if(opx==0&&opy==1){
			if(s==t){
				if(check(s,s)){
					cout<<1<<endl;
				}
				else{
					cout<<0<<endl;
				}
			}
			else{
				int ans=0;
				if(s==rt||t==rt){
					if(check(s,s))ans++;
					if(check(s,t))ans++;
					cout<<ans<<endl;
				}
				else{
					if(check(s,s))ans++;
					if(check(s,t))ans++;
					if(check(s,rt))ans++;
					cout<<ans<<endl;
				}
			}
		}
		if(opx==1&&opy==0){
			if(s==t){
				if(check(s,t)){
					cout<<1<<endl;
				}
				else{
					cout<<0<<endl;
				}
			}
			else{
				int ans=0;
				if(s==rt||t==rt){
					if(check(t,t))ans++;
					if(check(s,t))ans++;
					cout<<ans<<endl;
				}
				else{
					if(check(t,t))ans++;
					if(check(s,t))ans++;
					if(check(rt,t))ans++;
					cout<<ans<<endl;
				}
			}
		}
		if(opx==0&&opy==1){
			if(s==t){
				if(check(s,t)){
					cout<<1<<endl;
				}
				else{
					cout<<0<<endl;
				}
			}
			else{
				int ans=0;
				if(s==rt||t==rt){
					if(check(s,t))ans++;
					if(check(t,t))ans++;
					if(check(s,s))ans++;
					if(check(t,s))ans++;
					cout<<ans<<endl;
				}
				else{
					if(check(t,t))ans++;
					if(check(s,t))ans++;
					if(check(rt,t))ans++;
					if(check(t,s))ans++;
					if(check(s,s))ans++;
					if(check(rt,s))ans++;
					if(check(t,rt))ans++;
					if(check(s,rt))ans++;
					if(check(rt,rt))ans++;
					cout<<ans<<endl;
				}
			}
		}
	}
}
