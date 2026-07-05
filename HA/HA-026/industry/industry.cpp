#include<bits/stdc++.h>
using namespace std;
int c,n,mid;
int u,v;
int m,s,t,r,ox,oy,ans,opt;
bool dn[100010];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		if(dn[u])mid=u;
		if(dn[v])mid=v;
		dn[u]=1,dn[v]=1;
	}
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		opt=ox*2+oy;
		if(s==t)ans=1;
		else{
			if(s!=mid&&t!=mid){
				if(opt==0){
					ans=min(3,r)/3;
				}
				if(opt==1||opt==2){
					ans=min(3,r);
				}
				if(opt==3){
					if(r==1)ans=3;
					if(r==2)ans=7;
					if(r>=3)ans=9;
				}
			}
			if(s==mid||t==mid){
				if(opt==0)ans=min(2,r)/2;
				if(opt==1||opt==2)ans=min(2,r);
				if(opt==3)ans=min(2,r)*2;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}
