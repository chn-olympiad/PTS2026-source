#include<bits/stdc++.h>
using namespace std;
int c,n,a,b,idx,cnt = 2,cnt2;
const int N = 10010;
int h[N],e[N],ne[N],d1[N][N],d[N][N],f[N];
void add(int a,int b){
	e[idx] = b,ne[idx] = h[a],h[a] = idx++;
}
void dfs(int x){
	for(int i = 1;i<=n;i++){
		if(d1[x][i] == 2){
			d[x][i]+=cnt;
			cnt++;
			dfs(i);
			cnt--;
		}
		if(i==n)return ;//结束条件不会写是啥意思。。。。
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	memset(h,-1,sizeof h);
	for(int i = 1;i<=n-1;i++){
		cin>>a>>b;
		add(a,b);
		add(b,a);
	}
 	for(int u = 1;u<=n;u++){
		for(int i = h[u];i!=-1;i = ne[i]){
			int j = e[i];
			if(u==j)d1[u][j] = 1;
			d1[u][j] = 2;
		}
	}
	for(int i = 1;i<=n;i++)d[i][i] = 1;
	for(int i = 1;i<=n;i++)dfs(i);
	cin>>m;
	while(m--){
		cnt2 = 0;
		cin>>s>>t>>ox>>oy<<r;
		if(ox==1&&oy==0){
			for(int i = s,i<=t;i++){
				if(d[i][t]<=r)cnt2++;
			}
		}else if(ox==1&&oy==1){
			for(int i = s,i<=t;i++){
				for(int j = s;s<+t;j++){
					if(d[i][j]<=r)cnt2++;
				}
			}
		}else if(ox==0&&oy==1){
			for(int i = s,i<=t;i++){
				if(d[s][i]<=r)cnt2++;
			}
		}else{
			if(d[s][t]<=r)cnt2++;

		}
		cout<<cnt2<<endl;
	}
	return 0;
}
//唯一一道能写的题还不会写递归我真没话说了。。。。。。。。。。