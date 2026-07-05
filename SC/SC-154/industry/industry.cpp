#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int C,n,m,dep[N],f[25][N],x,cnt[N];
string st[N],tmp[N];
vector<int> e[N];
bool cmp(string a,string b){
	int l1=a.length(),l2=b.length();
	for(int i=0;i<min(l1,l2);i++){
		if(a[i]==b[i]) continue;
		return b[i]=='}'&&a[i]!='}';
	}
	return l1>l2;
}
void dfs(int u,int fa){
	int tot=0;
	dep[u]=dep[fa]+1;
	f[0][u]=fa;
	for(int v:e[u]){
		if(v==fa) continue;
		dfs(v,u);
		tmp[++tot]=st[v];
	}
	sort(tmp+1,tmp+tot+1,cmp);
	for(int i=1;i<=tot;i++){
		st[u]+=tmp[i];
		if(i!=tot) st[u]+=",";
	}
	st[u]="{"+st[u]+"}";
	return;
}
int LCA(int u,int v){
	if(dep[u]<dep[v]) swap(u,v);
	int t=dep[u]-dep[v];
	for(int i=0;i<=20;i++){
		if((t>>i)&1) u=f[i][u];
	}
	if(u==v) return u;
	for(int i=20;i>=0;i--){
		if(f[i][u]!=f[i][v]){
			u=f[i][u];
			v=f[i][v];
		}
	}
	return f[0][u];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
		cnt[u]++; cnt[v]++;
	}
	for(int i=1;i<=n;i++)
		if(cnt[i]==n-1) x=i;
//	string a="{{},{}}",b="{}";
//	cout<<cmp(a,b)<<endl;
	dfs(1,0);
	for(int i=1;i<=20;i++)
		for(int j=1;j<=n;j++)
			f[i][j]=f[i-1][f[i-1][j]];
	scanf("%d",&m);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(r==1){
			if(ox==0&&oy==0) printf("%d\n",(s==t));
			else if(ox==0||oy==0)printf("1\n");
			else printf("%d\n",dep[s]+dep[t]-2*dep[LCA(s,t)]+1);
		}else if(C==1){
			if(s==t) printf("1\n");
			else if(ox==0&&oy==0){
				if(s==x||t==x){
					if(r>=2) printf("1\n");
					else printf("0\n");
				}else{
					if(r>=3) printf("1\n");
					else printf("0\n");
				}
			}else if(ox==0){
				if(s==x){
					if(r>=2) printf("2\n");
					else printf("0\n");
				}else{
					if((r>=2&&t==x)||r==2) printf("2\n");
					else if(t!=x&&r>=3) printf("3\n");
					else printf("0\n");
				}
			}else if(oy==0){
				if(s==x||t==x){
					if(r>=2) printf("2\n");
					else printf("0\n");
				}else{
					if(r==2) printf("2\n");
					else if(r>=3) printf("3\n");
					else printf("0\n");
				}
			}else{
				if(s==x||t==x){
					if(r>=2) printf("4\n");
					else printf("0\n");
				}else{
					if(r==2) printf("7\n");
					else if(r>=3) printf("9\n");
					else printf("0\n");
				}
			}
		}else if(5<=C&&C<=8){
			for(int i=1;i<=n;i++) st[i]="";
			dfs(s,0);
			int a=0;
			for(int i=1;i<=n;i++)
				if(cmp(st[i],st[t])){
//					cout<<i<<" "<<st[t]<<" "<<st[i]<<endl;
					a++;
				}
			printf("%d\n",(a<r));
		}
	}
	return 0;
}