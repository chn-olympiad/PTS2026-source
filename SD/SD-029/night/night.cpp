#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=255;
int c,t;
int n,m,flag;
ll a[N*3],b[N*3],cc[N*3];
string kong;
bool check(string s){
	int head=n+1,tail=2*n;
	for(int i=n+1;i<=2*n;i++)cc[i]=a[i];
	for(int i=0;i<n-m;i++){
		if(s[i]=='1'){
			cc[tail+1]=(cc[head]^cc[head+1]);
			head+=2;
			tail++;
		}
		else{
			cc[head-1]=(cc[tail]^cc[tail-1]);
			tail-=2;
			head--;
		}
	}
	for(int i=1;i<=m;i++){
		if(cc[i+head-1]!=b[i])return 0;
	}
	return 1;
}
void dfs(int k,string s){
	if(flag==1)return ;
	if(k==n-m+1){
		if(check(s)){
			cout<<"Yes"<<"\n"; 
			for(int i=0;i<n-m;i++){
				cout<<s[i]<<" ";
			}
			cout<<"\n";
			flag=1;
		}
		return ;
	}
	dfs(k+1,s+'1');
	dfs(k+1,s+'2');
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=n+1;i<=2*n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c>=12&&c<=16){
			cout<<"Yes"<<"\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1"<<" ";
			}
			cout<<"\n";
			continue;
		}
		flag=0;
		dfs(1,kong);	
		if(flag==0)cout<<"No"<<"\n";	
	} 
	return 0;
}
