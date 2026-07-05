#include<bits/stdc++.h>
#define N 55
using namespace std;
int T,c,n,k,len;
string s,t,ans;
void dfs(int dep,int en){
	if(dep>=15&&!en)return;
	if(dep>=len)return;
	if(en){
		int cnt=0,rr=0;
		for(int i=0;i<dep;++i){
			string qwq="";
			for(int j=i;j<dep;++j){
				qwq.push_back(t[j]);
				if(qwq<s)++cnt;
				if(qwq==s)rr=1;
			}
		}
		if(cnt==k&&rr){
			if(dep<len)ans=t.substr(0,dep),len=dep;
		}
		return;
	}
	t[dep]='0';dfs(dep+1,en);
	t[dep]='1';dfs(dep+1,en);
	if(!en){
		t[dep]='0';dfs(dep+1,1);
		t[dep]='1';dfs(dep+1,1);
	}
}
bool f[N*2][N][N*N];
short lst[N*2][N][N*N][3];
string gzq;
void dfs(int i,int j,int l){
	if(!i)return;
	dfs(lst[i][j][l][0],lst[i][j][l][1],lst[i][j][l][2]);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(n<=15){
			len=1e9;
			t.resize(16);
			dfs(0,0);
			if(len<=15)cout<<ans<<'\n';
			else cout<<"Impossible\n";
		}
		else{
			int mx=n*2+5,df=0;gzq="Impossible";
			for(int i=0;i<=mx;++i){
				for(int j=0;j<=i;++j){
					for(int l=0;l<=k;++l){
						for(int o=0;o<3;++o)lst[i][j][l][o]=0;
					}
				}
			}
			f[0][0][0]=1;
			for(int i=0;i<mx;++i){
				for(int j=0;j<=i;++j){
					for(int l=0;l<=k;++l){
						if(!f[i][j][l])continue;
						if(l+min(j+1,n-1)<=k){
							f[i+1][j+1][l+min(j+1,n-1)]=1;
							lst[i+1][j+1][l+min(j+1,n-1)][0]=i;
							lst[i+1][j+1][l+min(j+1,n-1)][1]=j;
							lst[i+1][j+1][l+min(j+1,n-1)][2]=l;
						}
						f[i+1][0][l]=1;
						lst[i+1][0][l][0]=i;
						lst[i+1][0][l][1]=j;
						lst[i+1][0][l][2]=l;
					}
					if(f[i][j][k]){
						dfs(i,j,k);df=1;break;
					}
				}
				if(df)break;
			}
			cout<<gzq<<'\n';
		}
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
