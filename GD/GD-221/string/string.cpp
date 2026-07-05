#include<bits/stdc++.h>

using namespace std;

#define LL long long

const int N=2e5+5;

LL c,T,n,m,k,idx,cnt,ans;
LL A[N],B[N];
string s;

bool check1(LL x,LL y){
	LL op=min(n,y-x+1);
	for(int i=1,j=x;i<=op;i++,j++){
		if(A[i]!=B[j]){
			return A[i]>B[j];
		}
	}
	return y-x+1<n;
}

bool check2(LL x){
	if(x<n)return false;
	for(int i=1;i<=x-n+1;i++){
		LL y=0;
		for(int j=1;j<=n;j++){
			if(B[i+j-1]!=A[j])break;
			else y++;
		}
		if(y==n)return true;
	}
	return false;
}

bool check(LL x){
	if(!check2(x))return false;
	LL y=0;
	for(int i=1;i<=x;i++){
		for(int j=i;j<=x;j++){
		    if(check1(i,j))y++;
		}
	}
	return y==m;
}

bool dfs1(LL x,LL y){
	if(x>y){
		if(check(y)){
			for(int i=1;i<=y;i++){
				cout<<B[i];
			}
			cout<<'\n';
			return true;
		}
		return false;
	}
	B[x]=0;
	if(dfs1(x+1,y))return true;
	B[x]=1;
	return dfs1(x+1,y);
}

bool dfs(LL x){
	if(x>15)return false;
	if(x>=n&&dfs1(1,x))return true;
	return dfs(x+1);
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		cin>>s;
		for(int i=1;i<=n;i++){
			A[i]=s[i-1]-'0';
		}
		if(c<=3){
			if(!dfs(1))cout<<"Impossible\n";
		}
		else if(c<=6){
			cnt=n*(n+1)/2-1;
			if(m<cnt)cout<<"Impossible\n";
			else if(m==cnt)cout<<s<<'\n';
			else{
				cout<<"gg\n";
			}
		}
		else{
			;
		}
	}
	return 0;
}
