#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,m,XX;
int cnt[N];
vector<int> v1,v2;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		cnt[x]++;
		cnt[y]++;
	}
	cin>>m;
	if(c==1||c==0){
		for(int i=1;i<=n;i++){
			if(cnt[i]==n-1){
				XX=i;
			}
		}
		while(m--){
			int s,t,op1,op2,r,ans=0;
			cin>>s>>t>>op1>>op2>>r;
			v1.clear(); v2.clear();
			if(op1==0)v1.push_back(s);
			else{
				v1.push_back(s);
				if(s!=t){
					v1.push_back(XX);
					if(t!=XX)v1.push_back(t);
				}
			}
			if(op2==0)v2.push_back(t);
			else{
				v2.push_back(t);
				if(s!=t){
					v2.push_back(XX);
					if(s!=XX)v2.push_back(s);
				}
			}
			for(int x:v1){
				for(int y:v2){
					int rk;
					if(x==y)rk=1;
					else if(y==XX||x==XX)rk=2;
					else rk=3;
					if(rk<=r)ans++;
				}
			}
			cout<<ans<<'\n';
		}
	}
	return 0;
}
