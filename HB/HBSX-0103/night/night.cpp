#include<bits/stdc++.h>
using namespace std;
int t;
int n,m;
stack<int> ans;
stack<int> out;
int f[255];
struct node{
	int l;
	int num;
	int r;
};
node p[255];
bool hav=false;
bool check(){
	int u=p[0].r;
	for(int i=1;i<=m;i++){
		if(p[u].num!=f[i])
		return false;
		u=p[u].r;
	}
	return true;
}
void dfs(int step){
	if(step==n-m+1){
		if(check()){
			hav=true;
		}
		return;
	}
	int rone=p[0].r;
	int rtwo=p[p[0].r].r;
	int rthree=p[rtwo].r;
	int lone=p[n+1].l;
	int ltwo=p[p[n+1].l].l;
	int lthree=p[ltwo].l;
	p[rtwo].num^=p[rone].num;
	p[0].r=rthree;
	p[rthree].l=0;
	p[rtwo].l=lone;
	p[lone].r=rtwo;
	p[rtwo].r=n+1;
	p[n+1].l=rtwo;
	ans.push(1);
	dfs(step+1);
	if(hav)
	return;
	ans.pop();
	p[rtwo].num^=p[rone].num;
	p[rtwo].r=rthree;
	p[rthree].l=rtwo;
	p[0].r=rone;
	p[rone].r=rtwo;
	p[lone].r=n+1;
	p[n+1].l=lone;
	p[rtwo].l=rone;
	p[rone].l=0;
	
	
	p[ltwo].num^=p[lone].num;
	p[n+1].l=lthree;
	p[lthree].r=n+1;
	p[ltwo].l=0;
	p[ltwo].r=rone;
	p[rone].l=ltwo;
	p[0].r=ltwo;
	ans.push(2);
	dfs(step+1);
	if(hav)
	return;
	ans.pop();
	p[ltwo].num^=p[lone].num;
	p[ltwo].r=lone;
	p[lthree].r=ltwo;
	p[n+1].l=lone;
	p[0].r=rone;
	p[rone].l=0;
	
	
}
int main(){
freopen("night.in","r",stdin);
freopen("night.out","w",stdout);
	cin>>t;
	cin>>t;
	while(t--){
		cin>>n>>m;
		p[0].r=1;
		p[n+1].l=n;
		for(int i=1;i<=n;i++){
			cin>>p[i].num;
			p[i].l=i-1;
			p[i].r=i+1;
		}
		for(int i=1;i<=m;i++){
			cin>>f[i];
		}
		if(n==m){
			if(!check())
			{
				cout<<"No"<<endl;
				continue;
			}
			cout<<"Yes"<<endl;
			cout<<endl;
			continue;
		}
		dfs(1);
		if(hav){
			cout<<"Yes"<<endl;
			while(!ans.empty()){
				out.push(ans.top());
				ans.pop();
			}
			while(!out.empty()){
				cout<<out.top()<<" ";
				out.pop();
			}
			cout<<endl;
		}else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
