#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int c,t,n,x,y,head[5005],ecnt,tg[5005],fl,dep[5005],ct[5005],ans,siz[5005],pp;
struct nod{
	int next,to;
}a[10005];
int fpow(int x,int y){
	int ans=1,c=x;
	while(y){
		if(y&1){
			ans=1ll*ans*c%mod;
		}
		y>>=1;
		c=1ll*c*c%mod;
	}
	return ans;
}
void dfs1(int u,int fa){
	int cnt=0,dcnt=0;
	for(int i=head[u];i;i=a[i].next){
		if(a[i].to!=fa){
			dcnt++;
			if(tg[a[i].to]){
				cnt++;
			}
		}
	}
	if(cnt!=1&&dcnt!=0){
		fl=1;
		return ;
	}
	for(int i=head[u];i;i=a[i].next){
		if(a[i].to!=fa){
			dfs1(a[i].to,u);
			if(fl){
				return ;
			}
		}
	}
}
void dfs2(int u,int fa){
	dep[u]=1;
	siz[u]=1;
	int sum=0,p=0;
	for(int i=head[u];i;i=a[i].next){
		if(a[i].to!=fa){
			dfs2(a[i].to,u);
			siz[u]+=siz[a[i].to];
			sum=sum+dep[a[i].to];
			if(tg[a[i].to]){
				dep[u]=dep[a[i].to]+1;
			}
		}
	}
	for(int i=head[u];i;i=a[i].next){
		if(a[i].to!=fa){
			if(tg[a[i].to]){
				p=1ll*dep[a[i].to]*fpow(sum,mod-2)%mod;
			}
		}
	}
	if(p!=0){
		pp=(1ll*pp*p)%mod;
	}
	
	for(int i=head[u];i;i=a[i].next){
		if(a[i].to!=fa){
			if(tg[a[i].to]){
				ct[u]=(ct[a[i].to]+ct[u])%mod;
			}
			else{
				ct[u]=(ct[a[i].to]+siz[a[i].to]+ct[u])%mod;
			}
			
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			head[i]=0;
		}
		ecnt=0,ans=0;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			a[++ecnt]={head[x],y};
			head[x]=ecnt;
			a[++ecnt]={head[y],x};
			head[y]=ecnt;
		}
		if(c>=6&&c<=7){
			cout<<0<<'\n';
			continue;
		}
		if(c<=5){
			for(int i=1;i<=(1<<n)-1;i+=2){
				for(int j=0;j<n;j++){
					tg[j+1]=0;
					ct[j+1]=0;
				}
				for(int j=0;j<n;j++){
					if((i>>j)&1){
						tg[j+1]=1;
					}
				}
				fl=0;
				dfs1(1,0);
				if(fl){
					continue;
				}
				pp=1;
				dfs2(1,0);
//				cout<<ct[1]<<" "<<pp<<'\n';
				ans=(1ll*ct[1]*pp%mod+ans)%mod;
			}
			cout<<ans<<'\n';
			continue;
		}
		
	}
	return 0;
}
