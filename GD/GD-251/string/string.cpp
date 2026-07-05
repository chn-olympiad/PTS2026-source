#include<bits/stdc++.h>
using namespace std;
const int INF=1e6;
int c,T,n,k;
int minn,pos;
int f[2005][2005],g[2005][2005];
string s,ans;
bool check(string t){
	bool flag=false;
	for(int i=0;i<t.size()-n+1;++i)
		if(t.substr(i,n)==s){
			flag=true;
			break;
		}
	if(!flag)
		return false;
	int cnt=0;
	for(int i=0;i<t.size();++i)
		for(int j=i;j<t.size();++j)
			cnt+=(t.substr(i,j-i+1)<s);
	return cnt==k;
}
void dfs(int now,string t){
	if(now>n&&check(t)){
		if(now<minn)
			minn=now,ans=t;
		return ;
	}
	if(now==16)
		return ;
	dfs(now+1,t+"0");
	dfs(now+1,t+"1");
}
int get(int x){
	return min(x,n-1)*(x+1)-min(x,n-1)*(min(x,n-1)+1)/2;
}
void print(int x,int y){
	if(x==0)
		return ;
	print(x-1,y-get(g[x][y]));
	if(x!=1)
		cout<<'1';
	for(int i=1;i<=g[x][y];++i)
		cout<<'0';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(n<=15&&k<=200){
			minn=20;
			dfs(1,"");
			if(minn==20)
				cout<<"Impossible\n";
			else cout<<ans<<'\n';
		}		
		else{
			if(get(n)>k){
				cout<<"Impossible\n";
				continue;
			}
			for(int j=1;j<=k;++j)
				f[1][j]=INF;
			for(int i=n;i<=k;++i)
				f[1][get(i)]=i,g[1][get(i)]=i;
			for(int i=1;i<=k;++i){
				for(int j=i+1;j<=k;++j)
					f[i+1][j]=INF;
				for(int j=i;j<=k;++j)
					for(int l=1;;++l){
						if(j+get(l)>k)
							break;
						if(f[i+1][j+get(l)]>f[i][j]+l)
							g[i+1][j+get(l)]=l,f[i+1][j+get(l)]=f[i][j]+l;
					}
			}
			minn=INF,pos=0;
			for(int i=1;i<=k;++i)
				if(f[i][k]<INF&&f[i][k]+i-1<minn){
					minn=f[i][k]+i-1;
					pos=i;
				}
			print(pos,k);
			cout<<'\n';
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
