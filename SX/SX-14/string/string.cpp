#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t;
int n,k;
string s;
bool ff=0,ss=0;
string a,ll;
void dfs(int x,int h){
	if(ff==1)return ;
	if(x==h){
		int u=a.find(s);

		if(u>n||u<0)return ;
		int sum=0;
		for(int i=0;i<h;i++){
			for(int j=i;j<h;j++){
				ll.clear();
				for(int o=i;o<=j;o++){
					ll=ll+a[o];
				}
				//cout<<ll<<' '<<i<<' '<<j<<' '<<h<<endl;
				if(ll<s)sum++;
				if(sum>k)return ;
			}
		}
		if(sum==k){
			cout<<a<<'\n';
			ff=1;
			return ;
		}
		else return ;
	}
	string b=a;
	a=a+'0';
	dfs(x+1,h);
	a=b;
	string bb=a;
	a=a+'1';
	dfs(x+1,h);
	a=bb;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		ss=0;
		for(int i=n;i<=15;i++){
			a.clear();
			ff=0;
			dfs(0,i);
			if(ff==1){
				ss=1;
				break;
			}
		}
		if(ss==0)cout<<"Impossible"<<'\n';

	}

	return 0;
}
/*
0 1
1 1
1
*/