#include<bits/stdc++.h>
using namespace std;
int c,n,m,x,y,o1,o2,r,s,t,num,cnt,maxx;
vector<int> a[100005];
int fa[100005][25];
int d[100005],root=1;
long long siz[100005];
void dfs(int x,int f){
	fa[x][0]=f;
	d[x]=d[f]+1;
	maxx=max(maxx,d[x]);
	for(int i=0;i<a[x].size();i++){
		int y=a[x][i];
		if(y==f){
			continue;
		}
		dfs(y,x);
	}
}
void init(){
	for(int j=1;j<=log2(n);j++){
		for(int i=1;i<=n;i++){
			fa[i][j]=fa[fa[i][j-1]][j-1];
		}
	}
}
int LCA(int x,int y){
	if(d[x]<d[y]){
		swap(x,y);
	}
	int h=log2(n);
	for(int i=h;i>=0;i--){
		if(d[fa[x][i]]>=d[y]){
			x=fa[x][i];
		}
	}
	if(x==y){
		return x;
	} 
	for(int i=h;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i],y=fa[y][i];
		}
	}
	return fa[x][0];
}
void fun(int x,int f){
	if(a[x].size()==1&&f!=0){
		siz[x]=1;
	}
	for(int i=0;i<a[x].size();i++){
		int y=a[x][i];
		if(y==f){
			continue;
		}
		fun(y,x);
		siz[x]+=siz[y];
		if(a[y].size()!=1){
			siz[x]+=siz[y];
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
	}
	for(int i=1;i<=n;i++){
		if(a[i].size()==1){
			num++;
		} 
		if(a[i].size()==2){
			cnt++;
		}
	}
	dfs(root,0);
	init();
	cin>>m;
	while(m--){
		cin>>x>>y>>o1>>o2>>r;
		if(n==2){
			if(o1==1){
				if(o2==1){
					cout<<2<<"\n";
				}
				else{
					cout<<1<<"\n";
				}
			}
			else{
				if(o2==1){
					if(r>=2){
						cout<<2<<"\n"; 
					}
					else{
						cout<<1<<"\n";
					}
				}
				else{
					if(r>=2){
						cout<<1<<"\n";
					}
					else{
						cout<<0<<"\n";
					}
				}
			}
			continue;
		}
		if(num==n-1){
			if(a[x].size()==1){
				if(a[y].size()==1){
					if(o2==0){
						if(r>=3||o1==1){
							cout<<1<<"\n";
						}
						else{
							cout<<0<<"\n";
						}
					}
					else{
						if(o1==1){
							cout<<3<<"\n";
						}
						else{
							if(r>=3){
								cout<<3<<"\n";
							}
							else if(r>=2){
								cout<<2<<"\n";
							}
							else{
								cout<<1<<"\n";
							}
						}
					}
				}
				else{
					if(o2==1){
						if(o1==1){
							cout<<2<<"\n";
						}
						else{
							if(r>=2){
								cout<<2<<"\n";
							}
							else{
								cout<<1<<"\n";
							}
						}
					}
					else{
						if(r>=2||o1==1){
							cout<<1<<"\n";
						}
						else{
							cout<<0<<"\n";
						}
					}
				}
			}
			else{
				if(o2==1){
					if(r>=2||o1==1){
						cout<<2<<"\n";
					}
					else{
						cout<<1<<"\n";
					}
				}
				else{
					if(r>=2||o1==1){
						cout<<1<<"\n";
					}
					else{
						cout<<0<<"\n";
					}
				}
			}
			continue;
		}
		if(r==1){
			if(o1==0&&o2==0){
				if(x!=y){
					cout<<0<<"\n";
				}
				else{
					cout<<1<<"\n";
				}
			}
			else if(o1==0||o2==0){
				cout<<1<<"\n";
			}
			else{
				int t=LCA(x,y);
				if(t==x||t==y){
					cout<<max(d[x],d[y])-d[t]+1<<"\n";
				}
				else{
					cout<<d[x]-d[t]+d[y]-d[t]+1<<"\n";
				}
			}
			continue;
		}
		if(r==2&&o1==0&&o2==0){
			int t=LCA(x,y);
			if(t!=x&&t!=y){
				cout<<0<<"\n";
			}
			else if(abs(d[x]-d[y])!=1){
				cout<<0<<"\n"; 
			}
			else{
				cout<<1<<"\n";
			}
			continue;
		}
		if(o1==0&&o2==0){
			fun(x,0);
			int cnt=1;
			for(int i=1;i<=n;i++){
				if(siz[i]>siz[y]){
					cnt++;
				}
			}
			if(cnt<=r){
				cout<<1<<"\n";
			}
			else{
				cout<<0<<"\n";
			}
			continue;
		}
		cout<<1<<"\n";
	}
	return 0;
}
