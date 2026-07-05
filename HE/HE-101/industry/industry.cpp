#include<bits/stdc++.h>
using namespace std;
int c,n,m;
int u,v;
vector<int> e[2145];
int s,t;
bool x,y;
int r;
int fa[2145];
vector<pair<int,int> > a[2145][2145];
int pm;
int vis[2145];
void Dfs_Fa(int root,int u,int father){
	if(e[u].size()==true and u!=root){
		return;
	}
	for(auto ed:e[u]){
		int v=ed;
		if(father==v){
			continue;
		}
		fa[v]=u;
		Dfs_Fa(root,v,u);
	}
}
void Dfs_Child(int root,int u,int father,int WISADEL){
	if(u!=WISADEL){
		a[root][WISADEL].push_back({root,u});
	}
	if(e[u].size()==true and u!=root){
		return;
	}
	for(auto ed:e[u]){
		int v=ed;
		if(father==v){
			continue;
		}
		Dfs_Child(root,v,u,WISADEL);
	}
}
bool Compare(vector<pair<int,int> > x,vector<pair<int,int> > y,int length1,int length2){
	for(int i=0;i<min(length1,length2);i++){
		if(x[i].first<y[i].first){
			return false; 
		}
		else if(x[i].first>y[i].first){
			return true;
		}
		else if(x[i].first==y[i].first){
			if(x[i].second<y[i].second){
				return false;
			}
			else if(x[i].second>y[i].second){
				return true;
			}
		}
	}
	if(length1>length2){
		return true;
	}
	else if(length1<=length2){
		return false;
	}
}
void Dfs_Bl(int root,int u,int father){
	if(e[u].size()==true and u!=root){
		return;
	}
	for(auto ed:e[u]){
		int v=ed;
		if(father==v){
			continue;
		}
		Dfs_Bl(root,v,u);
	}
}
bool QWQ(pair<int,int> x,pair<int,int> y){
	if(x.first<y.first){
		return false; 
	}
	else if(x.first>y.first){
		return true;
	}
	else if(x.first==y.first){
		if(x.second<y.second){
			return false;
		}
		else if(x.second>y.second){
			return true;
		}
		else if(x.second==y.second){
			return true;
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	scanf("%d",&m);
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
		Dfs_Fa(s,s,0);
		if(!vis[s]){
			for(int i=1;i<=n;i++){
				Dfs_Child(s,i,fa[i],i);
				sort(a[s][i].begin(),a[s][i].end(),QWQ);
			}
			vis[s]=1;
		}
		pm=1;
		for(int i=1;i<=n;i++){
			if(i==t){
				continue;
			}
			pm+=Compare(a[s][i],a[s][t],a[s][i].size(),a[s][t].size()); 
		}
		if(pm<=r){
			printf("1\n");
		}
		else if(pm>r){
			printf("0\n");
		}
		for(int i=1;i<=n;i++){
			fa[i]=0;
		}
		pm=1;
	}
	return 0;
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
