#include<bits/stdc++.h>
using namespace std;
inline int read(){
	char c=getchar();
	int x=0;
	for(;(c<'0')||(c>'9');c=getchar());
	for(;('0'<=c)&&(c<='9');c=getchar()){
		x=(x*10+(c-'0'));
	}
	return x;
}
const int N=210,V=3010;
string s;
int a[N],n,K;
int ans,dl[N],ys[N];
inline bool check(int x){
	bool fl=false,wt;
	for(int i=1;i+n-1<=x;++i){
		wt=true;
		for(int j=1;j<=n;++j){
			if(a[j]!=dl[i+j-1])wt=false;
		}
		if(wt){
			fl=true;
			break;
		}
	}
	if(!fl)return false;
	int cnt=0;
	fl=wt=false;
	for(int i=1;i<=x;++i){
		fl=false;wt=true;
		for(int j=i;j<=x;++j){
			if(j-i+1>n){
				if(fl)++cnt;
			}
			else{
				if(a[j-i+1]==dl[j]){
					if((!fl)&&(j-i+1==n))break;
					++cnt;
				}
				else if(a[j-i+1]<dl[j]){
					if(fl){
						++cnt;
					}
					else{
						break;
					}
				}
				else{
					++cnt;
					if(wt){
						fl=true;
					}
				}
			}
		}
	}
	if(cnt==K){
		for(int i=1;i<=x;++i){
			ys[i]=dl[i];
		}
		return true;
	}
	return false;
}
inline void dfs(int x){
	if(x>ans)return;
	if(check(x-1)){
		ans=x-1;
		return;
	}
	dl[x]=0;
	dfs(x+1);
	dl[x]=1;
	dfs(x+1);
}
int w[V*2],zt[V*2];
bool f[V*2][V];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C=read(),T=read();
	while(T--){
		n=read();K=read();
		for(int i=1;i<=n;++i){
			char qe=getchar();
			while((qe!='0')&&(qe!='1'))qe=getchar();
			s[i]=qe;
		}
		if(C<=3){
			for(int i=1;i<=n;++i){
				a[i]=s[i]-'0';
			}
			ans=16;
			dfs(0);
			if(ans==16){
				printf("Impossible\n");
			}
			else{
				for(int i=1;i<=ans;++i){
					printf("%d",ys[i]);
				}
				printf("\n");
			}
			continue;
		}
		if(C<=6){
			for(int i=1;i<=max(n,K*2);++i){
				w[i]=0;
				for(int j=1;j<=n-1;++j){
					w[i]+=max(0,i-j+1);
				}
			}
			if(w[n]>K){
				printf("Impossible\n");
				continue;
			}
			int gtw=0;
			for(int i=0;i<=700;++i){
				for(int j=0;j<=K;++j){
					f[i][j]=false;
				}
			}
			for(int i=n;i<=K*2;++i){
				if(w[i]<=K)f[i][w[i]]=true;
			}
			if(f[n][K]){
				gtw=n;
			}
			else{
				for(int i=n+1;i<=700;++i){
					for(int j=w[n];j<=K;++j){
						for(int u=1;(u<=max(n,K*2))&&(w[u]<=j)&&(i-u-1>=n);++u){
							f[i][j]=(f[i][j]||f[i-u-1][j-w[u]]);
						}
					}
					if(f[i][K]){
						gtw=i;
						break;
					}
				}
			}
			if(gtw==0){
				printf("Impossible\n");
			}
			else{
				for(int i=1;i<=gtw;++i)zt[i]=0;
				int nwi=gtw,nwj=K;
				while(w[nwi]!=nwj){
					for(int u=1;(u<=max(n,K*2))&&(w[u]<=nwj)&&(nwi-u-1>=n);++u){
						if(f[nwi-u-1][nwj-w[u]]){
							nwi=nwi-u-1;
							nwj=nwj-w[u];
							break;
						}
					}
					zt[nwi+1]=1;
				}
				for(int i=1;i<=gtw;++i){
					printf("%d",zt[i]);
				}
				printf("\n");
			}
			continue;
		}
	}
	return 0;
}
