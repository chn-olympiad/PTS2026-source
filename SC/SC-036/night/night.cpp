#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=255;
int sub,T;
int n,m;
int a[N],b[N];
int f[N][N][2][2];
int na[N];
inline int nxt(int x){
	if(x==n)return 1;
	return x+1;
}
int pre[N];
bool fl=0;
int to[N];
int tes;
void test(int x){
	int cnt=0;
	for(int i=x;;){
		na[++cnt]=a[i];
		to[cnt]=i;
		i=nxt(i);
		if(i==x)break;
	}
	for(int i=1;i<=n;i++){
		pre[i]=pre[i-1]^na[i];
	}
	for(int i=1;i<=m;i++){
		for(int j=1;j<=n;j++){
			memset(f[i][j],0,sizeof f[i][j]);
		}
	}
	f[0][0][0][0]=1;
	
	for(int k=0;k<m;k++){
		for(int i=0;i<n;i++){
			for(int j=i+1;j<=n;j++){
				if((pre[i]^pre[j])!=b[k+1])continue;
				if((j-i)%2&&to[i+1]<to[j])continue;
//				if(to[i+1]>to[j]&&(j-i)%2==0)continue;
				for(int o1=0;o1<2;o1++){
					for(int o2=0;o2<2;o2++){
						int v=f[k][i][o1][o2];						if(!v)continue;
						if(j==i+1){
							if(!o1&&o2)continue;
							if(o1&&to[j]==1)continue;
							if(o1){
								f[k+1][j][1][o2]=1;
							}
							else f[k+1][j][1][1]=1;
						}
						else{
							f[k+1][j][0][o2]=1;
						}
					}
				}
			}
		}
	}
	if(f[m][n][0][0]||f[m][n][0][1]||f[m][n][1][0]||f[m][n][1][1]){
		fl=1;
		cerr<<x<<"J\n";
	} 
}
bool pfl=0;
vector<int>ed,ans;
void dfs(vector<int>&tp,vector<int>np){
	if(tp.size()==m){
		if(tp==ed)ans=np,pfl=1;
		return ;
	}
	int sz=tp.size()-1;
	vector<int>now(sz);
	for(int i=0;i<sz-1;i++){
		now[i]=tp[i+2];
	}
	now[sz-1]=tp[0]^tp[1];
	vector<int>cp=np;
	cp.push_back(1);
	dfs(now,cp);
	cp.pop_back();
	cp.push_back(2);
	for(int i=0;i<sz-1;i++){
		now[i+1]=tp[i];
	}
	now[0]=tp[sz]^tp[sz-1];
	dfs(now,cp);
}
void solve(){
	cin>>n>>m;
	++tes;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(n<=16&&m<=16){
		vector<int>tp;
		for(int i=1;i<=n;i++){
			tp.push_back(a[i]);
		}
		pfl=0;
		ed.clear();
		for(int i=1;i<=m;i++)ed.push_back(b[i]);
		dfs(tp,vector<int>());
		if(pfl){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<ans[i-1]<<" ";
			cout<<"\n";
		}
		else cout<<"No\n";
		return ;
	}
	fl=0;
	for(int i=1;i<=n;i++){
		if(!fl)test(i);
	}
	if(!fl)cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++){
			cout<<"1 ";
		}
		cout<<"\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>sub>>T;
	while(T--)solve();
	return 0;
}
/*
1 1
7 3
6 3 1 2 1 5 4
4 3 1
No
1 1
7 2
7 5 4 5 6 5 3
5 6
*/