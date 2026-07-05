#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k,ss[55][2005],f[2005][2],g[2005][2],h[2005][2],op[2005][2];
string s;
signed main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	for(int i=1;i<=50;i++)for(int j=1;j<=2e3;j++)ss[i][j]=ss[i][j-1]+min(j,i-1);
	while(t--){
		cin>>n>>k>>s;
		if(c<=3){
			for(int i=0;i<=15;i++){
				for(int j=0;j<(1<<i);j++){
					int cnt=0,flag=0;
					for(int k=0;k<i;k++)for(int l=k;l<i;l++){
						string t="";
						for(int x=k;x<=l;x++)t+='0'+(j>>x&1);
						flag|=s==t,cnt+=s>t;
					}
					if(cnt==k&&flag){
						for(int k=0;k<i;k++)cout<<(j>>k&1);cout<<"\n";goto E;
					}
				}
			}
			cout<<"Impossible\n";
			E:;continue;
		}
		if(c<=6){
			for(int i=0;i<=k;i++)f[i][0]=f[i][1]=1e18;f[0][0]=0;
			for(int i=0;i<=k;i++)for(int j=1;j<=k;j++)if(ss[n][j]+i<=k)for(int o:{0,1}){
				int x=i+ss[n][j],y=o|(j>=n);
				if(f[x][y]>f[i][o]+j+1)f[x][y]=f[i][o]+j+1,g[x][y]=i,h[x][y]=j,op[x][y]=o;
			}
			if(f[k][1]==1e18){cout<<"Impossible\n";continue;}
			int flag=0,now=k,oo=1;
			while(now){
				if(flag)cout<<1;flag=1;
				for(int j=1;j<=h[now][oo];j++)cout<<0;
				int p=g[now][oo],q=op[now][oo];now=p,oo=q;
			}
			cout<<"\n";continue;
		}
		cout<<"Impossible\n";
	}
}
