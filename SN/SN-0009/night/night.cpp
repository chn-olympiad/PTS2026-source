#include<bits/stdc++.h>

using namespace std;

typedef long long ll;

vector<int> a,b;
int n,m;
vector<int> answer;

vector<int> op1(vector<int> now){
	vector<int> tmp(now);
	int x=tmp[0]^tmp[1];
	tmp.erase(tmp.begin());
	tmp.erase(tmp.begin());
	tmp.push_back(x);
	return tmp;
}

vector<int> op2(vector<int> now){
	vector<int> tmp(now);
	int x=tmp[now.size()-1]^tmp[now.size()-2];
	tmp.pop_back();
	tmp.pop_back();
	tmp.insert(tmp.begin(),x);
	return tmp;
}

bool check(vector<int> now,string op){
	if(now.size()==m){
		for(int i=0;i<m;i++){
			if(now[i]!=b[i]){
				return 0;
			}
		}
		for(auto i:op){
			answer.push_back(i-'0');
		}
		return 1;
	}
	if(check(op1(now),op+"1")){
		return 1;
	}
	if(check(op2(now),op+"2")){
		return 1;
	}
	return 0;
}

void bf(){
	a.clear();
	b.clear();
	a.resize(n);
	b.resize(m);
	for(int i=0;i<n;i++){
		cin>>a[i];
	}
	for(int i=0;i<m;i++){
		cin>>b[i];
	}
	if(m==1){
		int x=0;
		for(int i=0;i<n;i++){
			x^=a[i];
		}
		if(x==b[0]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<1<<" ";
			}
			cout<<"\n";
		}
		else{
			cout<<"No\n";
		}
		return;
	}
	string as;
	if(!check(a,as)){
		cout<<"No\n";
	}
	else{
		cout<<"Yes\n";
		for(auto i:answer){
			cout<<i<<" ";
		}
		cout<<"\n";
		answer.clear();
	}
}

int dp[255][255][255];
int op[255][255][255];

void init(){
	dp[2][1][1]=dp[2][2][2]=1;
	for(int n=3;n<=250;n++){
		for(int l=1;l<=n;l++){
			for(int r=l;r<=n;r++){
				if(l>2){
					if(dp[n-1][l-2][r-2]){
						dp[n][l][r]=1;
						op[n][l][r]=1;
					}
				}
				else if(r<n-1){
					if(dp[n-1][l+1][r+1]){
						dp[n][l][r]=1;
						op[n][l][r]=2;
					}
				}
			}
		}
		for(int l=1;l<=n;l++){
			for(int r=l;r<=n;r++){
				if(l==1||r==n){
					if(dp[n][l][r]==0&&dp[n][n-r+1][n-l+1]==1){
						dp[n][l][r]=1;
						op[n][l][r]=3;
					}
				}
			}
		}
	}
}

void solve(int l,int r){
	int len=n;
	cout<<"Yes\n";
	while(len>2){
		if(op[len][l][r]==1){
			l-=2;
			r-=2;
			len--;
			cout<<1<<" ";
		}
		else if(op[len][l][r]==2){
			len--;
			l++;
			r++;
			cout<<2<<" ";
		}
		else{
			int ll=l,rr=r;
			l=n-rr+1;
			r=n-ll+1;
			cout<<3<<" ";
		}
	}
	cout<<"\n";
}

void spe(){
//	cerr<<"SPE!\n";
	a.resize(n+1);
	b.resize(m+1);
	int xa=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		xa^=a[i];
	}
	int xb=0;
	for(int i=1;i<=m;i++){
		cin>>b[i];
		xb^=b[i];
	}
	if(xa!=xb){
		cout<<"No\n";
		return;
	}
	for(int l=1;l<=n;l++){
		int x=0;
		for(int r=l;r<=n;r++){
			x^=a[r];
			if(x==b[0]||x==b[1]){
//				cout<<l<<" "<<r<<"\n";
				if(dp[n][l][r]){
					solve(l,r);
					return;
				}
			}
		}
	}
	cout<<"No\n";
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	int c,t;
	cin>>c>>t;
	init();
	while(t--){
		cin>>n>>m;
		if(c<=3||n<=5)
			bf();
		else
			spe();
	}
}

