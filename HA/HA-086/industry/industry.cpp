#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=2e5+10,E=25;
int e[M],ne[M],h[N],idx=0,n,m,din[N],f[N][E],dep[N];
vector<int>X,Y;
void add(int a,int b){
	e[idx]=b;
	ne[idx]=h[a];
	h[a]=idx++;
}
void bfs(){
	queue<int>q;
	q.push(1);
	dep[1]=1;
	while(q.size()){
		int t=q.front();
		q.pop();
		for(int i=h[t];~i;i=ne[i]){
			int j=e[i];
			if(dep[j]) continue;
			dep[j]=dep[t]+1;
			f[j][0]=t;
			for(int k=1;k<E;k++){
				f[j][k]=f[f[j][k-1]][k-1];
			}
			q.push(j);
		}
	}
}
int lca(int a,int b){
	if(dep[a]<dep[b]) swap(a,b);
	for(int i=E-1;i>=0;i--){
		if(dep[f[a][i]]>=dep[b]) a=f[a][i];
	}
	if(a==b) return a;
	for(int i=E-1;i>=0;i--){
		if(f[a][i]!=f[b][i]){
			a=f[a][i],b=f[b][i];
		}
	}
	return f[a][0];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	int C;
	cin>>C>>n;
	memset(h,-1,sizeof h);
	for(int i=1,a,b;i<n;i++){
		cin>>a>>b;
		add(a,b),add(b,a);
		din[a]++,din[b]++;
	}
	cin>>m;
	if(C<=1){
		int rt=0;
		for(int i=1;i<n;i++){
			if(din[i]==n-1) rt=i;
		}
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			X.clear(),Y.clear();
			if(ox==0){
				X.push_back(s);
			}else{
				X.push_back(s);
				if(s!=t)X.push_back(t);
				if(s!=rt&&t!=rt){
					X.push_back(rt);
				}
			}
			if(oy==0){
				Y.push_back(t);
			}else{
				Y.push_back(s);
				if(s!=t)Y.push_back(t);
				if(s!=rt&&t!=rt){
					Y.push_back(rt);
				}
			}
			int res=0;
			for(auto x:X){
				for(auto y:Y){
					if(r>=1&&x==y) res++;
					else if(r>=2&&(y==rt||x==rt)) res++;
					else if(r>=3) res++;
				}
			}
			cout<<res<<"\n";
		}
	}else if(C>=2){
		bfs();
		for(int i=1,s,t,ox,oy,r;i<=m;i++){
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s!=t) cout<<"0\n";
				else cout<<"1\n";
			}else if(ox==0||oy==0){
				cout<<"1\n"; 
			}else{
				int c=lca(s,t);
				cout<<dep[s]+dep[t]-dep[c]-dep[f[c][0]]<<"\n";
			}
		}
	}
	return 0;
}
//1
//3
//1 2
//2 3
//6
//1 2 0 0 2
//1 3 0 0 2
//2 3 0 0 2
//2 1 0 0 2
//3 1 0 0 2
//3 2 0 0 2

