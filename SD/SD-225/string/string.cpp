#include<bits/stdc++.h>
using namespace std;
int TEXT,T,n,k,f,m;
char ch[205],t[300005];
void dfs(int xian){
	int zong=0,ff=0;
	for(int l=1;l<xian;l++)
		for(int r=l;r<xian;r++){
			int fff=0;
			for(int k=l;k<=r;k++){
				if(k-l+1>n){
					fff=1;
					break;
				}
				if(t[k]=='0'&&ch[k-l+1]=='1'){
					++zong,fff=1;
					break;
				}
				if(t[k]=='1'&&ch[k-l+1]=='0'){
					fff=1;
					break;
				}
				
			}
			if(fff==0){
				if(r-l+1<n) ++zong;
				else ff=1;
			}
		}
	if(ff==1&&zong==k){
		f=1;
		for(int i=1;i<xian;i++) cout<<t[i];
		return;
	}
	if(xian==16||f==1) return;
	t[xian]='0';
	dfs(xian+1); 
	t[xian]='1';
	dfs(xian+1);
}
void solve1(){
	m=n;
	int zong=0,xian=n-1;
	for(int i=1;i<=m;i++) zong+=min(i,n-1),t[i]='0';
	if(zong>k){
		cout<<"Impossible"<<'\n';
		return;
	}
	while(zong<k){
		++m;
		if(zong+xian<=k){
			zong+=xian;t[m]='0';
			xian=min(xian+1,n-1);
			continue;
		}
		t[m]='1';t[++m]='0';
		xian=1;
		zong+=xian;
	}
	if(zong==k)
		for(int i=1;i<=m;i++) cout<<t[i];
	cout<<'\n';
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>TEXT>>T;
	while(T--){
		cin>>n>>k;f=0;
		for(int i=1;i<=n;i++) cin>>ch[i];
		if(TEXT<=3){
			dfs(1);
			if(f==0) cout<<"Impossible";
			cout<<'\n';
			continue;
		}
		if(TEXT<=6){
			solve1();
			continue;
		}
	}
}	
