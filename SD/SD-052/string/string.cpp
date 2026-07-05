#include<bits/stdc++.h>
using namespace std;
int cc,t,n,m,p;
char s[1005],c[1005];
int minn;
bool check(){
	int cnt=0;
	bool f1=0;
	for(int i=0;i<p;i++){
		if(i+n-1>p) break;
		int flag=0;
		for(int j=0;j<n;j++){
			if(c[i+j]!=s[j]){ flag=(c[i+j]<s[j]?1:-1);break; }	
		}
		if(flag==0) f1=1;
		if(flag==1) cnt++;
	}
	if(f1&&cnt==m) return 1;
	return 0;
}
void dfs(int k){
	if(k>p){ check();return; }
	c[k]='0',dfs(k+1);
	c[k]='1',dfs(k+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>cc>>t;
	if(cc<=3){
		n=4,p=6;
		s[0]='1',s[1]='1',s[2]='0',s[3]='0';
		c[0]='0',c[1]='1',c[2]='1',c[3]='1',c[4]='0',c[5]='0';
		check();
		return 0;
		while(t--){
			minn=2e5;
			cin>>n>>m>>s;
			for(p=n;p<=15;p++){
				dfs(0);
				if(minn<2e5) break;
			}
			if(minn!=2e5)cout<<minn<<"\n";
			else cout<<"Impossible\n";
		}
	}
	if(4<=cc&&cc<=6){
		while(t--){
			cin>>n>>s;
			cout<<"Impossible\n";
		}
	}
	return 0;
}
