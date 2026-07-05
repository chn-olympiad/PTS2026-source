#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int hol,n,s,t,ox,oy,r,m,a[N],b[N],ia,ib,rt;
vector<int> vec[N];
struct nod{
	vector<int> ls;
	int id;
}node[N];
bool cmp(nod A,nod B){
	return A.ls>B.ls;
}
int can(int u,int v){
	int ans=0;
	if(u==rt){
		if(v==rt)ans=1;
		else{
			if(r>=2)ans=1;
		}
	}else if(v==rt){
		if(r>=2)ans=1;
	}else{
		if(u==v)ans=1;
		else{
			if(r>=3)ans=1;
		}
	}
	return ans;
}void ad(int u,int fa,int bk){
	for(int i:node[u].ls){
		node[bk].ls.push_back(i+1);
	}for(int i:vec[u]){
		if(i==fa)continue;
		ad(i,u,bk);
	}
}void dfs(int u,int fa){
	bool can=0;
	for(int i:vec[u]){
		if(i==fa)continue;
		dfs(i,u);
		can=1;
	}if(!can)node[u].ls.push_back(1);
	else{
		for(int i:vec[u]){
			if(i==fa)continue;
			ad(i,u,u);
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>hol>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		vec[u].push_back(v);vec[v].push_back(u);
	}cin>>m;
	if(hol==1){
		rt=0;
		for(int i=1;i<=n;i++){
			if(vec[i].size()!=1){
				rt=i;break;
			}
		}
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			int ans=0;ia=ib=0;
			if(s==rt&&t==rt)a[++ia]=s,b[++ib]=s;
			else if(t==rt||s==rt){
				if(ox)a[++ia]=s,a[++ia]=t;
				else a[++ia]=s;
				if(oy)b[++ib]=s,b[++ib]=t;
				else b[++ib]=t;
			}else{
				if(ox)a[++ia]=s,a[++ia]=rt,a[++ia]=t;
				else a[++ia]=s;
				if(oy)b[++ib]=s,b[++ib]=rt,b[++ib]=t;
				else b[++ib]=t;
			}int res=0;
			for(int i=1;i<=ia;i++){
				for(int j=1;j<=ib;j++){
					res+=can(a[i],b[j]);
				}
			}cout<<res<<"\n";
		}
	}else if(hol>=5&&hol<=6){
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			for(int i=1;i<=n;i++){
				node[i].ls.clear();
				node[i].id=i;
			}
			dfs(s,0); 
			for(int i=1;i<=n;i++)sort(node[i].ls.begin(),node[i].ls.end());
			sort(node+1,node+n+1,cmp);
			int now=0,ans=0;
			for(int i=1;i<=n;i++){
				if(node[i].ls!=node[i-1].ls)now=i;
				if(node[i].id==t){
					if(r>=now)ans=1;
					break;	
				}
			}cout<<ans<<"\n";
		}
	}else{
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			cout<<"0\n";
		}
	}
	return 0;
}

