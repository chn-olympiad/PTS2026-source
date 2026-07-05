#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=210,mod=998244353;int n,K;
void solveC(){
	cin>>n>>K;
	for(int i=1;i<=n;i++){
		char k;cin>>k;
	}
	
} 
int a[N];
bool pd(vector<int> q){
	if(q.size()<n) return 0;
	for(int l=0;l+n-1<q.size();l++){
		int r=l+n-1;
		bool bo=1;
		for(int i=l;i<=r;i++){
			if(q[i]!=a[i-l+1]) bo=0;
		}
		if(bo) return 1;
	}
	return 0;
}
int countt(vector<int> q,int x,int dep){
	int ans=0;
	for(int i=0;i<q.size();i++){
		bool bo=1;
		for(int j=i;j<q.size();j++){
			if(bo==0) ans++;
			else if(j-i+1>n) break;
			else if(q[j]>a[j-i+1]) break;
			else if(q[j]==a[j-i+1]){
				if(j-i+1==n) break;
				ans++;
			} 
			else if(q[j]<a[j-i+1]){
				bo=0;
				ans++;
			}
		}
	}
	return ans;
}
void solveA(){
	cin>>n>>K;
	for(int i=1;i<=n;i++){
		char k;cin>>k;
		a[i]=k-'0';
	}
	for(int dep=n;dep<=15;dep++){
		for(int i=0;i<(1<<dep);i++){
			vector<int> q;
			for(int j=dep-1;j>=0;j--) q.push_back(i>>j&1);
			if(!pd(q)) continue;
			if(countt(q,i,dep)!=K) continue;
			for(auto v:q) cout<<v;cout<<"\n";
			return ;
		}	
	}
	cout<<"Impossible\n";
}
void solve(int c){
	solveA();
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--) solve(c);
	return 0;
}
