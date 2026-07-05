#include <bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
const int NR=255;
int C,t,n,m,a[NR],b[NR],c[NR],pth[NR],apt[NR],flag=0;
void Dfs(int u,vector<int>c){
	if(u>n-m){
		rep(i,1,m)if(c[i]!=b[i])return;
		rep(i,1,n-m)apt[i]=pth[i];flag=1;
		return;
	}
	pth[u]=1;
	vector<int>nh;nh.push_back(0);
	rep(i,3,c.size()-1)nh.push_back(c[i]);
	nh.push_back(c[1]^c[2]);
	Dfs(u+1,nh);pth[u]=2;
	nh.clear();nh.push_back(0);
	nh.push_back(c[c.size()-1]^c[c.size()-2]);
	rep(i,1,c.size()-3)nh.push_back(c[i]);
	Dfs(u+1,nh);
}
void work(){
	cin>>n>>m;
	rep(i,1,n)cin>>a[i];
	rep(i,1,m)cin>>b[i];
	if(C<=2){
	flag=0;
	vector<int>beg;beg.push_back(0);
	rep(i,1,n)beg.push_back(a[i]);
	Dfs(1,beg);
	if(flag){
		cout<<"Yes\n";
		rep(i,1,n-m)cout<<apt[i]<<' ';
		cout<<'\n';
	}else{
		cout<<"No\n";
	}
	}else if(C==3){
		int xooor=0;
		rep(i,1,n)xooor^=a[i];
		if(xooor==b[1]){
			cout<<"Yes\n";
			rep(i,1,n-1)cout<<1<<' ';
			cout<<'\n';
		}else{
			cout<<"No\n";
		}
	}
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>t;
	while(t--)work();
	return 0;
}