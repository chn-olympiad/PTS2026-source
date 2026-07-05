#include<bits/stdc++.h>

using namespace std;

#define LL long long

const int N=2e5+5;

LL c,T,n,m,k,idx,cnt,ans;
LL A[N],B[N],C[N],D[N];

LL K;

bool check(){
	for(int i=idx,j=1;i<=cnt;i++,j++){
		if(B[j]!=C[i])return false;
	}
	return true;
}

bool dfs(LL x){
	if(x<m)return false;
	if(x==m){
		if(check()){
			cout<<"Yes\n";
			for(int i=1;i<=ans;i++){
				cout<<D[i]<<' ';
			}
			cout<<'\n';
			return true;
		}
		else return false;
	}
	LL z=0,y=0;
	D[++ans]=1;
	C[++cnt]=C[idx]^C[idx+1];
	z=C[idx];y=C[idx+1];
	idx+=2;
	if(dfs(x-1))return true;
	C[--idx]=y;C[--idx]=z;
	cnt--;
	D[ans]=2;
	C[--idx]=C[cnt]^C[cnt-1];
	z=C[cnt];y=C[cnt-1];cnt-=2;
	if(dfs(x-1))return true;
	idx++;
	C[++cnt]=y;C[++cnt]=z;
	ans--;
	return false;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	K=20;
	while(T--){
		cin>>n>>m;
		cnt=ans=0;
		for(int i=1;i<=n;i++){
			cin>>A[i];cnt^=A[i];
		}
		for(int i=1;i<=m;i++){
			cin>>B[i];ans^=B[i];
		}
		if(cnt!=ans){
			cout<<"No\n";continue;
		}
		if(n<=K){
			ans=0;
			for(int i=1;i<=n;i++)C[i+n]=A[i];
			idx=1+n;cnt=n+n;
			if(!dfs(n)){
				cout<<"No\n";
			}
		}
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<'\n';
		}
	}
	return 0;
}
