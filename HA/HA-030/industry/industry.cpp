#include<bits/stdc++.h>
using namespace std;
const int N=100005;
int c,n,m;
vector <int> e[N];
int in[N];

int dpt[N],f[N][18];
void dfs1(int np,int fa){
	f[np][0]=fa;
	for(int i:e[np]){
		if(i==fa)  continue;
		dpt[i]=dpt[np]+1;
		dfs1(i,np);
	}
}
void pre(){
	for(int j=1;j<=17;j++){
		for(int i=1;i<=n;i++){
			f[i][j]=f[f[i][j-1]][j-1];
		}
	}
}
int lca(int x,int y){
	if(x==y)  return x;
	if(dpt[x]<dpt[y]) swap(x,y);
	for(int i=17;i>=0;i--){
		if(dpt[f[x][i]]>=dpt[y]) x=f[x][i];
	}
	if(x==y)  return x;
	for(int i=17;i>=0;i--){
		if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}

vector <int> ca[N];
int cpd[2005][2005];
int comp(vector <int> a,vector <int> b,int ida,int idb){
	//return a<b
//	if(cpd[ida][idb]) return cpd[ida][idb]-1;
	if(a.empty()){
		return (int)(!b.empty());
	}
	else if(b.empty()){
		return 0;
	}
	else {
		int len=min(a.size(),b.size());
		for(int i=0;i<len;i++){
			int res=comp(ca[a[i]],ca[b[i]],a[i],b[i]);
			if(res) {
			//	cpd[ida][idb]=2;
			//	cpd[idb][ida]=1;
				return 1;
			}
		}
		if(b.size()>a.size()){
		//	cpd[ida][idb]=2;
		//	cpd[idb][ida]=1;
				return 1;
		} 
		else {
		//	cpd[ida][idb]=1;
		//	cpd[idb][ida]=1;
			return 0;
		}
	}
//	cpd[ida][idb]=1;
//	cpd[idb][ida]=1;
	return 0;
}

bool cmp(int a,int b){
	return comp(ca[b],ca[a],b,a);
}

void dfs2(int np,int fa){
	for(int i:e[np]){
		if(i==fa)  continue;
		dfs2(i,np);
		ca[np].push_back(i);
	}
	if(!ca[np].empty()) sort(ca[np].begin(),ca[np].end(),cmp);
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c;
//	c=8;//////
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
		in[u]++;
		in[v]++;
	}
	int rt=0;
	if(c<=1){
		for(int i=1;i<=n;i++){
			if(in[i]>1) rt=i;
		}
	}
	else if(c<=2){
		dfs1(1,0);
		pre();
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		int s,t,os,ot,r;
		cin>>s>>t>>os>>ot>>r;
		if(c<=1){
			if(s==t)  cout<<1<<endl;
			else if(os==0 && ot==0){
			//	if(s==t) cout<<1<<endl;
				if(s==rt || t==rt){
					cout<<(int)(r>=2)<<endl;
				}
				else{
					cout<<(int)(r>=3)<<endl;
				}
			}
			else if(os==1 && ot==1){
				if(s==rt || t==rt){
					cout<<2*(int)(r>=2)+2<<endl;
				}
				else{
					cout<<4*(int)(r>=2)+2*(int)(r>=3)+3<<endl;
				}
			}
			else if(os+ot==1){
				if(s==rt || t==rt){
					cout<<(int)(r>=2)+1<<endl;
				}
				else{
					cout<<(int)(r>=2)+(int)(r>=3)+1<<endl;
				}
			}
		}
		else if(c<=2){
		//	cout<<i<<" "<<os<<" "<<ot<<endl;
			if(s==t)  cout<<1<<endl;
			else if(os==1 && ot==1){
				cout<<dpt[s]+dpt[t]-2*dpt[lca(s,t)]+1<<endl;
			}
			else cout<<(int)(os+ot>0)<<endl;
		}
		else if(c>=5 && c<=8){
			if(os+ot>0)  continue;
			//cout<<i<<" ";
			if(s==t){
				cout<<1<<endl;
				continue;
			}
			/*
			else if(r<2){
				cout<<0<<endl;
				continue;
			}
			*/
			for(int j=1;j<=n;j++){
				while(!ca[j].empty()) ca[j].pop_back();
			//	for(int k=1;k<=n;k++) cpd[k][j]=0;
			}
			dfs2(s,0);
			int res=1;
			for(int j=1;j<=n;j++){
				if(j==t)  continue;
				res+=comp(ca[t],ca[j],t,j);
			}
		//	cout<<res<<endl;
			cout<<(int)(res<=r)<<endl;
		}
		else{
			cout<<1<<endl;
		}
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

//0
5
6
4 2
6 3
3 4
5 1
1 3
23
3 3 0 1 4
2 1 1 1 4
1 5 0 0 6
1 1 1 0 3
3 3 1 1 2
3 3 1 0 6
2 1 0 0 5
6 3 1 0 3
5 6 1 1 1
3 5 0 0 4
6 6 0 0 4
1 1 1 0 1
3 2 1 0 1
5 5 1 1 4
2 4 0 1 5
6 2 0 0 4
6 4 0 0 5
5 1 1 1 3
6 1 1 1 1
6 3 1 0 2
5 6 1 0 6
3 1 0 0 4
1 2 0 1 6


5
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/
 
