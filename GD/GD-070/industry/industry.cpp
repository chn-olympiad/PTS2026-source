#include <bits/stdc++.h>
using namespace std;
int cc,n,m,a[10],b[10],an,bn,ans;
vector<int> G[100010];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cc>>n;
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(cc==1){
		int rt=0;
		for(int i=1;i<=n;i++){
			if(G[i].size()==n-1) rt=i;
		}
		cin>>m;
		while(m--){ans=0;
			int s,t,x,y,r;
			scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
			if(s==t){
				printf("1\n");
				continue ;
			}
			if(x){
				a[1]=s,a[2]=t;an=2;
				if(s!=rt&&t!=rt) a[3]=rt,an=3;
			}
			else a[1]=s,an=1;
			if(y){
				b[1]=s,b[2]=t;bn=2;
				if(s!=rt&&t!=rt) b[3]=rt,bn=3;
			}
			else b[1]=t,bn=1;
			for(int i=1;i<=an;i++){
				for(int j=1;j<=bn;j++){
					if(a[i]==b[j]) ans++;
					else if(a[i]==rt||b[j]==rt) ans+=(r>=2);
					else ans+=(r>=3);
				}
			}
			printf("%d\n",ans);
		}
	}
	return 0;
}

