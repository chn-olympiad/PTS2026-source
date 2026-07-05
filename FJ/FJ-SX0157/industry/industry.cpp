#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=3e5+5;
int c,n,m,son[maxn],rt,cnt,ans[maxn],k;
vector<int>v[maxn];
int cmp2(int a,int b){
	if(b==rt) return 0;
	if(a==rt) return 2;
	if(!son[a]&&!son[b]) return 0;
	if(!son[a]&&son[b]) return 1;
	if(son[a]&&!son[b]) return 2;
	for(int i=0;i<min(son[a],son[b]);i++){
		int y=v[a][i],y2=v[b][i];
		int get=cmp2(y,y2);
		if(get==0) return 0;
		if(get==2) return 2;
	}
	if(son[a]>son[b]) return 2;
	if(son[a]<son[b]) return 0;
	return 1;
}
bool cmp(int a,int b){
	if(b==rt) return 0;
	if(a==rt) return 1;
	if(!son[a]&&!son[b]) return 0;
	if(!son[a]&&son[b]) return 0;
	if(son[a]&&!son[b]) return 1;
	for(int i=0;i<min(son[a],son[b]);i++){
		int y=v[a][i],y2=v[b][i];
		int get=cmp2(y,y2);
		if(get==0) return 0;
		if(get==2) return 1;
	}
	if(son[a]>son[b]) return 1;
	if(son[a]<son[b]) return 0;
	return 0;
}
void dfs(int x,int fa){
	//cout<<x<<' '<<fa<<endl;
	if(fa==-1) son[x]=v[x].size();
	else son[x]=v[x].size()-1;
	for(int i=0;i<v[x].size();i++){
		if(v[x][i]==fa){
			swap(v[x][i],v[x][v[x].size()-1]);
			break;
		}
	}
	for(int i=0;i<son[x];i++)
		dfs(v[x][i],x);
	if(fa!=-1) v[x].pop_back();
	sort(v[x].begin(),v[x].end(),cmp);
	if(fa!=-1) v[x].push_back(fa);
}
void count(int x,int y){
	if(cmp(x,y)) cnt++;
	else return;
	for(int i=0;i<son[x];i++)
		count(v[x][i],y);
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int x,y;
		scanf("%lld%lld",&x,&y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	cin>>m;
	if(c==1){
		while(m--){
			int s,t,op1,op2,r;
			scanf("%lld%lld%lld%lld%lld",&s,&t,&op1,&op2,&r);
			int a,b;
			if(v[s].size()==1) a=1;
			else a=2;
			if(v[t].size()==1) b=1;
			else b=2;
			if(a==b){
				printf("1\n");
				continue;
			}
			if(a==1&&b==1){
				if(r>=3) printf("1\n");
				else printf("0\n");
			}
			if(a==1&&b==2){
				if(r>=2) printf("1\n");
				else printf("0\n");
			}
			if(a==2&&b==1){
				if(r>=2) printf("1\n");
				else printf("0\n");
			}
		}
		return 0;
	}
	if(c==2){
		while(m--){
			int s,t,op1,op2,r;
			scanf("%lld%lld%lld%lld%lld",&s,&t,&op1,&op2,&r);
			int a,b;
			if(v[s].size()==1) a=1;
			else a=2;
			if(v[t].size()==1) b=1;
			else b=2;
			if(a==b){
				printf("1\n");
				continue;
			}
			else printf("0\n");
		}
		return 0;
	}
	int f=0;
//	for(int i=1;i<=m;i++) cin>>ans[i];
	for(int i=1;i<=m;i++){
		int s,t,op1,op2,r;
		cin>>s>>t>>op1>>op2>>r;
		dfs(s,-1);
		cnt=0;
		count(s,t);
		if(cnt<r){
			cout<<1<<endl;
//			if(!ans[i]) f=i;
		}
		else{
			cout<<0<<endl;
//			if(ans[i]) f=i;
		}
	}
//	if(f) cout<<f;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
